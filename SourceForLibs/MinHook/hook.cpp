/*
 *  MinHook - Minimalistic API Hook Library
 *  Copyright (C) 2009 Tsuda Kageyu. All rights reserved.
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions
 *  are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *  3. The name of the author may not be used to endorse or promote products
 *     derived from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
 *  IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 *  OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 *  IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 *  INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 *  NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 *  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 *  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 *  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 *  THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <cassert>
#include <vector>
#include <algorithm>
#include <functional>
#include <Windows.h>

// C::B 10.05's MINGW includes C99 stdint.h which conflicts with pstdint.h
#if __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
#include <stdint.h>
#else
#include "pstdint.h"
#endif

#include "MinHook.h"
#include "hook.h"
#include "buffer.h"
#include "trampoline.h"
#include "thread.h"

#if _MSC_VER <= 1200
#pragma   warning(disable:4786)
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace MinHook { namespace
{
	struct HOOK_ENTRY
	{
		void*                  pTarget;
		void*                  pDetour;
#if defined _M_X64
		void*                  pRelay;
#endif
		void*                  pTrampoline;
		void*                  pBackup;
		bool                   isEnabled;
//		std::vector<uintptr_t> oldIPs;
//		std::vector<uintptr_t> newIPs;
	};

	typedef std::vector<HOOK_ENTRY>    hooksList;
	typedef hooksList::iterator        hooksListIt;
	typedef hooksList::const_iterator chooksListIt;

#pragma pack(push, 1)
	struct JMP_REL
	{
		uint8_t  opcode;
		uint32_t operand;
	};

	struct JMP_ABS
	{
		uint16_t opcode;
		uint32_t operand;
	};
#pragma pack(pop)

	#define JMP_REL_SIZE sizeof(MinHook::JMP_REL)
	#define JMP_ABS_SIZE sizeof(MinHook::JMP_ABS)

	HOOK_ENTRY* FindHook(void* const pTarget);
	bool        IsExecutableAddress(void* pAddress);
	void        WriteRelativeJump(void* pFrom, void* const pTo);
	void        WriteAbsoluteJump(void* pFrom, void* const pTo, void* pTable);

	template <typename T>
	bool operator <(const HOOK_ENTRY& lhs, const T& rhs) ;
	template <typename T>
	bool operator <(const T& lhs, const HOOK_ENTRY& rhs) ;
	bool operator <(const HOOK_ENTRY& lhs, const HOOK_ENTRY& rhs);

	CriticalSection gCS;
	hooksList       gHooks;
	bool            gIsInitialized = false;
}}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
MH_STATUS MinHook::Initialize(int hooksCount)
{
	CriticalSection::ScopedLock lock(MinHook::gCS);

	MH_STATUS ret = MH_OK;

	if( !MinHook::gIsInitialized )
	{
		InitializeBuffer();

		MinHook::gHooks.reserve(hooksCount);
		MinHook::gIsInitialized = true;
	}
	else
		ret = MH_ERROR_ALREADY_INITIALIZED;

	return ret;
}

// ----------------------------------------------------------------------------
MH_STATUS MinHook::Uninitialize()
{
	CriticalSection::ScopedLock lock(MinHook::gCS);

	MH_STATUS ret = MH_OK;

	if( MinHook::gIsInitialized )
	{
		MH_STATUS status;

		for( MinHook::chooksListIt it = MinHook::gHooks.begin(); it != MinHook::gHooks.end(); ++it )
		{
			if( it->isEnabled )
			{
				if( (status = DisableHook(it->pTarget)) != MH_OK )
					 ret    = status;
			}
		}

		if( ret == MH_OK )
		{
			UninitializeBuffer();

			MinHook::gHooks.clear();
			MinHook::gIsInitialized = false;
		}
	}
	else
		ret =  MH_ERROR_NOT_INITIALIZED;

	return ret;
}

// ----------------------------------------------------------------------------
MH_STATUS MinHook::CreateHook(bool find, void* pTarget, void* const pDetour, void** ppOriginal)
{
	CriticalSection::ScopedLock lock(MinHook::gCS);

	MH_STATUS ret      = MinHook::gIsInitialized ? MH_OK : MH_ERROR_NOT_INITIALIZED;
	bool      rollback = false;

	do // do{}while(false) enables breaks usage
	{
		if( ret != MH_OK )
			break;

		MinHook::HOOK_ENTRY* pHook = find ? MinHook::FindHook(pTarget) : 0;

		if( pHook )
		{
			ret = MH_ERROR_ALREADY_CREATED;
			break;
		}

		if( !MinHook::IsExecutableAddress(pTarget) || !MinHook::IsExecutableAddress(pDetour) )
		{
			ret = MH_ERROR_NOT_EXECUTABLE;
			break;
		}

		CREATE_TREMPOLINE_T    ct;
		ZeroMemory(&ct, sizeof(ct));
		ct.pTarget   = pTarget;

		if( !CreateTrampolineFunction(ct) )
		{
			rollback = true;
			ret      = MH_ERROR_UNSUPPORTED_FUNCTION;
			break;
		}

		void* pTrampoline = AllocateCodeBuffer(pTarget, ct.trampoline.size());

		if( !pTrampoline )
		{
			rollback = true;
			ret      = MH_ERROR_MEMORY_ALLOC;
			break;
		}

#if defined _M_X64
		void* pTable = AllocateDataBuffer(pTrampoline, (ct.table.size() + 1) * sizeof(uintptr_t));

		if( !pTable )
		{
			rollback = true;
			ret      = MH_ERROR_MEMORY_ALLOC;
			break;
		}
#endif
		ct.pTrampoline = pTrampoline;

#if defined _M_X64
		ct.pTable = pTable;
#endif
		if( !ResolveTemporaryAddresses(ct) )
		{
			rollback = true;
			ret      = MH_ERROR_UNSUPPORTED_FUNCTION;
			break;
		}

		memcpy(pTrampoline, &ct.trampoline[ 0 ], ct.trampoline.size());

#if defined _M_X64
		if( ct.table.size() != 0 )
			memcpy(pTable, &ct.table[ 0 ], ct.table.size() * sizeof(uintptr_t));
#endif
		void* pBackup = AllocateDataBuffer(0, JMP_REL_SIZE);

		if( !pBackup )
		{
			rollback = true;
			ret      = MH_ERROR_MEMORY_ALLOC;
			break;
		}

		memcpy(pBackup, pTarget, JMP_REL_SIZE);

#if defined _M_X64
		void* pRelay = AllocateCodeBuffer(pTarget, JMP_ABS_SIZE);

		if( !pRelay )
		{
			rollback = true;
			ret      = MH_ERROR_MEMORY_ALLOC;
			break;
		}

		WriteAbsoluteJump(pRelay, pDetour, reinterpret_cast<uintptr_t*>(pTable) + ct.table.size());
#endif
		CommitBuffer();

		MinHook::HOOK_ENTRY      hook;
		ZeroMemory(&hook, sizeof(hook));

		hook.pTarget     = pTarget;
		hook.pDetour     = pDetour;
#if defined _M_X64
		hook.pRelay      = pRelay;
#endif
		hook.pTrampoline = pTrampoline;
		hook.pBackup     = pBackup;
		hook.isEnabled   = false;
//		hook.oldIPs      = ct.oldIPs;
//		hook.newIPs      = ct.newIPs;

#if _MSC_VER <= 1200
		MinHook::hooksListIt i = MinHook::gHooks.insert(MinHook::gHooks.end(), hook);
#else
		MinHook::hooksListIt i = std::lower_bound(MinHook::gHooks.begin(), MinHook::gHooks.end(), hook);
		i = MinHook::gHooks.insert(i, hook);
#endif
		pHook       = &(*i);
		*ppOriginal = pHook->pTrampoline;
	}
	while( false ); // do{}while(false) enables breaks usage

	if( rollback )
		RollbackBuffer();

	return ret;
}

// ----------------------------------------------------------------------------
MH_STATUS MinHook::EnableHook(void* pTarget)
{
	CriticalSection::ScopedLock lock(MinHook::gCS);

	MH_STATUS ret = MinHook::gIsInitialized ? MH_OK : MH_ERROR_NOT_INITIALIZED;

	if( ret == MH_OK )
	{
		MinHook::HOOK_ENTRY* pHook = MinHook::FindHook(pTarget);

		if( pHook && !pHook->isEnabled )
		{
//			ScopedThreadExclusive tex(pHook->oldIPs, pHook->newIPs);

			ScopedThreadCritical stc;
			DWORD                oldProtect;

			if( VirtualProtect(pHook->pTarget, JMP_REL_SIZE, PAGE_EXECUTE_READWRITE, &oldProtect) )
			{
				#if defined _M_X64
				MinHook::WriteRelativeJump(pHook->pTarget, pHook->pRelay);
				#elif defined _M_IX86
				MinHook::WriteRelativeJump(pHook->pTarget, pHook->pDetour);
				#endif

				VirtualProtect(pHook->pTarget, JMP_REL_SIZE, oldProtect, &oldProtect);
				pHook->isEnabled = true;
			}
			else
				ret = MH_ERROR_MEMORY_PROTECT;
		}
		else
		{
			if( !pHook )
				ret = MH_ERROR_NOT_CREATED;
			else
			if( pHook->isEnabled )
				ret = MH_ERROR_ENABLED;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
MH_STATUS MinHook::EnableHooks()
{
	CriticalSection::ScopedLock lock(MinHook::gCS);

	MH_STATUS ret = MH_OK;

	if( MinHook::gIsInitialized )
	{
		ScopedThreadCritical stc;
		DWORD                oldProtect;

		for( MinHook::hooksListIt it = MinHook::gHooks.begin(); it != MinHook::gHooks.end(); ++it )
		{
			if( !it->isEnabled )
			{
//				ScopedThreadExclusive tex(it->oldIPs, it->newIPs);

				if( VirtualProtect(it->pTarget, JMP_REL_SIZE, PAGE_EXECUTE_READWRITE, &oldProtect) )
				{
					#if defined _M_X64
					MinHook::WriteRelativeJump(it->pTarget, it->pRelay);
					#elif defined _M_IX86
					MinHook::WriteRelativeJump(it->pTarget, it->pDetour);
					#endif
					VirtualProtect(it->pTarget, JMP_REL_SIZE, oldProtect, &oldProtect);
					it->isEnabled = true;
				}
				else
					ret = MH_ERROR_MEMORY_PROTECT;
			}
		}
	}
	else
		ret = MH_ERROR_NOT_INITIALIZED;

	return ret;
}

// ----------------------------------------------------------------------------
MH_STATUS MinHook::DisableHook(void* pTarget)
{
	CriticalSection::ScopedLock lock(MinHook::gCS);

	MH_STATUS ret = MinHook::gIsInitialized ? MH_OK : MH_ERROR_NOT_INITIALIZED;

	if( ret == MH_OK )
	{
		MinHook::HOOK_ENTRY* pHook = MinHook::FindHook(pTarget);

		if( pHook && pHook->isEnabled )
		{
//			ScopedThreadExclusive tex(pHook->oldIPs, pHook->newIPs);

			ScopedThreadCritical stc;
			DWORD                oldProtect;

			if( VirtualProtect(pHook->pTarget, JMP_REL_SIZE, PAGE_EXECUTE_READWRITE, &oldProtect) )
			{
				memcpy(pHook->pTarget, pHook->pBackup, JMP_REL_SIZE);
				VirtualProtect(pHook->pTarget, JMP_REL_SIZE, oldProtect, &oldProtect);
				pHook->isEnabled = false;
			}
			else
				ret = MH_ERROR_MEMORY_PROTECT;
		}
		else
		{
			if( !pHook )
				ret = MH_ERROR_NOT_CREATED;
			else
			if( !pHook->isEnabled )
				ret = MH_ERROR_DISABLED;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
MH_STATUS MinHook::DisableHooks()
{
	CriticalSection::ScopedLock lock(MinHook::gCS);

	MH_STATUS ret = MinHook::gIsInitialized ? MH_OK : MH_ERROR_NOT_INITIALIZED;

	if( ret == MH_OK )
	{
		ScopedThreadCritical stc;
		DWORD                oldProtect;

		for( MinHook::hooksListIt it = MinHook::gHooks.begin(); it != MinHook::gHooks.end(); ++it )
		{
			if( it->isEnabled )
			{
//				ScopedThreadExclusive tex(it->oldIPs, it->newIPs);

				if( VirtualProtect(it->pTarget, JMP_REL_SIZE, PAGE_EXECUTE_READWRITE, &oldProtect) )
				{
					memcpy(it->pTarget, it->pBackup, JMP_REL_SIZE);
					VirtualProtect(it->pTarget, JMP_REL_SIZE, oldProtect, &oldProtect);
					it->isEnabled = false;
				}
				else
					ret = MH_ERROR_MEMORY_PROTECT;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace MinHook { namespace
{
	// ----------------------------------------------------------------------------
	HOOK_ENTRY* FindHook(void* const pTarget)
	{
#if _MSC_VER <= 1200
		for( hooksListIt it = gHooks.begin(); it != gHooks.end(); ++it )
		{
			if( it->pTarget == pTarget )
				return &*it;
		}
#else
		hooksListIt i = std::lower_bound(gHooks.begin(), gHooks.end(), pTarget);

		if( i != gHooks.end() && i->pTarget == pTarget )
			return &(*i);
#endif
		return 0;
	}

	// ----------------------------------------------------------------------------
	bool IsExecutableAddress(void* pAddress)
	{
		static const DWORD PageExecuteMask
			= (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY);

		MEMORY_BASIC_INFORMATION mi;
		ZeroMemory(&mi,   sizeof(mi));

		VirtualQuery(pAddress,  &mi, sizeof(mi));

		return (mi.Protect & PageExecuteMask) != 0;
	}

	// ----------------------------------------------------------------------------
	void WriteRelativeJump(void* pFrom, void* const pTo)
	{
		JMP_REL jmp;
		jmp.opcode  = 0xE9;
		jmp.operand = static_cast<uint32_t>(reinterpret_cast<char*>(pTo) - (reinterpret_cast<char*>(pFrom) + sizeof(jmp)));

		memcpy(pFrom, &jmp, sizeof(jmp));
	}

	// ----------------------------------------------------------------------------
	void WriteAbsoluteJump(void* pFrom, void* const pTo, void* pTable)
	{
		JMP_ABS jmp;
		jmp.opcode  = 0x25FF;
		jmp.operand = static_cast<uint32_t>(reinterpret_cast<char*>(pTable) - (reinterpret_cast<char*>(pFrom) + sizeof(jmp)));

		memcpy(pFrom,  &jmp, sizeof(jmp));
		memcpy(pTable, &pTo, sizeof(pTo));
	}

	// ----------------------------------------------------------------------------
	template <typename T>
	bool operator <(const HOOK_ENTRY& lhs, const T& rhs)
	{
		return lhs.pTarget < reinterpret_cast<void*>(rhs);
	}

	// ----------------------------------------------------------------------------
	template <typename T>
	bool operator <(const T& lhs, const HOOK_ENTRY& rhs)
	{
		return reinterpret_cast<void*>(lhs) < rhs.pTarget;
	}

	// ----------------------------------------------------------------------------
	bool operator <(const HOOK_ENTRY& lhs, const HOOK_ENTRY& rhs)
	{
		return lhs.pTarget < rhs.pTarget;
	}
}}

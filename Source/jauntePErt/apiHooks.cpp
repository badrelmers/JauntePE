// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
// FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
// more details.
//
// You should have received a copy of the GNU General Public License along with
// this program. If not, see <http://www.gnu.org/licenses/>
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------

// Code for the dll-injection and api-hooking library interface of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------

typedef BOOL (__stdcall *CPROCA)(LPCSTR  appName, LPSTR  cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR  currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi);
typedef BOOL (__stdcall *CPROCW)(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi);

typedef BOOL (__stdcall *CPROCAUA)(HANDLE hUser, LPCSTR  appName, LPSTR  cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR  currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi);
typedef BOOL (__stdcall *CPROCAUW)(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi);

struct HookFail
{
	astring name;
	DWORD   rc;
};

struct HookToDo
{
	wstring    module;
	astring    func;
	astring    name;
	ULONG_PTR  hook;
	ULONG_PTR* next;
	BYTE       hooked;
};

typedef std::vector<HookFail> HookFails;
typedef std::vector<HookToDo> HookToDos;

bool      gHookNoDelay = false;
int       gHookWant    = 0;
int       gHookOkay    = 0;
HookFails gHookFailList;
HookToDos gHookToDoList;

#ifdef _LOGHOOKS
#define LOGHOOKS(m, i) LOGANY(m, i)
#else
#define LOGHOOKS(m, i)
#endif

#if defined(_USENTHOOKENGINE) && defined(_LOGHOOKS)
namespace NtHookEngine
{
void LogDisasm(const BYTE* pCode, UINT codeLen);
};
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// This code, in its original form, was taken in part from the first post found at
// http://forum.madshi.net/viewtopic.php?f=7&t=4671&sid=f4def6e442be4fdf226a69cf3140bfc7
// subject: [Source]Vista DLL Injection
// author:  aiwnjoo
// There is no explicit copyright notice within the post, but there is no explicit
// indication that the code was added to the "public domain" either.
//
// The given code below is a slight rework of the original to embed the "InjectLibrary"
// function, and supporting functions, directly into the jauntePE runtime.
/*
// ----------------------------------------------------------------------------
static DWORD gasmStart = 0;
static DWORD gasmEnd   = 0;

// ----------------------------------------------------------------------------
static void asmLoadLibrary_start()
{
   __asm
   {
	   jmp asmLoadLibrary_start2;
asmLoadLibrary_start1:
      push      0xDEADBEEF;

      pushfd;
      pushad;

      push      0xDEADBEEF;
      mov  eax, 0xDEADBEEF;

      call eax;

      popad;
      popfd;

      ret;
asmLoadLibrary_start2:
	  push eax;
	  lea  eax,       asmLoadLibrary_start1;
	  mov  gasmStart, eax;
	  lea  eax,       asmLoadLibrary_start2;
	  mov  gasmEnd,   eax;
	  pop  eax;
   }
}*/

// ----------------------------------------------------------------------------
static bool InjectDLLIntoProcess2(HANDLE hProcess, HANDLE hThread, LPCSTR dllPath)
{
//	asmLoadLibrary_start();

#if   defined(_M_IX86)
	BYTE asmLoadLibrary[] =
	{
		0x68, 0xef, 0xbe, 0xad, 0xde, // push      0xDEADBEEF
		0x9c,                         // pushfd
		0x60,                         // pushad
		0x68, 0xef, 0xbe, 0xad, 0xde, // push      0xDEADBEEF
		0xb8, 0xef, 0xbe, 0xad, 0xde, // mov  eax, 0xDEADBEEF
		0xff, 0xd0,                   // call eax
		0x61,                         // popad
		0x9d,                         // popfd
		0xc3                          // ret
	};
#elif defined(_M_AMD64)
	BYTE asmLoadLibrary[] =
	{
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0x50,                                                 // push rax
		0x9c,                                                       // pushfd
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0x50,                                                 // push rax
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0xff, 0xd0,                                           // call rax
		0x9d,                                                       // popfd
		0xc3                                                        // ret
	};
#endif

	bool    okay = true;

	CONTEXT context;
//	DWORD   codeLength     = gasmEnd - gasmStart;
	DWORD   codeLength     = SIZEOF(asmLoadLibrary);
	FARPROC loadLibraryA   = 0;
	PVOID   pLibraryString = NULL;
	PVOID   pCodeCave      = NULL;
#if   defined(_M_IX86)
	DWORD   currentEIP     = 0;
#elif defined(_M_AMD64)
	DWORD64 currentRIP     = 0;
#endif
//	DWORD   oldProtect     = 0;

//	if( codeLength > 100 ) okay = false;

	if( okay )
	{
		if( !(loadLibraryA = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA")) ) okay = false;
	}

	if( okay )
	{
		if( !(pLibraryString = VirtualAllocEx(hProcess, NULL, (size_t)(strlen(dllPath)+1), MEM_COMMIT, PAGE_READWRITE)) ) okay = false;
	}

	if( okay )
	{
		if( !(pCodeCave = VirtualAllocEx(hProcess, NULL, (size_t)codeLength, MEM_COMMIT, PAGE_EXECUTE_READWRITE)) ) okay = false;
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;

		if( !GetThreadContext(hThread, &context) ) okay = false;

		if( okay )
		{
#if   defined(_M_IX86)
			currentEIP = context.Eip;
#elif defined(_M_AMD64)
			currentRIP = context.Rip;
#endif
//			oldProtect = 0;
		}
	}

//	if( okay )
//	{
//		if( !VirtualProtect((LPVOID)gasmStart, (size_t)codeLength, PAGE_EXECUTE_READWRITE, &oldProtect) ) okay = false;
//	}

	if( okay )
	{
//		memcpy((void*)(gasmStart +  1), &currentEIP,     4);
//		memcpy((void*)(gasmStart +  8), &pLibraryString, 4);
//		memcpy((void*)(gasmStart + 13), &loadLibraryA,   4);
#if   defined(_M_IX86)
		memcpy((void*)(asmLoadLibrary +  1), &currentEIP,     4);
		memcpy((void*)(asmLoadLibrary +  8), &pLibraryString, 4);
		memcpy((void*)(asmLoadLibrary + 13), &loadLibraryA,   4);
#elif defined(_M_AMD64)
		memcpy((void*)(asmLoadLibrary +  2), &currentRIP,     8);
		memcpy((void*)(asmLoadLibrary + 15), &pLibraryString, 8);
		memcpy((void*)(asmLoadLibrary + 27), &loadLibraryA,   8);
#endif
	}

//	if( okay )
//	{
//		if( !VirtualProtect((LPVOID)gasmStart, (size_t)codeLength, oldProtect, &oldProtect) ) okay = false;
//	}

	if( okay )
	{
		if( !WriteProcessMemory(hProcess, pLibraryString, (LPCVOID)dllPath, strlen(dllPath), NULL) ) okay = false;
	}

	if( okay )
	{
//		if( !WriteProcessMemory(hProcess, pCodeCave, (LPCVOID)gasmStart, (size_t)codeLength, NULL) ) okay = false;
		if( !WriteProcessMemory(hProcess, pCodeCave, (LPCVOID)asmLoadLibrary, (size_t)codeLength, NULL) ) okay = false;
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;
#if   defined(_M_IX86)
		context.Eip          = PtrToUlong(pCodeCave);
#elif defined(_M_AMD64)
		context.Rip          = (DWORD64)pCodeCave;
#endif
		if( !SetThreadContext(hThread, &context) ) okay = false;
	}

	return okay;
}

// ----------------------------------------------------------------------------
static bool InjectDLLIntoProcess2(HANDLE hProcess, HANDLE hThread, LPCWSTR dllPath)
{
//	asmLoadLibrary_start();

#if   defined(_M_IX86)
	BYTE asmLoadLibrary[] =
	{
		0x68, 0xef, 0xbe, 0xad, 0xde, // push      0xDEADBEEF (replaced with current IP)
		0x9c,                         // pushfd
		0x60,                         // pushad
		0x68, 0xef, 0xbe, 0xad, 0xde, // push      0xDEADBEEF (replaced with dllPath)
		0xb8, 0xef, 0xbe, 0xad, 0xde, // mov  eax, 0xDEADBEEF (replaced with LoadLibraryW addr)
		0xff, 0xd0,                   // call eax
		0x61,                         // popad
		0x9d,                         // popfd
		0xc3                          // ret
	};
#elif defined(_M_AMD64)
/*	BYTE asmLoadLibrary[] =
	{
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0x50,                                                 // push rax
		0x9c,                                                       // pushfd
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0x50,                                                 // push rax
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0xff, 0xd0,                                           // call rax
		0x9d,                                                       // popfd
		0xc3                                                        // ret
	};*/
	BYTE asmLoadLibrary[] =
	{
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // 0  mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0x50,                                                 // 10 push rax
		0x9c,                                                       // 12 pushfd
		0x48, 0x51,                                                 // 13 push rcx
		0x48, 0x83, 0xec, 0x20,                                     // 15 sub  rsp, 32
		0x48, 0xb9, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // 15 mov  rcx, 0xDEADBEEFDEADBEEF
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // 25 mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0xff, 0xd0,                                           // 35 call rax
		0x48, 0x83, 0xc4, 0x20,                                     // 38 add  rsp, 32
		0x48, 0x59,                                                 // 38 pop  rcx
		0x9d,                                                       // 40 popfd
		0xc3                                                        // 41 ret
	};
#endif

	bool    okay = true;

	CONTEXT context;
//	DWORD   codeLength     = gasmEnd - gasmStart;
	DWORD   codeLength     = SIZEOF(asmLoadLibrary);
	FARPROC loadLibraryW   = 0;
	PVOID   pLibraryString = NULL;
	PVOID   pCodeCave      = NULL;
#if   defined(_M_IX86)
	DWORD   currentEIP     = 0;
#elif defined(_M_AMD64)
	DWORD64 currentRIP     = 0;
#endif
//	DWORD   oldProtect     = 0;

//	if( codeLength > 100 ) okay = false;

	LOGHOOKS("InjectDLLIntoProcess2W entry", false);
	LOGHOOKS(dllPath, true);

#if defined(_USENTHOOKENGINE) && defined(_LOGHOOKS)
	NtHookEngine::LogDisasm(asmLoadLibrary, codeLength);
#endif

	if( okay )
	{
		loadLibraryW = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryW");
		okay         = loadLibraryW != NULL;

		#ifdef _LOGHOOKS
		LPCSTR msg = okay ? "LoadLibraryW address fetch succeeded" : "LoadLibraryW address fetch failed";
		LOGANY(msg,  true);
		#endif
	}

	if( okay )
	{
		pLibraryString = VirtualAllocEx(hProcess, NULL, (size_t)(wcslen(dllPath)+1)*sizeof(wchar_t), MEM_COMMIT, PAGE_READWRITE);
		okay           = pLibraryString != NULL;

		#ifdef _LOGHOOKS
		LPCSTR msg = okay ? "VirtualAllocEx call for dll path succeeded" : "VirtualAllocEx call for dll path failed";
		LOGANY(msg,  true);
		#endif
	}

	if( okay )
	{
		pCodeCave = VirtualAllocEx(hProcess, NULL, (size_t)codeLength, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
		okay      = pCodeCave != NULL;

		#ifdef _LOGHOOKS
		LPCSTR msg = okay ? "VirtualAllocEx call for code cave succeeded" : "VirtualAllocEx call for code cave failed";
		LOGANY(msg,  true);
		#endif
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;

		okay = GetThreadContext(hThread, &context) == TRUE;

		#ifdef _LOGHOOKS
		LPCSTR msg = okay ? "GetThreadContext call succeeded" : "GetThreadContext call failed";
		LOGANY(msg,  true);
		#endif

		if( okay )
		{
#if   defined(_M_IX86)
			currentEIP = context.Eip;
#elif defined(_M_AMD64)
			currentRIP = context.Rip;
#endif
//			oldProtect = 0;
		}
	}

//	if( okay )
//	{
//		if( !VirtualProtect((LPVOID)gasmStart, (size_t)codeLength, PAGE_EXECUTE_READWRITE, &oldProtect) ) okay = false;
//	}

	if( okay )
	{
//		memcpy((void*)(gasmStart +  1), &currentEIP,     4);
//		memcpy((void*)(gasmStart +  8), &pLibraryString, 4);
//		memcpy((void*)(gasmStart + 13), &loadLibraryW,   4);
#if   defined(_M_IX86)
		memcpy((void*)(asmLoadLibrary +  1), &currentEIP,     4);
		memcpy((void*)(asmLoadLibrary +  8), &pLibraryString, 4);
		memcpy((void*)(asmLoadLibrary + 13), &loadLibraryW,   4);
#elif defined(_M_AMD64)
		memcpy((void*)(asmLoadLibrary +  2), &currentRIP,     8);
		memcpy((void*)(asmLoadLibrary + 21), &pLibraryString, 8);
		memcpy((void*)(asmLoadLibrary + 31), &loadLibraryW,   8);
#endif
#if defined(_USENTHOOKENGINE) && defined(_LOGHOOKS)
		NtHookEngine::LogDisasm(asmLoadLibrary, codeLength);
#endif
	}

//	if( okay )
//	{
//		if( !VirtualProtect((LPVOID)gasmStart, (size_t)codeLength, oldProtect, &oldProtect) ) okay = false;
//	}

	if( okay )
	{
		okay = WriteProcessMemory(hProcess, pLibraryString, (LPCVOID)dllPath, wcslen(dllPath)*sizeof(wchar_t), NULL) == TRUE;

		#ifdef _LOGHOOKS
		LPCSTR msg = okay ? "WriteProcessMemory call for dll path succeeded" : "WriteProcessMemory call for dll path failed";
		LOGANY(msg,  true);
		#endif
	}

	if( okay )
	{
//		okay = WriteProcessMemory(hProcess, pCodeCave, (LPCVOID)gasmStart, (size_t)codeLength, NULL) == TRUE;
		okay = WriteProcessMemory(hProcess, pCodeCave, (LPCVOID)asmLoadLibrary, (size_t)codeLength, NULL) == TRUE;

		#ifdef _LOGHOOKS
		LPCSTR msg = okay ? "WriteProcessMemory call for code cave succeeded" : "WriteProcessMemory call for code cave failed";
		LOGANY(msg,  true);
		#endif
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;
#if   defined(_M_IX86)
		context.Eip          = PtrToUlong(pCodeCave);
#elif defined(_M_AMD64)
		context.Rip          = (DWORD64)pCodeCave;
#endif
		okay = SetThreadContext(hThread, &context) == TRUE;

		#ifdef _LOGHOOKS
		LPCSTR msg = okay ? "SetThreadContext call succeeded" : "SetThreadContext call failed";
		LOGANY(msg,  true);
		#endif
	}

	LOGHOOKS("InjectDLLIntoProcess2W exit", false);

	return okay;
}

#ifdef _USEMINHOOKLIB
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "MinHook.h"

#if     defined(_M_IX86)
#ifdef _DEBUG
#pragma comment(lib, "MinHook32d.lib")
#else
#pragma comment(lib, "MinHook32.lib")
#endif
#elif   defined(_M_AMD64)
#ifdef _DEBUG
#pragma comment(lib, "MinHook64d.lib")
#else
#pragma comment(lib, "MinHook64.lib")
#endif
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool HookLibAPI(LPCSTR module, LPCSTR func, ULONG_PTR pCallback, ULONG_PTR* pNextHook)
{
	gHookWant++;

	HMODULE   hLib  =  GetModuleHandleA(module);
	hLib            = !hLib && gHookNoDelay ? LoadLibrary(module) : hLib;
	ULONG_PTR pAPIF = (ULONG_PTR)GetProcAddress(hLib, func+3);
	DWORD     rc    =  MH_CreateHook(false, (void*)pAPIF, (void*)pCallback, (void**)pNextHook);
	bool      ret   =  rc == MH_OK;

	if( ret )
	{
		gHookOkay++;
	}
	else
	{
		if(  pNextHook )
			*pNextHook = pAPIF; // direct call to api function if hooking failed

		CHAR   modn[1024], mode[1024], name[1024];
		_splitpath(module, NULL, NULL, modn, mode);
		strcpy(name, modn);
		strcat(name, "::");
		strcat(name, func+3);
		strcat(modn, mode);

		if( pAPIF )
		{
			HookFail  hf;
			hf.name = name;
			hf.rc   = rc;

			gHookFailList.push_back(hf);
		}
		else
		{
			HookToDo     htd;
			htd.module = CharToWChar(modn);
			htd.func   = func;
			htd.name   = name;
			htd.hook   = pCallback;
			htd.next   = pNextHook;
			htd.hooked = 0;

			gHookToDoList.push_back(htd);
		}
	}

#ifdef _LOGHOOKS
	CHAR      msg[1024];
	_snprintf(msg, SIZEOF(msg), "** %s hook set=%s", func, ret ? "yes" : "no");
	LOGHOOKS (msg, true);
#endif

	return  ret;
}

// ----------------------------------------------------------------------------
inline void UnhookAPI(ULONG_PTR* pNextHook)
{
//	MH_DisableHook(pAPIF);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define APIHOOKERA    "MinHook"
#define APIHOOKERW   L"MinHook"
#define HOOKFNC(func)(__stdcall *apif##func)
#define HOOKAPI(hapi, rapi, prfx) hapi = NULL; LPCSTR sz##rapi = prfx#rapi
#define APIHOOK(hapi, rapi)       hapi = NULL

#define HOOKCDE(fn) FALSE
#define UNHKCDE(fn) FALSE

#define HOOKADV(fn, tfn)    HookLibAPI("advapi32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKCTL(fn, tfn)    HookLibAPI("comctl32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKDX9(fn, tfn)    HookLibAPI("d3d9.dll",     tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKDLG(fn, tfn)    HookLibAPI("comdlg32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKGDI(fn, tfn)    HookLibAPI("gdi32.dll",    tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKKER(fn, tfn)    HookLibAPI("kernel32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKLZW(fn, tfn)    HookLibAPI("lz32.dll",     tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKMSI(fn, tfn)    HookLibAPI("msi.dll",      tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKNTD(fn, tfn)    HookLibAPI("ntdll.dll",    tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKOLA(fn, tfn)    HookLibAPI("oleaut32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKOLE(fn, tfn)    HookLibAPI("ole32.dll",    tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKSHL(fn, tfn)    HookLibAPI("shell32.dll",  tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKSLW(fn, tfn)    HookLibAPI("shlwapi.dll",  tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKUSR(fn, tfn)    HookLibAPI("user32.dll",   tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKVER(fn, tfn)    HookLibAPI("version.dll",  tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKEND(fn)         UnhookAPI((ULONG_PTR*)&apif##fn)

#define ADVHOOK(fn)         if( MakeHook(sz##fn) ) HOOKADV(fn, sz##fn)
#define DLGHOOK(fn)         if( MakeHook(sz##fn) ) HOOKDLG(fn, sz##fn)
#define GDIHOOK(fn)         if( MakeHook(sz##fn) ) HOOKGDI(fn, sz##fn)
#define KERHOOK(fn)         if( MakeHook(sz##fn) ) HOOKKER(fn, sz##fn)
#define LZWHOOK(fn)         if( MakeHook(sz##fn) ) HOOKLZW(fn, sz##fn)
#define MSIHOOK(fn)         if( MakeHook(sz##fn) ) HOOKMSI(fn, sz##fn)
#define NTDHOOK(fn)         if( MakeHook(sz##fn) ) HOOKNTD(fn, sz##fn)
#define OLAHOOK(fn)         if( MakeHook(sz##fn) ) HOOKOLA(fn, sz##fn)
#define OLEHOOK(fn)         if( MakeHook(sz##fn) ) HOOKOLE(fn, sz##fn)
#define SHLHOOK(fn)         if( MakeHook(sz##fn) ) HOOKSHL(fn, sz##fn)
#define USRHOOK(fn)         if( MakeHook(sz##fn) ) HOOKUSR(fn, sz##fn)
#define VERHOOK(fn)         if( MakeHook(sz##fn) ) HOOKVER(fn, sz##fn)
#define ENDHOOK(fn)         if( MakeHook(sz##fn) ) HOOKEND(fn)

#define ADVHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKADV(fn, sz##fn)
#define DLGHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKDLG(fn, sz##fn)
#define GDIHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKGDI(fn, sz##fn)
#define KERHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKKER(fn, sz##fn)
#define LZWHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKLZW(fn, sz##fn)
#define MSIHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKMSI(fn, sz##fn)
#define NTDHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKNTD(fn, sz##fn)
#define SHLHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKSHL(fn, sz##fn)
#define USRHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKUSR(fn, sz##fn)
#define VERHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKVER(fn, sz##fn)
#define ENDHKMD(fn, mod)             if( MakeHook(sz##fn, mod) ) HOOKEND(fn)

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void HookLibInit(HMODULE hDLL, bool& exitProcess)
{
	LOGHOOKS("HookLibInit - entry", false);

	DWORD osVersion =  GetVersion();
	DWORD osVersMaj = (DWORD)(LOBYTE(LOWORD(osVersion)));
	DWORD osVersMin = (DWORD)(HIBYTE(LOWORD(osVersion)));
//	gHookNoDelay    =  osVersMaj > 6 || (osVersMaj == 6 && osVersMin > 0);
	gHookNoDelay    =  true;

#ifdef _LOGBUILD
	gHookNoDelay    =  true;
#endif
/*
#ifdef _MSC_VER
#if   defined(_M_IX86)
	LPCWSTR dllName = L"MinHook.x86.dll";
#elif defined(_M_AMD64)
	LPCWSTR dllName = L"MinHook.x64.dll";
#endif

	if( GetModuleHandleW(dllName) == NULL )
	{
		WCHAR                  dllPath[1024], dir[1024];
		_wsplitpath(gwdllPath, dllPath, dir,  0, 0);
		 wcscat      (dllPath, dir);
		 wcscat      (dllPath, dllName);
		LoadLibraryW (dllPath);
	}
#endif*/

	if( MH_Initialize(192) == MH_OK )
	{
/*		HMODULE   hLib  =  GetModuleHandleA("kernel32.dll");
		ULONG_PTR pAPIF = (ULONG_PTR)GetProcAddress(hLib, "LoadLibraryExW");
//		bool      ret   =  MH_CreateHook(pAPIF,
//								(ULONG_PTR)  NtHookEngine::hookLoadLibraryExW,
//								(ULONG_PTR*)&NtHookEngine::apifLoadLibraryExW);*/
	}

	LOGHOOKS("HookLibInit - exit", false);
}

// ----------------------------------------------------------------------------
inline void HookLibExit()
{
}

// ----------------------------------------------------------------------------
void HookLibHookBeg(bool reduceMCH)
{
/*	NtHookEngine::gHookLock.Lock();*/
}

// ----------------------------------------------------------------------------
void HookLibHookEnd(bool reduceMCH)
{
/*	NtHookEngine::gHookLock.Unlock();*/
	MH_EnableHooks();
}

// ----------------------------------------------------------------------------
void HookLibUnHook()
{
}

// ----------------------------------------------------------------------------
fnline HMODULE HookLibGetCaller()
{
	return NULL;
}

// ----------------------------------------------------------------------------
void UnInjectDLLs(HANDLE hProcess)
{
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int InjectDLLsA(LPCSTR dllPath, HANDLE hProcess, HANDLE hThread, bool check=true)
{
	int  ret   = 0;
	BOOL okayD = InjectDLLIntoProcess2(hProcess, hThread, dllPath);

	if( !check || (check && okayD) )
	{
//		if( (flags & CREATE_SUSPENDED) != CREATE_SUSPENDED )
//		if( hThread )
//			ResumeThread(hThread);

		LOGMIS("successfully injected librarys", dllPath, true);
	}
	else
		ret = 3; // can't inject library into process

	if( ret )
	{
		LOGMIS("failed to inject librarys", dllPath, true);
		TerminateProcess(hProcess, 0);
	}

	return ret;
}

// ----------------------------------------------------------------------------
int InjectDLLsW(LPCWSTR dllPath, HANDLE hProcess, HANDLE hThread, bool check=true)
{
	int     ret      = 0;
//	astring dllPathA = WCharToChar(dllPath, 0);
//	BOOL    okayD    = InjectDLLIntoProcess2(hProcess, hThread, dllPathA.c_str());
	BOOL    okayD    = InjectDLLIntoProcess2(hProcess, hThread, dllPath);

	if( !check || (check && okayD) )
	{
//		if( (flags & CREATE_SUSPENDED) != CREATE_SUSPENDED )
//		if( hThread )
//			ResumeThread(hThread);

		LOGMIS("successfully injected librarys", dllPath, true);
	}
	else
		ret = 3; // can't inject library into process

	if( ret )
	{
		LOGMIS("failed to inject librarys", dllPath, true);
		TerminateProcess(hProcess, 0);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CreateProcessWithDLLA(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCA RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeA(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsA(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessWithDLLW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCW RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeW(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsW(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLA(HANDLE hUser, LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCAUA RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeA(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsA(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLW(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCAUW RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeW(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsW(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEInject(HANDLE hProcess, HANDLE hThread)
{
//	bool ok = InjectDLLIntoProcess2(hProcess, hThread, gadllPath);
	bool ok = InjectDLLIntoProcess2(hProcess, hThread, gwdllPath);
	if(  ok ) return 0;

	TerminateProcess(hProcess, 0);
	return 3;
}

// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEUnject(HANDLE hProcess)
{
/*
NOTE: Used this, along with my disasm app, to figure out what the injector's byte
      code needed to be for 64 bit gcc builds.
	  It looks like the path parm needs to be loaded into rcx and the LoadLibraryW
	  api function address needs to be loaded into rax and then rax is called.

#if defined(__MINGW32__) && defined(_M_AMD64)
	typedef HINSTANCE (__stdcall *tdLoadLibraryW)(LPCWSTR path);
	tdLoadLibraryW loadLibraryW  = (tdLoadLibraryW)GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryW");
	LPCWSTR        libraryString = L"C:\\Users\\me\\Desktop\\JauntePE067Nightly\\Toolbox\\Quickie\\JPE\\jauntePE64.dll";
	loadLibraryW  (libraryString);
#endif
*/
	return 0;
}

#endif // _USEMINHOOKLIB

#ifdef _USENTHOOKENGINE
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define  _HOOKRELJMP                  // if you want to handle relative jumps

#ifdef   _LOGHOOKS
#define   GIVE_DECODE_STRS
#define   SUPPORT_64BIT_OFFSET
#pragma   comment(lib, "diStormFull") // includes 64bit instrs and disassem text
#else
#define   SUPPORT_64BIT_OFFSET
#pragma   comment(lib, "diStorm")     // includes 64bit instrs but not disassem text
#endif

#include "distorm.h"

// FUNCTIONALITY STILL REQUIRED
//
// s thread-safe hooking, i.e., ensure previously hooked func isn't called while finalizing a new hook on its chain
//   (is this just a flag to check in bridge code, or a lock or ...?)
//   (does the final "JumpWrite" need to occur locked somehow?)
// s ability to re-assemble instructions using relative addressing (or segment-based?, or ...?)
// o ability to re-assemble instructions using 64 bit rip relative addressing
// s ability to defer application of hooks for funcs in unloaded modules
// s hooking of LoadLibrary... funcs to apply deferred hooks
// o ability to identify the module calling into the hooked func
// s ability to keep a chain of per-func hooks (right now it just writes over the previous)
// o enable unhooking (with prevention of use while the unhooking is taking place)
// o thread-safe calls into the "engine" functions (for bridge buffer mem assignment, etc.)?
// o hooking before statically linked libs are loaded (this is an injector issue)?
// o hooking via EAT (this is an injector issue)?
// o ?

// FOLLOWING OPCODES NEED TO BE RE-ASSEMBLED (for 64 bit, could also have a preceding REX byte)
//   0F po so
// o    70   // JO             rel08
// o    71   // JNO            rel08
// o    72   // JB, JNAE, JC   rel08
// o    73   // JNB, JAE, JNC  rel08
// o    74   // JZ, JE         rel08
// o    75   // JNZ, JNE       rel08
// o    76   // JBE, JNA       rel08
// o    77   // JNBE, JA       rel08
// o    78   // JS             rel08
// o    79   // JNS            rel08
// o    7A   // JP, JPE        rel08
// o    7B   // JNP, JPO       rel08
// o    7C   // JL, JNGE       rel08
// o    7D   // JNL, JGE       rel08
// o    7E   // JLE, JNG       rel08
// o    7F   // JNLE, JG       rel08
// o    E0   // LOOPNZ, LOOPNE rel08
// o    E1   // LOOPZ,  LOOPE  rel08
// o    E2   // LOOP           rel08
// o    E3   // JCXZ,   JECXZ  rel08
// s    E8   // CALL           rel16/32 (32bit currently handled)
// s    E9   // JMP            rel16/32 (32bit currently handled)
// o    EB   // JMP            rel08
// o 0F 80   // JO             rel16/32
// o 0F 81   // JNO            rel16/32
// o 0F 82   // JB, JNAE, JC   rel16/32
// o 0F 83   // JNB, JAE, JNC  rel16/32
// o 0F 84   // JZ, JE         rel16/32
// o 0F 85   // JNZ, JNE       rel16/32
// o 0F 86   // JBE, JNA       rel16/32
// o 0F 87   // JNBE, JA       rel16/32
// o 0F 88   // JS             rel16/32
// o 0F 89   // JNS            rel16/32
// o 0F 8A   // JP, JPE        rel16/32
// o 0F 8B   // JNP, JPO       rel16/32
// o 0F 8C   // JL, JNGE       rel16/32
// o 0F 8D   // JNL, JGE       rel16/32
// o 0F 8E   // JLE, JNG       rel16/32
// o 0F 8F   // JNLE, JG       rel16/32

// 64 BIT WIN7 KERNEL32.DLL ISSUES
// o Many ...A API functions have 2 byte (EBxx) JMPS in the bytes to be overlayed.
//   For instance, RegGetKeySecurity has JMP 8 as its first instruction. That's followed
//   by 6 NOP alignment padding bytes and then the instruction JMPd to, which is a
//   JMP QWORD [RIP+0x7288A] instruction. The JMP 8/NOPs sequence is not hookable with
//   a 14 byte absolute 64 bit JMP, but adding in the JMP QWORD [RIP+0x7288A] instruction,
//   it is, since it's 6 bytes in length. Is hooking this instruction sequence valid?
// o Need to handle RIP based addressing.

namespace NtHookEngine
{

// This code, in its original form, was taken from the download link given at
// http://www.codeproject.com/KB/system/mini_hook_engine.aspx. The copyright
// license for that code may be found in this project's CPOL.html file or at
// http://www.codeproject.com/info/cpol10.aspx.
//
// The given code below is a rework of the original to embed the "nt mini
// hook engine" functionality directly into the jauntePE runtime. As such, it
// makes direct use of the disassembling library functionality built from the
// download link given at http://sourceforge.net/projects/distorm/. The copy-
// right license for that library may be found in this project's distorm\
// COPYING file.

// bridge size for the worst case scenario where an absolute jmp is required

#if   defined(_M_IX86)
#define  JUMP_WORST      10           //
#elif defined(_M_AMD64)
#define  JUMP_WORST      14           //
#endif

#define MAX_HOOKS            512          // should be enough when all "plugins" are used
#define MAX_HOOK_BRIDGE_SIZE JUMP_WORST*2 // allow for 1 function jmp + 1 bridge jmp max

typedef struct _HOOK_INFO
{
	ULONG_PTR  Function; // Address of the original function
	ULONG_PTR  Bridge;   // Address of the instruction bridge necessary because of the hook
						 // jmp, which overwrites some of the original function's instructions
	ULONG_PTR* Next;     // Address of where the bridge (or next hook) location is stored

}	HOOK_INFO, *PHOOK_INFO;

// ----------------------------------------------------------------------------
HOOK_INFO     gHookInfo[MAX_HOOKS];   //
UINT          gHooksCount     = 0;    //
BYTE*         gpBridgeBuffer  = NULL; // bridge storage
UINT          gBridgeBuffSize = 0;    //
utl::CritSect gHookLock;

// ----------------------------------------------------------------------------
inline bool Init()
{
	return (gpBridgeBuffer = (BYTE*)VirtualAlloc(NULL, MAX_HOOKS*MAX_HOOK_BRIDGE_SIZE,
												 MEM_COMMIT, PAGE_EXECUTE_READWRITE)) != NULL;
}

// ----------------------------------------------------------------------------
PHOOK_INFO GetHookInfo(ULONG_PTR Function)
{
	PHOOK_INFO pInfo = NULL;

	for( UINT h = 0; h < gHooksCount; h++ )
	{
		if( gHookInfo[h].Function == Function )
		{
			pInfo = &gHookInfo[h];
			break;
		}
	}

	return pInfo;
}

// ----------------------------------------------------------------------------
PHOOK_INFO GetHookInfo(ULONG_PTR* Next)
{
	PHOOK_INFO pInfo = NULL;

	for( UINT h = 0; h < gHooksCount; h++ )
	{
		if( gHookInfo[h].Next == Next )
		{
			pInfo = &gHookInfo[h];
			break;
		}
	}

	return pInfo;
}

// ----------------------------------------------------------------------------
inline UINT GetJumpSize(ULONG_PTR PosA, ULONG_PTR PosB)
{
#ifdef _HOOKRELJMP
	ULONG_PTR res = max(PosA, PosB) - min(PosA, PosB);

	if( res <= (ULONG_PTR)0x7FFF0000 )
		return 5; // jmp rel
#endif
	return JUMP_WORST; // jmp [xxx] + addr
}

// ----------------------------------------------------------------------------
bool WriteJump(ULONG_PTR pAddress, ULONG_PTR JumpTo)
{
	DWORD oldProtect = 0;
	bool  okay       = VirtualProtect((PVOID)pAddress, JUMP_WORST, PAGE_EXECUTE_READWRITE, &oldProtect) == TRUE;

	if( okay )
	{
		BYTE* pCur = (BYTE*)pAddress;

#ifdef _HOOKRELJMP

		if( GetJumpSize(pAddress, JumpTo) < JUMP_WORST )
		{
			*pCur = 0xE9; // jmp rel
			LONG_PTR RelAddr = (LONG_PTR)((BYTE*)JumpTo - (pCur+5));
			memcpy(++pCur, &RelAddr, sizeof(DWORD));
		}
		else
#endif
		{
#if   defined(_M_IX86)
			*pCur               =  0xff; // jmp [addr]
			*(++pCur)           =  0x25;
			pCur++;
			*((DWORD*)pCur)     = (DWORD)(((ULONG_PTR)pCur) + sizeof(DWORD));
			pCur               +=  sizeof(DWORD);
			*((ULONG_PTR*)pCur) =  JumpTo;
#elif defined(_M_AMD64)
			*pCur               =  0xff; // jmp [rip+addr]
			*(++pCur)           =  0x25;
			*((DWORD*)++pCur)   =  0;    // addr = 0
			pCur               +=  sizeof(DWORD);
			*((ULONG_PTR*)pCur) =  JumpTo;
#endif
		}

		if( oldProtect )
		{
			DWORD  buf = 0; // necessary otherwise the function fails
			okay = VirtualProtect((PVOID)pAddress, JUMP_WORST, oldProtect, &buf) == TRUE;
		}
	}

	return okay;
}

// ----------------------------------------------------------------------------
void encodeAddr(BYTE* addr, const LONG_PTR& ptr, BYTE size)
{
#if   defined(_M_IX86)
	BYTE*  src = (BYTE*)&ptr + 4 - size;
#elif defined(_M_AMD64)
	BYTE*  src = (BYTE*)&ptr + 8 - size;
#endif
	memcpy(addr,  src,   size);
}

// ----------------------------------------------------------------------------
LONG_PTR decodeAddr(const BYTE* addr, BYTE size)
{
	LONG_PTR ptr =  0;
#if   defined(_M_IX86)
	BYTE*    dst = (BYTE*)&ptr + 4 - size;
#elif defined(_M_AMD64)
	BYTE*    dst = (BYTE*)&ptr + 8 - size;
#endif
	memcpy  (dst,   addr,  size);
	return   ptr;
}

// ----------------------------------------------------------------------------
ULONG_PTR CreateBridge(ULONG_PTR Function, const UINT JumpSize)
{
	if( !gpBridgeBuffer || !Function || !JumpSize )
		return (ULONG_PTR)NULL;

	_DecodeResult res;
	_DecodedInst  daInsts[50];
	unsigned int  daInstsCount = 0;

#if   defined(_M_IX86)
	_DecodeType   dt           = Decode32Bits;
#elif defined(_M_AMD64)
	_DecodeType   dt           = Decode64Bits;
#endif

	res = distorm_decode(
			0,                     // offset for buffer
			(const BYTE*)Function, // buffer to disassemble
			50,                    // function size (# of bytes to disassemble)
			dt,                    // x86 or x64 flag
			daInsts,               // decoded instructions array
			SIZEOF(daInsts),       // decoded instructions array size
			&daInstsCount);        // # of instructions disassembled

	if( res == DECRES_INPUTERR )
		return (ULONG_PTR)NULL;

	BYTE  instrSize;
	BYTE* pBridgeCur;                                     // current bridge instr addr
	DWORD CodeSize   =  0;                                // # of decoded code bytes
	UINT  BridgeSize =  0;                                // current bridge code size
	BYTE* pBridge    =  gpBridgeBuffer + gBridgeBuffSize; // current bridge start addr
	BYTE* pCurInstr  = (BYTE*)Function;                   // current decode instr
	UINT  di         =  0;

#if defined(_LOGHOOKS) && defined(GIVE_DECODE_STRS)
	char      msg[1024], hex[128];
	_snprintf(msg, SIZEOF(msg), "***** original asm to be overlayed with a %d byte jump", JumpSize);
	LOGANY   (msg,  true);
#endif

	for( di = 0; di  <   daInstsCount; di++ )
	{
		pBridgeCur    =  gpBridgeBuffer + gBridgeBuffSize;

		if( CodeSize >=  JumpSize ) break;

		pCurInstr     = (BYTE*)Function + CodeSize;
		instrSize     =  daInsts[di].size;

#if defined(_LOGHOOKS) && defined(GIVE_DECODE_STRS)
		_snprintf(msg, SIZEOF(msg), "    %08.8p    %s    %s    ; hex=(%s)",
				  pCurInstr, daInsts[di].mnemonic.p, daInsts[di].operands.p,
				  str::toHex(hex, pCurInstr, instrSize));
		LOGANY (msg, true);
#endif

/*		// This is an sample attempt of handling a jump.
		// It works, but it converts the jz to jmp since no code was written
		// for writing conditional jumps.

		if( *pCurInstr == 0x74 ) // jz near
		{
			ULONG_PTR Dest = (CodeSize + Function) + (char)pCurInstr[1];

//			WriteJump(&gpBridgeBuffer[gBridgeBuffSize], Dest);
			WriteJump(pBridgeCur, Dest);

			gBridgeBuffSize += JumpSize;
		}
		else*/
//		if( *pCurInstr == 0xE8 )  // call near (relative address - 2 or 4 byte target)

		// TODO: there are a lot more opcodes that use relative addressing that also
		// need to be eventually addressed (mostly different conditional jumps but
		// also some loop related as well)

		// TODO: need to address possibility of not being able to do a simple replace
		// of a 1 or 2 byte relative address, since the bridge will probably be out of
		// reach relatively speaking

		// TODO: need to handle 64 bit addressing via 0x48 REX.W and other REX.? prefixes

		if( *pCurInstr == 0xE8 || *pCurInstr == 0xE9 ) // CALL or JMP with 2 or 4 byte relative target address
		{
			if( instrSize == 5 )
			{
				LOGANY("***** Fixup required for the relative addressed 5 byte CALL or JMP *****", true);

				 LONG_PTR rTargAddr    =  decodeAddr(pCurInstr +  1, instrSize-1);
				ULONG_PTR pNxtInstr    = (ULONG_PTR)(pCurInstr +  instrSize);
				ULONG_PTR pCallTarg    = (ULONG_PTR)(pNxtInstr +  rTargAddr);
				ULONG_PTR pCurInstrNew = (ULONG_PTR) pBridgeCur;
				ULONG_PTR pNxtInstrNew =  pCurInstrNew         +  instrSize;
				 LONG_PTR rTargAddrNew = ( LONG_PTR) pCallTarg - (LONG_PTR)pNxtInstrNew;

#if defined(_LOGHOOKS) && defined(GIVE_DECODE_STRS)
				_snprintf(msg, SIZEOF(msg), "rTargAddr:    %08.8p", rTargAddr);    LOGANY(msg, true);
				_snprintf(msg, SIZEOF(msg), "pNxtInstr:    %08.8p", pNxtInstr);    LOGANY(msg, true);
				_snprintf(msg, SIZEOF(msg), "pCallTarg:    %08.8p", pCallTarg);    LOGANY(msg, true);
				_snprintf(msg, SIZEOF(msg), "pCurInstrNew: %08.8p", pCurInstrNew); LOGANY(msg, true);
				_snprintf(msg, SIZEOF(msg), "pNxtInstrNew: %08.8p", pNxtInstrNew); LOGANY(msg, true);
				_snprintf(msg, SIZEOF(msg), "rTargAddrNew: %08.8p", rTargAddrNew); LOGANY(msg, true);
#endif
				*pBridgeCur = *pCurInstr;                            // opcode

				encodeAddr(pBridgeCur+1, rTargAddrNew, instrSize-1); // bridge instr EIP relative addr

				gBridgeBuffSize += instrSize;
				BridgeSize      += instrSize;
			}
		}
		else
		{
			memcpy(pBridgeCur, pCurInstr, instrSize);
			gBridgeBuffSize += instrSize;
			BridgeSize      += instrSize;
		}

		CodeSize += instrSize; // # of decoded code bytes
	}

#if defined(_LOGHOOKS) && defined(GIVE_DECODE_STRS)
	LOGANY ("*****", true);
#endif

	if( CodeSize < JumpSize )
	{
		pBridge  = NULL;
	}
	else
	if( pBridge )
	{
		if( WriteJump((ULONG_PTR)pBridgeCur, Function+CodeSize) )
		{
			UINT JumpSize    = GetJumpSize((ULONG_PTR)pBridgeCur, Function+CodeSize);
			gBridgeBuffSize += JumpSize;
			BridgeSize      += JumpSize;

#if defined(_LOGHOOKS) && defined(GIVE_DECODE_STRS)
			res = distorm_decode(0, pBridge, BridgeSize, dt, daInsts, SIZEOF(daInsts), &daInstsCount);

			if( res != DECRES_INPUTERR )
			{
				_snprintf(msg, SIZEOF(msg), "***** bridge asm of %d instructions (%d bytes)", daInstsCount, BridgeSize);
				LOGANY   (msg, true);

				CodeSize = 0;

				for( di  = 0; di < daInstsCount; di++ )
				{
					pCurInstr = pBridge + CodeSize;
					instrSize = daInsts[di].size;

					_snprintf(msg, SIZEOF(msg), "    %08.8p    %s    %s    ; hex=(%s)",
							  pCurInstr, daInsts[di].mnemonic.p, daInsts[di].operands.p,
							  str::toHex(hex, pCurInstr, instrSize));
					LOGANY   (msg, true);

					CodeSize += instrSize;
				}

				LOGANY ("*****", true);
			}
#endif
		}
		else
		{
			pBridge = NULL;
		}
	}

	return (ULONG_PTR)pBridge;
}

// ----------------------------------------------------------------------------
int HookFunction(ULONG_PTR Function, ULONG_PTR Hook, ULONG_PTR* pNext)
{
	if( !Function || !Hook || !pNext )     return 1;

	// Check if the original function has already been hooked by the given hook function.
	// If so, no disassembling is necessary since the previous bridge still applies.

	HOOK_INFO* pInfo = GetHookInfo(Function);

	if( pInfo )
	{
		*pInfo->Next = Hook;          // have the previous hook call this new one
		*pNext       = pInfo->Bridge; // have this hook call the bridge
		return 0;
	}

	if( gHooksCount   >=  MAX_HOOKS )      return 3;

	ULONG_PTR pBridge  =  CreateBridge(Function, GetJumpSize(Function, Hook));
	if(       pBridge == (ULONG_PTR)NULL ) return 4;

	gHookInfo[gHooksCount].Function = Function;
	gHookInfo[gHooksCount].Bridge   = pBridge;
	gHookInfo[gHooksCount].Next     = pNext;

	*pNext = pBridge;

	gHooksCount++;

	// don't really want to suspend other threads, so do this for now

	// TODO: take care of situation where other thread(s) may be executing
	// instruction(s) about to be overwritten - need to step those thread(s)
	// through each instruction until they're past that point

	HANDLE hThread  = GetCurrentThread();
	int    priority = GetThreadPriority(hThread);

	SetThreadPriority(hThread, THREAD_PRIORITY_TIME_CRITICAL);

	bool   okay = WriteJump(Function, Hook);

	SetThreadPriority(hThread, priority);

	return okay ? 0 : 5;
}

// ----------------------------------------------------------------------------
void UnhookFunction(ULONG_PTR* Next)
{
	// Only previously hooked functions can be unhooked.

	HOOK_INFO* pInfo = GetHookInfo(Next);

	if( pInfo )
	{
		// Replaces the hook jump with a jump to the bridge. This doesn't
		// completely unhook things since the original bytes aren't restored.

		WriteJump(pInfo->Function, pInfo->Bridge);
	}
}

#if defined(_LOGHOOKS) && defined(GIVE_DECODE_STRS)
// ----------------------------------------------------------------------------
void LogDisasm(const BYTE* pCode, UINT codeLen)
{
	_DecodedInst daInsts[50];
	unsigned int daInstsCount = 0;

#if   defined(_M_IX86)
	_DecodeType  dt           = Decode32Bits;
	const int    psz          = 8;
#elif defined(_M_AMD64)
	_DecodeType  dt           = Decode64Bits;
	const int    psz          = 16;
#endif

	_DecodeResult res = distorm_decode(0, pCode, codeLen, dt, daInsts, SIZEOF(daInsts), &daInstsCount);

	if( res != DECRES_INPUTERR )
	{
		char      msg[1024],  hex[128];
		_snprintf(msg, SIZEOF(msg), "***** code asm of %d instructions (%d bytes)", daInstsCount, codeLen);
		LOGANY   (msg, true);

		const BYTE* pCurInstr;
		BYTE        instrSize;
		UINT        codeSize = 0;

		for( UINT di  = 0; di < daInstsCount; di++ )
		{
			pCurInstr = pCode + codeSize;
			instrSize = daInsts[di].size;

			_snprintf(msg, SIZEOF(msg), "    %0*.*p    %s    %s    ; hex=(%s)",
					  psz, psz, pCurInstr, daInsts[di].mnemonic.p, daInsts[di].operands.p,
					  str::toHex(hex, pCurInstr, instrSize));
			LOGANY   (msg, true);

			codeSize += instrSize;
		}

		LOGANY ("*****", true);
	}
}
#endif

} // NtHookEngine namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool HookLibAPI(LPCSTR module, LPCSTR func, ULONG_PTR pCallback, ULONG_PTR* pNextHook)
{
	gHookWant++;

	HMODULE   hLib  =  GetModuleHandleA(module);
	hLib            = !hLib && gHookNoDelay ? LoadLibrary(module) : hLib;
	ULONG_PTR pAPIF = (ULONG_PTR)GetProcAddress(hLib, func+3);
	int       err   =  NtHookEngine::HookFunction(pAPIF, pCallback, pNextHook);
	bool      ret   =  err == 0;

	if( ret )
	{
		gHookOkay++;
	}
	else
	{
		if(  pNextHook )
			*pNextHook = pAPIF; // direct call to api function if hooking failed

		CHAR   modn[1024], mode[1024], name[1024];
		_splitpath(module, NULL, NULL, modn, mode);
		strcpy(name, modn);
		strcat(name, "::");
		strcat(name, func+3);
		strcat(modn, mode);

		if( pAPIF )
		{
//			gHookFailList.push_back(name);
			HookFail  hf;
			hf.name = name;
			hf.rc   = 1;

			gHookFailList.push_back(hf);
		}
		else
		{
			HookToDo   htd;
			htd.module = CharToWChar(modn);
			htd.func   = func;
			htd.name   = name;
			htd.hook   = pCallback;
			htd.next   = pNextHook;
			htd.hooked = 0;

			gHookToDoList.push_back(htd);
		}
	}

#ifdef _LOGBUILD
	CHAR      msg[1024];
	_snprintf(msg, SIZEOF(msg), "** %s hook set=%s", func, ret ? "yes" : "no");
	LogIt    (msg, (HKEY)NULL, (LPCSTR)NULL, true);
#endif

	return  ret;
}

// ----------------------------------------------------------------------------
inline void UnhookAPI(ULONG_PTR* pNextHook)
{
//	NtHookEngine::UnhookFunction(pNextHook);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define APIHOOKERA    "NtHookEngine"
#define APIHOOKERW   L"NtHookEngine"
#define HOOKFNC(func)(__stdcall *apif##func)
#define HOOKAPI(hapi, rapi, prfx) hapi = NULL; LPCSTR sz##rapi = prfx#rapi
#define APIHOOK(hapi, rapi)       hapi = NULL

#define HOOKCDE(fn) FALSE
#define UNHKCDE(fn) FALSE

#define HOOKADV(fn, tfn)    HookLibAPI("advapi32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKCTL(fn, tfn)    HookLibAPI("comctl32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKDX9(fn, tfn)    HookLibAPI("d3d9.dll",     tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKDLG(fn, tfn)    HookLibAPI("comdlg32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKGDI(fn, tfn)    HookLibAPI("gdi32.dll",    tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKKER(fn, tfn)    HookLibAPI("kernel32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKLZW(fn, tfn)    HookLibAPI("lz32.dll",     tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKMSI(fn, tfn)    HookLibAPI("msi.dll",      tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKNTD(fn, tfn)    HookLibAPI("ntdll.dll",    tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKOLA(fn, tfn)    HookLibAPI("oleaut32.dll", tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKOLE(fn, tfn)    HookLibAPI("ole32.dll",    tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKSHL(fn, tfn)    HookLibAPI("shell32.dll",  tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKSLW(fn, tfn)    HookLibAPI("shlwapi.dll",  tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKUSR(fn, tfn)    HookLibAPI("user32.dll",   tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKVER(fn, tfn)    HookLibAPI("version.dll",  tfn, (ULONG_PTR)hook##fn, (ULONG_PTR*)&apif##fn)
#define HOOKEND(fn)         UnhookAPI((ULONG_PTR*)&apif##fn)

#define ADVHOOK(fn)         if( MakeHook(sz##fn) ) HOOKADV(fn, sz##fn)
#define DLGHOOK(fn)         if( MakeHook(sz##fn) ) HOOKDLG(fn, sz##fn)
#define GDIHOOK(fn)         if( MakeHook(sz##fn) ) HOOKGDI(fn, sz##fn)
#define KERHOOK(fn)         if( MakeHook(sz##fn) ) HOOKKER(fn, sz##fn)
#define LZWHOOK(fn)         if( MakeHook(sz##fn) ) HOOKLZW(fn, sz##fn)
#define MSIHOOK(fn)         if( MakeHook(sz##fn) ) HOOKMSI(fn, sz##fn)
#define NTDHOOK(fn)         if( MakeHook(sz##fn) ) HOOKNTD(fn, sz##fn)
#define OLAHOOK(fn)         if( MakeHook(sz##fn) ) HOOKOLA(fn, sz##fn)
#define OLEHOOK(fn)         if( MakeHook(sz##fn) ) HOOKOLE(fn, sz##fn)
#define SHLHOOK(fn)         if( MakeHook(sz##fn) ) HOOKSHL(fn, sz##fn)
#define USRHOOK(fn)         if( MakeHook(sz##fn) ) HOOKUSR(fn, sz##fn)
#define VERHOOK(fn)         if( MakeHook(sz##fn) ) HOOKVER(fn, sz##fn)
#define ENDHOOK(fn)         if( MakeHook(sz##fn) ) HOOKEND(fn)

#define ADVHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKADV(fn, sz##fn)
#define DLGHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKDLG(fn, sz##fn)
#define GDIHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKGDI(fn, sz##fn)
#define KERHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKKER(fn, sz##fn)
#define LZWHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKLZW(fn, sz##fn)
#define MSIHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKMSI(fn, sz##fn)
#define NTDHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKNTD(fn, sz##fn)
#define SHLHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKSHL(fn, sz##fn)
#define USRHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKUSR(fn, sz##fn)
#define VERHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKVER(fn, sz##fn)
#define ENDHKMD(fn, mod)             if( MakeHook(sz##fn, mod) ) HOOKEND(fn)

namespace NtHookEngine
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HOOKAPI(HINS HOOKFNC(LoadLibraryExW)(LPCWSTR fileName, HANDLE hFile, DWORD flags), LoadLibraryExW, "lib");

HINSTANCE __stdcall hookLoadLibraryExW(LPCWSTR fileName, HANDLE hFile, DWORD flags)
{
	HINSTANCE ret = apifLoadLibraryExW(fileName, hFile, flags);

	if( ret && flags != DONT_RESOLVE_DLL_REFERENCES && flags != LOAD_LIBRARY_AS_DATAFILE )
	{
		gHookLock.Lock();

		if( gHookToDoList.size() )
		{
			ULONG_PTR pAPIF;
			bool      okay;

			for( size_t f = 0; f < gHookToDoList.size(); f++ )
			{
				if( !gHookToDoList[f].hooked )
				{
					HMODULE hModule = GetModuleHandleW(gHookToDoList[f].module.c_str());
#ifdef _LOGBUILD
					{
					CHAR      msg[1024];
					_snprintf(msg, SIZEOF(msg), "** %s delayed hook now=%s", gHookToDoList[f].func.c_str(), hModule != NULL ? "yes" : "no");
					LogIt    (msg, (HKEY)NULL, (LPCSTR)NULL, true);
					}
#endif
					pAPIF = 0;
					okay  = false;

					if( hModule )
					{
						pAPIF = (ULONG_PTR)GetProcAddress(hModule, gHookToDoList[f].func.c_str()+3);
						okay  =  NtHookEngine::HookFunction(pAPIF, gHookToDoList[f].hook, gHookToDoList[f].next) == 0;

						gHookToDoList[f].hooked = okay ? 1 : 2;

						if( okay )
							gHookOkay++;
					}
#ifdef _LOGBUILD
					{
					CHAR      msg[1024];
					_snprintf(msg, SIZEOF(msg), "** %s delayed hook set=%s", gHookToDoList[f].func.c_str(), okay ? "yes" : "no");
					LogIt    (msg, (HKEY)NULL, (LPCSTR)NULL, true);
					}
#endif
				}
			}
		}

		gHookLock.Unlock();
	}

	return ret;
}

}; // NtHookEngine namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void HookLibInit(HMODULE hDLL, bool& exitProcess)
{
	DWORD osVersion =  GetVersion();
	DWORD osVersMaj = (DWORD)(LOBYTE(LOWORD(osVersion)));
	DWORD osVersMin = (DWORD)(HIBYTE(LOWORD(osVersion)));
//	gHookNoDelay    =  osVersMaj > 6 || (osVersMaj == 6 && osVersMin > 0);
	gHookNoDelay    =  true;

#ifdef _LOGBUILD
	gHookNoDelay    =  true;
#endif

	if( NtHookEngine::Init() )
	{
		HMODULE   hLib  =  GetModuleHandleA("kernel32.dll");
		ULONG_PTR pAPIF = (ULONG_PTR)GetProcAddress(hLib, "LoadLibraryExW");
		bool      ret   =  NtHookEngine::HookFunction(pAPIF,
								(ULONG_PTR)  NtHookEngine::hookLoadLibraryExW,
								(ULONG_PTR*)&NtHookEngine::apifLoadLibraryExW) == 0;
	}
}

// ----------------------------------------------------------------------------
inline void HookLibExit()
{
}

// ----------------------------------------------------------------------------
void HookLibHookBeg(bool reduceMCH)
{
	NtHookEngine::gHookLock.Lock();
}

// ----------------------------------------------------------------------------
void HookLibHookEnd(bool reduceMCH)
{
	NtHookEngine::gHookLock.Unlock();
}

// ----------------------------------------------------------------------------
void HookLibUnHook()
{
}

// ----------------------------------------------------------------------------
fnline HMODULE HookLibGetCaller()
{
	return NULL;
}

// ----------------------------------------------------------------------------
void UnInjectDLLs(HANDLE hProcess)
{
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int InjectDLLsA(LPCSTR dllPath, HANDLE hProcess, HANDLE hThread, bool check=true)
{
	int  ret   = 0;
	BOOL okayD = InjectDLLIntoProcess2(hProcess, hThread, dllPath);

	if( !check || (check && okayD) )
	{
//		if( (flags & CREATE_SUSPENDED) != CREATE_SUSPENDED )
//		if( hThread )
//			ResumeThread(hThread);

		LOGMIS("successfully injected librarys", dllPath, true);
	}
	else
		ret = 3; // can't inject library into process

	if( ret )
	{
		LOGMIS("failed to inject librarys", dllPath, true);
		TerminateProcess(hProcess, 0);
	}

	return ret;
}

// ----------------------------------------------------------------------------
int InjectDLLsW(LPCWSTR dllPath, HANDLE hProcess, HANDLE hThread, bool check=true)
{
	int     ret      = 0;
//	astring dllPathA = WCharToChar(dllPath, 0);
//	BOOL    okayD    = InjectDLLIntoProcess2(hProcess, hThread, dllPathA.c_str());
	BOOL    okayD    = InjectDLLIntoProcess2(hProcess, hThread, dllPath);

	if( !check || (check && okayD) )
	{
//		if( (flags & CREATE_SUSPENDED) != CREATE_SUSPENDED )
//		if( hThread )
//			ResumeThread(hThread);

		LOGMIS("successfully injected librarys", dllPath, true);
	}
	else
		ret = 3; // can't inject library into process

	if( ret )
	{
		LOGMIS("failed to inject librarys", dllPath, true);
		TerminateProcess(hProcess, 0);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CreateProcessWithDLLA(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCA RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeA(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsA(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessWithDLLW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCW RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeW(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsW(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLA(HANDLE hUser, LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCAUA RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeA(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsA(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLW(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCAUW RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeW(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsW(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEInject(HANDLE hProcess, HANDLE hThread)
{
//	bool ok = InjectDLLIntoProcess2(hProcess, hThread, gadllPath);
	bool ok = InjectDLLIntoProcess2(hProcess, hThread, gwdllPath);
	if(  ok ) return 0;

	TerminateProcess(hProcess, 0);
	return 3;
}

// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEUnject(HANDLE hProcess)
{
/*
NOTE: Used this, along with my disasm app, to figure out what the injector's byte
      code needed to be for 64 bit gcc builds.
	  It looks like the path parm needs to be loaded into rcx and the LoadLibraryW
	  api function address needs to be loaded into rax and then rax is called.

#if defined(__MINGW32__) && defined(_M_AMD64)
	typedef HINSTANCE (__stdcall *tdLoadLibraryW)(LPCWSTR path);
	tdLoadLibraryW loadLibraryW  = (tdLoadLibraryW)GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryW");
	LPCWSTR        libraryString = L"C:\\Users\\me\\Desktop\\JauntePE067Nightly\\Toolbox\\Quickie\\JPE\\jauntePE64.dll";
	loadLibraryW  (libraryString);
#endif
*/
	return 0;
}

#endif // _USENTHOOKENGINE

#ifdef _USEDETOURS
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma warning(disable:4100) // trampolines don't use formal parameters

#include <detours.h>
#pragma comment(lib,    "delayimp")
#pragma comment(lib,    "comdlg32")
#pragma comment(lib,    "gdi32")
#pragma comment(lib,    "lz32")
#pragma comment(lib,    "msi")
#pragma comment(lib,    "shell32")
#pragma comment(lib,    "version")
#pragma comment(linker, "/delayload:comdlg32.dll")
#pragma comment(linker, "/delayload:gdi32.dll")
#pragma comment(linker, "/delayload:lz32.dll")
#pragma comment(linker, "/delayload:msi.dll")
#pragma comment(linker, "/delayload:shell32.dll")
#pragma comment(linker, "/delayload:version.dll")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define APIHOOKERA          "detours"
#define APIHOOKERW         L"detours"
#define HOOKFNC(fn)         __stdcall apif##fn
#define HOOKAPI(hapi, rapi, prfx) LPCSTR sz##rapi = ##prfx#rapi; DETOUR_TRAMPOLINE(hapi, rapi)

#define HOOKCDE(fn)         DetourFunctionWithTrampoline((PBYTE)code##fn, (PBYTE)hook##fn)
#define UNHKCDE(fn)         DetourRemove((PBYTE)code##fn, (PBYTE)hook##fn)

#define HOOKADV(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKCTL(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKDLG(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKGDI(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKKER(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKLZW(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKMSI(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKNTD(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKOLA(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKOLE(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKSHL(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKSLW(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKUSR(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKVER(fn, tfn)    DetourFunctionWithTrampoline((PBYTE)apif##fn, (PBYTE)hook##fn)
#define HOOKEND(fn)         DetourRemove((PBYTE)apif##fn, (PBYTE)hook##fn)

#define ADVHOOK(fn)         if( MakeHook(sz##fn) ) HOOKADV(fn, sz##fn)
#define DLGHOOK(fn)         if( MakeHook(sz##fn) ) HOOKDLG(fn, sz##fn)
#define GDIHOOK(fn)         if( MakeHook(sz##fn) ) HOOKGDI(fn, sz##fn)
#define KERHOOK(fn)         if( MakeHook(sz##fn) ) HOOKKER(fn, sz##fn)
#define LZWHOOK(fn)         if( MakeHook(sz##fn) ) HOOKLZW(fn, sz##fn)
#define MSIHOOK(fn)         if( MakeHook(sz##fn) ) HOOKMSI(fn, sz##fn)
#define NTDHOOK(fn)         if( MakeHook(sz##fn) ) HOOKNTD(fn, sz##fn)
#define OLAHOOK(fn)         if( MakeHook(sz##fn) ) HOOKOLA(fn, sz##fn)
#define OLEHOOK(fn)         if( MakeHook(sz##fn) ) HOOKOLE(fn, sz##fn)
#define SHLHOOK(fn)         if( MakeHook(sz##fn) ) HOOKSHL(fn, sz##fn)
#define USRHOOK(fn)         if( MakeHook(sz##fn) ) HOOKUSR(fn, sz##fn)
#define VERHOOK(fn)         if( MakeHook(sz##fn) ) HOOKVER(fn, sz##fn)
#define ENDHOOK(fn)         if( MakeHook(sz##fn) ) HOOKEND(fn)

#define ADVHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKADV(fn, sz##fn)
#define DLGHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKDLG(fn, sz##fn)
#define GDIHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKGDI(fn, sz##fn)
#define KERHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKKER(fn, sz##fn)
#define LZWHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKLZW(fn, sz##fn)
#define MSIHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKMSI(fn, sz##fn)
#define NTDHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKNTD(fn, sz##fn)
#define SHLHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKSHL(fn, sz##fn)
#define USRHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKUSR(fn, sz##fn)
#define VERHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKVER(fn, sz##fn)
#define ENDHKMD(fn, mod)             if( MakeHook(sz##fn, mod) ) HOOKEND(fn)

inline   void    HookLibInit(HMODULE hDLL, bool& exitProcess) {}
inline   void    HookLibExit()                                {}

inline   void    HookLibHookBeg  (bool reduceMCH) {}
inline   void    HookLibHookEnd  (bool reduceMCH) {}
inline   void    HookLibUnHook   ()               {}
fnline   HMODULE HookLibGetCaller()               { return NULL; }

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CreateProcessWithDLLA(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCA RealCreateProcess, bool inject)
{
	return DetourCreateProcessWithDllA(
		appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi,
		dllPath, RealCreateProcess) == TRUE;
}

// ----------------------------------------------------------------------------
bool CreateProcessWithDLLW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCW RealCreateProcess, bool inject)
{
	return DetourCreateProcessWithDllW(
		appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi,
		dllPath, RealCreateProcess) == TRUE;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLA(HANDLE hUser, LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCAUA RealCreateProcess, bool inject)
{
	return CreateProcessWithDLLA(appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi, dllPath, NULL, inject);
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLW(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCAUW RealCreateProcess, bool inject)
{
	return CreateProcessWithDLLW(appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi, dllPath, NULL, inject);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEInject(HANDLE hProcess)
//int __stdcall WINAPI JPEInject(HANDLE hProcess, HANDLE hThread)
{
	TerminateProcess(hProcess, 0);
	return 3;
}

// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEUnject(HANDLE hProcess)
{
	return 0;
}

// ----------------------------------------------------------------------------
VOID NullExport()
{
}
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#endif // _USEDETOURS

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <jpeMCH.h>
#pragma  comment(lib, "jpeMCH")
#define  MCHFILEA     "jpemch.dll" // must be in lowercase

#define  REDUCEMCH // an attempt to reduce some unnecessary MCH resource overhead

#define  APIHOOKERA   "jpeMCH"
#define  APIHOOKERW  L"jpeMCH"
#define  HOOKFNC(fn)  (__stdcall *apif##fn)
#define  HOOKAPI(hapi, rapi, prfx) hapi = NULL

inline   void    HookLibInit(HMODULE hDLL, bool& exitProcess) {}
inline   void    HookLibExit()                                {}

inline   void    HookLibHookBeg  (bool reduceMCH) { JPEHookBeg(reduceMCH); }
inline   void    HookLibHookEnd  (bool reduceMCH) { JPEHookEnd(reduceMCH); }
inline   void    HookLibUnHook   ()               { /*JPEUnHook ();*/ }
fnline   HMODULE HookLibGetCaller()               { return JPEHookGetCaller(); }

// ----------------------------------------------------------------------------
bool CreateProcessWithDLLA(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCA RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeA(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsA(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessWithDLLW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCW RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeW(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsW(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLA(HANDLE hUser, LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCAUA RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeA(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsA(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLW(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCAUW RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeW(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsW(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#endif // _USEJPEMCH

#ifdef _USEMADCHOOK
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _USEMCHDLL
#include <madCHookDLL.h>
#define  APIHOOKERA   "madCHookDLL"
#define  APIHOOKERW  L"madCHookDLL"
#pragma  comment(lib, "madCHookDLL")
#define  MCHNAMEA     "madCHook.dll"
#define  MCHNAMEW    L"madCHook.dll"
#define  MCHFILEA     "madchook.dll" // must be in lowercase
#else
#include <madCHook.h>
#define  APIHOOKERA   "madCHook"
#define  APIHOOKERW  L"madCHook"
#pragma  comment(lib, "madCHook")
#pragma  comment(lib, "oleaut32")    // only needed for static library

#endif

#ifdef _USEMCHPTRS
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#undef   APIHOOKERA
#undef   APIHOOKERW
#define  APIHOOKERA   "mchDLLPtrs"
#define  APIHOOKERW  L"mchDLLPtrs"

typedef VOID (__stdcall *pAutoUnhook)      (HINSTANCE hInstDLL);
typedef VOID (__stdcall *pCollectHooks)    ();
typedef VOID (__stdcall *pFlushHooks)      ();
typedef HMOD (__stdcall *pGetCallingModule)();
typedef BOOL (__stdcall *pHookAPI)         (LPCSTR    module,   LPCSTR  funcName,    PVOID pCallbackFunc, PVOID* pNextHook, DWORD flags);
typedef BOOL (__stdcall *pInjectLibraryA)  (HANDLE    hProcess, LPCSTR  libFileName, DWORD timeOut);
typedef BOOL (__stdcall *pInjectLibraryW)  (HANDLE    hProcess, LPCWSTR libFileName, DWORD timeOut);
typedef BOOL (__stdcall *pUnhookAPI)       (PVOID*    pNextHook);
typedef BOOL (__stdcall *pUninjectLibraryA)(HANDLE    hProcess, LPCSTR  libFileName, DWORD timeOut);
typedef BOOL (__stdcall *pUninjectLibraryW)(HANDLE    hProcess, LPCWSTR libFileName, DWORD timeOut);

HMODULE           ghMCHDLL           = NULL;
pAutoUnhook       gpAutoUnhook       = NULL;
pCollectHooks     gpCollectHooks     = NULL;
pFlushHooks       gpFlushHooks       = NULL;
pGetCallingModule gpGetCallingModule = NULL;
pHookAPI          gpHookAPI          = NULL;
pInjectLibraryA   gpInjectLibraryA   = NULL;
pInjectLibraryW   gpInjectLibraryW   = NULL;
pUnhookAPI        gpUnhookAPI        = NULL;
pUninjectLibraryA gpUninjectLibraryA = NULL;
pUninjectLibraryW gpUninjectLibraryW = NULL;
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool HookLibAPI(LPCSTR module, LPCSTR func, PVOID pCallback, PVOID* pNextHook, DWORD flags)
{
	gHookWant++;

	bool ret = HookAPI(module, func+3, pCallback, pNextHook, flags) != FALSE;
	if(  ret ) gHookOkay++;
	else
	{
		astring hf =  astring(module) + "::" + func;
		gHookFailList.push_back(hf);
	}

#ifdef _LOGBUILD
	CHAR      msg[1024];
	_snprintf(msg, SIZEOF(msg), "** %s hook set=%s", func, ret ? "yes" : "no");
	LogIt    (msg, (HKEY)NULL, (LPCSTR)NULL, true);
#endif

	return ret;
}

// ----------------------------------------------------------------------------
#define HOOKFNC(func)(__stdcall *apif##func)
#define HOOKAPI(hapi, rapi, prfx) hapi = NULL; LPCSTR sz##rapi = prfx#rapi
#define APIHOOK(hapi, rapi)       hapi = NULL

#ifdef _USEMCHPTRS
#define MCHKAPI           gpHookAPI
#define MCUHAPI           gpUnhookAPI
#define MCHKCDE           gpHookCode
#define MCUHCDE           gpUnhookCode
#else
#define MCHKAPI             HookLibAPI
#define MCUHAPI             UnhookAPI
#define MCHKCDE             HookCode
#define MCUHCDE             UnhookCode
#endif

#define MCHFLAGS            0
//#define MCHFLAGS            NO_SAFE_UNHOOKING | NO_IMPROVED_SAFE_UNHOOKING

#define HOOKCDE(fn)         MCHKCDE(##fn, hook##fn, (PVOID*)&code##fn, NO_SAFE_UNHOOKING | NO_IMPROVED_SAFE_UNHOOKING)
#define UNHKCDE(fn)         MCUHCDE((PVOID*)&code##fn)

#define HOOKADV(fn, tfn)    MCHKAPI("advapi32.dll", tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKCTL(fn, tfn)    MCHKAPI("comctl32.dll", tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKDX9(fn, tfn)    MCHKAPI("d3d9.dll",     tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKDLG(fn, tfn)    MCHKAPI("comdlg32.dll", tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKGDI(fn, tfn)    MCHKAPI("gdi32.dll",    tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKKER(fn, tfn)    MCHKAPI("kernel32.dll", tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKLZW(fn, tfn)    MCHKAPI("lz32.dll",     tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKMSI(fn, tfn)    MCHKAPI("msi.dll",      tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKNTD(fn, tfn)    MCHKAPI("ntdll.dll",    tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKOLA(fn, tfn)    MCHKAPI("oleaut32.dll", tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKOLE(fn, tfn)    MCHKAPI("ole32.dll",    tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKSHL(fn, tfn)    MCHKAPI("shell32.dll",  tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKSLW(fn, tfn)    MCHKAPI("shlwapi.dll",  tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKUSR(fn, tfn)    MCHKAPI("user32.dll",   tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKVER(fn, tfn)    MCHKAPI("version.dll",  tfn, (PVOID)hook##fn, (PVOID*)&apif##fn, MCHFLAGS)
#define HOOKEND(fn)         MCUHAPI((PVOID*)&apif##fn)

#define ADVHOOK(fn)         if( MakeHook(sz##fn) ) HOOKADV(fn, sz##fn)
#define DLGHOOK(fn)         if( MakeHook(sz##fn) ) HOOKDLG(fn, sz##fn)
#define GDIHOOK(fn)         if( MakeHook(sz##fn) ) HOOKGDI(fn, sz##fn)
#define KERHOOK(fn)         if( MakeHook(sz##fn) ) HOOKKER(fn, sz##fn)
#define LZWHOOK(fn)         if( MakeHook(sz##fn) ) HOOKLZW(fn, sz##fn)
#define MSIHOOK(fn)         if( MakeHook(sz##fn) ) HOOKMSI(fn, sz##fn)
#define NTDHOOK(fn)         if( MakeHook(sz##fn) ) HOOKNTD(fn, sz##fn)
#define OLAHOOK(fn)         if( MakeHook(sz##fn) ) HOOKOLA(fn, sz##fn)
#define OLEHOOK(fn)         if( MakeHook(sz##fn) ) HOOKOLE(fn, sz##fn)
#define SHLHOOK(fn)         if( MakeHook(sz##fn) ) HOOKSHL(fn, sz##fn)
#define USRHOOK(fn)         if( MakeHook(sz##fn) ) HOOKUSR(fn, sz##fn)
#define VERHOOK(fn)         if( MakeHook(sz##fn) ) HOOKVER(fn, sz##fn)
#define ENDHOOK(fn)         if( MakeHook(sz##fn) ) HOOKEND(fn)

#define ADVHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKADV(fn, sz##fn)
#define DLGHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKDLG(fn, sz##fn)
#define GDIHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKGDI(fn, sz##fn)
#define KERHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKKER(fn, sz##fn)
#define LZWHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKLZW(fn, sz##fn)
#define MSIHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKMSI(fn, sz##fn)
#define NTDHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKNTD(fn, sz##fn)
#define SHLHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKSHL(fn, sz##fn)
#define USRHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKUSR(fn, sz##fn)
#define VERHKMD(fn, mod, ansi, init) if( MakeHook(sz##fn, mod, ansi, init) ) HOOKVER(fn, sz##fn)
#define ENDHKMD(fn, mod)             if( MakeHook(sz##fn, mod) ) HOOKEND(fn)

#define REDUCEMCH // an attempt to reduce some unnecessary MCH resource overhead

#ifdef  REDUCEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace apiHooksMCH
{

HOOKAPI(HANDLE HOOKFNC(CreateFileMappingA)(HANDLE hFile, LPSECURITY_ATTRIBUTES pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCSTR  name), CreateFileMappingA, "mch");
HOOKAPI(HANDLE HOOKFNC(CreateFileMappingW)(HANDLE hFile, LPSECURITY_ATTRIBUTES pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name), CreateFileMappingW, "mch");

#define MCHHOOKMP1A  "NamedBuffer, mAH, Process"
#define MCHHOOKMP1W L"NamedBuffer, mAH, Process"
#define MCHHOOKMP2A  "NamedBuffer, mix, Process"
#define MCHHOOKMP2W L"NamedBuffer, mix, Process"

std::vector<HANDLE>   gmchFileMaps;
bool                  gmchFileMapsIniting = true;

// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCSTR name)
{
	HANDLE ret = apifCreateFileMappingA(hFile, pSA, protect, maxSizeHigh, maxSizeLow, name);

	if( gmchFileMapsIniting && name && ret &&
		(strstr(name, MCHHOOKMP1A) != NULL || strstr(name, MCHHOOKMP2A) != NULL) )
	{
		gmchFileMaps.push_back(ret);
	}

	return ret;
}

// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileMappingW(HANDLE hFile, LPSECURITY_ATTRIBUTES pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name)
{
	HANDLE ret = apifCreateFileMappingW(hFile, pSA, protect, maxSizeHigh, maxSizeLow, name);

	if( gmchFileMapsIniting && name && ret &&
		(wcsstr(name, MCHHOOKMP1W) != NULL || wcsstr(name, MCHHOOKMP2W) != NULL) )
	{
		gmchFileMaps.push_back(ret);
	}

	return ret;
}

// ----------------------------------------------------------------------------
void ReduceMCHBeg()
{
	gmchFileMapsIniting = true;
	HOOKKER(CreateFileMappingA, szCreateFileMappingA);
	HOOKKER(CreateFileMappingW, szCreateFileMappingW);
}

// ----------------------------------------------------------------------------
void ReduceMCHEnd()
{
	gmchFileMapsIniting = false;
	HOOKEND(CreateFileMappingA);
	HOOKEND(CreateFileMappingW);

	for( size_t i = 0; i < gmchFileMaps.size(); i++ )
		ext::CloseHandle(gmchFileMaps[i]);

	gmchFileMaps.clear();
}

} // apiHooksMCH namespace

#else  // !REDUCEMCH

#define ReduceMCHBeg()
#define ReduceMCHEnd()

#endif // REDUCEMCH


#ifdef _USEMCHPTRS
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void HookLibInit(HMODULE hDLL, bool& exitProcess)
{
	HMODULE hJPELdr = GetModuleHandleA(DLLNAMEA);

	if( hJPELdr == hDLL ) // this is a normally-loaded module, i.e., via LoadLibrary
	{
//		MessageBoxA(NULL,
//					"Normally loaded JauntePE DLL.",
//					DLLNAMEA " Runtime Message",
//					MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);

		ghMCHDLL = GetModuleHandleA(MCHNAMEA);

		if( ghMCHDLL == NULL )
		{
			char drv[MAXPATH], dir[MAXPATH], dll[MAXPATH];
			_splitpath(gadllPath, drv, dir, NULL, NULL);
			_snprintf(dll, SIZEOF(dll), "%s%s" MCHNAMEA, drv, dir);
			ghMCHDLL = LoadLibrary(dll);
		}

		if( ghMCHDLL )
		{
			gpAutoUnhook       = (pAutoUnhook)      GetProcAddress(ghMCHDLL, "AutoUnhook");
			gpCollectHooks     = (pCollectHooks)    GetProcAddress(ghMCHDLL, "CollectHooks");
			gpFlushHooks       = (pFlushHooks)      GetProcAddress(ghMCHDLL, "FlushHooks");
			gpGetCallingModule = (pGetCallingModule)GetProcAddress(ghMCHDLL, "GetCallingModule");
			gpHookAPI          = (pHookAPI)         GetProcAddress(ghMCHDLL, "HookAPI");
			gpInjectLibraryA   = (pInjectLibraryA)  GetProcAddress(ghMCHDLL, "InjectLibraryA");
			gpInjectLibraryW   = (pInjectLibraryW)  GetProcAddress(ghMCHDLL, "InjectLibraryW");
			gpUnhookAPI        = (pUnhookAPI)       GetProcAddress(ghMCHDLL, "UnhookAPI");
			gpUninjectLibraryA = (pUninjectLibraryA)GetProcAddress(ghMCHDLL, "UninjectLibraryA");
			gpUninjectLibraryW = (pUninjectLibraryW)GetProcAddress(ghMCHDLL, "UninjectLibraryW");
		}
//		else
//			MessageBoxA(NULL,
//						"Failed to get the MadCHook DLL handle.",
//						DLLNAMEA " Runtime Error",
//						MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	}
	else // this is an in-memory-loaded module, i.e., via LoadMemoryLibrary
	{
//		MessageBoxA(NULL,
//					"In-memory loaded JauntePE DLL.",
//					DLLNAMEA " Runtime Message",
//					MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);

		typedef FARPROC (__stdcall *pGetResProcAddrA)(LPCSTR moduleName, LPCSTR name);
		pGetResProcAddrA gpGetResProcAddr = (pGetResProcAddrA)GetProcAddress(hJPELdr, "GetResProcAddrA");

		if( gpGetResProcAddr )
		{
			LPCSTR strModule   = "madCHook";
			gpAutoUnhook       = (pAutoUnhook)      gpGetResProcAddr(strModule, "AutoUnhook");
			gpCollectHooks     = (pCollectHooks)    gpGetResProcAddr(strModule, "CollectHooks");
			gpFlushHooks       = (pFlushHooks)      gpGetResProcAddr(strModule, "FlushHooks");
			gpGetCallingModule = (pGetCallingModule)gpGetResProcAddr(strModule, "GetCallingModule");
			gpHookAPI          = (pHookAPI)         gpGetResProcAddr(strModule, "HookAPI");
			gpInjectLibraryA   = (pInjectLibraryA)  gpGetResProcAddr(strModule, "InjectLibraryA");
			gpInjectLibraryW   = (pInjectLibraryW)  gpGetResProcAddr(strModule, "InjectLibraryW");
			gpUnhookAPI        = (pUnhookAPI)       gpGetResProcAddr(strModule, "UnhookAPI");
			gpUninjectLibraryA = (pUninjectLibraryA)gpGetResProcAddr(strModule, "UninjectLibraryA");
			gpUninjectLibraryW = (pUninjectLibraryW)gpGetResProcAddr(strModule, "UninjectLibraryW");
		}
//		else
//			MessageBoxA(NULL,
//						"Failed to get the GetResProcAddrA function address.",
//						DLLNAMEA " Runtime Error",
//						MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	}

	if( !gpAutoUnhook     || !gpCollectHooks   || !gpFlushHooks || !gpGetCallingModule || !gpHookAPI          ||
		!gpInjectLibraryA || !gpInjectLibraryW || !gpUnhookAPI  || !gpUninjectLibraryA || !gpUninjectLibraryW )
	{
		if( exitProcess == false )
		{
//			MessageBoxA(NULL,
//						"Unable to get the address of all the required MadCHook functions.\n\n"
//						"This application will now be terminated.",
//						DLLNAMEA " Runtime Error",
//						MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
			exitProcess =  true;
		}
	}
}

// ----------------------------------------------------------------------------
void HookLibExit()
{
	if( ghMCHDLL )
	{
		FreeLibrary(ghMCHDLL);
	}
}

// ----------------------------------------------------------------------------
void HookLibHookBeg(bool reduceMCH)
{
	InitializeMadCHook();
	gpCollectHooks();

//	if( reduceMCH )
//		ReduceMCHBeg();
}

// ----------------------------------------------------------------------------
void HookLibHookEnd(bool reduceMCH)
{
	gpFlushHooks();

//	if( reduceMCH )
//		ReduceMCHEnd();
}

// ----------------------------------------------------------------------------
void HookLibUnHook()
{
	gpAutoUnhook((HINSTANCE)-1);
}

// ----------------------------------------------------------------------------
fnline HMODULE HookLibGetCaller()
{
	return gpGetCallingModule();
}

// ----------------------------------------------------------------------------
void UnInjectDLLs(HANDLE hProcess)
{
	gpUninjectLibraryA(hProcess, gadllPath, 0);
/*
#ifdef _USEMCHDLL
	ByPassWFSBeg();
	CHAR mchPath[MAXPATH];
	GetModuleFileNameA(GetModuleHandleA(MCHNAMEA), mchPath, MAXPATH);
	ByPassWFSEnd();

	gpUninjectLibraryA(hProcess, mchPath, 0);
#endif*/
}

#else // !_USEMCHPTRS

// ----------------------------------------------------------------------------
inline void HookLibInit(HMODULE hDLL, bool& exitProcess)
{
}

// ----------------------------------------------------------------------------
inline void HookLibExit()
{
}

// ----------------------------------------------------------------------------
void HookLibHookBeg(bool reduceMCH)
{
	InitializeMadCHook();
	CollectHooks();

#ifdef _USEMCHDLL
#else
	if( reduceMCH )
		apiHooksMCH::ReduceMCHBeg();
#endif
}

// ----------------------------------------------------------------------------
void HookLibHookEnd(bool reduceMCH)
{
	FlushHooks();

#ifdef _USEMCHDLL
#else
	if( reduceMCH )
		apiHooksMCH::ReduceMCHEnd();
#endif
}

// ----------------------------------------------------------------------------
void HookLibUnHook()
{
	FinalizeMadCHook();
}

// ----------------------------------------------------------------------------
fnline HMODULE HookLibGetCaller()
{
	return GetCallingModule();
}

// ----------------------------------------------------------------------------
void UnInjectDLLs(HANDLE hProcess)
{
	UninjectLibraryA(hProcess, gadllPath, 0);

#ifdef _USEMCHDLL
	ByPassWFSBeg();
	CHAR mchPath[MAXPATH];
	GetModuleFileNameA(GetModuleHandleA(MCHNAMEA), mchPath, MAXPATH);
	ByPassWFSEnd();

	UninjectLibraryA(hProcess, mchPath, 0);
#endif
}

#endif // !_USEMCHPTRS

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int InjectDLLsA(LPCSTR dllPath, HANDLE hProcess, HANDLE hThread, bool check=true)
{
	int  ret = 0;

	#ifdef _USEMCHPTRS
	#else
	#ifdef _USEMCHDLL
	CHAR mchPath[MAXPATH], drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
	_splitpath(dllPath, drv, dir, fnm, ext);

	strcpy(mchPath, drv);
	strcat(mchPath, dir);
	strcat(mchPath, MCHNAMEA);
	#endif
	#endif

	#ifdef _USEMCHPTRS
//	#ifdef _USEMCHDLL
//	BOOL okayM = gpInjectLibraryA(hProcess, mchPath, 0);
//	#endif
	BOOL okayD = gpInjectLibraryA(hProcess, dllPath, 0);
	#else
	#ifdef _USEMCHDLL
	BOOL okayM =   InjectLibraryA(hProcess, mchPath, 0);
	#endif
	BOOL okayD =   InjectLibraryA(hProcess, dllPath, 0);
	#endif

	#ifdef _USEMCHPTRS
	if( !check || (check && okayD) )
	#else
	#ifdef _USEMCHDLL
	if( !check || (check && okayM && okayD) )
	#else
	if( !check || (check && okayD) )
	#endif
	#endif
	{
//		if( (flags & CREATE_SUSPENDED) != CREATE_SUSPENDED )
//		if( hThread )
//			ResumeThread(hThread);

		LOGMIS("successfully injected librarys", dllPath, true);
		#ifdef _USEMCHPTRS
		#else
		#ifdef _USEMCHDLL
		LOGMIS("                              ", mchPath, true);
		#endif
		#endif
	}
	else
		ret = 3; // can't inject library into process

	if( ret )
	{
		LOGMIS("failed to inject librarys", dllPath, true);
		#ifdef _USEMCHPTRS
		#else
		#ifdef _USEMCHDLL
		LOGMIS("                         ", mchPath, true);
		#endif
		#endif

		TerminateProcess(hProcess, 0);
	}

	return ret;
}

// ----------------------------------------------------------------------------
int InjectDLLsW(LPCWSTR dllPath, HANDLE hProcess, HANDLE hThread, bool check=true)
{
	int   ret = 0;

	#ifdef _USEMCHPTRS
	#else
	#ifdef _USEMCHDLL
	WCHAR mchPath[MAXPATH], drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
	_wsplitpath(dllPath, drv, dir, fnm, ext);

	wcscpy(mchPath, drv);
	wcscat(mchPath, dir);
	wcscat(mchPath, MCHNAMEW);
	#endif
	#endif

	#ifdef _USEMCHPTRS
//	#ifdef _USEMCHDLL
//	BOOL okayM = gpInjectLibraryW(hProcess, mchPath, 0);
//	#endif
	BOOL okayD = gpInjectLibraryW(hProcess, dllPath, 0);
	#else
	#ifdef _USEMCHDLL
	BOOL okayM =   InjectLibraryW(hProcess, mchPath, 0);
	#endif
	BOOL okayD =   InjectLibraryW(hProcess, dllPath, 0);
	#endif

	#ifdef _USEMCHPTRS
	if( !check || (check && okayD) )
	#else
	#ifdef _USEMCHDLL
	if( !check || (check && okayM && okayD) )
	#else
	if( !check || (check && okayD) )
	#endif
	#endif
	{
//		if( (flags & CREATE_SUSPENDED) != CREATE_SUSPENDED )
//		if( hThread )
//			ResumeThread(hThread);

		LOGMIS("successfully injected librarys", dllPath, true);
		#ifdef _USEMCHPTRS
		#else
		#ifdef _USEMCHDLL
		LOGMIS("                              ", mchPath, true);
		#endif
		#endif
	}
	else
		ret = 3; // can't inject library into process

	if( ret )
	{
		LOGMIS("failed to inject librarys", dllPath, true);
		#ifdef _USEMCHPTRS
		#else
		#ifdef _USEMCHDLL
		LOGMIS("                         ", mchPath, true);
		#endif
		#endif

		TerminateProcess(hProcess, 0);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CreateProcessWithDLLA(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCA RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeA(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsA(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessWithDLLW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCW RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeW(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsW(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLA(HANDLE hUser, LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi, LPCSTR dllPath, CPROCAUA RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeA(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsA(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
bool CreateProcessAsUserWithDLLW(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi, LPCWSTR dllPath, CPROCAUW RealCreateProcess, bool inject)
{
	ByPassWFSBeg();
	gByPassPrc   = TRUE;
//	DWORD mflags = flags | CREATE_SUSPENDED;
//	DWORD btype  = 0;
//	bool  exe    = ntGetBinaryTypeW(appName, &btype) == TRUE;
//	bool  wow16  = exe && btype == SCS_WOW_BINARY;
//	DWORD mflags = flags | CREATE_SUSPENDED | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	DWORD mflags = flags | CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM;
	mflags      &= ~(CREATE_SHARED_WOW_VDM);
	bool  okay   = RealCreateProcess(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;
	int   ret    = okay ? (inject ? InjectDLLsW(dllPath, pi->hProcess, pi->hThread, false) : 0) : 1; // 1 = failed to create process
	gByPassPrc   = FALSE;
	ByPassWFSEnd();

	return ret == 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEInject(HANDLE hProcess)
//int __stdcall WINAPI JPEInject(HANDLE hProcess, HANDLE hThread)
{
//	return InjectDLLsA(gadllPath, hProcess, NULL, false);
	return InjectDLLsW(gwdllPath, hProcess, NULL, false);
}

// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEUnject(HANDLE hProcess)
{
	UnInjectDLLs(hProcess);
	return 0;
}
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#endif // _USEMADCHOOK

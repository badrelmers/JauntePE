#include <windows.h>
#include <vector>
#include <string>

typedef std::string astring;
typedef std::wstring wstring;

extern BOOL gByPassPrc;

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

#define SIZEOF(x) ((int)sizeof(x)/(int)sizeof(x[0]))

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static bool InjectDLLIntoProcess2(HANDLE hProcess, HANDLE hThread, LPCWSTR dllPath)
{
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
	DWORD   codeLength     = SIZEOF(asmLoadLibrary);
	FARPROC loadLibraryW   = 0;
	PVOID   pLibraryString = NULL;
	PVOID   pCodeCave      = NULL;
#if   defined(_M_IX86)
	DWORD   currentEIP     = 0;
#elif defined(_M_AMD64)
	DWORD64 currentRIP     = 0;
#endif

	if( okay )
	{
		loadLibraryW = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryW");
		okay         = loadLibraryW != NULL;
	}

	if( okay )
	{
		pLibraryString = VirtualAllocEx(hProcess, NULL, (size_t)(wcslen(dllPath)+1)*sizeof(wchar_t), MEM_COMMIT, PAGE_READWRITE);
		okay           = pLibraryString != NULL;
	}

	if( okay )
	{
		pCodeCave = VirtualAllocEx(hProcess, NULL, (size_t)codeLength, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
		okay      = pCodeCave != NULL;
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;
		okay = GetThreadContext(hThread, &context) == TRUE;
		if( okay )
		{
#if   defined(_M_IX86)
			currentEIP = context.Eip;
#elif defined(_M_AMD64)
			currentRIP = context.Rip;
#endif
		}
	}

	if( okay )
	{
#if   defined(_M_IX86)
		memcpy((void*)(asmLoadLibrary +  1), &currentEIP,     4);
		memcpy((void*)(asmLoadLibrary +  8), &pLibraryString, 4);
		memcpy((void*)(asmLoadLibrary + 13), &loadLibraryW,   4);
#elif defined(_M_AMD64)
		memcpy((void*)(asmLoadLibrary +  2), &currentRIP,     8);
		memcpy((void*)(asmLoadLibrary + 21), &pLibraryString, 8);
		memcpy((void*)(asmLoadLibrary + 31), &loadLibraryW,   8);
#endif
	}

	if( okay )
	{
		okay = WriteProcessMemory(hProcess, pLibraryString, (LPCVOID)dllPath, wcslen(dllPath)*sizeof(wchar_t), NULL) == TRUE;
	}

	if( okay )
	{
		okay = WriteProcessMemory(hProcess, pCodeCave, (LPCVOID)asmLoadLibrary, (size_t)codeLength, NULL) == TRUE;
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
	}

	return okay;
}

#ifdef _USEMINHOOKLIB
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "../MinHook/MinHook.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool HookLibAPI(LPCSTR module, LPCSTR func, ULONG_PTR pCallback, ULONG_PTR* pNextHook)
{
	gHookWant++;

	HMODULE   hLib  =  GetModuleHandleA(module);
	hLib            = !hLib && gHookNoDelay ? LoadLibraryA(module) : hLib;
	ULONG_PTR pAPIF = (ULONG_PTR)GetProcAddress(hLib, func+3);
	DWORD     rc    =  MH_CreateHook( (void*)pAPIF, (void*)pCallback, (void**)pNextHook);
	bool      ret   =  rc == MH_OK;

	if( ret )
	{
		gHookOkay++;
	}

	return  ret;
}

// ----------------------------------------------------------------------------
void HookLibInit(HMODULE hDLL, bool& exitProcess)
{
	gHookNoDelay    =  true;
	if( MH_Initialize() == MH_OK )
	{
	}
}

// ----------------------------------------------------------------------------
inline void HookLibExit()
{
}

// ----------------------------------------------------------------------------
void HookLibHookBeg(bool reduceMCH)
{
}

// ----------------------------------------------------------------------------
void HookLibHookEnd(bool reduceMCH)
{
	MH_EnableHooks();
}

// ----------------------------------------------------------------------------
void HookLibUnHook()
{
}

// ----------------------------------------------------------------------------
int InjectDLLsW(LPCWSTR dllPath, HANDLE hProcess, HANDLE hThread, bool check=true)
{
	int     ret      = 0;
	BOOL    okayD    = InjectDLLIntoProcess2(hProcess, hThread, dllPath);

	if( !check || (check && okayD) )
	{
	}
	else
		ret = 3;

	if( ret )
	{
		TerminateProcess(hProcess, 0);
	}

	return ret;
}

// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEInject(HANDLE hProcess, HANDLE hThread)
{
	extern WCHAR gwdllPath[];
	bool ok = InjectDLLIntoProcess2(hProcess, hThread, gwdllPath);
	if(  ok ) return 0;

	TerminateProcess(hProcess, 0);
	return 3;
}

// ----------------------------------------------------------------------------
extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEUnject(HANDLE hProcess)
{
	return 0;
}

#endif // _USEMINHOOKLIB

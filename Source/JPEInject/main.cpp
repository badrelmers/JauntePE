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

// Code for ?

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "frameWork.h"

bool InjectDLLIntoProcess2(HANDLE hProcess, HANDLE hThread, LPCTSTR dllPath);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#elif _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPTSTR cmdLine, int cmdShow)
#endif
{
	tchar  modPath[4096] = _T("");
	tchar  dllPath[4096] = _T("");
	tchar* dllName       =  0;

	GetModuleFileName(0, modPath, SIZEOF(modPath));
	GetFullPathName(modPath, SIZEOF(dllPath), dllPath, &dllName);

	bool   okay          =  false;
	HANDLE hProcess      =  0;
	HANDLE hThread       =  0;
	size_t hanSize       =  sizeof(hProcess)*2 + 1;
	size_t modSize       = _tcslen(modPath);
	LPCSTR comLine       =  GetCommandLineA();
	size_t comSize       =  strlen(comLine);
	LPCSTR parms         =  comLine + modSize  + 3;
	size_t okaSize       =  modSize + 2 + 2*hanSize;

	if( okaSize == comSize )
	{
		sscanf(parms, "%lx %lx", &hProcess, &hThread);

#if   defined(_M_IX86)
		_tcscpy(dllName, _T("jauntePE32.dll"));
#elif defined(_M_AMD64)
		_tcscpy(dllName, _T("jauntePE64.dll"));
#endif

		okay = InjectDLLIntoProcess2(hProcess, hThread, dllPath);
	}

	return okay ? 0 : 1;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool InjectDLLIntoProcess2(HANDLE hProcess, HANDLE hThread, LPCTSTR dllPath)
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
		loadLibraryW = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibrary" GPASUFFIX);
		okay         = loadLibraryW != NULL;
	}

	if( okay )
	{
		pLibraryString = VirtualAllocEx(hProcess, NULL, (size_t)(_tcslen(dllPath)+1)*sizeof(tchar), MEM_COMMIT, PAGE_READWRITE);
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
		okay = WriteProcessMemory(hProcess, pLibraryString, (LPCVOID)dllPath, _tcslen(dllPath)*sizeof(tchar), NULL) == TRUE;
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

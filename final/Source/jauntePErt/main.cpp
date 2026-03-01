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

#ifdef _TESTINJECTOR
// ...
#else // _TESTINJECTOR

#define _JPEBUILD  0x00080000 // 0.8.* are the latest builds using the MinHook library

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define  APPNAMEA   "JauntePE"
#define  APPNAMEW  L"JauntePE"

#if   defined(_WIN64)
#define  DLLNAMEA   "jauntePE64"
#define  DLLNAMEW  L"jauntePE64"
#define  JPEFILEA   "jauntepe64.dll" // must be in lowercase
#elif defined(_WIN32)
#define  DLLNAMEA   "jauntePE32"
#define  DLLNAMEW  L"jauntePE32"
#define  JPEFILEA   "jauntepe32.dll" // must be in lowercase
#else
#define  DLLNAMEA   "jauntePE"
#define  DLLNAMEW  L"jauntePE"
#define  JPEFILEA   "jauntepe.dll"   // must be in lowercase
#endif

#define _USEMINHOOKLIB
#undef _USEMADCHOOK
#undef _USENTHOOKENGINE

#include "frameWork.h"
#include "resource.h"
#include <time.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL ProcessAttach(HMODULE hDLL);
BOOL ProcessDetach(HMODULE hDLL);
BOOL ThreadAttach (HMODULE hDLL);
BOOL ThreadDetach (HMODULE hDLL);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern "C" BOOL APIENTRY DllMain(HINSTANCE hModule, DWORD reason, VOID* resv)
{
	switch( reason )
	{
	case DLL_PROCESS_ATTACH: return ProcessAttach(hModule);
	case DLL_PROCESS_DETACH: return ProcessDetach(hModule);
	case DLL_THREAD_ATTACH:  return ThreadAttach (hModule);
	case DLL_THREAD_DETACH:  return ThreadDetach (hModule);
	}

	return TRUE;
}

void    ReduceMemory();
void    SetHooksWithSEH(bool winNT);
void    SuspendProcess();
void    ShowErrorMsg(LPCSTR message, LPCSTR exePath, bool choose, bool& error);
BOOL    VerifyParent(bool verPar);

namespace ext
{
void   CloseHandle(HANDLE hHandle);
HANDLE CreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES secAttrs, DWORD prot, DWORD maxSizeHigh, DWORD maxSizeLow, LPCSTR  name);
HANDLE CreateFileMappingW(HANDLE hFile, LPSECURITY_ATTRIBUTES secAttrs, DWORD prot, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name);
BOOL   UnmapViewOfFile(LPCVOID addr);
LPVOID MapViewOfFile(HANDLE hMap, DWORD access, DWORD offHigh, DWORD offLow, DWORD size);
}

namespace  sys
{
FILETIME   GetFTime();
FILETIME   GetFTimeDif(const FILETIME& ftBeg);
FILETIME   GetFTimeDif(const FILETIME& ftBeg, const FILETIME& ftEnd);
SYSTEMTIME GetSTimeDif(const FILETIME& ftBeg);
SYSTEMTIME GetSTimeDif(const FILETIME& ftBeg, const FILETIME& ftEnd);
ULONG      GetMTimeDif(const FILETIME& ftBeg);
ULONG      GetMTimeDif(const FILETIME& ftBeg, const FILETIME& ftEnd);
}

#include "utility.cpp"
#include "discovery.h"
#include "ipcData.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HMODULE   ghInstance;
CHAR      gadllPath[MAXPATH];
WCHAR     gwdllPath[MAXPATH];
CHAR      gaexePath[MAXPATH];
WCHAR     gwexePath[MAXPATH];
CHAR      gaexeName[MAXPATH];
WCHAR     gwexeName[MAXPATH];
pipeData  gPipeData;
BYTE      gPipeMemReg  = gPipeData.memReg;
bool      gMapdMemReg  = false;

bool      gCallSyst    = true; // initially force all hook functions to only call their respective api functions
bool      gUseHooks    = true;
bool      gSkipIni     = false;
bool      gSkipMem     = false;
bool      gIniting     = true;

bool      gHookNT      = false;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// Thread-local global variables
int       gByPassReg   = 0;
int       gByPassWFS   = 0;
BOOL      gByPassPrc   = TRUE;
int       gByPassNTD   = 0;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef REGPLUGIN
fnline  void ByPassRegBeg() { gByPassReg++; }
fnline  void ByPassRegEnd() { gByPassReg--; }
#else
#define ByPassRegBeg()
#define ByPassRegEnd()
#endif

#ifdef WFSPLUGIN
fnline  void ByPassWFSBeg() { gByPassWFS++; }
fnline  void ByPassWFSEnd() { gByPassWFS--; }
#else
#define ByPassWFSBeg()
#define ByPassWFSEnd()
#endif

#ifdef _USENTDLL
fnline  void ByPassNTDBeg() { gByPassNTD++; }
fnline  void ByPassNTDEnd() { gByPassNTD--; }
#else
#define ByPassNTDBeg()
#define ByPassNTDEnd()
#endif

// ----------------------------------------------------------------------------
void ByPassAllBeg()
{
	ByPassNTDBeg();
	ByPassRegBeg();
	ByPassWFSBeg();
}

// ----------------------------------------------------------------------------
void ByPassAllEnd()
{
	ByPassWFSEnd();
	ByPassRegEnd();
	ByPassNTDEnd();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace ext
{
// ----------------------------------------------------------------------------
void CloseHandle(HANDLE hHandle)
{
	ByPassAllBeg();
	::CloseHandle(hHandle);
	ByPassAllEnd();
}

// ----------------------------------------------------------------------------
HANDLE CreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES secAttrs, DWORD prot, DWORD maxSizeHigh, DWORD maxSizeLow, LPCSTR name)
{
	ByPassAllBeg();
	HANDLE ret = ::CreateFileMappingA(hFile, secAttrs, prot, maxSizeHigh, maxSizeLow, name);
	ByPassAllEnd();
	return ret;
}

// ----------------------------------------------------------------------------
HANDLE CreateFileMappingW(HANDLE hFile, LPSECURITY_ATTRIBUTES secAttrs, DWORD prot, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name)
{
	ByPassAllBeg();
	HANDLE ret = ::CreateFileMappingW(hFile, secAttrs, prot, maxSizeHigh, maxSizeLow, name);
	ByPassAllEnd();
	return ret;
}

// ----------------------------------------------------------------------------
BOOL UnmapViewOfFile(LPCVOID addr)
{
	ByPassAllBeg();
	BOOL   ret = ::UnmapViewOfFile(addr);
	ByPassAllEnd();
	return ret;
}

// ----------------------------------------------------------------------------
LPVOID MapViewOfFile(HANDLE hMap, DWORD access, DWORD offHigh, DWORD offLow, DWORD size)
{
	ByPassAllBeg();
	LPVOID ret = ::MapViewOfFile(hMap, access, offHigh, offLow, size);
	ByPassAllEnd();
	return ret;
}

} // namespace ext

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "appLog.cpp"
#include "win32.cpp"
#include "ipcData.cpp"
#include "discovery.cpp"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL ProcessAttach(HMODULE hDLL)
{
	ghInstance = hDLL;

	bool  exitProcess = false;
	bool  winNT       = GetModuleHandleA("ntdll.dll") != NULL;

	ThreadAttach(hDLL);

	ByPassAllBeg();

	CHAR  aext[MAXPATH], *afile;
	WCHAR wext[MAXPATH], *wfile;

	  GetModuleFileNameA(hDLL,             gadllPath,  SIZEOF(gadllPath));
	  GetModuleFileNameA(NULL,             gaexeName,  SIZEOF(gaexeName));
	  GetFullPathNameA  (gaexeName, SIZEOF(gaexePath),        gaexePath, &afile);
	ntGetModuleFileNameW(hDLL,             gwdllPath,  SIZEOF(gwdllPath));
	ntGetModuleFileNameW(NULL,             gwexeName,  SIZEOF(gwexeName));
	ntGetFullPathNameW  (gwexeName, SIZEOF(gwexePath),        gwexePath, &wfile);

	_splitpath (gaexePath, NULL, NULL, gaexeName, aext);
	strcat     (gaexeName, aext);
	_wsplitpath(gwexePath, NULL, NULL, gwexeName, wext);
	wcscat     (gwexeName, wext);

	CHAR pipeBuff[PIPESIZE] = "";
	bool child = PipeRead(pipeBuff);

	if( !child )
	{
		gUseHooks = false;
		return TRUE;
	}

	if( ((pipeData*)pipeBuff)->version != PIPEVERS )
	{
		if( exitProcess == false )
		{
			LPCSTR msg = "The " DLLNAMEA " dll is only usable with applications that\nare started with the same version of the " APPNAMEA " launcher.";
			ShowErrorMsg(msg, gaexeName, true, exitProcess);
			if( exitProcess == false )
			{
				gUseHooks = false;
				return TRUE;
			}
		}
	}

	if( exitProcess == false && gUseHooks )
		HookLibInit(hDLL, exitProcess);

	if( exitProcess )
		ExitProcess(0);

	memcpy(&gPipeData, pipeBuff, PIPESIZE);

	gSkipIni = MemIniInit((LPCWSTR)NULL, false);

#ifdef REGPLUGIN
	reg::Init(gSkipIni, gPipeData);
#endif

#ifdef WFSPLUGIN
	wfs::Init(gSkipIni, gPipeData);
#endif

	dsc::Init();

	gPipeMemReg = gPipeData.memReg;

#ifdef REGPLUGIN
	if( gPipeData.redirReg )
	{
		CHAR    mapname[32];
		bool    userMR =  true;
		bool    binary =  false;
		BYTE    memReg =  gPipeData.memReg;
		_snprintf(mapname,  SIZEOF(mapname), DLLNAMEA "reg%lu", GetCurrentProcessId());
		bool    regmap =  reg::MemRegLoadMap(mapname, binary);
		if(    !regmap )  binary = reg::RegProfileSet(userMR);
		if(     regmap && gPipeData.memReg < 4 )
		{
			if( binary )  gPipeData.memReg = 5;
			else          gPipeData.memReg = 4;
			userMR     =  false;
		}

		gMapdMemReg    =  regmap;

		if( binary ) reg::MemRegLoadBinary(mapname, regmap);
		if( userMR ) gPipeData.memReg = memReg;

		if(	(memReg <= 2 && !binary) )
		{
			reg::gMemKeysSave = !reg::gMemKeysMapd;
		}
	}

	reg::KeyName::Init();
#endif

	SetHooksWithSEH(winNT);

#if defined(REGPLUGIN) && defined(INMEMREG)
	if( gPipeData.filReg )
		reg::MemRegCreateHierarchy(false);
#endif

	PipeClose();

#ifndef WIDPLUGIN
	gMemIni.clear();
#endif

	if( gUseHooks )
		gCallSyst = false;

#ifdef WFSPLUGIN
	if( gPipeData.redirWFS )
	{
		wfs::SetWFSFonts(true);
	}
#endif

	dsc::Exec();

	if( gPipeData.suspended )
		SuspendProcess();

	ByPassAllEnd();

	if( winNT && gPipeData.launchApp )
	{
		ReduceMemory();
	}

	return TRUE;
}

BOOL ProcessDetach(HMODULE hDLL)
{
#ifdef WFSPLUGIN
	if( gPipeData.redirWFS )
		wfs::SetWFSFonts(false);
#endif

	gCallSyst = true;

#if defined(REGPLUGIN) && defined(INMEMREG)
	if( gUseHooks && gPipeData.redirReg )
	{
		if( gPipeData.memReg == 2 || gPipeData.memReg == 3 || reg::gMemKeysSave )
		{
			CHAR mapname[32];
			_snprintf(mapname, SIZEOF(mapname), DLLNAMEA "reg%lu", GetCurrentProcessId());
			reg::MemRegUnLoadMap(mapname, gMapdMemReg, gPipeData.memReg == 3, false);
		}
	}
#endif

	ThreadDetach(hDLL);

	if( !gPipeData.launchApp )
	{
		bool winNT = GetModuleHandleA("ntdll.dll") != NULL;
		UnHookAPIs(gPipeData, winNT, gHookNT);
	}

	if( gUseHooks )
		HookLibExit();

	dsc::Exit();

	return TRUE;
}

BOOL ThreadAttach(HMODULE hDLL)
{
	return TRUE;
}

BOOL ThreadDetach(HMODULE hDLL)
{
	return TRUE;
}

void ReduceMemory()
{
	HMODULE hKernel32 = GetModuleHandleA("kernel32.dll");

	if( hKernel32 )
	{
		typedef DWORD (__stdcall *pGetProcessHeaps)         (DWORD,  PHANDLE);
		typedef UINT  (__stdcall *pHeapCompact)             (HANDLE, DWORD);
		typedef BOOL  (__stdcall *pSetProcessWorkingSetSize)(HANDLE, DWORD, DWORD);

		pGetProcessHeaps pGPHs = (pGetProcessHeaps)GetProcAddress(hKernel32, "GetProcessHeaps");
		pHeapCompact     pHC   = (pHeapCompact)    GetProcAddress(hKernel32, "HeapCompact");

		if( pGPHs && pHC )
		{
			int numHeaps1 = pGPHs(0, NULL);
			if( numHeaps1 )
			{
				HANDLE* heaps = new HANDLE[numHeaps1];
				int numHeaps2 = pGPHs(numHeaps1, heaps);
				if( numHeaps2 && numHeaps2 <= numHeaps1 )
				{
					for( int h = 0; h < numHeaps2; h++ )
						pHC(heaps[h], 0);
				}
				delete [] heaps;
			}
		}

		pSetProcessWorkingSetSize pSPWSS = (pSetProcessWorkingSetSize)GetProcAddress(hKernel32, "SetProcessWorkingSetSize");

		if( pSPWSS )
			pSPWSS(GetCurrentProcess(), (DWORD)-1, (DWORD)-1);
	}
}

void SetHooks(bool winNT);

void SetHooksWithSEH(bool winNT)
{
	SetHooks(winNT);
}

void SetHooks(bool winNT)
{
	if( gUseHooks )
	{
		HookAPIs(gPipeData, winNT, gHookNT, gPipeData.launchApp, NULL, NULL);
	}
}

void ShowErrorMsg(LPCSTR message, LPCSTR exePath, bool choose, bool& error)
{
	CHAR msg[1024], fname[MAXPATH], ext[MAXPATH];

	_splitpath(exePath ? exePath : gaexePath, NULL, NULL, fname, ext);
	strcat    (fname, ext);

	error = true;

	if( choose )
	{
		_snprintf(msg, SIZEOF(msg), "%s\n\n"
				 "You can either terminate this %s application process or\n"
				 "allow it to continue without the JauntePE required processing.\n\n"
				 "Would you prefer to terminate the process?",
				  message, fname);
	}
	else
	{
		_snprintf(msg, SIZEOF(msg), "%s\n\n"
				 "This %s application process will now be terminated.",
				  message, fname);
	}

	ByPassAllBeg();

	HMODULE hUser = LoadLibraryA("user32.dll");
	FARPROC pFunc = GetProcAddress(hUser, "MessageBoxA");
	if(     pFunc )
	{
		typedef int (*tdMessageBoxA)(HWND hWnd, LPCSTR text, LPCSTR title, UINT type);
		tdMessageBoxA  pMessageBoxA = (tdMessageBoxA)pFunc;
		UINT flags =   MB_ICONERROR | MB_SETFOREGROUND | MB_TASKMODAL | MB_TOPMOST | (choose ? MB_YESNO : MB_OK);
		error      =   pMessageBoxA(NULL, msg, "JauntePE Runtime Error", flags) != IDNO;
	}

	if( hUser )
		FreeLibrary(hUser);

	ByPassAllEnd();
}

void SuspendProcess()
{
	CHAR    name[32];
	_snprintf(name, SIZEOF(name), "jauntePE32Sync%lu", GetCurrentProcessId());
	HANDLE  hSync    = OpenEventA(EVENT_MODIFY_STATE, FALSE, name);
	HANDLE  hProcess = GetCurrentProcess();
	HANDLE  hThread  = GetCurrentThread();

	if( hSync )
	{
		DWORD pclass = GetPriorityClass(hProcess);
		int   tprior = GetThreadPriority(hThread);

		SetThreadPriority(hThread,  THREAD_PRIORITY_TIME_CRITICAL);
		SetPriorityClass (hProcess, REALTIME_PRIORITY_CLASS);
		SetEvent         (hSync);
		SuspendThread    (hThread);
		::CloseHandle    (hSync);
		SetPriorityClass (hProcess, pclass);
		SetThreadPriority(hThread,  tprior);
	}
}

BOOL VerifyParent(bool verPar)
{
	return TRUE;
}

namespace sys
{
FILETIME GetFTime()
{
	FILETIME ret;
	GetSystemTimeAsFileTime(&ret);
	return   ret;
}

FILETIME GetFTimeDif(const FILETIME& ftBeg, const FILETIME& ftEnd)
{
	FILETIME       dif;
	ULARGE_INTEGER beg, end;

	beg.LowPart        = ftBeg.dwLowDateTime;
	beg.HighPart       = ftBeg.dwHighDateTime;
	end.LowPart        = ftEnd.dwLowDateTime;
	end.HighPart       = ftEnd.dwHighDateTime;
	end.QuadPart      -= beg.QuadPart;
	dif.dwLowDateTime  = end.LowPart;
	dif.dwHighDateTime = end.HighPart;
	return dif;
}

SYSTEMTIME GetSTimeDif(const FILETIME& ftBeg, const FILETIME& ftEnd)
{
	SYSTEMTIME ret;
	FILETIME   dif = GetFTimeDif(ftBeg, ftEnd);
	FileTimeToSystemTime(&dif, &ret);
	return     ret;
}

ULONG GetMTimeDif(const FILETIME& ftBeg, const FILETIME& ftEnd)
{
	ULONG      ret = 0;
	SYSTEMTIME sys = GetSTimeDif(ftBeg, ftEnd);

	ret += sys.wHour  *1000*60*60;
	ret += sys.wMinute*1000*60;
	ret += sys.wSecond*1000;
	ret += sys.wMilliseconds;

	return ret;
}

} // namespace sys

#endif // _TESTINJECTOR

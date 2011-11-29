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

// The following defines are for testing of the injector mods for 64 bit use
// The injector works fine now via Win7 Home Premium 64 bit VBox VM testing
// But the hooking api has big problems with stepping on too many bytes (14) and
// with more op codes and address modes that require "reassembly" relative
// addressing fixups to the stepped-on code once it's moved to its bridging location.

// There's another api hooking library (MinHook) at Code Project (BSD license)
// that looks promising though as its author indicates the existence of those
// two problems and provides solutions for both. So it will next be added to the
// apiHooks codebase for 32 bit testing and if everything looks good I'll try it
// with 64 bit and hope it works as advertised.

//#define _TESTINJECTOR   // no anything except logging of DllMain entries
//#define _TESTINJECTOR2  // everything but hooking

#ifdef _TESTINJECTOR
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <windows.h>
#include <stdio.h>
#include <string>

#define astring   std::string
#define SIZEOF(a) sizeof(a)/sizeof(a[0])

void LogToIni(LPCSTR msg, bool indent);

extern "C" BOOL APIENTRY DllMain(HINSTANCE hModule, DWORD reason, VOID* resv)
{
	LPCSTR  msg = "jauntePE64.dll::Unknown call\n";

	switch( reason )
	{
	case DLL_PROCESS_ATTACH: msg = "jauntePE64.dll::Process Attach call"; break;
	case DLL_PROCESS_DETACH: msg = "jauntePE64.dll::Process Detach call"; break;
	case DLL_THREAD_ATTACH:  msg = "jauntePE64.dll::Thread  Attach call"; break;
	case DLL_THREAD_DETACH:  msg = "jauntePE64.dll::Thread  Detach call"; break;
	}

	LogToIni(msg, false);
	return TRUE;
}

void LogToIni(LPCSTR msg, bool indent)
{
	static size_t glogToIni = 0;

	if( msg && *msg )
	{
		CHAR      key[128], *tab = "";
		_snprintf(key, SIZEOF(key), "%8.8d-%8.8d(%5.5d)", GetCurrentProcessId(), GetCurrentThreadId(), ++glogToIni);
		if( indent ) tab = "    ";
		astring      str = astring(key) + "=" + tab + msg + "\n";
		OutputDebugStringA(str.c_str());
	}
}

extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEInject(HANDLE hProcess, HANDLE hThread)
{
	return 0;
}

extern "C" __declspec(dllexport)
int __stdcall WINAPI JPEUnject(HANDLE hProcess)
{
	return 0;
}

#else // _TESTINJECTOR

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// Code for the startup and shutdown of the dll
//
// This, main.def, and main.rc are the only source files to be included for
// building in order to build the dll. The rest of the source files are
// #included where needed.

// Set the following to the targeted release build.
// You will also need to set the resource version info as appropriate.

// These build targets are for Win7 and older NT-based only (i.e., no 9x support.)
// They are also for 32 bit apps only.

#ifdef  _JPEBUILDSAVE
#define _JPEBUILD  0x00050200 // 0.5.* are the latest builds using the MadCodeHook library
#define _JPEBUILD  0x00050201 // 0.5.* are the latest builds using the MadCodeHook library
#define _JPEBUILD  0x00060000 // 0.6.* are the latest builds using the NtHookEngine library
#define _JPEBUILD  0x00070000 // 0.7.* are the latest builds using the MinHook library
#endif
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

// Mutually exclusive api hooking methods (only USEMADCHOOK, USENTHOOKENGINE, and USEMINHOOKLIB are up-to-date)

#undef  _USEDETOURS      // use the MS Detours library
#undef  _USEJPEMCH       // use the MadCodeHook library via a JPE runtime dll
#undef  _USEMADCHOOK     // use the MadCodeHook library
#undef  _USEMCHDLL       // use the MadCodeHook runtime dll
#undef  _USEMCHPTRS      // use the MadCodeHook function pointers set via LoadLibrary
#undef  _USENTHOOKENGINE // use the built-in functionality based on the NtHookEngine code
#undef  _USEMINHOOKLIB   // use the MinHook library

// Build switches for including various plugin-spanning functionality

#undef  _TGT9x       // target 9x in build as well as 2K+
#undef  _TGTVista    // target newer-than-XPSP2 in build - not finished
#define _FUNCSAW     // separate A and W functions (larger but faster - undef "version" is not complete (reg only))
#define _JPEANSI     // support code is ...A based rather than ...W based
#define _HOOK9x      // hook the non-unicode api funcs (non-reg & non-wfs only)
#define _HOOKREG9x   // hook the non-unicode reg api funcs
#define _HOOKWFS9x   // hook the non-unicode file system api funcs
#define _MODBUILD    // include calling module tracking code
#define  BASICLOG    // output basic log of runtime info
#define  DISCOVER    // include discover mode processing
#define  USELOCK     // guard multi-threaded access to globals using crit sects
#define  TLSBYPASS   // use thread-local-storage for thread-dependent globals
#define  TIMEFUNCS   // time hook functions usage and output to the log
#undef   TIMEINTFS   // time critical internal functions usage and output to the log
#define _USESEH      // trap unhandled exceptions and popup a message as an aid in tracking down possible JPE-related bugs
#undef  _USENTDLL    // hooks ntdll.dll file system related apis - not quite finished
#undef  _USENTDLL2   // used to not hook some upper-level apis for an NT-only build
#undef  _SHELLEXTRAS // some additional shell/desktop related stuff being worked on

// Build switches for the various plugin types

#define  REGPLUGIN   // Registry redirection plugin
#define  WFSPLUGIN   // File system redirection plugin
#define  PRCPLUGIN   // Inject launched child processes plugin
#define  WIDPLUGIN   // Window identification plugin
#define  DRVPLUGIN   // Fake drives plugin
#define  SHLPLUGIN   // Shell modification plugin
#define  NOAPLUGIN   // No Annoyers plugin (includes system time spoofing)
#define  DTMPLUGIN   // Date/time spoofing  - right now part of the No Annoyers plugin
#undef   VERPLUGIN   // OS version spoofing - right now part of the No Annoyers plugin
#undef   ADMPLUGIN   // Admin spoofing      - right now part of the No Annoyers plugin

// Build switches that define what extra functionality gets included/excluded

#define  INMEMREG    // in-memory portable registry usage
#define  CONFIGREG   // ini (config) portable registry usage
#define  REGNOTIFY   // portable reg chg notifications - usable, but doesn't handle all cases yet
#undef   REGDBASE    // portable reg database usage (instead of just file load/dump ability)
#undef   INMEMWFS    // in-memory portable wfs ala in-memory portable reg - not finished
#undef   WFSNOTIFY   // portable wfs chg notifications - not fully tested
#define  REDIRPRF    // comment out to get an idea of how much ini profile hooking costs
#undef   MERGEDRV    // merge fake drive and wfs redirection together - not finished
#undef   USEREDUCE   // attempt to reduce mem usage when an app's windows are minimized
#undef   USETOTRAY   // attempt to create a tray icon when an app's windows are minimized
#undef   REGCLIENT   // client-side for the client/server approach to portable registry - barely started coding
#undef   REGSERVER   // server-side for the client/server approach to portable registry - barely started coding
#define  DRVVIRTS    // virtual fake drives - not finished
#define  DEFERHKS    // allow deferred api hooking
#undef   REGMAPWRT   // allow writing back to the shared memory registry map

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if     _JPEBUILD == 0x00080000
#undef  _TGT9x                      // drop 9x support
#undef  _JPEANSI                    // unicode internal primary lists and output logs
#undef   CONFIGREG                  // ini (config) portable registry usage
#define  REGDBASE                   // portable reg database usage (instead of just file load/dump ability)
#undef   REDIRPRF                   // comment out to get an idea of how much ini profile hooking costs
#define _USENTDLL                   // hook some of the ntdll api functions
#define  PIPEVERS         PIPEVERS5 // unicode "pipe" data
#undef  _USENTHOOKENGINE            // use the built-in functionality based on the NtHookEngine code
#define _USEMINHOOKLIB              // use the MinHook library
#undef   USENEWSFSEARCH1            // new algo using binary search to find the best match special folder (not complete)
#undef   USENEWSFSEARCH2            // new algo using std::map list to find the best match special folder (not complete)
#define  USENEWINCMATCH             // new algo for exclude/include matching to only re-include subpaths of excluded
#define  USENEWSFMAPPING            // new default special folder to portable folder mapping
#define  REGMAPWRT                  // allow writing back to the shared memory registry map

#elif   _JPEBUILD == 0x00070000
#undef  _TGT9x                      // drop 9x support
#undef  _JPEANSI                    // unicode internal primary lists and output logs
#undef   CONFIGREG                  // ini (config) portable registry usage
#define  REGDBASE                   // portable reg database usage (instead of just file load/dump ability)
#undef   REDIRPRF                   // comment out to get an idea of how much ini profile hooking costs
#define _USENTDLL                   // hook some of the ntdll api functions
#define  PIPEVERS         PIPEVERS5 // unicode "pipe" data
#undef  _USENTHOOKENGINE            // use the built-in functionality based on the NtHookEngine code
#define _USEMINHOOKLIB              // use the MinHook library
#undef   USENEWSFSEARCH1            // new algo using binary search to find the best match special folder (not complete)
#undef   USENEWSFSEARCH2            // new algo using std::map list to find the best match special folder (not complete)
#define  USENEWINCMATCH             // new algo for exclude/include matching to only re-include subpaths of excluded
#define  USENEWSFMAPPING            // new default special folder to portable folder mapping

#elif   _JPEBUILD == 0x00060000
#undef  _TGT9x                      // drop 9x support
#undef  _JPEANSI                    // unicode internal primary lists and output logs
#undef   CONFIGREG                  // ini (config) portable registry usage
#undef   REGDBASE                   // portable reg database usage (instead of just file load/dump ability)
#undef   REDIRPRF                   // comment out to get an idea of how much ini profile hooking costs
#define _USENTDLL                   // hook some of the ntdll api functions
#define  PIPEVERS         PIPEVERS5 // unicode "pipe" data
#define _USENTHOOKENGINE            // use the built-in functionality based on the NtHookEngine code
#undef  _USEMINHOOKLIB              // use the MinHook library
#undef   USENEWSFSEARCH1            // new algo using binary search to find the best match special folder (not complete)
#undef   USENEWSFSEARCH2            // new algo using std::map list to find the best match special folder (not complete)
#define  USENEWINCMATCH             // new algo for exclude/include matching to only re-include subpaths of excluded

#elif   _JPEBUILD == 0x00050201
#undef  _TGT9x                      // drop 9x support
#undef  _JPEANSI                    // unicode internal primary lists and output logs
#define _USENTDLL                   // hook some of the ntdll api functions
#define  PIPEVERS         PIPEVERS5 // unicode "pipe" data
#define _USEMADCHOOK                // MadCodeHook use

#elif   _JPEBUILD == 0x00050200
#undef  _TGT9x                      // drop 9x support
#define _JPEANSI                    // ansi internal primary lists and output logs
#define _USENTDLL                   // hook some of the ntdll api functions
#define  PIPEVERS         PIPEVERS4 // 0.3.0 based "pipe" data
#define _USEMADCHOOK                // MadCodeHook use

#elif   _JPEBUILD <  0x00050200
#define _TGT9x                      // 9x support
#define _JPEANSI                    // ansi internal primary lists and output logs
#undef  _USENTDLL                   // no ntdll api function hooking
#define  PIPEVERS         PIPEVERS4 // 0.3.0 based "pipe" data
#define _USEMADCHOOK                // MadCodeHook use
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//#if defined(_DEFBUILD) || defined(_LOGBUILD) // this is old - don't use
//#define _USENTDLL
//#define _USENTDLL2
//#undef  _TGT9x
//#undef  _TGTVista
//#endif

#ifdef  _USENTHOOKENGINE
#undef  _MODBUILD  // all the non-MCH hook lib build types need this for now
#undef   DEFERHKS  // can't support this 100% yet (need to research delayed loading)
#endif

#ifdef  _USEMINHOOKLIB
#undef  _MODBUILD  // all the non-MCH hook lib build types need this for now
#undef   DEFERHKS  // can't support this 100% yet (need to research delayed loading)
#endif

// Build switches that define what log-build log output gets included/excluded

#ifdef  _LOGBUILD
#ifdef  _LOGDEBUG
#define _LOGREG
#define _LOGRETS
#define _LOGGETS
#define _LOGWFS
#define _LOGMISC
#define _LOGIDENT
#define _LOGHOOKS
#else
#undef   DISCOVER
#undef   TIMEFUNCS
#undef   TIMEINTFS
#undef  _MODBUILD
#undef  _USESEH
#undef   WIDPLUGIN
#undef   SHLPLUGIN
#undef   DRVPLUGIN
#undef   NOAPLUGIN
#undef   DTMPLUGIN
#undef   VERPLUGIN
#undef   ADMPLUGIN
#endif
#endif

// Setups for each distribution build type

#ifdef  _DRVBUILD
#undef   BASICLOG
#undef   DISCOVER
#undef   TIMEFUNCS
#undef   TIMEINTFS
#undef  _MODBUILD
#undef  _USESEH
#undef   REGPLUGIN
#undef   WFSPLUGIN
#undef   WIDPLUGIN
#undef   SHLPLUGIN
#undef   NOAPLUGIN
#undef   DTMPLUGIN
#undef   VERPLUGIN
#undef   ADMPLUGIN
#endif

#ifdef  _LOGBUILD
#if     _JPEBUILD >= 0x00060000
//#undef   BASICLOG
#ifndef _LOGDEBUG
#undef   DISCOVER
#endif
//#undef   TIMEFUNCS
//#undef   TIMEINTFS
//#undef  _MODBUILD
#undef  _USESEH
#undef   WIDPLUGIN
#undef   SHLPLUGIN
#undef   DRVPLUGIN
#undef   NOAPLUGIN
#undef   DTMPLUGIN
#undef   VERPLUGIN
#undef   ADMPLUGIN
#endif
#endif

#ifdef  _LRGBUILD
#undef   BASICLOG
#undef   DISCOVER
#undef   TIMEFUNCS
#undef   TIMEINTFS
#undef  _MODBUILD
#endif

#ifdef  _MINBUILD
#undef   BASICLOG
#undef   DISCOVER
#undef   TIMEFUNCS
#undef   TIMEINTFS
#undef  _MODBUILD
#undef  _USESEH
#undef   WIDPLUGIN
#if     _JPEBUILD >= 0x00060000
#undef   SHLPLUGIN
#endif
#undef   DRVPLUGIN
#undef   NOAPLUGIN
#undef   DTMPLUGIN
#undef   VERPLUGIN
#undef   ADMPLUGIN
#endif

#ifdef  _NTOBUILD
#define _USENTDLL
#define _USENTDLL2
#undef  _TGT9x
#undef  _HOOK9x
#undef  _HOOK9REGx
#undef  _HOOK9WFSx
//#undef   BASICLOG
//#undef   DISCOVER
//#undef   TIMEFUNCS
//#undef   TIMEINTFS
//#undef  _MODBUILD
//#undef  _USESEH
//#undef   WIDPLUGIN
//#undef   DRVPLUGIN
//#undef   NOAPLUGIN
//#undef   DTMPLUGIN
//#undef   VERPLUGIN
//#undef   ADMPLUGIN
#endif

#ifdef  _REGBUILD
#undef   BASICLOG
#undef   DISCOVER
#undef   TIMEFUNCS
#undef   TIMEINTFS
#undef  _MODBUILD
#undef  _USESEH
#undef   WFSPLUGIN
#undef   WIDPLUGIN
#undef   SHLPLUGIN
#undef   DRVPLUGIN
#undef   NOAPLUGIN
#undef   DTMPLUGIN
#undef   VERPLUGIN
#undef   ADMPLUGIN
#endif

#ifdef  _SHLBUILD
#undef   BASICLOG
#undef   DISCOVER
#undef   TIMEFUNCS
#undef   TIMEINTFS
#undef  _MODBUILD
#undef  _USESEH
#undef   REGPLUGIN
#undef   WFSPLUGIN
#undef   WIDPLUGIN
#undef   DRVPLUGIN
#undef   NOAPLUGIN
#undef   DTMPLUGIN
#undef   VERPLUGIN
#undef   ADMPLUGIN
#endif

#ifdef  _WFSBUILD
#undef   BASICLOG
#undef   DISCOVER
#undef   TIMEFUNCS
#undef   TIMEINTFS
#undef  _MODBUILD
#undef  _USESEH
#undef   REGPLUGIN
#undef   WIDPLUGIN
#undef   SHLPLUGIN
#undef   DRVPLUGIN
#undef   NOAPLUGIN
#undef   DTMPLUGIN
#undef   VERPLUGIN
#undef   ADMPLUGIN
#endif

#ifndef  REGPLUGIN
#undef   INMEMREG
#define  CONFIGREG
#undef   REGNOTIFY
#undef   REGDBASE
#endif

#ifndef  WFSPLUGIN
#undef   INMEMWFS
#ifndef  DRVPLUGIN
#undef   REDIRPRF
#endif
#undef   MERGEDRV
#endif

#ifndef  DRVPLUGIN
#undef   INMEMWFS
#undef   DRVVIRTS
#endif

#ifndef  SHLPLUGIN
#undef  _SHELLEXTRAS
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "frameWork.h"
#include "resource.h"
#include <time.h>

#ifdef    BASICLOG
#include <tlhelp32.h>
#endif

#ifdef  REGPLUGIN
#pragma comment(lib, "advapi32.lib")
#endif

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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef  DEFERHKS
#if     defined(BASICLOG) || defined(PRCPLUGIN) || defined(REGPLUGIN) || defined(WFSPLUGIN)
DWORD   WINAPI DeferredThreadProc(LPVOID lParam);
#endif
#endif

#ifdef  BASICLOG
#ifdef _JPEANSI
BOOL    GetExeParent (DWORD   pid,     LPCSTR  module, MODULEENTRY32& me32);
BOOL    GetModule    (DWORD   pid,     LPCSTR  module, MODULEENTRY32& me32);
LPSTR   GetVersionStr(HMODULE hModule, LPSTR   version, size_t versize);
#else
BOOL    GetExeParent (DWORD   pid,     LPCWSTR module, MODULEENTRY32W& me32);
BOOL    GetModule    (DWORD   pid,     LPCWSTR module, MODULEENTRY32W& me32);
LPWSTR  GetVersionStr(HMODULE hModule, LPWSTR  version, size_t versize);
#endif
#endif

void    ReduceMemory();
void    SetHooksWithSEH(bool winNT);
void    SuspendProcess();
void    ShowErrorMsg(LPCSTR message, LPCSTR exePath, bool choose, bool& error);
BOOL    VerifyParent(bool verPar);

#ifdef  VERPLUGIN
astring DLLVersion(LPCSTR dllfile);
#endif

#ifdef  BASICLOG
void    LogInfo(const FILETIME& attbegFTim, const FILETIME& attendFTim,
				const FILETIME& hksbegFTim, const FILETIME& hksendFTim,
				HMODULE hDLL, bool winNT, bool skipIni);
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _LOGBUILD // from win32.cpp - need these here for utility funcs
void    LogToIni(LPCSTR  msg, bool indent=true);
void    LogToIni(LPCWSTR msg, bool indent=true);
#define LOGTOINI(msg, indent) LogToIni(msg, indent)
#else
#define LOGTOINI(msg, indent)
#endif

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
//using     namespace utl;
#include "discovery.h"
#include "ipcData.h"

#if PIPEVERS < PIPEVERS3
#undef  _TGT9x // can't support 9x with "old" ipc data passing since it uses named pipes
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//int       gKeysGet  = 0;
//int       gClassGet = 0;
//int       gValsGet  = 0;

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
#ifdef   _TESTINJECTOR2
bool      gUseHooks    = false;
#else
bool      gUseHooks    = true;
#endif
bool      gSkipIni     = false;
bool      gSkipMem     = false;
bool      gIniting     = true;

#ifdef _USENTDLL2
bool      gHookNT      = true;
#else
bool      gHookNT      = false;
#endif

#ifdef _USESEH
bool      gUseSEH      = true;
#endif

#ifdef BASICLOG
BYTE      gLogRunInfo  = 0;
astring   gLogRunPathA;
wstring   gLogRunPathW;
FILETIME  gCreateFTim, gAttBegFTim, gAttEndFTim, gHksBegFTim, gHksEndFTim;
#endif

#ifdef DISCOVER
astring   gDiscoveryPathA;
wstring   gDiscoveryPathW;
FILETIME  gDiscovTim;
#endif

#ifdef USELOCK
utl::CritSect gSerialize;
bool          gSerializeIt = false;
#endif

bool      gTimeFuncs   = false;
FILETIME  gFuncsInit   = { 0xFFFFFFFF, 0x7FFFFFFF };

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// Thread-local global variables

#ifdef TLSBYPASS
#ifdef TIMEFUNCS
utl::ThreadLocalStorage<DWORD>     gTimer;              //
#endif
#ifdef _MODBUILD
utl::ThreadLocalStorage<CHAR*>     gsCaller(MAXPATH);   // holds the calling module's name
#endif
#ifdef _USESEH
utl::ThreadLocalStorage<CHAR*>     gsHooker(MAXPATH);   // holds the called hooked api's name
//utl::ThreadLocalStorage<DWORD>     gpHookAddr;          // holds the called hooked api's entry point
utl::ThreadLocalStorage<ULONG_PTR> gpHookAddr;          // holds the called hooked api's entry point
#endif
#ifdef REDIRPRF
utl::ThreadLocalStorage<BOOL>      gMyIniCall(0, TRUE); // bypass GetCaller calls for ini api functions
#endif
#ifdef REGPLUGIN
utl::ThreadLocalStorage<int>       gByPassReg(0, 1);    // if on, bypass registry redirections
#endif
#ifdef WFSPLUGIN
utl::ThreadLocalStorage<int>       gByPassWFS(0, 1);    // if on, bypass file system redirections
#endif
#ifdef WIDPLUGIN
utl::ThreadLocalStorage<int>       gByPassGDI(0, 1);    // if on, bypass gdi redirections
#endif
#ifdef PRCPLUGIN
utl::ThreadLocalStorage<BOOL>      gByPassPrc(0, TRUE); // if on, bypass process creation redirections
#endif
#ifdef DRVPLUGIN
utl::ThreadLocalStorage<int>       gByPassDrv(0, 1);    // if on, bypass fake drive redirections
#endif
#ifdef DISCOVER
utl::ThreadLocalStorage<BOOL>      gByPassDis(0, TRUE); // if on, bypass usage discovery logging
#endif
#ifdef _USENTDLL
utl::ThreadLocalStorage<int>       gByPassNTD(0, 1);    // if on, bypass file system ntdll redirections
#endif

#else  // TLSBYPASS

#ifdef TIMEFUNCS
DWRD      gTimer            = 0;
#endif
#ifdef _MODBUILD
CHAR      gsCaller[MAXPATH] = "";
#endif
#ifdef _USESEH
CHAR      gsHooker[MAXPATH] = "";
//DWORD     gpHookAddr        = 0;
ULONG_PTR gpHookAddr        = 0;
#endif
#ifdef REDIRPRF
BOOL      gMyIniCall        = FALSE;
#endif
#ifdef REGPLUGIN
int       gByPassReg        = 0;
#endif
#ifdef WFSPLUGIN
int       gByPassWFS        = 0;
#endif
#ifdef WIDPLUGIN
BOOL      gByPassGDI        = 0;
#endif
#ifdef PRCPLUGIN
BOOL      gByPassPrc        = TRUE;
#endif
#ifdef DRVPLUGIN
int       gByPassDrv        = 0;
#endif
#ifdef DISCOVER
BOOL      gByPassDis        = FALSE;
#endif
#ifdef _USENTDLL
int       gByPassNTD        = 0;
#endif

#endif // TLSBYPASS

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

#ifdef DRVPLUGIN
fnline  void ByPassDrvBeg() { gByPassDrv++; }
fnline  void ByPassDrvEnd() { gByPassDrv--; }
#else
#define ByPassDrvBeg()
#define ByPassDrvEnd()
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
	ByPassDrvBeg();
	ByPassWFSBeg();
}

// ----------------------------------------------------------------------------
void ByPassAllEnd()
{
	ByPassWFSEnd();
	ByPassDrvEnd();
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

// CodeBlocks 10.05 included mingw version

#if __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
	BOOL   ret = ::UnmapViewOfFile((LPVOID)addr);
#else
	BOOL   ret = ::UnmapViewOfFile(addr);
#endif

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
	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - begin *************************", false);

	ghInstance = hDLL;

#ifdef DISCOVER
	GetSystemTimeAsFileTime(&gDiscovTim);
#endif

#ifdef BASICLOG
	gAttBegFTim = sys::GetFTime();
	AppLog::Init(gLogRunInfo);
#endif

	bool  exitProcess = false;
	bool  winNT       = GetModuleHandleA("ntdll.dll") != NULL;

#ifdef _TGT9x
	Win32Init(winNT);
#endif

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
//		commented out to help speed up the load time and so that other launchers can
//		be used besides JauntePE

//		if( VerifyParent(true) )
////		{
////			if( exitProcess == false )
////			{
////				LPCSTR msg = "Failed to retrieve the application's settings from the launcher process.";
////				ShowErrorMsg(msg, aexeName, false, exitProcess);
////			}
////		}
////		else
////		{
////			LPCSTR msg = "The " DLLNAMEA " dll is only usable with applications that\nare started with the same version of the " APPNAMEA " launcher.";
////			ShowErrorMsg(msg, aexeName, false, exitProcess);
////		}

		gUseHooks = false;
		return TRUE;
	}

	if( ((pipeData*)pipeBuff)->version != PIPEVERS )
	{
//		if( !VerifyParent(false) )
//		{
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
//		}
	}

	if( exitProcess == false && gUseHooks )
		HookLibInit(hDLL, exitProcess);

	if( exitProcess )
		ExitProcess(0);

	memcpy(&gPipeData, pipeBuff, PIPESIZE);

	LOGMIS("jauntePE::ProcessAttach: gPipeData.regIni", gPipeData.regIni, true);
	LOGMIS("jauntePE::ProcessAttach: gPipeData.regDat", gPipeData.regDat, true);
	LOGMIS("jauntePE::ProcessAttach: gPipeData.wfsIni", gPipeData.wfsIni, true);
	LOGMIS("jauntePE::ProcessAttach: gPipeData.wfsDat", gPipeData.wfsDat, true);

#ifdef BASICLOG
	gLogRunInfo = gPipeData.logRunInfo;
#endif

	gSkipIni = MemIniInit((LPCWSTR)NULL, false);

	if( gSkipIni )
	{
		gSkipIni = gMemIni.Get("Launch", "MemIni", "0") == "1";

		if( gSkipIni == false )
			gSkipMem =  true;
	}

#ifdef REGPLUGIN
	reg::Init(gSkipIni, gPipeData);
#endif

#ifdef WFSPLUGIN
	wfs::Init(gSkipIni, gPipeData);
#endif

////#if !defined(REGPLUGIN) && !defined(WFSPLUGIN)
////	prt::Init(gSkipIni, gPipeData);
////#endif

	dsc::Init();

	gHookAll = gHokExcludesA.size() == 0 && gHokIncludesA.size() == 0 &&
			   gIniExcludesA.size() == 0 && gIniIncludesA.size() == 0;

#ifdef _MODBUILD
#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	if( gModIncludesA.size() == 0 && gModExcludesA.size() == 0 )
	{
		if( gPipeData.discovery == 0 )
			gModGetCaller = false; // don't need caller when defaulted
	}
#endif
#endif

#ifdef WFSPLUGIN
	gWFSExcludeAll  = wfs::gWFSExcludesA.size() == 1 && wfs::gWFSExcludesA[0]     == "*";
	gWFSCheckSkip   = wfs::gWFSIncludesA.size() >  0 || wfs::gWFSExcludesA.size() >   0;
	gWFSCheckIgnore = wfs::gWFSIgnoresA. size() >  0;

	// NOTE: WHAT IS/WAS THE "# EXCLUDED MUST NOT BE 1" TEST FOR?
//	if( gPipeData.excAppDir && !gWFSExcludeAll && gWFSExcludes.size() != 1 )
	if( gPipeData.excAppDir && !gWFSExcludeAll )
	{
#ifdef _JPEANSI
		CHAR ddir[MAXPATH],  sdir[MAXPATH];
		_splitpath(gaexePath, ddir, sdir, NULL, NULL);
		sdir[strlen(sdir)-1] = '\0'; // get rid of trailing slash
		strcat(ddir, sdir);
		wfs::gWFSExcludesA.push_back(ddir);
		wfs::gWFSExcludesW.push_back(CharToWChar(ddir));
#else
		WCHAR ddir[MAXPATH],  sdir[MAXPATH];
		_wsplitpath(gwexePath, ddir, sdir, NULL, NULL);
		sdir[wcslen(sdir)-1] = L'\0'; // get rid of trailing slash
		wcscat(ddir, sdir);
		wfs::gWFSExcludesW.push_back(ddir);
		wfs::gWFSExcludesA.push_back(WCharToChar(ddir));
#endif
		gWFSCheckSkip = true;

		#ifdef _LOGBUILD
		CHAR     msg[MAXPATH];
		_snprintf(msg, SIZEOF(msg), "***** ADDING APP PATH \"%s\" TO THE WFS EXCLUDES LIST", ddir);
		LogToIni(msg, false);
		#endif
	}
#endif

#ifdef REGPLUGIN
	gRegExcludeAll  = reg::gRegExcludesA.size()    == 1 && reg::gRegExcludesA[0]        == "*";
	gRegCheckSkip   = reg::gRegIncludesA.size()    >  0 || reg::gRegExcludesA.size()    >   0;
	gRegCheckIgnore = reg::gRegIgnoresA. size()    >  0;
	gRegCheckTemp   = reg::gDotRegIncludesA.size() >  0 || reg::gDotRegExcludesA.size() >   0;
	gRegCheckToken  = reg::gRegTokIncludesA.size() >  0 || reg::gRegTokExcludesA.size() >   0;
#endif

	#ifdef _LOGBUILD
	{
//		gModGetCaller = true;
		CHAR   msg[1024];
		LPCSTR yes = "yes", no = "no";
		_snprintf(msg, SIZEOF(msg), "HookAll=%s, ModGetCaller=%s, "
					  "WFSExcludeAll=%s, WFSCheckSkip=%s, WFSCheckIgnore=%s, "
					  "RegExcludeAll=%s, RegCheckSkip=%s, RegCheckIgnore=%s, "
										"RegCheckTemp=%s, RegCheckToken=%s",
				 gHookAll       ? yes : no, gModGetCaller ? yes : no,
				 gWFSExcludeAll ? yes : no, gWFSCheckSkip ? yes : no, gWFSCheckIgnore ? yes : no,
				 gRegExcludeAll ? yes : no, gRegCheckSkip ? yes : no, gRegCheckIgnore ? yes : no,
											gRegCheckTemp ? yes : no, gRegCheckToken  ? yes : no);
		LogToIni(msg,   true);
		gModGetCaller = true;
	}
	#endif

	gPipeMemReg = gPipeData.memReg;

#ifdef REGPLUGIN
#ifdef DISCOVER
	if( gPipeData.redirReg && gPipeData.discovery != 1 )
#else
	if( gPipeData.redirReg )
#endif
	{
		CHAR    mapname[32];
		bool    userMR =  true;
		bool    binary =  false;
		BYTE    memReg =  gPipeData.memReg;
		_snprintf(mapname,  SIZEOF(mapname), DLLNAMEA "reg%lu", GetCurrentProcessId());
		bool    regmap =  reg::MemRegLoadMap(mapname, binary);
		if(    !regmap )  binary = reg::RegProfileSet(userMR);
		if(     regmap && gPipeData.memReg < 4 ) // memmap'd reg but wfs use spec'd
		{	// override the ini setting to get the  memmap'd reg loaded properly
			if( binary )  gPipeData.memReg = 5;  // switch to in-memory binary
			else          gPipeData.memReg = 4;  // switch to in-memory text
			userMR     =  false;
		}

		gMapdMemReg    =  regmap;

		#ifdef INMEMREG
		#ifdef CONFIGREG
		if( gPipeData.memReg )
		#endif
		{
			LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - before .reg memory loading *************************", false);

			if( binary ) reg::MemRegLoadBinary(mapname, regmap);
#ifndef REGMAPWRT
			else         reg::MemRegLoadText  (mapname, regmap);
#endif

			if( userMR )
				gPipeData.memReg = memReg;  // restore the user's setting
#ifdef REGMAPWRT
			else
			if( gMapdMemReg )
				gPipeData.memReg = memReg;  // restore the user's setting
#endif

////			if(	(memReg == 0 &&  binary) || // binary to text
////				(memReg == 1 &&  binary) || // binary to text
////				(memReg == 2 &&  binary) || // binary to text
//////				(memReg == 3 && !binary) || // text   to binary
//////				(memReg == 4 &&  binary) || // binary to text
//////				(memReg == 5 && !binary) )  // text   to binary
////				(memReg == 3 && !binary) )  // text   to binary
#if     _JPEBUILD >= 0x00060000
			if(	(memReg == 0 &&  binary) || // binary to text
				(memReg == 1 &&  binary) || // binary to text
				(memReg == 2 &&  binary) || // binary to text
				(memReg == 3 && !binary) || // text   to binary
//				(memReg >= 0 &&  memReg  <= 2 && !binary) ) // force text to binary
				(memReg <= 2 && !binary) )  // force text to binary
#else
			if(	(memReg == 0 &&  binary) || // binary to text
				(memReg == 1 &&  binary) || // binary to text
				(memReg == 2 &&  binary) || // binary to text
				(memReg == 3 && !binary) )  // text   to binary
#endif
			{
				// type change - force a .reg file update if not memory mapped
				reg::gMemKeysSave = !reg::gMemKeysMapd;
			}

			LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - after  .reg memory loading *************************", false);
		}
		#endif
	}

	reg::KeyName::Init(); // prime the sys reg key lookup before the hooks are applied
#endif

////	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - before api hooking         *************************", false);
////	SetHooksWithSEH(winNT);
////	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - after  api hooking         *************************", false);

#if defined(REGPLUGIN) && defined(INMEMREG)
	if( gPipeData.filReg )
		reg::MemRegCreateHierarchy(false);

	#ifdef _LOGBUILD
	if( gPipeData.redirReg && gPipeData.memReg )
		reg::MemRegDump();
	#endif
#endif

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - before api hooking         *************************", false);
	SetHooksWithSEH(winNT);
	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - after  api hooking         *************************", false);

#ifdef BASICLOG
	gAttEndFTim = sys::GetFTime();
#endif

#if defined(BASICLOG) || defined(PRCPLUGIN) ||  defined(REGPLUGIN)  || defined(WFSPLUGIN)
#ifdef DEFERHKS
	bool deferHooks = gPipeData.launchApp   && (gIniIncludesA.size() || gIniExcludesA.size());
#else
	bool deferHooks = false;
#endif
#else
	bool deferHooks = false;
#endif

#ifdef BASICLOG
//	if( !deferHooks )
//	{
//		#ifdef BASICLOG
		LogInfo(gAttBegFTim, gAttEndFTim, gHksBegFTim, gHksEndFTim, hDLL, winNT, gSkipIni);
//		#endif
//		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to close pipe", false);
//		PipeClose();
//		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - pipe closed", false);
//	}
#endif

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to close pipe", false);
	PipeClose();
	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - pipe closed",         false);

#ifndef WIDPLUGIN
	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to clear in-memory ini", false);
	gMemIni.clear(); // can't ever do this when wid plugin in use due to possible WndPos usage
	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - in-memory ini cleared",        false);
#endif

////	{	// test for hooking a service
////		pipeData pd = gPipeData;
////
////		gPipeData.redirMisc = true;
////		gPipeData.redirMSI  = true;
////		gPipeData.redirReg  = false;
////		gPipeData.redirWFS  = false;
////		gPipeData.memReg    = 0;
////
////		ServiceHook("RpcSs");
////
////		gPipeData = pd;
////	}

#ifdef BASICLOG
	if( gLogRunInfo )
	{
		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to init app logging",   false);
//		ByPassDrvBeg();
//		ByPassWFSBeg();
		AppLog::Stop();
		AppLog::Init(gLogRunInfo, false);
//		ByPassWFSEnd();
//		ByPassDrvEnd();
		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - app logging inited",          false);
	}
#endif

	ByPassAllEnd();

	if( winNT && gPipeData.launchApp )
	{
		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to reduce WS and heaps", false);
		ReduceMemory();
		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - WS and heaps reduced",         false);
	}

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to enable hook processing", false);
	if( gUseHooks )
		gCallSyst = false; // allow hooks to begin processing calls
	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - hook processing enabled",         false);

#ifdef WFSPLUGIN
	if( gPipeData.redirWFS )
	{
		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to register fonts", false);
		wfs::SetWFSFonts(true); // do here in case fake drive is used for redirected storage
		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - fonts registered",        false);
	}
#endif

	dsc::Exec();

////	if( winNT && gPipeData.launchApp )
////	{
////		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to reduce WS and heaps", false);
////		ReduceMemory();
////		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - WS and heaps reduced",         false);
////	}

	if( gPipeData.suspended )
		SuspendProcess();

#ifdef DEFERHKS
#if    defined(BASICLOG) || defined(PRCPLUGIN) || defined(REGPLUGIN) || defined(WFSPLUGIN)
//	if( deferHooks )
	if( gUseHooks && deferHooks )
	{
		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - about to create deferred hooks thread", false);
		DWORD  tid;
		HANDLE hThread = CreateThread(NULL, 0, DeferredThreadProc, UlongToPtr(GetCurrentThreadId()), 0, &tid);
		#ifdef WIDPLUGIN
		if( !gPipeData.launchApp && wid::gIdentMode )
			wid::gDeferThread = hThread;
		else
		#endif
		ext::CloseHandle(hThread);
		gIniting = false;
		LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - deferred hooks thread created",         false);
	}
#endif
#endif

//#ifdef _USESEH
//	SetUnhandledExceptionFilter(prevFilter);
//	SetErrorMode(prevErrMode);
//#endif

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - returning", false);
	return TRUE;
}

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL ProcessDetach(HMODULE hDLL)
{
	LOGTOINI("*************************" DLLNAMEA "::ProcessDetach - begin *************************", false);

#ifdef WFSPLUGIN
	if( gPipeData.redirWFS )
		wfs::SetWFSFonts(false);
#endif

	gCallSyst = true; // force all hook functions to only call their respective api functions

#if defined(REGPLUGIN) && defined(INMEMREG)
	if( gUseHooks && gPipeData.redirReg )
	{
//		reg::MemRegClearOutTemps();

#ifdef REGDBASE
		if( reg::gMemKeys.DBase() )
		{
#ifdef REGMAPWRT
			CHAR mapname[32];
			_snprintf(mapname, SIZEOF(mapname), DLLNAMEA "reg%lu", GetCurrentProcessId());
			reg::MemRegUnLoadMap(mapname, gMapdMemReg, gPipeData.memReg == 3, false);
#else
			reg::MemRegUnload(false);
#endif
		}
		else
#endif
		if( gPipeData.memReg == 2 || gPipeData.memReg == 3 || reg::gMemKeysSave )
		{
#ifdef REGMAPWRT
			CHAR mapname[32];
			_snprintf(mapname, SIZEOF(mapname), DLLNAMEA "reg%lu", GetCurrentProcessId());
			reg::MemRegUnLoadMap(mapname, gMapdMemReg, gPipeData.memReg == 3, false);
#else
			reg::MemRegUnload(false);
#endif
		}
	}
#endif

#ifdef BASICLOG
	dsc::DumpLog();

	#ifdef _LOGBUILD
	#define LOGRUNINFO(msg)   \
		LogToIni(msg, false); \
		if( gLogRunInfo )     \
			AppLog::Log(msg, false, true)
	#else
	#define LOGRUNINFO(msg)   \
		if( gLogRunInfo )     \
			AppLog::Log(msg)
	#endif

//	if( gLogRunInfo > 1 || (gLogRunInfo && gTimeFuncs) )
	if( gLogRunInfo )
	{
		FILE*  file   = NULL;
		size_t len    = 0, f      = 1;
		size_t tcalls = 0, ttimes = 0;
		size_t rcalls = 0;
		size_t pcalls,     ptimes,  tpcall;

		if( file = fopen(gLogRunPathA.c_str(), "ab") )
		{
			if( gFuncsInit.dwLowDateTime  == 0xFFFFFFFF &&
				gFuncsInit.dwHighDateTime == 0x7FFFFFFF )
//				fprintf(file, "         (idle input time not determined)\r\n\r\n");
				fprintf(file, "         (idle input time not determined)\r\n");
			else
//				fprintf(file, " %05lu ms for idle input to occur\r\n\r\n",
				fprintf(file, " %05lu ms for idle input to occur\r\n",
						sys::GetMTimeDif(gCreateFTim, gFuncsInit));

			fprintf(file, " %05lu open reg keys max index\r\n",    reg::OpenRegKeyMaxIndex());
			fprintf(file, " %05lu open reg keys max hKey\r\n\r\n", reg::OpenRegKeyMaxhKey());

			fprintf(file, " %5d out of %d requested api functions successfully hooked\r\n", gHookOkay, gHookWant);

			if( gHookToDoList.size() )
			{
				LPCSTR  status;

				fprintf(file, "       The following were not available at startup:\r\n");

				for( size_t f = 0; f < gHookToDoList.size(); f++ )
				{
					switch( gHookToDoList[f].hooked )
					{
					case 0:  status = "was never hooked";       break;
					case 1:  status = "was eventually hooked";  break;
					case 2:  status = "hooking attempt failed"; break;
					default: status = "unknown hooking status"; break;
					}

					fprintf(file, "           %s (%s)\r\n", gHookToDoList[f].name.c_str(), status);
				}
			}

			if( gHookFailList.size() )
			{
				fprintf(file, "       The following were not hooked:\r\n");

				for( size_t f = 0; f < gHookFailList.size(); f++ )
				{
					fprintf(file, "           %s: rc=%d\r\n",
							gHookFailList[f].name.c_str(), (int)gHookFailList[f].rc);
				}
			}

			fprintf(file, "\r\n");

#ifdef TIMEFUNCS
			if( gTimeFuncs )
			{
				gFuncTimes.Lock();

				bool        init;
				funcTimes   ftBef, ftAft;
				cfuncTimeIt bIt, eIt, tIt;

				bIt = gFuncTimes.begin(); eIt = gFuncTimes.end();

				for( tIt = bIt; tIt != eIt; ++tIt )
				{
					if( tIt->first.name.size() > len )
						len =  tIt->first.name.size();
					tcalls +=  tIt->second.calls;
					rcalls +=  tIt->second.redir;
					ttimes +=  tIt->second.times;
					init    =  CompareFileTime(&gFuncsInit, &tIt->second.start) >= 0;
					if( init ) ftBef.insert(funcTimeVT(tIt->first, tIt->second));
					else       ftAft.insert(funcTimeVT(tIt->first, tIt->second));
				}

				if( !len ) len = 10;

				fprintf(file, "%-*.*s  First     No. of    Total     Percent   Percent   Time(ms)\r\n",   len, len, " ");
				fprintf(file, "%-*.*sCall (ms)   Calls    Time(ms)    Calls      Time    Per Call\r\n",   len, len, "Hooked API");
				fprintf(file, "%-*.*s==============================================================\r\n", len, len, "=================================");

				bIt = ftBef.begin(); eIt = ftBef.end();

				for( tIt = bIt; tIt != eIt; ++tIt )
				{
					pcalls = tcalls            > 0 ? (long)tIt->second.calls*10000/(long)tcalls            : 0;
					ptimes = ttimes            > 0 ? (long)tIt->second.times*10000/(long)ttimes            : 0;
					tpcall = tIt->second.calls > 0 ? (long)tIt->second.times*1000 /(long)tIt->second.calls : 0;
					fprintf(file, "%-*.*s %7lu %6ld/%-6ld %6ld %6ld.%2.2ld %6ld.%2.2ld %6ld.%3.3ld\r\n",
							len, len, tIt->first.name.c_str(), sys::GetMTimeDif(gCreateFTim, tIt->second.start), tIt->second.calls, tIt->second.redir, tIt->second.times,
							pcalls/100, pcalls%100, ptimes/100, ptimes%100, tpcall/1000, tpcall%1000);
				}

				if( ftAft.size() )
					fprintf(file, "%-*.*s----------\r\n", len, len, "---------------------------------");

				bIt = ftAft.begin(); eIt = ftAft.end();

				for( tIt = bIt; tIt != eIt; ++tIt )
				{
					pcalls = tcalls            > 0 ? (long)tIt->second.calls*10000/(long)tcalls            : 0;
					ptimes = ttimes            > 0 ? (long)tIt->second.times*10000/(long)ttimes            : 0;
					tpcall = tIt->second.calls > 0 ? (long)tIt->second.times*1000 /(long)tIt->second.calls : 0;
					fprintf(file, "%-*.*s %7lu %6ld/%-6ld %6ld %6ld.%2.2ld %6ld.%2.2ld %6ld.%3.3ld\r\n",
							len, len, tIt->first.name.c_str(), sys::GetMTimeDif(gCreateFTim, tIt->second.start), tIt->second.calls, tIt->second.redir, tIt->second.times,
							pcalls/100, pcalls%100, ptimes/100, ptimes%100, tpcall/1000, tpcall%1000);
				}

				fprintf(file, "%-*.*s==============================================================\r\n", len, len, "=================================");
				fprintf(file, "%-*.*s         %6ld/%-6ld %6ld\r\n",
						len, len, " ", tcalls, rcalls, ttimes);

				gFuncTimes.Unlock();
			}
#endif
			#ifdef _LOGBUILD
			if( gLogRunInfo > 1 )
			{
				fputs("\r\n", file);
				fputs("===== Log Lines ================================================================\r\n", file);
				AppLog::LogLines(file);
			}
			#endif

			fclose(file);
		}
	}
#endif

	ThreadDetach(hDLL);

	if( !gPipeData.launchApp )
	{
		LOGTOINI("*************************" DLLNAMEA "::ProcessDetach - before api unhooking         *************************", false);

		bool winNT = GetModuleHandleA("ntdll.dll") != NULL;
		UnHookAPIs(gPipeData, winNT, gHookNT);

#ifdef WIDPLUGIN
		if( wid::gDeferThread )
		{
			ResumeThread(wid::gDeferThread);
			ext::CloseHandle(wid::gDeferThread);
			wid::gDeferThread = NULL;
		}
#endif

		LOGTOINI("*************************" DLLNAMEA "::ProcessDetach - after  api unhooking         *************************", false);
	}

	LOGTOINI("*************************" DLLNAMEA "::ProcessDetach - end   *************************", false);

#ifdef _LOGBUILD
	AppLog::Stop();
#endif

#ifdef BASICLOG
	AppLog::Exit();
#endif

	if( gUseHooks )
		HookLibExit();

	dsc::Exit();

	return TRUE;
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL ProcessDetach(HMODULE hDLL)
{
	LOGTOINI("*************************" DLLNAMEA "::ProcessDetach - begin *************************", false);

#ifdef WFSPLUGIN
	if( gPipeData.redirWFS )
		wfs::SetWFSFonts(false);
#endif

	gCallSyst = true; // force all hook functions to only call their respective api functions

#if defined(REGPLUGIN) && defined(INMEMREG)
	if( gUseHooks && gPipeData.redirReg )
	{
//		reg::MemRegClearOutTemps();

#ifdef REGDBASE
		if( reg::gMemKeys.DBase() )
		{
#ifdef REGMAPWRT
			CHAR mapname[32];
			_snprintf(mapname, SIZEOF(mapname), DLLNAMEA "reg%lu", GetCurrentProcessId());
			reg::MemRegUnLoad(mapname, gMapdMemReg, gPipeData.memReg == 3, false);
#else
			reg::MemRegUnload(false);
#endif
		}
		else
#endif
		if( gPipeData.memReg == 2 || gPipeData.memReg == 3 || reg::gMemKeysSave )
		{
#ifdef REGMAPWRT
			CHAR mapname[32];
			_snprintf(mapname, SIZEOF(mapname), DLLNAMEA "reg%lu", GetCurrentProcessId());
			reg::MemRegUnLoad(mapname, gMapdMemReg, gPipeData.memReg == 3, false);
#else
			reg::MemRegUnload(false);
#endif
		}
	}
#endif

#ifdef BASICLOG
	dsc::DumpLog();

	#ifdef _LOGBUILD
	#define LOGRUNINFO(msg)   \
		LogToIni(msg, false); \
		if( gLogRunInfo )     \
			AppLog::Log(msg, false, true)
	#else
	#define LOGRUNINFO(msg)   \
		if( gLogRunInfo )     \
			AppLog::Log(msg)
	#endif

//	if( gLogRunInfo > 1 || (gLogRunInfo && gTimeFuncs) )
	if( gLogRunInfo )
	{
		FILE*  file   = NULL;
		size_t len    = 0, f      = 1;
		size_t tcalls = 0, ttimes = 0;
		size_t rcalls = 0;
		#ifdef TIMEFUNCS
		size_t pcalls,     ptimes,  tpcall;
		#endif

		if( file = _wfopen(gLogRunPathW.c_str(), L"ab") )
		{
////			fwprintf(file, L" %05d enum reg key calls\r\n", gKeysGet);
////			fwprintf(file, L" %05d enum reg key calls wanting class info\r\n", gClassGet);
////			fwprintf(file, L" %05d enum reg val calls\r\n", gValsGet);

			if( gFuncsInit.dwLowDateTime  == 0xFFFFFFFF &&
				gFuncsInit.dwHighDateTime == 0x7FFFFFFF )
				fwprintf(file, L"         (idle input time not determined)\r\n");
			else
				fwprintf(file, L" %05lu ms for idle input to occur\r\n",
						 sys::GetMTimeDif(gCreateFTim, gFuncsInit));

			fwprintf(file, L" %05lu open reg keys max index\r\n",    reg::OpenRegKeyMaxIndex());
			fwprintf(file, L" %05lu open reg keys max hKey\r\n\r\n", reg::OpenRegKeyMaxhKey());

			fwprintf(file, L" %5d out of %d requested api functions successfully hooked\r\n", gHookOkay, gHookWant);

			if( gHookToDoList.size() )
			{
				LPCWSTR  status;

				fwprintf(file, L"       The following were not available at startup:\r\n");

				for( size_t f = 0; f < gHookToDoList.size(); f++ )
				{
					switch( gHookToDoList[f].hooked )
					{
					case 0:  status = L"was never hooked";       break;
					case 1:  status = L"was eventually hooked";  break;
					case 2:  status = L"hooking attempt failed"; break;
					default: status = L"unknown hooking status"; break;
					}

					fwprintf(file, L"           %S (%s)\r\n", gHookToDoList[f].name.c_str(), status);
				}
			}

			if( gHookFailList.size() )
			{
				fwprintf(file, L"       The following were not hooked:\r\n");

				for( size_t f = 0; f < gHookFailList.size(); f++ )
				{
					fwprintf(file, L"           %S: rc=%d\r\n",
							gHookFailList[f].name.c_str(), (int)gHookFailList[f].rc);
				}
			}

			fwprintf(file, L"\r\n");

#ifdef TIMEFUNCS
			if( gTimeFuncs )
			{
				gFuncTimes.Lock();

				bool        init;
				funcTimes   ftBef, ftAft;
				cfuncTimeIt bIt, eIt, tIt;

				bIt = gFuncTimes.begin(); eIt = gFuncTimes.end();

				for( tIt = bIt; tIt != eIt; ++tIt )
				{
					if( tIt->first.name.size() > len )
						len =  tIt->first.name.size();
					tcalls +=  tIt->second.calls;
					rcalls +=  tIt->second.redir;
					ttimes +=  tIt->second.times;
					init    =  CompareFileTime(&gFuncsInit, &tIt->second.start) >= 0;
					if( init ) ftBef.insert(funcTimeVT(tIt->first, tIt->second));
					else       ftAft.insert(funcTimeVT(tIt->first, tIt->second));
				}

				if( !len ) len = 10;

				fwprintf(file, L"%-*.*s  First     No. of    Total     Percent   Percent   Time(ms)\r\n",   len, len, L" ");
				fwprintf(file, L"%-*.*sCall (ms)   Calls    Time(ms)    Calls      Time    Per Call\r\n",   len, len, L"Hooked API");
				fwprintf(file, L"%-*.*s==============================================================\r\n", len, len, L"=================================");

				bIt = ftBef.begin(); eIt = ftBef.end();

				for( tIt = bIt; tIt != eIt; ++tIt )
				{
					pcalls = tcalls            > 0 ? (long)tIt->second.calls*10000/(long)tcalls            : 0;
					ptimes = ttimes            > 0 ? (long)tIt->second.times*10000/(long)ttimes            : 0;
					tpcall = tIt->second.calls > 0 ? (long)tIt->second.times*1000 /(long)tIt->second.calls : 0;
					fwprintf(file, L"%-*.*S %7lu %6ld/%-6ld %6ld %6ld.%2.2ld %6ld.%2.2ld %6ld.%3.3ld\r\n",
							 len, len, tIt->first.name.c_str(), sys::GetMTimeDif(gCreateFTim, tIt->second.start), tIt->second.calls, tIt->second.redir, tIt->second.times,
							 pcalls/100, pcalls%100, ptimes/100, ptimes%100, tpcall/1000, tpcall%1000);
				}

				if( ftAft.size() )
					fwprintf(file, L"%-*.*s----------\r\n", len, len, L"---------------------------------");

				bIt = ftAft.begin(); eIt = ftAft.end();

				for( tIt = bIt; tIt != eIt; ++tIt )
				{
					pcalls = tcalls            > 0 ? (long)tIt->second.calls*10000/(long)tcalls            : 0;
					ptimes = ttimes            > 0 ? (long)tIt->second.times*10000/(long)ttimes            : 0;
					tpcall = tIt->second.calls > 0 ? (long)tIt->second.times*1000 /(long)tIt->second.calls : 0;
					fwprintf(file, L"%-*.*S %7lu %6ld/%-6ld %6ld %6ld.%2.2ld %6ld.%2.2ld %6ld.%3.3ld\r\n",
							 len, len, tIt->first.name.c_str(), sys::GetMTimeDif(gCreateFTim, tIt->second.start), tIt->second.calls, tIt->second.redir, tIt->second.times,
							 pcalls/100, pcalls%100, ptimes/100, ptimes%100, tpcall/1000, tpcall%1000);
				}

				fwprintf(file, L"%-*.*s==============================================================\r\n", len, len, L"=================================");
				fwprintf(file, L"%-*.*s         %6ld/%-6ld %6ld\r\n",
						 len, len, L" ", tcalls, rcalls, ttimes);

				gFuncTimes.Unlock();
			}
#endif
			#ifdef _LOGBUILD
			if( gLogRunInfo > 1 )
			{
				fputws(L"\r\n", file);
				fputws(L"===== Log Lines ================================================================\r\n", file);
				AppLog::LogLines(file);
			}
			#endif

			fclose(file);
		}
	}
#endif

	ThreadDetach(hDLL);

	if( !gPipeData.launchApp )
	{
		LOGTOINI("*************************" DLLNAMEA "::ProcessDetach - before api unhooking         *************************", false);

		bool winNT = GetModuleHandleA("ntdll.dll") != NULL;
		UnHookAPIs(gPipeData, winNT, gHookNT);

#ifdef WIDPLUGIN
		if( wid::gDeferThread )
		{
			ResumeThread(wid::gDeferThread);
			ext::CloseHandle(wid::gDeferThread);
			wid::gDeferThread = NULL;
		}
#endif

		LOGTOINI("*************************" DLLNAMEA "::ProcessDetach - after  api unhooking         *************************", false);
	}

	LOGTOINI("*************************" DLLNAMEA "::ProcessDetach - end   *************************", false);

#ifdef _LOGBUILD
	AppLog::Stop();
#endif

#ifdef BASICLOG
	AppLog::Exit();
#endif

	if( gUseHooks )
		HookLibExit();

	dsc::Exit();

	return TRUE;
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL ThreadAttach(HMODULE hDLL)
{
	LOGTOINI("*************************" DLLNAMEA "::Thread Attach - begin *************************", false);

#ifdef _LOGBUILD
	CHAR     msg[1024];
	_snprintf(msg, SIZEOF(msg), "ThreadID: %lu", GetCurrentThreadId());
	LOGTOINI(msg, true);
#endif

#ifdef TLSBYPASS
#ifdef TIMEFUNCS
	gTimer.Init(0);
#endif
#ifdef _MODBUILD
	gsCaller.Init(new CHAR[MAXPATH]);
	if( (char *)gsCaller ) strcpy((char *)gsCaller, "");
#endif
#ifdef _USESEH
	gsHooker.Init(new CHAR[MAXPATH]);
	if( (char *)gsHooker ) strcpy((char *)gsHooker, "");
	gpHookAddr.Init(0);
#endif
#ifdef REDIRPRF
	gMyIniCall.Init(FALSE);
#endif
#ifdef REGPLUGIN
	gByPassReg.Init(0);
#endif
#ifdef WFSPLUGIN
	gByPassWFS.Init(0);
#endif
#ifdef WIDPLUGIN
	gByPassGDI.Init(0);
#endif
#ifdef PRCPLUGIN
	gByPassPrc.Init(TRUE);
#endif
#ifdef DRVPLUGIN
	drv::TLSInit();
#endif
#ifdef DISCOVER
	gByPassDis.Init(FALSE);
#endif
#ifdef _USENTDLL
	gByPassNTD.Init(0);
#endif
#endif // TLSBYPASS

#ifdef WIDPLUGIN
#ifdef WIDMETHOD3
	if( !gIniting )
	{
		if( gPipeData.drawIcon || gPipeData.drawFrame || gPipeData.flashDisc || gPipeData.iconDisc )
		{
			#ifdef _LRGBUILD
			if( wid::gIdentMode )
			#else
			#if defined(WIDMETHOD1) || defined(WIDMETHOD2)
			if( wid::gIdentMode == 3 )
			#else
			if( wid::gIdentMode )
			#endif
			#endif
			{
				bool winNT = GetModuleHandleA("ntdll.dll") != NULL;
				wid::gThreadHooks.HookThread(GetCurrentThreadId(), winNT);
			}
		}
	}
#endif
#endif

	LOGTOINI("*************************" DLLNAMEA "::Thread Attach - end   *************************", false);

	return TRUE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL ThreadDetach(HMODULE hDLL)
{
	LOGTOINI("*************************" DLLNAMEA "::Thread Detach - begin *************************", false);

#ifdef _LOGBUILD
	CHAR     msg[1024];
	_snprintf(msg, SIZEOF(msg), "ThreadID: %lu", GetCurrentThreadId());
	LOGTOINI(msg, true);
#endif

#ifdef WIDPLUGIN
#ifdef WIDMETHOD3
//	if( !gIniting )
//	{
		if( gPipeData.drawIcon || gPipeData.drawFrame || gPipeData.flashDisc || gPipeData.iconDisc )
		{
			#ifdef _LRGBUILD
			if( wid::gIdentMode )
			#else
			#if defined(WIDMETHOD1) || defined(WIDMETHOD2)
			if( wid::gIdentMode == 3 )
			#else
			if( wid::gIdentMode )
			#endif
			#endif
			{
				wid::gThreadHooks.UnHookThread(GetCurrentThreadId());
			}
		}
//	}
#endif
#endif

#ifdef TLSBYPASS
#ifdef _USENTDLL
	gByPassNTD.DeInit(0);
#endif
#ifdef DISCOVER
	gByPassDis.DeInit(FALSE);
#endif
#ifdef DRVPLUGIN
	drv::TLSDeInit();
#endif
#ifdef PRCPLUGIN
	gByPassPrc.DeInit(TRUE);
#endif
#ifdef WIDPLUGIN
	gByPassGDI.DeInit(0);
#endif
#ifdef WFSPLUGIN
	gByPassWFS.DeInit(0);
#endif
#ifdef REGPLUGIN
	gByPassReg.DeInit(0);
#endif
#ifdef REDIRPRF
	gMyIniCall.DeInit(FALSE);
#endif
#ifdef _USESEH
//	gpHookAddr.DeInit(0);
	if( (char *)gsHooker ) strcpy((char *)gsHooker, "");
#endif
#ifdef _MODBUILD
	if( (char *)gsCaller ) strcpy((char *)gsCaller, "");
#endif
#ifdef TIMEFUNCS
	gTimer.DeInit(0);
#endif
#endif // TLSBYPASS

	LOGTOINI("*************************" DLLNAMEA "::Thread Detach - end   *************************", false);

	return TRUE;
}

#ifdef DEFERHKS
#if    defined(BASICLOG) || defined(PRCPLUGIN) || defined(REGPLUGIN) || defined(WFSPLUGIN)
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD WINAPI DeferredThreadProc(LPVOID lParam)
{
	ByPassAllBeg();

	DWORD   thd1stId = (DWORD)PtrToUlong(lParam); // initial thread's id
	DWORD   prcessId =  GetCurrentProcessId();
	HANDLE  hProcess =  GetCurrentProcess();
	HANDLE  hThread  =  GetCurrentThread();
	HMODULE hUser    =  LoadLibraryA("user32.dll");
	FARPROC pFunc    =  GetProcAddress(hUser, "WaitForInputIdle");

	if( pFunc )
	{
		typedef int (*tdWaitForInputIdle)(HANDLE hProcess, DWORD milliSecs);
		tdWaitForInputIdle pWaitForInputIdle = (tdWaitForInputIdle)pFunc;
		pWaitForInputIdle(hProcess, INFINITE);
	}

	if( hUser )
		FreeLibrary(hUser);

//#ifdef TIMEFUNCS
	gFuncsInit = sys::GetFTime();
//#endif

	SetThreadPriority(hThread, THREAD_PRIORITY_IDLE);

	LOGTOINI("*************************" DLLNAMEA "::DeferredThreadProc - begin *************************", false);

	bool    winNT   = GetModuleHandleA("ntdll.dll") != NULL;
	HMODULE hAdvApi = GetModuleHandleA("advapi32.dll");
	HMODULE hKernel = GetModuleHandleA("kernel32.dll");

	HookLibHookBeg(gPipeData.launchApp);

#ifdef WIDPLUGIN
	// call "setwndhooks" for currently running threads of injected-into-only process
	if( !gPipeData.launchApp && wid::gIdentMode )
		wid::ProcCurrs(winNT, true);
#endif

#ifdef PRCPLUGIN
	if( gPipeData.redirMisc )
	{
		#ifdef BLDFROMAW
		prc::HookAPIsA(gPipeData.redirMSI, winNT);
		prc::HookAPIsW(gPipeData.redirMSI, winNT);
		#else
		prc::HookAPIs (gPipeData.redirMSI, winNT, false);
		#endif
	}
#endif

#ifdef REGPLUGIN
	if( gPipeData.redirReg )
		reg::HookAPIs(winNT, hAdvApi, false);
#endif

#ifdef WFSPLUGIN
	if( gPipeData.redirWFS )
		wfs::HookAPIs(winNT, gHookNT, hKernel, false);
#endif

#ifdef DRVPLUGIN
	drv::HookAPIs(winNT, false);
#endif

	HookLibHookEnd(true);
	ByPassAllEnd();

////#ifdef BASICLOG
////	LogInfo(gAttBegFTim, gAttEndFTim, gHksBegFTim, gHksEndFTim, ghInstance, winNT, gSkipIni);
////#endif
////
////	LOGTOINI("*************************" DLLNAMEA "::DeferredThreadProc - about to close pipe", false);
////	PipeClose();
////	LOGTOINI("*************************" DLLNAMEA "::DeferredThreadProc - pipe closed", false);

	LOGTOINI("*************************" DLLNAMEA "::DeferredThreadProc - end   *************************", false);

#ifdef WIDPLUGIN
	// must keep this thread around, otherwise the "setwndhooks" will be "unhooked"
	if( !gPipeData.launchApp && wid::gIdentMode )
		SuspendThread(wid::gDeferThread);
#endif

	return 0;
}
#endif // BASICLOG PRCPLUGIN REGPLUGIN WFSPLUGIN
#endif // DEFERHKS

#ifdef BASICLOG
#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LogInfo(const FILETIME& attbegFTim, const FILETIME& attendFTim,
			 const FILETIME& hksbegFTim, const FILETIME& hksendFTim,
			 HMODULE hDLL, bool winNT, bool skipIni)
{
	BOOL     ptOkay;
	FILETIME et, kt, ut;

	if( gPipeData.launchApp )
	{
		ptOkay = ntGetProcessTimes(GetCurrentProcess(), &gCreateFTim, &et, &kt, &ut);
	}
	else
		ptOkay = FALSE; // inject only (injected-into process was not launched)

	if( !ptOkay )
		gCreateFTim = attbegFTim;

	#ifdef _LOGBUILD
	#define LOGRUNINFO(msg)   \
		LogToIni(msg, false); \
		if( gLogRunInfo )     \
			AppLog::Log(msg, false, true)
	#else
	#define LOGRUNINFO(msg)   \
		if( gLogRunInfo )     \
			AppLog::Log(msg)
	#endif

	#ifndef _LOGBUILD
	if( gLogRunInfo )
	#endif
	{
		CHAR     wrkdir[MAXPATH];
		CHAR     msg[1024], *yes = "yes", *no = "no", *pd1 = "              ", *pad = "    ", *eol = "\r\n";
		CHAR     ver[32] = "<unknown>";
		astring  name, line;
		astrings log;

		if( !gLogRunPathA.size() )
		{
			CHAR drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH];
			_splitpath(gaexePath, drv, dir, fnm, NULL);
			gLogRunPathA = astring(drv) + dir + fnm + "_" + DLLNAMEA + ".log";
		}

		ByPassAllBeg();

		#ifdef _LOGBUILD
		if( gLogRunInfo )
		#endif
		CreateDirHierarchy(gLogRunPathA.c_str(), NULL);

		#ifdef _LOGBUILD
		if( gLogRunInfo )
		#endif
		AppLog::Start(gLogRunPathA.c_str(), true, false);

		CHAR             lang[128];
		OSVERSIONINFOEXA osvi = { sizeof(osvi) };
		MODULEENTRY32    me32 = { sizeof(me32) };
		DWORD            vers =   GetVersion();

		GetVersionExA((OSVERSIONINFOA*)&osvi);
		GetCurrentDirectoryA(SIZEOF(wrkdir), wrkdir);
		GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SENGLANGUAGE, lang, SIZEOF(lang));
		bool gotPar = GetExeParent(GetCurrentProcessId(), NULL, me32) == TRUE;

		#if   defined(_DEFBUILD)
		LPCSTR bld = "def";
		#elif defined(_DRVBUILD)
		LPCSTR bld = "drv";
		#elif defined(_LOGBUILD)
		LPCSTR bld = "log";
		#elif defined(_LRGBUILD)
		LPCSTR bld = "lrg";
		#elif defined(_MINBUILD)
		LPCSTR bld = "min";
		#elif defined(_NTOBUILD)
		LPCSTR bld = "nto";
		#elif defined(_REGBUILD)
		LPCSTR bld = "reg";
		#elif defined(_SHLBUILD)
		LPCSTR bld = "shl";
		#elif defined(_WFSBUILD)
		LPCSTR bld = "wfs";
		#endif

		LOGRUNINFO(eol);
		_snprintf(msg, SIZEOF(msg), " --- " APPNAMEA " runtime settings for:\r\n");
		LOGRUNINFO(msg);
		LOGRUNINFO(eol);
		_snprintf(msg, SIZEOF(msg), " Executable:   %s (%s)\r\n", gaexePath, gPipeData.launchApp  ? "JPE launched & injected" : "JPE injected only");
		LOGRUNINFO(msg);
		_snprintf(msg, SIZEOF(msg), " Launched by:  %s\r\n",      gotPar                          ? me32.szExePath            : "<unknown>");
		LOGRUNINFO(msg);
		_snprintf(msg, SIZEOF(msg), " Command line: %s\r\n",      GetCommandLineA());
		LOGRUNINFO(msg);
		_snprintf(msg, SIZEOF(msg), " Current dir:  %s\r\n",      wrkdir);
		LOGRUNINFO(msg);
		LOGRUNINFO(eol);
		_snprintf(msg, SIZEOF(msg), " Windows info: %lu.%2.2lu.%lu.%lu  %lu.%lu.%lu.%lu  (%lu.%2.2lu.%lu)  (%s) - %s\r\n",
				   osvi.dwMajorVersion,                  osvi.dwMinorVersion,
				   osvi.dwBuildNumber,                   osvi.dwPlatformId,
				   (DWORD)osvi.wServicePackMajor, (DWORD)osvi.wServicePackMinor,
				   (DWORD)osvi.wSuiteMask,        (DWORD)osvi.wProductType,
				   (DWORD)LOBYTE(LOWORD(vers)),   (DWORD)HIBYTE(LOWORD(vers)),
				   (DWORD)HIWORD(vers),
				   osvi.szCSDVersion, lang);
		LOGRUNINFO(msg);

		#ifdef VERPLUGIN
		_snprintf(msg, SIZEOF(msg), "   Shell info: %s\r\n", DLLVersion("shell32.dll").c_str());
		LOGRUNINFO(msg);
		_snprintf(msg, SIZEOF(msg), "     ShLW api: %s\r\n", DLLVersion("shlwapi.dll").c_str());
		LOGRUNINFO(msg);
		_snprintf(msg, SIZEOF(msg), "     Commctrl: %s\r\n", DLLVersion("comctl32.dll").c_str());
		LOGRUNINFO(msg);
		#endif
		_snprintf(msg, SIZEOF(msg), " %s(User is %s admin)\r\n", pd1, IAmAdmin(winNT) ? "an" : "not an");
		LOGRUNINFO(msg);
		LOGRUNINFO(eol);

		_snprintf(msg, SIZEOF(msg), " %sJPE runtime location: %s\r\n",  pad, gadllPath);
		LOGRUNINFO(msg);
		_snprintf(msg, SIZEOF(msg), " %sJPE runtime version:  %s (%s - %s)\r\n", pad, GetVersionStr(hDLL, ver, SIZEOF(ver)), bld, APIHOOKERA);
		LOGRUNINFO(msg);
		_snprintf(msg, SIZEOF(msg), " %sData pipe version:    %d\r\n",  pad, gPipeData.version);
		LOGRUNINFO(msg);
		#if PIPEVERS > PIPEVERS2
		_snprintf(msg, SIZEOF(msg), " %sOnly use pipe data:   %s\r\n",  pad, gPipeData.justPipeDat ? yes  : no);
		LOGRUNINFO(msg);
		#endif
		_snprintf(msg, SIZEOF(msg), " %sStart suspended:      %s\r\n",  pad, gPipeData.suspended   ? yes  : no);
		LOGRUNINFO(msg);
		_snprintf(msg, SIZEOF(msg), " %sProcess ID:           %lu\r\n", pad, GetCurrentProcessId());
		LOGRUNINFO(msg);
		LOGRUNINFO(eol);

		// just fake the loaded plugins list for now
		static int plugins[] = { 0, 1, 2, 3, 4 };

		for( int p = 0; p < SIZEOF(plugins); p++ )
		{
			log.clear();

			switch( plugins[p] )
			{
			case 0:  prt::Init(skipIni, gPipeData, name, log); break;
			#ifdef WIDPLUGIN
			case 1:  wid::Init(gPipeData, name, log);          break;
			#endif
			#ifdef DRVPLUGIN
			case 2:  drv::Init(gPipeData, name, log);          break;
			#endif
			#ifdef SHLPLUGIN
			case 3:  shl::Init(gPipeData, name, log);          break;
			#endif
			#ifdef NOAPLUGIN
			case 4:  noy::Init(gPipeData, name, log);          break;
			#endif
			default: continue;
			}

			_snprintf(msg, SIZEOF(msg), "-- %s plugin --", name.c_str());
			log.push_front(msg);

			for( astringIt it = log.begin(); it != log.end(); ++it )
			{
				line = *it == eol ? *it : astring(" ") + pad + *it + eol;
				LOGRUNINFO(line.c_str());
			}
		}

		ByPassAllEnd();
	}

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - end   *************************", false);

	CHAR       msg[1024];
	SYSTEMTIME createSTim, attbegSTim, attendSTim;
	ULONG      attbeg = sys::GetMTimeDif(gCreateFTim, attbegFTim);
	ULONG      attend = sys::GetMTimeDif( attbegFTim, attendFTim);
	ULONG      hooker = sys::GetMTimeDif( hksbegFTim, hksendFTim);

	FileTimeToSystemTime(&gCreateFTim, &createSTim);
	FileTimeToSystemTime(& attbegFTim, &attbegSTim);
	FileTimeToSystemTime(& attendFTim, &attendSTim);

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - stats begin *************************", false);

	_snprintf(msg, SIZEOF(msg), " %s at %2.2d:%2.2d:%2.2d.%3.3d (GMT)\r\n", "Process  was created ",
			createSTim.wHour, createSTim.wMinute, createSTim.wSecond, createSTim.wMilliseconds);
	LOGRUNINFO(msg);
	_snprintf(msg, SIZEOF(msg), " %s at %2.2d:%2.2d:%2.2d.%3.3d (GMT)\r\n", "Hook dll was attached",
			attbegSTim.wHour, attbegSTim.wMinute, attbegSTim.wSecond, attbegSTim.wMilliseconds);
	LOGRUNINFO(msg);
	_snprintf(msg, SIZEOF(msg), " %s at %2.2d:%2.2d:%2.2d.%3.3d (GMT)\r\n", "Hook dll was finished",
			attendSTim.wHour, attendSTim.wMinute, attendSTim.wSecond, attendSTim.wMilliseconds);
	LOGRUNINFO(msg);
	_snprintf(msg, SIZEOF(msg), " %5.5lu ms for hook dll attach to begin\r\n",  attbeg);
	LOGRUNINFO(msg);
	_snprintf(msg, SIZEOF(msg), " %5.5lu ms for hook dll attach to finish\r\n", attend);
	LOGRUNINFO(msg);
	_snprintf(msg, SIZEOF(msg), " %5.5lu ms for hooks to be applied (%d%% of dll attach time)\r\n", hooker, hooker*100/attend);
	LOGRUNINFO(msg);

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - stats end   *************************", false);

	if( gLogRunInfo )
	{
		ByPassAllBeg();
		AppLog::Stop();
		AppLog::Init(gLogRunInfo, false);
		ByPassAllEnd();
	}
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LogInfo(const FILETIME& attbegFTim, const FILETIME& attendFTim,
			 const FILETIME& hksbegFTim, const FILETIME& hksendFTim,
			 HMODULE hDLL, bool winNT, bool skipIni)
{
	BOOL     ptOkay;
	FILETIME et, kt, ut;

	if( gPipeData.launchApp )
	{
		ptOkay = ntGetProcessTimes(GetCurrentProcess(), &gCreateFTim, &et, &kt, &ut);
	}
	else
		ptOkay = FALSE; // inject only (injected-into process was not launched)

	if( !ptOkay )
		gCreateFTim = attbegFTim;

	#ifdef _LOGBUILD
	#define LOGRUNINFO(msg)   \
		LogToIni(msg, false); \
		if( gLogRunInfo )     \
			AppLog::Log(msg, false, true)
	#else
	#define LOGRUNINFO(msg)   \
		if( gLogRunInfo )     \
			AppLog::Log(msg)
	#endif

	#ifndef _LOGBUILD
	if( gLogRunInfo )
	#endif
	{
		WCHAR    wrkdir[MAXPATH];
		WCHAR    msg[1024];
		LPCWSTR  yes = L"yes", no = L"no", pd1 = L"              ", pad = L"    ", eol = L"\r\n";
		WCHAR    ver[32] = L"<unknown>";
		wstring  name, line;
		wstrings log;

		if( !gLogRunPathW.size() )
		{
			WCHAR drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH];
			_wsplitpath(gwexePath, drv, dir, fnm, NULL);
			gLogRunPathW = wstring(drv) + dir + fnm + L"_" + DLLNAMEW + L".log";
		}

		ByPassAllBeg();

		#ifdef _LOGBUILD
		if( gLogRunInfo )
		#endif
		CreateDirHierarchy(gLogRunPathW.c_str(), NULL);

		#ifdef _LOGBUILD
		if( gLogRunInfo )
		#endif
		AppLog::Start(gLogRunPathW.c_str(), true, false);

		WCHAR            lang[128];
		OSVERSIONINFOEXW osvi = { sizeof(osvi) };
		MODULEENTRY32W   me32 = { sizeof(me32) };
		DWORD            vers =   GetVersion();

		GetVersionExW((OSVERSIONINFOW*)&osvi);
		GetCurrentDirectoryW(SIZEOF(wrkdir), wrkdir);
		GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SENGLANGUAGE, lang, SIZEOF(lang));
#if PIPEVERS == PIPEVERS5
		bool gotPar = true;
		wcscpy(me32.szExePath, gPipeData.launch);
#else
		bool gotPar = GetExeParent(GetCurrentProcessId(), NULL, me32) == TRUE;
#endif
		#if   defined(_DEFBUILD)
		LPCWSTR bld = L"def";
		#elif defined(_DRVBUILD)
		LPCWSTR bld = L"drv";
		#elif defined(_LOGBUILD)
		LPCWSTR bld = L"log";
		#elif defined(_LRGBUILD)
		LPCWSTR bld = L"lrg";
		#elif defined(_MINBUILD)
		LPCWSTR bld = L"min";
		#elif defined(_NTOBUILD)
		LPCWSTR bld = L"nto";
		#elif defined(_REGBUILD)
		LPCWSTR bld = L"reg";
		#elif defined(_SHLBUILD)
		LPCWSTR bld = L"shl";
		#elif defined(_WFSBUILD)
		LPCWSTR bld = L"wfs";
		#endif

		LOGRUNINFO(eol);
		_snwprintf(msg, SIZEOF(msg), L" --- " APPNAMEW L" runtime settings for:\r\n");
		LOGRUNINFO(msg);
		LOGRUNINFO(eol);
		_snwprintf(msg, SIZEOF(msg), L" Executable:   %s (%s)\r\n", gwexePath, gPipeData.launchApp  ? L"JPE launched & injected" : L"JPE injected only");
		LOGRUNINFO(msg);
		_snwprintf(msg, SIZEOF(msg), L" Launched by:  %s\r\n",      gotPar                          ? me32.szExePath             : L"<unknown>");
		LOGRUNINFO(msg);
		_snwprintf(msg, SIZEOF(msg), L" Command line: %s\r\n",      GetCommandLineW());
		LOGRUNINFO(msg);
		_snwprintf(msg, SIZEOF(msg), L" Current dir:  %s\r\n",      wrkdir);
		LOGRUNINFO(msg);
		LOGRUNINFO(eol);
		_snwprintf(msg, SIZEOF(msg), L" Windows info: %lu.%2.2lu.%lu.%lu  %lu.%lu.%lu.%lu  (%lu.%2.2lu.%lu)  (%s) - %s\r\n",
				   osvi.dwMajorVersion,                  osvi.dwMinorVersion,
				   osvi.dwBuildNumber,                   osvi.dwPlatformId,
				   (DWORD)osvi.wServicePackMajor, (DWORD)osvi.wServicePackMinor,
				   (DWORD)osvi.wSuiteMask,        (DWORD)osvi.wProductType,
				   (DWORD)LOBYTE(LOWORD(vers)),   (DWORD)HIBYTE(LOWORD(vers)),
				   (DWORD)HIWORD(vers),
				   osvi.szCSDVersion, lang);
		LOGRUNINFO(msg);

		#ifdef VERPLUGIN
		_snwprintf(msg, SIZEOF(msg), L"   Shell info: %s\r\n",     DLLVersion("shell32.dll").c_str());
		LOGRUNINFO(msg);
		_snwprintf(msg, SIZEOF(msg), L"     ShLW api: %s\r\n",     DLLVersion("shlwapi.dll").c_str());
		LOGRUNINFO(msg);
		_snwprintf(msg, SIZEOF(msg), L"     Commctrl: %s\r\n",     DLLVersion("comctl32.dll").c_str());
		LOGRUNINFO(msg);
		#endif
		_snwprintf(msg, SIZEOF(msg), L" %s(User is %s admin)\r\n", pd1, IAmAdmin(winNT) ? L"an" : L"not an");
		LOGRUNINFO(msg);
		LOGRUNINFO(eol);

		_snwprintf(msg, SIZEOF(msg), L" %sJPE runtime location: %s\r\n",  pad, gwdllPath);
		LOGRUNINFO(msg);
		_snwprintf(msg, SIZEOF(msg), L" %sJPE runtime version:  %s (%s - %s)\r\n", pad, GetVersionStr(hDLL, ver, SIZEOF(ver)), bld, APIHOOKERW);
		LOGRUNINFO(msg);
		_snwprintf(msg, SIZEOF(msg), L" %sData pipe version:    %d\r\n",  pad, gPipeData.version);
		LOGRUNINFO(msg);
		#if PIPEVERS > PIPEVERS2
		_snwprintf(msg, SIZEOF(msg), L" %sOnly use pipe data:   %s\r\n",  pad, gPipeData.justPipeDat ? yes  : no);
		LOGRUNINFO(msg);
		#endif
		_snwprintf(msg, SIZEOF(msg), L" %sStart suspended:      %s\r\n",  pad, gPipeData.suspended   ? yes  : no);
		LOGRUNINFO(msg);
		_snwprintf(msg, SIZEOF(msg), L" %sProcess ID:           %lu\r\n", pad, GetCurrentProcessId());
		LOGRUNINFO(msg);
		LOGRUNINFO(eol);

		// just fake the loaded plugins list for now
		static int plugins[] = { 0, 1, 2, 3, 4 };

		for( int p = 0; p < SIZEOF(plugins); p++ )
		{
			log.clear();

			switch( plugins[p] )
			{
			case 0:  prt::Init(skipIni, gPipeData, name, log); break;
			#ifdef WIDPLUGIN
			case 1:  wid::Init(gPipeData, name, log);          break;
			#endif
			#ifdef DRVPLUGIN
			case 2:  drv::Init(gPipeData, name, log);          break;
			#endif
			#ifdef SHLPLUGIN
			case 3:  shl::Init(gPipeData, name, log);          break;
			#endif
			#ifdef NOAPLUGIN
			case 4:  noy::Init(gPipeData, name, log);          break;
			#endif
			default: continue;
			}

			_snwprintf(msg, SIZEOF(msg), L"-- %s plugin --", name.c_str());
			log.push_front(msg);

			for( wstringIt it = log.begin(); it != log.end(); ++it )
			{
				line = *it == eol ? *it : wstring(L" ") + pad + *it + eol;
				LOGRUNINFO(line.c_str());
			}
		}

		ByPassAllEnd();
	}

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - end   *************************", false);

	WCHAR      msg[1024];
	SYSTEMTIME createSTim, attbegSTim, attendSTim;
	ULONG      attbeg = sys::GetMTimeDif(gCreateFTim, attbegFTim);
	ULONG      attend = sys::GetMTimeDif( attbegFTim, attendFTim);
	ULONG      hooker = sys::GetMTimeDif( hksbegFTim, hksendFTim);

	FileTimeToSystemTime(&gCreateFTim, &createSTim);
	FileTimeToSystemTime(& attbegFTim, &attbegSTim);
	FileTimeToSystemTime(& attendFTim, &attendSTim);

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - stats begin *************************", false);

	_snwprintf(msg, SIZEOF(msg), L" %s at %2.2d:%2.2d:%2.2d.%3.3d (GMT)\r\n", L"Process  was created ",
			   createSTim.wHour, createSTim.wMinute, createSTim.wSecond, createSTim.wMilliseconds);
	LOGRUNINFO(msg);
	_snwprintf(msg, SIZEOF(msg), L" %s at %2.2d:%2.2d:%2.2d.%3.3d (GMT)\r\n", L"Hook dll was attached",
			   attbegSTim.wHour, attbegSTim.wMinute, attbegSTim.wSecond, attbegSTim.wMilliseconds);
	LOGRUNINFO(msg);
	_snwprintf(msg, SIZEOF(msg), L" %s at %2.2d:%2.2d:%2.2d.%3.3d (GMT)\r\n", L"Hook dll was finished",
			   attendSTim.wHour, attendSTim.wMinute, attendSTim.wSecond, attendSTim.wMilliseconds);
	LOGRUNINFO(msg);
	_snwprintf(msg, SIZEOF(msg), L" %5.5lu ms for hook dll attach to begin\r\n",  attbeg);
	LOGRUNINFO(msg);
	_snwprintf(msg, SIZEOF(msg), L" %5.5lu ms for hook dll attach to finish\r\n", attend);
	LOGRUNINFO(msg);
	_snwprintf(msg, SIZEOF(msg), L" %5.5lu ms for hooks to be applied (%d%% of dll attach time)\r\n", hooker, hooker*100/attend);
	LOGRUNINFO(msg);

	LOGTOINI("*************************" DLLNAMEA "::ProcessAttach - stats end   *************************", false);

	if( gLogRunInfo )
	{
		ByPassAllBeg();
		AppLog::Stop();
		AppLog::Init(gLogRunInfo, false);
		ByPassAllEnd();
	}
}

#endif // _JPEANSI
#endif // BASICLOG

#ifdef VERPLUGIN
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <shlwapi.h>

#ifndef DLLVERSIONINFO2
typedef struct _DLLVERSIONINFO2
{
	DLLVERSIONINFO info1;
	DWORD          dwFlags;
	ULONGLONG      ullVersion;
}	DLLVERSIONINFO2;
#endif

#ifndef MAKEDLLVERULL
#define MAKEDLLVERULL(major, minor, build, qfe) \
		(((ULONGLONG)(major) << 48) | \
		 ((ULONGLONG)(minor) << 32) | \
		 ((ULONGLONG)(build) << 16) | \
		 ((ULONGLONG)(  qfe) <<  0))
#endif

// ----------------------------------------------------------------------------
astring DLLVersion(LPCSTR dllfile)
{
	bool    free = false;
	HMODULE hDLL = GetModuleHandleA(dllfile);
	astring ret  = "0.0.0.0";

	if( hDLL == NULL )
	{
		hDLL =  LoadLibraryA(dllfile);
		free =  true;
	}

	if( hDLL )
	{
		DLLGETVERSIONPROC pDllGetVersion = (DLLGETVERSIONPROC)GetProcAddress(hDLL, "DllGetVersion");

		if( pDllGetVersion )
		{
			DLLVERSIONINFO2 dvi = { sizeof(dvi), 0, 0, 0, 0, 0, 0 };
			HRESULT         hr  = (*pDllGetVersion)((DLLVERSIONINFO*)&dvi);

			if( SUCCEEDED(hr) )
			{
				CHAR      nbr[1024];
				w_snprintfA(nbr, "%lu.%2.2lu.%lu.%lu (%lu-%lu.%2.2lu.%lu.%lu)",
						  dvi.info1.dwMajorVersion, dvi.info1.dwMinorVersion,
						  dvi.info1.dwBuildNumber,  dvi.info1.dwPlatformID,
						  dvi.dwFlags,
						  (DWORD)HIWORD(HIDWORD(dvi.ullVersion)),
						  (DWORD)LOWORD(HIDWORD(dvi.ullVersion)),
						  (DWORD)HIWORD(LODWORD(dvi.ullVersion)),
						  (DWORD)LOWORD(LODWORD(dvi.ullVersion)));
				ret =     nbr;
			}
		}

		if( free )
			FreeLibrary(hDLL);
	}

	return ret;
}
#endif // VERPLUGIN

#ifdef  BASICLOG
#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL GetExeParent(DWORD pid, LPCSTR module, MODULEENTRY32& me32)
{
	HANDLE hpSnap;
	CHAR   pmod[MAXPATH];

	PROCESSENTRY32 pe32   = { sizeof(pe32), 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	bool           gotpid =   true;
	bool           get1st =   true;
	DWORD          ppid   =   0;
	BOOL           ret    =   FALSE;

	while( gotpid )
	{
		if( get1st )
		{
			hpSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
			gotpid = Process32First(hpSnap, &pe32) == TRUE;
			get1st = false;
		}

		if( gotpid && pe32.th32ProcessID == pid )
		{
			if( module )
			{
				if( ppid == 0 )
					ppid =  pe32.th32ParentProcessID;
				break;
			}

			if( ppid )
			{
				CHAR   ext[MAXPATH];
				_splitpath(pe32.szExeFile, NULL, NULL, pmod, ext);
				strcat(pmod, ext);
				module = pmod;
				break;
			}

			ext::CloseHandle(hpSnap); // done with current process

			ppid   =  pe32.th32ParentProcessID;
			pid    =  ppid;
			get1st =  true;      // loop through again to find parent
		}

		if( gotpid && get1st == false )
			gotpid =  Process32Next(hpSnap, &pe32) == TRUE;
	}

	if( ppid && module )
		ret = GetModule(ppid, module, me32);

	if( hpSnap != (HANDLE)-1 )
		ext::CloseHandle(hpSnap);

	return ret;
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
BOOL GetExeParent(DWORD pid, LPCWSTR module, MODULEENTRY32W& me32)
{
	HANDLE hpSnap;
	WCHAR  pmod[MAXPATH];

	PROCESSENTRY32W pe32   = { sizeof(pe32), 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	bool            gotpid =   true;
	bool            get1st =   true;
	DWORD           ppid   =   0;
	BOOL            ret    =   FALSE;

	while( gotpid )
	{
		if( get1st )
		{
			hpSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
			gotpid = Process32FirstW(hpSnap, &pe32) == TRUE;
			get1st = false;
		}

		if( gotpid && pe32.th32ProcessID == pid )
		{
			if( module )
			{
				if( ppid == 0 )
					ppid =  pe32.th32ParentProcessID;
				break;
			}

			if( ppid )
			{
				WCHAR  ext[MAXPATH];
				_wsplitpath(pe32.szExeFile, NULL, NULL, pmod, ext);
				wcscat(pmod, ext);
				module = pmod;
				break;
			}

			ext::CloseHandle(hpSnap); // done with current process

			ppid   =  pe32.th32ParentProcessID;
			pid    =  ppid;
			get1st =  true;      // loop through again to find parent
		}

		if( gotpid && get1st == false )
			gotpid =  Process32NextW(hpSnap, &pe32) == TRUE;
	}

	if( ppid && module )
		ret = GetModule(ppid, module, me32);

	if( hpSnap != (HANDLE)-1 )
		ext::CloseHandle(hpSnap);

	return ret;
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
BOOL GetModule(DWORD pid, LPCSTR module, MODULEENTRY32& me32)
{
	me32.dwSize   = sizeof(MODULEENTRY32);

	BOOL   ret    = FALSE;
	HANDLE hmSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pid);
	BOOL   gotmod = Module32First(hmSnap, &me32);

	while( gotmod )
	{
		if( !module || (module && _stricmp(me32.szModule, module) == 0) )
		{
			ret = TRUE;
			break;
		}

		gotmod = Module32Next(hmSnap, &me32);
	}

	if( hmSnap != (HANDLE)-1 )
		ext::CloseHandle(hmSnap);

	return ret;
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
BOOL GetModule(DWORD pid, LPCWSTR module, MODULEENTRY32W& me32)
{
	me32.dwSize   = sizeof(MODULEENTRY32W);

	BOOL   ret    = FALSE;
	HANDLE hmSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pid);
	BOOL   gotmod = Module32FirstW(hmSnap, &me32);

	while( gotmod )
	{
		if( !module || (module && _wcsicmp(me32.szModule, module) == 0) )
		{
			ret = TRUE;
			break;
		}

		gotmod = Module32NextW(hmSnap, &me32);
	}

	if( hmSnap != (HANDLE)-1 )
		ext::CloseHandle(hmSnap);

	return ret;
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
LPSTR GetVersionStr(HMODULE hModule, LPSTR version, size_t versize)
{
	struct VS_VERSIONINFO
	{
		WORD             wLength;
		WORD             wValueLength;
		WORD             wType;
		WCHAR            szKey[1];
		WORD             Padding1[1];
		VS_FIXEDFILEINFO Value;
		WORD             Padding2[1];
		WORD             Children[1];
	};
	#define VS_VI        VS_VERSIONINFO
	#define RT_VERSIONA  MAKEINTRESOURCEA(16)

	HRSRC   hResInfo = FindResourceA (hModule, MAKEINTRESOURCEA(VS_VERSION_INFO), RT_VERSIONA);
	HGLOBAL hResData = LoadResource  (hModule, hResInfo);
	DWORD   size     = SizeofResource(hModule, hResInfo);
	VOID*   data     = LockResource  (hResData);
	VS_VI*  pVI      = (VS_VI*)data;

	if( pVI                                         &&
		pVI->wValueLength                      >  0 &&
		pVI->wType                             == 0 &&
		wcscmp(pVI->szKey, L"VS_VERSION_INFO") == 0 )
	{
		VS_FIXEDFILEINFO* pFFI = (VS_FIXEDFILEINFO*)((BYTE*)pVI+((sizeof(WORD)*3+(wcslen(pVI->szKey)+1)*sizeof(WCHAR)+3)/4)*4);

		if( pFFI->dwSignature  == 0xFEEF04BD )
		{
			_snprintf(version, versize, "%d.%d.%d.%d",
					HIWORD(pFFI->dwProductVersionMS),
					LOWORD(pFFI->dwProductVersionMS),
					HIWORD(pFFI->dwProductVersionLS),
					LOWORD(pFFI->dwProductVersionLS));
		}
	}

//	UnlockResource(hResData);
	FreeResource(hResData);

	return version;
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
LPWSTR GetVersionStr(HMODULE hModule, LPWSTR version, size_t versize)
{
	struct VS_VERSIONINFO
	{
		WORD             wLength;
		WORD             wValueLength;
		WORD             wType;
		WCHAR            szKey[1];
		WORD             Padding1[1];
		VS_FIXEDFILEINFO Value;
		WORD             Padding2[1];
		WORD             Children[1];
	};
	#define VS_VI        VS_VERSIONINFO
	#define RT_VERSIONW  MAKEINTRESOURCEW(16)


	HRSRC   hResInfo = FindResourceW (hModule, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSIONW);
	HGLOBAL hResData = LoadResource  (hModule, hResInfo);
	DWORD   size     = SizeofResource(hModule, hResInfo);
	VOID*   data     = LockResource  (hResData);
	VS_VI*  pVI      = (VS_VI*)data;

	if( pVI                                         &&
		pVI->wValueLength                      >  0 &&
		pVI->wType                             == 0 &&
		wcscmp(pVI->szKey, L"VS_VERSION_INFO") == 0 )
	{
		VS_FIXEDFILEINFO* pFFI = (VS_FIXEDFILEINFO*)((BYTE*)pVI+((sizeof(WORD)*3+(wcslen(pVI->szKey)+1)*sizeof(WCHAR)+3)/4)*4);

		if( pFFI->dwSignature  == 0xFEEF04BD )
		{
			_snwprintf(version, versize, L"%d.%d.%d.%d",
					 HIWORD(pFFI->dwProductVersionMS),
					 LOWORD(pFFI->dwProductVersionMS),
					 HIWORD(pFFI->dwProductVersionLS),
					 LOWORD(pFFI->dwProductVersionLS));
		}
	}

//	UnlockResource(hResData);
	FreeResource(hResData);

	return version;
}

#endif // _JPEANSI
#endif //  BASICLOG

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetHooks(bool winNT);
void SetUEF();

LONG __stdcall uhExceptionFilter(LPEXCEPTION_POINTERS pEP);
INT  __stdcall teExceptionFilter(DWORD                code);

// ----------------------------------------------------------------------------
void SetHooksWithSEH(bool winNT)
{
////#ifdef _USESEH
////	if( gUseSEH ) SetUEF();
////
//////	if( winNT )
//////	{
////		SetHooks(winNT);
//////	}
//////	else
//////	{
//////		SetUEF();
////
//////		__try
//////		{
//////			SetHooks(winNT);
//////		}
//////		__except( teExceptionFilter(GetExceptionCode()) )
//////		{
//////		}
////
///////		SetUnhandledExceptionFilter(prevFilter);
//////		SetErrorMode(prevErrMode);
//////	}
////#else
////	SetHooks(winNT);
////#endif

	SetHooks(winNT);

#ifdef _USESEH
	if( gUseSEH ) SetUEF();
#endif
}

// ----------------------------------------------------------------------------
void SetHooks(bool winNT)
{
	if( gUseHooks )
	{
		#ifdef BASICLOG
		HookAPIs(gPipeData, winNT, gHookNT, gPipeData.launchApp, &gHksBegFTim, &gHksEndFTim);
		#else
		HookAPIs(gPipeData, winNT, gHookNT, gPipeData.launchApp, NULL, NULL);
		#endif
	}
}

#ifdef _USESEH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HOOKAPI(LPTOP_LEVEL_EXCEPTION_FILTER HOOKFNC(SetUnhandledExceptionFilter)(LPTOP_LEVEL_EXCEPTION_FILTER pTLEF), SetUnhandledExceptionFilter, "seh");
LPTOP_LEVEL_EXCEPTION_FILTER __stdcall hookSetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER pTLEF);
LPTOP_LEVEL_EXCEPTION_FILTER gTLEF = NULL;

// ----------------------------------------------------------------------------
void SetUEF()
{
	gTLEF = SetUnhandledExceptionFilter(uhExceptionFilter);
	HOOKKER(SetUnhandledExceptionFilter, "SetUnhandledExceptionFilter");
}


// ----------------------------------------------------------------------------
LPTOP_LEVEL_EXCEPTION_FILTER __stdcall hookSetUnhandledExceptionFilter(LPTOP_LEVEL_EXCEPTION_FILTER pTLEF)
{
	LPTOP_LEVEL_EXCEPTION_FILTER
	rTLEF = gTLEF;
	gTLEF = pTLEF;
	return  rTLEF;
}

// ----------------------------------------------------------------------------
LONG __stdcall uhExceptionFilter(LPEXCEPTION_POINTERS pEP)
{
	LOGTOINI("***** AN UNHANDLED EXCEPTION HAS BEEN RAISED *****", false);
#ifdef _MODBUILD
	LOGTOINI((char *)gsCaller,                                     true);
#endif
	LOGTOINI((char *)gsHooker,                                     true);
	LOGTOINI("***** AN UNHANDLED EXCEPTION HAS BEEN RAISED *****", false);

	static bool  handleIt;
	static DWORD excpts[] =
	{
#ifdef _WIN2K
		EXCEPTION_ACCESS_VIOLATION,
		EXCEPTION_ARRAY_BOUNDS_EXCEEDED,
		EXCEPTION_DATATYPE_MISALIGNMENT,
		EXCEPTION_ILLEGAL_INSTRUCTION,
		EXCEPTION_INT_DIVIDE_BY_ZERO,
		EXCEPTION_INT_OVERFLOW,
		EXCEPTION_PRIV_INSTRUCTION,
		EXCEPTION_STACK_OVERFLOW
#else
		0xC0000005L,
		0xC000008CL,
		0x80000002L,
		0xC000001DL,
		0xC0000094L,
		0xC0000095L,
		0xC0000096L,
		0xC00000FDL
#endif
	};

	if( pEP && pEP->ExceptionRecord )
	{
		handleIt = false;

		for( int e = 0; e < SIZEOF(excpts); e++ )
		{
			if( pEP->ExceptionRecord->ExceptionCode == excpts[e] )
			{
				handleIt = true;
				break;
			}
		}

		if( handleIt )
		{
			static DWORD        beg,   off;
			static CHAR         ttl    [1024],    msg    [4096];
			static CHAR         caller [MAXPATH], hooker [MAXPATH];
			static CHAR         modPath[MAXPATH], modName[MAXPATH], ext [MAXPATH];
			static CHAR         hexc   [12],      hexa   [12],      hexb[12];
			static CHAR         hexj   [12],      hexm   [12],      hexo[12];
			static MEMORY_BASIC_INFORMATION       mbi;
			static HMODULE      hModule;
			static MSGBOXPARAMS mbp;

#ifdef _MODBUILD
			strcpy(caller, (char *)gsCaller ? (char *)gsCaller : "<unknown>");
#endif
			strcpy(hooker, (char *)gsHooker ? (char *)gsHooker : "<unknown>");

			VirtualQuery(pEP->ExceptionRecord->ExceptionAddress, &mbi, sizeof(mbi));

			beg     =  gpHookAddr;
			off     = (BYTE*)pEP->ExceptionRecord->ExceptionAddress - (BYTE*)mbi.AllocationBase;
			hModule = (HMODULE)mbi.AllocationBase;

			ByPassAllBeg();
			GetModuleFileNameA(hModule, modPath, SIZEOF(modPath));
			ByPassAllEnd();

			_splitpath(modPath, NULL, NULL, modName, ext);
			strcat    (modName, ext);

			_snprintf(ttl,  SIZEOF(ttl),  "%s Unhandled Error", gaexeName);
			_snprintf(hexc, SIZEOF(hexc), "%8.8X", pEP->ExceptionRecord->ExceptionCode);
			_snprintf(hexa, SIZEOF(hexa), "%8.8X", pEP->ExceptionRecord->ExceptionAddress);
			_snprintf(hexb, SIZEOF(hexb), "%8.8X", beg);
			_snprintf(hexj, SIZEOF(hexj), "%8.8X", DllMain);
			_snprintf(hexm, SIZEOF(hexm), "%8.8X", mbi.AllocationBase);
			_snprintf(hexo, SIZEOF(hexo), "%8.8X", off);

			static LPCTSTR strs[] =
			{
				"An unhandled error has occurred which may cause this application to exit.\n",
				"The " DLLNAMEA " runtime dll has trapped this error in case it was the cause.\n",
				"\n",
				"The error's exception occurred from within the ",
				modName,
				" module.\n",
				"The last " DLLNAMEA " hooked api function calling module was ",
				caller,
				".\n",
				"The last " DLLNAMEA " hooked api function was ",
				hooker,
				".\n",
				"\n",
				"To help diagnose the cause of this error and improve " APPNAMEA ", please pass this\n",
				"information on to the " APPNAMEA " development team, along with a detailed\n",
				"description of what you were doing when the error occurred.\n",
				"\n",
				"Any information you have concerning ",
				gaexeName,
				" and the ",
				caller,
				"\n",
				"calling module would be helpful as well.\n",
				"\n",
				"You can use Ctrl+C to copy this message to the clipboard so that it can be\n",
				"easily pasted into an email or other post.\n",
				"\n",
				"0x",
				hexc,
				":\terror exception code\n",
				"0x",
				hexa,
				":\terror exception address\n",
				"0x",
				hexm,
				":\terror exception base address\n",
				"0x",
				hexo,
				":\terror exception offset address\n",
				"0x",
				hexb,
				":\tlast " DLLNAMEA " hooked api function entry point\n",
				"0x",
				hexj,
				":\t" DLLNAMEA " entry point\n"
			};

			*msg = '\0';
			for( int s = 0; s < SIZEOF(strs); s++ )
				strcat(msg, strs[s]);

			mbp.cbSize             = sizeof(mbp);
			mbp.hwndOwner          = NULL;
			mbp.lpszText           = msg;
			mbp.lpszCaption        = ttl;
			mbp.dwStyle            = MB_SETFOREGROUND | MB_TASKMODAL | MB_TOPMOST | MB_OK;
			mbp.dwContextHelpId    = 0;
			mbp.lpfnMsgBoxCallback = NULL;
			mbp.dwLanguageId       = LANG_NEUTRAL;

			#ifdef _FULBUILD
			mbp.dwStyle   |= MB_USERICON;
			mbp.hInstance  = ghInstance;
			mbp.lpszIcon   = MAKEINTRESOURCE(IDI_MAIN);
			#else
			mbp.dwStyle   |= MB_ICONERROR;
			mbp.hInstance  = NULL;
			mbp.lpszIcon   = IDI_ERROR;
			#endif

			ByPassAllBeg();
			MessageBoxIndirectA(&mbp);
			ByPassAllEnd();
		}
	}

	return gTLEF ? gTLEF(pEP) : EXCEPTION_CONTINUE_SEARCH;
}
#endif // _USESEH

// ----------------------------------------------------------------------------
////INT __stdcall teExceptionFilter(DWORD code)
////{
//////	if( code != EXCEPTION_ACCESS_VIOLATION )
//////		return EXCEPTION_EXECUTE_HANDLER;
////	return EXCEPTION_CONTINUE_EXECUTION;
////}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ShowErrorMsg(LPCSTR message, LPCSTR exePath, bool choose, bool& error)
{
	CHAR msg[1024], fname[MAXPATH], ext[MAXPATH];

	_splitpath(exePath ? exePath : gaexePath, NULL, NULL, fname, ext);
	strcat    (fname, ext);

	error = true; // default to terminating the process

	if( choose )
	{
		_snprintf(msg, SIZEOF(msg), "%s\n\n"
				 "You can either terminate this %s application process or\n"
				 "allow it to continue without the " APPNAMEA " required processing.\n\n"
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
		error      =   pMessageBoxA(NULL, msg, DLLNAMEA " Runtime Error", flags) != IDNO;
	}

	if( hUser )
		FreeLibrary(hUser);

	ByPassAllEnd();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SuspendProcess()
{
	// let the parent process know that this dll is done processing so that
	// it can now continue, then suspend the app via its main (and only) thread

	CHAR    name[32];
	_snprintf(name, SIZEOF(name), DLLNAMEA "Sync%lu", GetCurrentProcessId());
	HANDLE  hSync    = OpenEventA(EVENT_MODIFY_STATE, FALSE, name);
	HANDLE  hProcess = GetCurrentProcess();
	HANDLE  hThread  = GetCurrentThread();

	if( hSync )
	{
		LOGMIS("***** Setting sync event to signaled and suspending app", name, false);

		DWORD pclass = GetPriorityClass(hProcess);
		int   tprior = GetThreadPriority(hThread);

		SetThreadPriority(hThread,  THREAD_PRIORITY_TIME_CRITICAL);
		SetPriorityClass (hProcess, REALTIME_PRIORITY_CLASS);
		SetEvent         (hSync);
		SuspendThread    (hThread);
		ext::CloseHandle (hSync);
		SetPriorityClass (hProcess, pclass);
		SetThreadPriority(hThread,  tprior);
	}
}

#ifdef VERIFYPARENT
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL VerifyParent(bool verPar)
{
	MODULEENTRY32 me32;
	BOOL          ret   = FALSE;
	int           cnt   = 0;
	HMODULE       hVer  = LoadLibraryA("version.dll");
	typedef BOOL (__stdcall *GFVI)(LPSTR,  DWORD, DWORD,   LPVOID);
	typedef BOOL (__stdcall *VQV )(LPVOID, LPSTR, LPVOID*, PUINT);
	GFVI          pGetFileVersionInfoA = hVer ? (GFVI)GetProcAddress(hVer, "GetFileVersionInfoA") : NULL;
	VQV           pVerQueryValueA      = hVer ? (VQV) GetProcAddress(hVer, "VerQueryValueA")      : NULL;

	while( pGetFileVersionInfoA && pVerQueryValueA ) // just to allow breakouts so I don't have to use a bunch of if()s
	{
		if( !GetExeParent(GetCurrentProcessId(), APPNAMEA ".exe", me32) ) break;

		UINT  dllsize,       exesize;
		VOID *dllpBuf,      *exepBuf;
		BYTE  dllinfo[4096], exeinfo[4096];

		if( !pGetFileVersionInfoA(gadllPath,      NULL, sizeof(dllinfo), dllinfo) ) break;
		if( !pGetFileVersionInfoA(me32.szExePath, NULL, sizeof(exeinfo), exeinfo) ) break;

		LPCSTR typ[] = { "CompanyName", "FileVersion", "InternalName", "LegalCopyright", "ProductName", "ProductVersion", "PrivateBuild", "SpecialBuild" };
		bool   app[] = {  false,         false,         true,           false,            true,          false,            false,          false         };
		int    nbr   =    SIZEOF(typ);

		for( int i = 0; i < nbr; i++ )
		{
			astring vis = astring("\\StringFileInfo\\000004b0\\") + typ[i];

			if( !pVerQueryValueA(dllinfo, (LPSTR)vis.c_str(), &dllpBuf, &dllsize) ) break;
			if( !pVerQueryValueA(exeinfo, (LPSTR)vis.c_str(), &exepBuf, &exesize) ) break;

			if( !(dllsize == exesize) ) break;
			if( !(_stricmp((LPCSTR)dllpBuf, (LPCSTR)exepBuf) == 0) ) break;
			if( !(_stricmp((LPCSTR)dllpBuf, DLLNAMEA) == 0) && app[i] ) break;

			cnt++;
		}

		ret = cnt == nbr;
		break;
	}

	if( !ret && !cnt ) // didn't match any - launcher was not mine?
	{
		if( _stricmp(me32.szModule, APPNAMEA ".exe") != 0 )
		{
			if( !verPar ) ret = TRUE; // not having my launcher as parent is okay
		}
	}

	if( hVer )
		FreeLibrary(hVer);

	return ret;
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace sys
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
FILETIME GetFTime()
{
	FILETIME ret;
	GetSystemTimeAsFileTime(&ret);
	return   ret;
}

// ----------------------------------------------------------------------------
FILETIME GetFTimeDif(const FILETIME& ftBeg)
{
	FILETIME ftEnd = GetFTime();
	return   GetFTimeDif(ftBeg, ftEnd);
}

// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
SYSTEMTIME GetSTimeDif(const FILETIME& ftBeg)
{
	FILETIME ftEnd = GetFTime();
	return   GetSTimeDif(ftBeg, ftEnd);
}

// ----------------------------------------------------------------------------
SYSTEMTIME GetSTimeDif(const FILETIME& ftBeg, const FILETIME& ftEnd)
{
	SYSTEMTIME ret;
	FILETIME   dif = GetFTimeDif(ftBeg, ftEnd);
	FileTimeToSystemTime(&dif, &ret);
	return     ret;
}

// ----------------------------------------------------------------------------
ULONG GetMTimeDif(const FILETIME& ftBeg)
{
	FILETIME ftEnd = GetFTime();
	return   GetMTimeDif(ftBeg, ftEnd);
}

// ----------------------------------------------------------------------------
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

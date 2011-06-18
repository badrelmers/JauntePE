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

// Code for the "annoyance prevention" functionality of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace noy
{
#define noynsp "noy"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HOOKAPI(BOOL HOOKFNC(Beep)(DWORD freq, DWORD duration), Beep, noynsp);
HOOKAPI(BOOL HOOKFNC(FlashWindow)(HWND hWnd, BOOL invert), FlashWindow, noynsp);
#ifdef _WIN2K
HOOKAPI(BOOL HOOKFNC(FlashWindowEx)(FLASHWINFO* fwi), FlashWindowEx, noynsp);
#endif
HOOKAPI(BOOL HOOKFNC(MessageBeep)(UINT type), MessageBeep, noynsp);

HOOKAPI(int  HOOKFNC(MessageBoxA)(HWND hWnd, LPCSTR  text, LPCSTR  title, UINT type), MessageBoxA, noynsp);
HOOKAPI(int  HOOKFNC(MessageBoxW)(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type), MessageBoxW, noynsp);
HOOKAPI(int  HOOKFNC(MessageBoxExA)(HWND hWnd, LPCSTR  text, LPCSTR  title, UINT type, WORD langId), MessageBoxExA, noynsp);
HOOKAPI(int  HOOKFNC(MessageBoxExW)(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type, WORD langId), MessageBoxExW, noynsp);
HOOKAPI(int  HOOKFNC(MessageBoxIndirectA)(MSGBOXPARAMSA* params), MessageBoxIndirectA, noynsp);
HOOKAPI(int  HOOKFNC(MessageBoxIndirectW)(MSGBOXPARAMSW* params), MessageBoxIndirectW, noynsp);

HOOKAPI(HWND HOOKFNC(CreateDialogParamA)(HINSTANCE hInstance, LPCSTR  tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), CreateDialogParamA, noynsp);
HOOKAPI(HWND HOOKFNC(CreateDialogParamW)(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), CreateDialogParamW, noynsp);
HOOKAPI(HWND HOOKFNC(CreateDialogIndirectParamA)(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), CreateDialogIndirectParamA, noynsp);
HOOKAPI(HWND HOOKFNC(CreateDialogIndirectParamW)(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), CreateDialogIndirectParamW, noynsp);
HOOKAPI(int  HOOKFNC(DialogBoxParamA)(HINSTANCE hInstance, LPCSTR  tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), DialogBoxParamA, noynsp);
HOOKAPI(int  HOOKFNC(DialogBoxParamW)(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), DialogBoxParamW, noynsp);
HOOKAPI(int  HOOKFNC(DialogBoxIndirectParamA)(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), DialogBoxIndirectParamA, noynsp);
HOOKAPI(int  HOOKFNC(DialogBoxIndirectParamW)(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), DialogBoxIndirectParamW, noynsp);

#ifdef DTMPLUGIN
HOOKAPI(VOID HOOKFNC(GetLocalTime)(LPSYSTEMTIME pSysTime), GetLocalTime, noynsp);
HOOKAPI(VOID HOOKFNC(GetSystemTime)(LPSYSTEMTIME pSysTime), GetSystemTime, noynsp);
HOOKAPI(VOID HOOKFNC(GetSystemTimeAsFileTime)(LPFILETIME pFileTime), GetSystemTimeAsFileTime, noynsp);
HOOKAPI(BOOL HOOKFNC(SetWaitableTimer)(HANDLE hTimer, const LARGE_INTEGER* pDueTime, LONG period, PTIMERAPCROUTINE pTAPCR, LPVOID argTAPCR, BOOL resume), SetWaitableTimer, noynsp);
#endif

#ifdef VERPLUGIN
HOOKAPI(DWRD HOOKFNC(GetVersion)(), GetVersion, noynsp);
HOOKAPI(BOOL HOOKFNC(GetVersionExA)(LPOSVERSIONINFOA pOSVI), GetVersionExA, noynsp);
HOOKAPI(BOOL HOOKFNC(GetVersionExW)(LPOSVERSIONINFOW pOSVI), GetVersionExW, noynsp);
HOOKAPI(BOOL HOOKFNC(GetFileVersionInfoA)(LPSTR  path, DWORD stupidMS, DWORD len, LPVOID pData), GetFileVersionInfoA, noynsp);
HOOKAPI(BOOL HOOKFNC(GetFileVersionInfoW)(LPWSTR path, DWORD stupidMS, DWORD len, LPVOID pData), GetFileVersionInfoW, noynsp);
HOOKAPI(DWRD HOOKFNC(GetFileVersionInfoSizeA)(LPSTR  path, DWORD* pStupidMS), GetFileVersionInfoSizeA, noynsp);
HOOKAPI(DWRD HOOKFNC(GetFileVersionInfoSizeW)(LPWSTR path, DWORD* pStupidMS), GetFileVersionInfoSizeW, noynsp);
APIHOOK(HRES HOOKFNC(CC32DllGetVersion)(DLLVERSIONINFO* pDVI), DllGetVersion, noynsp);
APIHOOK(HRES HOOKFNC(Sh32DllGetVersion)(DLLVERSIONINFO* pDVI), DllGetVersion, noynsp);
APIHOOK(HRES HOOKFNC(ShLWDllGetVersion)(DLLVERSIONINFO* pDVI), DllGetVersion, noynsp);
#endif

#ifdef ADMPLUGIN
#include <aclapi.h>
HOOKAPI(DWRD HOOKFNC(GetNamedSecurityInfoA)(LPSTR  objName, SE_OBJECT_TYPE objType, SECURITY_INFORMATION secInfo, PSID* ppSidOwn, PSID* ppSidGrp, PACL* ppDACL, PACL* ppSACL, PSECURITY_DESCRIPTOR* ppSecDesc), GetNamedSecurityInfoA, noynsp);
HOOKAPI(DWRD HOOKFNC(GetNamedSecurityInfoW)(LPWSTR objName, SE_OBJECT_TYPE objType, SECURITY_INFORMATION secInfo, PSID* ppSidOwn, PSID* ppSidGrp, PACL* ppDACL, PACL* ppSACL, PSECURITY_DESCRIPTOR* ppSecDesc), GetNamedSecurityInfoW, noynsp);
HOOKAPI(BOOL HOOKFNC(GetTokenInformation)(HANDLE hToken, TOKEN_INFORMATION_CLASS infoClass, LPVOID pInfo, DWORD length, PDWORD pLength), GetTokenInformation, noynsp);
HOOKAPI(BOOL HOOKFNC(LookupPrivilegeValueA)(LPCSTR  sysName, LPCSTR  name, PLUID pLUID), LookupPrivilegeValueA, noynsp);
HOOKAPI(BOOL HOOKFNC(LookupPrivilegeValueW)(LPCWSTR sysName, LPCWSTR name, PLUID pLUID), LookupPrivilegeValueW, noynsp);
HOOKAPI(BOOL HOOKFNC(OpenProcessToken)(HANDLE hProcess, DWORD access, PHANDLE hToken), OpenProcessToken, noynsp);
HOOKAPI(BOOL HOOKFNC(OpenThreadToken)(HANDLE hThread, DWORD access, BOOL asSelf, PHANDLE hToken), OpenThreadToken, noynsp);
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookBeep(DWORD freq, DWORD duration);
BOOL __stdcall hookFlashWindow(HWND hWnd, BOOL invert);
#ifdef _WIN2K
BOOL __stdcall hookFlashWindowEx(FLASHWINFO* fwi);
#endif
BOOL __stdcall hookMessageBeep(UINT type);

int  __stdcall hookMessageBoxA(HWND hWnd, LPCSTR  text, LPCSTR  title, UINT type);
int  __stdcall hookMessageBoxW(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type);
int  __stdcall hookMessageBoxExA(HWND hWnd, LPCSTR  text, LPCSTR  title, UINT type, WORD langId);
int  __stdcall hookMessageBoxExW(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type, WORD langId);
int  __stdcall hookMessageBoxIndirectA(MSGBOXPARAMSA* params);
int  __stdcall hookMessageBoxIndirectW(MSGBOXPARAMSW* params);

HWND __stdcall hookCreateDialogParamA(HINSTANCE hInstance, LPCSTR  tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
HWND __stdcall hookCreateDialogParamW(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
HWND __stdcall hookCreateDialogIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
HWND __stdcall hookCreateDialogIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
int  __stdcall hookDialogBoxParamA(HINSTANCE hInstance, LPCSTR  tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
int  __stdcall hookDialogBoxParamW(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
int  __stdcall hookDialogBoxIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
int  __stdcall hookDialogBoxIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);

#ifdef DTMPLUGIN
VOID __stdcall hookGetLocalTime(LPSYSTEMTIME pSysTime);
VOID __stdcall hookGetSystemTime(LPSYSTEMTIME pSysTime);
VOID __stdcall hookGetSystemTimeAsFileTime(LPFILETIME pFileTime);
BOOL __stdcall hookSetWaitableTimer(HANDLE hTimer, const LARGE_INTEGER* pDueTime, LONG period, PTIMERAPCROUTINE pTAPCR, LPVOID argTAPCR, BOOL resume);
#endif

#ifdef VERPLUGIN
DWRD __stdcall hookGetVersion();
BOOL __stdcall hookGetVersionExA(LPOSVERSIONINFOA pOSVI);
BOOL __stdcall hookGetVersionExW(LPOSVERSIONINFOW pOSVI);
BOOL __stdcall hookGetFileVersionInfoA(LPSTR  path, DWORD stupidMS, DWORD len, LPVOID pData);
BOOL __stdcall hookGetFileVersionInfoW(LPWSTR path, DWORD stupidMS, DWORD len, LPVOID pData);
DWRD __stdcall hookGetFileVersionInfoSizeA(LPSTR  path, DWORD* pStupidMS);
DWRD __stdcall hookGetFileVersionInfoSizeW(LPWSTR path, DWORD* pStupidMS);
HRES __stdcall hookCC32DllGetVersion(DLLVERSIONINFO* pDVI);
HRES __stdcall hookSh32DllGetVersion(DLLVERSIONINFO* pDVI);
HRES __stdcall hookShLWDllGetVersion(DLLVERSIONINFO* pDVI);
#endif

#ifdef ADMPLUGIN
DWRD __stdcall hookGetNamedSecurityInfoA(LPSTR  objName, SE_OBJECT_TYPE objType, SECURITY_INFORMATION secInfo, PSID* ppSidOwn, PSID* ppSidGrp, PACL* ppDACL, PACL* ppSACL, PSECURITY_DESCRIPTOR* ppSecDesc);
DWRD __stdcall hookGetNamedSecurityInfoW(LPWSTR objName, SE_OBJECT_TYPE objType, SECURITY_INFORMATION secInfo, PSID* ppSidOwn, PSID* ppSidGrp, PACL* ppDACL, PACL* ppSACL, PSECURITY_DESCRIPTOR* ppSecDesc);
BOOL __stdcall hookGetTokenInformation(HANDLE hToken, TOKEN_INFORMATION_CLASS infoClass, LPVOID pInfo, DWORD length, PDWORD pLength);
BOOL __stdcall hookLookupPrivilegeValueA(LPCSTR  sysName, LPCSTR  name, PLUID pLUID);
BOOL __stdcall hookLookupPrivilegeValueW(LPCWSTR sysName, LPCWSTR name, PLUID pLUID);
BOOL __stdcall hookOpenProcessToken(HANDLE hProcess, DWORD access, PHANDLE hToken);
BOOL __stdcall hookOpenThreadToken(HANDLE hThread, DWORD access, BOOL asSelf, PHANDLE hToken);
#endif

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
PVOID hookFunc[] =
{
	(PVOID)hookBeep,
	(PVOID)hookFlashWindow,
	(PVOID)hookFlashWindowEx,
	(PVOID)hookMessageBeep,
	(PVOID)hookMessageBoxA,                (PVOID)hookMessageBoxW,
	(PVOID)hookMessageBoxExA,              (PVOID)hookMessageBoxExW,
	(PVOID)hookMessageBoxIndirectA,        (PVOID)hookMessageBoxIndirectW,
	(PVOID)hookCreateDialogParamA,         (PVOID)hookCreateDialogParamW,
	(PVOID)hookCreateDialogIndirectParamA, (PVOID)hookCreateDialogIndirectParamW,
	(PVOID)hookDialogBoxParamA,            (PVOID)hookDialogBoxParamW,
	(PVOID)hookDialogBoxIndirectParamA,    (PVOID)hookDialogBoxIndirectParamW
};

PVOID* apifFunc[] =
{
	(PVOID*)&apifBeep,
	(PVOID*)&apifFlashWindow,
	(PVOID*)&apifFlashWindowEx,
	(PVOID*)&apifMessageBeep,
	(PVOID*)&apifMessageBoxA,                (PVOID*)&apifMessageBoxW,
	(PVOID*)&apifMessageBoxExA,              (PVOID*)&apifMessageBoxExW,
	(PVOID*)&apifMessageBoxIndirectA,        (PVOID*)&apifMessageBoxIndirectW,
	(PVOID*)&apifCreateDialogParamA,         (PVOID*)&apifCreateDialogParamW,
	(PVOID*)&apifCreateDialogIndirectParamA, (PVOID*)&apifCreateDialogIndirectParamW,
	(PVOID*)&apifDialogBoxParamA,            (PVOID*)&apifDialogBoxParamW,
	(PVOID*)&apifDialogBoxIndirectParamA,    (PVOID*)&apifDialogBoxIndirectParamW
};
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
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
struct message
{
	astring ttlA;
	wstring ttlW;
	astring txtA;
	wstring txtW;
	astring chkA[9];
	wstring chkW[9];
	astring ectA[9];
	wstring ectW[9];
	BYTE    ret;
	bool    wiz;
	bool    off[9];
	UINT    eci[9];
};

bool                 gUse       =   false;
std::vector<message> gAnnoys;

#ifdef DTMPLUGIN
bool                 gUseTime   =   false;
bool                 gUseTimer  =   false;
__int64              gDifTimer  =   0;
SYSTEMTIME           gSysTime   = { 0, 0, 0, 0, 0, 0, 0, 0 }; // local, not GMT
#endif

#ifdef VERPLUGIN
bool                 gUseVers   =   false;
astring              gVersStr   =   "";
DWORD                gVersion   =   0;
OSVERSIONINFOEXA     gVersionA  = { sizeof(gVersionA)  };
OSVERSIONINFOEXW     gVersionW  = { sizeof(gVersionW)  };
DLLVERSIONINFO2      gVersionSH = { sizeof(gVersionSH) };
DLLVERSIONINFO2      gVersionLW = { sizeof(gVersionLW) };
DLLVERSIONINFO2      gVersionCC = { sizeof(gVersionCC) };
#endif

#ifdef ADMPLUGIN
bool                 gSysAdmin  =   false;
#endif

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, astring& name, astrings& log)
{
#ifdef BASICLOG
	CHAR msg[1024], *yes = "yes", *no = "no";

	name = "No Annoyers";

	_snprintf(msg, SIZEOF(msg), "   Use:               %s", gUse ? yes : no);
	log.push_back(msg);

#ifdef DTMPLUGIN
	CHAR ldt[128], ltm[128];
	int  dsz = GetDateFormatA(LOCALE_NEUTRAL, DATE_LONGDATE, &gSysTime, NULL, ldt, SIZEOF(ldt));
	int  tsz = GetTimeFormatA(LOCALE_NEUTRAL, 0,             &gSysTime, NULL, ltm, SIZEOF(ltm));
	_snprintf(msg, SIZEOF(msg), "   Spoof system date: %04d-%02d-%02d %02d:%02d:%02d %d (%s %s)",
			gSysTime.wYear, gSysTime.wMonth,  gSysTime.wDay,
			gSysTime.wHour, gSysTime.wMinute, gSysTime.wSecond, gSysTime.wDayOfWeek,
			dsz ? ldt : "invalid date", tsz ? ltm : "invalid time");
	log.push_back(msg);

	#ifdef _LOGBUILD
	SYSTEMTIME    sysTime;
	GetLocalTime(&sysTime);
	dsz      = GetDateFormatA(LOCALE_NEUTRAL, DATE_LONGDATE, &sysTime,  NULL, ldt, SIZEOF(ldt));
	tsz      = GetTimeFormatA(LOCALE_NEUTRAL, 0,             &sysTime,  NULL, ltm, SIZEOF(ltm));
	_snprintf(msg, SIZEOF(msg), "                      %04d-%02d-%02d %02d:%02d:%02d %d (%s %s)",
			sysTime.wYear, sysTime.wMonth,  sysTime.wDay,
			sysTime.wHour, sysTime.wMinute, sysTime.wSecond, sysTime.wDayOfWeek,
			dsz ? ldt : "invalid date", tsz ? ltm : "invalid time");
	log.push_back(msg);
	#endif

	_snprintf(msg, SIZEOF(msg), "     Use as a timer:  %s", gUseTimer ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "     Use (valid):     %s", gUseTime  ? yes : no);
	log.push_back(msg);
#endif

#ifdef VERPLUGIN
	_snprintf(msg, SIZEOF(msg), "   Spoof OS version:  %s", gVersStr.size() ? gVersStr.c_str() : "<none given>");
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "     Returning info:  %lu.%2.2lu.%lu.%lu %lu.%lu.%lu.%lu (%lu.%2.2lu.%lu) (%s)",
			       gVersionA.dwMajorVersion,           gVersionA.dwMinorVersion,
			       gVersionA.dwBuildNumber,            gVersionA.dwPlatformId,
			(DWORD)gVersionA.wServicePackMajor, (DWORD)gVersionA.wServicePackMinor,
			(DWORD)gVersionA.wSuiteMask,        (DWORD)gVersionA.wProductType,
			(DWORD)LOBYTE(LOWORD(gVersion)),    (DWORD)HIBYTE(LOWORD(gVersion)),
			(DWORD)HIWORD(gVersion),
			gVersionA.szCSDVersion);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "     Commctrl info:   %lu.%2.2lu.%lu.%lu (%lu-%lu.%2.2lu.%lu.%lu)",
			gVersionCC.info1.dwMajorVersion, gVersionCC.info1.dwMinorVersion,
			gVersionCC.info1.dwBuildNumber,  gVersionCC.info1.dwPlatformID,
			gVersionCC.dwFlags,
			(DWORD)HIWORD(HIDWORD(gVersionCC.ullVersion)),
			(DWORD)LOWORD(HIDWORD(gVersionCC.ullVersion)),
			(DWORD)HIWORD(LODWORD(gVersionCC.ullVersion)),
			(DWORD)LOWORD(LODWORD(gVersionCC.ullVersion)));
	log.push_back(msg);
#endif

#ifdef ADMPLUGIN
	_snprintf(msg, SIZEOF(msg), "   Spoof Admin:       %s", gSysAdmin ? yes : no);
	log.push_back(msg);
#endif

	log.push_back("\r\n");
#endif
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, wstring& name, wstrings& log)
{
#ifdef BASICLOG
	WCHAR msg[1024], *yes = L"yes", *no = L"no";

	name = L"No Annoyers";

	_snwprintf(msg, SIZEOF(msg), L"   Use:               %s", gUse ? yes : no);
	log.push_back(msg);

#ifdef DTMPLUGIN
	WCHAR ldt[128], ltm[128];
	int   dsz = GetDateFormatW(LOCALE_NEUTRAL, DATE_LONGDATE, &gSysTime, NULL, ldt, SIZEOF(ldt));
	int   tsz = GetTimeFormatW(LOCALE_NEUTRAL, 0,             &gSysTime, NULL, ltm, SIZEOF(ltm));
	_snwprintf(msg, SIZEOF(msg), L"   Spoof system date: %04d-%02d-%02d %02d:%02d:%02d %d (%s %s)",
			 gSysTime.wYear, gSysTime.wMonth,  gSysTime.wDay,
			 gSysTime.wHour, gSysTime.wMinute, gSysTime.wSecond, gSysTime.wDayOfWeek,
			 dsz ? ldt : L"invalid date", tsz ? ltm : L"invalid time");
	log.push_back(msg);

	#ifdef _LOGBUILD
	SYSTEMTIME    sysTime;
	GetLocalTime(&sysTime);
	dsz       = GetDateFormatW(LOCALE_NEUTRAL, DATE_LONGDATE, &sysTime,  NULL, ldt, SIZEOF(ldt));
	tsz       = GetTimeFormatW(LOCALE_NEUTRAL, 0,             &sysTime,  NULL, ltm, SIZEOF(ltm));
	_snwprintf(msg, SIZEOF(msg), L"                      %04d-%02d-%02d %02d:%02d:%02d %d (%s %s)",
			 sysTime.wYear, sysTime.wMonth,  sysTime.wDay,
			 sysTime.wHour, sysTime.wMinute, sysTime.wSecond, sysTime.wDayOfWeek,
			 dsz ? ldt : L"invalid date", tsz ? ltm : L"invalid time");
	log.push_back(msg);
	#endif

	_snwprintf(msg, SIZEOF(msg), L"     Use as a timer:  %s", gUseTimer ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"     Use (valid):     %s", gUseTime  ? yes : no);
	log.push_back(msg);
#endif

#ifdef VERPLUGIN
	_snwprintf(msg, SIZEOF(msg), L"   Spoof OS version:  %s", gVersStr.size() ? gVersStr.c_str() : "<none given>");
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"     Returning info:  %lu.%2.2lu.%lu.%lu %lu.%lu.%lu.%lu (%lu.%2.2lu.%lu) (%s)",
			       gVersionA.dwMajorVersion,           gVersionA.dwMinorVersion,
			       gVersionA.dwBuildNumber,            gVersionA.dwPlatformId,
			(DWORD)gVersionA.wServicePackMajor, (DWORD)gVersionA.wServicePackMinor,
			(DWORD)gVersionA.wSuiteMask,        (DWORD)gVersionA.wProductType,
			(DWORD)LOBYTE(LOWORD(gVersion)),    (DWORD)HIBYTE(LOWORD(gVersion)),
			(DWORD)HIWORD(gVersion),
			 gVersionA.szCSDVersion);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"     Commctrl info:   %lu.%2.2lu.%lu.%lu (%lu-%lu.%2.2lu.%lu.%lu)",
			 gVersionCC.info1.dwMajorVersion, gVersionCC.info1.dwMinorVersion,
			 gVersionCC.info1.dwBuildNumber,  gVersionCC.info1.dwPlatformID,
			 gVersionCC.dwFlags,
			(DWORD)HIWORD(HIDWORD(gVersionCC.ullVersion)),
			(DWORD)LOWORD(HIDWORD(gVersionCC.ullVersion)),
			(DWORD)HIWORD(LODWORD(gVersionCC.ullVersion)),
			(DWORD)LOWORD(LODWORD(gVersionCC.ullVersion)));
	log.push_back(msg);
#endif

#ifdef ADMPLUGIN
	_snwprintf(msg, SIZEOF(msg), L"   Spoof Admin:       %s", gSysAdmin ? yes : no);
	log.push_back(msg);
#endif

	log.push_back(L"\r\n");
#endif
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
void HookAPIs(bool winNT)
{
	if( !gPipeData.justPipeDat )
	{
		static jpeKeyVal jkvsBase[] =
		{
			jkvBool, "Use",       &gUse,
#ifdef DTMPLUGIN
			jkvWord, "SysYear",   &gSysTime.wYear,
			jkvWord, "SysMonth",  &gSysTime.wMonth,
			jkvWord, "SysDay",    &gSysTime.wDay,
			jkvWord, "SysHour",   &gSysTime.wHour,
			jkvWord, "SysMinute", &gSysTime.wMinute,
			jkvWord, "SysSecond", &gSysTime.wSecond,
			jkvBool, "SysTimer",  &gUseTimer,
#endif
#ifdef VERPLUGIN
			jkvAStr, "Version",   &gVersStr,
#endif
#ifdef ADMPLUGIN
			jkvBool, "SysAdmin",  &gSysAdmin,
#endif
		};

		GetIniSectVals("NoAnnoyers", jkvsBase, SIZEOF(jkvsBase));
	}

	if( gUse )
	{
#ifdef DTMPLUGIN
		if( gSysTime.wYear && gSysTime.wMonth && gSysTime.wDay )
		{
			FILETIME sft;
			if( gUseTime = SystemTimeToFileTime(&gSysTime, &sft) == TRUE )
			{
				FileTimeToSystemTime(&sft, &gSysTime);

				if( gUseTimer )
				{
					FILETIME rft, lft;
					GetSystemTimeAsFileTime(&rft);
					FileTimeToLocalFileTime(&rft, &lft);
					LARGE_INTEGER lilft = { lft.dwLowDateTime, lft.dwHighDateTime };
					LARGE_INTEGER lisft = { sft.dwLowDateTime, sft.dwHighDateTime };
					gDifTimer           =   lilft.QuadPart - lisft.QuadPart;
				}
			}
		}
#endif
		BYTE    ret;
		char    nbr[16];
		bool    use, wiz;
		astring ttlA, txtA, chkA[9], uncA[9], ectA[9], eciA[9];
		wstring ttlW, txtW, chkW[9], uncW[9], ectW[9];
		message msg;

		int     d    = 0, i;
		astring base = "NoAnnoyersDialog", sect;

		static jpeKeyVal jkvsAnnoy[] =
		{
			jkvBool, "Use",       &use,
			jkvBool, "Wizard",    &wiz,
			jkvAStr, "Title",     &ttlA,
			jkvAStr, "Text",      &txtA,
			jkvByte, "Answer",    &ret,
			jkvAStr, "Check1",    &chkA[0],
			jkvAStr, "Check2",    &chkA[1],
			jkvAStr, "Check3",    &chkA[2],
			jkvAStr, "Check4",    &chkA[3],
			jkvAStr, "Check5",    &chkA[4],
			jkvAStr, "Check6",    &chkA[5],
			jkvAStr, "Check7",    &chkA[6],
			jkvAStr, "Check8",    &chkA[7],
			jkvAStr, "Check9",    &chkA[8],
			jkvAStr, "UnCheck1",  &uncA[0],
			jkvAStr, "UnCheck2",  &uncA[1],
			jkvAStr, "UnCheck3",  &uncA[2],
			jkvAStr, "UnCheck4",  &uncA[3],
			jkvAStr, "UnCheck5",  &uncA[4],
			jkvAStr, "UnCheck6",  &uncA[5],
			jkvAStr, "UnCheck7",  &uncA[6],
			jkvAStr, "UnCheck8",  &uncA[7],
			jkvAStr, "UnCheck9",  &uncA[8],
			jkvAStr, "EditID1",   &eciA[0],
			jkvAStr, "EditID2",   &eciA[1],
			jkvAStr, "EditID3",   &eciA[2],
			jkvAStr, "EditID4",   &eciA[3],
			jkvAStr, "EditID5",   &eciA[4],
			jkvAStr, "EditID6",   &eciA[5],
			jkvAStr, "EditID7",   &eciA[6],
			jkvAStr, "EditID8",   &eciA[7],
			jkvAStr, "EditID9",   &eciA[8],
			jkvAStr, "EditText1", &ectA[0],
			jkvAStr, "EditText2", &ectA[1],
			jkvAStr, "EditText3", &ectA[2],
			jkvAStr, "EditText4", &ectA[3],
			jkvAStr, "EditText5", &ectA[4],
			jkvAStr, "EditText6", &ectA[5],
			jkvAStr, "EditText7", &ectA[6],
			jkvAStr, "EditText8", &ectA[7],
			jkvAStr, "EditText9", &ectA[8]
		};

		while( ++d )
		{
			ret  = 0;
			use  = true;
			wiz  = false;
			ttlA = txtA = "";
			sect = base + _itoa(d, nbr, 10);

			for( i = 0; i < 9; i++ )
			{
				chkA[i] = uncA[i] = eciA[i] = ectA[i] = "";
			}

			GetIniSectVals(sect.c_str(), jkvsAnnoy, SIZEOF(jkvsAnnoy));

			if( !ret )                         break;
			if( !ttlA.size() || !txtA.size() ) break;
			if( !use )                         continue;

			msg.ttlA = ttlA;
			msg.ttlW = CharToWChar(ttlA);
//			msg.ttlW = CharToWChar(ttlA, msg.ttlW);
			msg.ret  = ret;
			msg.wiz  = wiz;

			for( i = 0; i < 9; i++ )
			{
				if( chkA[i].size() )
				{
					msg.chkA[i] = chkA[i];
					msg.chkW[i] = CharToWChar(chkA[i]);
//					msg.chkW[i] = CharToWChar(chkA[i], msg.chkW[i]);
					msg.off [i] = false;
				}
				if( uncA[i].size() )
				{
					msg.chkA[i] = uncA[i];
					msg.chkW[i] = CharToWChar(uncA[i]);
//					msg.chkW[i] = CharToWChar(uncA[i], msg.chkW[i]);
					msg.off [i] = true;
				}
				if( eciA[i].size() )
				{
					msg.eci [i] = atoi(eciA[i].c_str());
					msg.ectA[i] = ectA[i];
					msg.ectW[i] = CharToWChar(ectA[i]);
				}
			}

			int     pos;
			while( (pos = txtA.find("\\n")) != astring::npos )
				txtA.replace(pos, 2, "\n");
			msg.txtA = txtA;
			msg.txtW = CharToWChar(txtA);
//			msg.txtW = CharToWChar(txtA, msg.txtW);

			gAnnoys.push_back(msg);
		}

		if( gAnnoys.size() )
		{
			#ifdef _USEJPEMCH
			JPEHookAnnoy(hookFunc, apifFunc);
			#else
			HOOKKER(Beep,                       szBeep);
			HOOKUSR(FlashWindow,                szFlashWindow);
#ifdef _WIN2K
			HOOKUSR(FlashWindowEx,              szFlashWindowEx);
#endif
			HOOKUSR(MessageBeep,                szMessageBeep);
			HOOKUSR(MessageBoxA,                szMessageBoxA);
			HOOKUSR(MessageBoxExA,              szMessageBoxExA);
			HOOKUSR(MessageBoxIndirectA,        szMessageBoxIndirectA);
			HOOKUSR(CreateDialogParamA,         szCreateDialogParamA);
			HOOKUSR(CreateDialogIndirectParamA, szCreateDialogIndirectParamA);
			HOOKUSR(DialogBoxParamA,            szDialogBoxParamA);
			HOOKUSR(DialogBoxIndirectParamA,    szDialogBoxIndirectParamA);

			if( winNT )
			{
				HOOKUSR(MessageBoxW,                szMessageBoxW);
				HOOKUSR(MessageBoxExW,              szMessageBoxExW);
				HOOKUSR(MessageBoxIndirectW,        szMessageBoxIndirectW);
				HOOKUSR(CreateDialogParamW,         szCreateDialogParamW);
				HOOKUSR(CreateDialogIndirectParamW, szCreateDialogIndirectParamW);
				HOOKUSR(DialogBoxParamW,            szDialogBoxParamW);
				HOOKUSR(DialogBoxIndirectParamW,    szDialogBoxIndirectParamW);
			}
			#endif
		}

#ifdef DTMPLUGIN
		if( gUseTime )
		{
			HOOKKER(GetLocalTime,            szGetLocalTime);
			HOOKKER(GetSystemTime,           szGetSystemTime);
			HOOKKER(GetSystemTimeAsFileTime, szGetSystemTimeAsFileTime);
			HOOKKER(SetWaitableTimer,        szSetWaitableTimer);
		}
#endif
	}

#ifdef VERPLUGIN
	gVersion = GetVersion();
	GetVersionExA((OSVERSIONINFOA*)&gVersionA);
	GetVersionExW((OSVERSIONINFOW*)&gVersionW);

	if( gVersStr.size() )
	{
		if( gVersStr == "2K" )
		{
			gUseVers = true;
			gVersionA.dwMajorVersion    =  gVersionW.dwMajorVersion    = 5;
			gVersionA.dwMinorVersion    =  gVersionW.dwMinorVersion    = 0;
//			gVersionA.dwBuildNumber     =  gVersionW.dwBuildNumber     = 2195;
			gVersionA.dwBuildNumber     =  gVersionW.dwBuildNumber     = 9999;
			gVersionA.dwPlatformId      =  gVersionW.dwPlatformId      = VER_PLATFORM_WIN32_NT;
			strcpy(gVersionA.szCSDVersion,                              "Service Pack 4");
			wcscpy(gVersionW.szCSDVersion,                             L"Service Pack 4");
//			gVersionA.wServicePackMajor =  gVersionW.wServicePackMajor = 4;
			gVersionA.wServicePackMajor =  gVersionW.wServicePackMajor = 9;
//			gVersionA.wServicePackMinor =  gVersionW.wServicePackMinor = 0;
			gVersionA.wServicePackMinor =  gVersionW.wServicePackMinor = 9;
//			gVersionA.wSuiteMask        =  gVersionW.wSuiteMask        = 0;
			gVersionA.wSuiteMask        =  gVersionW.wSuiteMask        = VER_SUITE_PERSONAL | VER_SUITE_SINGLEUSERTS;
			gVersionA.wProductType      =  gVersionW.wProductType      = VER_NT_WORKSTATION;
			gVersionA.wReserved         =  gVersionW.wReserved         = 0;
			gVersion = MAKELONG(MAKEWORD(gVersionA.dwMajorVersion, gVersionA.dwMinorVersion), gVersionA.dwBuildNumber);
			gVersionCC.info1.dwMajorVersion = 5;
			gVersionCC.info1.dwMinorVersion = 99;
			gVersionCC.info1.dwBuildNumber  = 9999;
			gVersionCC.info1.dwPlatformID   = 2;
			gVersionCC.dwFlags              = 0;
			gVersionCC.ullVersion           = MAKEDLLVERULL(gVersionCC.info1.dwMajorVersion, gVersionCC.info1.dwMinorVersion, gVersionCC.info1.dwBuildNumber, 9999);
		}

		if( gVersStr == "XP" )
		{
			gUseVers = true;
			gVersionA.dwMajorVersion    =  gVersionW.dwMajorVersion    = 5;
			gVersionA.dwMinorVersion    =  gVersionW.dwMinorVersion    = 1;
			gVersionA.dwBuildNumber     =  gVersionW.dwBuildNumber     = 2600;
			gVersionA.dwPlatformId      =  gVersionW.dwPlatformId      = VER_PLATFORM_WIN32_NT;
			strcpy(gVersionA.szCSDVersion,                              "Service Pack 2");
			wcscpy(gVersionW.szCSDVersion,                             L"Service Pack 2");
			gVersionA.wServicePackMajor =  gVersionW.wServicePackMajor = 2;
			gVersionA.wServicePackMinor =  gVersionW.wServicePackMinor = 0;
			gVersionA.wSuiteMask        =  gVersionW.wSuiteMask        = VER_SUITE_PERSONAL | VER_SUITE_SINGLEUSERTS;
			gVersionA.wProductType      =  gVersionW.wProductType      = VER_NT_WORKSTATION;
			gVersionA.wReserved         =  gVersionW.wReserved         = 0;
			gVersion = MAKELONG(MAKEWORD(gVersionA.dwMajorVersion, gVersionA.dwMinorVersion), gVersionA.dwBuildNumber);
			gVersionCC.info1.dwMajorVersion = 6;
			gVersionCC.info1.dwMinorVersion = 0;
			gVersionCC.info1.dwBuildNumber  = 2900;
			gVersionCC.info1.dwPlatformID   = 2;
			gVersionCC.dwFlags              = 0;
			gVersionCC.ullVersion           = MAKEDLLVERULL(gVersionCC.info1.dwMajorVersion, gVersionCC.info1.dwMinorVersion, gVersionCC.info1.dwBuildNumber, 2180);
		}

		if( gUseVers )
		{
			HOOKKER(GetVersion,              szGetVersion);
			HOOKKER(GetVersionExA,           szGetVersionExA);
			HOOKVER(GetFileVersionInfoA,     szGetFileVersionInfoA);
			HOOKVER(GetFileVersionInfoSizeA, szGetFileVersionInfoSizeA);
			HOOKCTL(CC32DllGetVersion,       szDllGetVersion);
			HOOKSHL(Sh32DllGetVersion,       szDllGetVersion);
			HOOKSLW(ShLWDllGetVersion,       szDllGetVersion);

			if( winNT )
			{
				HOOKKER(GetVersionExW,           szGetVersionExW);
				HOOKVER(GetFileVersionInfoW,     szGetFileVersionInfoW);
				HOOKVER(GetFileVersionInfoSizeW, szGetFileVersionInfoSizeW);
			}
		}
	}
#endif

#ifdef ADMPLUGIN
	if( gSysAdmin && winNT )
	{
//		HOOKADV(GetTokenInformation,   szGetTokenInformation);
//		HOOKADV(LookupPrivilegeValueA, szLookupPrivilegeValueA);
//		HOOKADV(LookupPrivilegeValueW, szLookupPrivilegeValueW);
//		HOOKADV(OpenProcessToken,      szOpenProcessToken);
//		HOOKADV(OpenThreadToken,       szOpenThreadToken);
		ADVHOOK(GetNamedSecurityInfoA);
		ADVHOOK(GetNamedSecurityInfoW);
		ADVHOOK(GetTokenInformation);
		ADVHOOK(LookupPrivilegeValueA);
		ADVHOOK(LookupPrivilegeValueW);
		ADVHOOK(OpenProcessToken);
		ADVHOOK(OpenThreadToken);
	}
#endif
}

// ----------------------------------------------------------------------------
void UnHookAPIs(bool winNT)
{
	if( gUse )
	{
		if( gAnnoys.size() )
		{
			#ifdef _USEJPEMCH
//			JPEUnhookAnnoy(apifFunc);
			#else
			HOOKEND(Beep);
			HOOKEND(FlashWindow);
#ifdef _WIN2K
			HOOKEND(FlashWindowEx);
#endif
			HOOKEND(MessageBeep);
			HOOKEND(MessageBoxA);
			HOOKEND(MessageBoxExA);
			HOOKEND(MessageBoxIndirectA);
			HOOKEND(CreateDialogParamA);
			HOOKEND(CreateDialogIndirectParamA);
			HOOKEND(DialogBoxParamA);
			HOOKEND(DialogBoxIndirectParamA);

			if( winNT )
			{
				HOOKEND(MessageBoxW);
				HOOKEND(MessageBoxExW);
				HOOKEND(MessageBoxIndirectW);
				HOOKEND(CreateDialogParamW);
				HOOKEND(CreateDialogIndirectParamW);
				HOOKEND(DialogBoxParamW);
				HOOKEND(DialogBoxIndirectParamW);
			}
			#endif
		}

#ifdef DTMPLUGIN
		if( gUseTime )
		{
			HOOKEND(GetLocalTime);
			HOOKEND(GetSystemTime);
			HOOKEND(GetSystemTimeAsFileTime);
			HOOKEND(SetWaitableTimer);
		}
#endif
	}

#ifdef VERPLUGIN
	if( gUseVers )
	{
		HOOKEND(GetVersion);
		HOOKEND(GetVersionExA);
		HOOKEND(GetFileVersionInfoA);
		HOOKEND(GetFileVersionInfoSizeA);
		HOOKEND(CC32DllGetVersion);
		HOOKEND(Sh32DllGetVersion);
		HOOKEND(ShLWDllGetVersion);

		if( winNT )
		{
			HOOKEND(GetVersionExW);
			HOOKEND(GetFileVersionInfoW);
			HOOKEND(GetFileVersionInfoSizeW);
		}
	}
#endif

#ifdef ADMPLUGIN
	if( gSysAdmin && winNT )
	{
		HOOKEND(GetNamedSecurityInfoA);
		HOOKEND(GetNamedSecurityInfoW);
		HOOKEND(GetTokenInformation);
		HOOKEND(LookupPrivilegeValueA);
		HOOKEND(LookupPrivilegeValueW);
		HOOKEND(OpenProcessToken);
		HOOKEND(OpenThreadToken);
	}
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookBeep(DWORD freq, DWORD duration)
{
	if( gCallSyst )
		return apifBeep(freq, duration);

	LOGWFS("Beep: preventing beeping", (LPCSTR)NULL, false);
	SetLastError(0);
	return TRUE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookFlashWindow(HWND hWnd, BOOL invert)
{
	if( gCallSyst )
		return apifFlashWindow(hWnd, invert);

	LOGWFS("FlashWindow: preventing window flashing", (LPCSTR)NULL, false);
	return GetActiveWindow() == hWnd;
}

#ifdef _WIN2K
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookFlashWindowEx(FLASHWINFO* fwi)
{
	if( gCallSyst || !fwi )
		return apifFlashWindowEx(fwi);

	LOGWFS("FlashWindowEx: preventing window flashing", (LPCSTR)NULL, false);
	return GetActiveWindow() == fwi->hwnd;
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookMessageBeep(UINT type)
{
	if( gCallSyst )
		return apifMessageBeep(type);

	LOGWFS("MessageBeep: preventing message beeping", (LPCSTR)NULL, false);
	SetLastError(0);
	return TRUE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int MsgBoxFndRet(const astring& ttl, const astring& txt)
{
	for( size_t a = 0; a < gAnnoys.size(); a++ )
	{
		if( ttl == gAnnoys[a].ttlA && txt == gAnnoys[a].txtA )
		{
			LOGWFS("MsgBoxFndRet: preventing and auto-answering annoying message", (LPCSTR)NULL, false);
			return gAnnoys[a].ret;
		}
	}

	return -1;
}

// ----------------------------------------------------------------------------
int MsgBoxFndRet(const wstring& ttl, const wstring& txt)
{
	for( size_t a = 0; a < gAnnoys.size(); a++ )
	{
		if( ttl == gAnnoys[a].ttlW && txt == gAnnoys[a].txtW )
		{
			LOGWFS("MsgBoxFndRet: preventing and auto-answering annoying message", (LPCSTR)NULL, false);
			return gAnnoys[a].ret;
		}
	}

	return -1;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int __stdcall hookMessageBoxA(HWND hWnd, LPCSTR text, LPCSTR title, UINT type)
{
	if( !gCallSyst )
	{
		astring  ttl = title ? title : "";
		astring  txt = text  ? text  : "";
		int ret  =     MsgBoxFndRet(ttl, txt);
		if( ret != -1 )
		{
			SetLastError(0);
			return ret;
		}
	}

	return apifMessageBoxA(hWnd, text, title, type);
}

// ----------------------------------------------------------------------------
int __stdcall hookMessageBoxW(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type)
{
	if( !gCallSyst )
	{
		wstring  ttl = title ? title : L"";
		wstring  txt = text  ? text  : L"";
		int ret  =     MsgBoxFndRet(ttl, txt);
		if( ret != -1 )
		{
			SetLastError(0);
			return ret;
		}
	}

	return apifMessageBoxW(hWnd, text, title, type);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int  __stdcall hookMessageBoxExA(HWND hWnd, LPCSTR text, LPCSTR title, UINT type, WORD langId)
{
	if( !gCallSyst )
	{
		astring  ttl = title ? title : "";
		astring  txt = text  ? text  : "";
		int ret  =     MsgBoxFndRet(ttl, txt);
		if( ret != -1 )
		{
			SetLastError(0);
			return ret;
		}
	}

	return apifMessageBoxExA(hWnd, text, title, type, langId);
}

// ----------------------------------------------------------------------------
int  __stdcall hookMessageBoxExW(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type, WORD langId)
{
	if( !gCallSyst )
	{
		wstring  ttl = title ? title : L"";
		wstring  txt = text  ? text  : L"";
		int ret  =     MsgBoxFndRet(ttl, txt);
		if( ret != -1 )
		{
			SetLastError(0);
			return ret;
		}
	}

	return apifMessageBoxExW(hWnd, text, title, type, langId);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int  __stdcall hookMessageBoxIndirectA(MSGBOXPARAMSA* params)
{
	if( !gCallSyst && params && params->lpszCaption && params->lpszText )
	{
		astring  ttl = params->lpszCaption ? params->lpszCaption : "";
		astring  txt = params->lpszText    ? params->lpszText    : "";
		int ret  =     MsgBoxFndRet(ttl, txt);
		if( ret != -1 )
		{
			SetLastError(0);
			return ret;
		}
	}

	return apifMessageBoxIndirectA(params);
}

// ----------------------------------------------------------------------------
int  __stdcall hookMessageBoxIndirectW(MSGBOXPARAMSW* params)
{
	if( !gCallSyst && params && params->lpszCaption && params->lpszText )
	{
		wstring  ttl = params->lpszCaption ? params->lpszCaption : L"";
		wstring  txt = params->lpszText    ? params->lpszText    : L"";
		int ret  =     MsgBoxFndRet(ttl, txt);
		if( ret != -1 )
		{
			SetLastError(0);
			return ret;
		}
	}

	return apifMessageBoxIndirectW(params);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define RT_DIALOGA MAKEINTRESOURCEA(5)
#define RT_DIALOGW MAKEINTRESOURCEW(5)

struct  dlgBox
{
	DLGPROC proc;
	LPARAM  lParam;
	int     ret;
};

// ----------------------------------------------------------------------------
DLGPROC gDlgProc; // NOTE: TECHNICALLY, THIS NEEDS TO BE A TLS VARIABLE
                  // NOTE: ALSO, SHOULD NOT BE USING PROPs SINCE APP COULD
                  //       REMOVE THEM - NEED OWN STORAGE

// ----------------------------------------------------------------------------
int DlgBoxFndMatch(LPVOID pData, DWORD sData)
{
	if( pData && sData )
	{
		bool fndttl = false;
		bool fndtxt = false;

		for( size_t a = 0; a < gAnnoys.size(); a++ )
		{
			size_t ttllen = gAnnoys[a].ttlW.size()*2;
			size_t txtlen = gAnnoys[a].txtW.size()*2;

			for( size_t b = 0; b < sData; b++ )
			{
				if( fndttl == false && (b+ttllen < sData) )
					fndttl =  memcmp((BYTE*)pData+b, gAnnoys[a].ttlW.c_str(), ttllen) == 0;
				if( fndtxt == false && (b+txtlen < sData) )
					fndtxt =  memcmp((BYTE*)pData+b, gAnnoys[a].txtW.c_str(), txtlen) == 0;

				if( fndttl && fndtxt )
				{
					LOGWFS("noy::DlgBoxFndMatch: preventing and auto-answering annoying dialog box", (LPCSTR)NULL, false);
					return a;
				}
			}
		}
	}

	return -1;
}

// ----------------------------------------------------------------------------
HWND DlgBoxFndTop(HWND hDlg)
{
	HWND    hPar, hWnd = hDlg, hDsk = GetDesktopWindow();

	while( (hPar = GetParent(hWnd)) && (hPar != hDsk) )
			hWnd = hPar;

	return  hWnd;
}

// ----------------------------------------------------------------------------
HWND DlgBoxFndChkBx(HWND hPar, LPCWSTR tfnd)
{
	HWND   hRet       = NULL;
	HWND   hWnd       = hPar;
	UINT   type       = GW_CHILD;
	WCHAR  text[4096] = L"";

	while( hWnd = GetWindow(hWnd, type) )
	{
		ntGetWindowTextW(hWnd, text, SIZEOF(text));

		if( wcsstr(text, tfnd) )
		{
			hRet = hWnd;
			break;
		}

		if( hRet = DlgBoxFndChkBx(hWnd, tfnd) ) break;

		type = GW_HWNDNEXT;
	}

	return hRet;
}

// ----------------------------------------------------------------------------
HWND DlgBoxFndEdtBx(HWND hPar, UINT cfnd)
{
	HWND   hRet = NULL;
	HWND   hWnd = hPar;
	UINT   type = GW_CHILD;

	while( hWnd = GetWindow(hWnd, type) )
	{
		if( (UINT)GetWindowLong(hWnd, GWL_ID) == cfnd )
		{
			hRet = hWnd;
			break;
		}

		if( hRet = DlgBoxFndEdtBx(hWnd, cfnd) ) break;

		type = GW_HWNDNEXT;
	}

	return hRet;
}

// ----------------------------------------------------------------------------
bool DlgBoxFndCheck(HWND hTop, HWND hWnd)
{
	WCHAR t[4096] = L"";
	DWORD s       =  SIZEOF(t);
	int   a       = -1;
	bool  r       =  false;

	ntGetWindowTextW(hTop, t,             s);
	ntGetWindowTextW(hWnd, t+wcslen(t)+1, s-wcslen(t)-1);

	LOGWFS("noy::DlgBoxFndCheck: main window title", t,             false);
	LOGWFS("                     control text     ", t+wcslen(t)+1, false);

	if( (a = DlgBoxFndMatch(t, s)) != -1 )
	{
		for( int c = 0; c < 9; c++ )
		{
			if( gAnnoys[a].chkW[c].size() )
			{
				LOGWFS("noy::DlgBoxFndCheck: Looking for checkbox", gAnnoys[a].chkW[c].c_str(), false);
				HWND hCtl = DlgBoxFndChkBx(hTop, gAnnoys[a].chkW[c].c_str());
				if(  hCtl )
				{
					SendMessage(hCtl, BM_SETCHECK, gAnnoys[a].off[c] ? BST_UNCHECKED : BST_CHECKED, 0);
					LOGWFS("noy::DlgBoxFndCheck: Toggled      checkbox", gAnnoys[a].chkW[c].c_str(), false);
				}
			}

			if( gAnnoys[a].eci[c] )
			{
				LOGWFS("noy::DlgBoxFndCheck: Looking for edit control", (LPCSTR)NULL, false);
				HWND hCtl = DlgBoxFndEdtBx(hTop, gAnnoys[a].eci[c]);
				if(  hCtl )
				{
					SetWindowTextW(hCtl, gAnnoys[a].ectW[c].c_str());
					LOGWFS("noy::DlgBoxFndCheck: Set its text", gAnnoys[a].ectW[c].c_str(), false);
				}
			}
		}

		if( gAnnoys[a].wiz )
		{
			HWND hCtl = GetDlgItem(hTop, gAnnoys[a].ret);
			EnableWindow(hCtl, TRUE);
			PostMessage (hTop, WM_COMMAND, MAKEWPARAM(gAnnoys[a].ret, BN_CLICKED), (LPARAM)hCtl);
		}
		else
			EndDialog   (hTop, gAnnoys[a].ret);

		LOGWFS("noy::DlgBoxFndCheck: preventing and auto-answering annoying dialog box", (LPCSTR)NULL, false);
		r = true;
	}

	return r;
}

// ----------------------------------------------------------------------------
bool DlgBoxFndChild(HWND hTop, HWND hDlg)
{
	HWND   hWnd = hDlg;
	UINT   type = GW_CHILD;

	while( hWnd = GetWindow(hWnd, type) )
	{
		if( DlgBoxFndCheck (hTop, hWnd) ) return true;
		if( DlgBoxFndChild (hTop, hWnd) ) return true;
		type = GW_HWNDNEXT;
	}

	return false;
}

// ----------------------------------------------------------------------------
int DlgBoxFndRet(HINSTANCE hInstance, HRSRC hResInfo)
{
	HGLOBAL hResData = hResInfo ? LoadResource  (hInstance, hResInfo) : NULL;
	LPVOID  pData    = hResData ? LockResource  (hResData)            : NULL;
	DWORD   sData    = hResInfo ? SizeofResource(hInstance, hResInfo) : NULL;

	return DlgBoxFndMatch(pData, sData);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK myDlgProc1(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL r = FALSE;

	if( uMsg == WM_INITDIALOG )
	{
		dlgBox* p = (dlgBox*)lParam;

		if( IsWindowUnicode(hDlg) )
			ntSetWindowLongW(hDlg, DWL_DLGPROC, (LONG)p->proc);
		else
			  SetWindowLongA(hDlg, DWL_DLGPROC, (LONG)p->proc);

		r = p->proc(hDlg, uMsg, wParam, p->lParam);

		EndDialog(hDlg, p->ret);
	}

	return r;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define ANNOYWNDPROCPROP DLLNAMEA "noy::WndProc"

// ----------------------------------------------------------------------------
LRESULT PostProcMsg(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT ret)
{
	bool d = false;

	switch( uMsg )
	{
	case WM_SHOWWINDOW:
		d = wParam == TRUE;
#ifdef _LOGWFS
		if( d ) LOGWFS("noy::myDlgProc2: WM_SHOWWINDOW captured", (LPCSTR)NULL, false);
#endif
        break;
	}

	if( d )
	{
		HWND hTop = DlgBoxFndTop(hWnd);
		if( DlgBoxFndCheck(hTop, hTop) == false )
			DlgBoxFndChild(hTop, hTop);
	}

	return ret;
}

// ----------------------------------------------------------------------------
LRESULT WndProcMsg(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	WNDPROC      wndProc = (WNDPROC)GetPropA(hWnd, ANNOYWNDPROCPROP);
	LRESULT      resProc =  IsWindowUnicode (hWnd) ?
								ntCallWindowProcW(wndProc, hWnd, uMsg, wParam, lParam) :
								  CallWindowProcA(wndProc, hWnd, uMsg, wParam, lParam);
	DWORD        resErr  =  GetLastError();
	LRESULT      resMine =  PostProcMsg(hWnd, uMsg, wParam, lParam, resProc);
	SetLastError(resErr);
	return       resMine;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK myDlgProc2(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( hDlg && !GetPropA(hDlg, ANNOYWNDPROCPROP) )
	{
		DLGPROC proc = gDlgProc;
		LONG wndProc = GetWindowLong(hDlg, GWL_WNDPROC);

		SetPropA(hDlg, ANNOYWNDPROCPROP, (HANDLE)wndProc);

		if( IsWindowUnicode(hDlg) )
		{
			ntSetWindowLongW(hDlg, GWL_WNDPROC, (LONG)WndProcMsg);
			ntSetWindowLongW(hDlg, DWL_DLGPROC, (LONG)proc);
		}
		else
		{
			  SetWindowLongA(hDlg, GWL_WNDPROC, (LONG)WndProcMsg);
			  SetWindowLongA(hDlg, DWL_DLGPROC, (LONG)proc);
		}

		return proc(hDlg, uMsg, wParam, lParam);
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogParamA(HINSTANCE hInstance, LPCSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( !gCallSyst )
	{
		HRSRC hResInfo = FindResourceA(hInstance, tmplt, RT_DIALOGA);
		int   a        = DlgBoxFndRet (hInstance, hResInfo);

		if( a != -1 && !gAnnoys[a].wiz )
		{
			dlgBox p = { DlgProc, lParam, gAnnoys[a].ret };
			return apifCreateDialogParamA(hInstance, tmplt, hPar, myDlgProc1, (LPARAM)&p);
		}
	}

	gDlgProc        = DlgProc;
	DLGPROC dlgproc = gCallSyst ? DlgProc : myDlgProc2;
	return  apifCreateDialogParamA(hInstance, tmplt, hPar, dlgproc, lParam);
}

// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogParamW(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( !gCallSyst )
	{
		HRSRC hResInfo = ntFindResourceW(hInstance, tmplt, RT_DIALOGW);
		int   a        =   DlgBoxFndRet (hInstance, hResInfo);

		if( a != -1 && !gAnnoys[a].wiz )
		{
			dlgBox p = { DlgProc, lParam, gAnnoys[a].ret };
			return apifCreateDialogParamW(hInstance, tmplt, hPar, myDlgProc1, (LPARAM)&p);
		}
	}

	gDlgProc        = DlgProc;
	DLGPROC dlgproc = gCallSyst ? DlgProc : myDlgProc2;
	return  apifCreateDialogParamW(hInstance, tmplt, hPar, dlgproc, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( !gCallSyst && tmplt )
	{
//		int a  = DlgBoxFndRet(hInstance, tmplt->);
		int a  = -1;

		if( a != -1 && !gAnnoys[a].wiz )
		{
			dlgBox p = { DlgProc, lParam, gAnnoys[a].ret };
			return apifCreateDialogIndirectParamA(hInstance, tmplt, hPar, myDlgProc1, (LPARAM)&p);
		}
	}

	gDlgProc        = DlgProc;
	DLGPROC dlgproc = gCallSyst ? DlgProc : myDlgProc2;
	return  apifCreateDialogIndirectParamA(hInstance, tmplt, hPar, dlgproc, lParam);
}

// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( !gCallSyst && tmplt )
	{
//		int a  = DlgBoxFndRet(hInstance, tmplt->);
		int a  = -1;

		if( a != -1 && !gAnnoys[a].wiz )
		{
			dlgBox p = { DlgProc, lParam, gAnnoys[a].ret };
			return apifCreateDialogIndirectParamW(hInstance, tmplt, hPar, myDlgProc1, (LPARAM)&p);
		}
	}

	gDlgProc        = DlgProc;
	DLGPROC dlgproc = gCallSyst ? DlgProc : myDlgProc2;
	return  apifCreateDialogIndirectParamW(hInstance, tmplt, hPar, dlgproc, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int __stdcall hookDialogBoxParamA(HINSTANCE hInstance, LPCSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( !gCallSyst )
	{
		HRSRC hResInfo = FindResourceA(hInstance, tmplt, RT_DIALOGA);
		int   a        = DlgBoxFndRet (hInstance, hResInfo);

		if( a != -1 && !gAnnoys[a].wiz )
		{
			dlgBox p = { DlgProc, lParam, gAnnoys[a].ret };
			return apifDialogBoxParamA(hInstance, tmplt, hPar, myDlgProc1, (LPARAM)&p);
		}
	}

	gDlgProc        = DlgProc;
	DLGPROC dlgproc = gCallSyst ? DlgProc : myDlgProc2;
	return  apifDialogBoxParamA(hInstance, tmplt, hPar, dlgproc, lParam);
}

// ----------------------------------------------------------------------------
int __stdcall hookDialogBoxParamW(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( !gCallSyst )
	{
		HRSRC hResInfo = ntFindResourceW(hInstance, tmplt, RT_DIALOGW);
		int   a        =   DlgBoxFndRet (hInstance, hResInfo);

		if( a != -1 && !gAnnoys[a].wiz )
		{
			dlgBox p = { DlgProc, lParam, gAnnoys[a].ret };
			return apifDialogBoxParamW(hInstance, tmplt, hPar, myDlgProc1, (LPARAM)&p);
		}
	}

	gDlgProc        = DlgProc;
	DLGPROC dlgproc = gCallSyst ? DlgProc : myDlgProc2;
	return  apifDialogBoxParamW(hInstance, tmplt, hPar, dlgproc, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int  __stdcall hookDialogBoxIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( !gCallSyst && tmplt )
	{
//		int a  = DlgBoxFndRet(hInstance, tmplt->);
		int a  = -1;

		if( a != -1 && !gAnnoys[a].wiz )
		{
			dlgBox p = { DlgProc, lParam, gAnnoys[a].ret };
			return apifDialogBoxIndirectParamA(hInstance, tmplt, hPar, myDlgProc1, (LPARAM)&p);
		}
	}

	gDlgProc        = DlgProc;
	DLGPROC dlgproc = gCallSyst ? DlgProc : myDlgProc2;
	return  apifDialogBoxIndirectParamA(hInstance, tmplt, hPar, dlgproc, lParam);
}

// ----------------------------------------------------------------------------
int  __stdcall hookDialogBoxIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( !gCallSyst && tmplt )
	{
//		int a  = DlgBoxFndRet(hInstance, tmplt->);
		int a  = -1;

		if( a != -1 && !gAnnoys[a].wiz )
		{
			dlgBox p = { DlgProc, lParam, gAnnoys[a].ret };
			return apifDialogBoxIndirectParamW(hInstance, tmplt, hPar, myDlgProc1, (LPARAM)&p);
		}
	}

	gDlgProc        = DlgProc;
	DLGPROC dlgproc = gCallSyst ? DlgProc : myDlgProc2;
	return  apifDialogBoxIndirectParamW(hInstance, tmplt, hPar, dlgproc, lParam);
}

#ifdef DTMPLUGIN
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
FILETIME AdjustTimer()
{
	FILETIME gmt, lft;
	apifGetSystemTimeAsFileTime(&gmt);
	FileTimeToLocalFileTime    (&gmt, &lft);
	LARGE_INTEGER tmp  = { lft.dwLowDateTime, lft.dwHighDateTime };
	tmp.QuadPart      -=   gDifTimer;
	lft.dwLowDateTime  =   tmp.LowPart;
	lft.dwHighDateTime =   tmp.HighPart;
#ifdef _LOGBUILD
	CHAR ldt[128], ltm[128], msg[1024];
	SYSTEMTIME                  lst;
	FileTimeToSystemTime(&lft, &lst);
	int dsz = GetDateFormatA(LOCALE_NEUTRAL, DATE_LONGDATE, &lst,  NULL, ldt, SIZEOF(ldt));
	int tsz = GetTimeFormatA(LOCALE_NEUTRAL, 0,             &lst,  NULL, ltm, SIZEOF(ltm));
	_snprintf(msg, SIZEOF(msg), "%04d-%02d-%02d %02d:%02d:%02d %d (%s %s)",
			lst.wYear, lst.wMonth,  lst.wDay, lst.wHour, lst.wMinute, lst.wSecond, lst.wDayOfWeek,
			dsz ? ldt : "invalid date", tsz ? ltm : "invalid time");
	LOGWFS("AdjustTimer", msg, true);
#endif
	return lft;
}

// ----------------------------------------------------------------------------
VOID __stdcall hookGetLocalTime(LPSYSTEMTIME pSysTime)
{
	if( gCallSyst || !pSysTime )
	{
		apifGetLocalTime(pSysTime);
		return;
	}

	GETCALLER();
	LOGWFS("GetLocalTime", (LPCSTR)NULL, false);
	LogCaller();

	if( gUseTimer )
	{
		FILETIME lft = AdjustTimer();
		FileTimeToSystemTime(&lft, pSysTime);
	}
	else
		memcpy(pSysTime, &gSysTime, sizeof(gSysTime));
}

// ----------------------------------------------------------------------------
VOID __stdcall hookGetSystemTime(LPSYSTEMTIME pSysTime)
{
	if( gCallSyst || !pSysTime )
	{
		apifGetSystemTime(pSysTime);
		return;
	}

	GETCALLER();
	LOGWFS("GetSystemTime", (LPCSTR)NULL, false);
	LogCaller();

	FILETIME lft, gmt;

	if( gUseTimer )
		lft = AdjustTimer();
	else
		SystemTimeToFileTime(&gSysTime, &lft);

	LocalFileTimeToFileTime(&lft, &gmt);
	FileTimeToSystemTime(&gmt, pSysTime);
}

// ----------------------------------------------------------------------------
VOID __stdcall hookGetSystemTimeAsFileTime(LPFILETIME pFileTime)
{
	if( gCallSyst || !pFileTime )
	{
		apifGetSystemTimeAsFileTime(pFileTime);
		return;
	}

	GETCALLER();
	LOGWFS("GetSystemTimeAsFileTime", (LPCSTR)NULL, false);
	LogCaller();

	FILETIME lft;

	if( gUseTimer )
		lft = AdjustTimer();
	else
		SystemTimeToFileTime(&gSysTime, &lft);

	LocalFileTimeToFileTime(&lft, pFileTime);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct parmTAPCR
{
	PTIMERAPCROUTINE pTAPCR;
	LPVOID           argTAPCR;
};

std::vector<parmTAPCR> gTAPCR;

// ----------------------------------------------------------------------------
VOID CALLBACK TimerAPCProc(LPVOID argTAPCR, DWORD lowTime, DWORD highTime)
{
	size_t           index  = (size_t)argTAPCR;
	PTIMERAPCROUTINE pTAPCR = NULL;
	argTAPCR                = NULL;

	gSerialize.Lock();

	if( index < gTAPCR.size() )
	{
		pTAPCR   = gTAPCR[index].pTAPCR;
		argTAPCR = gTAPCR[index].argTAPCR;
	}

	gSerialize.Unlock();

	if( pTAPCR )
	{
		FILETIME      gmt  = { lowTime, highTime }, lft;
		FileTimeToLocalFileTime(&gmt, &lft);
		LARGE_INTEGER tmp  = { lft.dwLowDateTime, lft.dwHighDateTime };
		tmp.QuadPart      -=   gDifTimer;
		lft.dwLowDateTime  =   tmp.LowPart;
		lft.dwHighDateTime =   tmp.HighPart;
		LocalFileTimeToFileTime(&lft, &gmt);

		pTAPCR(argTAPCR, gmt.dwLowDateTime, gmt.dwHighDateTime);
	}
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetWaitableTimer(HANDLE hTimer, const LARGE_INTEGER* pDueTime, LONG period, PTIMERAPCROUTINE pTAPCR, LPVOID argTAPCR, BOOL resume)
{
	if( gCallSyst || !pDueTime || !pTAPCR )
		return apifSetWaitableTimer(hTimer, pDueTime, period, pTAPCR, argTAPCR, resume);

	GETCALLER();
	LOGWFS("SetWaitableTimer", (LPCSTR)NULL, false);
	LogCaller();

	if( !gUseTimer ) return TRUE; // time never advances so just say it was set

	FILETIME gmt = { pDueTime->LowPart, pDueTime->HighPart }, lft;

	FileTimeToLocalFileTime(&gmt, &lft);

	LARGE_INTEGER tmp  = { lft.dwLowDateTime, lft.dwHighDateTime };
	tmp.QuadPart      +=   gDifTimer;
	lft.dwLowDateTime  =   tmp.LowPart;
	lft.dwHighDateTime =   tmp.HighPart;

	LocalFileTimeToFileTime(&lft, &gmt);
	tmp.LowPart        =   gmt.dwLowDateTime;
	tmp.HighPart       =   gmt.dwHighDateTime;

//	return apifSetWaitableTimer(hTimer, &tmp, period, pTAPCR, argTAPCR, resume);

	gSerialize.Lock();
	int       index =   gTAPCR.size();
	parmTAPCR parms = { pTAPCR, argTAPCR };
	gTAPCR.push_back(parms);
	gSerialize.Unlock();

	BOOL ret = apifSetWaitableTimer(hTimer, &tmp, period, TimerAPCProc, (LPVOID)index, resume);

	return ret;
}
#endif // DTMPLUGIN

#ifdef VERPLUGIN
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetVersion()
{
	if( gCallSyst )
	{
		LOGWFS("GetVersion: returning regular OS version info", (LPCSTR)NULL, false);
		return apifGetVersion();
	}

	GETCALLER();
	LOGWFS("GetVersion: returning spoofed OS version info", (LPCSTR)NULL, false);
	LogCaller();

	return gVersion;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetVersionExA(LPOSVERSIONINFOA pOSVI)
{
	if(  gCallSyst || !pOSVI ||
		(pOSVI->dwOSVersionInfoSize != sizeof(OSVERSIONINFOA) &&
		 pOSVI->dwOSVersionInfoSize != sizeof(OSVERSIONINFOEXA)) )
	{
		LOGWFS("GetVersionExA: returning regular OS version info", (LPCSTR)NULL, false);
		return apifGetVersionExA(pOSVI);
	}

	GETCALLER();
	LOGWFS("GetVersionExA: returning spoofed OS version info", (LPCSTR)NULL, false);
	LogCaller();

	DWORD size = pOSVI->dwOSVersionInfoSize;
	memcpy(pOSVI, &gVersionA, size);
	pOSVI->dwOSVersionInfoSize = size;

	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetVersionExW(LPOSVERSIONINFOW pOSVI)
{
	if( gCallSyst || !pOSVI ||
		(pOSVI->dwOSVersionInfoSize != sizeof(OSVERSIONINFOW) &&
		 pOSVI->dwOSVersionInfoSize != sizeof(OSVERSIONINFOEXW)) )
	{
		LOGWFS("GetVersionExW: returning regular OS version info", (LPCSTR)NULL, false);
		return apifGetVersionExW(pOSVI);
	}

	GETCALLER();
	LOGWFS("GetVersionExW: returning spoofed OS version info", (LPCSTR)NULL, false);
	LogCaller();

	DWORD size = pOSVI->dwOSVersionInfoSize;
	memcpy(pOSVI, &gVersionW, size);
	pOSVI->dwOSVersionInfoSize = size;

	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileVersionInfoA(LPSTR path, DWORD stupidMS, DWORD len, LPVOID pData)
{
	if( gCallSyst || !path )
		return apifGetFileVersionInfoA(path, stupidMS, len, pData);

	GETCALLER();
	LOGWFS("GetFileVersionInfoA", path, false);
	LogCaller();

	return apifGetFileVersionInfoA(path, stupidMS, len, pData);
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileVersionInfoW(LPWSTR path, DWORD stupidMS, DWORD len, LPVOID pData)
{
	if( gCallSyst || !path )
		return apifGetFileVersionInfoW(path, stupidMS, len, pData);

	GETCALLER();
	LOGWFS("GetFileVersionInfoW", path, false);
	LogCaller();

	return apifGetFileVersionInfoW(path, stupidMS, len, pData);
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileVersionInfoSizeA(LPSTR path, DWORD* pStupidMS)
{
	if( gCallSyst || !path )
		return apifGetFileVersionInfoSizeA(path, pStupidMS);

	GETCALLER();
	LOGWFS("GetFileVersionInfoSizeA", path, false);
	LogCaller();

	return apifGetFileVersionInfoSizeA(path, pStupidMS);
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileVersionInfoSizeW(LPWSTR path, DWORD* pStupidMS)
{
	if( gCallSyst || !path )
		return apifGetFileVersionInfoSizeW(path, pStupidMS);

	GETCALLER();
	LOGWFS("GetFileVersionInfoSizeW", path, false);
	LogCaller();

	return apifGetFileVersionInfoSizeW(path, pStupidMS);
}

// ----------------------------------------------------------------------------
HRESULT __stdcall hookCC32DllGetVersion(DLLVERSIONINFO* pDVI)
{
	if( gCallSyst || !pDVI ||
		(pDVI->cbSize != sizeof(DLLVERSIONINFO) &&
		 pDVI->cbSize != sizeof(DLLVERSIONINFO2)) )
	{
		LOGWFS("comctl32::DllGetVersion: returning regular dll version info", (LPCSTR)NULL, false);
		return apifCC32DllGetVersion(pDVI);
	}

	GETCALLER();
	LOGWFS("comctl32::DllGetVersion: returning spoofed dll version info", (LPCSTR)NULL, false);
	LogCaller();

	DWORD size = pDVI->cbSize;
	memcpy(pDVI, &gVersionCC, size);
	pDVI->cbSize = size;

	return NOERROR;
}

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSh32DllGetVersion(DLLVERSIONINFO* pDVI)
{
	if( gCallSyst || !pDVI )
		return apifSh32DllGetVersion(pDVI);

	GETCALLER();
	LOGWFS("shell32::DllGetVersion", (LPCSTR)NULL, false);
	LogCaller();

	return apifSh32DllGetVersion(pDVI);
}

// ----------------------------------------------------------------------------
HRESULT __stdcall hookShLWDllGetVersion(DLLVERSIONINFO* pDVI)
{
	if( gCallSyst || !pDVI )
		return apifShLWDllGetVersion(pDVI);

	GETCALLER();
	LOGWFS("shlwapi::DllGetVersion", (LPCSTR)NULL, false);
	LogCaller();

	return apifShLWDllGetVersion(pDVI);
}
#endif

#ifdef ADMPLUGIN
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetNamedSecurityInfoA(LPSTR objName, SE_OBJECT_TYPE objType, SECURITY_INFORMATION secInfo, PSID* ppSidOwn, PSID* ppSidGrp, PACL* ppDACL, PACL* ppSACL, PSECURITY_DESCRIPTOR* ppSecDesc)
{
	if( gCallSyst )
		return apifGetNamedSecurityInfoA(objName, objType, secInfo, ppSidOwn, ppSidGrp, ppDACL, ppSACL, ppSecDesc);

	GETCALLER();
	LOGWFS(szGetNamedSecurityInfoA, objName, false);
	LogCaller();

	DWORD  ret = apifGetNamedSecurityInfoA(objName, objType, secInfo, ppSidOwn, ppSidGrp, ppDACL, ppSACL, ppSecDesc);
	DWORD  err = GetLastError();
	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetNamedSecurityInfoW(LPWSTR objName, SE_OBJECT_TYPE objType, SECURITY_INFORMATION secInfo, PSID* ppSidOwn, PSID* ppSidGrp, PACL* ppDACL, PACL* ppSACL, PSECURITY_DESCRIPTOR* ppSecDesc)
{
	if( gCallSyst )
		return apifGetNamedSecurityInfoW(objName, objType, secInfo, ppSidOwn, ppSidGrp, ppDACL, ppSACL, ppSecDesc);

	GETCALLER();
	LOGWFS(szGetNamedSecurityInfoW, objName, false);
	LogCaller();

	DWORD  ret = apifGetNamedSecurityInfoW(objName, objType, secInfo, ppSidOwn, ppSidGrp, ppDACL, ppSACL, ppSecDesc);
	DWORD  err = GetLastError();
	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetTokenInformation(HANDLE hToken, TOKEN_INFORMATION_CLASS infoClass, LPVOID pInfo, DWORD length, PDWORD pLength)
{
	if( gCallSyst )
		return apifGetTokenInformation(hToken, infoClass, pInfo, length, pLength);

	GETCALLER();
#ifdef _LOGBUILD
	LPCSTR type = "<unknown>";
	switch( infoClass )
	{
	case TokenUser:               type = "TokenUser"; break;
	case TokenGroups:             type = "TokenGroups"; break;
	case TokenPrivileges:         type = "TokenPrivileges"; break;
	case TokenOwner:              type = "TokenOwner"; break;
	case TokenPrimaryGroup:       type = "TokenPrimaryGroup"; break;
	case TokenDefaultDacl:        type = "TokenDefaultDacl"; break;
	case TokenSource:             type = "TokenSource"; break;
	case TokenType:               type = "TokenType"; break;
	case TokenImpersonationLevel: type = "TokenImpersonationLevel"; break;
	case TokenStatistics:         type = "TokenStatistics"; break;
	case TokenRestrictedSids:     type = "TokenRestrictedSids"; break;
	}
	LOGWFS(szGetTokenInformation, type, false);
#endif
	LogCaller();

	BOOL   ret = apifGetTokenInformation(hToken, infoClass, pInfo, length, pLength);
	DWORD  err = GetLastError();
	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookLookupPrivilegeValueA(LPCSTR sysName, LPCSTR name, PLUID pLUID)
{
	if( gCallSyst )
		return apifLookupPrivilegeValueA(sysName, name, pLUID);

	GETCALLER();
	LOGWFS(szLookupPrivilegeValueA, sysName, false);
	LOGWFS(szLookupPrivilegeValueA, name,    false);
	LogCaller();

	BOOL   ret = apifLookupPrivilegeValueA(sysName, name, pLUID);
	DWORD  err = GetLastError();
	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookLookupPrivilegeValueW(LPCWSTR sysName, LPCWSTR name, PLUID pLUID)
{
	if( gCallSyst )
		return apifLookupPrivilegeValueW(sysName, name, pLUID);

	GETCALLER();
	LOGWFS(szLookupPrivilegeValueW, sysName, false);
	LOGWFS(szLookupPrivilegeValueW, name,    false);
	LogCaller();

	BOOL   ret = apifLookupPrivilegeValueW(sysName, name, pLUID);
	DWORD  err = GetLastError();
	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookOpenProcessToken(HANDLE hProcess, DWORD access, PHANDLE hToken)
{
	if( gCallSyst )
		return apifOpenProcessToken(hProcess, access, hToken);

	GETCALLER();
	LOGWFS(szOpenProcessToken, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret = apifOpenProcessToken(hProcess, access, hToken);
	DWORD  err = GetLastError();
	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookOpenThreadToken(HANDLE hThread, DWORD access, BOOL asSelf, PHANDLE hToken)
{
	if( gCallSyst )
		return apifOpenThreadToken(hThread, access, asSelf, hToken);

	GETCALLER();
	LOGWFS(szOpenThreadToken, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret = apifOpenThreadToken(hThread, access, asSelf, hToken);
	DWORD  err = GetLastError();
	LOGRET(ret);
	SetLastError(err);
	return ret;
}

#endif

} // namespace noy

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

// Code for the miscellaneous (process-related) portablization functionality of
// the dll
//
// NOTE: The use of the samee variable has been removed since I can't remember
//       why it was added and I can't see any reason for it to be needed and
//       can see why using it would cause problems

//#include <msi.h>
//#define  IUIL INSTALLUILEVEL

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace prc
{
#define prcnsp "prc"

#ifdef _USENTDLL
//NTSTATUS APIENTRY NtLoadDriver  (IN PUNICODE_STRING DriverServiceName);
//NTSTATUS APIENTRY NtUnloadDriver(IN PUNICODE_STRING DriverServiceName);
//NTSTATUS APIENTRY ZwLoadDriver(IN PUNICODE_STRING DriverServiceName);

//NTSTATUS APIENTRY NtRaiseException(IN PEXCEPTION_RECORD ExceptionRecord, IN PCONTEXT ThreadContext, IN BOOLEAN HandleException);
//NTSTATUS APIENTRY LdrShutdownProcess();
#endif

#ifndef BLDFROMAW
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _HOOK9x
HOOKAPI(BOOL HOOKFNC(CreateProcessA)(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi), CreateProcessA, prcnsp);
HOOKAPI(UINT HOOKFNC(WinExec)(LPCSTR cmdLine, UINT show), WinExec, prcnsp);
/*
HOOKAPI(UINT HOOKFNC(MsiConfigureProductExA)(LPCSTR prod, int level, INSTALLSTATE state, LPCSTR cmdLine), MsiConfigureProductExA, prcnsp);
HOOKAPI(UINT HOOKFNC(MsiInstallProductA)(LPCSTR pkg, LPCSTR cmdLine), MsiInstallProductA, prcnsp);
HOOKAPI(UINT HOOKFNC(MsiOpenPackageA)(LPCSTR pkg, MSIHANDLE* hProduct), MsiOpenPackageA, prcnsp);
HOOKAPI(IUIL HOOKFNC(MsiSetInternalUI)(INSTALLUILEVEL UILevel, HWND* phWnd), MsiSetInternalUI, prcnsp);
*/
#endif

#ifdef _HOOK9x
HOOKAPI(DWRD HOOKFNC(LoadModule)(LPCSTR moduleName, VOID* pBlock), LoadModule, prcnsp);
#endif
#ifdef _HOOK9x
HOOKAPI(BOOL HOOKFNC(CreateProcessAsUserA)(HANDLE hUser, LPCSTR  appName, LPSTR  cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR  currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi), CreateProcessAsUserA, prcnsp);
#endif
HOOKAPI(BOOL HOOKFNC(CreateProcessW)(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi), CreateProcessW, prcnsp);
HOOKAPI(BOOL HOOKFNC(CreateProcessAsUserW)(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi), CreateProcessAsUserW, prcnsp);
HOOKAPI(BOOL HOOKFNC(CreateProcessWithLogonW)(LPCWSTR user, LPCWSTR domain, LPCWSTR pwd, DWORD logonFlags, LPCWSTR appName, LPWSTR cmdLine, DWORD createFlags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi), CreateProcessWithLogonW, prcnsp);
/*
HOOKAPI(SC_H HOOKFNC(CreateServiceA)(SC_HANDLE hSCManager, LPCSTR  name, LPCSTR  display, DWORD access, DWORD type, DWORD start, DWORD error, LPCSTR  path, LPCSTR  load, LPDWORD tagId, LPCSTR  depends, LPCSTR  account, LPCSTR  pwd), CreateServiceA, prcnsp);
HOOKAPI(SC_H HOOKFNC(CreateServiceW)(SC_HANDLE hSCManager, LPCWSTR name, LPCWSTR display, DWORD access, DWORD type, DWORD start, DWORD error, LPCWSTR path, LPCWSTR load, LPDWORD tagId, LPCWSTR depends, LPCWSTR account, LPCWSTR pwd), CreateServiceW, prcnsp);
HOOKAPI(SC_H HOOKFNC(OpenServiceA)(SC_HANDLE hSCManager, LPCSTR  name, DWORD access), OpenServiceA, prcnsp);
HOOKAPI(SC_H HOOKFNC(OpenServiceW)(SC_HANDLE hSCManager, LPCWSTR name, DWORD access), OpenServiceW, prcnsp);
HOOKAPI(BOOL HOOKFNC(StartServiceA)(SC_HANDLE hService, DWORD numArgs, LPCSTR*  argVectors), StartServiceA, prcnsp);
HOOKAPI(BOOL HOOKFNC(StartServiceW)(SC_HANDLE hService, DWORD numArgs, LPCWSTR* argVectors), StartServiceW, prcnsp);

HOOKAPI(UINT HOOKFNC(MsiConfigureProductExW)(LPCWSTR prod, int level, INSTALLSTATE state, LPCWSTR cmdLine), MsiConfigureProductExW, prcnsp);
HOOKAPI(UINT HOOKFNC(MsiInstallProductW)(LPCWSTR pkg, LPCWSTR cmdLine), MsiInstallProductW, prcnsp);
HOOKAPI(UINT HOOKFNC(MsiOpenPackageW)(LPCWSTR pkg, MSIHANDLE* hProduct), MsiOpenPackageW, prcnsp);
*/
//HOOKAPI(HRES HOOKFNC(CoCreateInstance)(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD context, REFIID riid, LPVOID* pPV), CoCreateInstance, prcnsp);

//HOOKAPI(NTST HOOKFNC(NtLoadDriver)  (PUNICODE_STRING driverName), NtLoadDriver, prcnsp);
//HOOKAPI(NTST HOOKFNC(NtUnloadDriver)(PUNICODE_STRING driverName), NtUnloadDriver, prcnsp);
//HOOKAPI(NTST HOOKFNC(ZwLoadDriver)(PUNICODE_STRING driverName), ZwLoadDriver, prcnsp);

//HOOKAPI(VOID HOOKFNC(RaiseException)(DWORD code, DWORD flags, DWORD nArgs, CONST DWORD* pArgs), RaiseException, prcnsp);
//HOOKAPI(BOOL HOOKFNC(TerminateProcess)(HANDLE hProcess, UINT exitCode), TerminateProcess, prcnsp);
//HOOKAPI(NTST HOOKFNC(NtRaiseException)(PEXCEPTION_RECORD pER, PCONTEXT pTC, BOOLEAN handle), NtRaiseException, prcnsp);
//HOOKAPI(NTST HOOKFNC(LdrShutdownProcess)(), LdrShutdownProcess, prcnsp);

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcessA(LPCSTR  appName, LPSTR  cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR  currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi);
BOOL __stdcall hookCreateProcessW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi);
BOOL __stdcall hookCreateProcessAsUserA(HANDLE hUser, LPCSTR  appName, LPSTR  cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR  currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi);
BOOL __stdcall hookCreateProcessAsUserW(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi);
BOOL __stdcall hookCreateProcessWithLogonW(LPCWSTR user, LPCWSTR domain, LPCWSTR pwd, DWORD logonFlags, LPCWSTR appName, LPWSTR cmdLine, DWORD createFlags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi);
DWRD __stdcall hookLoadModule(LPCSTR moduleName, VOID* pBlock);
UINT __stdcall hookWinExec(LPCSTR cLine, UINT show);
/*
SC_H __stdcall hookCreateServiceA(SC_HANDLE hSCManager, LPCSTR  name, LPCSTR  display, DWORD access, DWORD type, DWORD start, DWORD error, LPCSTR  path, LPCSTR  load, LPDWORD tagId, LPCSTR  depends, LPCSTR  account, LPCSTR  pwd);
SC_H __stdcall hookCreateServiceW(SC_HANDLE hSCManager, LPCWSTR name, LPCWSTR display, DWORD access, DWORD type, DWORD start, DWORD error, LPCWSTR path, LPCWSTR load, LPDWORD tagId, LPCWSTR depends, LPCWSTR account, LPCWSTR pwd);
SC_H __stdcall hookOpenServiceA(SC_HANDLE hSCManager, LPCSTR  name, DWORD access);
SC_H __stdcall hookOpenServiceW(SC_HANDLE hSCManager, LPCWSTR name, DWORD access);
BOOL __stdcall hookStartServiceA(SC_HANDLE hService, DWORD numArgs, LPCSTR*  argVectors);
BOOL __stdcall hookStartServiceW(SC_HANDLE hService, DWORD numArgs, LPCWSTR* argVectors);

UINT __stdcall hookMsiConfigureProductExA(LPCSTR  prod, int level, INSTALLSTATE state, LPCSTR  cmdLine);
UINT __stdcall hookMsiConfigureProductExW(LPCWSTR prod, int level, INSTALLSTATE state, LPCWSTR cmdLine);
UINT __stdcall hookMsiInstallProductA(LPCSTR  pkg, LPCSTR  cmdLine);
UINT __stdcall hookMsiInstallProductW(LPCWSTR pkg, LPCWSTR cmdLine);
UINT __stdcall hookMsiOpenPackageA(LPCSTR  pkg, MSIHANDLE* hProduct);
UINT __stdcall hookMsiOpenPackageW(LPCWSTR pkg, MSIHANDLE* hProduct);
IUIL __stdcall hookMsiSetInternalUI(INSTALLUILEVEL UILevel, HWND* phWnd);

//HRES __stdcall hookCoCreateInstance(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD context, REFIID riid, LPVOID* pPV);
*/
//NTST __stdcall hookNtLoadDriver  (PUNICODE_STRING driverName);
//NTST __stdcall hookNtUnloadDriver(PUNICODE_STRING driverName);
//NTST __stdcall hookZwLoadDriver(PUNICODE_STRING driverName);

//VOID __stdcall hookRaiseException(DWORD code, DWORD flags, DWORD nArgs, CONST DWORD* pArgs);
//BOOL __stdcall hookTerminateProcess(HANDLE hProcess, UINT exitCode);
//NTST __stdcall hookNtRaiseException(PEXCEPTION_RECORD pER, PCONTEXT pTC, BOOLEAN handle);
//NTST __stdcall hookLdrShutdownProcess();

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
PVOID hookFuncMisc[] =
{
	(PVOID)hookCreateProcessA,          (PVOID)hookCreateProcessW,
	(PVOID)hookCreateProcessAsUserA,    (PVOID)hookCreateProcessAsUserW,
	(PVOID)hookCreateProcessWithLogonW,
	(PVOID)hookLoadModule,
	(PVOID)hookWinExec,
	(PVOID)hookCreateServiceA,          (PVOID)hookCreateServiceW,
	(PVOID)hookOpenServiceA,            (PVOID)hookOpenServiceW,
	(PVOID)hookStartServiceA,           (PVOID)hookStartServiceW,
	(PVOID)hookMsiInstallProductA,      (PVOID)hookMsiInstallProductW,
//	(PVOID)hookCoCreateInstance,
	(PVOID)NULL,
//	(PVOID)hookNtLoadDriver,
	(PVOID)NULL,
//	(PVOID)hookNtUnloadDriver,
	(PVOID)NULL,
//	(PVOID)hookZwLoadDriver,
	(PVOID)NULL,
//	(PVOID)hookTerminateProcess,
	(PVOID)NULL,
//	(PVOID)hookNtRaiseException,
	(PVOID)NULL,
//	(PVOID)hookLdrShutdownProcess
	(PVOID)NULL
};

PVOID* apifFuncMisc[] =
{
	(PVOID*)&apifCreateProcessA,          (PVOID*)&apifCreateProcessW,
	(PVOID*)&apifCreateProcessAsUserA,    (PVOID*)&apifCreateProcessAsUserW,
	(PVOID*)&apifCreateProcessWithLogonW,
	(PVOID*)&apifLoadModule,
	(PVOID*)&apifWinExec,
	(PVOID*)&apifCreateServiceA,          (PVOID*)&apifCreateServiceW,
	(PVOID*)&apifOpenServiceA,            (PVOID*)&apifOpenServiceW,
	(PVOID*)&apifStartServiceA,           (PVOID*)&apifStartServiceW,
	(PVOID*)&apifMsiInstallProductA,      (PVOID*)&apifMsiInstallProductW,
//	(PVOID*)&apifCoCreateInstance,
	(PVOID*)NULL,
//	(PVOID*)&apifNtLoadDriver,
	(PVOID*)NULL,
//	(PVOID*)&apifNtUnloadDriver,
	(PVOID*)NULL,
//	(PVOID*)&apifZwLoadDriver,
	(PVOID*)NULL,
//	(PVOID*)&apifTerminateProcess,
	(PVOID*)NULL,
//	(PVOID*)&apifNtRaiseException,
	(PVOID*)NULL,
//	(PVOID*)&apifLdrShutdownProcess
	(PVOID*)NULL
};
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astringsA gAppIncludesA, gAppExcludesA, gACSIncludesA, gACSExcludesA;
wstringsA gAppIncludesW, gAppExcludesW, gACSIncludesW, gACSExcludesW;

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, astrings& log)
{
#ifdef BASICLOG
	CHAR msg[1024], *yes = "yes", *no = "no";

	log.push_back("-- Processes");
//	_snprintf(msg, SIZEOF(msg), "   Use:               %s", pipedata.redirMisc ? yes : no);
//	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Inject children:   %s", pipedata.redirMisc ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Stop MS installs:  %s", pipedata.redirMSI  ? yes : no);
	log.push_back(msg);
#endif

	bool    incall  = gAppIncludesA.size() == 0;
	bool    excall  = gAppExcludesA.size() == 1 && gAppExcludesA[0] == "*";
	bool    incsome = gAppIncludesA.size() >  0;
	bool    excsome = gAppExcludesA.size() >  0;
	astring incttl  = "Execs redirected";
	astring excttl  = "Not redirected";

#ifdef BASICLOG
	astring incmsg  = "<everything except \"" + excttl + "\">";
	astring excmsg  = "<everything except \"" + incttl + "\">";
//	prt::InitLog(incttl+": ", incmsg, gAppIncludesA, incall, incsome, log);
//	prt::InitLog(excttl+": ", excmsg, gAppExcludesA, excall, excsome, log);
	prt::InitLog(incttl+": ", incmsg, gACSIncludesA, incall, incsome, log);
	prt::InitLog(excttl+": ", excmsg, gACSExcludesA, excall, excsome, log);
#endif

	gACSIncludesA.clear();
	gACSExcludesA.clear();

#ifdef BASICLOG
	log.push_back("\r\n");
#endif
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, wstrings& log)
{
#ifdef BASICLOG
	WCHAR   msg[1024];
	LPCWSTR yes = L"yes", no = L"no";

	log.push_back(L"-- Processes");
//	_snwprintf(msg, SIZEOF(msg), L"   Use:               %s", pipedata.redirMisc ? yes : no);
//	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Inject children:   %s", pipedata.redirMisc ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Stop MS installs:  %s", pipedata.redirMSI  ? yes : no);
	log.push_back(msg);
#endif

	bool    incall  = gAppIncludesW.size() == 0;
	bool    excall  = gAppExcludesW.size() == 1 && gAppExcludesW[0] == L"*";
	bool    incsome = gAppIncludesW.size() >  0;
	bool    excsome = gAppExcludesW.size() >  0;
	wstring incttl  = L"Execs redirected";
	wstring excttl  = L"Not redirected";

#ifdef BASICLOG
	wstring incmsg  = L"<everything except \"" + excttl + L"\">";
	wstring excmsg  = L"<everything except \"" + incttl + L"\">";
//	prt::InitLog(incttl+L": ", incmsg, gAppIncludesW, incall, incsome, log);
//	prt::InitLog(excttl+L": ", excmsg, gAppExcludesW, excall, excsome, log);
	prt::InitLog(incttl+L": ", incmsg, gACSIncludesW, incall, incsome, log);
	prt::InitLog(excttl+L": ", excmsg, gACSExcludesW, excall, excsome, log);
#endif

	gACSIncludesW.clear();
	gACSExcludesW.clear();

#ifdef BASICLOG
	log.push_back(L"\r\n");
#endif
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void HookAPIs(bool redirectMSI, bool winNT, bool init)
{
#ifdef _USEJPEMCH
	bool hookMisc[] = { true, redirectMSI, redirectMSI, false, false, false };
	JPEHookMisc(hookFuncMisc, apifFuncMisc, hookMisc);
#else
#ifdef _HOOK9x
	KERHKMD(CreateProcessA, NULL, true, init);
	KERHKMD(WinExec, NULL, true, init);

	if( redirectMSI )
	{
//		if( init )
		{
			HMODULE hLib = GetModuleHandleA("msi.dll");
			if( hLib )
			{
				if( _stricmp(gaexeName, "msiexec.exe") == 0 )
				{
//					MessageBoxA(NULL,
//					"The " APPNAMEA " runtime does not directly support the portablizing of Windows Installer-based installs,\n"
//					"since doing so requires applying itself to the installer *system user* service process. At this time,\n"
//					"it is not seen as a good idea to do that in an automated manner.\n\n"
//					"But, you can try following the instructions given in the JPE Sandbox archive to portablize the install\n"
//					"using a different technique that requires you to manually control the application of the " APPNAMEA "\n"
//					"runtime to the installer service.\n\n"
//					APPNAMEA " will now terminate this process, which should, hopefully and eventually, terminate all of the\n"
//					"installer processes as well. If not, you will need to manually terminate them all yourself. You may also\n"
//					"need to manually clean up any temporary files left behind by the installer processes.",
//					APPNAMEA " - prc::HookAPIs",
//					APPNAMEA,
//					gaexeName,
//					MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
					ExitProcess(1);
				}
			}
		}

/*		MSIHKMD(MsiConfigureProductExA, NULL, true, init);
		MSIHKMD(MsiInstallProductA, NULL, true, init);
		MSIHKMD(MsiOpenPackageA, NULL, true, init);
		MSIHKMD(MsiSetInternalUI, NULL, true, init);
//		OLEHOOK(CoCreateInstance);*/
	}
#endif

#ifdef _HOOK9x
	KERHKMD(LoadModule, NULL, true, init);
#endif

	if( winNT )
	{
#ifdef _HOOK9x
	ADVHKMD(CreateProcessAsUserA, NULL, true, init);
#endif
	KERHKMD(CreateProcessW, NULL, true, init);
	ADVHKMD(CreateProcessAsUserW, NULL, true, init);
	ADVHKMD(CreateProcessWithLogonW, NULL, true, init);
/*
	if( redirectMSI )
	{
		ADVHKMD(CreateServiceA, NULL, true, init);
		ADVHKMD(CreateServiceW, NULL, true, init);
		ADVHKMD(OpenServiceA, NULL, true, init);
		ADVHKMD(OpenServiceW, NULL, true, init);
		ADVHKMD(StartServiceA, NULL, true, init);
		ADVHKMD(StartServiceW, NULL, true, init);

		MSIHKMD(MsiConfigureProductExW, NULL, true, init);
		MSIHKMD(MsiInstallProductW, NULL, true, init);
		MSIHKMD(MsiOpenPackageW, NULL, true, init);

//		NTDHOOK(NtLoadDriver);
//		NTDHOOK(NtUnloadDriver);
//		NTDHOOK(ZwLoadDriver);
	}*/

//	NTDHOOK(NtRaiseException);
//	NTDHOOK(LdrShutdownProcess);
	}

//	KERHOOK(RaiseException);
//	KERHOOK(TerminateProcess);
#endif
}

// ----------------------------------------------------------------------------
void UnHookAPIs(bool redirectMSI, bool winNT)
{
#ifdef _USEJPEMCH
//	bool hookMisc[] = { true, redirectMSI, redirectMSI, false, false, false };
//	JPEUnhookMisc(apifFuncMisc, hookMisc);
#else
#ifdef _HOOK9x
	ENDHOOK(CreateProcessA);
	ENDHOOK(WinExec);

/*	if( redirectMSI )
	{
		ENDHOOK(MsiConfigureProductExA);
		ENDHOOK(MsiInstallProductA);
		ENDHOOK(MsiOpenPackageA);
		ENDHOOK(MsiSetInternalUI);
//		ENDHOOK(CoCreateInstance);
	}
*/
#endif

#ifdef _HOOK9x
	ENDHOOK(LoadModule);
#endif

	if( winNT )
	{
#ifdef _HOOK9x
	ENDHOOK(CreateProcessAsUserA);
#endif
	ENDHOOK(CreateProcessW);
	ENDHOOK(CreateProcessAsUserW);
	ENDHOOK(CreateProcessWithLogonW);

/*	if( redirectMSI )
	{
		ENDHOOK(CreateServiceA);
		ENDHOOK(CreateServiceW);
		ENDHOOK(OpenServiceA);
		ENDHOOK(OpenServiceW);
		ENDHOOK(StartServiceA);
		ENDHOOK(StartServiceW);

		ENDHOOK(MsiConfigureProductExW);
		ENDHOOK(MsiInstallProductW);
		ENDHOOK(MsiOpenPackageW);

//		ENDHOOK(NtLoadDriver);
//		ENDHOOK(NtUnloadDriver);
//		ENDHOOK(ZwLoadDriver);
	}
*/
//	ENDHOOK(NtRaiseException);
//	ENDHOOK(LdrShutdownProcess);
	}

//	ENDHOOK(RaiseException);
//	ENDHOOK(TerminateProcess);
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef USELOCK
//HANDLE  CreateProcessInit(LPCSTR  appName, LPCSTR  cmdLine, LPCSTR  currDir, BOOL useHandles, bool& samee, astring& newLine, LPSTR  newName, LPSTR  newDir, bool& redirCall);
//HANDLE  CreateProcessInit(LPCWSTR appName, LPCWSTR cmdLine, LPCWSTR currDir, BOOL useHandles, bool& samee, wstring& newLine, LPWSTR newName, LPWSTR newDir, bool& redirCall);
void    CreateProcessInit(LPCSTR  appName, LPCSTR  cmdLine, LPCSTR  currDir, BOOL useHandles, astring& newLine, LPSTR  newName, LPSTR  newDir, bool& redirCall);
void    CreateProcessInit(LPCWSTR appName, LPCWSTR cmdLine, LPCWSTR currDir, BOOL useHandles, wstring& newLine, LPWSTR newName, LPWSTR newDir, bool& redirCall);
#define CREATEPROCESSINIT(an, cl, cd, uh, nl, nn, nd) \
		CreateProcessInit(an, cl, cd, uh, nl, nn, nd, redirCall);
#else
//HANDLE  CreateProcessInit(LPCSTR  appName, LPCSTR  cmdLine, LPCSTR  currDir, BOOL useHandles, bool& samee, astring& newLine, LPSTR  newName, LPSTR  newDir);
//HANDLE  CreateProcessInit(LPCWSTR appName, LPCWSTR cmdLine, LPCWSTR currDir, BOOL useHandles, bool& samee, wstring& newLine, LPWSTR newName, LPWSTR newDir);
void    CreateProcessInit(LPCSTR  appName, LPCSTR  cmdLine, LPCSTR  currDir, BOOL useHandles, astring& newLine, LPSTR  newName, LPSTR  newDir);
void    CreateProcessInit(LPCWSTR appName, LPCWSTR cmdLine, LPCWSTR currDir, BOOL useHandles, wstring& newLine, LPWSTR newName, LPWSTR newDir);
#define CREATEPROCESSINIT(an, cl, cd, uh, nl, nn, nd) \
		CreateProcessInit(an, cl, cd, uh, nl, nn, nd);
#endif

bool    ValidExe(LPCSTR func, LPCSTR  appName, LPCSTR  cmdLine, bool& ignore);
bool    ValidExe(LPCSTR func, LPCWSTR appName, LPCWSTR cmdLine, bool& ignore);
astring GetCmdLineApp(LPCSTR  cmdLine);
wstring GetCmdLineApp(LPCWSTR cmdLine);

#ifdef WFSPLUGIN
astring ValCmdLine(LPCSTR  cmdLine);
wstring ValCmdLine(LPCWSTR cmdLine);
#endif
/*
#ifdef _USENTDLL
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtLoadDriver(PUNICODE_STRING driverName)
{
	if( gCallSyst )
		return apifNtLoadDriver(driverName);

	GetCaller();
	BEGSERIALIZE(szNtLoadDriver, hookNtLoadDriver);
	LOGMIS(szNtLoadDriver, driverName->Buffer, false);
	LogCaller();

//	key=HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Services\NirSoftOpenedFilesDriver
//	val=ImagePath
//	dat=\??\C:\WINDOWS\system32\drivers\NirSoftOpenedFilesDriver.sys

//	driverName=\registry\machine\SYSTEM\CurrentControlSet\Services\NirSoftOpenedFilesDriver

	LPCWSTR skey = L"\\registry\\machine\\system\\currentcontrolset\\services\\";
	int     lkey = wcslen(skey);
	HKEY    hKey = NULL;

	if( wcsnicmp(driverName->Buffer, skey, lkey) == 0 )
	{
		RegOpenKeyW(HKEY_LOCAL_MACHINE, driverName->Buffer+18, &hKey);

		if( hKey )
		{
			WCHAR   oip[MAXPATH] = L"", nip[MAXPATH];
			LPCWSTR lip = L"ImagePath";
			DWORD   siz = SIZEOF(oip);

			RegQueryValueExW(hKey, lip, NULL, NULL, (BYTE*)oip, &siz);
			LOGMIS("ImagePath value=", oip, true);

			LPCWSTR bip = L"\\??\\";
			bool    pip = wcsnicmp(oip, bip, 4) == 0;
			bool    rexists, iexists;

//			if( wfs::ValidatePath(oip, nip, false, false) )
			if( wfs::ValidatePath(oip+(pip ? 4 : 0), nip, false, false, &rexists, &iexists) )
			{
				// the following reg change will only work if the reg key is not being
				// redirected into a portable registry - that's because it's impossible
				// to redirect the internal registry usage of the NTDLL NtLoadDriver
				// api function - so without knowing if the reg key is being redirected
				// or not, the best approach for now is to tell the user what's going on

				// could check to see if reg redirection at all is going on and if not,
				// go ahead and make the change (since it will be changing the actual
				// system registry) - also could check to see if reg redirection is going
				// on but this particular key is being bypassed (excluded & not included)
//
////				wstring sip = L"\"" + wstring(nip) + L"\"";
//				wstring sip = (pip ? bip : L"") + wstring(nip);
//				RegSetValueExW(hKey, lip, NULL, REG_EXPAND_SZ, (BYTE*)sip.c_str(), (sip.size()+1)*sizeof(nip[0]));

				LOGMIS("***** New ImagePath value=", sip.c_str(), true);

				if( rexists && !iexists )
				{
					static bool inmsg = false;

					RegCloseKey(hKey);

					if( inmsg == false )
					{
						inmsg =  true;
						MessageBoxA(NULL,
							"The application is attempting to load a device driver\n"
							"that has been redirected into its portable file system,\n"
							"and therefore the load will fail.\n\n"
							"For the load to work, you need to either:\n"
							"1) not redirect file system changes, or\n"
							"2) exclude the driver's full path from redirection.\n\n"
							"In addition, you need to exclude the\n"
							"HKEY_LOCAL_MACHINE\\System\\CurrentControlSet\n"
							"registry path from redirection."
							,DLLNAMEA, MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
						inmsg =  false;
					}

					return STATUS_UNSUCCESSFUL;
				}
			}

			RegCloseKey(hKey);

//			MessageBoxA(NULL, "Break Point", DLLNAMEA, MB_OK);
		}
	}

	NTSTATUS ret = apifNtLoadDriver(driverName);

	LOGRET(ret);
	ENDSERIALIZE(szNtLoadDriver);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtUnloadDriver(PUNICODE_STRING driverName)
{
	if( gCallSyst )
		return apifNtUnloadDriver(driverName);

	GetCaller();
	BEGSERIALIZE(szNtUnloadDriver, hookNtUnloadDriver);
	LOGMIS(szNtUnloadDriver, driverName->Buffer, false);
	LogCaller();

	NTSTATUS ret = apifNtUnloadDriver(driverName);

	LPCWSTR skey1          = L"\\registry\\machine\\system\\currentcontrolset\\services\\";
	int     lkey1          = wcslen(skey1);
	WCHAR   skey2[MAXPATH] = L"system\\currentcontrolset\\enum\\root\\legacy_";
	int     lkey2          = wcslen(skey2);
	HKEY    hKey           = NULL;

	if( wcsnicmp(driverName->Buffer, skey1, lkey1) == 0 )
	{
		// see if we need to get rid of the reg keys that the NtLoadDriver api call creates
		// the first key was created by the app - the second key was created by the system

		// key=HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Services\NirSoftOpenedFilesDriver
		// key=HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Enum\Root\LEGACY_NIRSOFTOPENEDFILESDRIVER

		wcscat(skey2, driverName->Buffer+18);
		RegOpenKeyW(HKEY_LOCAL_MACHINE, skey2, &hKey);

		if( hKey )
		{
			LOGREGW(L"***** Registry key still exists *****", hKey, skey2, true);
			RegCloseKey(hKey);
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szNtUnLoadDriver);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookZwLoadDriver(PUNICODE_STRING driverName)
{
	if( gCallSyst )
		return apifZwLoadDriver(driverName);

	GetCaller();
	BEGSERIALIZE(szZwLoadDriver, hookZwLoadDriver);
	LOGMIS(szZwLoadDriver, driverName->Buffer, false);
	LogCaller();

	NTSTATUS ret = apifZwLoadDriver(driverName);

	LOGRET(ret);
	ENDSERIALIZE(szZwLoadDriver);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
VOID __stdcall hookRaiseException(DWORD code, DWORD flags, DWORD nArgs, CONST DWORD* pArgs)
{
	if( gCallSyst )
	{
		apifRaiseException(code, flags, nArgs, pArgs);
		return;
	}

	GetCaller();
	BEGSERIALIZE(szRaiseException, hookRaiseException);
	LOGMIS(szRaiseException, (LPCSTR)NULL, false);
	LogCaller();

	LOGMIS("***** AN EXCEPTION HAS BEEN RAISED *****", (LPCSTR)NULL, false);

	apifRaiseException(code, flags, nArgs, pArgs);

	ENDSERIALIZE(szRaiseException);
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookTerminateProcess(HANDLE hProcess, UINT exitCode)
{
	if( gCallSyst )
		return apifTerminateProcess(hProcess, exitCode);

	GetCaller();
	BEGSERIALIZE(szTerminateProcess, hookTerminateProcess);
	LOGMIS(szTerminateProcess, (LPCSTR)NULL, false);
	LogCaller();

	BOOL ret = FALSE;

	if( hProcess == GetCurrentProcess() )
	{
		LOGMIS("***** TRYING TO TERMINATE MYSELF - MUST FLUSH IN-MEMORY REG *****", (LPCSTR)NULL, false);
	}

	ret = apifTerminateProcess(hProcess, exitCode);

	LOGRET(ret);
	ENDSERIALIZE(szTerminateProcess);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtRaiseException(PEXCEPTION_RECORD pER, PCONTEXT pTC, BOOLEAN handle)
{
	if( gCallSyst )
		return apifNtRaiseException(pER, pTC, handle);

	GetCaller();
	BEGSERIALIZE(szNtRaiseException, hookNtRaiseException);
	LOGMIS(szNtRaiseException, (LPCSTR)NULL, false);
	LogCaller();

	LOGMIS("***** AN EXCEPTION HAS BEEN RAISED *****", (LPCSTR)NULL, false);

	NTSTATUS ret = apifNtRaiseException(pER, pTC, handle);

	LOGRET(ret);
	ENDSERIALIZE(szNtRaiseException);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookLdrShutdownProcess()
{
	if( gCallSyst )
		return apifLdrShutdownProcess();

	GetCaller();
	BEGSERIALIZE(szLdrShutdownProcess, hookLdrShutdownProcess);
	LOGMIS(szLdrShutdownProcess, (LPCSTR)NULL, false);
	LogCaller();

	LOGMIS("***** PROCESS IS BEING SHUT DOWN - MUST FLUSH IN-MEMORY REG *****", (LPCSTR)NULL, false);

	NTSTATUS ret = apifLdrShutdownProcess();

	LOGRET(ret);
	ENDSERIALIZE(szLdrShutdownProcess);
	return ret;
}

#endif // _USENTDLL*/

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcessA(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi)
{
#ifdef WFSPLUGIN
	if( gCallSyst || (gByPassWFS && gByPassPrc) )
#else
	if( gCallSyst ||  gByPassPrc )
#endif
		return apifCreateProcessA(appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi);

	GetCaller();
	BEGSERIALIZE(szCreateProcessA, hookCreateProcessA);
	LOGMIS(szCreateProcessA, appName, false);
	LOGMIS(" ",              cmdLine, true);
	LOGMIS(" ",              currDir, true);
	LogCaller();

	astring newLine;
	CHAR    newName[MAXPATH], newDir[MAXPATH];
	BOOL    ret    = FALSE;
	bool    ignore = false;

	CREATEPROCESSINIT(appName, cmdLine, currDir, useHandles, newLine, newName, newDir);

	if( ValidExe(szCreateProcessA, newName, newLine.c_str(), ignore) )
	{
		LPCSTR app = appName ? newName                : appName;
		LPSTR  cmd = cmdLine ? (LPSTR)newLine.c_str() : cmdLine;
		LPCSTR dir = currDir ? newDir                 : currDir;

		if( ret = CreateProcessWithDLLA(app, cmd, proc_sa, thrd_sa, useHandles,
										flags, env, dir, si, pi, gadllPath,
										apifCreateProcessA, !ignore) )
		{
			dsc::SetHasChild();

			if( ignore )
				ResumeThread(pi->hThread);
			else
				SetPipe(flags, pi->dwProcessId, pi->hThread);
		}
		#ifdef _LOGMISC
		else
		{
			LOGMIS("Failed to start the process", (LPCSTR)NULL, true);
		}
		#endif
	}
	else
	{
//		MessageBoxA(NULL,
//					APPNAMEA " does not yet support the portablizing of non-32-bit Windows applications.",
//					APPNAMEA " - CreateProcess",
//					MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
		SetLastError(ERROR_NOT_SUPPORTED);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateProcessA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcessW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi)
{
#ifdef WFSPLUGIN
	if( gCallSyst || (gByPassWFS && gByPassPrc) )
#else
	if( gCallSyst ||  gByPassPrc )
#endif
		return apifCreateProcessW(appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi);

	GetCaller();
	BEGSERIALIZE(szCreateProcessW, hookCreateProcessW);
	LOGMIS(szCreateProcessW, appName, false);
	LOGMIS(" ",              cmdLine, true);
	LOGMIS(" ",              currDir, true);
	LogCaller();

	wstring newLine;
	WCHAR   newName[MAXPATH], newDir[MAXPATH];
	BOOL    ret    = FALSE;
	bool    ignore = false;

	CREATEPROCESSINIT(appName, cmdLine, currDir, useHandles, newLine, newName, newDir);

	if( ValidExe(szCreateProcessW, newName, newLine.c_str(), ignore) )
	{
		LPCWSTR app = appName ? newName                 : appName;
		LPWSTR  cmd = cmdLine ? (LPWSTR)newLine.c_str() : cmdLine;
		LPCWSTR dir = currDir ? newDir                  : currDir;

		if( ret = CreateProcessWithDLLW(app, cmd, proc_sa, thrd_sa, useHandles,
										flags, env, dir, si, pi, gwdllPath,
										apifCreateProcessW, !ignore) )
		{
			dsc::SetHasChild();

			if( ignore )
				ResumeThread(pi->hThread);
			else
				SetPipe(flags, pi->dwProcessId, pi->hThread);
		}
		#ifdef _LOGMISC
		else
		{
			LOGMIS("Failed to start the process", (LPCSTR)NULL, true);
		}
		#endif
	}
	else
	{
//		MessageBoxA(NULL,
//					APPNAMEA " does not yet support the portablizing of non-32-bit Windows applications.",
//					APPNAMEA " - CreateProcess",
//					MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
		SetLastError(ERROR_NOT_SUPPORTED);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateProcessW);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcessAsUserA(HANDLE hUser, LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi)
{
#ifdef WFSPLUGIN
	if( gCallSyst || (gByPassWFS && gByPassPrc) )
#else
	if( gCallSyst ||  gByPassPrc )
#endif
		return apifCreateProcessAsUserA(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi);

	GetCaller();
	BEGSERIALIZE(szCreateProcessAsUserA, hookCreateProcessAsUserA);
	LOGMIS(szCreateProcessAsUserA, appName, false);
	LOGMIS(" ",                    cmdLine, true);
	LOGMIS(" ",                    currDir, true);
	LogCaller();

	astring newLine;
	CHAR    newName[MAXPATH], newDir[MAXPATH];
	BOOL    ret    = FALSE;
	bool    ignore = false;

	CREATEPROCESSINIT(appName, cmdLine, currDir, useHandles, newLine, newName, newDir);

	if( ValidExe(szCreateProcessAsUserA, newName, newLine.c_str(), ignore) )
	{
		LPCSTR app = appName ? newName                : appName;
		LPSTR  cmd = cmdLine ? (LPSTR)newLine.c_str() : cmdLine;
		LPCSTR dir = currDir ? newDir                 : currDir;

		if( ret = CreateProcessAsUserWithDLLA(hUser, app, cmd, proc_sa, thrd_sa, useHandles,
											  flags, env, dir, si, pi, gadllPath,
											  apifCreateProcessAsUserA, !ignore) )
		{
			dsc::SetHasChild();

			if( ignore )
				ResumeThread(pi->hThread);
			else
				SetPipe(flags, pi->dwProcessId, pi->hThread);
		}
		#ifdef _LOGMISC
		else
		{
			LOGMIS("Failed to start the process", (LPCSTR)NULL, true);
		}
		#endif
	}
	else
	{
//		MessageBoxA(NULL,
//					APPNAMEA " does not yet support the portablizing of non-32-bit Windows applications.",
//					APPNAMEA " - CreateProcessAsUser",
//					MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
		SetLastError(ERROR_NOT_SUPPORTED);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateProcessAsUserA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcessAsUserW(HANDLE hUser, LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi)
{
#ifdef WFSPLUGIN
	if( gCallSyst || (gByPassWFS && gByPassPrc) )
#else
	if( gCallSyst ||  gByPassPrc )
#endif
		return apifCreateProcessAsUserW(hUser, appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi);

	GetCaller();
	BEGSERIALIZE(szCreateProcessAsUserW, hookCreateProcessAsUserW);
	LOGMIS(szCreateProcessAsUserW, appName, false);
	LOGMIS(" ",                    cmdLine, true);
	LOGMIS(" ",                    currDir, true);
	LogCaller();

	wstring newLine;
	WCHAR   newName[MAXPATH], newDir[MAXPATH];
	BOOL    ret    = FALSE;
	bool    ignore = false;

	CREATEPROCESSINIT(appName, cmdLine, currDir, useHandles, newLine, newName, newDir);

	if( ValidExe(szCreateProcessAsUserW, newName, newLine.c_str(), ignore) )
	{
		LPCWSTR app = appName ? newName                 : appName;
		LPWSTR  cmd = cmdLine ? (LPWSTR)newLine.c_str() : cmdLine;
		LPCWSTR dir = currDir ? newDir                  : currDir;

		if( ret = CreateProcessAsUserWithDLLW(hUser, app, cmd, proc_sa, thrd_sa, useHandles,
											  flags, env, dir, si, pi, gwdllPath,
											  apifCreateProcessAsUserW, !ignore) )
		{
			dsc::SetHasChild();

			if( ignore )
				ResumeThread(pi->hThread);
			else
				SetPipe(flags, pi->dwProcessId, pi->hThread);
		}
		#ifdef _LOGMISC
		else
		{
			LOGMIS("Failed to start the process", (LPCSTR)NULL, true);
		}
		#endif
	}
	else
	{
//		MessageBoxA(NULL,
//					APPNAMEA " does not yet support the portablizing of non-32-bit Windows applications.",
//					APPNAMEA " - CreateProcessAsUser",
//					MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
		SetLastError(ERROR_NOT_SUPPORTED);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateProcessAsUserW);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcessWithLogonW(LPCWSTR user, LPCWSTR domain, LPCWSTR pwd, DWORD logonFlags, LPCWSTR appName, LPWSTR cmdLine, DWORD createFlags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi)
{
#ifdef WFSPLUGIN
	if( gCallSyst || (gByPassWFS && gByPassPrc) )
#else
	if( gCallSyst ||  gByPassPrc )
#endif
		return apifCreateProcessWithLogonW(user, domain, pwd, logonFlags, appName, cmdLine, createFlags, env, currDir, si, pi);

	GetCaller();
	BEGSERIALIZE(szCreateProcessWithLogonW, hookCreateProcessWithLogonW);
	LOGMIS(szCreateProcessWithLogonW, user,    false);
	LOGMIS(" ",                       domain,  true);
	LOGMIS(" ",                       pwd,     true);
	LOGMIS(" ",                       appName, true);
	LOGMIS(" ",                       cmdLine, true);
	LOGMIS(" ",                       currDir, true);
	LogCaller();


	ByPassWFSBeg();
	gByPassPrc = TRUE;
	BOOL ret = apifCreateProcessWithLogonW(user, domain, pwd, logonFlags, appName, cmdLine, createFlags, env, currDir, si, pi);
	gByPassPrc = FALSE;
	ByPassWFSEnd();

	if( ret ) dsc::SetHasChild();

	LOGRET(ret);
	ENDSERIALIZE(szCreateProcessWithLogonW);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookLoadModule(LPCSTR moduleName, VOID* pBlock)
{
#ifdef WFSPLUGIN
	if( gCallSyst || (gByPassWFS && gByPassPrc) )
#else
	if( gCallSyst ||  gByPassPrc )
#endif
		return apifLoadModule(moduleName, pBlock);

	GetCaller();
	BEGSERIALIZE(szLoadModule, hookLoadModule);
	LOGMIS(szLoadModule, moduleName, false);
	LogCaller();

	ByPassWFSBeg();
	gByPassPrc = TRUE;
	DWORD ret = apifLoadModule(moduleName, pBlock);
	gByPassPrc = FALSE;
	ByPassWFSEnd();

	if( ret > 31 ) dsc::SetHasChild();

	LOGRET(ret);
	ENDSERIALIZE(szLoadModule);
	return ret;
}
#endif

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
UINT __stdcall hookWinExec(LPCSTR cLine, UINT show)
{
#ifdef WFSPLUGIN
	if( gCallSyst || (gByPassWFS && gByPassPrc) )
#else
	if( gCallSyst ||  gByPassPrc )
#endif
		return apifWinExec(cLine, show);

	GetCaller();
	BEGSERIALIZE(szWinExec, hookWinExec);
	LOGMIS(szWinExec, cLine, false);
	LogCaller();

	LPCTSTR              appName    = NULL;
	CHAR*                cmdLine    = new CHAR[strlen(cLine)+1];
	SECURITY_ATTRIBUTES* proc_sa    = NULL;
	SECURITY_ATTRIBUTES* thrd_sa    = NULL;
	BOOL                 useHandles = FALSE;
	DWORD                flags      = CREATE_DEFAULT_ERROR_MODE | NORMAL_PRIORITY_CLASS;
	VOID*                env        = NULL;
	LPCSTR               currDir    = NULL;
	STARTUPINFOA         si;
	PROCESS_INFORMATION  pi;

	strcpy(cmdLine, cLine);

	ZeroMemory(&si,  sizeof(si));
	si.cb          = sizeof(si);
	si.dwFlags     = STARTF_USESHOWWINDOW;
	si.wShowWindow = show;

	astring newLine;
	CHAR    newName[MAXPATH], newDir[MAXPATH];
	UINT    ret    = ERROR_FILE_NOT_FOUND;
	bool    ignore = false;

	CREATEPROCESSINIT(appName, cmdLine, currDir, useHandles, newLine, newName, newDir);

	if( ValidExe(szWinExec, newName, newLine.c_str(), ignore) )
	{
		LPCSTR app = appName ? newName                : appName;
		LPSTR  cmd = cmdLine ? (LPSTR)newLine.c_str() : cmdLine;
		LPCSTR dir = currDir ? newDir                 : currDir;

		if( CreateProcessWithDLLA(app, cmd, proc_sa, thrd_sa, useHandles,
								  flags, env, dir, &si, &pi, gadllPath,
								  apifCreateProcessA, !ignore) )
		{
			dsc::SetHasChild();

			if( ignore )
				ResumeThread(pi.hThread);
			else
				SetPipe(flags, pi.dwProcessId, pi.hThread);

			if( pi.hProcess ) ext::CloseHandle(pi.hProcess);
			if( pi.hThread  ) ext::CloseHandle(pi.hThread);

			ret = pi.dwProcessId;
		}
		#ifdef _LOGMISC
		else
		{
			LOGMIS("Failed to start the process", (LPCSTR)NULL, true);
		}
		#endif
	}
	else
	{
//		MessageBoxA(NULL,
//					APPNAMEA " does not yet support the portablizing of non-32-bit Windows applications.",
//					APPNAMEA " - WinExec",
//					MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
		SetLastError(ERROR_NOT_SUPPORTED);
	}

	delete [] cmdLine;

	LOGRET(ret);
	ENDSERIALIZE(szWinExec);
	return ret;
}
#endif
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
SC_HANDLE __stdcall hookCreateServiceA(SC_HANDLE hSCManager, LPCSTR name, LPCSTR display, DWORD access, DWORD type, DWORD start, DWORD error, LPCSTR path, LPCSTR load, LPDWORD tagId, LPCSTR depends, LPCSTR account, LPCSTR pwd)
{
	if( gCallSyst || gByPassPrc )
		return apifCreateServiceA(hSCManager, name, display, access, type, start, error, path, load, tagId, depends, account, pwd);

	GetCaller();
	BEGSERIALIZE(szCreateServiceA, hookCreateServiceA);
	LOGMIS(szCreateServiceA, name, false);
	LOGMIS(" display", display, false);
	LOGMIS(" path",    path,    false);
	LOGMIS(" load",    load,    false);
	LOGMIS(" depends", depends, false);
	LOGMIS(" account", account, false);
	LOGMIS(" pwd",     pwd,     false);
	LogCaller();

	SC_HANDLE ret   = NULL;
//	LPCSTR    cpath = path;
//
//#ifdef WFSPLUGIN
//	CHAR newpath[MAXPATH];
//
//#ifdef DISCOVER
//	if( gPipeData.discovery )
//	{
//		DiscoverIt(path, gDiscovPth);
//	}
//	else
//#endif
//	if( !ByPassModule() )
//	{
//		if( wfs::ValidatePath(path, newpath, false, false) )
//		{
//			LOGWFSA("***** Changing path *****", newpath, true);
//			cpath = newpath;
//		}
//	}
//#endif
//
//	gByPassPrc = TRUE;
//	ret = apifCreateServiceA(hSCManager, name, display, access, type, start, error, cpath, load, tagId, depends, account, pwd);
//	gByPassPrc = FALSE;

	CHAR    msg[1024], ttl[1024];
	_snprintf(msg, SIZEOF(msg), APPNAMEA " does not yet support the portablizing of %s services.", "created");
	_snprintf(ttl, SIZEOF(msg), APPNAMEA " - %s(%s)", "CreateService", name);
	MessageBoxA(NULL, msg, ttl, MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szCreateServiceA);
	return ret;
}

// ----------------------------------------------------------------------------
SC_HANDLE __stdcall hookCreateServiceW(SC_HANDLE hSCManager, LPCWSTR name, LPCWSTR display, DWORD access, DWORD type, DWORD start, DWORD error, LPCWSTR path, LPCWSTR load, LPDWORD tagId, LPCWSTR depends, LPCWSTR account, LPCWSTR pwd)
{
	if( gCallSyst || gByPassPrc )
		return apifCreateServiceW(hSCManager, name, display, access, type, start, error, path, load, tagId, depends, account, pwd);

	GetCaller();
	BEGSERIALIZE(szCreateServiceW, hookCreateServiceW);
	LOGMIS(szCreateServiceW, name, false);
	LOGMIS(" display", display, false);
	LOGMIS(" path",    path,    false);
	LOGMIS(" load",    load,    false);
	LOGMIS(" depends", depends, false);
	LOGMIS(" account", account, false);
	LOGMIS(" pwd",     pwd,     false);
	LogCaller();

	SC_HANDLE ret   = NULL;
//	LPCWSTR   cpath = path;
//
//#ifdef WFSPLUGIN
//	WCHAR newpath[MAXPATH];
//
//#ifdef DISCOVER
//	if( gPipeData.discovery )
//	{
//		DiscoverIt(path, gDiscovPth);
//	}
//	else
//#endif
//	if( !ByPassModule() )
//	{
//		if( wfs::ValidatePath(path, newpath, false, false) )
//		{
//			LOGWFSW(L"***** Changing path *****", newpath, true);
//			cpath = newpath;
//		}
//	}
//#endif
//
//	gByPassPrc = TRUE;
//	ret = apifCreateServiceW(hSCManager, name, display, access, type, start, error, cpath, load, tagId, depends, account, pwd);
//	gByPassPrc = FALSE;

	WCHAR    msg[1024], ttl[1024];
	_snwprintf(msg, SIZEOF(msg), APPNAMEW L" does not yet support the portablizing of %s services.", L"created");
	_snwprintf(ttl, SIZEOF(msg), APPNAMEW L" - %s(%s)", L"CreateService", name);

	ntMessageBoxW(NULL, msg, ttl, MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);

	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szCreateServiceW);
	return ret;
}

// ----------------------------------------------------------------------------
SC_HANDLE __stdcall hookOpenServiceA(SC_HANDLE hSCManager, LPCSTR name, DWORD access)
{
	if( gCallSyst || gByPassPrc )
		return apifOpenServiceA(hSCManager, name, access);

	GetCaller();
	BEGSERIALIZE(szOpenServiceA, hookOpenServiceA);
	LOGMIS(szOpenServiceA, name, false);
	LogCaller();

	SC_HANDLE ret = NULL;

	gByPassPrc = TRUE;
	ret = apifOpenServiceA(hSCManager, name, access);
	gByPassPrc = FALSE;

	CHAR    msg[1024], ttl[1024];
	_snprintf(msg, SIZEOF(msg), APPNAMEA " does not yet support the portablizing of %s services.", "opened");
	_snprintf(ttl, SIZEOF(msg), APPNAMEA " - %s(%s)", "OpenService", name);
	MessageBoxA(NULL, msg, ttl, MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szOpenServiceA);
	return ret;
}

// ----------------------------------------------------------------------------
SC_HANDLE __stdcall hookOpenServiceW(SC_HANDLE hSCManager, LPCWSTR name, DWORD access)
{
	if( gCallSyst || gByPassPrc )
		return apifOpenServiceW(hSCManager, name, access);

	GetCaller();
	BEGSERIALIZE(szOpenServiceW, hookOpenServiceW);
	LOGMIS(szOpenServiceW, name, false);
	LogCaller();

	SC_HANDLE ret = NULL;

	gByPassPrc = TRUE;
	ret = apifOpenServiceW(hSCManager, name, access);
	gByPassPrc = FALSE;

	WCHAR    msg[1024], ttl[1024];
	_snwprintf(msg, SIZEOF(msg), APPNAMEW L" does not yet support the portablizing of %s services.", L"opened");
	_snwprintf(ttl, SIZEOF(msg), APPNAMEW L" - %s(%s)", L"OpenService", name);
	ntMessageBoxW(NULL, msg, ttl, MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szOpenServiceW);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookStartServiceA(SC_HANDLE hService, DWORD numArgs, LPCSTR* argVectors)
{
	if( gCallSyst || gByPassPrc )
		return apifStartServiceA(hService, numArgs, argVectors);

	GetCaller();
	BEGSERIALIZE(szStartServiceA, hookStartServiceA);
	LOGMIS(szStartServiceA, (LPCSTR)NULL, false);
	LogCaller();

	BOOL ret = FALSE;

//	gByPassPrc = TRUE;
//	ret = apifStartServiceA(hService, numArgs, argVectors);
//	gByPassPrc = FALSE;

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of started services.",
				APPNAMEA " - StartService",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szStartServiceA);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookStartServiceW(SC_HANDLE hService, DWORD numArgs, LPCWSTR* argVectors)
{
	if( gCallSyst || gByPassPrc )
		return apifStartServiceW(hService, numArgs, argVectors);

	GetCaller();
	BEGSERIALIZE(szStartServiceW, hookStartServiceW);
	LOGMIS(szStartServiceW, (LPCWSTR)NULL, false);
	LogCaller();

	BOOL ret = FALSE;

//	gByPassPrc = TRUE;
//	ret = apifStartServiceW(hService, numArgs, argVectors);
//	gByPassPrc = FALSE;

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of started services.",
				APPNAMEA " - StartService",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szStartServiceW);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ServiceWaitFor(SC_HANDLE hSvc, SERVICE_STATUS_PROCESS& ssp, DWORD state)
{
	DWORD bn;

	Sleep(100);

	while( QueryServiceStatusEx(hSvc, SC_STATUS_PROCESS_INFO, (BYTE*)&ssp, sizeof(SERVICE_STATUS_PROCESS), &bn) )
	{
		if( ssp.dwCurrentState != state ) break;
		Sleep(100);
	}
}

// ----------------------------------------------------------------------------
void ServiceControl(SC_HANDLE hSvc, DWORD state)
{
	SERVICE_STATUS ss;
	ControlService(hSvc, state, &ss);
}

// ----------------------------------------------------------------------------
void ServiceHook(LPCSTR svcName, bool& stop, bool& njct)
{
	SC_HANDLE hSCM     = OpenSCManagerA(NULL, NULL, SC_MANAGER_CONNECT);
	SC_HANDLE hSvc     = NULL;
	HANDLE    hProcess = NULL;

	stop = false;
	njct = false;

	if( hSCM )
	{
		LOGMIS("ServiceHook: started SCManager", NULL, true);

		hSvc = OpenServiceA(hSCM, svcName, SERVICE_QUERY_STATUS | SERVICE_START | SERVICE_STOP);

		if( hSvc )
		{
			LOGMIS("ServiceHook: opened service", NULL, true);

			DWORD                  bn;
			SERVICE_STATUS_PROCESS ssp;

			if( QueryServiceStatusEx(hSvc, SC_STATUS_PROCESS_INFO, (BYTE*)&ssp, sizeof(ssp), &bn) )
			{
				LOGMIS("ServiceHook: got service status", NULL, true);

				switch( ssp.dwCurrentState )
				{
				case SERVICE_STOPPED:
					{
						if( StartServiceA(hSvc, 0, NULL) )
						{
							LOGMIS("ServiceHook: started service", NULL, true);

							ServiceWaitFor(hSvc, ssp, SERVICE_START_PENDING);
							stop = true;
						}
					}
					break;

//				case SERVICE_PAUSED:
//					{
//						ServiceControl(hSvc, SERVICE_CONTROL_CONTINUE);
//						ServiceWaitFor(hSvc, ssp, SERVICE_CONTINUE_PENDING);
//					}
//					break;
				}

//				if( ssp.dwCurrentState == SERVICE_RUNNING )
				if( ssp.dwProcessId && (ssp.dwProcessId != GetCurrentProcessId()) )
				{
					MODULEENTRY32 me32;

					if( GetModule(ssp.dwProcessId, DLLNAMEA ".dll", me32) )
					{
						LOGMIS("ServiceHook: service is running - already has injected dlls", NULL, true);
					}
					else
					{
						LOGMIS("ServiceHook: service is running - injecting dlls", NULL, true);

						if( hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, ssp.dwProcessId) )
						{
							LOGMIS("ServiceHook: got service process handle", NULL, true);

							HANDLE hPipe = PipeInit(false);
							HANDLE hSync = NULL;

							if( hPipe )
							{
								if( InjectDLLsA(gadllPath, hProcess, 0, false) == 0 )
								{
									SetPipe(hPipe, CREATE_SUSPENDED, ssp.dwProcessId, hSync);
									njct = true;
								}

								ext::CloseHandle(hPipe);

								if( hSync )
								{
									SyncUp(hSync);
									ResumeThread(hProcess);
								}
							}
						}
					}
				}
			}
		}
	}

	if( hProcess ) ext::CloseHandle(hProcess);
	if( hSvc )     CloseServiceHandle(hSvc);
	if( hSCM )     CloseServiceHandle(hSCM);
}

// ----------------------------------------------------------------------------
void ServiceUnHook(LPCSTR svcName, bool stop, bool njct)
{
	SC_HANDLE hSCM     = OpenSCManagerA(NULL, NULL, SC_MANAGER_CONNECT);
	SC_HANDLE hSvc     = NULL;
	HANDLE    hProcess = NULL;

	if( hSCM )
	{
		LOGMIS("ServiceUnHook: started SCManager", NULL, true);

		hSvc = OpenServiceA(hSCM, svcName, SERVICE_QUERY_STATUS | SERVICE_START | SERVICE_STOP);

		if( hSvc )
		{
			LOGMIS("ServiceUnHook: opened service", NULL, true);

			DWORD                  bn;
			SERVICE_STATUS_PROCESS ssp;

			if( QueryServiceStatusEx(hSvc, SC_STATUS_PROCESS_INFO, (BYTE*)&ssp, sizeof(ssp), &bn) )
			{
				LOGMIS("ServiceUnHook: got service status", NULL, true);

//				if( ssp.dwCurrentState == SERVICE_RUNNING )
				if( ssp.dwProcessId && (ssp.dwProcessId != GetCurrentProcessId()) )
				{
					if( njct )
					{
						MODULEENTRY32 me32;

						if( GetModule(ssp.dwProcessId, DLLNAMEA ".dll", me32) )
						{
							LOGMIS("ServiceUnHook: service is running - has injected dlls", NULL, true);

							if( hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, ssp.dwProcessId) )
							{
								LOGMIS("ServiceUnHook: got service process handle", NULL, true);
								LOGMIS("ServiceUnHook: uninjecting librarys",       NULL, true);

								UnInjectDLLs(hProcess);
							}
						}
					}

					if( stop )
					{
						LOGMIS("ServiceUnHook: stopping service", NULL, true);
						ServiceControl(hSvc, SERVICE_CONTROL_STOP);
					}
				}
			}
		}
	}

	if( hProcess ) ext::CloseHandle(hProcess);
	if( hSvc )     CloseServiceHandle(hSvc);
	if( hSCM )     CloseServiceHandle(hSCM);
}*/
/*
#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT __stdcall hookMsiConfigureProductExA(LPCSTR prod, int level, INSTALLSTATE state, LPCSTR cmdLine)
{
	if( gCallSyst || gByPassPrc )
		return apifMsiConfigureProductExA(prod, level, state, cmdLine);

	GetCaller();
	BEGSERIALIZE(szMsiConfigureProductExA, hookMsiConfigureProductExA);
	LOGMIS(szMsiConfigureProductExA, prod, false);
	LOGMIS(" ", cmdLine, false);
	LogCaller();

//	LPCSTR pkgpath = pkg;
//	CHAR   newpath[MAXPATH];
//
//	if( wfs::ValidatePath(pkg, newpath, false, false) )
//	{
//		LOGMIS("***** Changing path *****", newpath, true);
//		pkgpath = newpath;
//	}

	UINT ret = ERROR_INSTALL_PACKAGE_REJECTED;
//	bool stop, njct;
//	ServiceHook("MSIServer", stop, njct);
//
//	gByPassPrc = TRUE;
//	ret = apifMsiConfigureProductExA(prod, level, state, cmdLine);
//	gByPassPrc = FALSE;
//
//	ServiceUnHook("MSIServer", stop, njct);

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of Windows Installer-based installs.",
				APPNAMEA " - MsiConfigureProductExA",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szMsiConfigureProductExA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookMsiConfigureProductExW(LPCWSTR prod, int level, INSTALLSTATE state, LPCWSTR cmdLine)
{
	if( gCallSyst || gByPassPrc )
		return apifMsiConfigureProductExW(prod, level, state, cmdLine);

	GetCaller();
	BEGSERIALIZE(szMsiConfigureProductExW, hookMsiConfigureProductExW);
	LOGMIS(szMsiConfigureProductExW, prod, false);
	LOGMIS(" ", cmdLine, false);
	LogCaller();

//	LPCWSTR pkgpath = pkg;
//	WCHAR   newpath[MAXPATH];
//
//	if( wfs::ValidatePath(pkg, newpath, false, false) )
//	{
//		LOGMIS("***** Changing path *****", newpath, true);
//		pkgpath = newpath;
//	}

	UINT ret = ERROR_INSTALL_PACKAGE_REJECTED;
//	bool stop, njct;
//	ServiceHook("MSIServer", stop, njct);
//
//	gByPassPrc = TRUE;
//	ret = apifMsiConfigureProductExW(prod, level, state, cmdLine);
//	gByPassPrc = FALSE;
//
//	ServiceUnHook("MSIServer", stop, njct);

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of Windows Installer-based installs.",
				APPNAMEA " - MsiConfigureProductExW",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szMsiConfigureProductExW);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
UINT __stdcall hookMsiInstallProductA(LPCSTR pkg, LPCSTR cmdLine)
{
	if( gCallSyst || gByPassPrc )
		return apifMsiInstallProductA(pkg, cmdLine);

	GetCaller();
	BEGSERIALIZE(szMsiInstallProductA, hookMsiInstallProductA);
	LOGMIS(szMsiInstallProductA, pkg,     false);
	LOGMIS(" ",                  cmdLine, false);
	LogCaller();

//	LPCSTR pkgpath = pkg;
//	CHAR   newpath[MAXPATH];
//
//	if( wfs::ValidatePath(pkg, newpath, false, false) )
//	{
//		LOGMIS("***** Changing path *****", newpath, true);
//		pkgpath = newpath;
//	}

	UINT ret = ERROR_INSTALL_PACKAGE_REJECTED;
//	bool stop, njct;
//	ServiceHook("MSIServer", stop, njct);
//
//	gByPassPrc = TRUE;
//	ret = apifMsiInstallProductA(pkgpath, cmdLine);
//	gByPassPrc = FALSE;
//
//	ServiceUnHook("MSIServer", stop, njct);

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of Windows Installer-based installs.",
				APPNAMEA " - MsiInstallProduct",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szMsiInstallProductA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookMsiInstallProductW(LPCWSTR pkg, LPCWSTR cmdLine)
{
	if( gCallSyst || gByPassPrc )
		return apifMsiInstallProductW(pkg, cmdLine);

	GetCaller();
	BEGSERIALIZE(szMsiInstallProductW, hookMsiInstallProductW);
	LOGMIS(szMsiInstallProductW, pkg,     false);
	LOGMIS(" ",                  cmdLine, false);
	LogCaller();

//	LPCWSTR pkgpath = pkg;
//	WCHAR   newpath[MAXPATH];
//
//	if( wfs::ValidatePath(pkg, newpath, false, false) )
//	{
//		LOGMIS("***** Changing path *****", newpath, true);
//		pkgpath = newpath;
//	}

	UINT ret = ERROR_INSTALL_PACKAGE_REJECTED;
//	bool stop, njct;
//	ServiceHook("MSIServer", stop, njct);
//
//	gByPassPrc = TRUE;
//	ret = apifMsiInstallProductW(pkgpath, cmdLine);
//	gByPassPrc = FALSE;
//
//	ServiceUnHook("MSIServer", stop, njct);

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of Windows Installer-based installs.",
				APPNAMEA " - MsiInstallProduct",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szMsiInstallProductW);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
UINT __stdcall hookMsiOpenPackageA(LPCSTR pkg, MSIHANDLE* hProduct)
{
	if( gCallSyst || gByPassPrc )
		return apifMsiOpenPackageA(pkg, hProduct);

	GetCaller();
	BEGSERIALIZE(szMsiOpenPackageA, hookMsiOpenPackageA);
	LOGMIS(szMsiOpenPackageA, pkg, false);
	LogCaller();

//	LPCSTR pkgpath = pkg;
//	CHAR   newpath[MAXPATH];
//
//	if( wfs::ValidatePath(pkg, newpath, false, false) )
//	{
//		LOGMIS("***** Changing path *****", newpath, true);
//		pkgpath = newpath;
//	}

	UINT ret = ERROR_INSTALL_PACKAGE_REJECTED;
//	bool stop, njct;
//	ServiceHook("MSIServer", stop, njct);
//
//	gByPassPrc = TRUE;
//	ret = apifMsiOpenPackageA(pkgpath, hProduct);
//	gByPassPrc = FALSE;
//
//	ServiceUnHook("MSIServer", stop, njct);

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of Windows Installer-based installs.",
				APPNAMEA " - MsiOpenPackage",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szMsiOpenPackageA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookMsiOpenPackageW(LPCWSTR pkg, MSIHANDLE* hProduct)
{
	if( gCallSyst || gByPassPrc )
		return apifMsiOpenPackageW(pkg, hProduct);

	GetCaller();
	BEGSERIALIZE(szMsiOpenPackageW, hookMsiOpenPackageW);
	LOGMIS(szMsiOpenPackageW, pkg, false);
	LogCaller();

//	LPCWSTR pkgpath = pkg;
//	WCHAR   newpath[MAXPATH];
//
//	if( wfs::ValidatePath(pkg, newpath, false, false) )
//	{
//		LOGMIS("***** Changing path *****", newpath, true);
//		pkgpath = newpath;
//	}

	UINT ret = ERROR_INSTALL_PACKAGE_REJECTED;
//	bool stop, njct;
//	ServiceHook("MSIServer", stop, njct);
//
//	gByPassPrc = TRUE;
//	ret = apifMsiOpenPackageW(pkgpath, hProduct);
//	gByPassPrc = FALSE;
//
//	ServiceUnHook("MSIServer", stop, njct);

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of Windows Installer-based installs.",
				APPNAMEA " - MsiOpenPackage",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szMsiOpenPackageW);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
INSTALLUILEVEL __stdcall hookMsiSetInternalUI(INSTALLUILEVEL UILevel, HWND* phWnd)
{
	if( gCallSyst || gByPassPrc )
		return apifMsiSetInternalUI(UILevel, phWnd);

	GetCaller();
	BEGSERIALIZE(szMsiSetInternalUI, hookMsiSetInternalUI);
	LOGMIS(szMsiSetInternalUI, (LPCSTR)NULL, false);
	LogCaller();

//	LPCWSTR pkgpath = pkg;
//	WCHAR   newpath[MAXPATH];
//
//	if( wfs::ValidatePath(pkg, newpath, false, false) )
//	{
//		LOGMIS("***** Changing path *****", newpath, true);
//		pkgpath = newpath;
//	}

	INSTALLUILEVEL ret = INSTALLUILEVEL_NOCHANGE;
//	bool stop, njct;
//	ServiceHook("MSIServer", stop, njct);
//
//	gByPassPrc = TRUE;
//	ret = apifMsiSetInternalUI(UILevel, phWnd);
//	gByPassPrc = FALSE;
//
//	ServiceUnHook("MSIServer", stop, njct);

	MessageBoxA(NULL,
				APPNAMEA " does not yet support the portablizing of Windows Installer-based installs.",
				APPNAMEA " - MsiSetInternalUI",
				MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST);
	SetLastError(ERROR_NOT_SUPPORTED);

	LOGRET(ret);
	ENDSERIALIZE(szMsiSetInternalUI);
	return ret;
}
#endif
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookCoCreateInstance(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD context, REFIID riid, LPVOID* pPV)
{
	if( gCallSyst || gByPassPrc )
		return apifCoCreateInstance(rclsid, pUnkOuter, context, riid, pPV);

	GetCaller();
	BEGSERIALIZE(szCoCreateInstance, hookCoCreateInstance);
	LOGMIS(szCoCreateInstance, (LPCSTR)NULL, false);
	LogCaller();

	bool hookRPC = (context & CLSCTX_LOCAL_SERVER) == CLSCTX_LOCAL_SERVER;
//	bool stop, njct;

#ifdef _LOGMISC
	if( hookRPC )
	{
		#pragma comment(lib, "ole32")
		LPOLESTR pStr;
		StringFromCLSID(rclsid, &pStr);
		LOGMIS("CoCreateInstance: local server context", pStr, false);
		CoTaskMemFree(pStr);
		LogCaller();
	}
#endif

//	if( hookRPC )
//		ServiceHook("RpcSs", stop, njct);

	gByPassPrc = TRUE;
	HRESULT ret = apifCoCreateInstance(rclsid, pUnkOuter, context, riid, pPV);
	gByPassPrc = FALSE;

//	if( hookRPC )
//		ServiceUnHook("RpcSs", stop, njct);

	LOGRET(ret);
	ENDSERIALIZE(szCoCreateInstance);
	return ret;
}*/

#endif // !BLDFROMAW


/*
#ifdef BLDFROMAW
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#undef  CreateNamedPipe
#undef  CreateProcess
#undef  STARTUPINFO
#undef  CreateProcessWithDLL
#undef  HookAPIs
#undef  UnHookAPIs
#undef  apifCreateProcess
#undef  hookCreateProcess

#ifdef  BLDANSI
#define CreateNamedPipe      CreateNamedPipeA
#define CreateProcess        CreateProcessA
#define STARTUPINFO          STARTUPINFOA
#define CreateProcessWithDLL CreateProcessWithDLLA
#define HookAPIs             HookAPIsA
#define UnHookAPIs           UnHookAPIsA
#define apifCreateProcess    apifCreateProcessA
#define hookCreateProcess    hookCreateProcessA
#else
#define CreateNamedPipe      CreateNamedPipeW
#define CreateProcess        CreateProcessW
#define STARTUPINFO          STARTUPINFOW
#define CreateProcessWithDLL CreateProcessWithDLLW
#define HookAPIs             HookAPIsW
#define UnHookAPIs           UnHookAPIsW
#define apifCreateProcess    apifCreateProcessW
#define hookCreateProcess    hookCreateProcessW
#endif

#ifdef BLDANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HOOKAPI(BOOL HOOKFNC(CreateProcessA)(LPCSTR  appName, LPSTR  cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR  currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi), CreateProcessA);
HOOKAPI(BOOL HOOKFNC(CreateProcessW)(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi), CreateProcessW);
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcess(LPCTSTR appName, LPTSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void HookAPIs()
{
	HOOKBEG(CreateProcess);
}

// ----------------------------------------------------------------------------
void UnHookAPIs()
{
	HOOKEND(CreateProcess);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// THIS NEEDS TO BE UPDATED FROM ABOVE!

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcess(LPCTSTR appName, LPTSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi)
{
	if( gCallSyst || gByPassPrc )
		return apifCreateProcess(appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi);

#ifdef _LOGMISC
	LogIt("CreateProcess" CPS, NULL, appName);
	LogIt("",                  NULL, cmdLine, true);
#endif

	BOOL ret = FALSE;

	DWORD  nWrit;
	TCHAR  newpath[MAXPATH];
	bool   usean = appName    && tcsnicmp(appName, s_tzExePath, tcslen(s_tzExePath)) == 0;
	bool   usecl = cmdLine    && tcsnicmp(cmdLine, s_tzExePath, tcslen(s_tzExePath)) == 0;
	bool   samee = useHandles && (usean || usecl);

//	if( usean && wfs::ValidatePath(appName, newpath, false, false) )
//		appName  = newpath;

//	if( usecl && wfs::ValidatePath(cmdLine, newpath, false, false) )
//		cmdLine  = newpath;

	HANDLE hPipe = samee ? NULL : CreateNamedPipe(PIPENAME, PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 4, PIPESIZE, PIPESIZE, 250, NULL);

	if(    samee )           LogIt("Not creating pipe since starting same exe", NULL, NULL, true);
	if(    hPipe && !samee ) LogIt("Successfully created the pipe", NULL, NULL, true);
	if(   !hPipe && !samee ) LogIt("Failed to create the pipe", NULL, NULL, true);

	if( samee || (!samee && hPipe) )
	{
		gByPassPrc = TRUE;
		ret = CreateProcessWithDLL(appName, cmdLine, proc_sa, thrd_sa, useHandles,
								   flags, env, currDir, si, pi, s_tzDllPath,
								   apifCreateProcess);
		gByPassPrc = FALSE;

		if( ret )
		{
			LogIt("Successfully started the process", NULL, NULL, true);

			bool okay = ConnectNamedPipe(hPipe, NULL) ? true : (GetLastError() == ERROR_PIPE_CONNECTED);

			if( okay )
			{
				LogIt("Successful connection was made to the pipe", NULL, NULL, true);

				DWORD nRead;
				CHAR  pipemsg[PIPESIZE];
				bool  suspended = (flags & CREATE_SUSPENDED) == CREATE_SUSPENDED;

				ReadFile(hPipe, pipemsg, PIPESIZE, &nRead, NULL);
				SetPipe((pipeData*)pipemsg, suspended);

				bool okay = WriteFile(hPipe, pipemsg, PIPESIZE, &nWrit, NULL) == TRUE;

				if(  okay ) LogIt("Successfully wrote to the pipe", NULL, NULL, true);
				if( !okay ) LogIt("Failed to write to the pipe", NULL, NULL, true);

				FlushFileBuffers(hPipe);
				DisconnectNamedPipe(hPipe);
			}
			else
				LogIt("Failed to get a connection to the pipe", NULL, NULL, true);
		}
		else
			LogIt("Failed to start the process", NULL, NULL, true);

		ext::CloseHandle(hPipe);
	}

	LogRet(ret);
	return ret;
}
#endif // BLDFROMAW
*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef USELOCK
void CreateProcessInit(LPCSTR appName, LPCSTR cmdLine, LPCSTR currDir, BOOL useHandles, astring& newLine, LPSTR newName, LPSTR newDir, bool& redirCall)
#else
void CreateProcessInit(LPCSTR appName, LPCSTR cmdLine, LPCSTR currDir, BOOL useHandles, astring& newLine, LPSTR newName, LPSTR newDir)
#endif
{
	newLine =       cmdLine ? cmdLine : "";
	strcpy(newName, appName ? appName : "");
	strcpy(newDir,  currDir ? currDir : "");

#ifdef WFSPLUGIN
	if( appName && wfs::ValidatePath(appName, newName, false, false) )
	{
		appName =  newName;
		LOGMIS("***** CreateProcessInit: new app name:", appName, true);
		CALLREDIRD();
	}

	if( cmdLine )
	{
		newLine =  ValCmdLine(cmdLine);
		cmdLine =  (LPSTR)newLine.c_str();
		LOGMIS("***** CreateProcessInit: new command line:", cmdLine, true);
		CALLREDIRD();
	}

	if( currDir && wfs::ValidatePath(currDir, newDir, false, false) )
	{
		currDir =  newDir;
		LOGMIS("***** CreateProcessInit: new current dir:", currDir, true);
		CALLREDIRD();
	}
#endif
}

// ----------------------------------------------------------------------------
#ifdef USELOCK
void CreateProcessInit(LPCWSTR appName, LPCWSTR cmdLine, LPCWSTR currDir, BOOL useHandles, wstring& newLine, LPWSTR newName, LPWSTR newDir, bool& redirCall)
#else
void CreateProcessInit(LPCWSTR appName, LPCWSTR cmdLine, LPCWSTR currDir, BOOL useHandles, wstring& newLine, LPWSTR newName, LPWSTR newDir)
#endif
{
	newLine =       cmdLine ? cmdLine : L"";
	wcscpy(newName, appName ? appName : L"");
	wcscpy(newDir,  currDir ? currDir : L"");

#ifdef WFSPLUGIN
	if( appName && wfs::ValidatePath(appName, newName, false, false) )
	{
		appName =  newName;
		LOGMIS("***** CreateProcessInit: new app name:", appName, true);
		CALLREDIRD();
	}

	if( cmdLine )
	{
		newLine =  ValCmdLine(cmdLine);
		cmdLine =  (LPWSTR)newLine.c_str();
		LOGMIS("***** CreateProcessInit: new command line:", cmdLine, true);
		CALLREDIRD();
	}

	if( currDir && wfs::ValidatePath(currDir, newDir, false, false) )
	{
		currDir =  newDir;
		LOGMIS("***** CreateProcessInit: new current dir:", currDir, true);
		CALLREDIRD();
	}
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool InjectApp(LPCSTR app)
{
	CHAR       exe[MAXPATH],         ext[MAXPATH];
	_splitpath(app, NULL, NULL, exe, ext);
	strcat    (exe, ext);
	_strlwr   (exe);

/*	bool bypass = gAppExcludes.size() == 1 && gAppExcludes[0] == "*";

	if( !bypass )
	{
		if( std::find(gAppExcludes.begin(), gAppExcludes.end(), exe) != gAppExcludes.end() )
			bypass = true;
	}

	if( bypass )
	{
		if( std::find(gAppIncludes.begin(), gAppIncludes.end(), exe) != gAppIncludes.end() )
			bypass = false;
	}*/

	bool bypass = ByPass(gAppExcludesA, gAppIncludesA, exe, false);

#ifdef _LOGBUILD
	{
		CHAR    msg[MAXPATH*2];
		_snprintf(msg, SIZEOF(msg), "** %s injected=%s", app, !bypass ? "yes" : "no");
		LogIt  (msg, (HKEY)NULL, (LPCSTR)NULL, true);
	}
#endif

	return !bypass;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ValidExe(LPCSTR func, LPCSTR appName, LPCSTR cmdLine, bool& ignore)
{
	LOGMIS("ValidExe: appName", appName, false);
	LOGMIS("          cmdLine", cmdLine, false);

	ByPassWFSBeg();

	bool    ret = false;
	astring exe = appName && *appName ? appName : GetCmdLineApp(cmdLine);

#ifdef DISCOVER
	if( gPipeData.discovery )
		dsc::LogUse(0, exe.c_str(), func, 2, 0, false, 0, NULL, NULL, 0, true);
#endif

	LOGMIS("ValidExe: exe    ", exe.c_str(), false);

	bool    fnd = PathExists  (exe.c_str());
	ret         = IsExecutable(exe.c_str());
	ret         = ret || !fnd;

	ByPassWFSEnd();

	ignore      = !InjectApp  (exe.c_str());

#ifdef DISCOVER
	if( gPipeData.discovery && !ignore )
		dsc::LogUse(0, exe.c_str(), func, 2, 0, true,  0, NULL, NULL, 0, true);
#endif

	return  ret;
}

// ----------------------------------------------------------------------------
bool ValidExe(LPCSTR func, LPCWSTR appName, LPCWSTR cmdLine, bool& ignore)
{
	LOGMIS("ValidExe: appName", appName, false);
	LOGMIS("          cmdLine", cmdLine, false);

	ByPassWFSBeg();

	bool    ret = false;
	wstring exe = appName && *appName ? appName : GetCmdLineApp(cmdLine);

#ifdef DISCOVER
	if( gPipeData.discovery )
		dsc::LogUse(0, exe.c_str(), func, 2, 0, false, 0, NULL, NULL, 0, true);
#endif

	LOGMIS("ValidExe: exe    ", exe.c_str(), false);

	bool    fnd = PathExists  (exe.c_str());
	ret         = IsExecutable(exe.c_str());
	ret         = ret || !fnd;

	ByPassWFSEnd();

	ignore      = !InjectApp  (WCharToChar(exe).c_str());

#ifdef DISCOVER
	if( gPipeData.discovery && !ignore )
		dsc::LogUse(0, exe.c_str(), func, 2, 0, true,  0, NULL, NULL, 0, true);
#endif

	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring GetCmdLineApp(LPCSTR cmdLine)
{
	astring cmdPath = cmdLine;
	bool    quoted  = cmdPath[0] == '"';
	CHAR    delim   = quoted ? '"' : ' ';
	size_t  beg     = quoted ? 1   : 0;
	size_t  end     = cmdPath.find(delim, beg+1);

	if( end == astring::npos ) end = cmdPath.size() - 1;

#ifdef _LOGMISC
	{
		CHAR    msg[1024];
		_snprintf(msg, SIZEOF(msg), "beg=%d, end=%d, cmdPath=%s", beg, end, cmdPath.c_str());
		LOGMIS("GetCmdLineApp", msg, false);
	}
#endif

	return  cmdPath.substr(beg, end-beg);
}

// ----------------------------------------------------------------------------
wstring GetCmdLineApp(LPCWSTR cmdLine)
{
	wstring cmdPath = cmdLine;
	bool    quoted  = cmdPath[0] == L'"';
	WCHAR   delim   = quoted ? L'"' : L' ';
	size_t  beg     = quoted ? 1    : 0;
	size_t  end     = cmdPath.find(delim, beg+1);

	if( end == astring::npos ) end = cmdPath.size() - 1;

#ifdef _LOGMISC
	{
		WCHAR    msg[1024];
		_snwprintf(msg, SIZEOF(msg), L"beg=%d, end=%d, cmdPath=%s", beg, end, cmdPath.c_str());
		LOGMIS("GetCmdLineApp", msg, false);
	}
#endif

	return  cmdPath.substr(beg, end-beg);
}

#ifdef WFSPLUGIN
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring ValCmdLine(LPCSTR cmdLine)
{
	astring ret = cmdLine;

	CHAR    newPath[MAXPATH];
	astring appPath,  options;
	astring cmdPath = cmdLine;
	bool    quoted  = cmdPath[0] == '"';
	CHAR    delim   = quoted ? '"' : ' ';
	size_t  beg     = quoted ? 1   : 0;
	size_t  end     = cmdPath.find(delim, beg+1);

	if( end == astring::npos ) end = cmdPath.size() - 1;

	appPath = cmdPath.substr(beg, end-beg);

	if( end < cmdPath.size() )
		options = cmdPath.substr(end+1);

	if( wfs::ValidatePath(appPath.c_str(), newPath, false, false) )
	{
		ret = astring("\"") + newPath + "\" " + options;
	}

	return  ret;
}

// ----------------------------------------------------------------------------
wstring ValCmdLine(LPCWSTR cmdLine)
{
	wstring ret = cmdLine;

	WCHAR   newPath[MAXPATH];
	wstring appPath,  options;
	wstring cmdPath = cmdLine;
	bool    quoted  = cmdPath[0] == L'"';
	WCHAR   delim   = quoted ? L'"' : L' ';
	size_t  beg     = quoted ? 1    : 0;
	size_t  end     = cmdPath.find(delim, beg+1);

	if( end == astring::npos ) end = cmdPath.size() - 1;

	appPath = cmdPath.substr(beg, end-beg);

	if( end < cmdPath.size() )
		options = cmdPath.substr(end+1);

	if( wfs::ValidatePath(appPath.c_str(), newPath, false, false) )
	{
		ret = wstring(L"\"") + newPath + L"\" " + options;
	}

	return ret;
}
#endif // WFSPLUGIN

} // namespace prc

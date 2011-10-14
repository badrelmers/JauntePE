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
#include "app.h"
#include "system.h"
#include "sstring.h"
#include "apiHooks.h"

#if _JPEBUILD == 0x00060000
#undef  _INJECTAPP
//#define _INJECTAPP
//HANDLE ElevatedAccessOn (bool& aon);
#else
#define _INJECTAPP
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HINSTANCE app::ghInstance;
bool      app::gOnXPPlus = false;
tstrings  app::apps;
tstrings  app::cmds;
tstrings  app::prms;
tstrings  app::dlls;
handles   app::procs;
tstring   app::errPath;
tstring   app::errAddl;
//bool      app::sysWide;

#ifdef _TIMELAUNCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD app::gGetOptTime   = 0;
DWORD app::gLaunchTime   = 0;
DWORD app::gLaunchedTime = 0;
DWORD app::gPipedTime    = 0;

DWORD app::TimeFuncTime()
{
	LARGE_INTEGER pf, pc;
	QueryPerformanceFrequency(&pf);
	QueryPerformanceCounter  (&pc);
	return (DWORD)(pc.QuadPart*1000/pf.QuadPart);
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
runOpts::runOpts()
{
	noPlugins   = false;
	injector    = 0;
	discover    = 0;
//	useMisc     = true;
//	useMSI      = true;
	useMisc     = false;
	useMSI      = false;
	useReg      = settings::gUseReg;
	useFS       = settings::gUseFS;
	appReg      = settings::gAppReg;
	appFS       = settings::gAppFS;
	memReg      = settings::gMemReg;
	filReg      = settings::gFilReg;
	useIcon     = settings::gUseIcon;
	modFrame    = settings::gModFrame;
	flashDisc   = settings::gFlashDisc;
	iconDisc    = settings::gIconDisc;
	runScr      = settings::gRunScr;
	exeDir      = settings::gExeDir;
	innerCol    = settings::gInnerCol;
	outerCol    = settings::gOuterCol;
	logRun      = 0;
	pipeOnly    = false;
	injectOnly  = 0;
	regMerge    = false;
	regIgnDel   = false;
	excAppDir   = false;
	wfsMerge    = false;
	stopMRU     = false;
	fakeDrvs    = false;
	runMonitor  = 0;
	runPriority = 0;
	runType     = 0;
	iniPath     = _T("");
	regPath     = settings::gRegPath;
	wfsPath     = settings::gWFSPath;
	jpePath     = settings::gJPEPath;
	dllPaths    = settings::gDLLPaths;
	jobini      = _T("");

#ifndef LAUNCHPAD
	STARTUPINFO     si = { sizeof(si), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	GetStartupInfo(&si);

	if( (si.dwFlags & STARTF_USESHOWWINDOW) == STARTF_USESHOWWINDOW )
	{
		switch( si.wShowWindow )
		{
		case SW_RESTORE:
		case SW_SHOW:
		case SW_SHOWDEFAULT:
		case SW_SHOWNA:
		case SW_SHOWNOACTIVATE:
		case SW_SHOWNORMAL:    runType = 0; break;
		case SW_HIDE:          runType = 1; break;
		case SW_FORCEMINIMIZE:
		case SW_SHOWMINIMIZED:
		case SW_SHOWMINNOACTIVE:
		case SW_MINIMIZE:      runType = 2; break;
		case SW_MAXIMIZE:      runType = 3; break;
		}
	}
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool app::Init(HINSTANCE hInstance)
{
	ghInstance = hInstance;
	gOnXPPlus  = system::IsOSXPPlus();

//#if PIPEVERS < PIPEVERS3
#if PIPEVERS < PIPEVERS3 || _JPEBUILD == 0x00060000
	if( !system::IsOS2KPlus() )
	{
		tstring msg = _T("This version of ") APPNAME _T(" is only usable on Windows 2000 or newer.");
#else
	if( system::OSVersion() == osWin95 || system::OSVersion() == osWinNT )
	{
		tstring msg = _T("This version of ") APPNAME _T(" has not been tested on Windows 95 or NT.");
#endif

		#ifdef MINBUILD
		#else
		msg = settings::GetMsg(msg);
		#endif

		system::MsgBox(true, msg, NULL, MB_OK);
		return false;
	}

#ifdef MINBUILD
#else
	typedef BOOL (__stdcall *tdIsWow64Process)(HANDLE hProcess, PBOOL Wow64Process);
	tdIsWow64Process pIsWow64Process = (tdIsWow64Process)GetProcAddress(GetModuleHandle(_T("kernel32.dll")), "IsWow64Process");
	BOOL             isWow64 = FALSE;

	if( pIsWow64Process && pIsWow64Process(GetCurrentProcess(), &isWow64) && isWow64 )
	{
		system::MsgBox(false, _T("64-bit Windows versions are not supported."));
		return false;
	}
#endif

//	sysWide = false;

	return true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void app::ErrorMsg(int ret, HWND hWnd)
{
	bool    err = true;
	tstring msg;

/*	switch( ret )
	{
	case 0:                                                                            break;
	case 1:  msg = _T("The file is not a valid 32-bit Windows executable.");           break;
	case 2:  msg = _T("Unable to locate a required plugin dll.");                      break;
	case 3:  msg = _T("Failed to start the application.");                             break;
	case 4:  msg = _T("Failed to read the executable.");                               break;
	case 5:  msg = _T("Failed to inject a required plugin dll.");                      break;
	case 6:  msg = _T("Unable to locate ") + apiHooks::GetHookLib() + _T(".");         break;
	case 7:  msg = _T("Failed to inject ") + apiHooks::GetHookLib() + _T(".");         break;
	case 93: msg = _T("Logged-on user does not have the necessary access\n")
				   _T("permissions to inject the plugin(s) into the running apps.");   err = false; break;
	case 94: msg = _T("Failed to inject the plugin(s) into any running apps.");        break;
	case 95: msg = _T("Successfully uninjected the plugin(s) from the running apps."); err = false; break;
	case 96: msg = _T("Successfully injected the plugin(s) into the running apps.");   err = false; break;
	case 97: msg = _T("Failed to get a connection to the pipe.\n\nThis most likely means that the jauntePE runtime dll was not successfully injected into the launched application, which means that the application is/was not portablized.");                      break;
	case 98: msg = _T("Failed to create pipe to process.");                            break;
	case 99: msg = _T("The executable file is not available.");                        break;
	default: msg = _T("Unknown error.");                                               break;
	}*/

	struct errMsg
	{
		int     nbr;
		bool    err;
		bool    fmt;
		LPCTSTR msg;
	};

	errMsg msgs[] =
	{
#if   defined(_WIN64)
		1,  true,  false, _T("The file is not a valid 32-bit or 64-bit Windows executable."),
#elif defined(_WIN32)
		1,  true,  false, _T("The file is not a valid 32-bit Windows executable."),
#else
		1,  true,  false, _T("The file is not a valid executable."),
#endif
		2,  true,  false, _T("Unable to locate a required plugin dll."),
		3,  true,  false, _T("Failed to start the application."),
		4,  true,  false, _T("Failed to read the executable."),
		5,  true,  false, _T("Failed to apply a required plugin dll."),
		6,  true,  true,  _T("Unable to locate a valid %s runtime."),
		7,  true,  true,  _T("Failed to apply the %s runtime."),
		93, false, false, _T("Logged-on user does not have the necessary access\n")
						  _T("permissions to apply the plugin(s) into the running apps."),
		94, true,  false, _T("Failed to apply the plugin(s) into any running apps."),
		95, false, false, _T("Successfully unapplied the plugin(s) from the running apps."),
		96, false, false, _T("Successfully applied the plugin(s) into the running apps."),
		97, true,  false, _T("Failed to get a connection to the jauntePE runtime data pipe.\n\n")
						  _T("This most likely means that the jauntePE runtime was\n")
						  _T("not successfully applied to the launched application,\n")
						  _T("which means that the application is/was not portablized."),
		98, true,  false, _T("Failed to create the runtime data pipe to the process."),
		99, true,  false, _T("The executable file is not available.")
	};

	if( ret )
	{
		for( size_t m = 0; m < SIZEOF(msgs); m++ )
		{
			if( msgs[m].nbr == ret )
			{
				if( msgs[m].fmt )
					msg = sstring::sprintf(msgs[m].msg, apiHooks::GetHookLib().c_str());
				else
					msg = msgs[m].msg;

				err = msgs[m].err;
				break;
			}
		}

		if( msg.size() == 0 )
			msg = _T("Unknown error.");
	}

	if( msg.size() )
	{
		tstring msgstr = msg;

		#ifdef MINBUILD
		#else
		msgstr         = settings::GetMsg(msgstr);
		#endif

		if( errPath.size() )
		{
			size_t  fnd = tstring::npos;
			while( (fnd = sstring::Find(errPath, _T("\\\\"))) != tstring::npos )
				errPath.replace(fnd, 2, _T("\\"));

			msgstr += _T(" Its expected location is:\n\n") + errPath;
		}
		if( errAddl.size() )
			msgstr += _T("\n\n") + errAddl;

		system::MsgBox(err, msgstr, NULL, MB_OK, hWnd);

		errPath = _T("");
	}
}

// ----------------------------------------------------------------------------
tstring GetIniRelPath(ctstring& apth, ctstring& ipth, LPCTSTR fileExt)
{
	LPTSTR  file;
	TCHAR   cur[MAX_PATH], fpth[MAX_PATH], drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];
	tstring rpth = apth;

	GetCurrentDirectory(SIZEOF(cur), cur);
	SetCurrentDirectory(settings::IniDir().c_str());

	if( ipth.size() )
	{
		if( ( fileExt && system::PathIsToFile(ipth)) ||
			(!fileExt && system::PathIsToDir (ipth)) )
			rpth = ipth;
		else
			SetCurrentDirectory(ipth.c_str());
	}

	GetFullPathName(rpth.c_str(), SIZEOF(fpth), fpth, &file);

	_tsplitpath(fpth, drv, dir, fnm, ext);

	LPCTSTR       fext  = rpth == ipth ? ext : fileExt;
	tstring       epth  = tstring(drv) + dir;
	if( fileExt ) epth += tstring(fnm) + fext;

	SetCurrentDirectory(cur);

	return epth;
}

// ----------------------------------------------------------------------------
bool app::LaunchExes(HWND hWnd, const runOpts& ro, void (*ProcessOK)(DWORD pid))
{
	int ret = 0;
	procs.clear();

//	bool   aon    = false;
//	HANDLE hToken = ElevatedAccessOn(aon);

//	if( !hToken )
//		MessageBox(hWnd, _T("Couldn't elevate access."), _T("JPEPortable"), MB_OK);

	for( size_t a = 0; a < apps.size(); a++ )
	{
		ctstring& appPath = apps[a];
		ctstring& command = cmds[a];
		ctstring& parames = prms[a];
		bool      noPlugs = ro.noPlugins || !dlls.size();
		bool      noPipe  = noPlugs      || (_tcsstr(dlls[0].c_str(), DLLFILE) == NULL);

		if( !ro.injectOnly && !system::PathExists(appPath) )
		{
			errPath = appPath;
			ret = 99;
		}
		else if( !ro.injectOnly && !system::PathIsExecutable(appPath) )
		{
			ret = 1;
		}
		else
		{
			STARTUPINFO         si;
			PROCESS_INFORMATION pi;
			tstring             cmdLine = _T("\0\0");

			ZeroMemory(&si, sizeof(si));
			ZeroMemory(&pi, sizeof(pi));
			si.cb = sizeof(si);

			tstring ext;
			tstring exeDir = system::PathDir(appPath, NULL, &ext);

			cmdLine = _T("\"") + appPath + _T("\"");

			if( ro.runScr )
			{
				TCHAR   extl[_MAX_EXT];
				lstrcpy(extl, ext.c_str());
				_tcslwr(extl);

				// my stupid requirement until I can figure out a better way to tell
				// an exe apart from a scr -
				//   the executable's file extension must have "scr" in it somewhere
				//   in order to be considered a screen saver executable

				if( _tcsstr(extl, _T("scr")) ) cmdLine += _T(" -s");
			}

			if( command.size() ) cmdLine += _T(" ") + command;
			if( parames.size() ) cmdLine += _T(" ") + parames;

			SetLastError(0);

			pipeData pd;

			if( noPipe == false )
			{
				tstring regrpth = ro.appReg ? appPath : APPFILE;
				tstring wfsrpth = ro.appFS  ? appPath : APPFILE;
				tstring regIni  = GetIniRelPath(regrpth, ro.iniPath, _T("_jauntePE.ini"));
				tstring regDat  = GetIniRelPath(regrpth, ro.regPath, _T("_registry.reg"));
				tstring wfsIni  = GetIniRelPath(wfsrpth, ro.iniPath, _T("_jauntePE.ini"));
				tstring wfsDat  = GetIniRelPath(wfsrpth, ro.wfsPath, NULL);

//				MessageBox(0, regrpth.c_str(),    _T("ro.regRpth"), MB_OK);
//				MessageBox(0, ro.regPath.c_str(), _T("ro.regPath"), MB_OK);
//				MessageBox(0, regDat.c_str(),     _T("regDat"),     MB_OK);

//				MessageBox(0, wfsrpth.c_str(),    _T("ro.wfsRpth"), MB_OK);
//				MessageBox(0, ro.wfsPath.c_str(), _T("ro.wfsPath"), MB_OK);
//				MessageBox(0, wfsDat.c_str(),     _T("wfsDat"),     MB_OK);

				#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
				pipeDrives fakes;
				#endif

				SetPipe(pd,          regIni,       regDat,       wfsIni,      wfsDat,
						ro.useMisc,  ro.useMSI,    ro.useReg,    ro.useFS,    ro.memReg,
						ro.filReg,   ro.discover,  ro.useIcon,   ro.modFrame, ro.flashDisc,
						ro.iconDisc
#if PIPEVERS >  PIPEVERS2
					   ,ro.logRun,   ro.pipeOnly
#endif
#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
					   ,ro.innerCol, ro.outerCol
					   ,ro.regMerge, ro.regIgnDel, ro.excAppDir, ro.wfsMerge, ro.stopMRU, ro.fakeDrvs, fakes
#if PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
					   ,ro.jobini
#endif
#endif
					   );
			}

			if( ro.injectOnly )
			{
				pd.launchApp = false;
#ifdef _INJECTAPP
				ret = InjectApp(appPath.c_str(), dlls, pd, ro.injector);
#endif
			}
			else
			{
				pd.launchApp = true;
				DWORD flags  = CREATE_DEFAULT_ERROR_MODE;

				switch( ro.runPriority )
				{
				case 0: flags |= NORMAL_PRIORITY_CLASS;    break;
				case 1: flags |= IDLE_PRIORITY_CLASS;      break;
				case 2: flags |= HIGH_PRIORITY_CLASS;      break;
				case 3: flags |= REALTIME_PRIORITY_CLASS;  break;
				}

				if( ro.runType ) si.dwFlags = STARTF_USESHOWWINDOW;

				switch( ro.runType )
				{
				case 0: si.wShowWindow = SW_SHOWNORMAL;    break;
				case 1: si.wShowWindow = SW_HIDE;          break;
				case 2: si.wShowWindow = SW_MINIMIZE;      break;
				case 3: si.wShowWindow = SW_SHOWMAXIMIZED; break;
				}

/*				int ans =  IDNO;
				if( cmdLine.size() )
					ans =  MessageBox(NULL,  cmdLine.c_str(),    _T("app::LaunchExes"), MB_YESNO);
				else
					ans =  MessageBox(NULL, _T("Empty cmdLine"), _T("app::LaunchExes"), MB_YESNO);
				if( ans == IDNO ) return false;*/

				if( (ret = apiHooks::CreateProcessWithDLL(appPath.c_str(),
								cmdLine.c_str(), NULL, NULL, FALSE, flags, NULL,
								ro.exeDir ? exeDir.c_str() : NULL, &si, &pi,
								NULL, noPlugs, dlls, ro.dllPaths, ro.injector)) )
				{
					ret += 2; // create process or dll injection error
				}
				else
				{
					if( ProcessOK )
						ProcessOK(pi.dwProcessId);

//					if( pi.hThread )
//						ResumeThread(pi.hThread);

					if( noPipe )
					{
						if( noPlugs == false && pi.hThread )
							ResumeThread(pi.hThread);
					}
					else
//					if( noPipe == false )
					{
#ifdef _TIMELAUNCH
						DWORD  bTime = TimeFuncTime();
#endif
						HANDLE hData = NULL;
						HANDLE hPipe = SetPipe(pd, pi.dwProcessId, hData);

						if( pi.hThread )
							ResumeThread(pi.hThread);

						if( hPipe )
						{
							if( (ret = SndPipe(pd, pi.hProcess, hPipe, hData)) == 0 )
								procs.push_back(pi.hProcess);
						}
						else
							ret = 98; // create pipe error

						if( hData )
							CloseHandle(hData);

						if( hPipe )
							CloseHandle(hPipe);
#ifdef _TIMELAUNCH
						gPipedTime = TimeFuncTime() - bTime;
#endif
					}
				}

				if( pi.hThread )
					CloseHandle(pi.hThread);

				if( pi.hProcess && ret && !ro.runMonitor )
					CloseHandle(pi.hProcess);
			}
		}

		if( (ro.injectOnly <= 1) || (ro.injectOnly >= 2 && ret != 95 && ret != 96) )
		{
			ErrorMsg(ret, hWnd);
		}
	}

	return (!ro.injectOnly && ret == 0) || (ro.injectOnly && (ret == 95 || ret == 96));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void app::SetPipe(pipeData& pd,
				  ctstring& regIni,    ctstring& regDat,    ctstring&   wfsIni, ctstring& wfsDat,
				  bool      useMisc,   bool      useMSI,    bool        useReg,
				  bool      useFS,     BYTE      memReg,    bool        filReg,
				  BYTE      discover,  bool      useIcon,   bool        modFrame,
				  bool      flashDisc, bool      iconDisc
#if PIPEVERS >  PIPEVERS2
				 ,BYTE      logRun,    bool      justPipe
#endif
#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
				 ,COLORREF  innerCol,  COLORREF  outerCol
				 ,bool      regMerge,  bool      regIgnDel, bool        excAppDir,
				  bool      wfsMerge,
				  bool      stopMRU,   bool      drvFakes,  pipeDrives& drives
#if PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
				 ,ctstring& jobini
#endif
#endif
				 )
{
	pd.version    = PIPEVERS;
	pd.redirMisc  = useMisc;
	pd.redirMSI   = useMSI; // redirect funcs for the MS installer service
	pd.redirReg   = useReg;
	pd.redirWFS   = useFS;
	pd.memReg     = memReg;
	pd.filReg     = filReg;
	pd.discovery  = discover;
	pd.drawIcon   = useIcon;
	pd.drawFrame  = modFrame;
	pd.flashDisc  = flashDisc;
	pd.iconDisc   = iconDisc;
	pd.suspended  = false;   // suspend thread flag - always launch w/o suspend
#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
	pd.frameInner = innerCol;
	pd.frameOuter = outerCol;
#else
	pd.frameInner = settings::gInnerCol;
	pd.frameOuter = settings::gOuterCol;
#endif

#if PIPEVERS == PIPEVERS1 || PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4
	#ifdef _UNICODE
	strcpy(pd.regIni, system::WCharToChar(regIni).c_str());
	strcpy(pd.regDat, system::WCharToChar(regDat).c_str());
	strcpy(pd.wfsIni, system::WCharToChar(wfsIni).c_str());
	strcpy(pd.wfsDat, system::WCharToChar(wfsDat).c_str());
	#else
	strcpy(pd.regIni, regIni.c_str());
	strcpy(pd.regDat, regDat.c_str());
	strcpy(pd.wfsIni, wfsIni.c_str());
	strcpy(pd.wfsDat, wfsDat.c_str());
	#endif
#endif

#if PIPEVERS == PIPEVERS5
	#ifdef _UNICODE
	wcscpy(pd.regIni, regIni.c_str());
	wcscpy(pd.regDat, regDat.c_str());
	wcscpy(pd.wfsIni, wfsIni.c_str());
	wcscpy(pd.wfsDat, wfsDat.c_str());
	#else
	wcscpy(pd.regIni, system::CharToWChar(regIni).c_str());
	wcscpy(pd.regDat, system::CharToWChar(regDat).c_str());
	wcscpy(pd.wfsIni, system::CharToWChar(wfsIni).c_str());
	wcscpy(pd.wfsDat, system::CharToWChar(wfsDat).c_str());
	#endif
#endif

#if PIPEVERS == PIPEVERS2
	pd.regIni = 0;
	pd.regDat = pd.regIni + regIni.size() + 1;
	pd.wfsIni = pd.regDat + regDat.size() + 1;
	pd.wfsDat = pd.wfsIni + wfsIni.size() + 1;
	pd.pthEnd = pd.wfsDat + wfsDat.size() + 1;

	#ifdef _UNICODE
	strcpy(pd.paths+pd.regIni, system::WCharToChar(regIni).c_str());
	strcpy(pd.paths+pd.regDat, system::WCharToChar(regDat).c_str());
	strcpy(pd.paths+pd.wfsIni, system::WCharToChar(wfsIni).c_str());
	strcpy(pd.paths+pd.wfsDat, system::WCharToChar(wfsDat).c_str());
	#else
	strcpy(pd.paths+pd.regIni, regIni.c_str());
	strcpy(pd.paths+pd.regDat, regDat.c_str());
	strcpy(pd.paths+pd.wfsIni, wfsIni.c_str());
	strcpy(pd.paths+pd.wfsDat, wfsDat.c_str());
	#endif
#endif

#if PIPEVERS >  PIPEVERS2
	pd.logRunInfo  = logRun;
	pd.launchApp   = false;
	pd.justPipeDat = justPipe;
#endif
#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
	pd.regMerge    = regMerge;
	pd.regIgnDel   = regIgnDel;
	pd.excAppDir   = excAppDir;
	pd.wfsMerge    = wfsMerge;
	pd.stopMRU     = stopMRU;
	pd.drvFakes    = drvFakes;
	pd.drvCount    = min(4, drives.size());

	#ifdef _UNICODE
	strcpy(pd.drvBase, system::WCharToChar(L"").c_str());
	#else
	strcpy(pd.drvBase, "");
	#endif

	for( int d = 0; d < pd.drvCount; d++ )
	{
		pd.drvList[d].letter   = drives[d].letter;
		pd.drvList[d].type     = drives[d].type;
		pd.drvList[d].crypt    = drives[d].crypt;
		pd.drvList[d].serialno = drives[d].serialno;

		#ifdef _UNICODE
		strcpy(pd.drvList[d].volume,   system::WCharToChar(L"").c_str());
		strcpy(pd.drvList[d].password, system::WCharToChar(L"").c_str());
		#else
		strcpy(pd.drvList[d].volume,   "");
		strcpy(pd.drvList[d].password, "");
		#endif
	}
#endif
#if PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
	FILETIME ct;
	typedef  BOOL (__stdcall *tdGetProcessTimes)(HANDLE hProcess, LPFILETIME createTime, LPFILETIME exitTime, LPFILETIME kernelTime, LPFILETIME userTime);

	tdGetProcessTimes pGetProcessTimes = (tdGetProcessTimes)GetProcAddress(GetModuleHandle(_T("kernel32.dll")), "GetProcessTimes");

	if( pGetProcessTimes )
	{
		FILETIME et, kt, ut;
		pGetProcessTimes(GetCurrentProcess(), &ct, &et, &kt, &ut);
	}
	else
	{
		GetSystemTimeAsFileTime(&ct);
	}

	pd.stopBin = false;
//	pd.jobPID  = GetCurrentProcessId();
	pd.jobPID  = ct.dwLowDateTime;

#if PIPEVERS == PIPEVERS4
	#ifdef _UNICODE
	strcpy(pd.jobIni, system::WCharToChar(jobini).c_str());
	#else
	strcpy(pd.jobIni, jobini.c_str());
	#endif
#else
	#ifdef _UNICODE
	wcscpy(pd.jobIni, jobini.c_str());
	#else
	wcscpy(pd.jobIni, system::CharToWChar(jobini).c_str());
	#endif
#endif
#if PIPEVERS == PIPEVERS5
	GetModuleFileNameW(NULL, pd.launch, MAX_PATH);
#endif
#endif
}

#if PIPEVERS < PIPEVERS3
// ----------------------------------------------------------------------------
HANDLE app::SetPipe(const pipeData& pd, DWORD pid, HANDLE& hData)
{
	HANDLE hPipe = CreateNamedPipe(PIPENAME, PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 4, PIPESIZE, PIPESIZE, 250, NULL);
	hPipe        = hPipe == INVALID_HANDLE_VALUE ? NULL : hPipe;
	return hPipe;
}

// ----------------------------------------------------------------------------
int app::SndPipe(const pipeData& pd, HANDLE hProc, HANDLE hPipe, HANDLE& hData)
{
	int  ret  = 0;
	bool okay = ConnectNamedPipe(hPipe, NULL) ? true : (GetLastError() == ERROR_PIPE_CONNECTED);

	if( okay )
	{
		DWORD nRead,  nWrit;
		CHAR  pipemsg[PIPESIZE];

		ReadFile(hPipe, pipemsg, PIPESIZE, &nRead, NULL);

		bool okay = WriteFile(hPipe, (LPCVOID)&pd, PIPESIZE, &nWrit, NULL) == TRUE;

		#ifdef LOGMISC
		if(  okay ) LogItA("Successfully wrote to the pipe", NULL, NULL, true);
		if( !okay ) LogItA("Failed to write to the pipe",    NULL, NULL, true);
		#endif

		FlushFileBuffers(hPipe);
		DisconnectNamedPipe(hPipe);

		if( !okay )
			ret = 97;
	}
	else
		ret = 97;

	return ret;
}

#else // PIPEVERS >= PIPEVERS3

// ----------------------------------------------------------------------------
HANDLE app::SetPipe(const pipeData& pd, DWORD pid, HANDLE& hData)
{
	TCHAR      name[32];
	_sntprintf(name, SIZEOF(name), PIPENAME _T("%lu"), pid);

	HANDLE    hMap = system::CreateInMemoryFile(name, (const BYTE*)&pd, PIPESIZE);

	if( hMap )
	{
		_sntprintf(name, SIZEOF(name), DLLNAME _T("Data%lu"), pid);
		hData = CreateEvent(NULL, TRUE, FALSE, name);
	}

	return hMap;
}

// ----------------------------------------------------------------------------
int app::SndPipe(const pipeData& pd, HANDLE hProc, HANDLE hPipe, HANDLE& hData)
{
	int ret = 0;

	if( hProc && hData )
	{
		HANDLE hSync[] = { hProc, hData };
		int    nSync   =   SIZEOF(hSync);
		DWORD  waitret =   WaitForMultipleObjects(nSync, hSync, FALSE, 10000);

		CloseHandle(hData);
		hData = NULL;

		if( waitret == WAIT_TIMEOUT ) // jpe dll injection didn't work or dll init malfunctioned?
			ret     =  97;
	}

	return ret;
}

#endif // PIPEVERS < PIPEVERS3

#ifdef _INJECTAPP
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <tlhelp32.h>

bool   GetModule(DWORD pid, LPCTSTR module, MODULEENTRY32& me32);

HANDLE ElevatedAccessOn (bool& aon);
void   ElevatedAccessOff(bool  aon, HANDLE hToken);

// ----------------------------------------------------------------------------
int app::InjectApp(LPCTSTR appName, const tstrings& dllPaths, const pipeData& pd, BYTE injector)
{
	TCHAR iapp[MAX_PATH], pmod[MAX_PATH], ext[_MAX_EXT];

	PROCESSENTRY32 pe32   = { sizeof(pe32) };
	HANDLE         hpSnap =   CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	bool           gotpid =   Process32First(hpSnap, &pe32) == TRUE;
	int            ret    =   94; // inject failed

	_tsplitpath(appName, NULL, NULL, iapp, ext);
	lstrcat(iapp, ext);

	while( gotpid )
	{
		_tsplitpath(pe32.szExeFile, NULL, NULL, pmod, ext);
		lstrcat(pmod, ext);

		if( (_tcsicmp(pmod, iapp) == 0) && (pe32.th32ProcessID != GetCurrentProcessId()) )
		{
			HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID);
			HANDLE hToken   = NULL;
			bool   aon;

			if( hProcess == NULL && GetLastError() == ERROR_ACCESS_DENIED )
			{
				hToken   =  ElevatedAccessOn(aon);
				hProcess =  OpenProcess(PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID);
			}

			if( hProcess )
			{
				MODULEENTRY32 me32;
				bool inject = GetModule(pe32.th32ProcessID, DLLFILE, me32) == false;

				if( inject )
				{
					HANDLE hData = NULL;
					HANDLE hPipe = SetPipe(pd, pe32.th32ProcessID, hData);

//					ret = apiHooks::InjectProcessWithDLL(appName, hProcess, NULL, dllPaths, injector);
					ret = apiHooks::InjectProcessWithDLL(appName, 0, hProcess, NULL, dllPaths, injector);

					if( ret )
					{
						ret += 2; // create process or dll injection error
					}
					else
					{
						if( hPipe )
						{
							if( (ret = SndPipe(pd, hProcess, hPipe, hData)) == 0 )
								ret = 96; // successful inject
						}
						else
							ret = 98; // create pipe error
					}

					if( hData ) CloseHandle(hData);
					if( hPipe ) CloseHandle(hPipe);
				}
				else
				{
					ret = apiHooks::UnjectProcess(appName, hProcess, dllPaths);
					if( ret == 0 ) ret = 95; // successful uninject
				}

				CloseHandle(hProcess);
			}
			else
				ret = 93; // access denied

			if( hToken ) ElevatedAccessOff(aon, hToken);
		}

		gotpid = Process32Next(hpSnap, &pe32) == TRUE;
	}

	if( hpSnap != (HANDLE)-1 )
		CloseHandle(hpSnap);

	return ret;
}

// ----------------------------------------------------------------------------
bool GetModule(DWORD pid, LPCTSTR module, MODULEENTRY32& me32)
{
	me32.dwSize   = sizeof(MODULEENTRY32);

	bool   ret    = false;
	HANDLE hmSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pid);
	BOOL   gotmod = Module32First(hmSnap, &me32);

	while( gotmod )
	{
		if( !module || (module && _tcsicmp(me32.szModule, module) == 0) )
		{
			ret = true;
			break;
		}

		gotmod = Module32Next(hmSnap, &me32);
	}

	if( hmSnap != (HANDLE)-1 )
		CloseHandle(hmSnap);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef BOOL (__stdcall *tdOpenThreadToken)(HANDLE hThread, DWORD access, BOOL asSelf, PHANDLE hToken);
typedef BOOL (__stdcall *tdImpersonateSelf)(SECURITY_IMPERSONATION_LEVEL ImpersonationLevel);
typedef BOOL (__stdcall *tdGetTokenInformation)(HANDLE hToken, TOKEN_INFORMATION_CLASS tic, LPVOID pTI, DWORD tiLen, PDWORD retLen);
typedef BOOL (__stdcall *tdLookupPrivilegeValueA)(LPCSTR sysName, LPCSTR name, PLUID pLUID);
typedef BOOL (__stdcall *tdAdjustTokenPrivileges)(HANDLE hToken, BOOL disableAll, PTOKEN_PRIVILEGES pNew, DWORD bufLen, PTOKEN_PRIVILEGES pOld, PDWORD retLen);

bool SetPrivilege(tdLookupPrivilegeValueA& pLookupPrivilegeValueA, tdAdjustTokenPrivileges& pAdjustTokenPrivileges, HANDLE hToken, LPCSTR privilege, bool enable);

#define SE_DEBUG_NAMEA "SeDebugPrivilege"

// ----------------------------------------------------------------------------
HMODULE GetAccessAddrs(tdOpenThreadToken& pOpenThreadToken, tdImpersonateSelf& pImpersonateSelf, tdGetTokenInformation& pGetTokenInformation, tdLookupPrivilegeValueA& pLookupPrivilegeValueA, tdAdjustTokenPrivileges& pAdjustTokenPrivileges)
{
	HMODULE ret            = LoadLibrary(_T("advapi32.dll"));
	pOpenThreadToken       = ret ? (tdOpenThreadToken)      GetProcAddress(ret, "OpenThreadToken")       : NULL;
	pImpersonateSelf       = ret ? (tdImpersonateSelf)      GetProcAddress(ret, "ImpersonateSelf")       : NULL;
	pGetTokenInformation   = ret ? (tdGetTokenInformation)  GetProcAddress(ret, "GetTokenInformation")   : NULL;
	pLookupPrivilegeValueA = ret ? (tdLookupPrivilegeValueA)GetProcAddress(ret, "LookupPrivilegeValueA") : NULL;
	pAdjustTokenPrivileges = ret ? (tdAdjustTokenPrivileges)GetProcAddress(ret, "AdjustTokenPrivileges") : NULL;
	return  ret;
}

// ----------------------------------------------------------------------------
HANDLE ElevatedAccessOn(bool& aon)
{
	tdOpenThreadToken       pOpenThreadToken       = NULL;
	tdImpersonateSelf       pImpersonateSelf       = NULL;
	tdGetTokenInformation   pGetTokenInformation   = NULL;
	tdLookupPrivilegeValueA pLookupPrivilegeValueA = NULL;
	tdAdjustTokenPrivileges pAdjustTokenPrivileges = NULL;

	HMODULE hLib    = GetAccessAddrs(pOpenThreadToken, pImpersonateSelf, pGetTokenInformation, pLookupPrivilegeValueA, pAdjustTokenPrivileges);
	HANDLE  hToken  = NULL;
	HANDLE  hThread = GetCurrentThread();
	DWORD   access  = TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY;
	DWORD   len     = 0;

	aon = false; // already on flag

	if( !hLib ) return NULL;

	if( !pOpenThreadToken(hThread, access, FALSE, &hToken) )
	{
		if( (GetLastError() != ERROR_NO_TOKEN)       ||
			!pImpersonateSelf(SecurityImpersonation) ||
			!pOpenThreadToken(hThread, access, FALSE, &hToken) )
		{
			FreeLibrary(hLib);
			return NULL;
		}
     }

	pGetTokenInformation(hToken, TokenPrivileges, NULL, 0, &len);

	if( len )
	{
		BYTE* pBuf = new BYTE[len];

		if( pGetTokenInformation(hToken, TokenPrivileges, pBuf, len, &len) )
		{
			LUID luid;
			luid.LowPart = luid.HighPart = 0;

			if( pLookupPrivilegeValueA(NULL, SE_DEBUG_NAMEA, &luid) )
			{
				TOKEN_PRIVILEGES* tp = (TOKEN_PRIVILEGES*)pBuf;

				for( size_t p = 0; p < tp->PrivilegeCount; p++ )
				{
					if( (tp->Privileges[p].Luid.LowPart  == luid.LowPart ) &&
						(tp->Privileges[p].Luid.HighPart == luid.HighPart) )
					{
						aon = ((tp->Privileges[p].Attributes & SE_PRIVILEGE_ENABLED_BY_DEFAULT) == SE_PRIVILEGE_ENABLED_BY_DEFAULT) ||
							  ((tp->Privileges[p].Attributes & SE_PRIVILEGE_ENABLED)            == SE_PRIVILEGE_ENABLED);
						break;
					}
				}
			}
		}

		delete [] pBuf;
	}

	if( !aon && !SetPrivilege(pLookupPrivilegeValueA, pAdjustTokenPrivileges, hToken, SE_DEBUG_NAMEA, TRUE) )
	{
		CloseHandle(hToken);
		FreeLibrary(hLib);
		return NULL;
	}

	FreeLibrary(hLib);

	return hToken;
}

// ----------------------------------------------------------------------------
void ElevatedAccessOff(bool aon, HANDLE hToken)
{
	tdOpenThreadToken       pOpenThreadToken       = NULL;
	tdImpersonateSelf       pImpersonateSelf       = NULL;
	tdGetTokenInformation   pGetTokenInformation   = NULL;
	tdLookupPrivilegeValueA pLookupPrivilegeValueA = NULL;
	tdAdjustTokenPrivileges pAdjustTokenPrivileges = NULL;

	HMODULE hLib = GetAccessAddrs(pOpenThreadToken, pImpersonateSelf, pGetTokenInformation, pLookupPrivilegeValueA, pAdjustTokenPrivileges);

	if( !hLib ) return;
	if( !aon )  SetPrivilege(pLookupPrivilegeValueA, pAdjustTokenPrivileges, hToken, SE_DEBUG_NAMEA, FALSE);

	CloseHandle(hToken);
	FreeLibrary(hLib);
}

// ----------------------------------------------------------------------------
bool SetPrivilege(tdLookupPrivilegeValueA& pLookupPrivilegeValueA, tdAdjustTokenPrivileges& pAdjustTokenPrivileges, HANDLE hToken, LPCSTR privilege, bool enable)
{
	TOKEN_PRIVILEGES tp;
	LUID             luid;
	TOKEN_PRIVILEGES tpPrevious;
	DWORD            cbPrevious = sizeof(TOKEN_PRIVILEGES);

	if( !pLookupPrivilegeValueA(NULL, privilege, &luid) ) return false;

	tp.PrivilegeCount           = 1;
	tp.Privileges[0].Luid       = luid;
	tp.Privileges[0].Attributes = 0;

	pAdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), &tpPrevious, &cbPrevious);

	if( GetLastError() != ERROR_SUCCESS ) return false;

	tpPrevious.PrivilegeCount     = 1;
	tpPrevious.Privileges[0].Luid = luid;

	if( enable )
		tpPrevious.Privileges[0].Attributes |= (SE_PRIVILEGE_ENABLED);
	else
		tpPrevious.Privileges[0].Attributes ^= (SE_PRIVILEGE_ENABLED & tpPrevious.Privileges[0].Attributes);

	pAdjustTokenPrivileges(hToken, FALSE, &tpPrevious, cbPrevious, NULL, NULL);

	if( GetLastError() != ERROR_SUCCESS ) return false;

	return true;
}

#endif // _INJECTAPP

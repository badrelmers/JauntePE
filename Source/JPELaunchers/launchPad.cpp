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
//#define  ERRORLOG

#include "launchPad.h"

#ifdef  _WIN2K
#include <dbt.h>
#endif

#include <shlobj.h>
//#include <shlwapi.h>

#ifdef   USETHEMEPANEL
#include <uxtheme.h>
#include <tmschema.h>
#define  SCHEME_STRINGS
#include <tmschema.h>
#endif

#include "resource.h"
#include "apiHooks.h"
#include "eresource.h"
//#include "gdiPlus.h"
#include "buildWiz.h"
#include "discoverWiz.h"
#include "propsDlg.h"
#include "version.h"
#include "appList.h"
#include "sstring.h"
#include "system.h"
#include "shell.h"

//#define   MARGIN 0
#define   WNDMARGIN 0
#define   TOPMARGIN 2
#define   BTNMARGIN 2

// missing from mingw32
#ifndef _MSC_VER
#if    (_WIN32_WINNT >= 0x0501)
#ifndef CS_DROPSHADOW
#define CS_DROPSHADOW   0x00020000
#endif
#endif /* _WIN32_WINNT >= 0x0501 */
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool       launchPad::gBld        = false; // true = build instead of launch
bool       launchPad::gIcoChg     = false; // true = build and replace the default usb ico
bool       launchPad::gPakExe     = false; // true = build and replace ico and stuff in exe
bool       launchPad::gPakIni     = false; // true = build and replace ico and stuff in inis
bool       launchPad::gCpyApp     = false; // true = copy the app exe to the build directory
bool       launchPad::gRenApp     = false; // true = rename the app exe so that it doesn't get accidentally executed
bool       launchPad::gCpyJPE     = false; // true = copy the jpe runtime to the build directory
bool       launchPad::gRunExe     = false; //
bool       launchPad::gCwd        = false; // true = don't change the cwd to that of the exe's directory

bool       launchPad::gUseMisc    = true;
bool       launchPad::gUseMSI     = true;
BYTE       launchPad::gDiscover   = 0;
BYTE       launchPad::gLogRun     = 0;
bool       launchPad::gJustLaunch = false;
bool       launchPad::gJustNjct   = false;
bool       launchPad::gJustPipe   = false;
bool       launchPad::gRegMerge   = false;
bool       launchPad::gRegIgnDel  = false;
bool       launchPad::gExcAppDir  = false;
bool       launchPad::gWFSMerge   = false;
bool       launchPad::gStopMRU    = false;
bool       launchPad::gDrvFakes   = false;

#ifdef LAUNCHPAD
bool       launchPad::gBkgnd      = false; //
int        launchPad::gCtrlFocus  = 0;     //

HWND       launchPad::ghWnd       = NULL;
HICON      launchPad::ghIconLg    = NULL;
HICON      launchPad::ghIconSm    = NULL;
HICON      launchPad::ghIconBkgnd = NULL;
HBITMAP    launchPad::ghBmapBkgnd = NULL;
int        launchPad::gGroup      = 0;
tray*      launchPad::gpTray      = NULL;
profile*   launchPad::gpIni       = NULL;
//toolBar    launchPad::gTools;
launchView launchPad::gList;
appList    launchPad::gApps;
RECT       launchPad::gPanelMargins;
int        launchPad::gFreePercent;

launchPad::option launchPad::gOptions[] =
{
//	_T("&Launch"),                                          IDLAUNCH,   NULL,                true,  false, false, false, false,
	_T("&Build Portable"),                                  IDBUILD,    NULL,                true,  false, false, false, false,
	_T("&Discovery"),                                       IDDISCOVER, NULL,                true,  false, false, false, false,
//	_T("&Settings..."),                                     IDSETTINGS, NULL,                true,  false, false, false, false,
	_T("&Settings"),                                        IDSETTINGS, NULL,                true,  false, false, false, false,
//	_T("&Help"),                                            IDHELPME,   NULL,                true,  false, false, false, false,
//	_T("&About..."),                                        IDABOUT,    NULL,                true,  false, false, false, false,
	_T("&About"),                                           IDABOUT,    NULL,                true,  false, false, false, false
/*
//	_T("Build portable version of executable"),             IDBLDPRT,   &gBld,               false, true,  false, false, false,
//	_T("Build with application-specific registry ini use"), IDEXEINI,   &settings::gAppReg,  false, true,  false, true,  false,
//	_T("Build with application-specific directory use"),    IDEXERFS,   &settings::gExeRFS,  false, true,  false, true,  false,
	_T("Run screensaver instead of opening settings"),      IDRUNSCR,   &settings::gRunScr,  false, true,  true,  false, false,
	_T("Run executable or open screensaver's settings"),    IDRUNEXE,   &gRunExe,            false, true,  false, false, false,
	_T("Run with executable's directory as current"),       IDCHGDIR,   &settings::gExeDir,  false, true,  true,  false, false,
//	_T("Run with application-specific registry ini use"),   IDAPPREG,   &settings::gAppReg,  false, true,  true,  false, false,
//	_T("Run with application-specific directory use"),      IDAPPFS,    &settings::gAppFS,   false, true,  true,  false, false,
	_T("Use relative paths"),                               IDRELATIVE, &settings::gRelPath, false, true,  false, false, true,
	_T("Use shadows"),                                      IDSHADOW,   &settings::gShadow,  false, true,  false, false, true,
	_T("Use icons"),                                        IDICONS,    &settings::gIcons,   false, true,  false, false, true,
	_T("Use skin"),                                         IDSKIN,     &settings::gSkin,    false, true,  false, false, true,
	_T("Use tray"),                                         IDTRAY,     &settings::gTray,    false, true,  false, false, true
*/
};

int launchPad::gNumOpts = SIZEOF(launchPad::gOptions);
//int launchPad::gNumOpts = 0;

#endif // LAUNCHPAD

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool launchPad::Init(HINSTANCE hInstance)
{
	settings::Init(APPNAME);
	settings::Load();

	return app::Init(hInstance);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//void launchPad::DoCmdLine(LPSTR cmdLine)
void launchPad::DoCmdLine(LPCTSTR cmdLine)
{
//	version::UpdateRegIni(APPFILE, true);
//	ProcessCmdLine(apps, cmds, gBld, gIcoChg, gPakExe, gPakIni, gCpyApp, gRenApp, gCpyJPE, gCwd, settings::gRunScr, sysWide, settings::gUseReg, settings::gUseFS, settings::gAppReg, settings::gAppFS, settings::gMemReg);
	ProcessCmdLine(apps, cmds, gBld, gIcoChg, gPakExe, gPakIni, gCpyApp, gRenApp, gCpyJPE, gCwd, settings::gRunScr, settings::gUseReg, settings::gUseFS, settings::gAppReg, settings::gAppFS, settings::gMemReg);
	settings::gExeDir = !gCwd;
	app::DoCmdLine(cmdLine);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ShowHelp()
{
	TCHAR pth[MAX_PATH], fnm[_MAX_FNAME], ext[_MAX_EXT];
	GetModuleFileName(NULL, pth, SIZEOF(pth));
	_tsplitpath(pth, NULL, NULL, fnm, ext);

	tstring msg = _T("This is the command line only version of ") APPNAME _T(".\n\n")
				  _T("Syntax:\n");
	msg        += _T("\t") + tstring(fnm) + tstring(ext) + _T(" [switches] path-to-executable [executable's parameters]\n\n")
				  _T("The optional [switches] parameters default to -l. ")
				  _T("Separate each parameter by at least one space. ")
				  _T("Make sure to use a double-quoted path to the executable if it contains spaces. ")
				  _T("The optional executable's parameters will be passed along to the executable via its command line.\n\n")
				  _T("Launch switches:\n")
				  _T("-l\tlaunch an application executable\n")
				  _T("-w\tleave the current working directory as-is, otherwise change it to the application's directory\n")
				  _T("-s\tlaunch screensavers in display mode instead of bringing up their settings)\n")
				  _T("-f\tportablize the special folders file system changes into the ") APPNAME _T(" home directory\n")
				  _T("-F\tportablize the special folders file system changes into the application's directory\n")
				  _T("-r\tportablize the registry changes into a ") APPNAME _T("_registry.reg in the ") APPNAME _T(" home directory\n")
				  _T("-R\tportablize the registry changes into an application-specific .reg in the application's directory\n")
				  _T("-m\treads text .reg into memory at app startup - changes are written out immediately\n")
				  _T("-M\treads text or binary .reg into memory at app startup - writes full text .reg during a normal app end\n")
				  _T("-Mt\treads text or binary .reg into memory at app startup - writes full text .reg during a normal app end\n")
				  _T("-Mb\treads text or binary .reg into memory at app startup - writes full binary .reg during a normal app end\n")
				  _T("-Mn\treads text or binary .reg into memory at app startup - updates are discarded\n\n")
				  _T("Build switches:\n")
				  _T("-b\tbuild an application launcher\n")
				  _T("-a\tapply the application's icon to the launcher\n")
				  _T("-e\tstuff the application's executable into the launcher\n")
				  _T("-i\tstuff the application's ") APPNAME _T(" configuration ini into the launcher\n")
				  _T("-c\tcopy the application's executable to the build directory\n")
				  _T("-p\trename the application's executable so that it doesn't get accidentally executed\n")
				  _T("-j\tcopy the ") APPNAME _T(" runtime to the build directory\n\n")
				  _T("Please see the documentation for more detail.");

	msg = settings::GetMsg(msg);
	system::MsgBox(false,  msg, NULL, MB_OK, GetDesktopWindow());
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::Run()
{
//	if( sysWide )
//	{
////		bool tempIt = true;
//		bool tempIt = false;
//		SystemWideHook(tempIt);
//	}
//	else
	{
		if( apps.size() )
		{
			if( gBld )
			{
//				#ifdef LAUNCHPAD
//				BuildPortables(apps, NULL, NULL, settings::gAppReg);
				tstrings             mpty;
				BuildPortables(apps, mpty, mpty, settings::gAppReg);
//				#else
//				ShowHelp();
//				#endif
			}
			else
			{
				runOpts ro;

				if( LaunchExes(NULL, ro, DLLNAME) )
				{
//					Sleep(250); // give the dll time to check that its process was created by this app

					for( size_t p = 0; p < procs.size(); p++ )
						CloseHandle(procs[p]);
				}
			}
		}
		else
		{
			#ifdef LAUNCHPAD
			RunWnd();
			#else
			ShowHelp();
			#endif
		}
	}

	app::Run();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//void launchPad::ProcessCmdLine(tstrings& apps, tstrings& cmds, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool&renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& gbl, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem)
void launchPad::ProcessCmdLine(tstrings& apps, tstrings& cmds, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool&renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem)
{
//	tstring path, fileName;
	tstring path, fileName, parms;
	bool    first = true;

	while( true )
	{
//		if( !GetCmdLineFile(first, NULL, path, fileName, bld, icochg, pakexe, pakini, cpyapp, renapp, cpyjpe, cwd, scr, gbl, reg, wfs, arg, afs, mem) )
//		if( !GetCmdLineFile(first, NULL, path, fileName, parms, bld, icochg, pakexe, pakini, cpyapp, renapp, cpyjpe, cwd, scr, gbl, reg, wfs, arg, afs, mem) )
		if( !GetCmdLineFile(first, NULL, path, fileName, parms, bld, icochg, pakexe, pakini, cpyapp, renapp, cpyjpe, cwd, scr, reg, wfs, arg, afs, mem) )
			break;

		apps.push_back(path);
		cmds.push_back(_T(""));
//		prms.push_back(_T(""));
		prms.push_back(parms);
		break;
	}
}

// ----------------------------------------------------------------------------
//bool launchPad::GetCmdLineFile(bool& first, LPCTSTR commandLine, tstring& filePath, tstring& fileName, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool& renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& gbl, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem)
//bool launchPad::GetCmdLineFile(bool& first, LPCTSTR commandLine, tstring& filePath, tstring& fileName, tstring& parms, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool& renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& gbl, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem)
bool launchPad::GetCmdLineFile(bool& first, LPCTSTR commandLine, tstring& filePath, tstring& fileName, tstring& parms, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool& renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem)
{
	static LPTSTR cmdline = NULL;
	static LPTSTR start   = NULL;

	TCHAR   tmpPath[MAX_PATH];
	LPTSTR  tmpFile;
	tstring path;

	if( first )
	{
		LPCTSTR cmdLine = commandLine == NULL ? GetCommandLine() : commandLine;

		cmdline = new TCHAR[lstrlen(cmdLine)+1];
		start   = cmdline;

		lstrcpy(cmdline, cmdLine);

		// skip past exe path

		if( TokenizeCmdLine(&start, tmpPath, &tmpFile).size() == 0 )
		{
			delete [] cmdline;
			cmdline = NULL;
			start   = NULL;
			return false;
		}

		while( true )
		{
			tstring option = TokenizeCmdLine(&start, tmpPath, &tmpFile);

			if( option.size() )
			{
//				if( option[0] == _T('-') && option.size() == 2 )
				if( option[0] == _T('-') && option.size() >= 2 && option.size() <= 3 )
				{
					switch( option[1] )
					{
					// build switches
					case _T('b'): bld = true;                    break; // true  = build instead of launch
					case _T('a'): bld = icochg = true;           break; // true  = use app's ico on portable
					case _T('e'): bld = pakexe = true;           break; // true  = stuff exe into portable
					case _T('i'): bld = pakini = true;           break; // true  = stuff ini into portable
					case _T('c'): bld = cpyapp = true;           break; // true  = ;
					case _T('p'): bld = renapp = true;           break; // true  = ;
					case _T('j'): bld = cpyjpe = true;           break; // true  = ;

					// launch switches
					case _T('l'): bld = false;                   break; // false = launch instead of build
					case _T('w'): bld = false; cwd = true;       break; // true  = leave the cwd as it is
					case _T('s'): bld = false; scr = true;       break; // true  = launch using the screensaver parm
//					case _T('g'): bld = false; gbl = true;       break; // true  = system-wide hooking
					case _T('r'): bld = false; reg = true;       break; // true  = common registry redirection
					case _T('f'): bld = false; wfs = true;       break; // true  = common filesystem redirection
					case _T('R'): bld = false; reg = arg = true; break; // true  = app-specific registry redirection
					case _T('F'): bld = false; wfs = afs = true; break; // true  = app-specific filesystem redirection
					case _T('m'): bld = false; mem = 1;          break; // true  = partial in-memory registry usage
					case _T('M'):
						{
							mem = 2;                          // true  = full in-memory registry usage
							if( option.size() == 3 )
							{
								switch( option[2] )
								{
								case _T('t'): mem = 2; break; // true  = full in-memory registry usage (text)
								case _T('b'): mem = 3; break; // true  = full in-memory registry usage (binary)
								case _T('n'): mem = 4; break; // true  = full in-memory registry usage (no save)
								}
							}
						}
						break;
					}
				}
				else
				{
					path  = option;
					parms = start;
					break;
				}
			}
			else
				break;
		}
	}
	else
	{
		path = TokenizeCmdLine(&start, tmpPath, &tmpFile);
	}

	if( path.size() )
	{
		filePath = tmpPath;
		fileName = tmpFile;
		first    = false;
	}
	else
	{
		delete [] cmdline;
		cmdline = NULL;
		start   = NULL;
	}

	return path.size() > 0;
}

// ----------------------------------------------------------------------------
tstring launchPad::TokenizeCmdLine(LPTSTR* cmdLine, LPTSTR cmdPath, LPTSTR* cmdFileName)
{
	tstring done  = _T("");
	TCHAR   quote = _T('"');
	TCHAR   space = _T(' ');

	if( cmdLine && *cmdLine && **cmdLine )
	{
		tstring cmdLineS = *cmdLine;
		size_t  start    =  cmdLineS.find_first_not_of(space);

		if( start != tstring::npos )
		{
			*cmdLine   += start;
			bool quoted = cmdLineS[start] == quote;

			if( quoted )
			{
				start++;
				(*cmdLine)++;
			}

			if( start != tstring::npos )
			{
				size_t end = cmdLineS.find_first_of(quoted ? quote : space, start);

				if( end == tstring::npos ) end = cmdLineS.size();
				else                       end--;

				tstring path = cmdLineS.substr(start, end-start+1);

				if( path.size() )
				{
					GetFullPathName(path.c_str(), MAX_PATH, cmdPath, cmdFileName);
					*cmdLine += path.size() + (quoted ? 1 : 0);
					return path;
				}
			}
		}
	}

	return done;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool launchPad::LaunchExes(HWND hWnd, const runOpts& runopts, LPCTSTR plugins)
{
	dlls.clear();
	bool missing = false;

	if( !runopts.noPlugins )
	{
		TCHAR   dllPath[MAX_PATH], *begName;
		TCHAR*  dllNames = new TCHAR[lstrlen(plugins)+1];
		lstrcpy(dllNames,  plugins);
		TCHAR*  dllName  = _tcstok(dllNames, _T(";"));
		tstring dllFile;

		while( dllName )
		{
			if( _tcscmp(dllName, NOPLUGINS) != 0 )
			{
				dllPath[0]  = _T('\0');
				begName     = NULL;
				dllFile     = tstring(dllName) + _T(".dll");

				if( SearchPath(NULL, dllFile.c_str(), NULL, SIZEOF(dllPath), dllPath, &begName) )
					dlls.push_back(dllPath);
				else
				if( runopts.jpePath.size() && SearchPath(runopts.jpePath.c_str(), dllFile.c_str(), NULL, SIZEOF(dllPath), dllPath, &begName) )
					dlls.push_back(dllPath);
				else
					missing = true;
			}

			dllName = _tcstok(NULL, _T(";"));
		}

		delete [] dllNames;
	}

	if( !missing )
	{
#ifdef LAUNCHPAD
//		return app::LaunchExes(hWnd, runopts, gpIni);

		if( runopts.noPlugins || !gpIni )
			return app::LaunchExes(hWnd, runopts);

		runOpts options = runopts;
		tstring fdef    = _T(".\\");
		tstring sdef    = _T("Windows\\System");
		tstring wdef    = _T("Windows");
		tstring sect    = _T("Filesystem");
		tstring idirp   = system::PathDir(gpIni->Path());
		tstring fpath,  spath, wpath;

		if( gpIni->Get(sect, _T("Use"), false) )
		{
			fpath = gpIni->Get(sect, _T("Data"), fdef);
//			fpath = system::PathRelFileToAbsDir(idirp, fpath);

			if( fpath[fpath.size()-1] != _T('\\') ) fpath += _T('\\');

			sect  = _T("SpecialFolders");
			spath = fpath + gpIni->Get(sect, _T("37"), sdef);
			spath = system::PathRelFileToAbsDir(idirp, spath);
			options.dllPaths = spath + _T(";") + options.dllPaths;

			wpath = fpath + gpIni->Get(sect, _T("36"), wdef);
			wpath = system::PathRelFileToAbsDir(idirp, wpath);
			options.dllPaths = wpath + _T(";") + options.dllPaths;
		}

		return app::LaunchExes(hWnd, options);
#else
//		return app::LaunchExes(hWnd, runopts, NULL);
		return app::LaunchExes(hWnd, runopts);
#endif
	}

#ifdef LAUNCHPAD
	app::ErrorMsg(2, ghWnd); // dll not found
#else
	app::ErrorMsg(2, NULL);  // dll not found
#endif

	return false;
}

#ifdef LAUNCHPAD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::RunWnd()
{
	// The following call is here only to get the comctl32 dll loaded into memory
	// (since it's delay-loaded) so that the Button window class gets registered
	// (needed because on combo of OS, shell/IE, & SP, the basic control classes
	// are not properly registered before a CreateWindowEx call, causing the api
	// call to fail due to "class does not exist"

	INITCOMMONCONTROLSEX  icce = { sizeof(icce), ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES | ICC_TAB_CLASSES | ICC_PROGRESS_CLASS };
	InitCommonControlsEx(&icce);

/*	#ifdef ERRORLOG
	tstring logp = settings::IniDir() + _T("\\") + APPNAME _T("_errorlog.ini");
	profile log(logp, false);
	_tremove   (logp.c_str());

	{
		tstring msg;
		bool    extended;
		OSVERSIONINFOEX osvi;
		static  LPCTSTR sect = _T("Version");

		system::OSVersion(osvi, extended);

		switch( system::OSVersion() )
		{
		case osWin2K:   msg = _T("Windows 2000");        break;
		case osWinXP:   msg = _T("Windows XP");          break;
		case osWinS2K3: msg = _T("Windows Server 2003"); break;
		default:        msg = _T("<unknown>");           break;
		}
		log.Set(sect, _T("System"), msg);

		msg = _T("");
		msg = osvi.wProductType == VER_NT_WORKSTATION                                             ? _T("Professional") : msg;
		msg = osvi.wProductType == VER_NT_DOMAIN_CONTROLLER || osvi.wProductType == VER_NT_SERVER ? _T("Standard")     : msg;
		if( (osvi.wSuiteMask & VER_SUITE_BLADE)      == VER_SUITE_BLADE )      msg = _T("Web");
		if( (osvi.wSuiteMask & VER_SUITE_DATACENTER) == VER_SUITE_DATACENTER ) msg = _T("Datacenter");
		if( (osvi.wSuiteMask & VER_SUITE_ENTERPRISE) == VER_SUITE_ENTERPRISE ) msg = _T("Enterprise");
		if( (osvi.wSuiteMask & VER_SUITE_PERSONAL)   == VER_SUITE_PERSONAL )   msg = _T("Home");
		log.Set(sect, _T("Edition"), msg);

		switch( osvi.wProductType )
		{
		case VER_NT_DOMAIN_CONTROLLER: msg = _T("Domain controller"); break;
		case VER_NT_SERVER:            msg = _T("Server");            break;
		case VER_NT_WORKSTATION:       msg = _T("Workstation");       break;
		default:                       msg = _T("<unknown>");         break;
		}
		log.Set(sect, _T("ProductType"), msg);

		log.Set(sect, _T("ServicePack"), osvi.szCSDVersion);

		msg = _T("");
		if( (osvi.wSuiteMask & VER_SUITE_BACKOFFICE)               == VER_SUITE_BACKOFFICE )               msg += _T("Back Office");
		if( (osvi.wSuiteMask & VER_SUITE_TERMINAL)                 == VER_SUITE_TERMINAL )                 msg += _T("Terminal Services");
		if( (osvi.wSuiteMask & VER_SUITE_SINGLEUSERTS)             == VER_SUITE_SINGLEUSERTS )             msg += _T("Terminal Services (single user)");
		if( (osvi.wSuiteMask & VER_SUITE_SMALLBUSINESS)            == VER_SUITE_SMALLBUSINESS )            msg += _T("Small Business Server");
		if( (osvi.wSuiteMask & VER_SUITE_SMALLBUSINESS_RESTRICTED) == VER_SUITE_SMALLBUSINESS_RESTRICTED ) msg += _T("Small Business Server (restrictive)");
		log.Set(sect, _T("Suite"));

		log.Set(sect, _T("Major"),     (int)osvi.dwMajorVersion);
		log.Set(sect, _T("Minor"),     (int)osvi.dwMinorVersion);
		log.Set(sect, _T("Build"),     (int)osvi.dwBuildNumber);
		log.Set(sect, _T("Platform"),  (int)osvi.dwPlatformId);
		log.Set(sect, _T("SPMajor"),   (int)osvi.wServicePackMajor);
		log.Set(sect, _T("SPMinor"),   (int)osvi.wServicePackMinor);
		log.Set(sect, _T("SuiteMask"), (int)osvi.wSuiteMask);
		log.Set(sect, _T("Type"),      (int)osvi.wProductType);

		{
			DWORD   major   = 0, minor = 0;
			HMODULE hComCtl = LoadLibrary(_T("comctl32.dll"));

			if( hComCtl )
			{
				DLLGETVERSIONPROC pDllGetVersion = (DLLGETVERSIONPROC)GetProcAddress(hComCtl, "DllGetVersion");

				if( pDllGetVersion )
				{
					DLLVERSIONINFO dvi = { sizeof(dvi) };

					if( SUCCEEDED( (*pDllGetVersion)(&dvi)) )
					{
						major = dvi.dwMajorVersion;
						minor = dvi.dwMinorVersion;
					}
				}

				FreeLibrary(hComCtl);
			}
			else
			{
				major = 4;
				minor = 0;
			}

			msg = _T("<unknown>");
			if( major == 4 && minor ==  0 ) msg = _T("2.00");
			if( major == 4 && minor == 70 ) msg = _T("3.00");
			if( major == 4 && minor == 71 ) msg = _T("4.00");
			if( major == 4 && minor == 72 ) msg = _T("4.01");
			if( major == 5 && minor == 80 ) msg = _T("5.00");
			if( major == 5 && minor == 81 ) msg = _T("5.01");
			if( major >= 6 && minor >= 00 ) msg = _T("6.00 or newer");
			log.Set(_T("ComCtl32"), _T("Major"), (int)major);
			log.Set(_T("ComCtl32"), _T("Minor"), (int)minor);
			log.Set(_T("ComCtl32"), _T("Shell"), msg);
		}

		sect = _T("ButtonClassBefore");
		WNDCLASSEX wce = { sizeof(wce) };
		if( GetClassInfoEx(NULL, _T("Button"), &wce) )
		{
			log.Set(sect, _T("Name"),  wce.lpszClassName);
			log.Set(sect, _T("Style"), wce.style);
			log.Set(sect, _T("Error"), _T("Success"));
		}
		else
		{
			LPVOID msg;
			FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
						  NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
						  (LPTSTR)&msg, 0, NULL);
			log.Set(sect, _T("Error"), (LPCTSTR)msg);
			LocalFree(msg);
		}
	}
	#endif // ERRORLOG*/

	if( settings::gOneInst )
	{
		HWND hWnd = NULL;

		if( hWnd = FindWindow(WNDCLASS, NULL) )
		{
			PostMessage(hWnd, WM_COMMAND, ID_LAUNCHPAD, 0);
			ShowWindow(hWnd, SW_RESTORE);
			SetForegroundWindow(hWnd);
			return;
		}
	}

	HDC   hDC   = GetDC(NULL);
	int   lgsz  = GetSystemMetrics(SM_CXICON);
	int   smsz  = GetSystemMetrics(SM_CXSMICON);
	HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
//	HFONT hFont = CreateFont(-MulDiv(18, GetDeviceCaps(hDC, LOGPIXELSY), 72), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, _T("Tempus Sans ITC"));
	int   bw    = 0;
	int   bh    = 0;

	ghIconLg    = (HICON)LoadImage(ghInstance, MAKEINTRESOURCE(IDI_MAIN), IMAGE_ICON, lgsz, lgsz, LR_DEFAULTCOLOR | LR_SHARED);
	ghIconSm    = (HICON)LoadImage(ghInstance, MAKEINTRESOURCE(IDI_MAIN), IMAGE_ICON, smsz, smsz, LR_DEFAULTCOLOR | LR_SHARED);

	ReleaseDC(NULL, hDC);

/*	tstring gVol, gSer, gFSS;
	tstring gDrv = settings::ExeDrive();

	{
		system::VolumeInfo(gDrv[0], gVol, gSer);
		ULARGE_INTEGER fb, tb, tfb, FB;
		GetDiskFreeSpaceEx(gDrv.c_str(), &fb, &tb, &tfb);
		gFreePercent = (int)(fb.QuadPart*100/tb.QuadPart);
		FB           = fb;
		int     i    = 0;
		__int64 mul  = 1;
		static  LPCTSTR pl[] = { _T(""), _T("K"), _T("M"), _T("G"), _T("T") };
		while( fb.QuadPart > 1024 )
		{
			fb.QuadPart /= 1024;
			mul *= 1024;
			i++;
		}
		int dec = (FB.QuadPart - fb.QuadPart*mul)*100/mul;
		gFSS    = sstring::Number((int)fb.QuadPart) + (dec < 10 ? _T(".0") : _T(".")) + sstring::Number(dec) + _T(" ") + pl[i] + _T("B");
	}*/

/*	if( settings::gSkin )
	{
		LoadBkgnd(ghInstance, ghIconBkgnd);
		LoadBkgnd(ghInstance, ghBmapBkgnd);

		gBkgnd = ghIconBkgnd || ghBmapBkgnd;

		if( ghIconBkgnd )
		{
		}

		if( ghBmapBkgnd )
		{
			BITMAP bm;
			GetObject(ghBmapBkgnd, sizeof(bm), &bm);
			bw = bm.bmWidth;
			bh = bm.bmHeight;
		}
	}*/

	bool showMenu = settings::gShowMenu || settings::gShowPanel;

	WNDCLASSEX wce;

	wce.cbSize        = sizeof(wce);
	wce.style         = CS_DBLCLKS;
#ifdef _WIN2K
	wce.style        |= settings::gSkin & gBkgnd ? 0 : (gOnXPPlus && settings::gShadow ? CS_DROPSHADOW : 0);
#endif
	wce.lpfnWndProc   = WndProc;
	wce.cbClsExtra    = 0;
	wce.cbWndExtra    = 0;
	wce.hInstance     = ghInstance;
	wce.hIcon         = ghIconLg;
	wce.hIconSm       = ghIconSm;
	wce.hCursor       = LoadCursor(NULL, IDC_ARROW);
//	wce.hbrBackground = (HBRUSH)(COLOR_3DFACE+1);
	wce.hbrBackground = showMenu ? NULL : (HBRUSH)(COLOR_3DFACE+1);
//	wce.hbrBackground = NULL;
	wce.lpszMenuName  = NULL;
	wce.lpszClassName = WNDCLASS;

	int   wm      = WNDMARGIN;
	int   tm      = TOPMARGIN;
	int   bm      = BTNMARGIN;
	int   wc      = settings::gSkin & gBkgnd ? bw : 0;
	int   hc      = settings::gSkin & gBkgnd ? bh : 0;
	int   wd      = 0;
	int   hd      = 0;
	int   ww      = wc;
	int   hw      = hc;
	int   wb      = 0;
	int   wl      = 0;
	DWORD style   = showMenu ? WS_POPUP : (WS_CAPTION | WS_SYSMENU);
//	DWORD style   = WS_POPUP;
	DWORD exStyle = WS_EX_ACCEPTFILES | (showMenu ? (WS_EX_TOPMOST | WS_EX_TOOLWINDOW) : WS_EX_APPWINDOW);

#ifdef _WIN2K
	if( settings::gSkin & gBkgnd ) exStyle |= WS_EX_LAYERED;
#endif

//	if( !settings::gTray || (settings::gTray && settings::gTrayPop) ) style |= WS_VISIBLE;

	if( settings::gSkin & gBkgnd )
	{
	}
	else
	{
		SIZE s = CalcRect(hFont, _T("Texty"));
//		wd     = s.cy + 4;   // this is for the checkbox width (just guessing here)
		wd     = bm*2;
		hd     = s.cy + bm/2; // this is the height for each checkbox control
		hd     = hd*3/2;      // for buttons

//		for( int b = 0; b < SIZEOF(gOptions); b++ )
		for( int b = 0; b < gNumOpts; b++ )
		{
			if( gOptions[b].main )
			{
				LPCTSTR titl  = gOptions[b].ttl;
				tstring ttls  = settings::GetBtn(titl);
				LPCTSTR text  = ttls.c_str();
				SIZE    s     = CalcRect(hFont, text);
				RECT    r     = { 0, 0, s.cx, s.cy };
				DWORD   style = WS_CHILD | WS_DLGFRAME | WS_GROUP | WS_TABSTOP | WS_VISIBLE | BS_PUSHBUTTON;
				AdjustWindowRectEx(&r, style, FALSE, WS_EX_WINDOWEDGE);
				s.cx         = r.right - r.left;
				if( wc < s.cx )
					wc = s.cx;
				hc += hd;
			}
		}

		wb = wc + 2*bm;

		if( settings::gIcons )
		{
//			wl     = 3*wc + 2*bm;
//			wl     = 211;
			wl     =(lgsz + 1*bm)*5;
			wd    += 1*wl + 1*bm;
			style |= showMenu ? 0    : WS_SIZEBOX | WS_MINIMIZEBOX;
			wl    -= showMenu ? bm*5 : 0;
		}

		RECT r = { 0, 0, wc+wd+wm*2, hc+wm*2 };
		AdjustWindowRectEx(&r, style, FALSE, exStyle);
		ww = r.right  - r.left;
		hw = r.bottom - r.top;
	}

	RegisterClassEx(&wce);

	int wx = (GetSystemMetrics(SM_CXSCREEN)-ww)/2;
	int wy = (GetSystemMetrics(SM_CYSCREEN)-hw)/2;

	ghWnd  =  CreateWindowEx(exStyle, wce.lpszClassName,
							 showMenu ? NULL : WNDTITLE, style,
							 wx, wy, ww, hw, NULL, NULL, ghInstance, NULL);
	if( !ghWnd ) return;

	tstring inip = settings::IniDir() + _T("\\") + APPNAME _T("_") DLLNAME _T(".ini");
	gpIni        = new profile(inip.c_str(), true);

	if( settings::gTray ) SetTray(ghWnd, ghIconSm);
	if( settings::gTray && settings::gTrayPop ) gpTray->SetPopup(ghWnd);

	if( settings::gSkin & gBkgnd )
	{
	}
	else
	{
		int tbh = 0;

/*		if( gNumOpts )
		{
			TBBUTTON        tbb;
			HICON           hIcon;
			array<TBBUTTON> btns;
			array<HICON>    icos;
			UINT            btnID[] = { IDBUILD,   IDDISCOVER,   IDSETTINGS,   IDHELPME,   IDABOUT   };
			UINT            icoID[] = { IDI_BUILD, IDI_DISCOVER, IDI_SETTINGS, IDI_HELPME, IDI_ABOUT };

			for( int b = 0; b < SIZEOF(btnID); b++ )
			{
				hIcon         = (HICON)LoadImage(ghInstance, MAKEINTRESOURCE(icoID[b]), IMAGE_ICON, smsz, smsz, LR_DEFAULTCOLOR | LR_SHARED);
				tbb.iBitmap   = b;
				tbb.idCommand = btnID[b];
				tbb.fsState   = TBSTATE_ENABLED;
				tbb.fsStyle   = TBSTYLE_BUTTON;
				tbb.dwData    = 0;
				tbb.iString   = 0;
				icos.push_back  (hIcon);
				btns.push_back(tbb);
			}

			gTools.Init(ghInstance);
			gTools.Styles(settings::gHideBtns ? 0 : WS_VISIBLE, 0, CCS_TOP, 0, false, settings::gSmallIcon);
			gTools.Create(ghWnd, IDTOOLS, 0, 0, 0, 0);
			gTools.AddIcons  (icos);
			gTools.AddButtons(btns);
			RECT r = system::WindowRect(GetDlgItem(ghWnd, IDTOOLS));
			tbh    = r.bottom - r.top;
		}*/

		int yb  = tm + tbh;
		int nb  = 0;

//		for( int b = 0; b < SIZEOF(gOptions); b++ )
		for( int b = 0; b < gNumOpts; b++ )
		{
			if( gOptions[b].main )
			{
//				bool    pushb = !gCheck[b] && !gRadio[b];
				bool    pushb =  true;
				tstring title =  settings::GetBtn(gOptions[b].ttl);
				int     textw =  CalcRect(hFont, title.c_str()).cx + 2*wm;
				DWORD   style =  WS_CHILD  | WS_TABSTOP | (settings::gHideBtns ? 0 : WS_VISIBLE);
//				style        |=  gCheck[b] ? BS_AUTOCHECKBOX    : 0;
//				style        |=  gRadio[b] ? BS_AUTORADIOBUTTON : 0;
				style        |=  pushb     ? BS_PUSHBUTTON      : 0;
				style        |=  nb == 0   ? WS_GROUP           : 0;
//				int     wb    =  pushb     ? textw              : w;

/*				#ifdef ERRORLOG
				tstring ssect = _T("Create::Option=") + sstring::Number(b) + _T("::Button=") + sstring::Number(nb);
				LPCTSTR sect  = ssect.c_str();

				{
					log.Set(sect, _T("Title"), title.c_str());
					log.Set(sect, _T("Style"), (int)style);
					log.Set(sect, _T("TextW"), textw);
					log.Set(sect, _T("X"),     m);
					log.Set(sect, _T("Y"),     yb);
					log.Set(sect, _T("W"),     wb);
					log.Set(sect, _T("H"),     hd);
					log.Set(sect, _T("ID"),    gOptions[b].id);
				}
				#endif*/

				HWND hBtn = CreateWindowEx(0, _T("Button"), title.c_str(), style,
										   wm, yb, wb, hd, ghWnd, (HMENU)gOptions[b].id,
										   ghInstance, NULL);

/*				#ifdef ERRORLOG
				if( hBtn )
				{
					log.Set(sect, _T("Error"), _T("Success"));
				}
				else
				{
					LPVOID msg;
					FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
								  NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
								  (LPTSTR)&msg, 0, NULL);
					log.Set(sect, _T("Error"), (LPCTSTR)msg);
					LocalFree(msg);
				}
				#endif*/

				SendDlgItemMessage(ghWnd, gOptions[b].id, WM_SETFONT, (WPARAM)hFont, 0);
				yb += hd;
				nb++;
			}
		}

/*		#ifdef ERRORLOG
		{
			static LPCTSTR sect = _T("ButtonClassAfter");
			WNDCLASSEX     wce  = { sizeof(wce) };
			if( GetClassInfoEx(NULL, _T("Button"), &wce) )
			{
				log.Set(sect, _T("Name"),  wce.lpszClassName);
				log.Set(sect, _T("Style"), wce.style);
				log.Set(sect, _T("Error"), _T("Success"));
			}
			else
			{
				LPVOID msg;
				FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
							  NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
							  (LPTSTR)&msg, 0, NULL);
				log.Set(sect, _T("Error"), (LPCTSTR)msg);
				LocalFree(msg);
			}
		}
		#endif*/

//		CheckDlgButton(ghWnd, IDCHGDIR, BST_CHECKED);

		if( settings::gIcons )
		{
			if( gNumOpts )
			{
//				SIZE    s;
				int     x   = wm;
				int     y   = yb + bm;
				int     w   = wb;
				int     h   = hd;
				DWORD   sty = WS_CHILD | SS_CENTER | (settings::gHideBtns ? 0 : WS_VISIBLE);
/*				tstring lbl = gVol;
				if( !lbl.size() )
				{
					switch( GetDriveType(gDrv.c_str()) )
					{
					case DRIVE_UNKNOWN:   lbl = _T("Unknown Drive");  break;
					case DRIVE_REMOVABLE: lbl = _T("Portable Drive"); break;
					case DRIVE_FIXED:     lbl = _T("Local Disk");     break;
					case DRIVE_REMOTE:    lbl = _T("Network Drive");  break;
					case DRIVE_CDROM:     lbl = _T("CD-ROM Drive");   break;
					case DRIVE_RAMDISK:   lbl = _T("RAM Disk");       break;
					}
					lbl = settings::GetMsg(lbl.c_str());
				}
				lbl += _T(" (") + gDrv.substr(0, 2) + _T(")");
				s    = CalcRect(hFont, lbl.c_str());
				CreateWindowEx(0, _T("Static"), lbl.c_str(), sty, x, y, w, s.cy, ghWnd, (HMENU)IDDRIVE, ghInstance, NULL);
				SendDlgItemMessage(ghWnd, IDDRIVE, WM_SETFONT, (WPARAM)hFont, 0);
				{
					tstring title = tstring(WNDTITLE) + _T(" - ") + lbl;
					SetWindowText(ghWnd, title.c_str());
				}
				{
					y  += s.cy + 2;
					lbl = sstring::Number(gFreePercent) + _T("% free");
					CreateWindowEx(0, _T("Static"), lbl.c_str(), sty, x, y, w, s.cy, ghWnd, (HMENU)IDFREE, ghInstance, NULL);
					SendDlgItemMessage(ghWnd, IDFREE, WM_SETFONT, (WPARAM)hFont, 0);
					y  += s.cy + 2;
					CreateWindowEx(0, _T("Static"), gFSS.c_str(), sty, x, y, w, s.cy, ghWnd, (HMENU)IDSIZE, ghInstance, NULL);
					SendDlgItemMessage(ghWnd, IDSIZE, WM_SETFONT, (WPARAM)hFont, 0);
				}*/
				if( !showMenu )
				{
					sty  = WS_CHILD | WS_VISIBLE;
					sty |= WS_BORDER;
//					sty |= BS_PUSHBUTTON;
//					sty |= BS_FLAT;
//					sty |= BS_ICON;
//					sty |= SS_BLACKFRAME;
					sty |= SS_CENTER;
					sty |= SS_CENTERIMAGE;
					sty |= SS_NOTIFY;
//					sty |= SS_ETCHEDFRAME;
//					CreateWindowEx(0, _T("Button"), settings::gHideBtns ? _T(">") : _T("<"), sty, x+wb+bm, wm, bm, hw, ghWnd, (HMENU)IDDIVIDER, ghInstance, NULL);
					CreateWindowEx(0, _T("Static"), settings::gHideBtns ? _T(">") : _T("<"), sty, x+wb+bm, wm, bm, hw, ghWnd, (HMENU)IDDIVIDER, ghInstance, NULL);
//					CreateWindowEx(WS_EX_WINDOWEDGE, _T("Static"), settings::gHideBtns ? _T(">") : _T("<"), sty, x+wb+wm, wm, bm, hw, ghWnd, (HMENU)IDDIVIDER, ghInstance, NULL);
					SendDlgItemMessage(ghWnd, IDDIVIDER, WM_SETFONT, (WPARAM)hFont, 0);
//					HICON hIcon = (HICON)LoadImage(NULL, _T("divider.ico"), IMAGE_ICON, 0, 0, LR_LOADFROMFILE);
//					SendDlgItemMessage(ghWnd, IDDIVIDER, BM_SETIMAGE, IMAGE_ICON, (LPARAM)hIcon);
				}
/*				if( settings::gShowMenu )
				{
					CreateWindowEx(0, _T("Static"), _T("^"), sty, settings::gHideBtns ? wm+wm : x+wb+wm,     0, wl-bm, bm, ghWnd, (HMENU)IDUPARROW, ghInstance, NULL);
					SendDlgItemMessage(ghWnd, IDUPARROW, WM_SETFONT, (WPARAM)hFont, 0);
					CreateWindowEx(0, _T("Static"), _T("v"), sty, settings::gHideBtns ? wm+wm : x+wb+wm, hd*nb, wl-bm, bm, ghWnd, (HMENU)IDDNARROW, ghInstance, NULL);
					SendDlgItemMessage(ghWnd, IDDNARROW, WM_SETFONT, (WPARAM)hFont, 0);
				}*/
			}

/*			#ifdef ERRORLOG
			{
				LPCTSTR sect = _T("Create::Listview");
				log.Set(sect, _T("X"), wm+wb+wm);
				log.Set(sect, _T("Y"), wm);
				log.Set(sect, _T("W"), wl);
				log.Set(sect, _T("H"), hd*nb);
			}
			#endif*/

			gApps.Load(APPNAME);

			int lvx = gNumOpts ? wm+bm+wb+wm : wm+wb+wm;
			gList.listView::Init(ghInstance);
			gList.Init(settings::gSmallIcon, settings::gShowIcon, settings::gShowList, settings::gShowSmall, settings::gShowText, settings::gShowReport, settings::gShowMenu, settings::gShowPanel, settings::gShowScrl);
			gList.Create(ghWnd, &gApps, gpIni, IDICONS, lvx, wm+tbh, wl-bm, hd*nb);

			DoGroup(0);

			// size the listview control
			RECT r = system::ClientRect(ghWnd);

//			#ifdef ERRORLOG
//			Resize(ghWnd, SIZE_RESTORED, MAKELPARAM(r.right-r.left, r.bottom-r.top), log);
//			#else
			Resize(ghWnd, SIZE_RESTORED, MAKELPARAM(r.right-r.left, r.bottom-r.top));
//			#endif

			ShowWindow(gList.hWnd(), SW_SHOW);
			if( !settings::gTray || (settings::gTray && settings::gTrayPop) )
				ShowWindow(ghWnd, SW_SHOW);
		}
	}

	if( IsWindowVisible(ghWnd) )
	{
		SetFocus(settings::gHideBtns ? GetDlgItem(ghWnd, IDICONS) :
									   FindWindowEx(ghWnd, NULL, _T("Button"), NULL));
	}

	MSG msg;

	system::ResetMemUsage();

	while( GetMessage(&msg, NULL, 0, 0) )
	{
		if( (showMenu || gpTray) &&
			((msg.message == WM_KEYUP || msg.message == WM_KEYDOWN) &&
			  msg.wParam  == VK_ESCAPE) )
		{
			if( msg.message == WM_KEYDOWN )
				PostMessage(ghWnd, WM_CLOSE, 0, 0);
		}
		else if( !(settings::gSkin & gBkgnd) && IsDialogMessage(ghWnd, &msg) )
			;
		else
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	SetTray(NULL, NULL);

	DestroyIcon(ghIconLg);
	DestroyIcon(ghIconSm);
	DeleteObject(hFont);

//	settings::Save();
	settings::Exit();

	gpIni->Exit();
	delete gpIni;
}
#endif // LAUNCHPAD

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//bool launchPad::BuildPortables(tstrings& apps, tstrings* pors, tstrings* dlls, bool exeIni)
bool launchPad::BuildPortables(ctstrings& apps, const tstrings& pors, const tstrings& dlls, bool exeIni)
{
	bool ret = false;

	if( apps.size() )
	{
		ret  = true;

//		tstringIt  pit = 0, dit = 0;

//		if( pors ) pit = pors->begin();
//		if( dlls ) dit = dlls->begin();

		LPCTSTR    porPath,  dllDir;
		ctstringIt pit     =        pors.begin();
		ctstringIt dit     =        dlls.begin();
		bool       gotPors = pit != pors.end();
		bool       gotDlls = dit != dlls.end();

//		for( tstringIt ait = apps.begin(); ait != apps.end(); ++ait )
		for( ctstringIt ait = apps.begin(); ait != apps.end(); ++ait )
		{
//			if( !MakePortable(ait->c_str(),
//							  pors ? pit->c_str() : NULL,
//							  dlls ? dit->c_str() : NULL,
//							  exeIni) )

			porPath = gotPors ? pit->c_str() : 0;
			dllDir  = gotDlls ? dit->c_str() : 0;

			if( !MakePortable(ait->c_str(), porPath, dllDir, exeIni) )
				ret = false;

//			if( pors ) ++pit;
			if( gotPors )
				pit++;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool launchPad::MakePortable(LPCTSTR appPath, LPCTSTR newPath, LPCTSTR dllDir, bool exeIni)
{
//	TCHAR   dllPath[MAX_PATH];
//	TCHAR*  dllName = NULL;
	bool    extracted;
	LPCTSTR msg     = NULL;
	int     ret     = 0;

	if( !system::PathIsExecutable(appPath) )
		ret = 98;
//	else if( !SearchPath(NULL, DLLFILE, NULL, SIZEOF(dllPath), dllPath, &dllName) )
//		ret = 99;
//	else
//		ret = BuildExecutableWithDLL(appPath, force, DLLFILE);

	if( ret == 0 )
	{
		TCHAR appdrv[_MAX_DRIVE], appdir[_MAX_DIR], appfnm[_MAX_FNAME], appext[_MAX_EXT];
		_tsplitpath(appPath, appdrv, appdir, appfnm, appext);

#ifdef _UNICODE
//		tstring oldName = settings::IniDir() + _T("\\") + APPNAME + _T("UC_portable.exe");
		tstring oldName = settings::IniDir() + _T("\\") + _T("JPEPortableUC.exe");
#else
//		tstring oldName = settings::IniDir() + _T("\\") + APPNAME + _T("_portable.exe");
		tstring oldName = settings::IniDir() + _T("\\") + _T("JPEPortable.exe");
#endif

		tstring newDir  = newPath ? (tstring(newPath) + _T("\\")) : (tstring(appdrv) + appdir);
		tstring newName = newDir  +  tstring(appfnm)  + _T("_portable") + appext;

		bool    okay1   = eresource::Extract(1, newName, true, extracted) && extracted;
		bool    okay2   = !okay1 && CopyFile(oldName.c_str(), newName.c_str(), FALSE);

		if( okay1 || okay2 )
		{
			int       pfile   = 1;
			bool      discard = false;
			eresource newres;

			if( newres.Begin(newName, false) )
			{
				if( gIcoChg )
				{
					HMODULE hModule = LoadLibrary(appPath);
					bool    updOkay = newres.ChgIcon(hModule, IDI_MAINMIN);
					FreeLibrary(hModule);
					discard = !updOkay;
				}

				tstring pn = tstring(appfnm) + _T(" Portable");
				newres.ChgVersionInfo(newName, pn.c_str());

				// stuff in the string that contains the relative path from the
				// portable executable to the runtime dlls

				pipeData pipedata;
				tstring  relPath = system::PathAbsToRel(newName, false, dllDir ? dllDir : settings::IniDir(), true);

				#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
				pipeDrives fakes;
				#endif
				#if PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
				tstring    gJobIni;
				#endif

				SetPipe(pipedata,             relPath,             relPath, relPath, relPath,
						gUseMisc,             gUseMSI,             settings::gUseReg,
						settings::gUseFS,     settings::gMemReg,   settings::gFilReg,
						gDiscover,            settings::gUseIcon,  settings::gModFrame,
						settings::gFlashDisc, settings::gIconDisc
#if PIPEVERS >  PIPEVERS2
					   ,gLogRun,              gJustPipe
#endif
#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
					   ,settings::gInnerCol,  settings::gOuterCol,
					    gRegMerge,            gRegIgnDel,          gExcAppDir,
					    gWFSMerge,
					    gStopMRU,             gDrvFakes,           fakes
#if PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
					   ,gJobIni
#endif
#endif
					   );

				pipedata.launchApp = !gJustNjct;

				#if PIPEVERS != PIPEVERS2
				newres.PackData(IDI_MAINMIN, RT_RCDATA, (void*)&pipedata, PIPESIZE);
				#else
				newres.PackData(IDI_MAINMIN, RT_RCDATA, (void*)&pipedata, offsetof(pipeData, paths)+pipedata.pthEnd+1);
				#endif

				if( gPakExe ) newres.PackFile(pfile, appPath);
				pfile++; // not within if, so that resource ids are always the same

				if( gPakIni )
				{
					LPTSTR  file;
					TCHAR   curPath[MAX_PATH], fulPath[MAX_PATH], fuldrv[_MAX_DRIVE], fuldir[_MAX_DIR], fulfnm[_MAX_FNAME];

					bool    appReg  = true;
					tstring tmpPath = appReg ? appPath : DLLFILE;

					GetCurrentDirectory(SIZEOF(curPath), curPath);
					SetCurrentDirectory(settings::IniDir().c_str());
					GetFullPathName(tmpPath.c_str(), SIZEOF(fulPath), fulPath, &file);
					SetCurrentDirectory(curPath);

					_tsplitpath(fulPath, fuldrv, fuldir, fulfnm, NULL);

					tstring basPath = tstring(fuldrv) + fuldir + fulfnm;
//					tstring rgiPath = basPath      + _T("_registry.ini");
//					tstring fsiPath = basPath      + _T("_filesystem.ini");
					tstring jpePath = basPath      + _T("_jauntePE.ini");
					tstring regPath = basPath      + _T("_registry.reg");

//					PackFile(rgiPath, pfile++, hUpdate);
//					PackFile(fsiPath, pfile++, hUpdate);
/*					PackFile(jpePath, pfile++, hUpdate);
					PackFile(regPath, pfile++, hUpdate);*/
					newres.PackFile(pfile++, jpePath);
					newres.PackFile(pfile++, regPath);
				}

				newres.End(discard);

				if( !discard )
				{
					if( gCpyApp )
					{
						tstring newappPath = newDir + appfnm + appext;

						if( appPath != newappPath )
							CopyFile(appPath, newappPath.c_str(), FALSE);
					}

					if( gCpyJPE )
					{
						tstring oldDir     = settings::IniDir() + _T("\\");
						tstring newDir     = tstring(dllDir)    + _T("\\");
						tstring oldjpePath = oldDir             + _T("jauntePE.dll");
//						tstring oldmchPath = oldDir             + _T("madCHook.dll");
						tstring oldmchPath = oldDir             + apiHooks::GetHookLib();
						tstring newjpePath = newDir             + _T("jauntePE.dll");
//						tstring newmchPath = newDir             + _T("madCHook.dll");
						tstring newmchPath = newDir             + apiHooks::GetHookLib();

						if( oldjpePath != newjpePath )
							CopyFile(oldjpePath.c_str(), newjpePath.c_str(), FALSE);
						if( oldmchPath != newmchPath )
							CopyFile(oldmchPath.c_str(), newmchPath.c_str(), FALSE);
					}
				}
			}
			else
				ret = 97;
		}
		else
			ret = 2;
	}

	switch( ret )
	{
	case  0:                                                                                                   break;
//	case  1: msg = _T("Unable to open the file to be \"portablized\".");                                       break;
	case  2: msg = _T("Unable to create the \"portablized\" file.");                                           break;
//	case  3: msg = _T("Unable to access the file to be \"portablized\".");                                     break;
//	case  4: msg = _T("Unable to \"portablize\" this file.");                                                  break;
//	case  5: msg = _T("Unable to add the dll to the \"portablized\" file.");                                   break;
//	case  6: msg = _T("Unable to \"portablize\" this file due to unknown error.");                             break;
//	case  7: msg = _T("Unable to \"portablize\" this file; cannot see the IAT (1).");                          break;
//	case  8: msg = _T("Unable to \"portablize\" this file; cannot see the IAT (2).");                          break;
//	case  9: msg = _T("Unable to \"portablize\" this file; stepped on the IAT.");                              break;
//	case 10: msg = _T("Unable to write to the \"portablized\" file.");                                         break;
//	case 11: msg = _T("Unable to bind the dll to the \"portablized\" file.");                                  break;
//	case 12: msg = _T("Unable to delete the previous version of the \"portablized\" file.");                   break;
//	case 13: msg = _T("Unable to rename the temporary \"portablized\" file to the \"portablized\" filename."); break;
	case 98: msg = _T("The file is not a valid 32-bit Windows executable.");                                   break;
//	case 99: msg = _T("Unable to locate ") DLLFILE _T(".");                                                    break;
	default: msg = _T("Unknown error.");                                                                       break;
	}

	tstring msgs = msg == NULL ? _T("") : msg;

#ifdef MINBUILD
#else
	if( msg )
		msgs = settings::GetMsg(msgs);
#endif

#ifdef LAUNCHPAD
	if( msg )
		system::MsgBox(true, msgs, NULL, MB_OK, ghWnd);
#else
	if( msg )
		system::MsgBox(true, msgs, NULL, MB_OK, NULL);
#endif

/*	if( ret == 0 && exeIni )
	{
		TCHAR drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];
		_tsplitpath(appPath, drv, dir, fnm, ext);

		tstring inif = tstring(drv) + dir + fnm + _T("_portable.ini");

		WritePrivateProfileString(_T("General"), _T("Log"), _T("0"), inif.c_str());
	}*/

	return ret == 0;
}
//#endif // LAUNCHPAD

#ifdef LAUNCHPAD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
SIZE launchPad::CalcRect(HFONT hFont, LPCTSTR text)
{
	RECT    r      = { 0, 0, 0, 0 };
	HDC     hDC    = GetDC(NULL);
	HGDIOBJ hDCFnt = SelectObject(hDC, hFont);

	DrawText(hDC, text, -1, &r, DT_CALCRECT | DT_SINGLELINE);
	SelectObject(hDC, hDCFnt);
	ReleaseDC(NULL, hDC);

	SIZE    s      = { r.right - r.left, r.bottom - r.top };
	return  s;
}

// ----------------------------------------------------------------------------
POINT launchPad::ControlMid(HWND hWnd, int id)
{
	POINT p;
	RECT  r = ControlRect(hWnd, id);

	p.x = (r.left+r.right) /2;
	p.y = (r.top +r.bottom)/2;

	return p;
}

// ----------------------------------------------------------------------------
RECT launchPad::ControlRect(HWND hWnd, int id)
{
	HWND hCtl = GetDlgItem(hWnd, id);
	RECT r;

	if( hCtl )
	{
		r = system::WindowRect(hCtl);
	}
	else
	{
		r        = system::WindowRect(hWnd);
		r.right  = r.left + 16;
		r.bottom = r.top  + 16;

		switch( id )
		{
		case IDABOUT:    r.top += 16; r.bottom += 16;
		case IDSETTINGS: r.top += 16; r.bottom += 16;
		case IDBUILD:    r.top += 16; r.bottom += 16;
		case IDLAUNCH:   r.top += 16; r.bottom += 16;
		case IDCLOSE:
			break;
		}
	}

	return r;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HICON launchPad::LoadBkgnd(HINSTANCE hInstance, HICON& hIcon)
{
	hIcon = NULL;
	return  hIcon;
}*/
/*
// ----------------------------------------------------------------------------
HICON launchPad::LoadBkgnd(HINSTANCE hInstance, HICON& hIcon)
{
	hIcon = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_MAIN), IMAGE_ICON, 48, 48, LR_DEFAULTCOLOR | LR_SHARED);
	return  hIcon;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HBITMAP launchPad::LoadBkgnd(HINSTANCE hInstance, HBITMAP& hBmap)
{
	hBmap = (HBITMAP)LoadImage(NULL, APPNAME _T(".bmp"), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION | LR_DEFAULTCOLOR | LR_LOADFROMFILE | LR_SHARED);
	return hBmap;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HBITMAP launchPad::LoadBkgnd(HINSTANCE hInstance, HBITMAP& hBkgnd)
{
	static  LPCTSTR filePath[] = { APPNAME _T(".png"), APPNAME _T("_close.png"), APPNAME _T("_launch.png"), APPNAME _T("_build.png"), APPNAME _T("_settings.png") };
	Bitmap* bkgnd = NULL;
	POINT   p     = { 0, 0 };
	int     w, h;

	gdiPlus::Init();

	hBkgnd = NULL;

	for( int f = 0; f < SIZEOF(filePath); f++ )
	{
		if( system::PathExists(filePath[f]) )
		{
			Bitmap* bitmap = gdiPlus::ImageLoad(filePath[f], hInstance);

			if( bitmap )
			{
				if( !f )
				{
					bkgnd = bitmap;
					w     = bkgnd->GetWidth ();
					h     = bkgnd->GetHeight();
				}
				else
				{
					if( bkgnd )
					{
						Graphics rendr(bkgnd);
						rendr.DrawImage(bitmap, p.x, p.y, bitmap->GetWidth(), bitmap->GetHeight());
						p.y += bitmap->GetHeight();
					}

					delete bitmap;
				}
			}
		}
	}

	if( bkgnd )
	{
		VOID*      pBits = NULL;
		BITMAPINFO bmi   = { sizeof(bmi.bmiHeader), w, -h, 1, 32, BI_RGB, 0, 0, 0, 0, 0 };
		HBITMAP    hBmap = CreateDIBSection(NULL, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);

		BitmapData pixels;
		Rect       rect(0, 0, w, h);

		bkgnd->LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &pixels);
		memcpy(pBits, pixels.Scan0, w*h*4);
		bkgnd->UnlockBits(&pixels);
		hBkgnd = hBmap;
		delete bkgnd;
	}

	gdiPlus::Stop();

	return hBkgnd;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap)
{
}*/
/*
// ----------------------------------------------------------------------------
void launchPad::Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap)
{
	if( hIcon )
	{
		ICONINFO ii;
		RECT     r = system::WindowRect(hWnd);
		GetIconInfo(hIcon, &ii);

		int w = r.right  - r.left;
		int h = r.bottom - r.top;

		HDC     hWC    = GetWindowDC(hWnd);
		HDC     hBC    = CreateCompatibleDC(hWC);
		HGDIOBJ hBCBmp = SelectObject(hBC, ii.hbmColor);

		PaintDesktop(hWC);
		MaskBlt(hWC, 0, 0, w, h, hBC, 0, 0, ii.hbmMask, 0, 0, MAKEROP4(SRCPAINT, MERGECOPY));

		SelectObject(hBC, hBCBmp);
		DeleteObject(ii.hbmColor);
		DeleteObject(ii.hbmMask);
		ReleaseDC(hWnd, hWC);
		DeleteDC(hBC);
	}
}*/
/*
// ----------------------------------------------------------------------------
void launchPad::Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap)
{
	if( hIcon )
	{
		ICONINFO ii;
		RECT     r = system::WindowRect(hWnd);
		GetIconInfo(hIcon, &ii);

		int w = r.right  - r.left;
		int h = r.bottom - r.top;

		HDC     hWC    = GetWindowDC(hWnd);
		HDC     hBC    = CreateCompatibleDC(hWC);
		HGDIOBJ hBCBmp = SelectObject(hBC, ii.hbmColor);

		PaintDesktop(hWC);
		BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
		AlphaBlend(hWC, 0, 0, w, h, hBC, 0, 0, w, h, bf);

		SelectObject(hBC, hBCBmp);
		DeleteObject(ii.hbmColor);
		DeleteObject(ii.hbmMask);
		ReleaseDC(hWnd, hWC);
		DeleteDC(hBC);
	}
}*/
/*
// ----------------------------------------------------------------------------
void launchPad::Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap)
{
	if( hIcon )
	{
		ICONINFO ii;
		RECT     r = system::WindowRect(hWnd);
		GetIconInfo(hIcon, &ii);

		int w = r.right  - r.left;
		int h = r.bottom - r.top;

		HDC     hWC    = GetWindowDC(hWnd);
		HDC     hBC    = CreateCompatibleDC(hWC);
		HDC     hDC    = CreateCompatibleDC(hWC);
		HBITMAP hBmp   = CreateCompatibleBitmap(hWC, w, h);
		HGDIOBJ hBCBmp = SelectObject(hBC, ii.hbmColor);
		HGDIOBJ hDCBmp = SelectObject(hDC, hBmp);

		PaintDesktop(hDC);
//		{
//			ShowWindow(hWnd, SW_HIDE);
//			HDC hSC = GetDC(NULL);
//			BitBlt(hDC, 0, 0, w, h, hSC, r.left, r.top, SRCCOPY);
//			ReleaseDC(NULL, hSC);
//			ShowWindow(hWnd, SW_NORMAL);
//		}

		BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
		AlphaBlend(hDC, 0, 0, w, h, hBC, 0, 0, w, h, bf);
		BitBlt(hWC, 0, 0, w, h, hDC, 0, 0, SRCCOPY);

		ReleaseDC(hWnd, hWC);
		SelectObject(hDC, hDCBmp);
		SelectObject(hBC, hBCBmp);
		DeleteObject(ii.hbmColor);
		DeleteObject(ii.hbmMask);
		DeleteObject(hBmp);
		DeleteDC(hDC);
		DeleteDC(hBC);
	}
}*/
/*
// ----------------------------------------------------------------------------
void launchPad::Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap)
{
	if( hIcon )
	{
		ICONINFO ii;
		RECT     r = system::WindowRect(hWnd);
		GetIconInfo(hIcon, &ii);

		int w = r.right  - r.left;
		int h = r.bottom - r.top;

		HDC     hWC    = GetWindowDC(hWnd);
		HDC     hBC    = CreateCompatibleDC(hWC);
		HGDIOBJ hBCBmp = SelectObject(hBC, ii.hbmColor);

		PaintDesktop(hWC);
		BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
		AlphaBlend(hWC, 0, 0, w, h, hBC, 0, 0, w, h, bf);

		SelectObject(hBC, hBCBmp);
		DeleteObject(ii.hbmColor);
		DeleteObject(ii.hbmMask);
		ReleaseDC(hWnd, hWC);
		DeleteDC(hBC);
	}
}*/
/*
// ----------------------------------------------------------------------------
void launchPad::Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap)
{
	if( hIcon )
	{
		SIZE     s;
		ICONINFO ii;
		POINT    ps = { 0, 0 };
		RECT     r  = system::WindowRect(hWnd);
		GetIconInfo(hIcon, &ii);
		PreMultiply(ii.hbmColor, ii.hbmMask);

		s.cx = r.right  - r.left;
		s.cy = r.bottom - r.top;

		HDC     hWC    = GetWindowDC(hWnd);
		HDC     hBC    = CreateCompatibleDC(hWC);
		HGDIOBJ hBCBmp = SelectObject(hBC, ii.hbmColor);

		SetWindowLong(hWnd, GWL_EXSTYLE, GetWindowLong(hWnd, GWL_EXSTYLE) | WS_EX_LAYERED);

		BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
		UpdateLayeredWindow(hWnd, hWC, (POINT*)&r.left, &s, hBC, &ps, 0, &bf, ULW_ALPHA);

		SelectObject(hBC, hBCBmp);
		DeleteObject(ii.hbmColor);
		DeleteObject(ii.hbmMask);
		ReleaseDC(hWnd, hWC);
		DeleteDC(hBC);
	}
}*/
/*
// ----------------------------------------------------------------------------
void launchPad::Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap)
{
	if( hBitmap )
	{
		SIZE  s;
		POINT ps = { 0, 0 };
		RECT  r  = system::WindowRect(hWnd);

		s.cx = r.right  - r.left;
		s.cy = r.bottom - r.top;

		HDC     hWC    = GetWindowDC(hWnd);
		HDC     hBC    = CreateCompatibleDC(hWC);
		HGDIOBJ hBCBmp = SelectObject(hBC, hBitmap);

#ifdef _WIN2K
		SetWindowLong(hWnd, GWL_EXSTYLE, GetWindowLong(hWnd, GWL_EXSTYLE) | WS_EX_LAYERED);

		BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
		UpdateLayeredWindow(hWnd, hWC, (POINT*)&r.left, &s, hBC, &ps, 0, &bf, ULW_ALPHA);
#endif

		SelectObject(hBC, hBCBmp);
		ReleaseDC(hWnd, hWC);
		DeleteDC(hBC);
	}
}*/
/*
// ----------------------------------------------------------------------------
void launchPad::Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap)
{
	if( hBitmap )
	{
		RECT r = system::WindowRect(hWnd);
		int  w = r.right  - r.left;
		int  h = r.bottom - r.top;

		HDC     hWC    = GetWindowDC(hWnd);
		HDC     hBC    = CreateCompatibleDC(hWC);
		HGDIOBJ hBCBmp = SelectObject(hBC, hBitmap);

		BitBlt(hWC, 0, 0, w,h, hBC, 0, 0, SRCCOPY);

		SelectObject(hBC, hBCBmp);
		ReleaseDC(hWnd, hWC);
		DeleteDC(hBC);
	}
}*/
/*
// ----------------------------------------------------------------------------
VOID* launchPad::Make32DIB(HBITMAP hBmp, BITMAP& bm)
{
	bm.bmHeight    = abs(bm.bmHeight);
	VOID* pBits    = new BYTE[bm.bmWidth*bm.bmHeight*4];
	bm.bmBits      = pBits;
	bm.bmBitsPixel = 32;

	BITMAPINFO bmi = { sizeof(BITMAPINFOHEADER), bm.bmWidth, bm.bmHeight, 1, bm.bmBitsPixel, BI_RGB, 0, 0, 0, 0, 0, 0 };
	if( GetDIBits(NULL, hBmp, 0, bm.bmHeight, pBits, &bmi, DIB_RGB_COLORS) )
		return pBits;

	delete [] pBits;
	bm.bmBits = NULL;
	return NULL;
}*/
/*
// ----------------------------------------------------------------------------
void launchPad::PreMultiply(HBITMAP hBmp, HBITMAP hMsk)
{
//	OutputDebugString(_T("PreMultiply: entry\n"));

	BITMAP bmp;
//	BITMAP msk;
	VOID*  pBmp = NULL;
//	VOID*  pMsk = NULL;

	GetObject(hBmp, sizeof(bmp), &bmp);
//	GetObject(hMsk, sizeof(msk), &msk);

	if( bmp.bmBitsPixel != 32 || !bmp.bmBits || bmp.bmHeight < 0 )
		pBmp = Make32DIB(hBmp, bmp);

//	if( msk.bmBitsPixel != 32 || !msk.bmBits || msk.bmHeight < 0 )
//		pMsk = Make32DIB(hMsk, msk);

//	if( bmp.bmBits && bmp.bmBitsPixel == 32 && bmp.bmHeight > 0 &&
//		msk.bmBits && msk.bmBitsPixel == 32 && msk.bmHeight > 0 )
	if( bmp.bmBits && bmp.bmBitsPixel == 32 && bmp.bmHeight > 0 )
	{
		int      percent = 100;
		LPBYTE   pPixel  = (LPBYTE  )bmp.bmBits;
//		LPBYTE   pMask   = (LPBYTE  )msk.bmBits;
		unsigned pixels  = (unsigned)bmp.bmWidth*(unsigned)bmp.bmHeight;

//		OutputDebugString(_T("PreMultiply: doing it\n"));

		while( pixels-- )
		{
//			if( pMask [0] )
			{
				pPixel[0] = (BYTE)((unsigned)pPixel[0]*(unsigned)pPixel[3]*percent/100L/255L);
				pPixel[1] = (BYTE)((unsigned)pPixel[1]*(unsigned)pPixel[3]*percent/100L/255L);
				pPixel[2] = (BYTE)((unsigned)pPixel[2]*(unsigned)pPixel[3]*percent/100L/255L);
				pPixel[3] = (BYTE)((unsigned)pPixel[3]*                    percent/100L);
			}
//			else
//			{
//				pPixel[3] = (BYTE)0;
//			}

			pPixel += 4;
		}
	}

	if( pBmp )
	{
		BITMAPINFO bmi = { sizeof(BITMAPINFOHEADER), bmp.bmWidth, bmp.bmHeight, 1, bmp.bmBitsPixel, BI_RGB, 0, 0, 0, 0, 0, 0 };
		SetDIBits(NULL, hBmp, 0, bmp.bmHeight, pBmp, &bmi, DIB_RGB_COLORS);
	}

	if( pBmp ) delete [] pBmp;
//	if( pMsk ) delete [] pMsk;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::DoBuild(HWND hWnd, bool useMouse, listApp* pLA)
{
	if( buildWiz::DoWizard(ghInstance, hWnd, ghIconSm, gpTray, useMouse, pLA) )
	{
		tstrings apps, pors, dlls;
		apps.push_back(buildWiz::bpAppPath);
		pors.push_back(buildWiz::bpPorDir);
		dlls.push_back(buildWiz::bpJPEDir);

		bool useReg       = settings::gUseReg;
		BYTE memReg       = settings::gMemReg;
		bool useFS        = settings::gUseFS;
		bool filReg       = settings::gFilReg;

		settings::gUseReg = buildWiz::bpUseReg;
		settings::gMemReg = buildWiz::bpMemReg;
		settings::gUseFS  = buildWiz::bpUseFS;
		settings::gFilReg = buildWiz::bpRegFillIn;
		gIcoChg           = buildWiz::bpUseIcon;
		gPakExe           = buildWiz::bpStoreExe;
		gPakIni           = buildWiz::bpStoreFiles;
		gCpyApp           = buildWiz::bpCopyApp;
		gRenApp           = buildWiz::bpRenmApp;
		gCpyJPE           = buildWiz::bpCopyJPE;

		gUseMisc          = buildWiz::bpUseMisc;
		gUseMSI           = buildWiz::bpUseMSI;
		gDiscover         = buildWiz::bpDiscover;
		gLogRun           = buildWiz::bpLogRun;
		gJustLaunch       = buildWiz::bpJustLaunch;
		gJustNjct         = buildWiz::bpJustNjct;
		gJustPipe         = buildWiz::bpJustPipe;
		gRegMerge         = buildWiz::bpRegMerge;
		gRegIgnDel        = buildWiz::bpRegIgnDel;
		gExcAppDir        = buildWiz::bpExcAppDir;
		gWFSMerge         = buildWiz::bpWFSMerge;
		gStopMRU          = buildWiz::bpStopMRU;
		gDrvFakes         = buildWiz::bpDrvFakes;

//		BuildPortables(apps, &pors, &dlls, true);
		BuildPortables(apps, pors, dlls, true);

		settings::gUseReg = useReg;
		settings::gMemReg = memReg;
		settings::gUseFS  = useFS;
		settings::gFilReg = filReg;
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::DoDropFiles(HWND hWnd, HDROP hDrop)
{
	POINT dp;
	TCHAR path[MAX_PATH];
	int   napps  = DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);
	bool  launch = false;

	for( int i = 0; i < napps; i++ )
	{
		DragQueryFile(hDrop, i, path, SIZEOF(path));
		apps.push_back(path);
	}

	dp = system::CursorPos();
	DragFinish(hDrop);

	RECT rc = ControlRect(hWnd, IDCLOSE);
	RECT rl = ControlRect(hWnd, IDLAUNCH);
	RECT rb = ControlRect(hWnd, IDBUILD);
	RECT ro = ControlRect(hWnd, IDSETTINGS);
	RECT ra = ControlRect(hWnd, IDABOUT);
	RECT ri = ControlRect(hWnd, IDICONS);

	if( dp.x > rc.left && dp.x < rc.right && dp.y > rc.top && dp.y < rc.bottom )
	{
		; // close - nothing to do
	}
	else
	if( dp.x > rl.left && dp.x < rl.right && dp.y > rl.top && dp.y < rl.bottom )
	{
//		runOpts ro;
//		LaunchInit(app, cmd, prm);
//		LaunchExes(NULL, ro);
//		launch = true;
	}
	else
	if( dp.x > rb.left && dp.x < rb.right && dp.y > rb.top && dp.y < rb.bottom )
	{
//		BuildPortables(apps, NULL, NULL, settings::gAppReg);
		tstrings             mpty;
		BuildPortables(apps, mpty, mpty, settings::gAppReg);
	}
	else
	if( dp.x > ro.left && dp.x < ro.right && dp.y > ro.top && dp.y < ro.bottom )
	{
		; // do something here re: allowing the executable's settings to be edited
	}
	else
	if( dp.x > ra.left && dp.x < ra.right && dp.y > ra.top && dp.y < ra.bottom )
	{
		; // about - nothing to do
	}
	else
	if( dp.x > ri.left && dp.x < ri.right && dp.y > ri.top && dp.y < ri.bottom )
	{
		launch = true;
	}
	else
	{
//		LaunchExes(apps, cmds, procs, !settings::gExeDir, settings::gRunScr, settings::gAppReg);
//		launch = true;
	}

	if( launch )
	{
		for( ctstringIt it = apps.begin(); it != apps.end(); ++it )
		{
			int          item = gList.Add(it->c_str(), false);
			gList.Select(item);
			gList.Sort();

			UINT        id  =   GetDlgCtrlID(gList.hWnd());
			NMLVKEYDOWN nmh = { gList.hWnd(), id, LVN_KEYDOWN, 'P', 0 };
			SendMessage(hWnd, WM_NOTIFY, id, (LPARAM)&nmh);
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::DoGroup(int group)
{
	gList.DisplayGroup(group);
	gGroup = group;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::DoLaunch(HWND hWnd, bool useMouse)
{
	HMENU hMenu = CreatePopupMenu();
	int   app   = 1;

	for( int b = 0; b < gNumOpts; b++ )
	{
		if( gOptions[b].launch )
		{
			MENUITEMINFO mii = { sizeof(mii), MIIM_DATA, 0, 0, 0, 0, 0, 0, b, 0, 0 };
			AppendMenu(hMenu, MF_STRING, gOptions[b].id, settings::GetMnu(gOptions[b].ttl).c_str());
			CheckMenuItem(hMenu, gOptions[b].id, MF_BYCOMMAND | (*(gOptions[b].pBool) ? MF_CHECKED : MF_UNCHECKED));
			SetMenuItemInfo(hMenu, gOptions[b].id, FALSE, &mii);
		}
	}

	if( !settings::gIcons )
	{
		if( gApps.size() )
		{
			app = 0;
			tstring name = gApps.GetName(app);

			AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);

			while( name.size() )
			{
				app++;
				AppendMenu(hMenu, MF_STRING, app+IDAPPS, name.c_str());
				CheckMenuItem(hMenu, app, MF_BYCOMMAND | MF_UNCHECKED);
				name = gApps.GetName(app);
			}
		}
	}

	POINT p   = useMouse ? system::CursorPos() : ControlMid(hWnd, IDLAUNCH);
	int   cmd = TrackPopupMenu(hMenu, TPM_NONOTIFY | TPM_RETURNCMD, p.x, p.y, 0, hWnd, NULL);

	if( cmd )
	{
		if( cmd < IDAPPS )
		{
			MENUITEMINFO mii = { sizeof(mii), MIIM_DATA };
			GetMenuItemInfo(hMenu, cmd, FALSE, &mii);
			b = mii.dwItemData;
			*(gOptions[b].pBool) = !(*(gOptions[b].pBool));
		}
		else
		{
			cmd -= IDAPPS;
			tstring path = gApps.GetPath(cmd);

			if( path.size() )
			{
				LaunchApp(path.c_str(), _T(""), !settings::gExeDir, settings::gRunScr,
						  settings::gAppReg, true, settings::gUseReg, settings::gUseFS,
						  settings::gMemReg, settings::gFilReg, false, settings::gUseIcon,
						  settings::gModFrame, settings::gFlashDisc, settings::gIconDisc);
			}
		}
	}

	DestroyMenu(hMenu);
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::DoSettings(HWND hWnd, bool useMouse, HICON hIcon)
{
	runOpts ro;

//	ro.noPlugins   = false;
	ro.discover    = false;
	ro.useMisc     = true;
	ro.useMSI      = true;
	ro.useReg      = settings::gUseReg;
	ro.useFS       = settings::gUseFS;
	ro.appReg      = settings::gAppReg;
	ro.appFS       = settings::gAppFS;
	ro.memReg      = settings::gMemReg;
	ro.filReg      = settings::gFilReg;
	ro.useIcon     = settings::gUseIcon;
	ro.modFrame    = settings::gModFrame;
	ro.flashDisc   = settings::gFlashDisc;
	ro.iconDisc    = settings::gIconDisc;
	ro.runScr      = settings::gRunScr;
	ro.exeDir      = settings::gExeDir;
//	ro.logRun      = false;
//	ro.pipeOnly    = false;
//	ro.injectOnly  = false;
	ro.regMerge    = settings::gRegMerge;
	ro.regIgnDel   = settings::gRegIgnDel;
//	ro.excAppDir   = false;
//	ro.wfsMerge    = false;
//	ro.stopMRU     = false;
//	ro.fakeDrvs    = false;
//  ro.runMonitor  = 0;
//	ro.runPriority = 0;
//	ro.runType     = 0;
	ro.innerCol    = settings::gInnerCol;
	ro.outerCol    = settings::gOuterCol;
//	ro.iniPath     = _T("");
	ro.regPath     = settings::gRegPath;
	ro.wfsPath     = settings::gWFSPath;
//	ro.jpePath     = _T("");
//	ro.dllPaths    = _T("");
//	ro.jobini      = _T("");

//	propsDlg::DoDialog(ghInstance, hWnd, hIcon, gpTray, &ro, gpIni, useMouse);
	if( propsDlg::DoDialog(ghInstance, hWnd, hIcon, gpTray, &ro, gpIni, NULL) )
	{
		settings::gUseReg    = ro.useReg;
		settings::gUseFS     = ro.useFS;
		settings::gAppReg    = ro.appReg;
		settings::gAppFS     = ro.appFS;
		settings::gMemReg    = ro.memReg;
		settings::gFilReg    = ro.filReg;
		settings::gUseIcon   = ro.useIcon;
		settings::gModFrame  = ro.modFrame;
		settings::gFlashDisc = ro.flashDisc;
		settings::gIconDisc  = ro.iconDisc;
		settings::gRunScr    = ro.runScr;
		settings::gExeDir    = ro.exeDir;
		settings::gRegMerge  = ro.regMerge;
		settings::gRegIgnDel = ro.regIgnDel;
		settings::gInnerCol  = ro.innerCol;
		settings::gOuterCol  = ro.outerCol;
		settings::gRegPath   = ro.regPath;
		settings::gWFSPath   = ro.wfsPath;

		gList.SetDisplayMode(settings::gSmallIcon, settings::gShowIcon, settings::gShowList, settings::gShowSmall, settings::gShowText, settings::gShowReport, settings::gShowMenu, settings::gShowPanel, settings::gShowScrl);

		settings::Save();
		gpIni->Exit();
	}
	else
		gpIni->Changed(false);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::LaunchApp(HWND hWnd, LPCTSTR exe, LPCTSTR cmd, LPCTSTR prm, const runOpts& ro, tstring& plugins)
{
	tstring app = settings::GetFullPath(exe);

	apps.clear();
	cmds.clear();
	prms.clear();
	dlls.clear();

	apps.push_back(app);
	cmds.push_back(cmd);
	prms.push_back(prm);

	LaunchExes(hWnd, ro, plugins.size() ? plugins.c_str() : DLLNAME);

	if( ro.discover && procs.size() )
	{
//		HANDLE hDone     =   CreateEvent(NULL, TRUE, FALSE, DLLNAME _T("Disc"));
//		HANDLE handles[] = { procs[0], hDone };
//		// wait for process to die or "Discovery Done" event to fire
//		WaitForMultipleObjects(2, handles, FALSE, INFINITE);
//		CloseHandle(hDone);
		HANDLE hDone = CreateEvent(NULL, TRUE, FALSE, DLLNAME _T("Disc"));
		// wait for "Discovery Done" event to fire
		WaitForSingleObject(hDone, INFINITE);
		CloseHandle(hDone);
	}

	for( size_t p = 0; p < procs.size(); p++ )
		CloseHandle(procs[p]);

	system::ResetMemUsage();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::SetIcon(HWND hDlg)
{
	WNDCLASSEX wce = { sizeof(wce), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	GetClassInfoEx(ghInstance, WNDCLASS, &wce);
	SendMessage(hDlg, WM_SETICON, ICON_BIG,   (LPARAM)wce.hIcon);
	SendMessage(hDlg, WM_SETICON, ICON_SMALL, (LPARAM)wce.hIconSm);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT CALLBACK launchPad::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND ghFocus = NULL;
	static bool gClose  = false;

/*	#ifdef ERRORLOG
	static profile* log = NULL;
	#endif*/

	switch( uMsg )
	{
	case WM_CREATE:
		{
/*			#ifdef ERRORLOG
			tstring logp = settings::IniDir() + _T("\\") + APPNAME _T("_errorlog.ini");
			log          = new profile(logp, false);
			LPCTSTR lsec = _T("WM_CREATE");
			#endif*/

			int  x = settings::gX;
			int  y = settings::gY;
			int  w = settings::gW;
			int  h = settings::gH;
			int  c = settings::gC;
			RECT r = system::WindowRect(hWnd);

/*			#ifdef ERRORLOG
			log->Set(lsec, _T("Lr"), r.left);
			log->Set(lsec, _T("Tr"), r.top);
			log->Set(lsec, _T("Rr"), r.right);
			log->Set(lsec, _T("Br"), r.bottom);
			log->Set(lsec, _T("Xs"), x);
			log->Set(lsec, _T("Ys"), y);
			log->Set(lsec, _T("Ws"), w);
			log->Set(lsec, _T("Hs"), h);
			#endif*/

			if( x == 65535 )                      x = r.left;
			if( y == 65535 )                      y = r.top;
			if( w == 65535 || !settings::gIcons ) w = r.right  - r.left;
			if( h == 65535 || !settings::gIcons ) h = r.bottom - r.top;

			if( x != r.left || y != r.top || w != (r.right-r.left) || h != (r.bottom-r.top) )
			{
				if( c == 65535 )
				{
					c =  CalcCorner(x, y, c, true); // get corner for window pos
					settings::gC  = c;
					settings::Save();
				}
				else
				{
					CalcCorner(x, y, c, false); // adjust window pos based on corner
				}

				SetWindowPos(hWnd, NULL, x, y, w, h, SWP_NOACTIVATE | SWP_NOZORDER);

/*				#ifdef ERRORLOG
				log->Set(lsec, _T("Xn"), x);
				log->Set(lsec, _T("Yn"), y);
				log->Set(lsec, _T("Wn"), w);
				log->Set(lsec, _T("Hn"), h);
				#endif*/
			}

			system::ResetMemUsage();
		}
		break;

	case WM_DESTROY:
		{
/*			#ifdef ERRORLOG
			log->Set(_T("WM_DESTROY"), _T("Quit"), 0);
			#endif*/

			gList.Delete();
//			gTools.Delete();
			gApps.Unload(APPNAME);

			if( ghIconBkgnd ) DestroyIcon (ghIconBkgnd);
			if( ghBmapBkgnd ) DeleteObject(ghBmapBkgnd);

/*			#ifdef ERRORLOG
			if( log ) delete log;
			#endif*/

			PostQuitMessage(0);
		}
		break;

	case WM_ENDSESSION:
		{
			if( wParam == TRUE )
			{
				settings::Exit();
				gpIni->Exit();
			}
		}
		break;

/*	case WM_CHAR:
		{
			if( settings::gSkin & gBkgnd )
			{
				switch( wParam )
				{
				case VK_RETURN:
					{
						switch( gCtrlFocus )
						{
						case IDCLOSE:
						case IDLAUNCH:
						case IDBUILD:
						case IDSETTINGS:
						case IDABOUT:
							{
								SendMessage(hWnd, WM_COMMAND, gCtrlFocus, TRUE);
							}
							break;
						}
					}
					break;

				case VK_TAB:
					{
						switch( gCtrlFocus )
						{
						case 0:          gCtrlFocus = IDCLOSE;    break;
						case IDCLOSE:    gCtrlFocus = IDLAUNCH;   break;
						case IDLAUNCH:   gCtrlFocus = IDBUILD;    break;
						case IDBUILD:    gCtrlFocus = IDABOUT;    break;
						case IDABOUT:    gCtrlFocus = IDSETTINGS; break;
						case IDSETTINGS: gCtrlFocus = IDCLOSE;    break;
						}
					}
					break;
				}
			}
		}
		break;*/

	case WM_CLOSE:
		{
			if( gpTray && !gClose )
			{
				PostMessage(hWnd, WM_COMMAND, IDCLOSE, 0);
				return 0;
			}
		}
		break;

	case WM_ACTIVATE:
		{
			if( (settings::gShowMenu || settings::gShowPanel) && LOWORD(wParam) == WA_INACTIVE )
			{
//				if( settings::gTray )
//				if( !system::GetPopup(hWnd) )
				if( !system::GetPopup(hWnd) && IsWindowVisible(hWnd) )
					PostMessage(hWnd, WM_CLOSE, 0, 0);
			}
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDCLOSE:
				{
					if( gpTray )
					{
						gpTray->SetPopup(NULL);
						ShowWindow(hWnd, SW_HIDE);
						system::ResetMemUsage();
					}
					else
						PostMessage(hWnd, WM_CLOSE, 0, 0);
				}
				break;

/*			case IDLAUNCH:
				{
					DoLaunch(hWnd, lParam == FALSE);
					system::ResetMemUsage();
				}
				break;*/

			case ID_BUILDPORTABLE:
			case IDBUILD:
				{
					DoBuild(hWnd, lParam == FALSE);
					system::ResetMemUsage();
				}
				break;

			case ID_DISCOVERY:
			case IDDISCOVER:
				{
					static LPCTSTR msg =
						_T("The Discovery Wizard has not yet been implemented.\\n\\n")
						_T("Please add the desired application to the launch list\\n")
						_T("and then use the discovery mode for the new launch item.\\n\\n")
						_T("Delete the launch item afterwards if it's no longer needed.");

					tstring msgs = settings::GetMsg(msg);
					system::MsgBox(false, msgs, NULL, MB_OK, hWnd);
				}
				break;

			case ID_REFRESHICONS:
				{
					HCURSOR hCursor =
					SetCursor(LoadCursor(NULL, IDC_WAIT));
					gApps.RefreshIcons(APPNAME);
					gList.RedrawItems();
					SetCursor(hCursor);
				}
				break;

			case ID_SETTINGS:
			case IDSETTINGS:
				{
					DoSettings(hWnd, lParam == FALSE, ghIconSm);
					if( IsWindowVisible(hWnd) && gpTray )
						gpTray->SetPopup(hWnd);
					system::ResetMemUsage();
				}
				break;

/*			case IDHELPME:
				{
					static LPCTSTR msg =
						_T("The Help Docs have not yet been implemented.\\n\\n")
						_T("Please see the distribution readme for an overview\\n")
						_T("of what's included in this version of ") APPNAME _T(".");

					tstring msgs = settings::GetMsg(msg);
					system::MsgBox(false, msgs, NULL, MB_OK, hWnd);
				}
				break;*/

			case ID_ABOUT:
			case IDABOUT:
				{
					DialogBox(ghInstance, MAKEINTRESOURCE(IDD_ABOUT), hWnd, AboutProc);
					if( IsWindowVisible(hWnd) && gpTray )
						gpTray->SetPopup(hWnd);
					system::ResetMemUsage();
				}
				break;

/*			case ID_ABOUT:
				{
					PostMessage(hWnd, WM_COMMAND, IDABOUT, 0);
				}
				break;*/

/*			case ID_BUILDPORTABLE:
				{
					PostMessage(hWnd, WM_COMMAND, IDBUILD, 0);
				}
				break;*/

			case ID_CLOSE:
				{
					gClose = true;
					PostMessage(hWnd, WM_CLOSE, 0, 0);
				}
				break;

/*			case ID_DISCOVERY:
				{
					PostMessage(hWnd, WM_COMMAND, IDDISCOVER, 0);
				}
				break;*/

			case ID_LAUNCHPAD:
				{
					if( gpTray )
					{
						gpTray->SetPopup(hWnd);
						ShowWindow(hWnd, SW_RESTORE);
						system::ResetMemUsage();
					}
				}
				break;

/*			case ID_SETTINGS:
				{
					PostMessage(hWnd, WM_COMMAND, IDSETTINGS, 0);
				}
				break;*/

			case IDDIVIDER:
				{
					settings::gHideBtns = !settings::gHideBtns;
					settings::Save();

					RECT r = system::ClientRect(hWnd);
					HWND d = GetDlgItem(hWnd, IDDIVIDER);
					HWND i = GetDlgItem(hWnd, IDICONS);
					HWND c = GetWindow (hWnd, GW_CHILD);
					int  s = settings::gHideBtns ? SW_HIDE : SW_SHOW;

					SetWindowText(d, settings::gHideBtns ? _T(">") : _T("<"));

					while( c )
					{
						if( c != d && c != i ) ShowWindow(c, s);
						c = GetWindow(c, GW_HWNDNEXT);
					}

//					#ifdef ERRORLOG
//					Resize(hWnd, SIZE_RESTORED, MAKELPARAM(r.right-r.left, r.bottom-r.top), log);
//					#else
					Resize(hWnd, SIZE_RESTORED, MAKELPARAM(r.right-r.left, r.bottom-r.top));
//					#endif

					InvalidateRect(d, NULL, TRUE); // leftside isn't solid otherwise

					SetFocus(i);
				}
				break;
			}
		}
		break;

#ifdef _WIN2K
	case WM_DEVICECHANGE:
		{
//			{
//				tstring msg = _T("");
//				switch( wParam )
//				{
//				case DBT_DEVICEARRIVAL:        msg = _T("DBT_DEVICEARRIVAL\n");        break;
//				case DBT_DEVICEQUERYREMOVE:    msg = _T("DBT_DEVICEQUERYREMOVE\n");    break;
//				case DBT_DEVICEREMOVEPENDING:  msg = _T("DBT_DEVICEREMOVEPENDING\n");  break;
//				case DBT_DEVICEREMOVECOMPLETE: msg = _T("DBT_DEVICEREMOVECOMPLETE\n"); break;
//				case DBT_DEVNODES_CHANGED:     msg = _T("DBT_DEVNODES_CHANGED\n");     break;
//				default:                       msg = _T("DBT_OTHER\n");                break;
//				}
//				if( msg.size() )
//				{
//					if( wParam == DBT_DEVICEARRIVAL ||
//						wParam == DBT_DEVICEQUERYREMOVE ||
//						wParam == DBT_DEVICEREMOVECOMPLETE )
//					{
//						DEV_BROADCAST_HDR*    pDBH = (DEV_BROADCAST_HDR*)   lParam;
//						DEV_BROADCAST_VOLUME* pDBV = (DEV_BROADCAST_VOLUME*)lParam;
//						if( pDBH->dbch_devicetype == DBT_DEVTYP_VOLUME )
//						{
//							msg += _T("(volume)");
//							if( pDBV->dbcv_flags == DBTF_MEDIA ) msg += _T("(media)\n");
//							else                                 msg += _T("(net)\n");
//						}
//					}
//					OutputDebugString(msg.c_str());
//				}
//			}

			DEV_BROADCAST_HDR*    pDBH   = (DEV_BROADCAST_HDR*)   lParam;
			DEV_BROADCAST_VOLUME* pDBV   = (DEV_BROADCAST_VOLUME*)lParam;
			bool                  insert = wParam == DBT_DEVICEARRIVAL;
//			bool                  remove = wParam == DBT_DEVICEQUERYREMOVE;
			bool                  remove = wParam == DBT_DEVICEREMOVECOMPLETE;

			if( !insert && !remove ) break;
			if( pDBH->dbch_devicetype != DBT_DEVTYP_VOLUME ) break;

			array<listAppIt> appIts; // its of apps that need to be checked

			for( listAppIt it = gApps.begin(); it != gApps.end(); ++it )
			{
//				if( it->path[0] != _T('.') && it->path[0] != _T('%') ) appIts.push_back(it);
				if( it->path[0] == _T('?') ) appIts.push_back(it);
			}

//			bool media   = pDBV->dbcv_flags == DBTF_MEDIA;
//			bool exeExit = settings::gUSBAware && settings::ExeOnUSB() && remove;
			bool exeExit = settings::gUSBAware && settings::ExeOnUSB();

			if( !exeExit && !appIts.size() ) break; // no removable media apps to keep track of

			for( TCHAR dev = _T('A'); dev < _T('Z')+1; dev++ )
			{
				if( !(pDBV->dbcv_unitmask & 0x00000001) )
				{
					pDBV->dbcv_unitmask = pDBV->dbcv_unitmask >> 1;
					continue;
				}

				pDBV->dbcv_unitmask = pDBV->dbcv_unitmask >> 1;

//				{
//					tstring msg = tstring(_T("Drive ")) + dev + _T(" has been inserted or removed.\n");
//					OutputDebugString(msg.c_str());
//				}

				if( exeExit && settings::ExeDrive().at(0) == dev )
				{
					if( settings::HasChanged() )
					{
						DWORD      flags = remove ? FLASHW_ALL | FLASHW_TIMER : FLASHW_STOP;
						FLASHWINFO fwi   = { sizeof(fwi), hWnd, flags, 0, 0 };
						FlashWindowEx(&fwi);
					}
					else
						DestroyWindow(hWnd);
					break;
				}

				tstring vol, ser;
				system::VolumeInfo(dev, vol, ser);

				for( array<listAppIt>::iterator itIt = appIts.begin(); itIt != appIts.end(); ++itIt )
				{
					if( (insert && (*itIt)->volume  == vol && (*itIt)->serialno == ser) ||
						(remove && (*itIt)->path[0] == dev) )
					{
						int it = gApps.FindSort((*itIt)->SortID(), gGroup);

						switch( wParam )
						{
						case DBT_DEVICEARRIVAL:
							{
								(*itIt)->path[0] = dev;
								gList.SetIcon(it, (*itIt)->path.c_str(),
												  (*itIt)->volume.c_str(),
												  (*itIt)->serialno.c_str());

//								{
//									tstring msg = (*itIt)->name + _T("=") + (*itIt)->path + _T(" needs to have its icon refreshed due to ");
//									if( media ) msg += _T("device media change on device ");
//									else        msg += _T("insertion of device ");
//									msg += dev + tstring(_T(".\n"));
//									OutputDebugString(msg.c_str());
//								}
							}
							break;

/*						case DBT_DEVICEQUERYREMOVE:
							{
//								OutputDebugString(_T("Denying the request to remove a device\n"));
//								return BROADCAST_QUERY_DENY;
							}
							break;*/

						case DBT_DEVICEREMOVECOMPLETE:
							{
//								{
//									tstring msg = (*itIt)->name + _T("=") + (*itIt)->path + _T(" needs to have its icon refreshed due to ");
//									if( media ) msg += _T("media removal on device ");
//									else        msg += _T("removal of device ");
//									msg += dev + tstring(_T(".\n"));
//									OutputDebugString(msg.c_str());
//								}

								(*itIt)->path[0] = _T('?');
								gList.SetIcon(it, (*itIt)->path.c_str(),
												  (*itIt)->volume.c_str(),
												  (*itIt)->serialno.c_str());
							}
							break;
						}
					}
				}
			}
		}
		break;
#endif // _WIN2K

	case WM_DROPFILES:
		{
			DoDropFiles(hWnd, (HDROP)wParam);
			system::ResetMemUsage();
		}
		break;

	case WM_ERASEBKGND:
		{
			if( settings::gSkin & gBkgnd ) return 1;

			if( settings::gShowMenu || settings::gShowPanel )
//			if( settings::gShowMenu || settings::gShowPanel ) return 1;
			{
				HDC  hDC = (HDC)wParam;
				RECT r   = system::ClientRect(hWnd);

/*				{
					TCHAR    msg[1024];
					wsprintf(msg, _T("launchPad::EraseBkgnd: called. client dims=(%d,%d).\n"), r.right, r.bottom);
					OutputDebugString(msg);
				}*/

				if( system::IsOSXPPlus() && settings::gShowPanel )
				{
					if( ghBmapBkgnd )
					{
//						HDC     hDC    = GetDC(hWnd);
						HDC     hSC    = CreateCompatibleDC(hDC);
						HGDIOBJ hSCBmp = SelectObject(hSC, ghBmapBkgnd);
						BitBlt(hDC, 0, 0, r.right, r.bottom, hSC, 0, 0, SRCCOPY);
						SelectObject(hSC, hSCBmp);
//						ReleaseDC(hWnd, hDC);
						DeleteDC(hSC);
					}
				}
				else
				{
					FillRect (hDC, &r, GetSysColorBrush(COLOR_MENU));
					FrameRect(hDC, &r, GetSysColorBrush(COLOR_GRAYTEXT));
				}

				return 1;
			}
		}
		break;

	case WM_EXITSIZEMOVE:
		{
			RECT      r  = system::WindowRect(hWnd);

			settings::gX = r.left;
			settings::gY = r.top;
			settings::gW = r.right  - r.left;
			settings::gH = r.bottom - r.top;
			settings::gC = CalcCorner(settings::gX, settings::gY, settings::gC, true);
						   CalcCorner(settings::gX, settings::gY, settings::gC, false);
			settings::Save();
			system::ResetMemUsage();
		}
		break;

	case WM_GETMINMAXINFO:
		{
			MINMAXINFO* pMMI = (MINMAXINFO*)lParam;
			pMMI->ptMinTrackSize.x = 0;
			pMMI->ptMinTrackSize.y = 0;
		}
		break;

/*	case WM_LBUTTONUP:
		{
			if( settings::gSkin & gBkgnd )
			{
//				OutputDebugString(_T("WM_LBUTTONUP\n"));
				POINTS c = MAKEPOINTS(lParam);
				POINT  p = { c.x, c.y };
				RECT   r = system::WindowRect(hWnd);

				ClientToScreen(hWnd, &p);

//				bool   h = p.x >= r.left && p.x < (r.left+16) && p.y >= r.top && p.y < (r.top+16);
				bool   h = p.x >= r.left && p.x < (r.left+16);

				if( h )
				{
					int b   = (p.y-r.top)/16;
					int cmd = 0;

					switch( b )
					{
					case 0: cmd = IDCLOSE;    break;
					case 1: cmd = IDLAUNCH;   break;
					case 2: cmd = IDBUILD;    break;
					case 3: cmd = IDSETTINGS; break;
					case 4: cmd = IDABOUT;    break;
					}

					if( cmd ) SendMessage(hWnd, WM_COMMAND, cmd, FALSE);
				}
			}
		}
		break;*/

	case WM_MOVE:
		{
//			Paint(hWnd, ghIconBkgnd, ghBmapBkgnd);
			system::ResetMemUsage();
		}
		break;

	case WM_NCHITTEST:
		{
/*			if( settings::gSkin & gBkgnd )
			{
				POINTS p = MAKEPOINTS(lParam);
				RECT   r = system::WindowRect(hWnd);
//				bool   h = p.x >= r.left && p.x < (r.left+16) && p.y >= r.top && p.y < (r.top+16);
				bool   h = p.x >= r.left && p.x < (r.left+16);
				return h ? HTCLIENT : HTCAPTION;
			}
			else
			{
//				if( DefWindowProc(hWnd, uMsg, wParam, lParam) == HTCLIENT )
//					return HTCAPTION;
			}*/
			if( settings::gShowPanel )
			{
				if( DefWindowProc(hWnd, uMsg, wParam, lParam) == HTCLIENT )
					return HTCAPTION;
			}
		}
		break;

/*	case WM_NCLBUTTONUP:
		{
//			OutputDebugString(_T("WM_NCLBUTTONUP\n"));
		}
		break;*/

/*	case WM_NCPAINT:
		{
//			Paint(hWnd, ghIconBkgnd, ghBmapBkgnd);
		}
		break;*/

	case WM_NOTIFY:
		{
			if( !settings::gIcons ) break;

			ghFocus = ((NMHDR*)lParam)->hwndFrom;

			switch( wParam )
			{
			case IDLAUNCH:
			case IDBUILD:
			case IDSETTINGS:
			case IDABOUT:
				break;

			case IDICONS:
				{
					listApp la;
					int     app;
					bool    launch, discover, build, back;

					if( !gList.Notify(hWnd, wParam, lParam, app, launch, discover, build, back) ) break;
					if( !back && !gApps.GetInfo(app, gGroup, la, settings::gShowPanel) ) break;

					if( build )
					{
						DoBuild(hWnd, lParam == FALSE, &la);
					}
					else if( launch || back )
					{
						if( la.groupID || back )
						{
							DoGroup(back ? app : la.groupID);

							system::ResetMemUsage();
							break;
						}

						if( discover )
						{
/*							static LPCTSTR msg  =
								_T("The Discovery Wizard is still a work-in-progress. Hopefully it works for you.\\n\\n")
								_T("By selecting OK, the selected application will be started in discovery mode.\\n")
								_T("You will then need to \"exercise\" the application in order to generate a list\\n")
								_T("of the registry keys that get created/opened, modified and deleted. Typically\\n")
								_T("this means at least opening and OKing any settings dialog boxes. There may\\n")
								_T("be other functions of the application that may also need to be exercised in\\n")
								_T("order for additional registry modifications to occur.\\n\\n")
								_T("When you're done, exit the application. Then a list of the registry accesses\\n")
								_T("by the application will be presented to you. You will then need to go through\\n")
								_T("this list and select the keys that you feel represent the application's own\\n")
								_T("specific keys. Once you are satisfied with your selections, you may then have\\n")
								APPNAME _T(" copy those keys and its data (including subkeys and their data) to a\\n")
								DLLNAME _T("_discovery.reg file in the ") APPNAME _T(" home directory.\\n\\n")
								_T("WARNING: Discovery mode does not redirect any application registry or file\\n")
								_T("system modifications.\\n\\n")
								_T("Select OK to launch the application in discovery mode otherwise select Cancel.");

							tstring msgs = settings::GetMsg(msg);
							int     ret  = system::MsgBox(false, msgs, NULL, MB_OKCANCEL, hWnd);

							if( ret == IDCANCEL ) break;*/
							 if( !discoverWiz::DoWizardBeg(ghInstance, hWnd, gpTray) ) break;
						}

						TCHAR appPath[MAX_PATH], cmdPath[MAX_PATH];
						gList.GetTargetPaths(la.path.c_str(), appPath, cmdPath);

						bool hide = settings::gShowMenu || settings::gShowPanel;
						if(  hide ) ShowWindow(hWnd, SW_HIDE);

						runOpts ro;
						ro.noPlugins  = la.noplugins;
						ro.discover   = discover;
						ro.useMisc    = la.options.redMisc;
						ro.useMSI     = la.options.redMSI;
						ro.useReg     = la.options.redReg;
						ro.useFS      = la.options.redFS;
						ro.appReg     = la.options.appReg;
						ro.appFS      = la.options.appFS;
						ro.memReg     = la.options.memReg;
						ro.filReg     = la.options.filReg;
//						ro.useIcon    = ;
//						ro.modFrame   = ;
//						ro.flashDisc  = ;
//						ro.iconDisc   = ;
						ro.runScr     = la.options.runScr;
						ro.exeDir     = la.options.exeDir;
						ro.logRun     = la.logrun;
						ro.pipeOnly   = la.pipeonly;
						ro.injectOnly = la.injectonly;
						ro.regMerge   = la.regMerge;
						ro.regIgnDel  = la.regIgnDel;
						ro.excAppDir  = la.excAppDir;
						ro.wfsMerge   = la.wfsMerge;
						ro.stopMRU    = la.stopMRU;
						ro.fakeDrvs   = la.fakedrvs;
//						ro.innerCol   = ;
//						ro.outerCol   = ;
//						ro.regPath    = ;
//						ro.wfsPath    = ;
//						ro.dllPaths   = ;

						LaunchApp(hWnd, appPath, cmdPath, la.parms.c_str(), ro, la.plugins);

						if( discover )
						{
							if( hide ) ShowWindow(hWnd, SW_SHOW);

							discoverWiz::DoWizardEnd(ghInstance, hWnd, gpTray);
						}
						else if( settings::gAutoClose )
						{
							PostMessage(hWnd, WM_CLOSE, 0, 0);
						}

						system::ResetMemUsage();
					}
					break;
				}
			}
		}
		break;

	case WM_PAINT:
		{
/*			PAINTSTRUCT ps;
			BeginPaint(hWnd, &ps);
			EndPaint  (hWnd, &ps);
			Paint(hWnd, ghIconBkgnd, ghBmapBkgnd);*/
/*			if( settings::gShowMenu || settings::gShowPanel )
			{
				PAINTSTRUCT ps;
				BeginPaint(hWnd, &ps);

				RECT r = system::ClientRect(hWnd);

				if( system::IsOSXPPlus() && settings::gShowPanel )
				{
					if( ghBmapBkgnd )
					{
						HDC     hSC    = CreateCompatibleDC(ps.hdc);
						HGDIOBJ hSCBmp = SelectObject(hSC, ghBmapBkgnd);
						BitBlt(ps.hdc, 0, 0, r.right, r.bottom, hSC, 0, 0, SRCCOPY);
						SelectObject(hSC, hSCBmp);
						DeleteDC(hSC);
					}
				}
				else
				{
					FillRect (ps.hdc, &r, GetSysColorBrush(COLOR_MENU));
					FrameRect(ps.hdc, &r, GetSysColorBrush(COLOR_GRAYTEXT));
				}

				EndPaint(hWnd, &ps);
			}*/

			system::ResetMemUsage();
		}
		break;

	case WM_RBUTTONDOWN:
		{
			POINTS pt = MAKEPOINTS(lParam);
			POINT  p  = { pt.x, pt.y };
			ClientToScreen(hWnd, &p);
			gList.Context(hWnd, -1, p, IDICONS);
		}
		break;

	case WM_SETFOCUS:
		{
			if( !settings::gIcons ) break;

			if( ghFocus == NULL )
				ghFocus =  FindWindowEx(hWnd, NULL, _T("Button"), NULL);

			if( IsWindow(ghFocus) )
			{
				if( GetFocus() ) SetFocus(ghFocus);
//				PostMessage(hWnd, WM_NEXTDLGCTL, (WPARAM)ghFocus, TRUE);
//				return 0;
			}
			else
				ghFocus = NULL;
		}
		break;

	case WM_SIZE:
		{
			if( wParam == SIZE_MAXIMIZED || wParam == SIZE_RESTORED )
			{
				#ifdef USETHEMEPANEL
				if( settings::gShowPanel )
					MakeThemePanel(hWnd, settings::gSmallIcon, &ghBmapBkgnd);
				#endif

//				#ifdef ERRORLOG
//				Resize(hWnd, wParam, lParam, *log);
//				#else
				Resize(hWnd, wParam, lParam);
//				#endif
			}
		}
		break;

	case WM_TRAY:
		{
			if( gpTray )
				gpTray->Callback(wParam, lParam);
		}
		break;

	case WM_TIMER:
		{
			gList.EnsureVisible(wParam, FALSE);
			KillTimer(hWnd, wParam);
			return 0;
		}
		break;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int launchPad::CalcCorner(int& x, int& y, int& c, bool corner)
{
	int sw = GetSystemMetrics(SM_CXSCREEN);
	int sh = GetSystemMetrics(SM_CYSCREEN);

	if( corner )
	{
		bool left = x < sw - x;            // closer to left than right
		bool top  = y < sh - y;            // closer to top  than bottom
		c         = 0;                     // upper-left default
		c         = !left &&  top ? 1 : c; // upper-right
		c         =  left && !top ? 2 : c; // lower-left
		c         = !left && !top ? 3 : c; // lower=right
	}
	else
	{
		switch( c )
		{
		case 0:                         break; // upper-left - nothing to do
		case 1: x = sw - x;             break; // upper-right
		case 2:             y = sh - y; break; // lower-left
		case 3: x = sw - x; y = sh - y; break; // lower-right
		}
	}

	return c;
}

#ifdef USETHEMEPANEL
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::MakeThemePanel(HWND hWnd, bool smallIcon, HBITMAP* hBitmap)
{
	if( *hBitmap ) DeleteObject(*hBitmap);

	HDC  hWC = GetDC(hWnd);
	HDC  hBC = CreateCompatibleDC(hWC);
	RECT r   = system::ClientRect(hWnd);

/*	{
		TCHAR    msg[1024];
		wsprintf(msg, _T("launchPad::MakeThemePanel: called. client dims=(%d,%d).\n"), r.right, r.bottom);
		OutputDebugString(msg);
	}*/

	*hBitmap = CreateCompatibleBitmap(hWC, r.right, r.bottom);

	HGDIOBJ hBCBmp = SelectObject(hBC, *hBitmap);
	DrawThemePanel(hWnd, hBC, r, GetSystemMetrics(smallIcon ? SM_CXSMICON : SM_CXICON));
	SelectObject(hBC, hBCBmp);
	DeleteDC(hBC);

	ReleaseDC(hWnd, hWC);
}

// ----------------------------------------------------------------------------
void launchPad::DrawThemePanel(HWND hWnd, HDC hDC, RECT& r, int icow)
{
/*
//	HTHEME hTheme = OpenThemeData(hWnd, L"WINDOW");
//	HTHEME hTheme = OpenThemeData(hWnd, L"STARTPANEL;MENU;TOOLTIP");
	HTHEME hTheme = OpenThemeData(hWnd, L"STARTPANEL");
//	HTHEME hTheme = OpenThemeData(hWnd, L"MENUBAR");
//	HTHEME hTheme = OpenThemeData(hWnd, L"TOOLTIP");

//	int    part   = WP_CAPTION;
//	int    part   = WP_DIALOG;
//	int    state  = CS_ACTIVE;
//	int    state  = 0;

//	int    part   = SPP_LOGOFF;
//	int    part   = SPP_LOGOFFBUTTONS;
//	int    part   = SPP_MOREPROGRAMS;
//	int    part   = SPP_MOREPROGRAMSARROW;
//	int    part   = SPP_PLACESLIST;
//	int    part   = SPP_PLACESLISTSEPARATOR;
//	int    part   = SPP_PREVIEW;
//	int    part   = SPP_PROGLIST;
//	int    part   = SPP_PROGLISTSEPARATOR;
//	int    part   = SPP_USERPANE;
//	int    part   = SPP_USERPICTURE;
	int    state  = 0;

//	int    part   = MP_MENUBARDROPDOWN;
//	int    part   = MP_MENUDROPDOWN;
//	int    part   = MP_MENUITEM;
//	int    state  = 0;

//	int    part   = TTP_BALLOON;
//	int    part   = TTP_STANDARD;
//	int    state  = TTBS_NORMAL;

	DrawThemeBackground(hTheme, hDC, part, state, &r, &r);
	CloseThemeData(hTheme);*/

//	RECT    ir      = { 0, 0, icow, icow };
	RECT    ir      = { 0, 0, 0, 0 };
	HRGN    hRgn    =   CreateRectRgn(0, 0, 0, 0);
	HTHEME  hTheme  =   system::IsOSXPPlus() ? OpenThemeData(hWnd, L"STARTPANEL") : NULL;

	int     types[] = { SPP_USERPANE, SPP_LOGOFF,     SPP_MOREPROGRAMS,
						SPP_PROGLIST, SPP_PLACESLIST, SPP_PROGLISTSEPARATOR,
						SPP_PLACESLISTSEPARATOR,      SPP_MOREPROGRAMSARROW
	};
	SIZE    sizes[SIZEOF(types)];
	RECT    bexts[SIZEOF(types)];
	MARGINS margs[SIZEOF(types)];
	int     t;

	int     parts[] = { SPP_USERPANE, SPP_LOGOFF,     SPP_MOREPROGRAMS,
						SPP_PROGLIST, SPP_PLACESLIST, SPP_PROGLISTSEPARATOR,
						SPP_MOREPROGRAMSARROW
	};
	RECT    rects[SIZEOF(parts)];
	int     p;

	#define GetThemeBkgndExt GetThemeBackgroundExtent

	for( t = 0; t < SIZEOF(types); t++ )
	{
		if( hTheme )
		{
			GetThemePartSize(hTheme, hDC, types[t], 0, &r, TS_TRUE,              &sizes[t]);
//			GetThemePartSize(hTheme, hDC, types[t], 0, &r, TS_DRAW,              &sizes[t]);
			GetThemeMargins (hTheme, hDC, types[t], 0, TMT_CONTENTMARGINS, NULL, &margs[t]);
			GetThemeBkgndExt(hTheme, hDC, types[t], 0, &ir,                      &bexts[t]);
		}
	}

	sizes[4].cx  = bexts[4].right - bexts[4].left + icow; // places list width
	sizes[4].cx += margs[4].cxLeftWidth;
	sizes[4].cx += margs[4].cxRightWidth;

	{
		int ml = 0, mt = 0, mr = 0, mb = 0;

		ml += margs[3].cxLeftWidth;
//		ml += abs(bexts[3].left);

		mt += sizes[0].cy;
		mt += margs[3].cyTopHeight;

		mr += margs[3].cxRightWidth;
		mr += sizes[4].cx;
//		mr += icow;

		mb += sizes[1].cy;
		mb += sizes[2].cy;
		mb += margs[3].cyBottomHeight;

		SetRect(&gPanelMargins, ml, mt, mr, mb);
	}

	int      ub =            sizes[0].cy; // user pane bottom
	int      lt = r.bottom - sizes[1].cy; // logoff top
	int      mt = lt       - sizes[2].cy; // more programs top
	int      pl = r.right  - sizes[4].cx; // places list left

	int upl = 0,  upt = 0,   upr = r.right, upb = ub;       // top row - user pane
	int lol = 0,  lot = lt,  lor = r.right, lob = r.bottom; // bottom row - logoff
	int pll = pl, plt = upb, plr = r.right, plb = lot;      // middle right column - places list
	int mpl = 0,  mpt = mt,  mpr = pll,     mpb = lot;      // next to bottom left column - more programs
	int prl = 0,  prt = upb, prr = pll,     prb = mpt;      // middle left column - program list

	SetRect(&rects[0], upl, upt, upr, upb); // user pane
    SetRect(&rects[1], lol, lot, lor, lob); // logoff
	SetRect(&rects[2], mpl, mpt, mpr, mpb); // more programs
	SetRect(&rects[3], prl, prt, prr, prb); // programs list
	SetRect(&rects[4], pll, plt, plr, plb); // places list
	SetRect(&rects[5], 0,   0,   0,   0);   // programs list separator (at bottom of list)
	SetRect(&rects[6], 0,   0,   0,   0);   // more programs arrow
	SetRect(&rects[7], 0,   0,   0,   0);   // progress bar

#ifdef _DEBUG
	#define SHOWRECTS
#endif

	for( p = 0; p < SIZEOF(parts); p++ )
	{
		if( !IsRectEmpty(&rects[p]) )
		{
			HRGN hTmp;

			if( hTheme )
			{
				GetThemeBackgroundRegion(hTheme, hDC, parts[p], 0, &rects[p], &hTmp);
				CombineRgn(hRgn, hRgn, hTmp, RGN_OR);
				DeleteObject(hTmp);
				DrawThemeBackground(hTheme, hDC, parts[p], 0, &rects[p], &r);
			}
		}

#ifdef SHOWRECTS
		HBRUSH hBrush = CreateSolidBrush(RGB(0, 255, 0));
		FrameRect(hDC, &rects[p], hBrush);
		DeleteObject(hBrush);

		{
			RECT   rect   = { rects[p].left   + margs[p].cxLeftWidth,
							  rects[p].top    + margs[p].cyTopHeight,
							  rects[p].right  - margs[p].cxRightWidth,
							  rects[p].bottom - margs[p].cyBottomHeight };
			HBRUSH hBrush =   CreateSolidBrush(RGB(255, 0, 0));
			FrameRect(hDC, &rect, hBrush);
			DeleteObject(hBrush);
		}
#endif
	}

	{
		int marg  =  (sizes[4].cx   - margs[4].cxLeftWidth - icow - margs[4].cxRightWidth)/2;
		int left  =   rects[4].left + margs[4].cxLeftWidth + marg;
		int top   =   rects[4].top  + margs[4].cyTopHeight;
		int ids[] = { IDI_BUILD, IDI_DISCOVER, IDI_SETTINGS, IDI_HELPME, IDI_ABOUT };

		for( int i = 0; i < SIZEOF(ids); i++ )
		{
			HICON hIcon = (HICON)LoadImage(GetModuleHandle(NULL), MAKEINTRESOURCE(ids[i]), IMAGE_ICON, icow, icow, LR_DEFAULTCOLOR);
			DrawIconEx(hDC, left, top, hIcon, icow, icow, 0, NULL, DI_NORMAL);
			DestroyIcon(hIcon);
			top += icow + 8;
		}
	}

	{
		RECT rect = { rects[0].left   + margs[0].cxLeftWidth,
					  rects[0].top    + margs[0].cyTopHeight,
					  rects[0].right  - margs[0].cxRightWidth,
//					  rects[0].bottom - margs[0].cyBottomHeight };
					  rects[0].bottom };

		tstring ttxt = tstring(APPNAME) + _T(" - ") + sstring::GetDlgItemText(hWnd, IDDRIVE);

		if( hTheme )
		{
			#ifdef _UNICODE
			DrawThemeText(hTheme, hDC, parts[0], 0, ttxt.c_str(), -1, DT_LEFT | DT_SINGLELINE | DT_TOP, 0, &rect);
			#else
			wstring text = system::CharToWChar(ttxt);
			DrawThemeText(hTheme, hDC, parts[0], 0, text.c_str(), -1, DT_LEFT | DT_SINGLELINE | DT_TOP, 0, &rect);
			#endif
		}
	}

	{
		RECT    bext;

		#ifdef _UNICODE
		tstring wtxt = settings::GetMsg(_T("All &Programs"));
		#else
		tstring text = settings::GetMsg(_T("All &Programs"));
		wstring wtxt = system::CharToWChar(text);
		#endif

		DWORD   flgs = DT_LEFT | DT_SINGLELINE | DT_TOP;
		HWND    hLst =   GetDlgItem(hWnd, IDICONS);
		RECT    rect = { rects[3].left   + margs[3].cxLeftWidth,
//						 rects[2].top    + margs[2].cyTopHeight,
						 rects[2].top,
						 rects[2].right  - margs[2].cxRightWidth,
//						 rects[2].bottom - margs[2].cyBottomHeight };
						 rects[2].bottom };

		if( gList.GetItemCount() )
		{
			RECT ri    = gList.GetItemRect(0, LVIR_LABEL);
			rect.left += ri.left;
		}
		else
			rect.left += icow;

		if( hTheme )
		{
			DrawThemeText      (hTheme, hDC, parts[2], 0, wtxt.c_str(), -1, flgs, 0,     &rect);
			GetThemeTextExtent (hTheme, hDC, parts[2], 0, wtxt.c_str(), -1, flgs, &rect, &bext);
		}

		rect.left += bext.left;

		if( hTheme )
			DrawThemeBackground(hTheme, hDC, parts[6], SPS_NORMAL, &rect, &r);
	}

	{
		HWND hPrg =   GetDlgItem(hWnd, IDPROGRESS);
		RECT rect = { rects[1].left   + margs[1].cxLeftWidth    + 3,
					  rects[1].top    + margs[1].cyTopHeight    + 3,
					  rects[1].right  - margs[1].cxRightWidth   - 3,
					  rects[1].bottom - margs[1].cyBottomHeight - 3 };

		if( hPrg )
			SetWindowPos(hPrg, NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_NOACTIVATE | SWP_NOZORDER);
		else
			hPrg = CreateWindowEx(WS_EX_TRANSPARENT, PROGRESS_CLASS, NULL, WS_BORDER | WS_CHILD | WS_VISIBLE, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, hWnd, (HMENU)IDPROGRESS, GetModuleHandle(NULL), NULL);

		SendMessage(hPrg, PBM_SETPOS, gFreePercent, 0);
	}

#ifdef SHOWRECTS
	{
		RECT   rect   = { r.left   + gPanelMargins.left,
						  r.top    + gPanelMargins.top,
						  r.right  - gPanelMargins.right,
						  r.bottom - gPanelMargins.bottom };
		HBRUSH hBrush =   CreateSolidBrush(RGB(0, 0, 255));
		FrameRect(hDC, &rect, hBrush);
		DeleteObject(hBrush);
	}
#endif

	SetWindowRgn(hWnd, hRgn, TRUE);

	if( hTheme )
		CloseThemeData(hTheme);
}
#endif // USETHEMEPANEL

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//#ifdef ERRORLOG
//bool launchPad::Resize(HWND hWnd, WPARAM wParam, LPARAM lParam, profile& log)
//#else
bool launchPad::Resize(HWND hWnd, WPARAM wParam, LPARAM lParam)
//#endif
{
/*	#ifdef ERRORLOG
	static  int i = 0;
	tstring ssect = _T("Resize::") + sstring::Number(++i);
	LPCTSTR sect  = ssect.c_str();

	log.Set(sect, _T("W"), LOWORD(lParam));
	log.Set(sect, _T("H"), HIWORD(lParam));
	#endif*/

	system::ResetMemUsage();

	if( !settings::gIcons ) return false;
	if( !(wParam == SIZE_MAXIMIZED || wParam == SIZE_RESTORED) ) return false;

	bool ret  = false;
	int  ww   = LOWORD(lParam);
	int  wh   = HIWORD(lParam);
	HWND hBar = GetDlgItem(hWnd, IDTOOLS);
	HWND hLst = GetDlgItem(hWnd, IDICONS);
	HWND hDiv = GetDlgItem(hWnd, IDDIVIDER);
	HWND hBtn = settings::gHideBtns ? NULL : FindWindowEx(hWnd, NULL, _T("Button"), NULL);
	RECT rb   = system::WindowRect(hBtn);
	RECT rtb  = system::WindowRect(hBar);
	bool full = hBtn == NULL || hDiv == NULL;
	int  wm   = WNDMARGIN;
	int  tm   = TOPMARGIN;
	int  bm   = BTNMARGIN;
	int  nbm  = full ? 0 : 1;
//	int  w    = ww - 2*wm - nbm*bm - (rb.right-rb.left) - (hDiv == NULL ? 0 : bm);
	int  w    = ww - 2*wm - nbm*bm - (rb.right-rb.left);
	int  h    = wh - 1*tm - 1  *wm;
	int  x    = ww - 1*wm - w;

	int  xl, yl, xd = 0;
//	LPCTSTR  s;

	if( settings::gShowPanel )
	{
		xl = gPanelMargins.left;
		yl = gPanelMargins.top;

		if( hLst )
		{
			static bool first = true;
			if( !first ) return false;

			RECT  vr   = gList.GetViewRect();
			RECT  rw   = system::ClientRect(hWnd);
			int   ni   = gList.GetItemCount();
			int   icos = GetSystemMetrics(SM_CXSMICON);
			int   icol = GetSystemMetrics(SM_CXICON);
			int   icow = settings::gSmallIcon  ? icos : icol;

//			DWORD vs   = gList.ApproxViewRect(-1, -1, -1);
//			SetRect(&vr, 0, 0, LOWORD(vs), HIWORD(vs));

//			w          = vr.right  - vr.left;
//			w          = vr.right  - vr.left    + (settings::gSmallIcon ? 0 : icol);
			w          = vr.right  - vr.left    + icow;
			h          = vr.bottom - vr.top;

			int wcw    = w + gPanelMargins.left + gPanelMargins.right;
			int wch    = h + gPanelMargins.top  + gPanelMargins.bottom;

			ret        = rw.right != wcw || rw.bottom != wch; // need to resize the launchpad window

#ifdef _WINXP
			if( system::IsOSXPPlus() && w > 0 )
			{
				LVTILEVIEWINFO tvi  = { sizeof(tvi), LVTVIM_TILESIZE | LVTVIM_COLUMNS | LVTVIM_LABELMARGIN, LVTVIF_FIXEDSIZE, w, icow+icow/8, 1, 0, 0, 0, 0 };
				gList.SetTileViewInfo(tvi);
				first = false;
			}
#endif
		}
		else
		{
//			w = 140;
//			h = 200;
			w = h = 0;
		}
	}
	else
	{
		if( full )
		{
			/*#ifdef ERRORLOG
			s  = _T("Buttons missing");
			#endif*/
			xl = wm + (hDiv == NULL ? 0 : bm);
			yl = tm;
			xd = wm;
		}
		else
		{
			/*#ifdef ERRORLOG
			s  = _T("Buttons created");
			#endif*/
			xl = x;
//			yl = wm + rtb.bottom - rtb.top;
//			yl = 0  + rtb.bottom - rtb.top;
			yl = tm + rtb.bottom - rtb.top;
			xd = x  - wm;
//			h  = h  - rtb.bottom + rtb.top;
			h  = h  - rtb.bottom + rtb.top + wm;
		}
	}

/*	#ifdef ERRORLOG
	log.Set(sect, _T("State"), s);
	log.Set(sect, _T("ListX"), x);
	log.Set(sect, _T("ListY"), m);
	log.Set(sect, _T("ListW"), w);
	log.Set(sect, _T("ListH"), h);
	#endif*/

	if( hLst ) SetWindowPos(hLst, NULL, xl, yl, w,  h, SWP_NOACTIVATE | SWP_NOZORDER);
	if( hDiv ) SetWindowPos(hDiv, NULL, xd, yl, wm, h, SWP_NOACTIVATE | SWP_NOZORDER);

	if( ret )
	{
		int  wcw = w + gPanelMargins.left + gPanelMargins.right;
		int  wch = h + gPanelMargins.top  + gPanelMargins.bottom;
		RECT wr  = system::WindowRect(hWnd);
		RECT cr  = { 0, 0, wcw, wch };

		AdjustWindowRectEx(&cr, GetWindowLong(hWnd, GWL_STYLE), FALSE, GetWindowLong(hWnd, GWL_EXSTYLE));

		int nww = cr.right  - cr.left;
		int nwh = cr.bottom - cr.top;

		switch( settings::gC )
		{
		case 0: break; // upper-left - nothing to do
		case 1: break; // upper-right
		case 2: break; // lower-left
		case 3: wr.left = wr.right - nww; wr.top = wr.bottom - nwh; break; // lower-right
		}

		SetWindowPos(hWnd, NULL, wr.left, wr.top, nww, nwh, SWP_NOACTIVATE | SWP_NOZORDER);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchPad::SetTray(HWND hWnd, HICON hIcon)
{
	if( gpTray )
	{
		gpTray->DelIcon();
		delete gpTray;
	}

	if( hWnd )
	{
		gpTray = new tray;
		gpTray->SetIcon(hIcon);
		gpTray->SetID  (1);
		gpTray->SetMenu(IDR_MENU, ID_LAUNCHPAD, ID_CLOSE);
		gpTray->SetMsg (WM_TRAY,  WM_DUMMY);
		gpTray->SetTip (WNDTITLE);
		gpTray->SetWnd (hWnd, NULL);
		gpTray->AddIcon();
	}
	else
	{
		gpTray = NULL;
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK launchPad::AboutProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			SetIcon(hDlg);

			if( gpTray )
				gpTray->SetPopup(hDlg);

			#ifdef _UNICODE
			static LPCTSTR version = _T("Unicode - U.S. English locale");
			#else
			static LPCTSTR version = _T("ANSI - U.S. English locale");
			#endif

			SetDlgItemText(hDlg, IDC_VERSION, version);

			dialog::ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDOK:
			case IDCANCEL:
				{
					if( gpTray )
						gpTray->SetPopup(NULL);

					EndDialog(hDlg, wParam);
				}
				break;
			}
		}
		break;
	}

	return FALSE;
}

#endif // LAUNCHPAD

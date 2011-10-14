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
#include "standAlone.h"
#include "eresource.h"
#include "resource.h"
#include "version.h"
#include "system.h"

#include "pipeData.h"

#if _JPEBUILD == 0x00060000
#undef   _TRAYICON
#else
#define  _TRAYICON
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
TCHAR   standAlone::launcher[MAX_PATH];
TCHAR   standAlone::edrv    [_MAX_DRIVE];
TCHAR   standAlone::edir    [_MAX_DIR];
TCHAR   standAlone::efnm    [_MAX_FNAME];
tstring standAlone::exe;
tstring standAlone::jpe;
tstring standAlone::reg;
#if _JPEBUILD < 0x00060000
bool    standAlone::delExe;
bool    standAlone::delJPE;
bool    standAlone::delReg;
#endif
HANDLE  standAlone::hIniMap;
DWORD   standAlone::sIniMap;
HANDLE  standAlone::hRegMap;
runOpts standAlone::ro;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool standAlone::Init(HINSTANCE hInstance)
{
#if _JPEBUILD == 0x00060000
	ro.injector = 1;
#else
	typedef BOOL (__stdcall *tdIsWow64Process)(HANDLE hProcess, PBOOL Wow64Process);
	tdIsWow64Process pIsWow64Process = (tdIsWow64Process)GetProcAddress(GetModuleHandle(_T("kernel32.dll")), "IsWow64Process");
	BOOL             isWow64 = FALSE;

	if( pIsWow64Process && pIsWow64Process(GetCurrentProcess(), &isWow64) && isWow64 )
		ro.injector = 1;
#endif

	LPTSTR  fileName;
	TCHAR   lpath[MAX_PATH], fpath[MAX_PATH], ext[_MAX_EXT];
	tstring base, bdir;
	bool    fnd,  same;

	GetModuleFileName(NULL, launcher, SIZEOF(launcher));

/*#if defined(MINBUILD) && defined(_UNICODE) && defined(_DEBUG)
	extern  tstring   gTestModPath;
	_tcscpy(launcher, gTestModPath.c_str());
#endif*/

	lstrcpy(lpath, launcher);
	_tcslwr(lpath);

	_tsplitpath(lpath, NULL, NULL, efnm, NULL);    // get lowercase-only components
	TCHAR* ports = _tcsstr(efnm, _T("_portable")); // portable launcher suffix?
	_tsplitpath(launcher, edrv, edir, efnm, ext);  // get regular case components
	if( ports ) *ports = _T('\0');                 // strip off portable launcher suffix

	bdir = tstring(edrv) + edir;
	base = bdir          + efnm;
	exe  = base          + _T(".jpe");
	fnd  = system::PathExists(exe);                // does .jpe file exist?
	exe  = fnd  ? exe    : base + ext;             // yes - use it; no - use regular extension
	same = exe == launcher;                        // target file is same as mine?
	exe  = same ? base   + _T(".jpe") : exe;       // yes - back to .jpe; no - use it

	GetFullPathName(exe.c_str(), SIZEOF(fpath), fpath, &fileName);
	_tsplitpath(fpath, edrv, edir, efnm, ext);

	exe     = fpath;
	bdir    = tstring(edrv) + edir;
	base    = bdir          + efnm;
	jpe     = base          + _T("_jauntePE.ini");
	reg     = base          + _T("_registry.reg");
	hIniMap = NULL;
	sIniMap = 0;
	hRegMap = NULL;

	settings::Init(bdir);

	return app::Init(hInstance);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//void standAlone::DoCmdLine(LPSTR cmdLine)
void standAlone::DoCmdLine(LPCTSTR cmdLine)
{
	apps.push_back(exe);
	prms.push_back(_T(""));

//#ifdef _UNICODE
//	cmds.push_back(system::CharToWChar(cmdLine));
//	app::DoCmdLine(cmdLine);
//#else

/*	if( cmdLine && *cmdLine )
		MessageBox(NULL,  cmdLine,            _T("standAlone::DoCmdLine (bef)"), MB_OK);
	else
		MessageBox(NULL, _T("Empty cmdLine"), _T("standAlone::DoCmdLine (bef)"), MB_OK);*/

	if( cmdLine )
	{
		while( *cmdLine && (*cmdLine == _T(' ') || *cmdLine == _T('\t')) )
			cmdLine++;

		if( *cmdLine == _T('"') )
		{
			cmdLine++;

			while( *cmdLine && *cmdLine != _T('"') )
				cmdLine++;

			if( *cmdLine == _T('"') )
				cmdLine++;
		}
		else
		{
			while( *cmdLine && *cmdLine != _T(' ') && *cmdLine != _T('\t') )
				cmdLine++;
		}

		while( *cmdLine && (*cmdLine == _T(' ') || *cmdLine == _T('\t')) )
			cmdLine++;
	}

/*	if( cmdLine && *cmdLine )
		MessageBox(NULL,  cmdLine,            _T("standAlone::DoCmdLine (aft)"), MB_OK);
	else
		MessageBox(NULL, _T("Empty cmdLine"), _T("standAlone::DoCmdLine (aft)"), MB_OK);*/

	cmds.push_back(cmdLine);
	app::DoCmdLine(cmdLine);
//#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void standAlone::Run()
{
	if( apps.size() )
	{
		runOpts runopts; // gets its settings from the singleton settings class defaults

		if( LaunchExes(runopts) )
		{
			if( hIniMap )
				CloseHandle(hIniMap);

			if( hRegMap )
				CloseHandle(hRegMap);
		}
	}

	app::Run();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma comment(lib, "shell32")
#pragma comment(lib, "shlwapi")

#ifdef _TRAYICON
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "tray.h"

static tray*   gpTray    = NULL;
static LPCTSTR gTitleOn  = _T("Left click remove JauntePE runtime usage");
static LPCTSTR gTitleOff = _T("Left click apply JauntePE runtime usage");
static LPCTSTR gTitle    = gTitleOn;

// ----------------------------------------------------------------------------
LRESULT CALLBACK standAlone::TrayWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case ID_LAUNCHPAD:
				{
					bool ret = app::LaunchExes(NULL, ro, ProcessOK);
					gTitle   = gTitle == gTitleOn ? gTitleOff : gTitleOn;

					if( gpTray )
					{
						gpTray->SetTip(gTitle);
						gpTray->ModIcon();
					}
				}
				break;

			case ID_CLOSE:
				{
					DestroyWindow(hWnd);
				}
				break;
			}
		}
		break;

	case WM_DESTROY:
		{
			PostQuitMessage(0);

			if( gpTray )
			{
				gpTray->DelIcon();
				delete gpTray;
				gpTray = NULL;
			}
		}
		break;

	case WM_TRAY:
		{
			if( gpTray )
				gpTray->Callback(wParam, lParam);
		}
		break;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool standAlone::LaunchExes(const runOpts& runopts)
{
	TCHAR dllPath[MAX_PATH], iniRelDir[MAX_PATH];
	bool  ret = false;

	ro     = runopts;
#if _JPEBUILD < 0x00060000
	delExe = false;
	delJPE = false;
	delReg = false;
#endif
	SearchPathEx(DLLFILE, dllPath, ro, iniRelDir);

	dlls.push_back(dllPath);

#ifdef _TIMELAUNCH
	DWORD begTime    = app::TimeFuncTime();
#endif

	GetRunOpts(iniRelDir, ro);

#ifdef _TIMELAUNCH
	app::gGetOptTime = app::TimeFuncTime() - begTime;
#endif

	LaunchPrePost(ro.prePath);

	ret = app::LaunchExes(NULL, ro, ProcessOK);

	if( ret && procs.size() )
	{
#if _JPEBUILD < 0x00060000
		if( delExe || delJPE || delReg )
		{
			system::ResetMemUsage();
			WaitForSingleObject(procs[0], INFINITE);

			if( delReg )
				DeleteFile(reg.c_str());
			if( delJPE )
				DeleteFile(jpe.c_str());
			if( delExe )
				DeleteFile(exe.c_str());

			CloseHandle(procs[0]);
		}
#else
		if( ro.runMonitor )
		{
			system::ResetMemUsage();

			if( ro.runMonitor == 1 )
				WaitForSingleObject(procs[0], INFINITE);
			else
			if( ro.runMonitor == 2 )
			{
				if( !LaunchJobWait(procs[0]) )
					WaitForSingleObject(procs[0], INFINITE);
			}

			CloseHandle(procs[0]);
		}
#endif
		ret = true;
	}

	LaunchPrePost(ro.postPath);

#ifdef _TRAYICON
	if( ret && ro.injectOnly >= 3 )
	{
		static LPCTSTR APPCLASS = APPNAME _T("WndClass");
		HWND   hOld;

		if( (hOld = FindWindow(APPCLASS, NULL)) != NULL )
		{
			SendMessage(hOld, WM_COMMAND, MAKEWPARAM(ID_CLOSE, 0), 0);

			if( ro.injectOnly == 3 )
				system::MsgBox(false, _T("JauntePE runtime usage has been removed."), NULL ,MB_OK, NULL);
		}
		else
		{
			if( ro.injectOnly == 3 )
				system::MsgBox(false, _T("JauntePE runtime usage has been applied."), NULL ,MB_OK, NULL);

			int        smsz  =   GetSystemMetrics(SM_CXSMICON);
			HICON      hIcon =  (HICON)LoadImage(GetModuleHandle(NULL), MAKEINTRESOURCE(IDI_MAINMIN), IMAGE_ICON, smsz, smsz, LR_DEFAULTCOLOR | LR_SHARED);;
			WNDCLASSEX wce   = { sizeof(wce), 0, TrayWndProc, 0, 0, ghInstance, NULL, NULL, NULL, NULL, APPCLASS, hIcon };
			ATOM       atom  =   RegisterClassEx(&wce);
			HWND       hWnd  =   CreateWindow(APPCLASS, NULL, WS_POPUP, 0, 0, 0, 0, NULL, NULL, ghInstance, NULL);

			if( atom && hWnd && hIcon )
			{
				gpTray = new tray;

				if( gpTray )
				{
					gpTray->SetIcon(hIcon);
					gpTray->SetID  (1);
					gpTray->SetMenu(IDR_MENUMIN, ID_LAUNCHPAD, ID_CLOSE);
					gpTray->SetMsg (WM_TRAY,  WM_DUMMY);
					gpTray->SetTip (gTitle);
					gpTray->SetWnd (hWnd, NULL, false);
					gpTray->AddIcon();
				}

				system::ResetMemUsage();

				MSG                msg;
				while( GetMessage(&msg, NULL, 0, 0) )
				{
					TranslateMessage(&msg);
					DispatchMessage (&msg);
				}

				if( gpTray )
				{
					gpTray->DelIcon();
					delete gpTray;
					gpTray = NULL;
				}
			}
			else
			{
				LPVOID msg;
				FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
							  NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
							  (LPTSTR)&msg, 0, NULL);
				system::MsgBox(true, (LPCTSTR)msg, NULL, MB_OK, NULL);
				LocalFree(msg);
			}

			DestroyIcon(hIcon);
		}
	}
#endif

	return ret;
}

// ----------------------------------------------------------------------------
bool standAlone::LaunchJobWait(HANDLE hProcess)
{
	bool   err  = true;
	HANDLE hJob = CreateJobObject(NULL, APPNAME _T("_LaunchJobWait"));

	if( hJob )
	{
		HANDLE hCompPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, 0, 0, 1);

		if( hCompPort )
		{
			JOBOBJECT_ASSOCIATE_COMPLETION_PORT jacp = { 0, hCompPort };

			if( SetInformationJobObject(hJob, JobObjectAssociateCompletionPortInformation, &jacp, sizeof(jacp)) )
			{
				if( AssignProcessToJobObject(hJob, hProcess) )
				{
					DWORD       nbt = 0;
					ULONG_PTR   ck  = 0;
					OVERLAPPED* pO  = NULL;

					while( true )
					{
						if( GetQueuedCompletionStatus(hCompPort, &nbt, &ck, &pO, 500) )
						{
							if( nbt == JOB_OBJECT_MSG_ACTIVE_PROCESS_ZERO )
							{
								err =  false;
								break;
							}
						}
					}
				}
			}

			CloseHandle(hCompPort);

			if( err )
				TerminateJobObject(hJob, 0);
		}

		CloseHandle(hJob);
	}

	return !err;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void standAlone::LaunchPrePost(ctstring& path)
{
	if( path.size() && system::PathExists(path) )
	{
		STARTUPINFO         si;
		PROCESS_INFORMATION pi;
		tstring             cd = system::PathDir(path);

		ZeroMemory(&si,  sizeof(si));
		ZeroMemory(&pi,  sizeof(pi));

		si.cb          = sizeof(si);
		si.dwFlags     = STARTF_USESHOWWINDOW;
		si.wShowWindow = SW_HIDE;

		CreateProcess(path.c_str(), 0, 0, 0, FALSE, 0, 0, cd.c_str(), &si, &pi);

		if( pi.hThread )
			CloseHandle(pi.hThread);

		if( pi.hProcess )
		{
			if( ro.runMonitor == 2 )
			{
				if( !LaunchJobWait(pi.hProcess) )
					WaitForSingleObject(pi.hProcess, INFINITE);
			}
			else
				WaitForSingleObject(pi.hProcess, INFINITE);
			CloseHandle(pi.hProcess);
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void standAlone::ProcessOK(DWORD pid)
{
#if _JPEBUILD < 0x00060000
	ExtractExecutable(pid);
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool standAlone::SearchPathEx(LPCTSTR file, LPTSTR pathOut, runOpts& runopts, LPTSTR iniRelDir)
{
	HMODULE hModule  = GetModuleHandle(NULL);
	HRSRC   hResInfo = FindResource   (hModule, MAKEINTRESOURCE(IDI_MAINMIN), RT_RCDATA);
	HGLOBAL hResData = LoadResource   (hModule, hResInfo);
	DWORD   size     = SizeofResource (hModule, hResInfo);
	VOID*   data     = LockResource   (hResData);

	lstrcpy(pathOut,   edrv);
	lstrcat(pathOut,   edir);
	lstrcpy(iniRelDir, _T("."));

	if( data && size )
	{
		pipeData* pPipeData = (pipeData*)data;

//		runopts.noPlugins   = false;  // there is no pipe data equivalent to this
		runopts.discover    = pPipeData->discovery;
		runopts.useMisc     = pPipeData->redirMisc;
		runopts.useMSI      = pPipeData->redirMSI;
		runopts.useReg      = pPipeData->redirReg;
		runopts.useFS       = pPipeData->redirWFS;
//		runopts.appReg      = true;
//		runopts.appFS       = true;
		runopts.memReg      = pPipeData->memReg;
		runopts.filReg      = pPipeData->filReg;
		runopts.useIcon     = pPipeData->drawIcon;
		runopts.modFrame    = pPipeData->drawFrame;
		runopts.flashDisc   = pPipeData->flashDisc;
		runopts.iconDisc    = pPipeData->iconDisc;
//		runopts.runScr      = true;
//		runopts.exeDir      = true;
		runopts.logRun      = pPipeData->logRunInfo;
//		runopts.injectOnly  = pPipeData->launchApp == false;
		runopts.injectOnly  = pPipeData->launchApp == false ? 1 : 0;
		runopts.pipeOnly    = pPipeData->justPipeDat;
		runopts.regMerge    = pPipeData->regMerge;
		runopts.regIgnDel   = pPipeData->regIgnDel;
		runopts.excAppDir   = pPipeData->excAppDir;
		runopts.wfsMerge    = pPipeData->wfsMerge;
		runopts.stopMRU     = pPipeData->stopMRU;
		runopts.fakeDrvs    = pPipeData->drvFakes;
		runopts.innerCol    = pPipeData->frameInner;
		runopts.outerCol    = pPipeData->frameOuter;

#if PIPEVERS != PIPEVERS5
#ifdef _UNICODE
		runopts.regPath     = system::CharToWChar(pPipeData->regDat);
		runopts.wfsPath     = system::CharToWChar(pPipeData->wfsDat);
		runopts.dllPaths    = _T(""); // there is no pipe data equivalent to this
		#if PIPEVERS != PIPEVERS2
		lstrcatW(pathOut,   system::CharToWChar(pPipeData->regIni).c_str());
		lstrcpyW(iniRelDir, system::CharToWChar(pPipeData->regIni).c_str());
		#else
		lstrcatW(pathOut,   system::CharToWChar(pPipeData->paths+pPipeData->regIni).c_str());
		lstrcpyW(iniRelDir, system::CharToWChar(pPipeData->paths+pPipeData->regIni).c_str());
		#endif
#else
		runopts.regPath     = pPipeData->regDat;
		runopts.wfsPath     = pPipeData->wfsDat;
		runopts.dllPaths    = _T(""); // there is no pipe data equivalent to this
		#if PIPEVERS != PIPEVERS2
		lstrcatA(pathOut,   pPipeData->regIni);
		lstrcpyA(iniRelDir, pPipeData->regIni);
		#else
		lstrcatA(pathOut,   pPipeData->paths+pPipeData->regIni);
		lstrcpyA(iniRelDir, pPipeData->paths+pPipeData->regIni);
		#endif
#endif

#else // PIPEVERS5

#ifdef _UNICODE
		runopts.regPath     = pPipeData->regDat;
		runopts.wfsPath     = pPipeData->wfsDat;
		runopts.dllPaths    = _T(""); // there is no pipe data equivalent to this
		#if PIPEVERS != PIPEVERS2
		lstrcat(pathOut,   pPipeData->regIni);
		lstrcpy(iniRelDir, pPipeData->regIni);
		#else
		lstrcat(pathOut,   pPipeData->paths+pPipeData->regIni);
		lstrcpy(iniRelDir, pPipeData->paths+pPipeData->regIni);
		#endif
#else
		runopts.regPath     = system::WCharToChar(pPipeData->regDat);
		runopts.wfsPath     = system::WCharToChar(pPipeData->wfsDat);
		runopts.dllPaths    = _T(""); // there is no pipe data equivalent to this
		#if PIPEVERS != PIPEVERS2
		lstrcat(pathOut,   system::WCharToChar(pPipeData->regIni).c_str());
		lstrcpy(iniRelDir, system::WCharToChar(pPipeData->regIni).c_str());
		#else
		lstrcat(pathOut,   system::WCharToChar(pPipeData->paths+pPipeData->regIni).c_str());
		lstrcpy(iniRelDir, system::WCharToChar(pPipeData->paths+pPipeData->regIni).c_str());
		#endif
#endif

#endif // PIPEVERS5
	}

//	UnlockResource(hResData);
	FreeResource(hResData);

	lstrcat(pathOut, _T("\\"));
	lstrcat(pathOut, file);

	return system::PathExists(pathOut);
}

#if _JPEBUILD < 0x00060000
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool standAlone::ExtractExecutable(DWORD pid)
{
	int  file = 1;
	bool ret  = eresource::Extract(file++, exe, false, delExe);

	TCHAR     name[32];
	_stprintf(name, DLLNAME _T("%s%lu"), _T("ini"), pid);

	bool imap = hIniMap != NULL;
	bool retj = hIniMap == NULL ? eresource::Extract(file, name, &hIniMap) : true;
	delJPE    = false;
	file++;

	if( imap )
	{
		BYTE* pData = (BYTE*)MapViewOfFile(hIniMap, FILE_MAP_READ, 0, 0, 0);

		if( pData )
		{
			DWORD  size = sIniMap ? sIniMap : *(DWORD*)pData;
			HANDLE hMap = system::CreateInMemoryFile(name, pData+(sIniMap ? 0 : sizeof(DWORD)), size);

			UnmapViewOfFile(pData);
			CloseHandle(hIniMap);

			hIniMap     = NULL;

			if( hMap )
				hIniMap = hMap;
		}
		else
		{
			CloseHandle(hIniMap);
			hIniMap     = NULL;
		}
	}

	if( ro.memReg < 4 )
	{
		eresource::Extract(file++, reg, false, delReg);
	}
	else
	{
		_stprintf(name, DLLNAME _T("%s%lu"), _T("reg"), pid);

		bool retr = eresource::Extract(file++, name, &hRegMap);
		delReg    = false;
	}

	return ret;
}
#endif // _JPEBUILD < 0x00060000

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
enum   jkvType
{
	jkvBool = 0,
	jkvByte,
	jkvColor,
	jkvDword,
	jkvTStr,
};

struct jpeKeyVal
{
	jkvType typ;
	LPCTSTR str;
	void*   val;
};

// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, HANDLE hIniMap, DWORD sizeMap, LPCTSTR iniPath, jpeKeyVal* jkvs, int njkvs);
bool IniExists(ctstring& rpth, tstring& idir, tstring& ipth);

// ----------------------------------------------------------------------------
void standAlone::GetRunOpts(LPCTSTR iniRelDir, runOpts& runopts)
{
	TCHAR cur[MAX_PATH];

	GetCurrentDirectory(SIZEOF(cur), cur);
	SetCurrentDirectory(settings::IniDir().c_str());
	SetCurrentDirectory(iniRelDir);

	tstring iniPath = _T("");
	tstring iniDir  = _T("");
	bool    found   = IniExists(apps[0], iniDir, iniPath) || IniExists(DLLFILE, iniDir, iniPath);
	LPCTSTR profile = iniPath.c_str();

	tstring path          = _T("");
	tstring runtime       = _T("");
	tstring params        = _T("");
	tstring startin       = _T("");
	tstring jperuntime    = _T("");
	tstring jperuntimeini = _T("");
	tstring jperuntimereg = _T("");
	tstring jperuntimewfs = _T("");
	tstring runprepath    = _T("");
	tstring runpostpath   = _T("");
	BYTE    logrun        =  runopts.logRun;
	BYTE    memreg        =  runopts.memReg;
	BYTE    runtype       =  runopts.runType;
	BYTE    runmonitor    =  runopts.runMonitor;
	BYTE    runpriority   =  runopts.runPriority;
	BYTE    injectonly    =  runopts.injectOnly;
	BYTE    injector      =  runopts.injector;
	bool    noplugins     =  runopts.noPlugins;
	bool    pipeonly      =  runopts.pipeOnly;
	bool    usereg        =  runopts.useReg;
	bool    usewfs        =  runopts.useFS;
	bool    appreg        =  runopts.appReg;
	bool    appwfs        =  runopts.appFS;
	bool    prompt        =  false;
	bool    runscr        =  runopts.runScr;
	bool    exedir        =  runopts.exeDir;
	tstring jobini        = _T("");
	bool    memini        =  false;

	static jpeKeyVal jkvs[] =
	{
		jkvBool, _T("AppReg"),        &appreg,
		jkvBool, _T("AppWFS"),        &appwfs,
		jkvBool, _T("ExeDir"),        &exedir,
		jkvByte, _T("InjectOnly"),    &injectonly,
		jkvByte, _T("Injector"),      &injector,
#if   defined(_WIN64)
		jkvTStr, _T("JPERuntime64"),  &jperuntime,
#elif defined(_WIN32)
		jkvTStr, _T("JPERuntime32"),  &jperuntime,
#else
		jkvTStr, _T("JPERuntime"),    &jperuntime,
#endif
		jkvTStr, _T("JPERuntimeIni"), &jperuntimeini,
		jkvTStr, _T("JPERuntimeReg"), &jperuntimereg,
		jkvTStr, _T("JPERuntimeWFS"), &jperuntimewfs,
		jkvByte, _T("Logging"),       &logrun,
		jkvByte, _T("MemRegistry"),   &memreg,
		jkvBool, _T("NoPlugins"),     &noplugins,
		jkvTStr, _T("Params"),        &params,
		jkvTStr, _T("Path"),          &path,
		jkvBool, _T("PipeOnly"),      &pipeonly,
		jkvBool, _T("Prompt"),        &prompt,
		jkvBool, _T("RedirReg"),      &usereg,
		jkvBool, _T("RedirWFS"),      &usewfs,
		jkvTStr, _T("RunPrePath"),    &runprepath,
		jkvTStr, _T("RunPostPath"),   &runpostpath,
		jkvByte, _T("RunMonitor"),    &runmonitor,
		jkvByte, _T("RunPriority"),   &runpriority,
		jkvBool, _T("RunScr"),        &runscr,
		jkvTStr, _T("Runtime"),       &runtime,
		jkvByte, _T("RunType"),       &runtype,
		jkvTStr, _T("StartIn"),       &startin,
		jkvTStr, _T("JobIni"),        &jobini,
		jkvBool, _T("MemIni"),        &memini
	};

	HANDLE hMap = NULL;
	DWORD  sMap = 0;
	bool   rMap = eresource::Extract(2, _T(""), &hMap);
	if(   !rMap )
	{
//		   hMap = system::LoadInMemoryFile(profile, NULL);
		   hMap = system::CreateFileMap(profile, NULL, sMap);
	}

	GetIniSectVals(_T("Launch"), hMap, sMap, profile, jkvs, SIZEOF(jkvs));

	if( path.size() )
	{
		path    = Detokenize(apps[0].c_str(), path);
		path    = system::PathDetokenize(path);
		apps[0] = system::PathRelFileToAbsDir(iniDir, path);
	}

	if( jperuntime.size() )
	{
		jperuntime = Detokenize(apps[0].c_str(), jperuntime);
		jperuntime = system::PathDetokenize(jperuntime);
		dlls[0]    = system::PathRelFileToAbsDir(iniDir, jperuntime);
	}

	if( jperuntimeini.size() )
	{
		jperuntimeini   = Detokenize(apps[0].c_str(), jperuntimeini);
		jperuntimeini   = system::PathDetokenize(jperuntimeini);
		runopts.iniPath = system::PathRelFileToAbsDir(iniDir, jperuntimeini);
	}

	if( jperuntimereg.size() )
	{
		jperuntimereg   = Detokenize(apps[0].c_str(), jperuntimereg);
		jperuntimereg   = system::PathDetokenize(jperuntimereg);
		runopts.regPath = system::PathRelFileToAbsDir(iniDir, jperuntimereg);
	}

	if( jperuntimewfs.size() )
	{
		jperuntimewfs   = Detokenize(apps[0].c_str(), jperuntimewfs);
		jperuntimewfs   = system::PathDetokenize(jperuntimewfs);
		runopts.wfsPath = system::PathRelFileToAbsDir(iniDir, jperuntimewfs);
	}

	if( runtime.size() )
	{
		runtime          = Detokenize(apps[0].c_str(), runtime);
		runtime          = system::PathDetokenize(runtime);
		runopts.dllPaths = runtime;
	}

	if( jobini.size() )
	{
		jobini         = Detokenize(apps[0].c_str(), jobini);
		jobini         = system::PathDetokenize(jobini);
		// WHY NO system::PathRelFileToAbsDir CALL HERE?
		runopts.jobini = jobini;
	}

	if( runprepath.size() )
	{
		runprepath      = Detokenize(apps[0].c_str(), runprepath);
		runprepath      = system::PathDetokenize(runprepath);
		runopts.prePath = system::PathRelFileToAbsDir(iniDir, runprepath);
	}

	if( runpostpath.size() )
	{
		runpostpath      = Detokenize(apps[0].c_str(), runpostpath);
		runpostpath      = system::PathDetokenize(runpostpath);
		runopts.postPath = system::PathRelFileToAbsDir(iniDir, runpostpath);
	}

	if( appreg      != runopts.appReg )      runopts.appReg      = appreg;
	if( appwfs      != runopts.appFS )       runopts.appFS       = appwfs;
	if( exedir      != runopts.exeDir )      runopts.exeDir      = exedir;
	if( injectonly  != runopts.injectOnly )  runopts.injectOnly  = injectonly;
	if( injector    != runopts.injector )    runopts.injector    = injector;
	if( logrun      != runopts.logRun )      runopts.logRun      = logrun;
	if( memreg      != runopts.memReg )      runopts.memReg      = memreg;
	if( noplugins   != runopts.noPlugins )   runopts.noPlugins   = noplugins;
	if( pipeonly    != runopts.pipeOnly )    runopts.pipeOnly    = pipeonly;
//	if( prompt      != runopts.? )           runopts.?           = prompt;
	if( usereg      != runopts.useReg )      runopts.useReg      = usereg;
	if( usewfs      != runopts.useFS )       runopts.useFS       = usewfs;
	if( runscr      != runopts.runScr )      runopts.runScr      = runscr;
	if( runtype     != runopts.runType )     runopts.runType     = runtype;
	if( runmonitor  != runopts.runMonitor )  runopts.runMonitor  = runmonitor;
	if( runpriority != runopts.runPriority ) runopts.runPriority = runpriority;

	if( runopts.injectOnly )
		ro.injector  = 0;

//	if( params.size() )  cmds[0]   = params;
	if( params.size() )
	{
		size_t token = params.find(_T("%1"));

		if( token   == tstring::npos )
			cmds[0]  = params;
		else
			cmds[0]  = params.replace(token, 2, cmds[0]);

		cmds[0] = Detokenize(apps[0].c_str(), cmds[0]);
	}

//	if( startin.size() ) runopts.? = startin;

	if( !runopts.injectOnly )
	{
		bool    usewfs  = runopts.useFS;
		tstring wfspath = runopts.wfsPath;

		jpeKeyVal fsjkvs[] =
		{
			jkvBool, _T("Use"),  &usewfs,
			jkvTStr, _T("Data"), &wfspath
		};

		GetIniSectVals(_T("Filesystem"), hMap, sMap, profile, fsjkvs, SIZEOF(fsjkvs));

		if( usewfs )
		{
			tstring syspath = _T("Windows\\System");
			tstring winpath = _T("Windows");

			jpeKeyVal sfjkvs[] =
			{
				jkvTStr, _T("37"), &syspath,
				jkvTStr, _T("36"), &winpath
			};

			GetIniSectVals(_T("SpecialFolders"), hMap, sMap, profile, sfjkvs, SIZEOF(sfjkvs));

			if( wfspath[wfspath.size()-1] != _T('\\') ) wfspath += _T('\\');

			syspath = wfspath + syspath;
			syspath = Detokenize(apps[0].c_str(), syspath);
			syspath = system::PathDetokenize(syspath);
			syspath = system::PathRelFileToAbsDir(iniDir, syspath);
			runopts.dllPaths  = syspath + _T(";") + runopts.dllPaths;

			winpath = wfspath + winpath;
			winpath = Detokenize(apps[0].c_str(), winpath);
			winpath = system::PathDetokenize(winpath);
			winpath = system::PathRelFileToAbsDir(iniDir, winpath);
			runopts.dllPaths  = winpath + _T(";") + runopts.dllPaths;
		}
	}

	SetCurrentDirectory(cur);

	if( hMap )
	{
		if( memini )
		{
			hIniMap =   hMap;
			sIniMap =   sMap;
		}
		else
			CloseHandle(hMap);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IniExists(ctstring& rpth, tstring& idir, tstring& ipth)
{
	LPTSTR  file;
	TCHAR   fpth[MAX_PATH], drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];

	GetFullPathName(rpth.c_str(), SIZEOF(fpth), fpth, &file);
	_tsplitpath(fpth, drv, dir, fnm, ext);

	tstring iniDir  = tstring(drv) + dir;
	tstring iniPath = iniDir + fnm + _T("_jauntePE.ini");
	bool    ret     = system::PathExists(iniPath);
	idir            = ret ? iniDir  : idir;
	ipth            = ret ? iniPath : ipth;
	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if _JPEBUILD == 0x00060000

tstring GetJauntePE() { return _T(""); }

#else

#include <tlhelp32.h>

bool GetModule2(DWORD pid, LPCTSTR module, MODULEENTRY32& me32);

// ----------------------------------------------------------------------------
tstring GetJauntePE()
{
	TCHAR   pmod[MAX_PATH], ext[_MAX_EXT];
	LPCTSTR iapp = _T("JauntePE.exe");

	MODULEENTRY32  me32;
	PROCESSENTRY32 pe32   = { sizeof(pe32) };
	HANDLE         hpSnap =   CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	bool           gotpid =   Process32First(hpSnap, &pe32) == TRUE;
	tstring        ret;

	while( gotpid )
	{
		_tsplitpath(pe32.szExeFile, NULL, NULL, pmod, ext);
		lstrcat(pmod, ext);

		if( (_tcsicmp(pmod, iapp) == 0) )
		{
			if( GetModule2(pe32.th32ProcessID, pmod, me32) )
			{
				TCHAR       inid[MAX_PATH], dir[_MAX_DIR],  inif[MAX_PATH];
				_tsplitpath(me32.szExePath, inid, dir, NULL, NULL);
				lstrcat    (inid,  dir);
				lstrcat    (inid, _T("Toolbox"));
				lstrcpy    (inif,  inid);
				lstrcat    (inif, _T("\\JauntePE.ini"));

				GetPrivateProfileString(_T("GeneralSettings"), _T("JPEDLLPath"), _T(""), me32.szExePath, SIZEOF(me32.szExePath), inif);

				if( *me32.szExePath )
				{
					ret = me32.szExePath;
					ret = system::PathRelFileToAbsDir(tstring(inid), ret);
					ret = system::PathDetokenize(ret);
				}
			}

			break;
		}

		gotpid = Process32Next(hpSnap, &pe32) == TRUE;
	}

	if( hpSnap != (HANDLE)-1 )
		CloseHandle(hpSnap);

	return ret;
}

// ----------------------------------------------------------------------------
bool GetModule2(DWORD pid, LPCTSTR module, MODULEENTRY32& me32)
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

#endif // _JPEBUILD == 0x00060000

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void DetokenizeInit(LPCTSTR path, LPTSTR pdrv, LPTSTR pdir, LPTSTR pfnm, LPTSTR fdir, LPTSTR base, int bmax)
{
	_tsplitpath (path, pdrv, pdir, pfnm, NULL);
	_sntprintf  (fdir, MAX_PATH, _T("%s%s"), pdrv, pdir);
	fdir[lstrlen(fdir)-1] = _T('\0'); // get rid of trailing slash

	if( *pdrv )
	{
		if( GetDriveType(pdrv) == DRIVE_REMOTE )
		{
			typedef DWORD (__stdcall *tdWNetGetConnection)(LPCTSTR lpLocalName, LPTSTR lpRemoteName, LPDWORD lpnLength);

			DWORD   blen = bmax;
			HMODULE hLib = LoadLibrary(_T("mpr.dll"));
			tdWNetGetConnection pWNetGetConnection = hLib ? (tdWNetGetConnection)GetProcAddress(hLib, "WNetGetConnection" GPASUFFIX) : NULL;

			if( pWNetGetConnection &&
				pWNetGetConnection(pdrv, base, &blen) == NO_ERROR && lstrlen(base) > 2 )
			{
				TCHAR* p = _tcsstr(base+2, _T("\\"));
				if(    p ) *p = _T('\0');
			}

			if( hLib )
				FreeLibrary(hLib);
		}
	}
	else
	if( lstrlen(pdir) > 2 && _tcsnicmp(pdir, _T("\\\\"), 2) == 0 )
	{
		TCHAR* p = _tcsstr  (pdir+2,    _T("\\"));
		if(    p ) _tcsncpy (base, pdir, p-pdir);
		if(    p ) *(base+(p-pdir)) =   _T('\0');
	}

	if( !(*base) )
		lstrcpy(base, pdrv);
}

// ----------------------------------------------------------------------------
tstring standAlone::Detokenize(LPCTSTR app, tstring& str)
{
	static  tstring jpe;
	static  TCHAR   ldrv[_MAX_DRIVE], ldir[_MAX_DIR], lfnm[_MAX_FNAME], sdir[MAX_PATH], sbas[MAX_PATH];
	static  TCHAR   edrv[_MAX_DRIVE], edir[_MAX_DIR], efnm[_MAX_FNAME], adir[MAX_PATH], abas[MAX_PATH];
	static  LPCTSTR jpetok = _T("%jauntePE%");
	static  bool    first  =  true;
	static  bool    check  =  true;

	if( first )
	{
		first = false;
		DetokenizeInit(launcher, ldrv, ldir, lfnm, sdir, sbas, SIZEOF(sbas));
		DetokenizeInit(app,      edrv, edir, efnm, adir, abas, SIZEOF(abas));
	}

	if( check && (str.find(jpetok) != tstring::npos) )
	{
		check = false;
		jpe   = GetJauntePE();
	}

	size_t  l, p;
	static LPCTSTR token[] =
	{
		_T("%launchbase%"), _T("%launchdrive%"), _T("%launchdir%"), _T("%launchname%"),
		_T("%appbase%"),    _T("%appdrive%"),    _T("%appdir"),     _T("%appname%"),
			 jpetok
	};
	LPCTSTR value[] =
	{
		     sbas,               ldrv,                sdir,              lfnm,
			 abas,               edrv,                adir,              efnm,
			 jpe.size() ? jpe.c_str() : NULL
	};

	for( size_t t = 0; t < SIZEOF(token); t++ )
	{
		if( value[t] )
		{
			l = lstrlen(token[t]);
			p = tstring::npos;

			while( (p =  str.find(token[t])) != tstring::npos )
				str.replace(p, l, value[t]);
		}
	}

	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, HANDLE hIniMap, DWORD sizeMap, LPCTSTR iniPath, tstrings& keys, tstrings& vals);

// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, HANDLE hIniMap, DWORD sizeMap, LPCTSTR iniPath, jpeKeyVal* jkvs, int njkvs)
{
	tstrings                                        keys, vals;
	GetIniSectVals(sect, hIniMap, sizeMap, iniPath, keys, vals);

	for( size_t v = 0; v < vals.size(); v++ )
	{
		for( int s = 0; s < njkvs; s++ )
		{
			if( _tcsicmp(keys[v].c_str(), jkvs[s].str) ) continue;

			switch( jkvs[s].typ )
			{
			case jkvBool:  *((bool*)    jkvs[s].val) =                 vals[v] == _T("1"); break;
			case jkvByte:  *((BYTE*)    jkvs[s].val) = (BYTE)    _ttoi(vals[v].c_str());   break;
			case jkvColor: *((COLORREF*)jkvs[s].val) = (COLORREF)_ttol(vals[v].c_str());   break;
			case jkvDword: *((DWORD*)   jkvs[s].val) = (DWORD)   _ttol(vals[v].c_str());   break;
			case jkvTStr:  *((tstring*) jkvs[s].val) =                 vals[v];            break;
			}

			break;
		}
	}
}

// ----------------------------------------------------------------------------
size_t linefnd(LPCSTR beg, LPCSTR end, LPCSTR str, size_t len)
{
	size_t e = end - beg + 1;
	size_t l = (size_t)-1;

	for( size_t b = 0; b < e; b++ )
	{
		if( _memicmp(beg+b, str, len) == 0 )
		{
			if( b == 0 || *(beg+b-1) == _T('\n') )
				l =  b;
			break;
		}
	}

	return l;
}

// ----------------------------------------------------------------------------
size_t linefnd(LPCSTR beg, LPCSTR end, CHAR chr)
{
	size_t e = end - beg + 1;
	size_t l = (size_t)-1;

	for( size_t b = 0; b < e; b++ )
	{
		if( *(beg+b) == chr )
		{
			l = b;
			break;
		}
	}

	return l;
}

// ----------------------------------------------------------------------------
size_t linelen(LPCSTR beg, LPCSTR end)
{
	size_t e  =  end - beg + 1;
	size_t f  =  linefnd(beg, end, '\r');
	return f == (size_t)-1 ? e : f;
}

// ----------------------------------------------------------------------------
astring linestr(LPCSTR beg, LPCSTR end)
{
	astring  s;
	size_t   e = end - beg + 1;
	s.resize(e);
	for( size_t b = 0; b < e; b++ )
		s[b] = *(beg+b);
	return   s;
}

// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, LPCTSTR iniPath, tstrings& keys, tstrings& vals)
{
	DWORD  size = 4096, res;
	TCHAR* data = NULL;

	while( true )
	{
		data  = new TCHAR[size];
		res   = GetPrivateProfileSection(sect, data, size, iniPath);
		if( res <  size-2 ) break;
		delete  [] data;
		size *= 2;
	}

	int    s;
	TCHAR *e, *v, *k = data;

	// from VC win64 tchar.h
	#ifndef _strspnp
	#define _strspnp(_cpc1, _cpc2) ((*((_cpc1)+strspn(_cpc1,_cpc2))) ? ((_cpc1)+strspn(_cpc1,_cpc2)) : NULL)
	#endif

	while( *k )
	{
		s = lstrlen(k);

		if( (e = _tcschr(k, _T('='))) && (v = _tcsspnp(e+1, _T(" \t"))) && *v )
		{
			*e = _T('\0');
			keys.push_back(k);
			vals.push_back(v);
		}

		k += s + 1;
	}

	delete [] data;
}

// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, HANDLE hIniMap, DWORD sizeMap, LPCTSTR iniPath, tstrings& keys, tstrings& vals)
{
	if( !hIniMap )
	{
		GetIniSectVals(sect, iniPath, keys, vals);
		return;
	}

	BYTE* pData =  (BYTE*)MapViewOfFile(hIniMap, FILE_MAP_READ, 0, 0, 0);
	if(  !pData )   return;
	DWORD sData =   sizeMap;
	if(  !sData )   sData = *(DWORD*)pData;
	if(  !sData ) { UnmapViewOfFile (pData); return; }

#ifdef _UNICODE
	astring asect = "[" + system::WCharToChar(sect) + "]";
#else
	astring asect = "[" + astring(sect)             + "]";
#endif
	LPCSTR  ssect = asect.c_str();
	LPCSTR  text  = (LPCSTR)pData + (sizeMap ? 0 : sizeof(DWORD));
	LPCSTR  tend  = text  + sData - 1;
	size_t  slen  = asect.size();
	size_t  e     = sData - slen;
	size_t  b     = linefnd(text, tend, ssect, slen);

	if( b != (size_t)-1 )
	{
		size_t  eq;
		astring k, v;
		size_t  l  = linelen(text+b, tend);
		b         += l + 2;
		e          = sData;

		while( b < e )
		{
			l = linelen(text+b,  tend);
			if( text[b] == '[' ) break;
			if( text[b] != ';' && (eq = linefnd(text+b, text+b+l-1, '=')) != (size_t)-1 )
			{
				k = linestr(text+b,      text+b+eq-1);
				v = linestr(text+b+eq+1, text+b+l -1);

				#ifdef _UNICODE
				keys.push_back(system::CharToWChar(k));
				vals.push_back(system::CharToWChar(v));
				#else
				keys.push_back(k);
				vals.push_back(v);
				#endif
			}

			b += l + 2;
		}
	}

	UnmapViewOfFile(pData);

/*	{
		TCHAR   nbr[16];
		tstring msg;

		msg += tstring(_itot(keys.size(), nbr, 10)) + _T(" keys and ");
		msg += tstring(_itot(vals.size(), nbr, 10)) + _T(" vals found for ini section ");
		msg += tstring(sect)                        + _T(":\n\n");

		if( keys.size() == vals.size() )
		{
			for( size_t k = 0; k < keys.size(); k++ )
			{
				msg += keys[k] + _T("=") + vals[k] + _T("\n");
			}
		}

		system::MsgBox(false, msg);
	}*/
}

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
#include "discovery.h"
#include "eresource.h"
#include "resource.h"
#include "registry.h"
#include "graphics.h"
#include "version.h"
#include "config.h"
#include "dialog.h"
#include "locale.h"
#include "string.h"
#include "shell.h"
#include "path.h"
#include "help.h"
#include "main.h"
#include "zip.h"

#include <shlobj.h>
#include <shlwapi.h>
#include <uxtheme.h>

#pragma  comment(lib,    "comctl32")
#pragma  comment(lib,    "comdlg32")
#pragma  comment(lib,    "shell32")
#pragma  comment(lib,    "shlwapi")
#pragma  comment(lib,    "uxtheme")
#if _MSC_VER == 1200
#pragma  comment(lib,    "delayimp")
#pragma  comment(linker, "/DELAYLOAD:comdlg32.dll")
#pragma  comment(linker, "/DELAYLOAD:shell32.dll")
#pragma  comment(linker, "/DELAYLOAD:shlwapi.dll")
#pragma  comment(linker, "/DELAYLOAD:uxtheme.dll")
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void     LoadProps(props& _props, bool all);
void     StorProps(props& _props);

uint     ErrorMsg(HWND hDlg, ctstring& txt, ctstring& add, uint type=MB_OK | MB_ICONINFORMATION);
void     SetTextModeText(ctstring& textMode, ctstring& locale, bool apply);

BOOL     CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
DWORD    WINAPI   PFSDirChngsFunc(LPVOID pParam);

#define  PAGECTRLID      _T("PageCtrlID")
#define  SCROLLBTNPUSHED _T("ScrollBtnPushed")

#define  JPE_USER_DATA    0x4A504531
#define  WM_APP_APPINIT  (WM_APP+1)
#define  WM_APP_COMMAND  (WM_APP+2)
#define  WM_APP_LVRENAME (WM_APP+3)

props    gProps;
runtime  gRuntime;
tstrings gWndTxts;
keyvals  gStrings;
keyvals  gLocales;
keyvals  gHelpers;
HANDLE   ghPFSDirChgs = NULL;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR  cmdLine, int showCmd)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR cmdLine, int showCmd)
#endif
{
	InitCommonControls();

//	Test();

	tchar modpth[MAX_PATH], moddrv[_MAX_DRIVE], moddir[_MAX_DIR], modfnm[_MAX_FNAME], modext[_MAX_EXT];

	GetModuleFileName(NULL, modpth, SIZEOF(modpth));

	string::split(modpth, moddrv, moddir, modfnm, modext);

	gRuntime.hModule   =  GetModuleHandle(NULL);
	gRuntime.appname   =  JPEAPPNM;
	gRuntime.hFntApps  =  NULL;
	gRuntime.hFntCfgs  =  NULL;
	gRuntime.cfRegDrop =  RegisterClipboardFormat(JPEAPPNM _T("_CBFormat"));

	gRuntime.apptitl   =  gRuntime.appname;
	gRuntime.profIni   = _T("JauntePE.cfg");
	gRuntime.pkgsz64   =  0;

	HWND    hMine      =  FindWindow(_T("#32770"), gRuntime.apptitl.c_str());
	tstring muname     =  gRuntime.appname + _T("_OneInstance");
	HANDLE  hMutex     =  CreateMutex(NULL, TRUE, muname.c_str());
	bool    twoinst    =  hMutex && GetLastError() == ERROR_ALREADY_EXISTS;

	if( !hMine && twoinst )
	{
		CloseHandle(hMutex);

		HWND   hDBox = NULL;
		while( hDBox = FindWindowEx(NULL, hDBox, _T("#32770"), NULL) )
		{
			tstring text = main::GetWndText(hDBox);

			if( text.find(gRuntime.apptitl) != tstring::npos )
			{
				if( GetWindowLong(hDBox, GWL_USERDATA) == JPE_USER_DATA )
				{
					hMine = hDBox;
					break;
				}
			}
		}
	}

	if( hMine )
	{
		ShowWindow(hMine, SW_RESTORE);
		SetForegroundWindow(hMine);
		return 0;
	}

#ifdef _DEBUG
	tchar   cdir[MAX_PATH];
	GetCurrentDirectory(SIZEOF(cdir), cdir);
	_tcscat(cdir, CHILDDIR);
	string::split(cdir, moddrv, moddir, NULL, NULL);
#endif

	moddir[_tcslen(moddir)-1] = _T('\0');

	gRuntime.dir     = tstring(moddrv) + moddir;
	gRuntime.profile = gRuntime.dir    + _T("\\Toolbox\\") +  gRuntime.profIni;

	gRuntime.wrkpath = gRuntime.dir    + _T("\\Toolbox\\") + _T("Quickie");
#ifdef _DEBUG
	gProps.locale    = locale::GetLocale(MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH));
#else
	gProps.locale    = locale::GetLocale();
#endif

	SetCurrentDirectory(gRuntime.dir.c_str());

	LoadProps(gProps, true);

	MSG    msg;
	HWND   hDlg   = CreateDialogParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW), NULL, MainNewDlgProc, NULL);
	HACCEL hAccel = LoadAccelerators (gRuntime.hModule, MAKEINTRESOURCE(IDR_ACCEL));

	if( hDlg )
	{
		DWORD tid;
		bool  xlate;
		HWND  hFocus;

		SetWindowLong(hDlg, GWL_USERDATA, JPE_USER_DATA);

		ghPFSDirChgs = CreateEvent(NULL, TRUE, FALSE, JPEAPPNM _T("PFSDirChgs"));
		CloseHandle(CreateThread(NULL, 0, PFSDirChngsFunc, hDlg, 0, &tid));

		while( GetMessage(&msg, NULL, NULL, NULL) )
		{
			hFocus = GetFocus();
			xlate  = hFocus == hDlg || GetParent(hFocus) == hDlg;

			if( !(xlate && TranslateAccelerator(hDlg, hAccel, &msg)) )
			{
				if( !(IsWindow(hDlg) && IsDialogMessage(hDlg, &msg)) )
				{
					TranslateMessage(&msg);
					DispatchMessage (&msg);
				}
			}
		}
	}

	CloseHandle(hMutex);
	StorProps(gProps);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadProps(props& _props, bool all)
{
	if( path::Exists(gRuntime.profile) )
	{
		props   loaded  = _props;
		LPCTSTR profile = gRuntime.profile.c_str();

		jpeKeyVal jkvgs[] =
		{
			jkvTStr, _T("TextMode"), &loaded.textMode,
			jkvTStr, _T("HTMLPath"), &loaded.htmPath,
			jkvTStr, _T("Locale"),   &loaded.locale,
		};
		jpeKeyVal jkvqs[] =
		{
			jkvTStr, _T("Config"),   &loaded.config,
		};

		main::GetIniSectVals(_T("GeneralSettings"), NULL, 0, profile, jkvgs, SIZEOF(jkvgs));
		main::GetIniSectVals(_T("QuickieSettings"), NULL, 0, profile, jkvqs, SIZEOF(jkvqs));

		main::Detokenize(loaded.htmPath, profile);

		loaded.htmPath = path::RelPathToAbs(gRuntime.dir, loaded.htmPath);

		if( all )
		{
			SetTextModeText(loaded.textMode, loaded.locale, false);
		}

		{
			tstrings                                              keys, vals;
			main::GetIniSectVals(_T("Recents"), NULL, 0, profile, keys, vals);

			for( size_t r = 0; r < keys.size(); r++ )
			{
				vals[r] = path::RelPathToAbs(gRuntime.dir, vals[r]);
				loaded.recents.push_back(vals[r]);
			}
		}

		_props = loaded;
	}
}

// ----------------------------------------------------------------------------
void StorProps(props& _props)
{
	LPCTSTR profile = gRuntime.profile.c_str();

	WritePrivateProfileString(_T("GeneralSettings"), _T("Locale"), _props.locale.c_str(), profile);
	WritePrivateProfileString(_T("Recents"), NULL, NULL, profile); // clear the list first

	for( size_t r = 0; r < _props.recents.size(); r++ )
	{
		tstring pini = gRuntime.dir + _T("\\dummy");
		tstring path = path::AbsToRelDir(pini, _props.recents[r]);
		tstring pkey = string::totstr((int)r+1);

		WritePrivateProfileString(_T("Recents"), pkey.c_str(), path.c_str(), profile);
	}

/*	props     loaded;
	LoadProps(loaded, false);

//	if( _props.reuseApp == false )
//	if( _props.reuseApp == false && _props.lastQwk.size() == 0 )
	if( _props.reuseApp == false )
	{
		_props.lastApp  = _T("");
		_props.lastQwk  = _T("");
	}

	if( loaded != _props )
	{
		if( _props.lastApp.size() )
		{
			_props.lastApp = path::AbsToRelFile(gRuntime.profile, _props.lastApp);
			main::Tokenize(_props.lastApp, profile);
		}

		tstring str;
		tstring eqs = _T("="),  yes = _T("1"), no = _T("0"), mbe = _T("2");
		tchar   eol = _T('\n'), eos = _T('\0');

		str += _T("Config")      + eqs +  _props.config                 + eol;
		str += _T("NoPrompts")   + eqs + (_props.noPrompts  ? yes : no) + eol;
		str += _T("DelInsts")    + eqs + (_props.delInsts   ? yes : no) + eol;
		str += _T("UPXApps")     + eqs + (_props.upxApps    ? yes : no) + eol;
		str += _T("OptStartup")  + eqs + (_props.optStartup ? yes : no) + eol;
		str += _T("StoreCfg")    + eqs + (_props.storeCfg   ? yes : no) + eol;
		str += _T("BestFit")     + eqs + (_props.bestFit    ? yes : no) + eol;
		str += _T("ExcTemp")     + eqs + (_props.excTemp    ? yes : no) + eol;
		str += _T("ReuseApp")    + eqs + (_props.reuseApp   ? yes : no) + eol;
		str += _T("UseDefault")  + eqs + (_props.useDefault ? yes : no) + eol;
		str += _T("LastApp")     + eqs +  _props.lastApp                + eol;
		str += _T("LastQuickie") + eqs +  _props.lastQwk                + eol;
		str += eol;

		int     len = str.size();
		tchar*  kvs = new tchar[len+1];
		_tcscpy(kvs,  str.c_str());
		LPTSTR  chr = kvs - 1;

		while( chr = _tcschr(++chr, eol) )
			*chr = eos;

		WritePrivateProfileSection(_T("QuickieSettings"), kvs, profile);

		delete [] kvs;
	}*/
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Test()
{
	tchar     path[] = _T("C:\\Users\\me\\Desktop\\test.bat"),  exep[1024] = _T(""), fext[] = _T(".cmd");
//	tchar     path[] = _T("C:\\Users\\me\\Desktop\\test.cmd"),  exep[1024] = _T(""), fext[] = _T(".cmd");
//	tchar     path[] = _T("C:\\Users\\me\\Desktop\\test.exe"),  exep[1024] = _T(""), fext[] = _T(".exe");
//	tchar     path[] = _T("C:\\Users\\me\\Desktop\\test.htm"),  exep[1024] = _T(""), fext[] = _T(".htm");
//	tchar     path[] = _T("C:\\Users\\me\\Desktop\\test.html"), exep[1024] = _T(""), fext[] = _T(".html");
//	tchar     path[] = _T("C:\\Users\\me\\Desktop\\test.txt"),  exep[1024] = _T(""), fext[] = _T(".txt");
//	HINSTANCE hInst  =  FindExecutable(path, 0, exep);
	DWORD     size   =  SIZEOF(exep);
	HRESULT   hres   =  AssocQueryString(ASSOCF_INIT_DEFAULTTOSTAR | ASSOCF_VERIFY | ASSOCF_NOFIXUPS, ASSOCSTR_EXECUTABLE, fext, _T("open"), exep, &size);
	DWORD     type   =  0;
	bool      okay   =  true;

	if( hres != S_OK || _tcscmp(exep, _T("%1")) == 0 )
	{
		*exep           = _T('\0');
		HINSTANCE hInst =  FindExecutable(path, 0, exep);
	}

	if( type = SHGetFileInfo(exep, 0, 0, 0, SHGFI_EXETYPE) )
	{
		if( HIWORD(type) ) // windows executable check if it's 32 bit
		{
			type = 0;
			if( !GetBinaryType(exep, &type) )                        okay = false;
			if( type != SCS_32BIT_BINARY && type != SCS_WOW_BINARY ) okay = false;
		}
		else
		{
			tstring fext = string::split(exep, false, false, false, true);

			if( _tcsicmp(fext.c_str(), _T(".cmd")) == 0 || _tcsicmp(fext.c_str(), _T(".bat")) == 0 )
			{
				tchar cexe[1024] = _T("");

				if( GetEnvironmentVariable(_T("ComSpec"), cexe, SIZEOF(cexe)) && *cexe )
					MessageBox(NULL, cexe, _T("ComSpec"), MB_OK);

				if( GetSystemDirectory(cexe, SIZEOF(cexe)) )
				{
					_tcscat(cexe, _T("\\cmd.exe"));

					type = 0;
					if( !GetBinaryType(cexe, &type) )                        okay = false;
					if( type != SCS_32BIT_BINARY && type != SCS_WOW_BINARY ) okay = false;
				}
				else
					okay = false;
			}
		}

		if( okay )
		{
			STARTUPINFO         si = { sizeof(si), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			PROCESS_INFORMATION pi = { 0, 0, 0, 0 };
			si.dwFlags             =   STARTF_USESHOWWINDOW;
			si.wShowWindow         =   SW_HIDE;

			okay = CreateProcess(exep, 0, 0, 0, FALSE, CREATE_SUSPENDED | CREATE_SEPARATE_WOW_VDM, 0, 0, &si, &pi) == TRUE;

			if( pi.hProcess )
				TerminateProcess(pi.hProcess, 0);

			CloseHandle(pi.hThread);
			CloseHandle(pi.hProcess);

			if( okay )
			{
				tstring msg = tstring(exep) + _T(" was successfully started suspended.");
				MessageBox(NULL, msg.c_str(), JPEAPPNM, MB_OK);
			}
			else
			{
				tstring msg = tstring(exep) + _T(" could not be started suspended.");
				MessageBox(NULL, msg.c_str(), JPEAPPNM, MB_OK);
			}
		}
		else
		{
			tstring msg = tstring(exep) + _T(" cannot be portablized by ") JPEAPPNM + _T(".");
			MessageBox(NULL, msg.c_str(), JPEAPPNM, MB_OK);
		}
	}
	else
	{
		tstring msg = tstring(exep) + _T(" is not an executable.");
		MessageBox(NULL, msg.c_str(), JPEAPPNM, MB_OK);
	}
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <afxres.h>

// ----------------------------------------------------------------------------
struct pkgApp
{
	int     type; // 0 = install, 1 = in-package, 2 = out-of-package
	tstring path;
};

// ----------------------------------------------------------------------------
struct pkgData
{
	int     prevPage;
	int     appDataIsoCmd;
	int     appDataIgnCmd;
	int     usrDataIsoCmd;
	int     usrDataIgnCmd;
	tstring name;
};

// ----------------------------------------------------------------------------
struct pkgDocs
{
	tstrings paths;
};

// ----------------------------------------------------------------------------
struct pkgFont
{
	tstrings paths;
};

// ----------------------------------------------------------------------------
struct pkgLauncher
{
	bool operator ==(const pkgLauncher& p) const
	{
		return name == p.name && lexe == p.lexe && apath == p.apath && parms == p.parms && paths == p.paths &&
			   priority == p.priority && wtype == p.wtype && ltype == p.ltype && vers == p.vers;
	}

	bool operator !=(const pkgLauncher& p) const
	{
		return name != p.name || lexe != p.lexe || apath != p.apath || parms != p.parms || paths != p.paths ||
			   priority != p.priority || wtype != p.wtype || ltype != p.ltype || vers != p.vers;
	}

	tstring name;
	tstring lexe;
	tstring apath; // same as pkgApp::path
	tstring parms;
	tstring paths;
	int     priority;
	int     wtype;
	int     ltype; // same as pkgApp::type
	int     vers;
};

// ----------------------------------------------------------------------------
struct regDWORD
{
	tstring name;
	DWORD   data;
};
// ----------------------------------------------------------------------------
struct regMultiSz
{
	tstring  name;
	tstrings data;
};

// ----------------------------------------------------------------------------
struct regString
{
	ulong   type;
	tstring name;
	tstring data;
};

// ----------------------------------------------------------------------------
struct runAppData
{
	HWND    hDlg;   // the app's main window
	HWND    hFocus; // the window the popup message window sets as its parent
	HWND    hMsg;   // the popup message window
	tstring launch; // path to the app launcher to run
	tstring parms;  // parameters passed to the app launcher
	bool    unpkgd; // true if the launcher is in the working storage folder
	bool    quit;   // app sets this to true to terminate the running apps
	int     rc;     // high level return code - 0 is for a good run
	DWORD   le;     // last error for failed api call (when rc > 1)
};

// ----------------------------------------------------------------------------
struct DROPREGS
{
	DWORD pPaths;  // offset to sz-delimited paths list (first path is to portable registry - null if system's)
	BOOL  ucPaths; // TRUE indicates Unicode paths, otherwise ANSI
};

// ----------------------------------------------------------------------------
class CritSect
{
public:
	 CritSect()   { InitializeCriticalSection(&m_cs); }
	~CritSect()   { DeleteCriticalSection    (&m_cs); }

	void Lock()   { EnterCriticalSection     (&m_cs); }
	void Unlock() { LeaveCriticalSection     (&m_cs); }

private:
	CRITICAL_SECTION m_cs;
};

/*
// ----------------------------------------------------------------------------
class JPEBrowser
{
public:
	JPEBrowser()
	 {
		 pDSKSF = NULL;
		 pJPESF = NULL;
		 pJPESB = NULL;
		 pJPESV = NULL;
		 hJPESV = NULL;
	 }

	~JPEBrowser()
	{
		CloseBrowser();
	}

	void ShowBrowser(HWND hWnd)
	{
		SHGetDesktopFolder(&pDSKSF);

		if( pDSKSF )
		{
			ULONG       stupidMS;
			ITEMIDLIST* pIDL   = NULL;
			tstring     jpedir = gRuntime.wrkpath + _T("\\JPE");

			pDSKSF->ParseDisplayName(NULL, NULL, (LPOLESTR)jpedir.c_str(), &stupidMS, &pIDL, NULL);

			if( pIDL )
			{
//				pDSKSF->BindToObject(pIDL, NULL, IID_IShellBrowser, (void**)&pJPESB);
				pDSKSF->BindToObject(pIDL, NULL, IID_IShellFolder,  (void**)&pJPESF);

				if( pJPESB && pJPESF )
				{
					pJPESF->CreateViewObject(hWnd, IID_IShellView, (void**)&pJPESV);

					if( pJPESV )
					{
						RECT           r;
						FOLDERSETTINGS fs = { FVM_ICON, FWF_AUTOARRANGE };

						pJPESV->CreateViewWindow(NULL, &fs, pJPESB, &r, &hJPESV);
					}
				}
			}
		}
	}

	void CloseBrowser()
	{
		if( pJPESV )
		{
			pJPESV->DestroyViewWindow();
			pJPESV = NULL;
		}
		if( pJPESV )
		{
			pJPESV->Release();
			pJPESV = NULL;
		}
		if( pJPESB )
		{
			pJPESB->Release();
			pJPESB = NULL;
		}
		if( pJPESF )
		{
			pJPESF->Release();
			pJPESF = NULL;
		}
		if( pDSKSF )
		{
			pDSKSF->Release();
			pDSKSF = NULL;
		}
	}

private:
	IShellFolder*  pDSKSF;
	IShellFolder*  pJPESF;
	IShellBrowser* pJPESB;
	IShellView*    pJPESV;
	HWND           hJPESV;
};*/

// ----------------------------------------------------------------------------
#define CURPACKAGVERS     4
#define CURLAUNCHVERS     1

#define GOBACKLABEL      _T(" ..")

#define LVFF_FANCY_DRAW
#define LVFF_FANCY_EDIT   0x10000000
#define LVFF_FANCY_ERROR  0x20000000
#define LVFF_FANCY_BOLD   0x40000000
#define LVFF_FANCY_HEADER 0x80000000
#define LVFF_FANCY_MASK   0xF0000000

#define LVREG_DEFAULT     0x10000000

#define OVLMERGEDINC      2
#define OVLMERGEDEXC      3
#define OVLINCLUDED       4
#define OVLEXCLUDED       5
#define NUMOVLAYS         5

#define POPUPNEW          0
#define POPUPOPEN         1
#define POPUPADD          2
#define POPUPAPPS         3
#define POPUPPFSROOT      4
#define POPUPPFSAPP       5
#define POPUPPFSDOC       6
#define POPUPPFSDIR       7
#define POPUPREGROOT      8
#define POPUPREGKEY       9
#define POPUPREGVAL       10

#define SetDlgItemPath    PathSetDlgItemPath

#define TABPACKAGE        0
#define TABLAUNCHER       1
#define TABCONTENTS       2
#define TABREGISTRY       3

// ----------------------------------------------------------------------------
void    MainInit(HWND hDlg);
BOOL    MainCommand(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl);
BOOL    MainNotify(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL    MainNotifyApps(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL    MainNotifyContents(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL    MainNotifyRegistry(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL    MainNotifySettings(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
void    MainUpdateLocale(HWND hDlg);
bool    AddApp(HWND hDlg, int ans, LPCTSTR apppath);
void    AddAppsList(HWND hDlg, ctstring& path, int group, ctstring& cbld);
bool    AddDocs(HWND hDlg, ctstrings& paths);
bool    AddDocDirs(HWND hDlg, tstrings& paths);
bool    AddFonts(HWND hDlg, ctstrings& paths);
bool    AddLauncher(HWND hDlg, ctstring& path, bool installer, bool packaged, bool nooverride, tstring& jplRetPath);
void    AddRecent(ctstring& path);
void    ChgLauncher(ctstring& jplfrpath, ctstring& jpltopath, ctstring& appexpath, ctstring& name, bool install, bool nooverride);
void    ChgLauncherName(ctstring& launchpath, ctstring& name, bool namechk);
void    ClearWFSLists();
bool    ClearWork(HWND hDlg, bool save, bool exit, int appDataIsoCmd=0, int appDataIgnCmd=0, int usrDataIsoCmd=0, int usrDataIgnCmd=0);
void    ContentsLockBeg();
void    ContentsLockEnd();
tstring ContentsDirGet();
void    ContentsDirSet(ctstring& path);
tstring ContentsRegGet(HKEY& hKey, tstring& hKeystr);
void    ContentsRegSet(HKEY  hKey, ctstring& path);
bool    CopyDroppedFiles(HWND hList, HDROP hDrop);
bool    ExtractZip(HWND hDlg, ctstring& path);
bool    GetAppInPkg(HWND hDlg, tstring& path);
bool    GetAppInstall(HWND hDlg, tstring& path, bool& iszip);
bool    GetAppLauncher(HWND hDlg, tstring& path);
bool    GetAppOutPkg(HWND hDlg, tstring& path);
bool    GetDirOutPkg(HWND hDlg, tstring& path);
bool    GetDocs(HWND hDlg, tstrings& paths);
bool    GetDocDirs(HWND hDlg, tstrings& paths);
bool    GetFonts(HWND hDlg, tstrings& paths);
bool    GetLauncherCfg(ctstring& lpth, pkgLauncher& settings);
//bool  GetLauncherCfg(ctstring& lpth, int& type, int& vers, tstring& apth);
int64   GetPkgsSize(HWND hDlg, bool show);
tstring GetJPESpecialFolder(int folder);
//bool    IsBinaryJPEReg(ctstring& path, HWND hDlg=NULL);
bool    IsKeyIncluded(ctstring& path);
bool    IsKeyMerged(ctstring& path);
bool    IsPathIncluded(ctstring& path);
bool    IsPathMerged(ctstring& path);
bool    IsRuntimeOkay(HWND hDlg=NULL);
void    LoadCfgWFS();
bool    MergeCfg(ctstring& fromCfg, ctstring& toCfg, ctstring& comboSect);
void    NewPkg(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd, bool addapp, LPCTSTR name);
bool    NewWorkSetup(int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd);
void    RemoveRecent(ctstring& path);
void    RunApp(HWND hDlg, HWND hFocus, int item, HDROP     hDrop);
void    RunApp(HWND hDlg, HWND hFocus, int item, ctstring& parms);
bool    RunAppWatch(runAppData& rad);
bool    RunAppWatchJob(HWND hDlg, HWND hMsg, ctstring& launch, ctstring& parms, bool unpkgd, const bool& quit, int& rc, DWORD& le);
bool    SavePkg(HWND hDlg, ctstring& wrkdir, ctstring& pkgdir, bool dellaunchs, bool saveJPE);
bool    SavePkgAs(HWND hDlg, ctstring& wrkdir);
bool    SavePkgPrompted(HWND hDlg, ctstring& wrkdir);
int     SelApp (HWND hDlg, ctstring& path);
void    SelApp (HWND hDlg, int item);
void    SelItem(HWND hLV,  int item);
void    SelPFS (HWND hDlg, int item);
void    SelReg (HWND hDlg, int item);
void    SetAppsList(HWND hDlg, LPCTSTR path=NULL, LPCTSTR name=NULL);
void    SetCfgsList(HWND hDlg, int tab=-1, bool szonly=false);
int     SetCfgsListLine(HWND hCfgs, LVITEM& lvi, LPCTSTR col1, LPCTSTR col2, LPARAM lParam, bool tabbed, bool wrap1);
void    SetHelpText(HWND hDlg, int id);
bool    SetLauncherCfg(HWND hDlg, ctstring& lpth, const pkgLauncher& settings, tstring& jplRetPath);
void    SetRecentsMenu(HMENU hPopup);
void    SetRegCurr(HKEY hKey, ctstring& path);
void    SetTitle(HWND hDlg, bool chgd, bool chgdjpe=true);
void    SetWFSCurr(ctstring& path);

// ----------------------------------------------------------------------------
DWORD   WINAPI   RunAppWatchFunc(LPVOID pParam);

LRESULT CALLBACK AppsListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DataListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RegrListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL    CALLBACK AboutDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK LaunchDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK PackageDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK PrefsDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK PrefsCLDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK RunAppDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL    CALLBACK AddBeg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp9DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp7DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp8DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddAp31DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddApp6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddDat1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddDat2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddDat3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AddFnt1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL    CALLBACK NewPkg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK NewPkg2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK NewPkg3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK NewPkg4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK NewPkg5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK NewPkg6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL    CALLBACK WizardDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK BasicDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
int     CALLBACK PropSheetProc (HWND hDlg, UINT uMsg, LPARAM lParam);

BOOL    CALLBACK EditDWORDDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK EditMultiSzDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK EditStringDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
//JPEBrowser gJPEBrowser;
CritSect   gContents;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret =  FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			GetPkgsSize(hDlg, false);
			MainInit(hDlg);

			dlg::Init(gRuntime.hModule, gRuntime.appname);

			dlg::Init(NULL);
			dlg::SetIcon(hDlg, IDI_MAIN, 0);

			SetTimer(hDlg, 0, 1000, NULL);

			ret = TRUE;

			if( !main::IsNTBased() || !main::Is2KPlus() )
			{
				ErrorMsg(hDlg, JPEAPPNM _T(" 0.6.0 only supports MS Windows 2000 or newer."), _T(""));
				DestroyWindow(hDlg);
			}

//			gJPEBrowser.ShowBrowser(hDlg);

			PostMessage(hDlg, WM_APP_APPINIT, 0, 0);
		}
		break;

	case WM_DESTROY:
		{
//			gJPEBrowser.CloseBrowser();
			if( gRuntime.hFntApps )
				DeleteObject(gRuntime.hFntApps);
			if( gRuntime.hFntCfgs )
				DeleteObject(gRuntime.hFntCfgs);
			PostQuitMessage(0);
			KillTimer(hDlg, 0);
		}
		break;

/*	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;*/

	case WM_SETTINGCHANGE:
		{
			ListView_SetBkColor(GetDlgItem(hDlg, IDC_SETTINGS),
								GetSysColor(main::IsAppThemed() ? COLOR_WINDOW : COLOR_3DFACE));
		}
		break;

	case WM_TIMER:
		{
			KillTimer(hDlg, 0);

			uint  delta   = 5000;
			int64 pkgsz64 = GetPkgsSize(hDlg, false);

			if( gRuntime.pkgsz64 != pkgsz64 )
			{
				SetCfgsList(hDlg, TABPACKAGE, true);
				delta = 1000;
			}

			SetTimer(hDlg, 0, delta, NULL);
		}
		break;

	case WM_MOUSEMOVE:
		{
			SetHelpText(hDlg, 0);
		}
		break;

	case WM_COMMAND:
		{
			ret  =  MainCommand(hDlg, HIWORD(wParam), LOWORD(wParam), (HWND)lParam);
		}
		break;

	case WM_SYSCOMMAND:
		{
			if( wParam == SC_CLOSE )
				ret    =  MainCommand(hDlg, 0, ID_APP_EXIT, 0);
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;
			ret = MainNotify(hDlg, pNMH->code, pNMH->idFrom, pNMH->hwndFrom, pNMH);
		}
		break;

	case WM_INITMENU:
		{
			HMENU hMenu = (HMENU)wParam;

			if( hMenu == GetMenu(hDlg) )
			{
				HMENU        hFile  =   GetSubMenu(hMenu, 0);
				MENUITEMINFO mii    = { sizeof(mii), MIIM_SUBMENU };

				if( GetMenuItemInfo(hFile, 6, TRUE, &mii) && mii.hSubMenu )
				{
					SetRecentsMenu(mii.hSubMenu);
				}
			}

			main::LoadText(hMenu);
		}
		break;

	case WM_INITMENUPOPUP:
		{
			main::LoadText((HMENU)wParam);
		}
		break;

	case WM_MENUSELECT:
		{
			bool popup = (HIWORD(wParam) & MF_POPUP) == MF_POPUP;
			SetHelpText(hDlg, popup ? 0 : LOWORD(wParam));
		}
		break;

	case WM_APP_APPINIT: // app delayed initialization (helps speed up main window display)
		{
			ClearWork(hDlg, false, false);
		}
		break;

	case WM_APP_COMMAND: // misc. sub-commands due to a toolbar dropdown menu item selection
		{
			UINT cmdID1 = wParam;
			UINT cmdID2 = lParam;

			switch( cmdID1 )
			{
			case IDC_FILE_NEW:
				{
					int appDataIsoCmd = cmdID2;
					int appDataIgnCmd = IDC_NONE;
					int usrDataIsoCmd = cmdID2;
					int usrDataIgnCmd = IDC_NONE;

					switch( cmdID2 )
					{
					case IDC_BASICPLUS:
						appDataIsoCmd = IDC_BASIC;
						appDataIgnCmd = IDC_SANDBOX;
						usrDataIsoCmd = IDC_BASIC;
						usrDataIgnCmd = IDC_SANDBOX;
						break;

					case IDC_RESTRICTED:
						appDataIsoCmd = IDC_SANDBOX;
						usrDataIsoCmd = IDC_SANDBOX;
						break;

					case IDC_SANDBOX:
						appDataIgnCmd = IDC_SANDBOX;
						usrDataIgnCmd = IDC_SANDBOX;
						break;
					}

					NewPkg(hDlg, true, appDataIsoCmd, appDataIgnCmd, usrDataIsoCmd, usrDataIgnCmd, false, _T(""));
				}
				break;

			case IDC_FILE_OPEN:
				{
					cmdID2 -= IDC_PACKAGE_1;

					if( cmdID2 < 0 || cmdID2 >= gProps.recents.size() ) break;

					tstring path = gProps.recents[cmdID2];

					if( !path::Exists(path) )
					{
						RemoveRecent(path);
						ErrorMsg(hDlg, _T("Failed to open the package folder.\n\nIt has been removed from the Recent Packages list."), path);
						break;
					}

					if( !ClearWork(hDlg, true, false) ) break;

					main::SetStatusText(hDlg, main::LoadText(_T("Loading...")));

					tstring opnpath = path             + _T("\\JPE");
					tstring wrkpath = gRuntime.wrkpath + _T("\\JPE");
					bool    okay    = main::CopyDir(opnpath.c_str(), wrkpath.c_str());

					main::SetStatusText(hDlg);

					if( !okay )
					{
						ErrorMsg(hDlg, _T("Failed to copy the package folder's contents into the work folder."), path);
						break;
					}

					GetPkgsSize(hDlg, false);
					SetAppsList(hDlg, path.c_str());
					SetCfgsList(hDlg);
					SetTitle   (hDlg, false, false);
					LoadCfgWFS ();
				}
				break;

//			case IDC_FILE_ADD_APP:
			case IDC_EDIT_ADD:
				{
					switch( cmdID2 )
					{
					case IDC_ADD_FONT:
						{
							PostMessage(hDlg, WM_COMMAND, cmdID2, 0);
						}
						break;

					case IDC_IMPORT_DATA:
						{
							PostMessage(hDlg, WM_COMMAND, cmdID2, 0);
						}
						break;

					case IDC_IMPORT_DATADIR:
						{
							PostMessage(hDlg, WM_COMMAND, cmdID2, 0);
						}
						break;

					default:
						{
							AddApp(hDlg, cmdID2, NULL);
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_APP_LVRENAME: // begin label editing on a list view item
		{
			HWND hList = (HWND)lParam;
			int  item  = (int) wParam;
			if(  item != -1 )
			{
				UINT state = LVIS_FOCUSED | LVIS_SELECTED;

				ListView_SetItemState (hList, -1,    0,     state);
				ListView_SetItemState (hList,  item, state, state);
				ListView_EnsureVisible(hList,  item, FALSE);
				ListView_EditLabel    (hList,  item);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
void MainInit(HWND hDlg)
{
	static TCITEM         tci1     = { TCIF_TEXT, 0,  0, _T("Package"),           0, 0, 0 };
	static TCITEM         tci2     = { TCIF_TEXT, 0,  0, _T("Launcher"),          0, 0, 0 };
	static TCITEM         tci3     = { TCIF_TEXT, 0,  0, _T("Package Contents"),  0, 0, 0 };
	static TCITEM         tci4     = { TCIF_TEXT, 0,  0, _T("Portable Registry"), 0, 0, 0 };
	static LVCOLUMN       lvca     = { LVCF_SUBITEM,  0,             0, 0, 0, 0,  0, 0 };
	static LVCOLUMN       lvcc     = { LVCF_SUBITEM,  0,             0, 0, 0, 0,  0, 0 };
	static LVCOLUMN       lvcr     = { LVCF_FMT,      LVCFMT_CENTER, 0, 0, 0, 0,  0, 0 };
	static LVGROUP        lvg1     = { sizeof(lvg1),  LVGF_ALIGN | LVGF_GROUPID | LVGF_HEADER | LVGF_STATE, L"Available Launchers",    0, NULL, 0, 0, LVGS_NORMAL, LVGS_NORMAL, LVGA_HEADER_LEFT };
	static LVGROUP        lvg2     = { sizeof(lvg2),  LVGF_ALIGN | LVGF_GROUPID | LVGF_HEADER | LVGF_STATE, L"New/Modified Launchers", 0, NULL, 0, 1, LVGS_NORMAL, LVGS_NORMAL, LVGA_HEADER_LEFT };
	static LVTILEVIEWINFO lvtvi    = { sizeof(lvtvi), LVTVIM_TILESIZE | LVTVIM_COLUMNS | LVTVIM_LABELMARGIN, LVTVIF_AUTOSIZE, 100, 1, 0, 0, 100, 100 };
	static int            ovIcos[] = { IDI_BACK,         IDI_MERGEDINC,    IDI_MERGEDEXC,    IDI_INCLUDED, IDI_EXCLUDED };
	static int            tbIcos[] = { IDI_NEW,          IDI_OPEN,         IDI_INSTALL,      IDI_RUN };
//	static int            tbCmds[] = { IDC_FILE_NEW,     IDC_FILE_OPEN,    IDC_FILE_ADD_APP, IDC_FILE_RUN_APP };
	static int            tbCmds[] = { IDC_FILE_NEW,     IDC_FILE_OPEN,    IDC_EDIT_ADD,     IDC_FILE_RUN_APP };
	static LPCTSTR        tbStrs[] = { _T("&New"),       _T("&Open"),      _T("&Add"),       _T("&Run") };
	static BYTE           tbTyps[] = { TBSTYLE_DROPDOWN, TBSTYLE_DROPDOWN, TBSTYLE_DROPDOWN, 0 };
	static TBBUTTON       tbBtns[3]; // only new, open, and add for now
	static tstring        tbTxts[SIZEOF(tbBtns)];

	tstring     uzdll =   gRuntime.dir + _T("\\Runtime\\unzip32.dll");
	LoadLibrary(uzdll.c_str());

	RECT       cr;
	SHFILEINFO sfi    = { 0 };
	HMENU      hMenu  =   GetMenu(hDlg);
	HWND       hApps  =   GetDlgItem(hDlg, IDC_APPS);
	HWND       hTabs  =   GetDlgItem(hDlg, IDC_TABS);
	HWND       hCfgs  =   GetDlgItem(hDlg, IDC_SETTINGS);
	UINT       color  =   main::IsXPPlus() ? ILC_COLOR32 : ILC_COLOR24;
	HIMAGELIST hILAP  =   ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
//	HIMAGELIST hILDA  =  (HIMAGELIST)SHGetFileInfo(_T("C:\\"), 0, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_SYSICONINDEX);
	HIMAGELIST hILDA  =   ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HIMAGELIST hILRG  =   ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HIMAGELIST hILTB  =   ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
//	HWND       hData  =   CreateWindowEx(WS_EX_ACCEPTFILES, WC_LISTVIEW, NULL, LVS_AUTOARRANGE | LVS_EDITLABELS | LVS_ICON | LVS_SHAREIMAGELISTS | LVS_SORTASCENDING | WS_BORDER | WS_CHILD | WS_TABSTOP, 0, 0, 0, 0, hDlg, (HMENU)IDC_CONTENTS, gRuntime.hModule, NULL);
	HWND       hData  =   CreateWindowEx(WS_EX_ACCEPTFILES, WC_LISTVIEW, NULL, LVS_AUTOARRANGE | LVS_EDITLABELS | LVS_ICON | LVS_SORTASCENDING | WS_BORDER | WS_CHILD | WS_TABSTOP, 0, 0, 0, 0, hDlg, (HMENU)IDC_CONTENTS, gRuntime.hModule, NULL);
	HWND       hRegr  =   CreateWindowEx(WS_EX_ACCEPTFILES, WC_LISTVIEW, NULL, LVS_AUTOARRANGE | LVS_EDITLABELS | LVS_ICON | LVS_SORTASCENDING | WS_BORDER | WS_CHILD | WS_TABSTOP | LVS_NOCOLUMNHEADER, 0, 0, 0, 0, hDlg, (HMENU)IDC_REGISTRY, gRuntime.hModule, NULL);
	HWND       hTBar  =   CreateWindowEx(0, TOOLBARCLASSNAME, NULL, CCS_NODIVIDER | CCS_NOPARENTALIGN | CCS_NORESIZE | TBSTYLE_FLAT | WS_CHILD | WS_TABSTOP | WS_VISIBLE, 4, 4, 208, 62, hDlg, (HMENU)IDC_TOOLBAR, gRuntime.hModule, NULL);
	HWND       hSBar  =   CreateWindowEx(0, STATUSCLASSNAME, NULL, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hDlg, (HMENU)IDC_STATUSBAR, gRuntime.hModule, NULL);

	main::LoadText(hMenu);

	if( sfi.hIcon )
		DestroyIcon(sfi.hIcon);

	{
		LOGFONT lf;
		HFONT   hFont     = (HFONT)SendMessage(hApps, WM_GETFONT, 0, 0);
		int     osz       =  GetObject(hFont, sizeof(lf), &lf);
		lf.lfWeight       =  FW_BOLD;
		gRuntime.hFntApps =  CreateFontIndirect(&lf);
	}
	{
		LOGFONT lf;
		HFONT   hFont     = (HFONT)SendMessage(hCfgs, WM_GETFONT, 0, 0);
		int     osz       =  GetObject(hFont, sizeof(lf), &lf);
		lf.lfWeight       =  FW_BOLD;
		gRuntime.hFntCfgs =  CreateFontIndirect(&lf);
	}

	{
		LONG wndProc = GetWindowLong(hApps, GWL_WNDPROC);
		SetProp(hApps, JPEWNDPROC, (HANDLE)wndProc);
		SetWindowLong(hApps, GWL_WNDPROC, (LONG)AppsListWndProc);
	}

	{
		RECT                   wr;
		GetWindowRect(hCfgs,  &wr);
		MapWindowPoints(NULL, hDlg, (POINT*)&wr, 2);
		SetWindowPos (hData,  hCfgs,  wr.left, wr.top, wr.right-wr.left, wr.bottom-wr.top, 0);

		LONG wndProc = GetWindowLong(hData, GWL_WNDPROC);
		SetProp(hData, JPEWNDPROC, (HANDLE)wndProc);
		SetWindowLong(hData, GWL_WNDPROC, (LONG)DataListWndProc);
	}

	{
		RECT                   wr;
		GetWindowRect(hCfgs,  &wr);
		MapWindowPoints(NULL, hDlg, (POINT*)&wr, 2);
		SetWindowPos (hRegr,  hData,  wr.left, wr.top, wr.right-wr.left, wr.bottom-wr.top, 0);

		LONG wndProc = GetWindowLong(hRegr, GWL_WNDPROC);
		SetProp(hRegr, JPEWNDPROC, (HANDLE)wndProc);
		SetWindowLong(hRegr, GWL_WNDPROC, (LONG)RegrListWndProc);
	}

	{
		HWND hTTip = TabCtrl_GetToolTips(hTabs);

		if( hTTip )
		{
			SendMessage(hTTip, TTM_SETDELAYTIME, TTDT_INITIAL, MAKELPARAM(0,      0));
			SendMessage(hTTip, TTM_SETDELAYTIME, TTDT_AUTOPOP, MAKELPARAM(0xFFFF, 0));
			SendMessage(hTTip, TTM_SETDELAYTIME, TTDT_RESHOW,  MAKELPARAM(0,      0));
		}
	}

	for( int i = 0; i < SIZEOF(ovIcos); i++ )
	{
		HICON hIcon  = gfx::LoadIcon(gRuntime.hModule, ovIcos[i], false);
		int   image1 = ImageList_AddIcon(hILDA, hIcon);
		ImageList_SetOverlayImage(hILDA, image1, i+1);
		int   image2 = ImageList_AddIcon(hILRG, hIcon);
		ImageList_SetOverlayImage(hILRG, image2, i+1);
		DestroyIcon(hIcon);
	}

	for( int i = 0; i < SIZEOF(tbBtns); i++ )
	{
		HICON hIcon = gfx::LoadIcon(gRuntime.hModule, tbIcos[i]);
		ImageList_AddIcon(hILTB, hIcon);
		DestroyIcon(hIcon);

		tbTxts[i]           =  main::LoadText(tbStrs[i]);
		tbBtns[i].iBitmap   =  i;
		tbBtns[i].idCommand =  tbCmds[i];
		tbBtns[i].fsState   =  TBSTATE_ENABLED;
		tbBtns[i].fsStyle   =  TBSTYLE_BUTTON | tbTyps[i];
		tbBtns[i].dwData    =  0;
		tbBtns[i].iString   = (int)tbTxts[i].c_str();
	}

	{
		SHFILEINFO sfi;
		SHGetFileInfo(_T("dir"), FILE_ATTRIBUTE_DIRECTORY, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_USEFILEATTRIBUTES);
		ImageList_AddIcon(hILRG, sfi.hIcon);
		DestroyIcon(sfi.hIcon);

		static uint ids[] = { IDI_TYPENONE,    IDI_TYPESZ,      IDI_TYPEEXPANDSZ, IDI_TYPEBINARY,
							  IDI_TYPEDWORD,   IDI_TYPEDWORD,   IDI_TYPELINK,     IDI_TYPEMULTISZ,
							  IDI_TYPERESLIST, IDI_TYPERESLIST, IDI_TYPERESLIST,  IDI_TYPEDWORD,
							  IDI_TYPENONE,    IDI_TYPENONE,    IDI_TYPENONE,     IDI_TYPENONE };

		for( int i = 0; i < SIZEOF(ids); i++ )
		{
			HICON hIcon = gfx::LoadIcon(gRuntime.hModule, ids[i]);
			ImageList_AddIcon(hILRG, hIcon);
			DestroyIcon(hIcon);
		}
	}

	UINT tbExStyle = TBSTYLE_EX_MIXEDBUTTONS | TBSTYLE_EX_DRAWDDARROWS;
	if( main::IsXPPlus() ) tbExStyle |= TBSTYLE_EX_DOUBLEBUFFER;

	SendMessage(hTBar, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
	SendMessage(hTBar, TB_SETEXTENDEDSTYLE, 0,                tbExStyle);
	SendMessage(hTBar, TB_SETBITMAPSIZE,    0,                MAKELPARAM(24, 24));
	SendMessage(hTBar, TB_SETBUTTONSIZE,    0,                MAKELPARAM(48, 48));
	SendMessage(hTBar, TB_SETBUTTONWIDTH,   0,                MAKELPARAM(48, 48));
	SendMessage(hTBar, TB_SETIMAGELIST,     0,               (LPARAM)hILTB);
	SendMessage(hTBar, TB_ADDBUTTONS,       SIZEOF(tbBtns),  (LPARAM)tbBtns);
	SendMessage(hTBar, TB_SETPARENT,       (WPARAM)hDlg,      0);
	SendMessage(hTBar, TB_AUTOSIZE,         0,                0);

	GetClientRect          (hApps,    &cr);
	ListView_InsertColumn  (hApps, 0, &lvca);
	ListView_SetColumnWidth(hApps, 0,  cr.right);

	GetClientRect          (hCfgs,    &cr);
	ListView_InsertColumn  (hCfgs, 0, &lvcc);
	ListView_InsertColumn  (hCfgs, 1, &lvcc);
	ListView_SetColumnWidth(hCfgs, 0,  80);
	ListView_SetColumnWidth(hCfgs, 1,  cr.right-80);

	ListView_SetImageList(hApps, hILAP, LVSIL_SMALL);
	ListView_SetExtendedListViewStyle(hApps, LVS_EX_FULLROWSELECT);

	ListView_SetHoverTime(hCfgs, 0x7FFFFFFF);
	ListView_SetExtendedListViewStyle(hCfgs, LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT);

	ListView_SetImageList(hData, hILDA, LVSIL_NORMAL);
	ListView_SetExtendedListViewStyle(hData, LVS_EX_ONECLICKACTIVATE);

	ListView_SetImageList(hRegr, hILRG, LVSIL_NORMAL);
	ListView_SetExtendedListViewStyle(hRegr, LVS_EX_ONECLICKACTIVATE);
//	ListView_InsertColumn(hRegr, 0, &lvcr);

	if( main::IsXPPlus() )
	{
#ifdef _UNICODE
		wstring lvg1txt =  main::LoadText(lvg1.pszHeader);
		wstring lvg2txt =  main::LoadText(lvg2.pszHeader);
#else
		astring lvg1hdr =  string::WCharToChar(lvg1.pszHeader);
		astring lvg2hdr =  string::WCharToChar(lvg2.pszHeader);
		wstring lvg1txt =  string::CharToWChar(main::LoadText(lvg1hdr).c_str());
		wstring lvg2txt =  string::CharToWChar(main::LoadText(lvg2hdr).c_str());
#endif
		lvg1.pszHeader  = (LPWSTR)lvg1txt.c_str();
		lvg2.pszHeader  = (LPWSTR)lvg2txt.c_str();

		ListView_EnableGroupView(hApps, TRUE);
		ListView_InsertGroup    (hApps, 0,     &lvg1);
		ListView_InsertGroup    (hApps, 1,     &lvg2);
//		ListView_SetView        (hApps, LV_VIEW_TILE);
//		ListView_SetTileViewInfo(hApps, &lvtvi);
	}

	if( !main::IsAppThemed() )
		ListView_SetBkColor(hCfgs, GetSysColor(COLOR_3DFACE));

	tstring tci1txt =  main::LoadText(tci1.pszText);
	tstring tci2txt =  main::LoadText(tci2.pszText);
	tstring tci3txt =  main::LoadText(tci3.pszText);
	tstring tci4txt =  main::LoadText(tci4.pszText);
	tci1.pszText    = (LPTSTR)tci1txt.c_str();
	tci2.pszText    = (LPTSTR)tci2txt.c_str();
	tci3.pszText    = (LPTSTR)tci3txt.c_str();
	tci4.pszText    = (LPTSTR)tci4txt.c_str();

	TabCtrl_InsertItem(hTabs, 0, &tci1);
	TabCtrl_InsertItem(hTabs, 1, &tci2);
	TabCtrl_InsertItem(hTabs, 2, &tci3);
	TabCtrl_InsertItem(hTabs, 3, &tci4);

//	SetDlgItemText(hDlg, IDC_HELPLBL, _T(""));
//	SetDlgItemText(hDlg, IDC_HELPTXT, _T(""));
	dlg::SetCtlTxt(hDlg, IDC_HELPTXT, _T(""));

	main::SetStatusText(hDlg);

	gRuntime.regckey =  0;
	gRuntime.pkgchgd =  false;
	gRuntime.jpechgd =  false;
	gRuntime.pkgtype = -1;
	gRuntime.pkgdata = -1;
	gRuntime.appinst =  false;

//	ClearWork  (hDlg,   false, false);
	SetAppsList(hDlg,  _T(""));
	SetCfgsList(hDlg,   TABPACKAGE);
	SelApp     (hDlg,   0);
	LoadCfgWFS ();

	const int maxW = 400;
	help::Init(hDlg, gRuntime.hModule, maxW, gWndTxts, gHelpers);
}

// ----------------------------------------------------------------------------
BOOL MainCommand(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl)
{
	BOOL ret = FALSE;

//	if( cmdID != BN_CLICKED ) return ret;

	switch( ctrlID )
	{
	case  ID_APP_ABOUT:
//	case IDC_APP_ABOUT:
		{
			DialogBox(gRuntime.hModule, MAKEINTRESOURCE(IDD_ABOUT_NEW), hDlg, AboutDlgProc);
		}
		break;

//	case IDCANCEL:
	case ID_APP_EXIT:
		{
			if( !ClearWork(hDlg, true, true) ) break;

//			EndDialog(hDlg, IDOK);
			DestroyWindow(hDlg);
		}
		break;

	case  ID_FILE_NEW:
	case IDC_FILE_NEW:
		{
			if( !SavePkgPrompted(hDlg, gRuntime.wrkpath) ) break;

			pkgApp  papp;
			pkgData pdata;
			pkgDocs pdocs;
			pkgFont pfont;

			pdata.prevPage      = 0;
			pdata.appDataIsoCmd = 0;
			pdata.appDataIgnCmd = 0;
			pdata.usrDataIsoCmd = 0;
			pdata.usrDataIgnCmd = 0;
			pdata.name          = gRuntime.pkgname;
			papp.type           = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;

			DWORD   size   = sizeof(PROPSHEETPAGE);
			DWORD   flags  = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr = main::LoadText(_T("New Portable Package Wizard"));
			LPCTSTR title  = ttlstr.c_str();

			switch( gRuntime.pkgtype )
			{
			case 0: pdata.appDataIsoCmd = IDC_NONE;     pdata.appDataIgnCmd = IDC_NONE;    break;
			case 1: pdata.appDataIsoCmd = IDC_BASIC;    pdata.appDataIgnCmd = IDC_NONE;    break;
			case 2: pdata.appDataIsoCmd = IDC_BASIC;    pdata.appDataIgnCmd = IDC_SANDBOX; break;
			case 3: pdata.appDataIsoCmd = IDC_SANDBOX;  pdata.appDataIgnCmd = IDC_NONE;    break;
			case 4: pdata.appDataIsoCmd = IDC_SANDBOX;  pdata.appDataIgnCmd = IDC_SANDBOX; break;
			case 5: pdata.appDataIsoCmd = IDC_USERPROF; pdata.appDataIgnCmd = IDC_NONE;    break;
			case 6: pdata.appDataIsoCmd = IDC_ALLUSERS; pdata.appDataIgnCmd = IDC_NONE;    break;
			case 7: pdata.appDataIsoCmd = IDC_CDRIVE;   pdata.appDataIgnCmd = IDC_NONE;    break;
			}

			switch( gRuntime.pkgdata )
			{
			case 0: pdata.usrDataIsoCmd = IDC_NONE;     pdata.usrDataIgnCmd = IDC_NONE;    break;
			case 1: pdata.usrDataIsoCmd = IDC_BASIC;    pdata.usrDataIgnCmd = IDC_NONE;    break;
			case 2: pdata.usrDataIsoCmd = IDC_BASIC;    pdata.usrDataIgnCmd = IDC_SANDBOX; break;
			case 3: pdata.usrDataIsoCmd = IDC_SANDBOX;  pdata.usrDataIgnCmd = IDC_NONE;    break;
			case 4: pdata.usrDataIsoCmd = IDC_SANDBOX;  pdata.usrDataIgnCmd = IDC_SANDBOX; break;
			}

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG1), NULL,
				title, NewPkg1DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG2), NULL,
				title, NewPkg2DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
//				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG3), NULL,
//				title, NewPkg3DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG5), NULL,
				title, NewPkg5DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG6), NULL,
				title, NewPkg6DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG4), NULL,
				title, NewPkg4DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD),      NULL,
				title, AddBeg1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
				title, AddApp1DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
				title, AddApp2DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP9), NULL,
				title, AddApp9DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP7), NULL,
				title, AddApp7DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP8), NULL,
				title, AddApp8DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
				title, AddApp3DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
				title, AddApp4DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
				title, AddApp5DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
				title, AddApp6DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT1), NULL,
				title, AddDat1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT2), NULL,
				title, AddDat2DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT3), NULL,
				title, AddDat3DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
				title, AddFnt1DlgProc, (LPARAM)&pfont, NULL, NULL, NULL, NULL, NULL,
			};

			PROPSHEETHEADER psh =
			{
				sizeof(PROPSHEETHEADER),
				PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
				hDlg, gRuntime.hModule, NULL, title, SIZEOF(psp), 0, psp, PropSheetProc, NULL, NULL
			};

			psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

			if( PropertySheet(&psh) > 0 )
			{
//				if( pdata.appDataIsoCmd && pdata.usrDataIsoCmd )
				if( pdata.appDataIsoCmd )
					NewPkg(hDlg, false,  pdata.appDataIsoCmd, pdata.appDataIgnCmd, pdata.usrDataIsoCmd, pdata.usrDataIgnCmd, false, pdata.name.c_str());

				if( papp.type && papp.path.size() )
					AddApp(hDlg, papp.type, papp.path.c_str());

				if( pdocs.paths.size() )
					AddDocs(hDlg, pdocs.paths);

				if( pfont.paths.size() )
					AddFonts(hDlg, pfont.paths);
			}
		}
		break;

	case  ID_FILE_OPEN:
	case IDC_FILE_OPEN:
		{
//			if( !ClearWork(hDlg, true, false) ) break;

			tstring path;
			tstring init =  gRuntime.pkgpath.size() ? gRuntime.pkgpath + _T("\\..") : _T("");
			tstring titl = _T("Browse to and select the ") JPEAPPNM _T(" 0.6.0 or newer package folder to open:");
			bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), false, true, path);
			if(    !gotp )  break;

			if( !ClearWork(hDlg, true, false) ) break;

			main::SetStatusText(hDlg, main::LoadText(_T("Loading...")));

			tstring opnpath = path             + _T("\\JPE");
			tstring wrkpath = gRuntime.wrkpath + _T("\\JPE");
			bool    okay    = main::CopyDir(opnpath.c_str(), wrkpath.c_str());

			main::SetStatusText(hDlg);

			if( okay )
			{
				AddRecent(path);
				SetAppsList(hDlg, path.c_str());
				SetCfgsList(hDlg);
				SelApp(hDlg, 0);
			}
			else
			{
				ErrorMsg(hDlg, _T("Failed to copy the package folder's contents into the work folder."), path);
			}
		}
		break;

	case  ID_FILE_ADD_APP:
	case IDC_FILE_ADD_APP:
		{
			pkgApp papp;

			papp.type      = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;
			DWORD   size   = sizeof(PROPSHEETPAGE);
			DWORD   flags  = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr = main::LoadText(_T("Add App to Package Wizard"));
			LPCTSTR title  = ttlstr.c_str();

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
				title, AddApp1DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
				title, AddApp2DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP9), NULL,
				title, AddApp9DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP7), NULL,
				title, AddApp7DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP8), NULL,
				title, AddApp8DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
				title, AddApp3DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
				title, AddApp4DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
				title, AddApp5DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
				title, AddApp6DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
			};

			PROPSHEETHEADER psh =
			{
				sizeof(PROPSHEETHEADER),
				PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
				hDlg, gRuntime.hModule, NULL, title, SIZEOF(psp), 0, psp, PropSheetProc, NULL, NULL
			};

			psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

			if( PropertySheet(&psh) > 0 )
			{
				if( papp.type && papp.path.size() )
					AddApp(hDlg, papp.type, papp.path.c_str());
			}
			else
			{
				gRuntime.appinst = false;
			}
		}
		break;

	case  ID_FILE_RUN_APP:
	case IDC_FILE_RUN_APP:
		{
			int item  =  ListView_GetNextItem(GetDlgItem(hDlg, IDC_APPS), -1, LVNI_SELECTED);
			if( item != -1 )
			{
				RunApp(hDlg, hDlg, item, _T(""));
			}
		}
		break;

	case ID_FILE_SAVE:
		{
			if( gRuntime.pkgpath.empty() )
			{
				SavePkgAs(hDlg, gRuntime.wrkpath);;
			}
			else
			if( SavePkg(hDlg, gRuntime.wrkpath, gRuntime.pkgpath, true, gRuntime.jpechgd) )
			{
				GetPkgsSize(hDlg, false);
				SetAppsList(hDlg, gRuntime.pkgpath.c_str());
				SetCfgsList(hDlg);
				SetTitle   (hDlg, false, false);
			}
		}
		break;

	case ID_FILE_SAVE_AS:
		{
			SavePkgAs(hDlg, gRuntime.wrkpath);
		}
		break;

	case IDC_EDIT_ADD:
		{
			pkgApp  papp;
			pkgDocs pdocs;
			pkgFont pfont;

			papp.type      = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;
			DWORD   size   = sizeof(PROPSHEETPAGE);
			DWORD   flags  = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr = main::LoadText(_T("Add to Package Wizard"));
			LPCTSTR title  = ttlstr.c_str();

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD),      NULL,
				title, AddBeg1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
				title, AddApp1DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
				title, AddApp2DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP9), NULL,
				title, AddApp9DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP7), NULL,
				title, AddApp7DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP8), NULL,
				title, AddApp8DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
				title, AddApp3DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
				title, AddApp4DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
				title, AddApp5DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
				title, AddApp6DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT1), NULL,
				title, AddDat1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT2), NULL,
				title, AddDat2DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT3), NULL,
				title, AddDat3DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
				title, AddFnt1DlgProc, (LPARAM)&pfont, NULL, NULL, NULL, NULL, NULL,
			};

			PROPSHEETHEADER psh =
			{
				sizeof(PROPSHEETHEADER),
				PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
				hDlg, gRuntime.hModule, NULL, title, SIZEOF(psp), 0, psp, PropSheetProc, NULL, NULL
			};

			psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

			if( PropertySheet(&psh) > 0 )
			{
				if( papp.type && papp.path.size() )
					AddApp(hDlg, papp.type, papp.path.c_str());

				if( pdocs.paths.size() )
					AddDocs(hDlg, pdocs.paths);

				if( pfont.paths.size() )
					AddFonts(hDlg, pfont.paths);
			}
			else
			{
				gRuntime.appinst = false;
			}
		}
		break;

	case ID_EDIT_ADDDOC:
		{
			pkgDocs pdocs;
			DWORD   size   = sizeof(PROPSHEETPAGE);
			DWORD   flags  = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr = main::LoadText(_T("Add Documents to Package Wizard"));
			LPCTSTR title  = ttlstr.c_str();

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT1), NULL,
				title, AddDat1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT2), NULL,
				title, AddDat2DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT3), NULL,
				title, AddDat3DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
			};

			PROPSHEETHEADER psh =
			{
				sizeof(PROPSHEETHEADER),
				PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
				hDlg, gRuntime.hModule, NULL, title, SIZEOF(psp), 0, psp, PropSheetProc, NULL, NULL
			};

			psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

			if( PropertySheet(&psh) > 0 )
			{
				if( pdocs.paths.size() )
					AddDocs(hDlg, pdocs.paths);
			}
		}
		break;

	case ID_EDIT_ADDFONT:
		{
			pkgFont pfont;
			DWORD   size   = sizeof(PROPSHEETPAGE);
			DWORD   flags  = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr = main::LoadText(_T("Add Fonts to Package Wizard"));
			LPCTSTR title  = ttlstr.c_str();

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
				title, AddFnt1DlgProc, (LPARAM)&pfont, NULL, NULL, NULL, NULL, NULL,
			};

			PROPSHEETHEADER psh =
			{
				sizeof(PROPSHEETHEADER),
				PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
				hDlg, gRuntime.hModule, NULL, title, SIZEOF(psp), 0, psp, PropSheetProc, NULL, NULL
			};

			psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

			if( PropertySheet(&psh) > 0 )
			{
				if( pfont.paths.size() )
					AddFonts(hDlg, pfont.paths);
			}
		}
		break;

	case ID_EDIT_COPY:
		{
			HWND hData = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr = GetDlgItem(hDlg, IDC_REGISTRY);

			if( GetFocus() == hData && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS )
			{
				tstring  path;
				tstrings paths;
				tchar    text[1024];
				uint     pbytes =  0;
				int      item   = -1;

				while( (item = ListView_GetNextItem(hData, item, LVNI_SELECTED)) != -1 )
				{
					*text = _T('\0');
					ListView_GetItemText(hData, item, 0, text, SIZEOF(text));

					if( *text && _tcscmp(text, GOBACKLABEL) != 0 )
					{
						path = ContentsDirGet() + _T("\\") + text;

						if( path::Exists(path) )
						{
							paths.push_back(path);
							pbytes += (path.size()+1)*sizeof(tchar);
						}
					}
				}

				if( !paths.size() )        break;
				if( !OpenClipboard(hDlg) ) break;
				if( !EmptyClipboard() )
				{
					CloseClipboard();
					break;
				}

				uint    flags   =  GMEM_MOVEABLE | GMEM_DDESHARE;
				uint    mbytes  =  sizeof(DROPFILES)+pbytes+sizeof(tchar);
				HGLOBAL hGlobal =  GlobalAlloc(flags, mbytes);
				BYTE*   pData   = (BYTE*)GlobalLock(hGlobal);

				if( hGlobal )
				{
					if( pData )
					{
						FillMemory(pData, mbytes, 0);

						DROPFILES* pDF = (DROPFILES*)pData;
						pDF->pFiles    =  sizeof(DROPFILES);
						pDF->pt.x      =  0;
						pDF->pt.y      =  0;
						pDF->fNC       =  TRUE;
#ifdef _UNICODE
						pDF->fWide     =  TRUE;
#else
						pDF->fWide     =  FALSE;
#endif
						BYTE* pPath    =  pData + pDF->pFiles;

						for( size_t p  =  0; p < paths.size(); p++ )
						{
							pbytes =  (paths[p].size()+1)*sizeof(tchar);
							CopyMemory(pPath, paths[p].c_str(), pbytes);
							pPath +=   pbytes;
						}
					}

					GlobalUnlock(hGlobal);
					SetClipboardData(CF_HDROP, hGlobal);
				}

				CloseClipboard();
			}
			else
			if( GetFocus() == hRegr && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABREGISTRY )
			{
				HKEY      hcur;
				tstrings  paths;
				jpeRegKey reg, sub;
				tchar     text[1024];
				tstring   path,  hcursz;
				tstring   delim  =  _T("\\\\");
				tstring   curr   =   ContentsRegGet(hcur, hcursz);
				tstring   jpereg =   gRuntime.wrkpath   + _T("\\JPE\\jauntePE.reg");
				uint      pbytes =  (jpereg.size()+1)*sizeof(tchar);
				LVITEM    lvi    = { LVIF_PARAM | LVIF_TEXT, -1, 0, 0, 0, text, SIZEOF(text), 0, -1 };

				if( !jpeRegKey::Init(jpereg.c_str()) ) break;
				if(  reg.Open(hcur, curr.c_str()) != ERROR_SUCCESS ) break;

				paths.push_back(jpereg);

				while( (lvi.iItem = ListView_GetNextItem(hRegr, lvi.iItem, LVNI_SELECTED)) != -1 )
				{
					path  = _T("");
					*text = _T('\0');

					if( ListView_GetItem(hRegr, &lvi) && *text && _tcscmp(text, GOBACKLABEL) != 0 )
					{
						if( lvi.lParam == 0 && sub.Open(reg.Key(), text) == ERROR_SUCCESS )
						{
							sub.Close();
							path = text;
						}
						else
						if( lvi.lParam == 1 && reg.QueryValueEx(text, NULL, NULL, NULL, NULL) == ERROR_SUCCESS )
						{
							path = text;
						}
					}

					if( path.size() )
					{
						path = string::totstr(lvi.lParam) + delim + hcursz + delim + curr + delim + path;
						paths.push_back(path);
						pbytes += (path.size()+1)*sizeof(tchar);
					}
				}

				reg.Close();

				if(  paths.size() < 2 )    break;
				if( !OpenClipboard(hDlg) ) break;
				if( !EmptyClipboard() )
				{
					CloseClipboard();
					break;
				}

				uint    flags   =  GMEM_MOVEABLE | GMEM_DDESHARE;
				uint    mbytes  =  sizeof(DROPREGS)+pbytes+sizeof(tchar);
				HGLOBAL hGlobal =  GlobalAlloc(flags, mbytes);
				BYTE*   pData   = (BYTE*)GlobalLock(hGlobal);

				if( hGlobal )
				{
					if( pData )
					{
						FillMemory(pData, mbytes, 0);

						DROPREGS* pDF = (DROPREGS*)pData;
						pDF->pPaths   =  sizeof(DROPREGS);
#ifdef _UNICODE
						pDF->ucPaths  =  TRUE;
#else
						pDF->ucPaths  =  FALSE;
#endif
						BYTE* pPath   =  pData + pDF->pPaths;

						for( size_t p =  0; p < paths.size(); p++ )
						{
							pbytes =  (paths[p].size()+1)*sizeof(tchar);
							CopyMemory(pPath, paths[p].c_str(), pbytes);
							pPath +=   pbytes;
						}
					}

					GlobalUnlock(hGlobal);
					SetClipboardData(gRuntime.cfRegDrop, hGlobal);
				}

				CloseClipboard();
			}
		}
		break;

	case ID_EDIT_CPY_LAUNCHER:
		{
			HWND hApps =  GetDlgItem(hDlg, IDC_APPS);
			int  item  =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
			if(  item == -1 ) break;

			LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };

			if( !ListView_GetItem(hApps, &lvi) ) break;

			size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;
			if(    launcher < 0 || launcher >= gRuntime.launchs.size() ) break;

			if( path::Exists(gRuntime.launchs[launcher]) )
			{
				int     numb = 0;
				tstring name = string::split(gRuntime.launchs[launcher], false, false, true,  false);
				tstring fext = string::split(gRuntime.launchs[launcher], false, false, false, true);
				tstring post,  newp;

				pkgLauncher                                lcfg;
				GetLauncherCfg(gRuntime.launchs[launcher], lcfg);

				do
				{
					post = _T(" (") + string::totstr(++numb) + _T(")");
					newp = gRuntime.wrkpath + _T("\\") + name + post + fext;
				}
				while( path::Exists(newp) );

				lcfg.name += post;

				SetLauncherCfg(hDlg, newp, lcfg, newp);

				SetAppsList(hDlg);
				SelApp     (hDlg, newp);
				SetCfgsList(hDlg, TABLAUNCHER);
				SetTitle   (hDlg, true, false);
			}
		}
		break;

	case ID_EDIT_DEL_LAUNCHER:
		{
			HWND hApps =  GetDlgItem(hDlg, IDC_APPS);
			int  item  =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
			if(  item == -1 ) break;

			LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };

			if( !ListView_GetItem(hApps, &lvi) ) break;

			size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;
			if(    launcher < 0 || launcher >= gRuntime.launchs.size() ) break;

			if( path::Exists(gRuntime.launchs[launcher]) )
			{
				gRuntime.deletes.push_back(gRuntime.launchs[launcher]);

				SetAppsList(hDlg);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, true, false);
			}
		}
		break;

	case ID_EDIT_DELETE:
		{
			bool okay  = false;
			HWND hData = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr = GetDlgItem(hDlg, IDC_REGISTRY);

			if( GetFocus() == hData && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS )
			{
				tstring path;
				tchar   text[1024];
				int     item = -1;

				while( (item =  ListView_GetNextItem(hData, item, LVNI_SELECTED)) != -1 )
				{
					*text = _T('\0');
					ListView_GetItemText(hData, item, 0, text, SIZEOF(text));

					if( *text && _tcscmp(text, GOBACKLABEL) != 0 )
					{
						path = ContentsDirGet() + _T("\\") + text;

						if( path::Exists(path) )
						{
							if( path::IsDir(path) )
							{
								if( main::CleanDir(path.c_str(), _T("*.*")) )
								{
									RemoveDirectory(path.c_str());
									okay = true;
								}
							}
							else
							{
								okay |= (DeleteFile(path.c_str()) == TRUE);
							}
						}
					}
				}
			}
			else
			if( GetFocus() == hRegr && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABREGISTRY )
			{
				HKEY      hcur;
				jpeRegKey reg;
				tstring   hcursz;
				tstring   curr   = ContentsRegGet(hcur,  hcursz);
				tstring   jpereg = gRuntime.wrkpath  +  _T("\\JPE\\jauntePE.reg");
				bool      root   = hcur == 0 && curr == _T("");

				if(  root )                            break;
				if( !path::Exists(jpereg) )            break;
				if( !jpeRegKey::Init(jpereg.c_str()) ) break;

				bool    iskey;
				tstring path;
				tchar   text[1024];
				LVITEM  lvi  = { LVIF_PARAM | LVIF_TEXT, -1, 0, 0, 0, text, SIZEOF(text), -1 };

				while( (lvi.iItem = ListView_GetNextItem(hRegr, lvi.iItem, LVNI_SELECTED)) != -1 )
				{
					*text = _T('\0');

					if( ListView_GetItem(hRegr, &lvi) && *text && _tcscmp(text, GOBACKLABEL) != 0 )
					{
						iskey = lvi.lParam == 0;
						path  = curr;
						path += path.size() && iskey ? _T("\\") : _T("");
						path += iskey                ?  text    : _T("");

						if( iskey )
						{
							if( reg.Open(hcur, NULL) == ERROR_SUCCESS )
							{
								okay = reg.DeleteSubKeyTree(path.c_str());
								reg.Close();
							}
						}
						else
						{
							if( reg.Open(hcur, path.c_str()) == ERROR_SUCCESS )
							{
								if( reg.QueryValueEx(text, NULL, NULL, NULL, NULL) == ERROR_SUCCESS )
									okay = reg.DeleteValue(text) == ERROR_SUCCESS;

								reg.Close();
							}
						}
					}
				}

				if( okay )
					jpeRegKey::Dump();
			}

			if( okay )
			{
				GetPkgsSize(hDlg, false);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, true);
			}
		}
		break;

	case ID_EDIT_LAUNCH_PREFS:
		{
			HWND hApps =  GetDlgItem(hDlg, IDC_APPS);
			int  item  =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
			if(  item == -1 ) break;

			LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };

			if( !ListView_GetItem(hApps, &lvi) ) break;

			size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;
			if(    launcher < 0 || launcher >= gRuntime.launchs.size() ) break;

			if( path::Exists(gRuntime.launchs[launcher]) )
			{
				pkgLauncher prefsold;
				GetLauncherCfg(gRuntime.launchs[launcher], prefsold);
				pkgLauncher prefsnew = prefsold;

				if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_LAUNCH_PREFS), hDlg, LaunchDlgProc, (LPARAM)&prefsnew) == IDOK )
				{
					if( prefsnew != prefsold )
					{
						if( prefsnew.lexe != prefsold.lexe && prefsnew.lexe.size() )
						{
							tstringi launcho = gRuntime.launchs[launcher];
							tstringi launchn = gRuntime.wrkpath + _T("\\") + prefsnew.lexe;
							launchn         += string::split(launcho, false, false, false, true);

							bool newf = path::Exists(launcho) && !path::Exists(launchn);
							bool same = launcho == launchn;

							if( newf || same )
							{
								if( newf )
								{
									gRuntime.deletes.push_back(launcho);
									CopyFile(launcho.c_str(),  launchn.c_str(), FALSE);
								}
								else
									MoveFile(launcho.c_str(),  launchn.c_str());

								gRuntime.launchs[launcher] = launchn;
							}
						}

						tstring                                                    lpath;
						SetLauncherCfg(hDlg, gRuntime.launchs[launcher], prefsnew, lpath);
						SelApp(hDlg, lpath);
					}
				}
			}
		}
		break;

/*	case ID_EDIT_MERGE:
	case ID_EDIT_REDIRECT:
		{
			HWND hData =  GetDlgItem(hDlg, IDC_CONTENTS);
			int  item  =  ListView_GetNextItem(hData, -1, LVNI_SELECTED);
			if(  item == -1 ) break;

			tchar                                text[1024] = _T("");
			ListView_GetItemText(hData, item, 0, text, SIZEOF(text));

			tstring   tfp, key;
			bool      redir   = ctrlID == ID_EDIT_REDIRECT;
			tstring   cfgp    = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
			tstring   path    = ContentsDirGet() + _T("\\") + text;
			tstring   sfp     = main::GetJPESpecialFolderSystSubf(path);
			tstring   sect    = redir ? _T("FilesystemInclude") : _T("FilesystemIgnore");
			bool      erase   = redir ? !IsPathIncluded(sfp)    : !IsPathMerged(sfp);
			tstrings& wfslist = redir ?  gRuntime.wfsincv       :  gRuntime.wfsignv;

			if( erase )
			{
				tstringIt it  = wfslist.begin();

				for( size_t i = 0; i < wfslist.size(); i++, it++ )
				{
					if( _tcsicmp(wfslist[i].c_str(), sfp.c_str()) == 0 )
					{
						wfslist.erase(it);
						break;
					}
				}
			}
			else
			{
				wfslist.push_back(sfp);
			}

			for( size_t i = 0; i < wfslist.size()+1; i++ )
			{
				key = string::totstr((int)(i+1));
				WritePrivateProfileString(sect.c_str(), key.c_str(), NULL, cfgp.c_str());
			}

			for( size_t i = 0; i < wfslist.size(); i++ )
			{
				key = string::totstr((int)(i+1));
				tfp = main::GetSpecialFolderPathTokenize(wfslist[i]);

				WritePrivateProfileString(sect.c_str(), key.c_str(), tfp.c_str(), cfgp.c_str());
			}

			SetCfgsList(hDlg);
			SetTitle(hDlg, true);
		}
		break;*/

	case ID_EDIT_NEW_CDRV:
		{
			tstring dir = gRuntime.wrkpath + _T("\\JPE\\CDrive");

			CreateDirectory(dir.c_str(), NULL);

			SetCfgsList(hDlg);
			SetTitle(hDlg, true);
		}
		break;

	case ID_EDIT_NEW_DTOP:
	case ID_EDIT_NEW_FONTS:
	case ID_EDIT_NEW_MYDOCS:
	case ID_EDIT_NEW_PRGFILES:
	case ID_EDIT_NEW_SYST:
	case ID_EDIT_NEW_WIND:
		{
			int sfn = -1;

			switch( ctrlID )
			{
			case ID_EDIT_NEW_DTOP:     sfn = CSIDL_DESKTOP;       break;
			case ID_EDIT_NEW_FONTS:    sfn = CSIDL_FONTS;         break;
			case ID_EDIT_NEW_MYDOCS:   sfn = CSIDL_PERSONAL;      break;
			case ID_EDIT_NEW_PRGFILES: sfn = CSIDL_PROGRAM_FILES; break;
			case ID_EDIT_NEW_SYST:     sfn = CSIDL_SYSTEM;        break;
			case ID_EDIT_NEW_WIND:     sfn = CSIDL_WINDOWS;       break;
			}

			if( sfn >= 0 )
			{
				main::CreateJPEDirHierarchy(sfn);
				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
			}
		}
		break;

	case ID_EDIT_NEW_HKCR:
	case ID_EDIT_NEW_HKCC:
	case ID_EDIT_NEW_HKCU:
	case ID_EDIT_NEW_HKLM:
	case ID_EDIT_NEW_HKU:
		{
			tstring jpereg = gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");

			if( !jpeRegKey::Init(jpereg.c_str()) ) break;

			HKEY hKey = NULL;

			switch( ctrlID )
			{
			case ID_EDIT_NEW_HKCR: hKey = HKEY_CLASSES_ROOT;   break;
			case ID_EDIT_NEW_HKCC: hKey = HKEY_CURRENT_CONFIG; break;
			case ID_EDIT_NEW_HKCU: hKey = HKEY_CURRENT_USER;   break;
			case ID_EDIT_NEW_HKLM: hKey = HKEY_LOCAL_MACHINE;  break;
			case ID_EDIT_NEW_HKU:  hKey = HKEY_USERS;          break;
			}

			jpeRegKey reg;
			bool      okay = true;
			tstring   dumy = JPEAPPNM _T("DummyKey");
			LPCTSTR   dusz = dumy.c_str();
			okay           = okay && reg.Create(hKey, dusz) == ERROR_SUCCESS;
			okay           = okay && reg.Close()            == ERROR_SUCCESS;
			okay           = okay && reg.Open(hKey, NULL)   == ERROR_SUCCESS;
			okay           = okay && reg.DeleteSubKey(dusz) == ERROR_SUCCESS;
			okay           = okay && reg.Close()            == ERROR_SUCCESS;
			okay           = okay && jpeRegKey::Dump();

			if( okay )
			{
				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
			}
		}
		break;

	case ID_EDIT_NEW_FOLDER:
		{
			tstring curr = ContentsDirGet();
			bool    root = curr == (gRuntime.wrkpath + _T("\\JPE"));

			if( root )
			{
				ErrorMsg(hDlg,
					_T("Adding to the portable file system root is not allowed.\n\n")
					_T("Left click on the appropriate folder icon to browse into it first.\n")
					_T("If the appropriate folder does not yet exist, right click to add it."),
					_T(""));
			}
			else
			{
				int     nbr   = 1;
				tstring newf  = main::LoadText(_T("New Folder"));
				tstring name  = newf;
				HWND    hData = GetDlgItem(hDlg, IDC_CONTENTS);
				tstring base  = curr + _T("\\");
				tstring dir   = base + name;

				while( !CreateDirectory(dir.c_str(), NULL) )
				{
					name = newf + _T(" (") + string::totstr(nbr++) + _T(")");
					dir  = base + name;
				}

				SetCfgsList(hDlg);
				SetTitle(hDlg, true);

				LVFINDINFO fi    = { LVFI_STRING, name.c_str() };
				int        item  =   ListView_FindItem(hData, -1, &fi);
				if(        item !=  -1 )
						   PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hData);
			}
		}
		break;

	case ID_EDIT_NEW_KEY:
	case ID_EDIT_NEW_DWORD:
	case ID_EDIT_NEW_STRING:
	case ID_EDIT_NEW_ESTRING:
	case ID_EDIT_NEW_MSTRING:
		{
			tstring hcursz;
			HKEY    hcur = NULL;
			tstring curr = ContentsRegGet(hcur, hcursz);
			bool    root = hcur == 0 && curr == _T("");

			if( root )
			{
				ErrorMsg(hDlg,
					_T("Adding to the portable registry root is not allowed.\n\n")
					_T("Left click on the appropriate key icon to browse into it first.\n")
					_T("If the appropriate key does not yet exist, right click to add it."),
					_T(""));
			}
			else
			{
				DWORD type = -1;

				switch( ctrlID )
				{
				case ID_EDIT_NEW_KEY:     type = 0;             break;
				case ID_EDIT_NEW_DWORD:   type = REG_DWORD;     break;
				case ID_EDIT_NEW_STRING:  type = REG_SZ;        break;
				case ID_EDIT_NEW_ESTRING: type = REG_EXPAND_SZ; break;
				case ID_EDIT_NEW_MSTRING: type = REG_MULTI_SZ;  break;
				}

				if( type == -1 ) break;

				jpeRegKey reg1, reg2;
				bool      okay   = false;
				LPCTSTR   label  = type == 0 ? _T("New Key") : _T("New Value");
				tstring   newobj = main::LoadText(label);
				tstring   jpereg = gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");

				if( !path::Exists(jpereg) )                           break;
				if( !jpeRegKey::Init(jpereg.c_str()) )                break;
				if( reg1.Open(hcur, curr.c_str() ) != ERROR_SUCCESS ) break;

				if( type == 0 )
				{
					if( reg2.Create(reg1.Key(), newobj.c_str()) == ERROR_SUCCESS )
					{
						reg2.Close();
						okay = true;
					}
				}
				else
				{
					DWORD  regdw =  0;
					tchar* regsz = _T("\0\0");
					BYTE*  data  =  NULL;
					DWORD  szdt  =  0;

					switch( type )
					{
					case REG_SZ:        data = (BYTE*) regsz; szdt = sizeof(tchar);   break;
					case REG_DWORD:     data = (BYTE*)&regdw; szdt = sizeof(regdw);   break;
					case REG_EXPAND_SZ: data = (BYTE*) regsz; szdt = sizeof(tchar);   break;
					case REG_MULTI_SZ:  data = (BYTE*) regsz; szdt = sizeof(tchar)*2; break;
					}

					if( reg1.SetValueEx(newobj.c_str(), 0, type, data, szdt) == ERROR_SUCCESS )
					{
						okay = true;
					}
				}

				reg1.Close();

				if( okay )
				{
					jpeRegKey::Dump();
					SetCfgsList(hDlg);
					SetTitle(hDlg, true);

					HWND       hRegr =   GetDlgItem(hDlg, IDC_REGISTRY);
					LVFINDINFO fi    = { LVFI_STRING, newobj.c_str() };
					int        item  =   ListView_FindItem(hRegr, -1, &fi);
					if(        item !=  -1 )
							   PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hRegr);
				}
			}
		}
		break;

	case ID_EDIT_PASTE:
		{
			HWND hFocus = GetFocus();
			HWND hApps  = GetDlgItem(hDlg, IDC_APPS);
			HWND hData  = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr  = GetDlgItem(hDlg, IDC_REGISTRY);

			if( hFocus == hApps )
			{
				int item  =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
				if( item != -1 )
				{
					if( OpenClipboard(hDlg) )
					{
						HDROP hDrop = (HDROP)GetClipboardData(CF_HDROP);

						if( hDrop )
						{
							RunApp(hDlg, hDlg, item, hDrop);

							CloseClipboard();
							break;
						}
					}
				}
			}
			else
			if( hFocus == hData && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS )
			{
				if( OpenClipboard(hDlg) )
				{
					HDROP hDrop = (HDROP)GetClipboardData(CF_HDROP);

					if( hDrop )
					{
						if( !CopyDroppedFiles(hData, hDrop) )
						{
						}
					}

					CloseClipboard();
				}
			}
			else
			if( hFocus == hRegr && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABREGISTRY )
			{
				tstring hcursz;
				HKEY    hcur = NULL;
				tstring curr = ContentsRegGet(hcur, hcursz);
				bool    root = hcur == 0 && curr == _T("");

				if( root )
				{
					ErrorMsg(hDlg,
						_T("Pasting to the portable registry root is not allowed.\n\n")
						_T("Left click on the appropriate key icon to browse into it first.\n")
						_T("If the appropriate key does not yet exist, right click to add it."),
						_T(""));
					break;
				}

				tstring jpereg = gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");

				if( !jpeRegKey::Init(jpereg.c_str()) ) break;
				if( !OpenClipboard(hDlg) )             break;

				HANDLE hDrop = GetClipboardData(gRuntime.cfRegDrop);
				PVOID  pDrop = GlobalLock(hDrop);

				if( !pDrop )
				{
					CloseClipboard();
					break;
				}

				static HKEY    hKeys[] = {     HKEY_CLASSES_ROOT,       HKEY_CURRENT_CONFIG,       HKEY_CURRENT_USER,       HKEY_LOCAL_MACHINE,       HKEY_USERS   };
				static LPCTSTR keyps[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_CONFIG"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS") };

				bool      okay     =  true;
				DROPREGS* pDropReg = (DROPREGS*)pDrop;
				LPCTSTR   pFiles   = (LPCTSTR)((BYTE*)pDropReg + pDropReg->pPaths);

				pFiles += _tcslen(pFiles) + 1; // ignore portable reg path for now

//				path = string::totstr(lvi.lParam) + delim + hcursz + delim + curr + delim + name;
//				          11111111112222222222333333333344444444445555555555
//				012345678901234567890123456789012345678901234567890123456789
//				0\\HKEY_CURRENT_USER\\Software\Microsoft\\CurrentVersion

				BYTE*     data;
				HKEY      frhKey;
				bool      frvalue;
				DWORD     type,   szdt;
				jpeRegKey regfr,  regto;
				tstring   delim   = _T("\\\\"), frpath, frhcursz, frcurr, frname, tocurr;
				size_t    delimsz =  delim.size(), delim1, delim2, delim3;

				while( *pFiles && okay )
				{
					frpath   = pFiles;
					delim1   = frpath.find  (delim,          0);
					delim2   = frpath.find  (delim,          delim1+delimsz);
					delim3   = frpath.find  (delim,          delim2+delimsz);
					frvalue  = frpath.substr(0,              delim1) == _T("1");
					frhcursz = frpath.substr(delim1+delimsz, delim2-delim1-delimsz);
					frcurr   = frpath.substr(delim2+delimsz, delim3-delim2-delimsz);
					frname   = frpath.substr(delim3+delimsz);
					frhKey   = NULL;

					for( int k = 0; k < SIZEOF(hKeys); k++ )
					{
						if( frhcursz == keyps[k] )
						{
							frhKey   =  hKeys[k];
							break;
						}
					}

					if( frhKey &&  frvalue )
					{
						type   = 0;
						data   = NULL;
						szdt   = 0;
						okay   = okay && regfr.Open(frhKey, frcurr.c_str()) == ERROR_SUCCESS;
						okay   = okay && regto.Open(hcur,   curr.c_str())   == ERROR_SUCCESS;
						okay   = okay && regfr.QueryValueEx(frname.c_str(), 0, &type, data, &szdt) == ERROR_SUCCESS;
						okay   = okay && (data = new BYTE[szdt+1]) != NULL;
						okay   = okay && regfr.QueryValueEx(frname.c_str(), 0, &type, data, &szdt) == ERROR_SUCCESS;
						okay   = okay && regto.SetValueEx  (frname.c_str(), 0,  type, data,  szdt) == ERROR_SUCCESS;
						okay   = okay && regfr.Close() == ERROR_SUCCESS;
						okay   = okay && regto.Close() == ERROR_SUCCESS;
						if( data ) delete [] data;
					}
					else
					if( frhKey && !frvalue )
					{
						frcurr = frcurr.size() ? frcurr + _T("\\") + frname : frname;
						tocurr = curr.size()   ? curr   + _T("\\") + frname : frname;
						okay   = okay && regfr.Open  (frhKey, frcurr.c_str()) == ERROR_SUCCESS;
						okay   = okay && regto.Create(hcur,   tocurr.c_str()) == ERROR_SUCCESS;
						okay   = okay && regfr.CopyTo(regto);
						okay   = okay && regfr.Close() == ERROR_SUCCESS;
						okay   = okay && regto.Close() == ERROR_SUCCESS;
					}

					pFiles += frpath.size() + 1;
				}

				GlobalUnlock(hDrop);

				if( okay )
				{
					jpeRegKey::Dump();

					SetCfgsList(hDlg);
					SetTitle(hDlg, true);

//					HWND       hRegr =   GetDlgItem(hDlg, IDC_REGISTRY);
//					LVFINDINFO fi    = { LVFI_STRING, newobj.c_str() };
//					int        item  =   ListView_FindItem(hRegr, -1, &fi);
//					if(        item !=  -1 )
//						   PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hRegr);
				}
			}

			CloseClipboard();
		}
		break;

	case ID_EDIT_PKG_PREFS:
		{
			tstring cfgpath = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
			int     curcfg  = GetPrivateProfileInt(_T("Package"), _T("Vers"), -1, cfgpath.c_str());

			if( curcfg != CURPACKAGVERS )
			{
				tstring  msg = _T("The Package Settings Special folders list's storage and ")
							   _T("merge indicators are invalid if the package is not using ")
							   _T("the current version configuration.\n\n")
							   _T("Use Edit->Upgrade Package to upgrade the package's ")
							   _T("configuration so that it is current.");

				ErrorMsg(hDlg, msg.c_str(), _T(""));
				break;
			}

			if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_PACKAGE_PREFS), hDlg, PackageDlgProc, (LPARAM)NULL) == IDOK )
			{
				LoadCfgWFS();
				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
			}
		}
		break;

	case ID_EDIT_REFRESH:
		{
			SetCfgsList(hDlg);
		}
		break;

	case ID_EDIT_REN_LAUNCHER:
		{
			HWND hApps  =  GetDlgItem(hDlg, IDC_APPS);
			int  item   =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
			if(  item  != -1 )
				 ListView_EditLabel(hApps, item);
		}
		break;

	case ID_EDIT_RENAME:
		{
			HWND hData = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr = GetDlgItem(hDlg, IDC_REGISTRY);

			if( GetFocus() == hData && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS )
			{
				if( ListView_GetSelectedCount(hData) == 1 )
				{
					int item =   ListView_GetNextItem(hData, -1, LVNI_SELECTED);
					if( item != -1 )
					{
						tchar                                text[1024] = _T("");
						ListView_GetItemText(hData, item, 0, text, SIZEOF(text));

						if( *text && _tcscmp(text, GOBACKLABEL) != 0 )
						{
							tstring path = ContentsDirGet() + _T("\\") + text;

							if( path::Exists(path) )
							   PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hData);
						}
					}
				}
			}
			else
			if( GetFocus() == hRegr && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABREGISTRY )
			{
				if( ListView_GetSelectedCount(hRegr) != 1 ) break;

				int item =   ListView_GetNextItem(hRegr, -1, LVNI_SELECTED);
				if( item == -1 ) break;

				tchar  text[1024] =  _T("");
				LVITEM lvi        = { LVIF_PARAM | LVIF_TEXT, item, 0, 0, 0, text, SIZEOF(text), -1 };

				if( !ListView_GetItem(hRegr, &lvi) )  break;
				if( !text[0] )                        break;
				if( _tcscmp(text, GOBACKLABEL) == 0 ) break;

				HKEY      hcur;
				jpeRegKey reg;
				tstring   hcursz;
				bool      iskey  = lvi.lParam ==  0;
				tstring   curr   = ContentsRegGet(hcur, hcursz);
				tstring   path   = curr;
				path            += path.size() && iskey ?  _T("\\") : _T("");
				path            += iskey                ?   text    : _T("");
				tstring   jpereg = gRuntime.wrkpath     +  _T("\\JPE\\jauntePE.reg");
				bool      root   = hcur == 0 && curr    == _T("");

				if(  root )                                          break;
				if( !path::Exists(jpereg) )                          break;
				if( !jpeRegKey::Init(jpereg.c_str()) )               break;
				if(  reg.Open(hcur, path.c_str()) != ERROR_SUCCESS ) break;

				if( iskey || (!iskey && reg.QueryValueEx(text, NULL, NULL, NULL, NULL) == ERROR_SUCCESS) )
				{
					PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hRegr);
				}

				reg.Close();
			}
		}
		break;

	case ID_EDIT_SET_DEF:
		{
			HWND hData =  GetDlgItem(hDlg, IDC_CONTENTS);
			int  item  =  ListView_GetNextItem(hData, -1, LVNI_SELECTED);
			if(  item == -1 ) break;

			tchar                                text[1024] = _T("");
			ListView_GetItemText(hData, item, 0, text, SIZEOF(text));
			if( !text[0] ) break;

			tstring                path;
			if( !GetAppInPkg(hDlg, path) ) break;
//			tstring                   path;
//			if( !GetAppLauncher(hDlg, path) ) break;

			tstring sfp      =  main::GetJPESpecialFolderPath(path);
			tstring jpesfp   =  gRuntime.wrkpath + _T("\\JPE\\") + sfp;
			tstring pathend  =  path.substr(jpesfp.size());
			int     sfpn     =  main::GetJPESpecialFolderName(sfp);
			tstring exeregp  = _T("\"%JPE") + string::totstr(sfpn) + _T("L%") + pathend + _T("\" \"%1\"");
			tstring docext   =  string::split(text, false, false, false, true);
			docext           =  docext.size() > 1 ? docext.substr(1) : _T("");
			tstring docfile  =  docext + _T("file");
			tstring docdesc  =  docext + _T(" Document");
			tstring jpereg   =  gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");
			tstring jpecfg   =  gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
/*			tstring hkcr     = _T("HKEY_CLASSES_ROOT\\");
			tstring hkcrkey1 =  hkcr         + _T(".") +  docext;
			tstring hkcrkey2 =  hkcr         +  docext + _T("file");
			tstring hkcrkey3 =  hkcrkey2     + _T("\\shell\\open\\command");
			tstring hkcrval1 = _T("hex(1):") +  string::tohext(docfile);
			tstring hkcrval2 = _T("hex(1):") +  string::tohext(docdesc);
			tstring hkcrval3 = _T("hex(2):") +  string::tohext(exeregp);
			tstring hkcukey1 = _T("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\.") + docext;*/

/*			if( IsBinaryJPEReg(jpereg, hDlg) ) break;

			if( !path::Exists(jpereg) )
			{
				LPCSTR hdr   = "Windows Registry Editor Version 5.00\n\n";
				DWORD  writ  =  strlen(hdr)*sizeof(hdr[0]);
				HANDLE hFile =  CreateFile(jpereg.c_str(), GENERIC_WRITE, 0, NULL, CREATE_NEW, 0, NULL);
				if(    hFile == INVALID_HANDLE_VALUE ) break;
				BOOL   okay1 =  WriteFile(hFile, hdr, writ, &writ, NULL);
				BOOL   okay2 =  CloseHandle(hFile);
				if(   !okay1 )  break;
			}

			WritePrivateProfileString(hkcrkey1.c_str(),      _T("@"),  hkcrval1.c_str(), jpereg.c_str());
			WritePrivateProfileString(hkcrkey2.c_str(),      _T("@"),  hkcrval2.c_str(), jpereg.c_str());
			WritePrivateProfileString(hkcrkey3.c_str(),      _T("@"),  hkcrval3.c_str(), jpereg.c_str());

			WritePrivateProfileString(_T("RegistryInclude"), _T("88"), hkcrkey1.c_str(), jpecfg.c_str());
			WritePrivateProfileString(_T("RegistryInclude"), _T("89"), hkcukey1.c_str(), jpecfg.c_str());

			WritePrivateProfileString(_T("RegistryIgnore"),  _T("88"), hkcrkey1.c_str(), jpecfg.c_str());
			WritePrivateProfileString(_T("RegistryIgnore"),  _T("89"), hkcukey1.c_str(), jpecfg.c_str());

			if( GetPrivateProfileInt(_T("Registry"), _T("Use"), -1, jpecfg.c_str()) != 1 )
			{
				ErrorMsg(hDlg, _T("The package does not include portable registry storage.\n\n")
							   _T("Which means the portable app you chose to use as the doc ")
							   _T("type's default app will not be used except via ") JPEAPPNM
							   _T("'s Package Contents tab."), _T(""));
			}*/

			if( !IsRuntimeOkay(hDlg) ) break;

			jpeRegKey reg;

			if( !jpeRegKey::Init(jpereg.c_str()) )
			{
				ErrorMsg(hDlg, _T("Unable to initialize the portable registry."), _T(""));
				break;
			}

			bool    okayc    =  true;
			bool    okays    =  true;
			tstring hkcrkey1 = _T(".")   +  docext;
			tstring hkcrkey2 =  docext   + _T("file");
			tstring hkcrkey3 =  hkcrkey2 + _T("\\shell\\open\\command");
			tstring hkcukey1 = _T("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\.") + docext;

			okayc = okayc && reg.Create(HKEY_CLASSES_ROOT, hkcrkey1.c_str()) == ERROR_SUCCESS;
			okays = okayc && reg.SetValue(NULL, REG_SZ, docfile.c_str(), docfile.size()*sizeof(tchar)) == ERROR_SUCCESS;
			okayc = okayc && reg.Close() == ERROR_SUCCESS;
			okayc = okayc && reg.Create(HKEY_CLASSES_ROOT, hkcrkey2.c_str()) == ERROR_SUCCESS;
			okays = okayc && reg.SetValue(NULL, REG_SZ, docdesc.c_str(), docdesc.size()*sizeof(tchar)) == ERROR_SUCCESS;
			okayc = okayc && reg.Close() == ERROR_SUCCESS;
			okayc = okayc && reg.Create(HKEY_CLASSES_ROOT, hkcrkey3.c_str()) == ERROR_SUCCESS;
			okays = okayc && reg.SetValue(NULL, REG_SZ, exeregp.c_str(), exeregp.size()*sizeof(tchar)) == ERROR_SUCCESS;
			okayc = okayc && reg.Close() == ERROR_SUCCESS;

			if( okayc && okays )
			{
				jpeRegKey::Dump();

				WritePrivateProfileString(_T("RegistryInclude"), _T("88"), hkcrkey1.c_str(), jpecfg.c_str());
				WritePrivateProfileString(_T("RegistryInclude"), _T("89"), hkcukey1.c_str(), jpecfg.c_str());

				WritePrivateProfileString(_T("RegistryIgnore"),  _T("88"), hkcrkey1.c_str(), jpecfg.c_str());
				WritePrivateProfileString(_T("RegistryIgnore"),  _T("89"), hkcukey1.c_str(), jpecfg.c_str());

				if( GetPrivateProfileInt(_T("Registry"), _T("Use"), -1, jpecfg.c_str()) != 1 )
				{
					ErrorMsg(hDlg, _T("The package does not include portable registry storage.\n\n")
								   _T("Which means the portable app you chose to use as the doc ")
								   _T("type's default app will not be used except via ") JPEAPPNM
								   _T("'s Package Contents tab."), _T(""));
				}

				GetPkgsSize(hDlg, false);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, true);
			}
			else
			{
				ErrorMsg(hDlg, _T("Unable to complete the request due to a portable registry error."), _T(""));
			}
		}
		break;

	case ID_EDIT_SETTINGS:
		{
			if( DialogBox(gRuntime.hModule, MAKEINTRESOURCE(IDD_PREFS), hDlg, PrefsDlgProc) == IDOK )
			{
				MainUpdateLocale(hDlg);
			}
		}
		break;

	case ID_EDIT_UPGRADERT:
		{
			pkgLauncher lcfg;
//			int         type, vers;
			tstring     apth, fpth, lpth;
			tstring     curDir     = ContentsDirGet();
			tstring     jpeDir     = gRuntime.wrkpath + _T("\\JPE\\");
			tstring     jplCurPath = gRuntime.dir     + _T("\\Toolbox\\JPEPortable.exe");
//			tstring     cfgCurPath = boxDir           + _T("Configs\\");
			tstring     cfgNewPath = jpeDir           + _T("JauntePE_jauntePE.ini");
			tstring     dllCurPath = gRuntime.dir     + _T("\\Runtime\\jauntePE\\min\\jauntePE.dll");
			tstring     dllNewPath = jpeDir           + _T("jauntePE.dll");
			tstring     regCurPath = jpeDir           + _T("jauntePE.reg");
			int         curcfg     = GetPrivateProfileInt(_T("Package"), _T("Vers"), -1, cfgNewPath.c_str());
			LPCTSTR     jpthsz     = jpeDir.c_str();
			size_t      jpthlen    = jpeDir.size();
			bool        installer  = false;
			bool        packaged   = false;
			bool        changed    = false;
			bool        regokay    = IsRuntimeOkay();

			main::SetCursor(true);
			main::SetStatusText(hDlg, main::LoadText(_T("Upgrading...")));

			if( CopyFile(dllCurPath.c_str(), dllNewPath.c_str(), FALSE) )
			{
				changed = true;

				if( !regokay )
				{
					jpeRegKey reg;

					if( jpeRegKey::Init(regCurPath.c_str()) )
						jpeRegKey::Dump();
				}

				if( curcfg != CURPACKAGVERS )
				{
					tstrings regexck = gRuntime.regexck;
					tstrings regexcv = gRuntime.regexcv;
					tstrings reginck = gRuntime.reginck;
					tstrings regincv = gRuntime.regincv;
					tstrings regignk = gRuntime.regignk;
					tstrings regignv = gRuntime.regignv;
					tstrings wfsexck = gRuntime.wfsexck;
					tstrings wfsexcv = gRuntime.wfsexcv;
					tstrings wfsinck = gRuntime.wfsinck;
					tstrings wfsincv = gRuntime.wfsincv;
					tstrings wfsignk = gRuntime.wfsignk;
					tstrings wfsignv = gRuntime.wfsignv;
					tstrings wfspclk = gRuntime.wfspclk;
					tstrings wfspclv = gRuntime.wfspclv;

					gContents.Lock();
					NewWorkSetup(0, 0, 0, 0);
					SetWFSCurr(curDir);
					LoadCfgWFS();
					gContents.Unlock();

					for( size_t i = 0; i < regexck.size(); i++ )
						WritePrivateProfileString(_T("RegistryExclude"), regexck[i].c_str(), regexcv[i].c_str(), cfgNewPath.c_str());

					for( size_t i = 0; i < reginck.size(); i++ )
						WritePrivateProfileString(_T("RegistryInclude"), reginck[i].c_str(), regincv[i].c_str(), cfgNewPath.c_str());

					for( size_t i = 0; i < regignk.size(); i++ )
						WritePrivateProfileString(_T("RegistryIgnore"),  regignk[i].c_str(), regignv[i].c_str(), cfgNewPath.c_str());

					if( curcfg == 1 && wfsexcv.size() == 1 && wfsexcv[0] == _T("*") )
					{
						// skip excs and incs since they'll conflict with new method
					}
					else
					{
						for( size_t i = 0; i < wfsexck.size(); i++ )
						{
							tstring path = main::GetSpecialFolderPathTokenize(wfsexcv[i]);
							WritePrivateProfileString(_T("FilesystemExclude"), wfsexck[i].c_str(), path.c_str(), cfgNewPath.c_str());
						}

						for( size_t i = 0; i < wfsinck.size(); i++ )
						{
							tstring path = main::GetSpecialFolderPathTokenize(wfsincv[i]);
							WritePrivateProfileString(_T("FilesystemInclude"), wfsinck[i].c_str(), path.c_str(), cfgNewPath.c_str());
						}
					}

					for( size_t i = 0; i < wfsignk.size(); i++ )
					{
						tstring path = main::GetSpecialFolderPathTokenize(wfsignv[i]);
						WritePrivateProfileString(_T("FilesystemIgnore"), wfsignk[i].c_str(), path.c_str(), cfgNewPath.c_str());
					}

					for( size_t i = 0; i < wfspclk.size(); i++ )
						WritePrivateProfileString(_T("SpecialFolders"), wfspclk[i].c_str(), wfspclv[i].c_str(), cfgNewPath.c_str());
				}

				version cver(jplCurPath);
				wstring cbld = cver.GetSpecialBuild(), lbld;

				for( size_t l = 0; l < gRuntime.launchs.size(); l++ )
				{
					version lver(gRuntime.launchs[l]);
					lbld =  lver.GetSpecialBuild();

//					if( !GetLauncherCfg(gRuntime.launchs[l], type, vers, apth) )
					if( !GetLauncherCfg(gRuntime.launchs[l], lcfg) || (lbld != cbld)  )
					{
						apth = lcfg.apath;
						fpth = main::Detokenize(apth);
						fpth = path::RelPathToAbs(gRuntime.wrkpath, fpth);

						if( path::IsApp(fpth) )
						{
//							installer = type == 0;
//							packaged  = fpth.size() > jpthlen && 
//									   _tcsnicmp(fpth.substr(0, jpthlen).c_str(), jpthsz, jpthlen) == 0;

//							AddLauncher(hDlg, fpth.c_str(), installer, packaged, false, lpth);
							SetLauncherCfg(hDlg, gRuntime.launchs[l], lcfg, lpth);
						}
					}
				}

				main::SetStatusText(hDlg);
				main::SetCursor(false);

				GetPkgsSize(hDlg, false);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, changed, changed);
			}
			else
			{
			}
		}
		break;

	case IDC_ADD_FONT:
		{
			tstrings           paths;
			if( GetFonts(hDlg, paths) )
				AddFonts(hDlg, paths);
		}
		break;

	case IDC_IMPORT_DATA:
		{
			tstrings          paths;
			if( GetDocs(hDlg, paths) )
				AddDocs(hDlg, paths);
		}
		break;

	case IDC_IMPORT_DATADIR:
		{
			tstrings             paths;
			if( GetDocDirs(hDlg, paths) )
				AddDocDirs(hDlg, paths);
		}
		break;

	case IDC_LAUNCHPKG:
		{
			HWND hCtrl =  GetDlgItem(hDlg, IDC_CONTENTS);
			int  item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
			if(  item != -1 )
			{
				tchar                                text[1024] = _T("");
				ListView_GetItemText(hCtrl, item, 0, text, SIZEOF(text));

				tstring path = ContentsDirGet() + _T("\\") + text;

				if( path::IsApp(path) )
				{
					tstring                                         lpath;
					if( AddLauncher(hDlg, path, false, true, false, lpath) )
						SelApp(hDlg, lpath);
				}
			}
		}
		break;

	default:
		{
			if( ctrlID >= IDC_PACKAGE_1 )
			{
				if( ctrlID - IDC_PACKAGE_1 < gProps.recents.size() )
					PostMessage(hDlg, WM_APP_COMMAND, IDC_FILE_OPEN, ctrlID);
			}
		}
		break;
	}

	return ret;
}
/*
// ----------------------------------------------------------------------------
LRESULT CALLBACK EditLabelProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static RECT lr = { 0, 0, 0, 0 };

	if( uMsg == WM_APP_LVRENAME )
	{
		lr         = *(RECT*)lParam;
		lr.right  -= lr.left;
		lr.bottom -= lr.top;

		SetWindowPos(hWnd, NULL, lr.left, lr.top, lr.right, lr.bottom, SWP_NOZORDER);
		return 0;
	}
	else
	if( uMsg == WM_WINDOWPOSCHANGING )
	{
		WINDOWPOS* pWP = (WINDOWPOS*)lParam;

		if( pWP->x  != lr.left  || pWP->y  != lr.top ||
			pWP->cx != lr.right || pWP->cy != lr.bottom )
		{
			SetWindowPos(hWnd, NULL, lr.left, lr.top, lr.right, lr.bottom, SWP_NOZORDER);
			return 0;
		}
	}

	return CallWindowProc((WNDPROC)GetProp(hWnd, JPEAPPNM), hWnd, uMsg, wParam, lParam);
}*/

// ----------------------------------------------------------------------------
BOOL MainNotify(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	BOOL ret = FALSE;

	if( cmdID == TTN_GETDISPINFO )
	{
		HWND hTabs = GetDlgItem(hDlg, IDC_TABS);

		if( hCtrl == TabCtrl_GetToolTips(hTabs) )
		{
			RECT  r;
			POINT p;
			int   n = TabCtrl_GetItemCount(hTabs);

			for( int i = 0; i < n; i++ )
			{
				if( TabCtrl_GetItemRect(hTabs, i, &r) )
				{
					MapWindowPoints(hTabs, NULL, (POINT*)&r, 2);

					if( GetCursorPos(&p) && PtInRect(&r, p) )
					{
						SetHelpText(hDlg, IDC_TABS+i);
						break;
					}
				}
			}
		}
		else
		{
			SetHelpText(hDlg, 0);
		}

		return ret;
	}

	if( cmdID == LVN_HOTTRACK )
	{
		NMLISTVIEW* pLV = (NMLISTVIEW*)pNMH;

		if( ctrlID == IDC_SETTINGS )
		{
			if( pLV->iSubItem == 0 )
			{
				LVITEM lvi = { LVIF_PARAM, pLV->iItem, 0, 0, 0, 0, 0, 0, -1 };

				if( ListView_GetItem(hCtrl, &lvi) )
				{
					if( (lvi.lParam & LVFF_FANCY_EDIT) == LVFF_FANCY_EDIT )
						SetCursor(LoadCursor(NULL, IDC_HAND));
				}
			}

			// don't ever allow auto-selection - this doesn't work on Vista so we get
			// around that bug by calling ListView_SetHoverTime with a very large value

			pLV->iItem = -1;
			return 1;
		}
	}

	if( ctrlID == IDC_TABS )
	{
		if( cmdID == TCN_SELCHANGE )
		{
			int  tab     =   TabCtrl_GetCurSel(hCtrl);
			HWND hCfgs   =   GetDlgItem(hDlg, IDC_SETTINGS);
			HWND hData   =   GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr   =   GetDlgItem(hDlg, IDC_REGISTRY);
			HWND hWnds[] = { hCfgs, hCfgs, hData, hRegr };
			HWND hShow   =   hWnds[tab];

			SetCfgsList (hDlg,  tab);
			EnableWindow(hShow, TRUE);
			ShowWindow  (hShow, SW_SHOW);

			for( int w = 0; w < SIZEOF(hWnds); w++ )
			{
				if( hWnds[w] != hShow )
				{
					EnableWindow(hWnds[w], FALSE);
					ShowWindow  (hWnds[w], SW_HIDE);
				}
			}

			DragAcceptFiles(hData, tab == 2);
		}

		return ret;
	}

	if( ctrlID == IDC_TOOLBAR )
	{
		LPNMTOOLBAR pNMTB = (LPNMTOOLBAR)pNMH;

		if( cmdID == TBN_DROPDOWN )
		{
			RECT                                                  br;
			SendMessage(hCtrl, TB_GETRECT, pNMTB->iItem, (LPARAM)&br);
			MapWindowPoints(hCtrl, NULL, (POINT*)&br, 2);

			HMENU hMenu   =  LoadMenu(gRuntime.hModule, MAKEINTRESOURCE(IDR_POPUP));
			int   subMenu = -1;

			switch( pNMTB->iItem )
			{
			case IDC_FILE_NEW:
				{
					subMenu = POPUPNEW;
				}
				break;

			case IDC_FILE_OPEN:
				{
					subMenu = POPUPOPEN;

					HMENU hSubMenu = GetSubMenu(hMenu, subMenu);

					if( hSubMenu )
						SetRecentsMenu(hSubMenu);
				}
				break;

//			case IDC_FILE_ADD_APP:
			case IDC_EDIT_ADD:
				{
					subMenu = POPUPADD;
				}
				break;
			}

			if( subMenu > -1 )
			{
				HMENU hPopup = GetSubMenu(hMenu, subMenu);

				if( hPopup )
				{
					main::LoadText(hPopup);

					int cmd = (UINT)TrackPopupMenu(hPopup, TPM_NONOTIFY | TPM_RETURNCMD, br.left, br.bottom, 0, hDlg, 0);
					if( cmd )
						PostMessage(hDlg, WM_APP_COMMAND, pNMTB->iItem, cmd);
				}
			}

			DestroyMenu(hMenu);
		}
		else
		if( cmdID == TBN_HOTITEMCHANGE )
		{
			LPNMTBHOTITEM pTBHI = (LPNMTBHOTITEM)pNMH;

			if( (pTBHI->dwFlags & HICF_MOUSE) == HICF_MOUSE )
			{
				if( (pTBHI->dwFlags & HICF_LEAVING) == HICF_LEAVING )
				{
					SetHelpText(hDlg, 0);
				}

				if( (pTBHI->dwFlags & HICF_ENTERING) == HICF_ENTERING ||
					(pTBHI->dwFlags & HICF_OTHER)    == HICF_OTHER )
				{
					SetHelpText(hDlg, pTBHI->idNew);
				}
			}
		}

		return ret;
	}

	if( ctrlID == IDC_APPS )
	{
		ret = MainNotifyApps(hDlg, cmdID, ctrlID, hCtrl, pNMH);
	}

	if( ctrlID == IDC_CONTENTS )
	{
		ret = MainNotifyContents(hDlg, cmdID, ctrlID, hCtrl, pNMH);
	}

	if( ctrlID == IDC_REGISTRY )
	{
		ret = MainNotifyRegistry(hDlg, cmdID, ctrlID, hCtrl, pNMH);
	}

	if( ctrlID == IDC_SETTINGS )
	{
		ret = MainNotifySettings(hDlg, cmdID, ctrlID, hCtrl, pNMH);
	}

	return ret;
}

// ----------------------------------------------------------------------------
BOOL MainNotifyApps(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	BOOL ret = FALSE;

	if( cmdID == LVN_ITEMACTIVATE )
	{
		SetCfgsList(hDlg, TABLAUNCHER);

		LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

		int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
		if( item != -1 )
		{
			LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };

			if( ListView_GetItem(hCtrl, &lvi) )
			{
				size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;

				if( launcher >= 0 && launcher < gRuntime.launchs.size() )
				{
					RunApp(hDlg, hDlg, item, _T(""));
				}
			}
		}
	}
	else
	if( cmdID == LVN_ITEMCHANGED )
	{
		SetCfgsList(hDlg, TABLAUNCHER);
	}
	else
	if( cmdID == LVN_BEGINLABELEDIT )
	{
		tchar         text[1024] = _T("");
		NMLVDISPINFO* pDI        = (NMLVDISPINFO*)pNMH;

		ListView_GetItemText(hCtrl, pDI->item.iItem, 0, text, SIZEOF(text));

		if( *text )
		{
			tstring  name  = text;
			HWND     hEdit = ListView_GetEditControl(hCtrl);
			if(      hEdit )
					 SendMessage(hEdit, EM_SETLIMITTEXT, 50, 0);

			if( name.find(_T(" *")) == name.size()-2 )
			{
				name       = name.substr(0,  name.size()-2);
				HWND hEdit = ListView_GetEditControl(hCtrl);
				if(  hEdit )
					 SetWindowText(hEdit, name.c_str());
			}
		}
	}
	else
	if( cmdID == LVN_ENDLABELEDIT )
	{
		NMLVDISPINFO* pDI =  (NMLVDISPINFO*)pNMH;
		LVITEM        lvi = { LVIF_PARAM, pDI->item.iItem, 0, 0, 0, 0, 0, 0, -1 };

		if( ListView_GetItem(hCtrl, &lvi) )
		{
			size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;

			if( launcher >= 0 && launcher < gRuntime.launchs.size() )
			{
				if( pDI->item.pszText && *pDI->item.pszText )
				{
					tstring name   =  string::strip(pDI->item.pszText);
					tstring pkgexe =  gRuntime.launchs[launcher];
					tstring exefnm =  string::split(pkgexe, false, false, true, true);
					tstring wrkexe =  gRuntime.wrkpath + _T("\\") + exefnm;
					tstring launch =  pkgexe;
					bool    unpkgd = _tcsicmp(pkgexe.c_str(), wrkexe.c_str()) == 0;
					bool    okay   =  unpkgd; // launcher is in work dir

					if( name.size() )
					{
						if( !unpkgd )
						{
							if( (okay  =  CopyFile(pkgexe.c_str(), wrkexe.c_str(), FALSE) == TRUE) )
								launch =  wrkexe;
						}

						if( okay )
						{
//							ChgLauncherName(launch, name, true);
							ChgLauncherName(launch, name, false);
							SetAppsList(hDlg);
							SelApp     (hDlg, launch);
							SetCfgsList(hDlg, TABLAUNCHER);
							SetTitle   (hDlg, true, false);
//							ret = TRUE; // not needed since list rebuilt with above cfgs call
						}
					}
				}
			}
		}
	}
	else
	if( cmdID == NM_RCLICK )
	{
		NMLISTVIEW* pLV  = (NMLISTVIEW*)pNMH;

		if( pLV->iItem  >=  0 )
		{
			HMENU hMenu  =  LoadMenu(gRuntime.hModule, MAKEINTRESOURCE(IDR_POPUP));
			HMENU hPopup =  GetSubMenu(hMenu, POPUPAPPS);

			if( hPopup )
			{
				MapWindowPoints(hCtrl, NULL, (POINT*)&pLV->ptAction, 2);

				main::LoadText(hPopup);
				TrackPopupMenu(hPopup, 0, pLV->ptAction.x, pLV->ptAction.y, 0, hDlg, 0);
			}

			DestroyMenu(hMenu);
		}
	}
#ifdef LVFF_FANCY_DRAW
	else
	if( cmdID == NM_CUSTOMDRAW )
	{
		NMLVCUSTOMDRAW* pNMCD = (NMLVCUSTOMDRAW*)pNMH;

		switch( pNMCD->nmcd.dwDrawStage )
		{
		case CDDS_PREPAINT:
			{
				SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_NOTIFYITEMDRAW);
			}
			break;

		case CDDS_ITEMPREPAINT:
			{
				tchar      text[1024];
				RECT       rb, ri, rl;
				HDC        hDC    =   pNMCD->nmcd.hdc;
				int        item   =   pNMCD->nmcd.dwItemSpec;
				HWND       hList  =   pNMCD->nmcd.hdr.hwndFrom;
				LVITEM     lvi    = { LVIF_IMAGE | LVIF_PARAM | LVIF_STATE | LVIF_TEXT, item, 0, 0, LVIS_FOCUSED | LVIS_SELECTED, text, SIZEOF(text), -1 };
				bool       gotIt  =   ListView_GetItem(hList, &lvi) == TRUE;
				HIMAGELIST hIL    =   ListView_GetImageList(hList, LVSIL_SMALL);
				bool       focus  =  (lvi.state  & LVIS_FOCUSED)     == LVIS_FOCUSED;
				bool       high   =  (lvi.state  & LVIS_SELECTED)    == LVIS_SELECTED;
				bool       error  =  (lvi.lParam & LVFF_FANCY_ERROR) == LVFF_FANCY_ERROR;
				COLORREF   bgclr  =   GetSysColor (high ? COLOR_HIGHLIGHT     : COLOR_WINDOW);
				COLORREF   fgtxt  =   GetSysColor (high ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT);
				COLORREF   bgprev =   SetBkColor  (hDC, bgclr);
				COLORREF   fgprev =   SetTextColor(hDC, error ? RGB(255, 0, 0) : fgtxt);
				int        bgmode =   SetBkMode   (hDC, TRANSPARENT);
				HBRUSH     hBrush =   CreateSolidBrush(bgclr);

				ListView_GetItemRect(hList, item, &rb, LVIR_BOUNDS);
				ListView_GetItemRect(hList, item, &ri, LVIR_ICON);
				ListView_GetItemRect(hList, item, &rl, LVIR_LABEL);

				rl.right -= rl.left; rl.bottom -= rl.top;

				FillRect(hDC, &rb, hBrush);
				DeleteObject(hBrush);

				if( focus )
					DrawFocusRect(hDC, &rb);

				ImageList_Draw(hIL, lvi.iImage, hDC, ri.left, ri.top, ILD_NORMAL);

				if( high )
					SelectObject(hDC, gRuntime.hFntApps);

				RECT rt = { 0, 0, rl.right, rl.bottom };

				DrawText(hDC, text, -1, &rt, DT_CALCRECT | DT_WORDBREAK | DT_WORD_ELLIPSIS);

				rt.right  -= rt.left;
				rt.bottom -= rt.top;

				rt.left    = rl.left;
				rt.right  += rt.left;
				rt.top     = rl.top + (rl.bottom - rt.bottom)/2;
				rt.bottom += rt.top;

				DrawText(hDC, text, -1, &rt, DT_WORDBREAK | DT_WORD_ELLIPSIS);

				SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_SKIPDEFAULT);
			}
			break;
		}
	}
#endif // LVFF_FANCY_DRAW

	return ret;
}

// ----------------------------------------------------------------------------
BOOL MainNotifyContents(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	BOOL    ret  = FALSE;
	tstring curr = ContentsDirGet();
	bool    root = curr == (gRuntime.wrkpath + _T("\\JPE"));

	switch( cmdID )
	{
	case LVN_ITEMACTIVATE:
		{
			KillTimer(hDlg, 0);

			LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

			int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
			if( item == -1 ) break;

//			tchar                                text[1024] = _T("");
//			ListView_GetItemText(hCtrl, item, 0, text, SIZEOF(text));
//			tstring name = text;
//
//			if( name.empty() ) break;

//			if( root )
//				name = main::GetJPESpecialFolder(shell::GetSpecialFolderName(name));

			tchar  text[1024] =  _T("");
			LVITEM lvi        = { LVIF_TEXT | LVIF_PARAM, item, 0, 0, 0, text, SIZEOF(text), 0, -1 };

			if( !ListView_GetItem(hCtrl, &lvi) ) break;
			if( !text[0] )                       break;

			tstring name = text;

			if( lvi.lParam != -1 )
			{
				name       = main::GetJPESpecialFolder(lvi.lParam);
				size_t pos = name.find(_T("\\"));

				if( pos   != tstring::npos )
					name   = name.substr(pos);
			}

			tstring path = curr + _T("\\") + name;

			if( name == GOBACKLABEL )
			{
				path =   curr + _T("\\..");

				tchar                             curr[1024];
				GetCurrentDirectory(SIZEOF(curr), curr);
				SetCurrentDirectory(path.c_str());
				GetCurrentDirectory(SIZEOF(text), text);
				SetCurrentDirectory(curr);
				SetWFSCurr(text);
				SetCfgsList(hDlg, TABCONTENTS);
				break;
			}

			if( !path::Exists(path) )
			{
				SetCfgsList(hDlg, TABCONTENTS);
				break;
			}

			if( path::IsDir(path) )
			{
				SetWFSCurr(path);
				SetCfgsList(hDlg, TABCONTENTS);
				break;
			}

			if( path::IsApp(path) )
			{
				tstring    file = string::split(path, false, false, true, true);
				tstringi   lpth = gRuntime.wrkpath + _T("\\") + file;
				tstringiIt it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);

				if( it  == gRuntime.launchs.end() )
				{
					lpth = gRuntime.pkgpath + _T("\\") + file;
					it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);
				}

				if( it  != gRuntime.launchs.end() )
				{
					int item  =  SelApp(hDlg, *it);
					if( item != -1 )
						RunApp(hDlg, hDlg, item, _T(""));
				}
				else
				{
					tstring msg = _T("There is no launcher for this app.\n\nRight click to add one.\n\nWould you like one added now.");

					if( ErrorMsg(hDlg, msg, _T(""), MB_YESNO | MB_ICONQUESTION) == IDYES )
						PostMessage(hDlg, WM_COMMAND, IDC_LAUNCHPKG, 0);
				}

				break;
			}

			// find the associated portable app path for the non-executable file, if any

			LONG    valsiz;
//			tstring hex,    docext, hkey;
			tstring docext, hkey;
//			bool    gotapp, gotext, gotval;
			bool    gotapp, gotext, gotval, okayo, okayq;

			tchar   val[1024] = _T("");
//			tstring hkcr      = _T("HKEY_CLASSES_ROOT\\");
			tstring jpereg    =  gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");
			docext            =  string::split(text, false, false, false, true);

//			if( IsBinaryJPEReg(jpereg, hDlg) ) break;
			if( !IsRuntimeOkay(hDlg) ) break;

			jpeRegKey reg;

			if( !jpeRegKey::Init(jpereg.c_str()) )
			{
				ErrorMsg(hDlg, _T("Unable to initialize the portable registry."), _T(""));
				break;
			}

			while( true )
			{
				gotapp = false;
				gotext = false;
				gotval = false;
//				hkey   = hkcr + docext + _T("\\shell\\open\\command");
				hkey   = docext + _T("\\shell\\open\\command");
				valsiz = SIZEOF(val);
				okayo  = reg.Open(HKEY_CLASSES_ROOT, hkey.c_str())   == ERROR_SUCCESS;
				okayq  = okayo && reg.QueryValue(NULL, val, &valsiz) == ERROR_SUCCESS;
				okayo  = okayo && reg.Close()                        == ERROR_SUCCESS;

//				if( GetPrivateProfileString(hkey.c_str(), _T("@"), _T(""), val, SIZEOF(val), jpereg.c_str()) )

				if( okayo && okayq )
				{
					gotapp = true;
					gotval = true;
				}
				else
				{
//					hkey   = hkcr + docext;
					hkey   = docext;
					valsiz = SIZEOF(val);
					okayo  = reg.Open(HKEY_CLASSES_ROOT, hkey.c_str())   == ERROR_SUCCESS;
					okayq  = okayo && reg.QueryValue(NULL, val, &valsiz) == ERROR_SUCCESS;
					okayo  = okayo && reg.Close()                        == ERROR_SUCCESS;

//					if( GetPrivateProfileString(hkey.c_str(), _T("@"), _T(""), val, SIZEOF(val), jpereg.c_str()) )
					if( okayo && okayq )
					{
						gotext = true;
						gotval = true;
					}
				}

				if( gotval )
				{
/*					hex = val;

					if( hex.size() <  8 )                break;
					if( hex.substr(0, 4) != _T("hex(") ) break;
					if( hex.substr(5, 2) != _T("):") )   break;

					switch( hex[4] )
					{
					case _T('1'):
					case _T('2'):
						{
							docext = string::fromhext(&hex[7]);
						}
						break;

					default:
						{
							gotapp = gotext = gotval = false;
						}
						break;
					}*/

					if( valsiz && *val )
						docext =   val;
					else
						gotapp =   gotext = gotval = false;
				}

				if( gotapp )
				{
					tstring app = docext;
					size_t  beg = app.find(_T("%JPE"));
					size_t  end = app.find(_T("L%"));

					if( beg != tstring::npos && end != tstring::npos && end == beg+6 )
					{
						int spn = _ttoi(app.c_str()+beg+4);
						app     = gRuntime.wrkpath + _T("\\JPE\\") + main::GetJPESpecialFolder(spn) + app.substr(end+2);
					}

					beg = app.find(_T("%1"));

					if( beg != tstring::npos )
					{
						app.replace(beg, 3, _T(""));
					}

					while( (beg = app.find(_T("\""))) != tstring::npos )
						app.replace(beg, 1, _T(""));

					tstring    file = string::split(app, false, false, true, true);
					file            = string::strip(file);
					tstringi   lpth = gRuntime.wrkpath + _T("\\") + file;
					tstringiIt it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);

					if( it  == gRuntime.launchs.end() )
					{
						lpth = gRuntime.pkgpath + _T("\\") + file;
						it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);
					}

					if( it  != gRuntime.launchs.end() )
					{
						path = _T("\"") + main::GetJPESpecialFolderSystSubf(path) + _T("\"");

						int item  =  SelApp(hDlg, *it);
						if( item != -1 )
							RunApp(hDlg, hDlg, item, path);
					}

					break;
				}
				else
				if( gotext )
				{
					// continue looping, looking for the entry with the shell open command
				}
				else
					break;
			}

			if( !gotapp )
			{
				tstring  msg = _T("There is no in-package app associated with this doc type.\n\nRight click to select one.\n\nWould you like to select one now?");

				if( ErrorMsg(hDlg, msg, _T(""), MB_YESNO | MB_ICONQUESTION) == IDYES )
					PostMessage(hDlg, WM_COMMAND, ID_EDIT_SET_DEF, 0);
			}
		}
		break;

	case LVN_BEGINLABELEDIT:
		{
			tchar         text[1024] = _T("");
			NMLVDISPINFO* pDI        = (NMLVDISPINFO*)pNMH;

			ListView_GetItemText(hCtrl, pDI->item.iItem, 0, text, SIZEOF(text));

			if( *text )
			{
				tstring name  = text;
				HWND    hEdit = ListView_GetEditControl(hCtrl);
				if(     hEdit )
						SendMessage(hEdit, EM_SETLIMITTEXT, 50, 0);
			}
		}
		break;

	case LVN_ENDLABELEDIT:
		{
			tchar         oldName[1024];
			NMLVDISPINFO* pDI =  (NMLVDISPINFO*)pNMH;
			LVITEM        lvi = { LVIF_TEXT, pDI->item.iItem, 0, 0, 0, oldName, SIZEOF(oldName) };

			if( !pDI->item.pszText )             break;
			if( !pDI->item.pszText[0] )          break;
			if( !ListView_GetItem(hCtrl, &lvi) ) break;

			tstring wfsCurr = ContentsDirGet();
			tstring newName = string::strip(pDI->item.pszText);
			tstring oldPath = wfsCurr + _T("\\") + oldName;
			tstring newPath = wfsCurr + _T("\\") + newName;

			if( path::Exists(newPath) ) break;

			MoveFile(oldPath.c_str(), newPath.c_str());

			SetCfgsList(hDlg);
			SetTitle(hDlg, true);
			SelPFS(hDlg, lvi.iItem);

			ret = TRUE;
		}
		break;

	case NM_RCLICK:
		{
			NMLISTVIEW* pLV     = (NMLISTVIEW*)pNMH;
			int         submenu = -1;
			bool        redird  =  true;
			bool        merged  =  true;

			if( pLV->iItem == -1 )
			{
				submenu = POPUPPFSROOT;
			}
			else
			{
				tchar                                      text[1024] = _T("");
				ListView_GetItemText(hCtrl, pLV->iItem, 0, text, SIZEOF(text));

				tstring path = ContentsDirGet() + _T("\\") + text;
				tstring sfp  = main::GetJPESpecialFolderSystSubf(path);

				redird = IsPathIncluded(sfp);
				merged = IsPathMerged(sfp);

				if( path::IsApp(path) )
				{
					submenu = POPUPPFSAPP;
				}
				else
				if( path::IsDir(path) )
				{
					submenu = tstring(text) != GOBACKLABEL ? POPUPPFSDIR : submenu;
				}
				else
				{
					submenu = POPUPPFSDOC;
				}
			}

			if( submenu >= 0 )
			{
				HMENU hMenu  = LoadMenu(gRuntime.hModule, MAKEINTRESOURCE(IDR_POPUP));
				HMENU hPopup = GetSubMenu(hMenu, submenu);

				if( hPopup )
				{
					CheckMenuItem (hPopup, ID_EDIT_REDIRECT, MF_BYCOMMAND | (redird ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem (hPopup, ID_EDIT_MERGE,    MF_BYCOMMAND | (merged ? MF_CHECKED : MF_UNCHECKED));

					EnableMenuItem(hPopup, ID_EDIT_REDIRECT, MF_BYCOMMAND | MF_GRAYED);
					EnableMenuItem(hPopup, ID_EDIT_MERGE,    MF_BYCOMMAND | MF_GRAYED);

					MapWindowPoints(hCtrl, NULL, (POINT*)&pLV->ptAction, 2);

					main::LoadText(hPopup);
					TrackPopupMenu(hPopup, 0, pLV->ptAction.x, pLV->ptAction.y, 0, hDlg, 0);
				}

				DestroyMenu(hMenu);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
BOOL MainNotifyRegistry(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	tstring hcursz;
	HKEY    hcur = 0;
	BOOL    ret  = FALSE;
	tstring curr = ContentsRegGet(hcur, hcursz);
	bool    root = hcur == 0 && curr == _T("");

	switch( cmdID )
	{
	case LVN_ITEMACTIVATE:
		{
			KillTimer(hDlg, 0);

			LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

			int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
			if( item == -1 ) break;

			tchar  text[1024] =  _T("");
			LVITEM lvi        = { LVIF_TEXT | LVIF_PARAM, item, 0, 0, 0, text, SIZEOF(text), 0, -1 };

			if( !ListView_GetItem(hCtrl, &lvi) ) break;
			if( !text[0] )                       break;

			tstring name = text;

			if( root )
			{
				switch( item )
				{
				case 0: hcur = HKEY_CLASSES_ROOT;   break;
				case 1: hcur = HKEY_CURRENT_CONFIG; break;
				case 2: hcur = HKEY_CURRENT_USER;   break;
				case 3: hcur = HKEY_LOCAL_MACHINE;  break;
				case 4: hcur = HKEY_USERS;          break;
				}

				SetRegCurr (hcur, curr);
				SetCfgsList(hDlg, TABREGISTRY);
				break;
			}

			if( name == GOBACKLABEL )
			{
				if( curr.size() )
				{
					size_t pos =  curr.find_last_of(_T("\\"));
					curr = pos == tstring::npos ? _T("") : curr.substr(0, pos);
				}
				else
				{
					hcur = 0;
				}

				SetRegCurr (hcur, curr);
				SetCfgsList(hDlg, TABREGISTRY);
				break;
			}

			if( !lvi.lParam ) // key selection
			{
				if( curr.size() )
					curr += _T("\\");
				curr += name;
				SetRegCurr (hcur, curr);
				SetCfgsList(hDlg, TABREGISTRY);
				break;
			}

			tstring label  =  name;
			bool    defval = (lvi.lParam & LVREG_DEFAULT) == LVREG_DEFAULT;

			if( defval )
			{
				lvi.lParam &= ~(LVREG_DEFAULT);
				name        = _T("");
			}

			lvi.lParam--;
/*
#define REG_NONE                       ( 0) // No value type
#define REG_SZ                         ( 1) // Unicode nul terminated string
#define REG_EXPAND_SZ                  ( 2) // Unicode nul terminated string
                                            // (with environment variable references)
#define REG_BINARY                     ( 3) // Free form binary
#define REG_DWORD                      ( 4) // 32-bit number
#define REG_DWORD_LITTLE_ENDIAN        ( 4) // 32-bit number (same as REG_DWORD)
#define REG_DWORD_BIG_ENDIAN           ( 5) // 32-bit number
#define REG_LINK                       ( 6) // Symbolic Link (unicode)
#define REG_MULTI_SZ                   ( 7) // Multiple Unicode strings
#define REG_RESOURCE_LIST              ( 8) // Resource list in the resource map
#define REG_FULL_RESOURCE_DESCRIPTOR   ( 9) // Resource list in the hardware description
#define REG_RESOURCE_REQUIREMENTS_LIST (10) //
#define REG_QWORD                      (11) // 64-bit number
#define REG_QWORD_LITTLE_ENDIAN        (11) // 64-bit number (same as REG_QWORD)
*/
			jpeRegKey reg;
			DWORD     szdt   = 0;
			BYTE*     data   = NULL;
			bool      okay   = true;
			bool      update = false;
			tstring   jpereg = gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");

			okay = okay && jpeRegKey::Init(jpereg.c_str());
			okay = okay && reg.Open(hcur, curr.c_str()) == ERROR_SUCCESS;
			okay = okay && reg.QueryValueEx(name.c_str(), 0, NULL, NULL, &szdt) == ERROR_SUCCESS;
			okay = okay && (data = new BYTE[szdt]) != NULL;
			okay = okay && reg.QueryValueEx(name.c_str(), 0, NULL, data, &szdt) == ERROR_SUCCESS;

			if( okay && (lvi.lParam == REG_SZ || lvi.lParam == REG_EXPAND_SZ) )
			{
				regString   dat;
				dat.type =  lvi.lParam;
				dat.name =  label;
				dat.data = (LPCTSTR)data;

				if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_EDIT_STRING), hDlg, EditStringDlgProc, (LPARAM)&dat) == IDOK )
				{
					if( dat.data != (LPCTSTR)data )
					{
						if( reg.SetValueEx(name.c_str(), 0, lvi.lParam, (BYTE*)dat.data.c_str(), (dat.data.size()+1)*sizeof(tchar)) == ERROR_SUCCESS )
							update = true;
					}
				}
			}
			else
			if( okay && lvi.lParam == REG_DWORD )
			{
				regDWORD    dat;
				dat.name =  label;
				dat.data = *((DWORD*)data);

				if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_EDIT_DWORD), hDlg, EditDWORDDlgProc, (LPARAM)&dat) == IDOK )
				{
					if( dat.data != *(DWORD*)data )
					{
						if( reg.SetValueEx(name.c_str(), 0, lvi.lParam, (BYTE*)&dat.data, sizeof(DWORD)) == ERROR_SUCCESS )
							update = true;
					}
				}
			}
			else
			if( okay && lvi.lParam == REG_MULTI_SZ )
			{
				regMultiSz dat;
				size_t     cnt =  0;
				LPCTSTR    str = (LPCTSTR)data;
				dat.name       =  label;

				while( *str )
				{
					dat.data.push_back(str);
					str += _tcslen(str) + 1;
					cnt++;
				}

				if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_EDIT_MULTISZ), hDlg, EditMultiSzDlgProc, (LPARAM)&dat) == IDOK )
				{
					bool chgd = dat.data.size() != cnt;

					if( !chgd )
					{
						str = (LPCTSTR)data;

						for( tstringIt it = dat.data.begin(); it != dat.data.end(); ++it )
						{
							if( _tcscmp(it->c_str(), str) )
							{
								chgd = true;
								break;
							}

							str += _tcslen(str) + 1;
						}
					}

					if( chgd )
					{
						size_t nchrs = 1;

						for( tstringIt it = dat.data.begin(); it != dat.data.end(); ++it )
							nchrs   += it->size() + 1;

						tchar* ndata = new tchar[nchrs];
						size_t size  = nchrs*sizeof(tchar);

						FillMemory(ndata, size, 0);

						nchrs = 0;
						for( tstringIt it = dat.data.begin(); it != dat.data.end(); ++it )
						{
							CopyMemory(&ndata[nchrs], it->c_str(), (it->size()+1)*sizeof(tchar));
							nchrs += it->size() + 1;
						}

						if( reg.SetValueEx(name.c_str(), 0, lvi.lParam, (BYTE*)ndata, size) == ERROR_SUCCESS )
							update = true;

						delete [] ndata;
					}
				}
			}
			else
			if( okay )
			{
				ErrorMsg(hDlg, _T("This functionality is not implemented yet."), _T(""));
			}
			else
			{
				ErrorMsg(hDlg, JPEAPPNM _T(" was unable to process your request.\n\nA portable registry related error occurred."), _T(""));
			}

			if( data )
				delete [] data;

			if( reg.Close() == ERROR_SUCCESS && update && jpeRegKey::Dump() )
			{
				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
			}
		}
		break;

	case LVN_BEGINLABELEDIT:
		{
/*			tchar         text[1024] = _T("");
			NMLVDISPINFO* pDI        = (NMLVDISPINFO*)pNMH;

			ListView_GetItemText(hCtrl, pDI->item.iItem, 0, text, SIZEOF(text));

			if( *text )
			{
				tstring name  = text;
				HWND    hEdit = ListView_GetEditControl(hCtrl);
				if(     hEdit )
						SendMessage(hEdit, EM_SETLIMITTEXT, 50, 0);
			}*/
		}
		break;

	case LVN_ENDLABELEDIT:
		{
			tchar         oldName[1024];
			NMLVDISPINFO* pDI =  (NMLVDISPINFO*)pNMH;
			LVITEM        lvi = { LVIF_TEXT | LVIF_PARAM, pDI->item.iItem, 0, 0, 0, oldName, SIZEOF(oldName), 0, -1 };

			if( !pDI->item.pszText )             break;
			if( !pDI->item.pszText[0] )          break;
			if( !ListView_GetItem(hCtrl, &lvi) ) break;

			HKEY      hcur;
			jpeRegKey regPar, regOld, regNew, regSub;
			tstring   hcursz;
			bool      okay    = true;
			bool      iskey   = lvi.lParam == 0;
			tstring   regCurr = ContentsRegGet(hcur, hcursz);
			tstring   newName = string::strip(pDI->item.pszText);
			tstring   jpereg  = gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");

			if( !path::Exists(jpereg) )            break;
			if( !jpeRegKey::Init(jpereg.c_str()) ) break;

			if( iskey )
			{
				tstring preKey = regCurr.size() ? regCurr + _T("\\") : _T("");
				tstring oldKey = preKey + oldName;
				tstring newKey = preKey + newName;

				if( regNew.Open(hcur, newKey.c_str()) == ERROR_SUCCESS )
				{
					regNew.Close();
					ErrorMsg(hDlg, _T("The specified name already exists."), _T(""));
					break;
				}

				if( regOld.Open(hcur, oldKey.c_str()) != ERROR_SUCCESS )
					break;

				if( regPar.Open(hcur, NULL)           != ERROR_SUCCESS )
				{
					regOld.Close();
					break;
				}

				if( regNew.Create(hcur, newKey.c_str()) != ERROR_SUCCESS )
				{
					regPar.Close();
					regOld.Close();
					break;
				}

				okay = okay && regOld.CopyTo(regNew);

				regOld.Close();
				regNew.Close();

				if( okay )
					okay = regPar.DeleteSubKeyTree(oldKey.c_str());

				regPar.Close();
			}
			else
			{
				if( regPar.Open(hcur, regCurr.c_str()) != ERROR_SUCCESS ) break;

				DWORD szdt = 0, type;
				BYTE* data = NULL;

				if( okay = (regPar.QueryValueEx(newName.c_str(), NULL, &type, data, &type) == ERROR_SUCCESS) )
					okay =  false;
				else
				if( okay = (regPar.QueryValueEx(oldName, NULL, &type, data, &szdt) == ERROR_SUCCESS) )
				{
					data =  new BYTE[szdt+1];

					if( okay = (regPar.QueryValueEx(oldName, NULL, &type, data, &szdt) == ERROR_SUCCESS) )
					{
						if( okay = (regPar.SetValueEx (newName.c_str(), NULL, type, data, szdt) == ERROR_SUCCESS) )
							okay =  regPar.DeleteValue(oldName) == ERROR_SUCCESS;
					}

					delete [] data;
				}

				regPar.Close();
			}

			if( okay )
			{
				jpeRegKey::Dump();

				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
				SelReg(hDlg, lvi.iItem);

				ret = TRUE;
			}
		}
		break;

	case NM_RCLICK:
		{
			NMLISTVIEW* pLV     = (NMLISTVIEW*)pNMH;
			int         submenu = -1;
			bool        redird  =  true;
			bool        merged  =  true;

			if( pLV->iItem == -1 )
			{
				submenu = POPUPREGROOT;
			}
			else
			{
				tchar  text[1024] =  _T("");
				LVITEM lvi        = { LVIF_TEXT | LVIF_PARAM, pLV->iItem, 0, 0, 0, text, SIZEOF(text), 0, -1 };

				if( !ListView_GetItem(hCtrl, &lvi) ) break;

				tstring name = text;

				if( name.size() && name != GOBACKLABEL )
				{
					tstring path = hcursz + _T("\\") + curr + _T("\\") + name;
					redird       = IsKeyIncluded(path);
					merged       = IsKeyMerged(path);

					if( !lvi.lParam )
					{
						submenu = POPUPREGKEY;
					}
					else
					{
						submenu = POPUPREGVAL;
					}
				}
			}

			if( submenu >= 0 )
			{
				HMENU hMenu  = LoadMenu(gRuntime.hModule, MAKEINTRESOURCE(IDR_POPUP));
				HMENU hPopup = GetSubMenu(hMenu, submenu);

				if( hPopup )
				{
					CheckMenuItem (hPopup, ID_EDIT_REDIRECT, MF_BYCOMMAND | (redird ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem (hPopup, ID_EDIT_MERGE,    MF_BYCOMMAND | (merged ? MF_CHECKED : MF_UNCHECKED));

					EnableMenuItem(hPopup, ID_EDIT_REDIRECT, MF_BYCOMMAND | MF_GRAYED);
					EnableMenuItem(hPopup, ID_EDIT_MERGE,    MF_BYCOMMAND | MF_GRAYED);

					MapWindowPoints(hCtrl, NULL, (POINT*)&pLV->ptAction, 2);

					main::LoadText(hPopup);
					TrackPopupMenu(hPopup, 0, pLV->ptAction.x, pLV->ptAction.y, 0, hDlg, 0);
				}

				DestroyMenu(hMenu);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
BOOL MainNotifySettings(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	BOOL ret = FALSE;

	if( cmdID == NM_CLICK )
	{
		NMLISTVIEW* pLV = (NMLISTVIEW*)pNMH;

		if( pLV->iSubItem == 0 )
		{
			LVITEM lvi = { LVIF_PARAM, pLV->iItem, 0, 0, 0, 0, 0, 0, -1 };

			if( ListView_GetItem(hCtrl, &lvi) )
			{
				if( (lvi.lParam & LVFF_FANCY_EDIT) == LVFF_FANCY_EDIT )
				{
					bool pkg   = TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABPACKAGE;
					UINT cmdID = pkg ? ID_EDIT_PKG_PREFS : ID_EDIT_LAUNCH_PREFS;

					PostMessage(hDlg, WM_COMMAND, cmdID, 0);
				}
			}
		}
	}
/*	else
	if( cmdID == LVN_ITEMACTIVATE )
	{
		LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

		int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
		if( item != -1 )
		{
			HWND hTabs = GetDlgItem(hDlg, IDC_TABS);

			if( TabCtrl_GetCurSel(hTabs) == TABPACKAGE && item == 1 ) // Package name
				ListView_EditLabel(hCtrl, item);
		}
	}*/
/*	else
	if( cmdID == LVN_BEGINLABELEDIT )
	{
		NMLVDISPINFO* pNMDI = (NMLVDISPINFO*)pNMH;
		HWND          hEdit =  ListView_GetEditControl(hCtrl);

		if( hEdit )
		{
			RECT   lr;
			tchar  text[1024] =  _T("");
			int    item       =   pNMDI->item.iItem;
			LVITEM lvi        = { LVIF_TEXT, item, 1, 0, 0, text, SIZEOF(text) };

			if( ListView_GetItem(hCtrl, &lvi) )
			{
				if( ListView_GetSubItemRect(hCtrl, item, 1, LVIR_LABEL, &lr) )
				{
					SetWindowText(hEdit, text);
					SetProp(hEdit, JPEAPPNM, (HANDLE)GetWindowLong(hEdit, GWL_WNDPROC));
					SetWindowLong(hEdit, GWL_WNDPROC, (LONG)EditLabelProc);
					SendMessage(hEdit, WM_APP_LVRENAME, 0, (LPARAM)&lr);
				}
			}
		}
	}*/
#ifdef LVFF_FANCY_DRAW
	else
	if( cmdID == NM_CUSTOMDRAW )
	{
		NMLVCUSTOMDRAW* pNMCD = (NMLVCUSTOMDRAW*)pNMH;

		switch( pNMCD->nmcd.dwDrawStage )
		{
		case CDDS_PREPAINT:
			{
				SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_NOTIFYITEMDRAW);
			}
			break;

		case CDDS_ITEMPREPAINT:
			{
				SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_NOTIFYSUBITEMDRAW);
			}
			break;

		case CDDS_SUBITEM | CDDS_ITEMPREPAINT:
			{
				RECT     r;
				tchar    text[1024];
				HDC      hDC    =   pNMCD->nmcd.hdc;
				int      item   =   pNMCD->nmcd.dwItemSpec;
				HWND     hList  =   pNMCD->nmcd.hdr.hwndFrom;
				LVITEM   lvi    = { LVIF_IMAGE | LVIF_PARAM | LVIF_STATE | LVIF_TEXT, item, pNMCD->iSubItem, 0, LVIS_FOCUSED | LVIS_SELECTED, text, SIZEOF(text), -1 };

				ListView_GetItem(hList, &lvi);

				bool     col1   =   pNMCD->iSubItem == 0;
				bool     bold   =   col1 && (lvi.lParam & LVFF_FANCY_BOLD)   == LVFF_FANCY_BOLD;
				bool     errr   =   col1 && (lvi.lParam & LVFF_FANCY_ERROR)  == LVFF_FANCY_ERROR;
				bool     head   =   col1 && (lvi.lParam & LVFF_FANCY_HEADER) == LVFF_FANCY_HEADER;
				COLORREF erclr  =   RGB(255, 0, 0);
				COLORREF bgclr  =   GetSysColor(COLOR_WINDOW);
				COLORREF fgtxt  =   errr ? erclr : GetSysColor(COLOR_WINDOWTEXT);
				COLORREF bgprev =   SetBkColor  (hDC, bgclr);
				COLORREF fgprev =   SetTextColor(hDC, fgtxt);

				if( col1 )
					ListView_GetItemRect(hList, item, &r, LVIR_LABEL);
				else
					ListView_GetSubItemRect(hList, item, pNMCD->iSubItem, LVIR_LABEL, &r);

				if( bold )
					SelectObject(hDC, gRuntime.hFntCfgs);

				if( head )
				{
					RECT r2;
					ListView_GetSubItemRect(hList, item, 1, LVIR_LABEL, &r2);
					r.right += r2.right - r2.left;
				}

				DrawText(hDC, text, -1, &r, DT_LEFT | DT_SINGLELINE | DT_VCENTER);

				SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_SKIPDEFAULT);
			}
			break;
		}
	}
#endif // LVFF_FANCY_DRAW

	return ret;
}

// ----------------------------------------------------------------------------
void MainUpdateLocale(HWND hDlg)
{
	HMENU hMenu = GetMenu(hDlg);
	HWND  hApps = GetDlgItem(hDlg, IDC_APPS);
	HWND  hTabs = GetDlgItem(hDlg, IDC_TABS);
	HWND  hTBar = GetDlgItem(hDlg, IDC_TOOLBAR);

	static LPCTSTR tbStrs[] = { _T("&New"), _T("&Open"), _T("&Add") };
	static LPCTSTR lvStrs[] = { _T("Available Launchers"), _T("New/Modified Launchers") };
	static LPCTSTR ttStrs[] = { _T("Package"), _T("Launcher"), _T("Package Contents"), _T("Portable Registry") };

	tstring      str;
	TBBUTTON     tbb;
	TBBUTTONINFO tbbi = { sizeof(tbbi), TBIF_TEXT };
	TCITEM       tci  = { TCIF_TEXT };
	LVGROUP      lvg  = { sizeof(lvg), LVGF_HEADER };
	int          ntb  =   SendMessage(hTBar, TB_BUTTONCOUNT, 0, 0);
	int          ntt  =   TabCtrl_GetItemCount(hTabs);

	SetTextModeText(gProps.textMode, gProps.locale, true);

	for( int b = 0; b < ntb; b++ )
	{
		SendMessage(hTBar, TB_GETBUTTON, b, (LPARAM)&tbb);

		str          =  main::LoadText(tbStrs[b]);
		tbbi.pszText = (LPTSTR)str.c_str();
		SendMessage(hTBar, TB_SETBUTTONINFO, tbb.idCommand, (LPARAM)&tbbi);
	}

	for( int t = 0; t < ntt; t++ )
	{
		str         =  main::LoadText(ttStrs[t]);
		tci.pszText = (LPTSTR)str.c_str();
		TabCtrl_SetItem(hTabs, t, &tci);
	}

	for( int g = 0; g < SIZEOF(lvStrs); g++ )
	{
		str           =  main::LoadText(lvStrs[g]);
#ifdef _UNICODE
		lvg.pszHeader = (LPWSTR)str.c_str();
#else
		lvg.pszHeader = (LPWSTR)string::CharToWChar(str).c_str();
#endif
		ListView_SetGroupInfo(hApps, g, &lvg);
	}

	SetCfgsList(hDlg);
	SetTitle   (hDlg, false, false);

	main::SetStatusText(hDlg);
	main::LoadText(hMenu);

	DrawMenuBar(hDlg);
}

// ----------------------------------------------------------------------------
bool AddApp(HWND hDlg, int ans, LPCTSTR apppath)
{
	tstring path = apppath ? apppath : _T("");

	if( ans == IDC_INSTALL )
	{
		bool                                       iszip;
		if( !apppath && !GetAppInstall(hDlg, path, iszip) ) return false;

		if( iszip )
		{
			if( ExtractZip(hDlg, path) )
				ans = IDC_LAUNCHPKG;
		}
		else
		{
			tstring                                          lpath;
			if( !AddLauncher(hDlg, path, true, false, false, lpath) ) return false;

			SelApp(hDlg, lpath);
			return true;
		}
	}

	if( ans == IDC_IMPORT_APP )
	{
		if( !apppath && !GetAppOutPkg(hDlg, path) ) return false;

		tstring pfd = gRuntime.wrkpath + _T("\\JPE\\") + main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES);
		tstring dir = pfd              + _T("\\")      + string::split(path, false, false, true, false);
		tstring inp = dir              + _T("\\")      + string::split(path, false, false, true, true);

		CreateDirectory(pfd.c_str(), NULL);
		CreateDirectory(dir.c_str(), NULL);

		CopyFile(path.c_str(), inp.c_str(), FALSE);

		path = inp;

		tstring                                          lpath;
		if( !AddLauncher(hDlg, path, false, true, false, lpath) ) return false;

		SetCfgsList(hDlg, TABPACKAGE);
		SelApp(hDlg, lpath);

		return true;
	}

	if( ans == IDC_IMPORT_DIR )
	{
		if( !apppath && !GetDirOutPkg(hDlg, path) ) return false;

		main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

		tstring opnpath = path;
		tstring pgfpath = gRuntime.wrkpath + _T("\\JPE\\") + main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES);
		tstring wrkpath = pgfpath          + _T("\\")      + string::split(path, false, false, true, true);

		CreateDirectory(pgfpath.c_str(), NULL);
		CreateDirectory(wrkpath.c_str(), NULL);

		bool    okay    = main::CopyDir(opnpath.c_str(), wrkpath.c_str());

		main::SetStatusText(hDlg);

		if( okay )
		{
			SetCfgsList(hDlg, TABPACKAGE);
			ans     = IDC_LAUNCHPKG;
			apppath = NULL;
		}
		else
		{
			ErrorMsg(hDlg, _T("Failed to copy the out-of-package app folder's contents into the work folder."), path);
			return false;
		}
	}

	if( ans == IDC_LAUNCHPKG )
	{
		if( !apppath && !GetAppInPkg(hDlg, path) ) return false;

		tstring                                          lpath;
		if( !AddLauncher(hDlg, path, false, true, false, lpath) ) return false;

		SelApp(hDlg, lpath);

		return true;
	}

	if( ans == IDC_LAUNCHSYS )
	{
		if( !apppath )
		{
			static LPCTSTR typs[] = { _T("Apps (*.exe)") };
			static LPCTSTR exts[] = { _T("*.exe") };

			tstring ttl = _T("Browse to and select the out-of-package app");
			tstring dir = _T("");
			tstring fnm = _T("");
			path        =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true, false);
			if( path.empty() ) return false;
		}

		tstring                                           lpath;
		if( !AddLauncher(hDlg, path, false, false, false, lpath) ) return false;

		SelApp(hDlg, lpath);

		return true;
	}

	return false;
}

// ----------------------------------------------------------------------------
class appsListItem
{
public:
	bool operator < (const appsListItem& p) const
	{
		return _tcsicmp(name.c_str(), p.name.c_str()) < 0;
	}

	tstring name;
	int     launch;
	int     icon;
	int     type;
};

class appsListItems : public std::vector<appsListItem>
{
public:
	void sort()
	{
		std::sort(begin(), end());
	}
};

// ----------------------------------------------------------------------------
void AddAppsList(HWND hDlg, ctstring& path, int group, ctstring& cbld)
{
//	HICON         hIco;
	SHFILEINFO    sfi;
	tstrings      exes;
	tstring       inam, lbld, pnam, ename, fname, iname;
	appsListItem  eitem;
	appsListItems alist;

	tstring       jpeTag =   JPEAPPNM _T(" Portable");
	HWND          hApps  =   GetDlgItem(hDlg, IDC_APPS);
	HIMAGELIST    hIL    =   ListView_GetImageList(hApps, LVSIL_SMALL);
	bool          work   =  _tcsnicmp(path.c_str(), gRuntime.wrkpath.c_str(), gRuntime.wrkpath.size()) == 0;
	LVITEM        lvi    = { LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM | LVIF_GROUPID | LVIF_COLUMNS, 0, 0, 0, 0, 0 };
	UINT          lvc[]  = { 0, 100 };

	main::FindFiles(path.c_str(), _T("*.exe"), exes);

	for( tstringIt eIt = exes.begin(); eIt != exes.end(); ++eIt )
	{
		if( std::find(gRuntime.deletes.begin(), gRuntime.deletes.end(), tstringi(*eIt)) !=
					  gRuntime.deletes.end() )  continue;

		version ver(*eIt);
		inam =  string::totstr(ver.GetInternalName());
		lbld =  string::totstr(ver.GetSpecialBuild());

		if( inam.compare(0, jpeTag.size(), jpeTag) == 0 )
		{
//			hIco         = NULL;
			sfi.hIcon    = NULL;
			pnam         = string::totstr(ver.GetProductName());
			ename        = string::split (eIt->c_str(), false, false, true, false);
			fname        = string::split (eIt->c_str(), false, false, true, true);
			iname        = pnam.size() && pnam[0] != L'?' ? pnam : ename;
			eitem.name   = iname;
			eitem.launch = gRuntime.launchs.size();
			eitem.icon   = ImageList_GetImageCount(hIL);
			eitem.type   = group;

			if( lbld != cbld )
				eitem.launch |= LVFF_FANCY_ERROR;

//			if( !ExtractIconEx(eIt->c_str(), 0, &hIco, NULL, 1) )
			if( !SHGetFileInfo(eIt->c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON | SHGFI_ADDOVERLAYS) )
			{
//				hIco = LoadIcon(NULL, IDI_APPLICATION);
				sfi.hIcon = LoadIcon(NULL, IDI_APPLICATION);
			}

			if( work )
			{
				bool  modd  =  false;
				eitem.name += _T(" *");

				for( size_t i = 0; i < gRuntime.launchs.size(); i++ )
				{
					if( string::split(gRuntime.launchs[i], false, false, true, true) == fname )
					{
						LVITEM     lvig   = { LVIF_IMAGE,                              0, 0 };
						LVITEM     lvis   = { LVIF_TEXT | LVIF_PARAM | LVIF_GROUPID,   0, 0 };
						LVFINDINFO lvfi1  = { LVFI_PARAM, NULL, i,                     0, 0, 0 };
						LVFINDINFO lvfi2  = { LVFI_PARAM, NULL, i | LVFF_FANCY_ERROR,  0, 0, 0 };
						int        item1  =   ListView_FindItem(hApps, -1, &lvfi1);
						int        item2  =   ListView_FindItem(hApps, -1, &lvfi2);

						if( item1  != -1 ||   item2 != -1 )
						{
							lvig.iItem    =   item1 != -1 ? item1 : item2;

							if( ListView_GetItem(hApps, &lvig) )
							{
//								ImageList_ReplaceIcon(hIL, lvig.iImage, hIco);
								ImageList_ReplaceIcon(hIL, lvig.iImage, sfi.hIcon);
							}

							lvis.iItem    =   lvig.iItem;
//							lvis.iImage   =   lvig.iImage;
							lvis.pszText  =  (LPTSTR)eitem.name.c_str();
							lvis.lParam   =   i;
							lvis.iGroupId =   eitem.type;

							ListView_SetItem(hApps, &lvis);

							gRuntime.launchs[i] = *eIt;
							modd = true;
							break;
						}
					}
				}

				if( modd )
				{
//					DestroyIcon(hIco);
					DestroyIcon(sfi.hIcon);
					continue;
				}
			}

			alist.push_back(eitem);
			gRuntime.launchs.push_back(*eIt);
//			ImageList_AddIcon(hIL, hIco);
			ImageList_AddIcon(hIL, sfi.hIcon);
//			DestroyIcon(hIco);
			DestroyIcon(sfi.hIcon);
		}
	}

	alist.sort();

	for( appsListItems::const_iterator aIt = alist.begin(); aIt != alist.end(); ++aIt )
	{
		lvi.pszText   = (LPTSTR)aIt->name.c_str();
		lvi.iItem     =  ListView_GetItemCount(hApps);
		lvi.iImage    =  aIt->icon;
		lvi.lParam    =  aIt->launch;
		lvi.iGroupId  =  aIt->type;
		lvi.cColumns  =  1;
		lvi.puColumns =  lvc;

		ListView_InsertItem(hApps, &lvi);
	}
}

// ----------------------------------------------------------------------------
bool AddDocs(HWND hDlg, ctstrings& paths)
{
	tstring path,    newp;
	tstring jpedir = gRuntime.wrkpath + _T("\\JPE\\");
	tstring usrdir = jpedir           +  main::GetJPESpecialFolder(CSIDL_PROFILE);
	tstring docdir = jpedir           +  main::GetJPESpecialFolder(CSIDL_MYDOCUMENTS);
	bool    okay   = true;

	main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

	CreateDirectory(usrdir.c_str(), NULL);
	CreateDirectory(docdir.c_str(), NULL);

	for( size_t p = 0; p < paths.size(); p++ )
	{
		path = paths[p];
		newp = docdir + _T("\\") + string::split(path, false, false, true, true);

		if( path::IsDir(path) )
		{
			CreateDirectory(newp.c_str(), NULL);

			if( !main::CopyDir(path.c_str(), newp.c_str()) )
				okay = false;
		}
		else
		{
			if( !CopyFile(path.c_str(), newp.c_str(), FALSE) )
				okay = false;
		}
	}

	GetPkgsSize(hDlg, false);
	SetCfgsList(hDlg, TABPACKAGE);
	SetTitle   (hDlg, true);

	main::SetStatusText(hDlg);

	return okay;
}

// ----------------------------------------------------------------------------
bool AddDocDirs(HWND hDlg, tstrings& paths)
{
	return AddDocs(hDlg, paths);
}

// ----------------------------------------------------------------------------
bool AddFonts(HWND hDlg, ctstrings& paths)
{
	tstring path,    newp;
	tstring jpedir = gRuntime.wrkpath + _T("\\JPE\\");
	tstring wnddir = jpedir           +  main::GetJPESpecialFolder(CSIDL_WINDOWS);
	tstring fntdir = jpedir           +  main::GetJPESpecialFolder(CSIDL_FONTS);
	bool    okay   = true;

	main::SetStatusText(hDlg, main::LoadText(_T("Installing...")));

	CreateDirectory(wnddir.c_str(), NULL);
	CreateDirectory(fntdir.c_str(), NULL);

	for( size_t p = 0; p < paths.size(); p++ )
	{
		path = paths[p];
		newp = fntdir + _T("\\") + string::split(path, false, false, true, true);

		if( !CopyFile(path.c_str(), newp.c_str(), FALSE) )
			okay = false;
	}

	GetPkgsSize(hDlg, false);
	SetCfgsList(hDlg, TABPACKAGE);
	SetTitle   (hDlg, true);

	main::SetStatusText(hDlg);

	return okay;
}

// ----------------------------------------------------------------------------
bool AddLauncher(HWND hDlg, ctstring& path, bool installer, bool packaged, bool nooverride, tstring& jplRetPath)
{
	tstring boxDir = gRuntime.dir + _T("\\Toolbox");
	tstring cfgDir = boxDir       + _T("\\Configs");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);

	if( !path::IsApp (path)   ) return false;
	if( !path::Exists(boxDir) ) return false;
	if( !path::Exists(cfgDir) ) return false;
	if( !path::Exists(qwkDir) ) return false;

	tstring name       = string::split(path, false, false, true, false);
	tstring jplCurPath = boxDir + _T("\\JPEPortable.exe");
	tstring jplNewPath = qwkDir + _T("\\") + name + _T(".exe");
	tstring cfgCurPath = cfgDir + _T("\\_AppLaunch_jauntePE.ini");
	tstring cfgNewPath = qwkDir + _T("\\") + name + _T("_jauntePE.ini");

	CopyFile(jplCurPath.c_str(), jplNewPath.c_str(), FALSE);
	CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);

	ChgLauncher(jplCurPath, jplNewPath, path, name, installer, nooverride);

	tstring ppath =  packaged  ?  path::AbsToRelFile(cfgNewPath, path) : path;

//	ppath         =  main::Tokenize(ppath, path.c_str());
	ppath         =  main::Tokenize(ppath, NULL);

	tstring type  = (installer ? _T("0") : (packaged ? _T("1") : _T("2")));
	tstring vers  =  string::totstr(CURLAUNCHVERS);

	WritePrivateProfileString(_T("Launch"), _T("Path"), ppath.c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Launch"), _T("Type"), type.c_str(),  cfgNewPath.c_str());
	WritePrivateProfileString(_T("Launch"), _T("Vers"), vers.c_str(),  cfgNewPath.c_str());

	eresource newres;
	DWORD     sIni    = 0;
	bool      discard = false;
	BYTE*     pIni    = main::ReadFile(cfgNewPath, sIni);
	bool      began   = pIni  ?  newres.Begin(jplNewPath, false) : false;
	discard           = began ? !newres.PackData(2, RT_RCDATA, pIni, sIni) : true;
	newres.End(discard);
	if(       pIni )    delete [] pIni;
	if(      !discard ) DeleteFile(cfgNewPath.c_str());

	tstringiIt dIt  = std::find(gRuntime.deletes.begin(), gRuntime.deletes.end(), tstringi(jplNewPath));
	if(        dIt != gRuntime.deletes.end() )
			   gRuntime.deletes.erase(dIt);

	GetPkgsSize(hDlg, false);
	SetAppsList(hDlg);
	SetCfgsList(hDlg);
	SetTitle   (hDlg, true);

	jplRetPath = jplNewPath;

	return !discard;
}

// ----------------------------------------------------------------------------
void AddRecent(ctstring& path)
{
	tstringIt it = std::find(gProps.recents.begin(), gProps.recents.end(), path);

	if( it == gProps.recents.end() )
	{
		gProps.recents.push_back(path);
		std::sort(gProps.recents.begin(), gProps.recents.end());
	}
}

// ----------------------------------------------------------------------------
void ChgLauncher(ctstring& jplfrpath, ctstring& jpltopath, ctstring& appexpath, ctstring& name, bool install, bool nooverride)
{
	HMODULE hModJPL = LoadLibraryEx(jplfrpath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
	HMODULE hModApp = LoadLibraryEx(appexpath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);

	if( hModJPL && hModApp )
	{
		for( int loop = 0; loop < 2; loop++ )
		{
			eresource jplres;
			wstring   pnn, pdn;
			bool      discard = false;
			bool      began   = jplres.Begin(jpltopath, false);
			if(      !began )   break;

			if( nooverride && name.size() )
				pnn = TCHARTOWCHAR(name);
			else
			{
				version appver(appexpath);
				wstring wnm = TCHARTOWCHAR(name);
				wstring apn = appver.GetProductName();
				apn         = string::wstrip(apn);
				wstring dsc = appver.GetFileDescription();         // added since MS apps have app name in FD
				dsc         = string::wstrip(dsc);
				wstring nnm = apn.size() < dsc.size() ? apn : dsc; // and a PN of "MS Windows OS" rather than
				wstring pnm = nnm.size() ? nnm : wnm;              // than of app name
				pnn         = pnm + L" Portable";
				pnn        += install ? L" Install" : L"";
				pdn         = pnn;
			}

			wstring pno = jplres.GetProductName();
			wstring pdo = jplres.GetDescription();

			if( pnn.size() > pno.size() ) pnn.resize(pno.size());
			if( pdn.size() > pdo.size() ) pdn.resize(pdo.size());

			if( !discard && (pnn != pno || pdn != pdo) )
			{
				bool okay = jplres.ChgBeg();
				if(  okay )
				{
					bool updOk1 = jplres.ChgProductName(pnn);
					bool updOk2 = jplres.ChgDescription(pdn); // added since XP Explorer displays this
					discard     = !updOk1 || !updOk2;
					jplres.ChgEnd();
				}
			}

			if( !discard )
			{
				tstring manstr = jplres.GetManifest(hModApp);
				size_t  pos1   = manstr.find(_T("highestAvailable"));
				size_t  pos2   = manstr.find(_T("requireAdministrator"));

				if( pos1 != tstring::npos || pos2 != tstring::npos )
				{
					tstring oldstr  = _T("level=\"asInvoker\"           ");
					tstring newstr1 = _T("level=\"highestAvailable\"    ");
					tstring newstr2 = _T("level=\"requireAdministrator\"");
					tstring manstr  = jplres.GetManifest(hModJPL);
					size_t  pos     = manstr.find(oldstr);

					if( pos != tstring::npos )
					{
						if( pos1 != tstring::npos )
							manstr.replace(pos, oldstr.size(), newstr1);
						else
							manstr.replace(pos, oldstr.size(), newstr2);
						astring manifest = string::toastr(manstr);
						jplres.ChgManifest(manifest);
					}
				}
			}

			if( !discard && loop == 0 )
			{
				bool updOk1 = jplres.DelIcons(hModJPL);
				bool updOk2 = jplres.ChgIcon (hModApp, 113);
				discard     = !updOk1 || !updOk2;
			}

			jplres.End(discard);

			if( !discard )
				break;
		}
	}

	if( hModJPL )
		FreeLibrary(hModJPL);
	if( hModApp )
		FreeLibrary(hModApp);
}

// ----------------------------------------------------------------------------
void ChgLauncherName(ctstring& launchpath, ctstring& name, bool namechk)
{
	eresource jplres;
	bool      discard = false;
	bool      began   = jplres.Begin(launchpath, false);

	if( began )
	{
		wstring pnn  = TCHARTOWCHAR(name);
		wstring pdn  = pnn;
		bool    okay = jplres.ChgBeg();

		if( okay )
		{
			wstring pno = jplres.GetProductName();
			wstring pdo = jplres.GetDescription();

			if( namechk )
			{
				if( pnn.size() > pno.size() )
					pnn.resize(pno.size());
				if( pdn.size() > pdo.size() )
					pdn.resize(pdo.size());
			}

			bool updOk1 = jplres.ChgProductName(pnn);
			bool updOk2 = jplres.ChgDescription(pdn); // added since XP Explorer displays this
			discard     = !updOk1 || !updOk2;
			jplres.ChgEnd();
		}

		jplres.End(discard);
	}
}

// ----------------------------------------------------------------------------
void ClearWFSLists()
{
	gRuntime.deletes.clear();
	gRuntime.regexck.clear();
	gRuntime.regexcv.clear();
	gRuntime.reginck.clear();
	gRuntime.regincv.clear();
	gRuntime.regignk.clear();
	gRuntime.regignv.clear();
	gRuntime.wfsexck.clear();
	gRuntime.wfsexcv.clear();
	gRuntime.wfsinck.clear();
	gRuntime.wfsincv.clear();
	gRuntime.wfsignk.clear();
	gRuntime.wfsignv.clear();
	gRuntime.wfspclk.clear();
	gRuntime.wfspclv.clear();
}

// ----------------------------------------------------------------------------
void ContentsLockBeg()
{
	gContents.Lock();
}

// ----------------------------------------------------------------------------
void ContentsLockEnd()
{
	gContents.Unlock();
}

// ----------------------------------------------------------------------------
tstring ContentsDirGet()
{
	gContents.Lock();
	tstring ret = gRuntime.wfscurr;
	gContents.Unlock();
	return ret;
}

// ----------------------------------------------------------------------------
void ContentsDirSet(ctstring& path)
{
	gContents.Lock();
	gRuntime.wfscurr = path;
	gContents.Unlock();
}

// ----------------------------------------------------------------------------
tstring ContentsRegGet(HKEY& hKey, tstring& hKeystr)
{
	gContents.Lock();
	HKEY    key = gRuntime.regckey;
	tstring ret = gRuntime.regcurr;
	gContents.Unlock();
	hKey = key;

	switch( (DWORD)hKey )
	{
	case HKEY_CLASSES_ROOT:   hKeystr = _T("HKEY_CLASSES_ROOT");   break;
	case HKEY_CURRENT_CONFIG: hKeystr = _T("HKEY_CURRENT_CONFIG"); break;
	case HKEY_CURRENT_USER:   hKeystr = _T("HKEY_CURRENT_USER");   break;
	case HKEY_LOCAL_MACHINE:  hKeystr = _T("HKEY_LOCAL_MACHINE");  break;
	case HKEY_USERS:          hKeystr = _T("HKEY_USERS");          break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
void ContentsRegSet(HKEY hKey, ctstring& path)
{
	gContents.Lock();
	gRuntime.regckey = hKey;
	gRuntime.regcurr = path;
	gContents.Unlock();
}

// ----------------------------------------------------------------------------
bool ClearWork(HWND hDlg, bool save, bool exit, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd)
{
	tstring boxDir = gRuntime.dir + _T("\\Toolbox");
	tstring cfgDir = boxDir       + _T("\\Configs");
	tstring qwkDir = boxDir       +  main::QuickDir(true, false);
	tstring jpeDir = qwkDir       + _T("\\JPE");

//	if( !path::Exists(boxDir) ) return false;
//	if( !path::Exists(cfgDir) ) return false;
	if( !path::Exists(boxDir) ) return exit;
	if( !path::Exists(cfgDir) ) return exit;

//	gContents.Lock();

	if( path::Exists(qwkDir) )
	{
		tstrings                                   objs;
		main::FindFiles(qwkDir.c_str(), _T("*.*"), objs);

		if( objs.size() == 1 && objs[0] == jpeDir && !gRuntime.pkgchgd )
		{
			objs.clear();
			SetWFSCurr(qwkDir);
			main::CleanDir(qwkDir.c_str(), JPESHORT);
		}

		if( objs.size() || gRuntime.pkgchgd )
		{
			if( save )
			{
				tstring pkg = gRuntime.pkgname.size() ? gRuntime.pkgname : main::LoadText(_T("Untitled"));
				tstring msg = main::LoadText(_T("Save changes to")) + _T(" ")  + pkg + _T("?");
#ifdef _DEBUGNEW
				msg += _T("\n\n");
				for( size_t o = 0; o < objs.size(); o++ )
					msg += objs[o] + _T("\n");
#endif
				int cmd =  MessageBox(hDlg, msg.c_str(), gRuntime.apptitl.c_str(), MB_YESNOCANCEL | MB_ICONQUESTION | MB_SETFOREGROUND);
				if( cmd == IDCANCEL )
				{
//					gContents.Unlock();
					return false;
				}

				if( cmd == IDYES )
				{
					SendMessage(hDlg, WM_COMMAND, ID_FILE_SAVE, 0);
				}
			}

			SetWFSCurr(qwkDir);
			main::CleanDir(qwkDir.c_str(), _T("*.exe"));
			main::CleanDir(qwkDir.c_str(), _T("*.ini"));
			main::CleanDir(qwkDir.c_str(), JPESHORT);
		}
	}

	ClearWFSLists();

	gRuntime.pkgtype = -1;
	gRuntime.pkgdata = -1;

	bool   ret = NewWorkSetup(appDataIsoCmd, appDataIgnCmd, usrDataIsoCmd, usrDataIgnCmd);

	SetRegCurr(0, _T(""));
	SetWFSCurr(jpeDir);

//	gContents.Unlock();

	return ret;
}

// ----------------------------------------------------------------------------
bool CopyDroppedFiles(HWND hList, HDROP hDrop)
{
	tstrings      paths;
	tstring       pathstr;
	tchar         path[1024];
	LVHITTESTINFO hti;
	uint          nDrop = DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);
	if(           nDrop < 1 ) return false;
	bool          okay  = true;

	DragQueryPoint(hDrop, &hti.pt);

	for( uint p = 0; p < nDrop; p++ )
	{
		if( DragQueryFile(hDrop, p, path, SIZEOF(path)) )
		{
			if( p ) pathstr += _T(" ");
			pathstr         += _T("\"") + tstring(path) + _T("\"");
			paths.push_back(path);
		}
	}

	DragFinish(hDrop);

	int item =   ListView_HitTest(hList, &hti);
	if( item == -1 )
	{
		HWND    hDlg = GetParent(hList);
		tstring curr = ContentsDirGet();
		bool    root = curr == (gRuntime.wrkpath + _T("\\JPE"));

		if( root )
		{
			ErrorMsg(hDlg,
				_T("Importing to the portable file system root is not allowed.\n\n")
				_T("Left click on the appropriate folder icon to browse into it first.\n")
				_T("If the appropriate folder does not yet exist, right click to add it."),
				_T(""));
		}
		else
		{
			int     nbr;
			tstring path, name, next, newp;

			main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

			for( size_t p = 0; p < paths.size(); p++ )
			{
				nbr  = 1;
				path = paths[p];
				name = string::split(path, false, false, true,  false);
				next = string::split(path, false, false, false, true);
				newp = curr + _T("\\") + name + next;

				if( newp == path )
				{
					while( path::Exists(newp) )
					{
						newp = curr + _T("\\") + name + _T(" (") + string::totstr(nbr++) + _T(")") + next;
					}

					if( !CopyFile(path.c_str(), newp.c_str(), FALSE) )
						okay = false;
				}
				else
				{
					if( path::IsDir(path) )
					{
						CreateDirectory(newp.c_str(), NULL);

						if( !main::CopyDir(path.c_str(), newp.c_str()) )
							okay = false;
					}
					else
					{
						if( !CopyFile(path.c_str(), newp.c_str(), FALSE) )
							okay = false;
					}
				}
			}

			GetPkgsSize(hDlg, false);
			SetCfgsList(hDlg);
			SetTitle   (hDlg, true);

			main::SetStatusText(hDlg);
		}
	}

	return okay;
}

// ----------------------------------------------------------------------------
bool ExtractZip(HWND hDlg, ctstring& path)
{
	bool ret = zip::IsValid(path.c_str());

	if( ret )
	{
		tstring zipdir = gRuntime.wrkpath + _T("\\Zip");
		tstring pgfdir = gRuntime.wrkpath + _T("\\JPE\\") + main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES);
		tstring zipfnm = string::split(path, false, false, true, false);

		CreateDirectory(zipdir.c_str(),  NULL);
		CreateDirectory(pgfdir.c_str(),  NULL);
		main::CleanDir (zipdir.c_str(), _T("*.*"));

		if( ret = zip::UnZipToDirectory(path.c_str(), zipdir.c_str(), true) )
		{
			tstring inpdir = pgfdir + _T("\\") + zipfnm;

			CreateDirectory(inpdir.c_str(), NULL);

			if( ret = main::MoveDir(zipdir.c_str(), inpdir.c_str()) )
			{
			}
		}

		main::CleanDir (zipdir.c_str(), _T("*.*"));
		RemoveDirectory(zipdir.c_str());
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool GetAppInPkg(HWND hDlg, tstring& path)
{
	tstrings exes;
	LPCTSTR  exts[] = { _T(".exe"), _T(".lnk"), _T(".scr") };
	tstring  dir    = gRuntime.wrkpath + _T("\\JPE");
	bool     okay   = main::FindFiles(dir.c_str(), exts, SIZEOF(exts), true, exes);
	bool     ret    = false;

	if( okay ) // "remove" exes in JPE since they're not part of the portable file system
	{
		size_t bad = 0;

		for( size_t e = 0; e < exes.size(); e++ )
		{
			if( exes[e].find(_T('\\'), dir.size()+1) == tstring::npos )
			{
//				exes[e].clear();
				exes[e] = _T("");
				bad++;
			}
		}

		okay = bad < exes.size();
	}

	if( okay )
	{
		if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3_1), hDlg, AddAp31DlgProc, (LPARAM)&exes) == IDOK )
		{
			if( exes.size() == 1 )
			{
				path        =  exes.front();
				ret         =  true;
			}
		}
	}
	else
	{
		ErrorMsg(hDlg, _T("No in-package apps were found."), _T(""));
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool GetAppInstall(HWND hDlg, tstring& path, bool& iszip)
{
	static LPCTSTR typs[] = { _T("Supported Files (*.exe, *.zip)"), _T("Installers (*.exe)"), _T("Zip archives (*.zip)") };
	static LPCTSTR exts[] = { _T("*.exe;*.zip"), _T("*.exe"), _T("*.zip") };

	iszip = false;

	bool    ret =  false;
	tstring ttl = _T("Browse to and select the installer or archive");
	tstring dir = _T("");
	tstring fnm = _T("");

	path =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true, false);

	if( path.size() )
	{
		tstring ext    =  string::split(path, false, false, false, true);
		bool    zipext = _tcsicmp(ext.c_str(), _T(".zip")) == 0;

		if( zipext )
		{
			if( ret = zip::IsValid(path.c_str()) )
			{
				iszip = true;
			}
			else
			{
				ErrorMsg(hDlg, _T("The chosen .zip is not supported or is not valid."), path);
			}
		}
		else
		{
			if( ret = path::IsApp(path) )
			{
//				bool                                     wise;
//				BYTE installer = path::IsInstaller(path, wise);
			}
			else
			{
				ErrorMsg(hDlg, _T("Only 32 bit executables are supported at this time."), path);
			}
		}
	}

	return ret;
}
/*
// ----------------------------------------------------------------------------
bool GetAppLauncher(HWND hDlg, tstring& path)
{
	bool ret = false;

	if( gRuntime.launchs.size() )
	{
		tstringsi exes = gRuntime.launchs;

		if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3_1), hDlg, AddAp31DlgProc, (LPARAM)&exes) == IDOK )
		{
			if( exes.size() == 1 )
			{
				path        =  exes.front();
				ret         =  true;
			}
		}
	}
	else
	{
		ErrorMsg(hDlg, _T("No app launchers were found."), _T(""));
	}

	return ret;
}*/

// ----------------------------------------------------------------------------
bool GetAppOutPkg(HWND hDlg, tstring& path)
{
	static LPCTSTR typs[] = { _T("Apps (*.exe)") };
	static LPCTSTR exts[] = { _T("*.exe") };

	bool    ret  =  false;
	tstring ttl  = _T("Browse to and select the out-of-package app");
	tstring dir  = _T("");
	tstring fnm  = _T("");

	path =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true, false);

	if( path.size() )
	{
		if( ret = path::IsApp(path) )
		{
		}
		else
		{
			ErrorMsg(hDlg, _T("Only 32 bit executables are supported at this time."), path);
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool GetDirOutPkg(HWND hDlg, tstring& path)
{
	tstring init = _T("");
	tstring titl = _T("Browse to and select the out-of-package app folder to import:");
	bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), false, false, path);
	return  gotp;
}

// ----------------------------------------------------------------------------
bool GetDocs(HWND hDlg, tstrings& paths)
{
	static LPCTSTR typs[] = { _T("Some Document Types (*.doc?, *.od?, *.pdf, *.rtf)"), _T("Some Text Types (*.cfg, *.ini, *.log, *.txt)"), _T("All Files (*.*)") };
	static LPCTSTR exts[] = { _T("*.doc?;*.od?;*.pdf;*.rtf"), _T("*.cfg;*.ini;*.log;*.txt"), _T("*.*") };

	tchar   mydocs[MAX_PATH];
	SHGetSpecialFolderPath(hDlg, mydocs, CSIDL_PERSONAL, FALSE);

	tstring ttl    = _T("Browse to and select the documents to import");
	tstring dir    =  mydocs;
	tstring fnm    = _T("");
	tstring pathsq =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), true, dir, fnm, true, false);

	return  pathsq.size() && main::PathsList(pathsq, paths);
}

// ----------------------------------------------------------------------------
bool GetDocDirs(HWND hDlg, tstrings& paths)
{
	tstring path;
	tstring init = _T("");
	tstring titl = _T("Browse to and select the out-of-package documents folder to import:");
	bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), false, false, path);
	if(     gotp )
			paths.push_back(path);
	return  gotp;
}

// ----------------------------------------------------------------------------
bool GetFonts(HWND hDlg, tstrings& paths)
{
	static LPCTSTR typs[] = { _T("Font Files (*.fon, *.ttc, *.ttf)") };
	static LPCTSTR exts[] = { _T("*.fon;*.ttc;*.ttf") };

	tstring ttl    = _T("Browse to and select the fonts to install");
	tstring dir    = _T("");
	tstring fnm    = _T("");
	tstring pathsq =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), true, dir, fnm, true, false);

	return  pathsq.size() && main::PathsList(pathsq, paths);
}

// ----------------------------------------------------------------------------
bool GetLauncherCfg(ctstring& lpth, pkgLauncher& settings)
{
	BYTE*   ecfg       =  NULL;
	tstring lcfg       =  string::split(lpth, true,  true,  true,  false) + _T("_jauntePE.ini");
	HMODULE hExe       =  LoadLibraryEx(lpth.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
	int     esiz       =  eresource::Extract(hExe, 2, &ecfg);
	bool    installer  =  false;
	bool    packaged   =  false;
	tchar   text[1024] = _T("");

	settings.name      = _T("");
	settings.lexe      =  string::split(lpth, false, false, true, false);
	settings.apath     = _T("");
	settings.parms     = _T("");
	settings.paths     = _T("");
	settings.priority  =  0;
	settings.wtype     =  0;
	settings.ltype     = -1;
	settings.vers      = -1;

	{
		version  ver(lpth);
		settings.name  = string::totstr(ver.GetProductName());
	}

	if( ecfg && esiz )
	{
		settings.apath    =       main::GetIniSectVal(_T("Launch"), _T("Path"),        ecfg, esiz);
		settings.parms    =       main::GetIniSectVal(_T("Launch"), _T("Params"),      ecfg, esiz);
		settings.paths    =       main::GetIniSectVal(_T("Launch"), _T("Runtime"),     ecfg, esiz);
		settings.priority = _ttoi(main::GetIniSectVal(_T("Launch"), _T("RunPriority"), ecfg, esiz).c_str());
		settings.wtype    = _ttoi(main::GetIniSectVal(_T("Launch"), _T("RunType"),     ecfg, esiz).c_str());
		settings.ltype    = _ttoi(main::GetIniSectVal(_T("Launch"), _T("Type"),        ecfg, esiz).c_str());
		settings.vers     = _ttoi(main::GetIniSectVal(_T("Launch"), _T("Vers"),        ecfg, esiz).c_str());
	}
	else
	{
		GetPrivateProfileString(_T("Launch"), _T("Path"),    _T(""), text, SIZEOF(text), lcfg.c_str());
		settings.apath    = text;
		GetPrivateProfileString(_T("Launch"), _T("Params"),  _T(""), text, SIZEOF(text), lcfg.c_str());
		settings.parms    = text;
		GetPrivateProfileString(_T("Launch"), _T("Runtime"), _T(""), text, SIZEOF(text), lcfg.c_str());
		settings.paths    = text;

		settings.priority = GetPrivateProfileInt(_T("Launch"), _T("RunPriority"), settings.priority, lcfg.c_str());
		settings.wtype    = GetPrivateProfileInt(_T("Launch"), _T("RunType"),     settings.wtype,    lcfg.c_str());
		settings.ltype    = GetPrivateProfileInt(_T("Launch"), _T("Type"),        settings.ltype,    lcfg.c_str());
		settings.vers     = GetPrivateProfileInt(_T("Launch"), _T("Vers"),        settings.vers,     lcfg.c_str());
	}

	if( hExe )
		FreeLibrary(hExe);
	if( ecfg )
		delete [] ecfg;

	return settings.vers == CURLAUNCHVERS;
}
/*
// ----------------------------------------------------------------------------
bool GetLauncherCfg(ctstring& lpth, int& type, int& vers, tstring& apth)
{
	BYTE*   ecfg           =  NULL;
	tstring lcfg           =  string::split(lpth, true,  true,  true,  false) + _T("_jauntePE.ini");
	HMODULE hExe           =  LoadLibraryEx(lpth.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
	int     esiz           =  eresource::Extract(hExe, 2, &ecfg);
	bool    installer      =  false;
	bool    packaged       =  false;
	tchar   path[MAX_PATH] = _T("");

	type = -1;
	vers = -1;
	apth = _T("");

	if( ecfg && esiz )
	{
		type = _ttoi(main::GetIniSectVal(_T("Launch"), _T("Type"),  ecfg, esiz).c_str());
		vers = _ttoi(main::GetIniSectVal(_T("Launch"), _T("Vers"),  ecfg, esiz).c_str());
		apth =       main::GetIniSectVal(_T("Launch"), _T("Path"),  ecfg, esiz);
	}
	else
	{
		type =  GetPrivateProfileInt    (_T("Launch"), _T("Type"),  type,                      lcfg.c_str());
		vers =  GetPrivateProfileInt    (_T("Launch"), _T("Vers"),  vers,                      lcfg.c_str());
		esiz =  GetPrivateProfileString (_T("Launch"), _T("Path"), _T(""), path, SIZEOF(path), lcfg.c_str());
		apth =  path;
	}

	if( hExe )
		FreeLibrary(hExe);
	if( ecfg )
		delete [] ecfg;

	return vers == CURLAUNCHVERS;
}*/

// ----------------------------------------------------------------------------
int64 GetPkgsSize(HWND hDlg, bool show)
{
	int64    pkgsz64 = gRuntime.pkgsz64;
//	tstring  jpepath = gRuntime.wrkpath + _T("\\JPE");
	tstring  jpepath = gRuntime.wrkpath;
	gRuntime.pkgsz64 = main::SizeDir(jpepath.c_str());

	if( show )
		SendMessage(hDlg, WM_TIMER, 0, 0);

	return pkgsz64;
}

// ----------------------------------------------------------------------------
tstring GetJPESpecialFolder(int folder)
{
	tstring   sfold = string::totstr(folder);
	tstringIt kIt   = gRuntime.wfspclk.begin();
	tstringIt vIt   = gRuntime.wfspclv.begin();

	for( ; kIt != gRuntime.wfspclk.end(); ++kIt, ++vIt )
	{
		if( _tcsicmp(kIt->c_str(), sfold.c_str()) == 0 )
			return *vIt;
	}

	return main::GetJPESpecialFolder(folder);
}
/*
// ----------------------------------------------------------------------------
bool IsBinaryJPEReg(ctstring& path, HWND hDlg)
{
	char   hdrr[36] = "";
	LPCSTR hdrs     = "Windows Registry Editor Version 5.00";
	HANDLE hFile    =  CreateFile(path.c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
	bool   ret      =  true;

	if( hFile      !=  INVALID_HANDLE_VALUE )
	{
		DWORD hdrl  =  sizeof(hdrr);
		DWORD read  =  0;
		BOOL  okay1 =  ReadFile(hFile, hdrr, hdrl, &read, NULL);
		BOOL  okay2 =  CloseHandle(hFile);

		if( okay1 )
			ret = !(read == hdrl && memcmp(hdrr, hdrs, hdrl) == 0);
	}

	if( ret && hDlg && path::Exists(path) )
		ErrorMsg(hDlg, _T("This feature is not yet available for use with ")
					   _T("binary based portable registry files. ")
					   _T("A fix is in the works."), _T(""));

	return ret;
}*/

// ----------------------------------------------------------------------------
bool IsKeyIncluded(ctstring& path)
{
	if( !gRuntime.regredi ) return false;

	size_t plen     =   path.size(), vlen;
	bool   included = !(gRuntime.regexcv.size() == 1 && gRuntime.regexcv[0] == _T("*"));

	if( included )
	{
		for( size_t v = 0; v < gRuntime.regexcv.size(); v++ )
		{
			vlen = gRuntime.regexcv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.regexcv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != _T('\\') ) continue;

			included = false;
			break;
		}
	}

	if( !included )
	{
		for( size_t v = 0; v < gRuntime.regincv.size(); v++ )
		{
			vlen = gRuntime.regincv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.regincv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != _T('\\') ) continue;

			included = true;
			break;
		}
	}

/*	if( included )
	{
		included = false;

		for( size_t v = 0; v < gRuntime.regpclk.size(); v++ )
		{
			vlen = gRuntime.regpclk[v].size();

			if( plen >= vlen )
			{
				if( _tcsnicmp(gRuntime.regpclk[v].c_str(), path.c_str(), vlen) == 0 )
				{
//					if( plen == vlen || (plen > vlen && path[vlen] == _T('\\')) )
					{
						included = true;
						break;
					}
				}
			}
		}

		if( !included )
		{
			int sf   = shell::GetSpecialFolder(path);
			included = sf != -1 && sf != 40;
		}
	}*/

	return included;
}

// ----------------------------------------------------------------------------
bool IsKeyMerged(ctstring& path)
{
	bool   merged = true;
	size_t plen   = path.size(), vlen;

	for( size_t v = 0; v < gRuntime.regignv.size(); v++ )
	{
		vlen = gRuntime.regignv[v].size();

		if( plen < vlen ) continue;
		if( _tcsnicmp(gRuntime.regignv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
		if( plen > vlen && path[vlen] != _T('\\') ) continue;

		merged = false;
		break;
	}

	return merged;
}

// ----------------------------------------------------------------------------
bool IsPathIncluded(ctstring& path)
{
	if( !gRuntime.wfsredi ) return false;

	size_t plen     =   path.size(), vlen;
	bool   included = !(gRuntime.wfsexcv.size() == 1 && gRuntime.wfsexcv[0] == _T("*"));

	if( included )
	{
		for( size_t v = 0; v < gRuntime.wfsexcv.size(); v++ )
		{
			vlen = gRuntime.wfsexcv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.wfsexcv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != _T('\\') ) continue;

			included = false;
			break;
		}
	}

	if( !included )
	{
		for( size_t v = 0; v < gRuntime.wfsincv.size(); v++ )
		{
			vlen = gRuntime.wfsincv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.wfsincv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != _T('\\') ) continue;

			included = true;
			break;
		}
	}

	if( included )
	{
		included = false;

		for( size_t v = 0; v < gRuntime.wfspclk.size(); v++ )
		{
			vlen = gRuntime.wfspclk[v].size();

			if( plen >= vlen )
			{
				if( _tcsnicmp(gRuntime.wfspclk[v].c_str(), path.c_str(), vlen) == 0 )
				{
//					if( plen == vlen || (plen > vlen && path[vlen] == _T('\\')) )
					{
						included = true;
						break;
					}
				}
			}
		}

		if( !included )
		{
			int sf   = shell::GetSpecialFolder(path);
			included = sf != -1 && sf != 40;
		}
	}

	return included;
}

// ----------------------------------------------------------------------------
bool IsPathMerged(ctstring& path)
{
	bool   merged = true;
	size_t plen   = path.size(), vlen;

	for( size_t v = 0; v < gRuntime.wfsignv.size(); v++ )
	{
		vlen = gRuntime.wfsignv[v].size();

		if( plen < vlen ) continue;
		if( _tcsnicmp(gRuntime.wfsignv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
		if( plen > vlen && path[vlen] != _T('\\') ) continue;

		merged = false;
		break;
	}

	return merged;
}

// ----------------------------------------------------------------------------
bool IsRuntimeOkay(HWND hDlg)
{
	tstring path = gRuntime.wrkpath + _T("\\JPE\\jauntePE.dll");
	version ver(path);
	wstring bld  = ver.GetSpecialBuild();
	bool    ret  = bld >= L"20110404-001";

	if( !ret &&  hDlg )
	{
		ErrorMsg(hDlg, _T("The package must first be upgraded to use this feature.\n")
					   _T("Please see the readme.txt for the reason(s) why."), _T(""));
	}

	return  ret;
}

// ----------------------------------------------------------------------------
void LoadCfgWFS()
{
	tstrings keys, vals;
	tstring  cfgpath = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");

	gRuntime.regredi = GetPrivateProfileInt(_T("Registry"), _T("Use"), -1, cfgpath.c_str()) == 1;

	main::GetIniSectVals(_T("RegistryExclude"), NULL, NULL, cfgpath.c_str(), keys, vals);
	gRuntime.regexck = keys;
	gRuntime.regexcv = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("RegistryInclude"), NULL, NULL, cfgpath.c_str(), keys, vals);
	gRuntime.reginck = keys;
	gRuntime.regincv = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("RegistryIgnore"), NULL, NULL, cfgpath.c_str(), keys, vals);
	gRuntime.regignk = keys;
	gRuntime.regignv = vals;
	keys.clear();
	vals.clear();

	gRuntime.wfsredi = GetPrivateProfileInt(_T("Filesystem"), _T("Use"), -1, cfgpath.c_str()) == 1;

	main::GetIniSectVals(_T("FilesystemExclude"), NULL, NULL, cfgpath.c_str(), keys, vals);
	main::GetSpecialFolderPaths(vals);
	gRuntime.wfsexck = keys;
	gRuntime.wfsexcv = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("FilesystemInclude"), NULL, NULL, cfgpath.c_str(), keys, vals);
	main::GetSpecialFolderPaths(vals);
	gRuntime.wfsinck = keys;
	gRuntime.wfsincv = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("FilesystemIgnore"), NULL, NULL, cfgpath.c_str(), keys, vals);
	main::GetSpecialFolderPaths(vals);
	gRuntime.wfsignk = keys;
	gRuntime.wfsignv = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("SpecialFolders"), NULL, NULL, cfgpath.c_str(), keys, vals);
//	main::GetSpecialFolderPaths(vals);
	gRuntime.wfspclk = keys;
	gRuntime.wfspclv = vals;
}

// ----------------------------------------------------------------------------
bool MergeCfg(ctstring& fromCfg, ctstring& toCfg, ctstring& comboSect)
{
	tstrings sects, fkeys, fvals;

	main::GetIniSectVals(NULL, NULL, 0, fromCfg.c_str(), sects, fvals);

	for( size_t s = 0; s < sects.size(); s++ )
	{
		fkeys.clear();
		fvals.clear();

		main::GetIniSectVals(sects[s].c_str(), NULL, 0, fromCfg.c_str(), fkeys, fvals);

		if( sects[s] == comboSect )
		{
			tstrings tkeys, tvals, ckeys, cvals;
			main::GetIniSectVals(sects[s].c_str(), NULL, 0, toCfg.c_str(), tkeys, tvals);

			for( size_t k = 0; k < tkeys.size(); k++ )
				WritePrivateProfileString(sects[s].c_str(), tkeys[k].c_str(), NULL, toCfg.c_str());

			for( size_t k = 0; k < fkeys.size(); k++ )
			{
				if( std::find(tkeys.begin(), tkeys.end(), fkeys[k]) != tkeys.end() )
					WritePrivateProfileString(sects[s].c_str(), fkeys[k].c_str(), fvals[k].c_str(), toCfg.c_str());
			}
		}
		else
		{
			for( size_t k = 0; k < fkeys.size(); k++ )
				WritePrivateProfileString(sects[s].c_str(), fkeys[k].c_str(), fvals[k].c_str(), toCfg.c_str());
		}
	}

	return true;
}

// ----------------------------------------------------------------------------
void NewPkg(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd, bool addapp, LPCTSTR name)
{
	if( !ClearWork(hDlg, save, false, appDataIsoCmd, appDataIgnCmd, usrDataIsoCmd, usrDataIgnCmd) ) return;

	switch( appDataIsoCmd )
	{
	case IDC_NONE:     gRuntime.pkgtype =  0; break;
	case IDC_BASIC:    gRuntime.pkgtype =  1; break;
	case IDC_SANDBOX:  gRuntime.pkgtype =  3; break;
	case IDC_USERPROF: gRuntime.pkgtype =  5; break;
	case IDC_ALLUSERS: gRuntime.pkgtype =  6; break;
	case IDC_CDRIVE:   gRuntime.pkgtype =  7; break;
	default:           gRuntime.pkgtype = -1; break;
	}

	if( appDataIgnCmd == IDC_SANDBOX )
		gRuntime.pkgtype++;

	switch( usrDataIsoCmd )
	{
	case IDC_NONE:     gRuntime.pkgdata =  0; break;
	case IDC_BASIC:    gRuntime.pkgdata =  1; break;
	case IDC_SANDBOX:  gRuntime.pkgdata =  3; break;
	default:           gRuntime.pkgdata = -1; break;
	}

	if( usrDataIgnCmd == IDC_SANDBOX )
		gRuntime.pkgdata++;

	GetPkgsSize(hDlg,  false);
	SetAppsList(hDlg, _T(""), name);
	SetCfgsList(hDlg);
	SetTitle   (hDlg,  false, false);
	LoadCfgWFS ();

	if( addapp )
		SendMessage(hDlg, WM_COMMAND, ID_FILE_ADD_APP, 0);
}

// ----------------------------------------------------------------------------
bool NewWorkSetup(int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd)
{
	tstring boxDir = gRuntime.dir + _T("\\Toolbox");
	tstring cfgDir = boxDir       + _T("\\Configs");
	tstring qwkDir = boxDir       +  main::QuickDir(true, false);
	tstring jpeDir = qwkDir       + _T("\\JPE");

	if( path::Exists(boxDir) == false ) return false;
	if( path::Exists(cfgDir) == false ) return false;

	CreateDirectory(qwkDir.c_str(), NULL);
	CreateDirectory(jpeDir.c_str(), NULL);

	tstring  dllCurPath = gRuntime.dir + _T("\\Runtime\\jauntePE\\min\\jauntePE.dll");
	tstring  dllNewPath = jpeDir       + _T("\\jauntePE.dll");

	CopyFile(dllCurPath.c_str(), dllNewPath.c_str(), FALSE);

	if( appDataIsoCmd <= 0 )
	{
		switch( gRuntime.pkgtype )
		{
		case -1: appDataIsoCmd = IDC_DEFAULT;  appDataIgnCmd = IDC_NONE;    break;
		case  0: appDataIsoCmd = IDC_NONE;     appDataIgnCmd = IDC_NONE;    break;
		case  1: appDataIsoCmd = IDC_BASIC;    appDataIgnCmd = IDC_NONE;    break;
		case  2: appDataIsoCmd = IDC_BASIC;    appDataIgnCmd = IDC_SANDBOX; break;
		case  3: appDataIsoCmd = IDC_SANDBOX;  appDataIgnCmd = IDC_NONE;    break;
		case  4: appDataIsoCmd = IDC_SANDBOX;  appDataIgnCmd = IDC_SANDBOX; break;
		case  5: appDataIsoCmd = IDC_USERPROF; appDataIgnCmd = IDC_NONE;    break;
		case  6: appDataIsoCmd = IDC_ALLUSERS; appDataIgnCmd = IDC_NONE;    break;
		case  7: appDataIsoCmd = IDC_CDRIVE;   appDataIgnCmd = IDC_NONE;    break;
		}
	}

	if( usrDataIsoCmd <= 0 )
	{
		switch( gRuntime.pkgdata )
		{
		case -1: usrDataIsoCmd = IDC_DEFAULT;  usrDataIgnCmd = IDC_NONE;    break;
		case  0: usrDataIsoCmd = IDC_NONE;     usrDataIgnCmd = IDC_NONE;    break;
		case  1: usrDataIsoCmd = IDC_BASIC;    usrDataIgnCmd = IDC_NONE;    break;
		case  2: usrDataIsoCmd = IDC_BASIC;    usrDataIgnCmd = IDC_SANDBOX; break;
		case  3: usrDataIsoCmd = IDC_SANDBOX;  usrDataIgnCmd = IDC_NONE;    break;
		case  4: usrDataIsoCmd = IDC_SANDBOX;  usrDataIgnCmd = IDC_SANDBOX; break;
		}
	}

	int  type = -1;
	int  data = -1;
	int  vers =  CURPACKAGVERS;
	bool aign =  appDataIgnCmd == IDC_SANDBOX;
	bool uign =  usrDataIgnCmd == IDC_SANDBOX;

	tstring appCurPath;
	tstring usrCurPath;
	tstring cfgNewPath = jpeDir + _T("\\JauntePE_jauntePE.ini");

	switch( appDataIsoCmd )
	{
	case IDC_NONE:     type = 0; appCurPath = _T("\\_1None_1None.ini");                break;
	case IDC_BASIC:    type = 1; appCurPath = _T("\\_2Basic_1None.ini");               break;
	case IDC_SANDBOX:  type = 3; appCurPath = _T("\\_4Restricted_1None.ini");          break;
	case IDC_USERPROF: type = 5; appCurPath = _T("\\_UserProf_JauntePE_jauntePE.ini"); break;
	case IDC_ALLUSERS: type = 6; appCurPath = _T("\\_AllUsers_JauntePE_jauntePE.ini"); break;
	case IDC_CDRIVE:   type = 7; appCurPath = _T("\\_CDrive_JauntePE_jauntePE.ini");   break;
	default:                     appCurPath = _T("\\_Default_JauntePE_jauntePE.ini");  break;
	}

	if( aign ) type++;

	switch( usrDataIsoCmd )
	{
	case IDC_NONE:    data =  0;            usrCurPath = _T("\\_1None_1None.ini");       break;
	case IDC_BASIC:   data = !uign ? 1 : 2; usrCurPath = _T("\\_1None_2Basic.ini");      break;
	case IDC_SANDBOX: data = !uign ? 3 : 4; usrCurPath = _T("\\_1None_4Restricted.ini"); break;
	}

	if( data == -1 )
	{
		tstring  cfgCurPath = cfgDir + appCurPath;
		CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);
	}
	else
	{
		tstring  appNewPath = jpeDir +  appCurPath;
		tstring  usrNewPath = jpeDir +  usrCurPath;
		appCurPath          = cfgDir +  appCurPath;
		usrCurPath          = cfgDir +  usrCurPath;
		tstring  cfgCurPath = cfgDir + _T("\\_0Base_0Base.ini");

		CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);
		CopyFile(appCurPath.c_str(), appNewPath.c_str(), FALSE);
		CopyFile(usrCurPath.c_str(), usrNewPath.c_str(), FALSE);

		if( !aign )
			WritePrivateProfileString(_T("FilesystemIgnore"), NULL, NULL, appNewPath.c_str());

		if( !uign )
			WritePrivateProfileString(_T("FilesystemIgnore"), NULL, NULL, usrNewPath.c_str());

		MergeCfg(appNewPath, cfgNewPath, _T(""));
		MergeCfg(usrNewPath, cfgNewPath, type == 0 ? _T("") : _T("FilesystemExclude"));

		DeleteFile(appNewPath.c_str());
		DeleteFile(usrNewPath.c_str());

		if( aign || uign )
		{
			tstrings keys, vals;
			main::GetIniSectVals(_T("FilesystemIgnore"), NULL, NULL, cfgNewPath.c_str(), keys, vals);

			for( size_t k = 0; k < keys.size(); k++ )
			{
				int sfn = _ttoi(vals[k].c_str());
				main::CreateJPEDirHierarchy(sfn);
			}
		}
	}

	tstring stype = string::totstr(type);
	tstring sdata = string::totstr(data);
	tstring svers = string::totstr(vers);

	WritePrivateProfileString(_T("Package"), _T("Type"), stype.c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Package"), _T("Data"), sdata.c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Package"), _T("Vers"), svers.c_str(), cfgNewPath.c_str());

	return true;
}

// ----------------------------------------------------------------------------
void RemoveRecent(ctstring& path)
{
	tstringIt it = std::find(gProps.recents.begin(), gProps.recents.end(), path);

	if( it != gProps.recents.end() )
		gProps.recents.erase(it);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RunApp(HWND hDlg, HWND hFocus, int item, HDROP hDrop)
{
	tchar   pathsz [1024];
	tstring spath,  pathstr;
	uint    nDrop = DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);
	if(     nDrop < 1 ) return;

	for( uint p = 0; p < nDrop; p++ )
	{
		if( DragQueryFile(hDrop, p, pathsz, SIZEOF(pathsz)) )
		{
			spath    =  main::GetJPESpecialFolderSystSubf(pathsz);
			pathstr +=  p ? _T(" ") : _T("");
			pathstr += _T("\"") + spath + _T("\"");
		}
	}

	DragFinish(hDrop);

	RunApp(hDlg, hFocus, item, pathstr);
}

// ----------------------------------------------------------------------------
void RunApp(HWND hDlg, HWND hFocus, int item, ctstring& parms)
{
	size_t launcher;
	HWND   hApps   =   GetDlgItem(hDlg, IDC_APPS);
	LVITEM lvi     = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };

	if( !ListView_GetItem(hApps, &lvi) )         return;
		launcher   =   lvi.lParam & ~LVFF_FANCY_MASK;
	if( launcher  >=   gRuntime.launchs.size() ) return;
	if( launcher  <    0 )                       return;

	tstring pkgexe =   gRuntime.launchs[launcher];
	tstring exefnm =   string::split(pkgexe, false, false, true, true);
	tstring wrkexe =   gRuntime.wrkpath + _T("\\") + exefnm;
	tstring launch =   pkgexe;
	bool    unpkgd =  _tcsicmp(pkgexe.c_str(), wrkexe.c_str()) == 0;
	bool    okay   =   unpkgd; // launcher is in work dir

	if( !unpkgd )  // run packaged launchers from work dir to use its storage
	{
		if( (okay  =   CopyFile(pkgexe.c_str(), wrkexe.c_str(), FALSE) == TRUE) )
			launch =   wrkexe;
	}

	if( okay )
	{
#ifdef _DEBUG
		tchar                                text[1024];
		ListView_GetItemText(hApps, item, 0, text, SIZEOF(text));

		tstring dir  =  string::split(launch, true, true, false, false);
		tstring msg  = _T("Run ") + tstring(text) + _T("?\n\nExe:\t") + exefnm + _T("\nDir:\t") + dir + _T("\nParms:\t") + parms;
		int     cmd  =  MessageBox(hDlg, msg.c_str(), gRuntime.apptitl.c_str(), MB_YESNO | MB_ICONQUESTION | MB_SETFOREGROUND);
		if(     cmd !=  IDYES )
		{
			if( !unpkgd )
				DeleteFile(launch.c_str());
			return;
		}
#endif
		runAppData rad;

		rad.hDlg   = hDlg;
		rad.hFocus = hFocus;
		rad.hMsg   = NULL;
		rad.launch = launch;
		rad.parms  = parms;
		rad.unpkgd = unpkgd;
		rad.quit   = false;
		rad.rc     = 0;
		rad.le     = 0;

		pkgLauncher            lcfg;
		GetLauncherCfg(launch, lcfg);

		bool    install = lcfg.ltype == 0;
		tstring jpecfg  = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
		tstring cfgsav  = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE_save.ini");

		if( install )
		{
			tstring  runcfg = gRuntime.dir + _T("\\Toolbox\\Configs\\_Install_JauntePE_jauntePE.ini");
			MoveFile(jpecfg.c_str(), cfgsav.c_str());
			CopyFile(runcfg.c_str(), jpecfg.c_str(), FALSE);
		}

		if( !RunAppWatch(rad) )
			ErrorMsg(hDlg, _T("Failed to start the launcher to run the app."), launch);

		if( install )
		{
			DeleteFile(jpecfg.c_str());
			MoveFile  (cfgsav.c_str(), jpecfg.c_str());
		}

		SetCfgsList(hDlg);
	}
	else
	{
		ErrorMsg(hDlg, _T("Failed to copy the launcher into the work folder."), launch);
	}
}

// ----------------------------------------------------------------------------
bool RunAppWatch(runAppData& rad)
{
	bool   okay = DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_RUN_APP), rad.hFocus, RunAppDlgProc, (LPARAM)&rad) == IDOK;
	return okay;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK RunAppDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static runAppData* pRAD = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pRAD = (runAppData*)lParam;

			if( pRAD )
			{
				DWORD  tid, ec;
				pRAD->hMsg     = hDlg;
				HANDLE hThread = CreateThread(NULL, 0, RunAppWatchFunc, pRAD, 0, &tid);

				Sleep(1000);

				bool okay =  hThread &&  GetExitCodeThread(hThread, &ec);
				bool actv =  okay    &&  ec   ==  STILL_ACTIVE;
				bool done =  okay    &&  ec   ==  0;
				bool stop = !okay    && !actv && !done;

				CloseHandle(hThread);

				if( stop )
					EndDialog(hDlg, IDCANCEL);
			}

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED )
			{
				switch( LOWORD(wParam) )
				{
				case IDOK:
				case IDCANCEL:
					EndDialog(hDlg, IDOK);
					if( pRAD )
						pRAD->quit = true;
					break;
				}
			}
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
DWORD WINAPI RunAppWatchFunc(LPVOID pParam)
{
	DWORD       rc   =  pParam != NULL ? 0 : 1;
	runAppData* pRAD = (runAppData*)pParam;

	if( pRAD )
	{
		dlg::SetIcon(pRAD->hDlg, IDI_MAIN, 1);

		if( !RunAppWatchJob(pRAD->hDlg, pRAD->hMsg, pRAD->launch, pRAD->parms, pRAD->unpkgd, pRAD->quit, pRAD->rc, pRAD->le) )
		{
			if( IsWindow (pRAD->hMsg) )
				EndDialog(pRAD->hMsg,  IDOK);

			if( pRAD->rc == 1 )
				ErrorMsg (pRAD->hDlg, _T("The app launcher failed to start."), _T(""));

			rc = pRAD->rc;
		}
	}

	dlg::Quit(pRAD->hDlg, 1);

	return rc;
}

//HANDLE ElevatedAccessOn (bool& aon);
//void   ElevatedAccessOff(bool  aon, HANDLE hToken);

// ----------------------------------------------------------------------------
bool RunAppWatchJob(HWND hDlg, HWND hMsg, ctstring& launch, ctstring& parms, bool unpkgd, const bool& quit, int& rc, DWORD& le)
{
	STARTUPINFO         si;
	PROCESS_INFORMATION pi;
	bool                err     =  true;
//	tstring             cmdline =  launch;
	tstring             cmdline = _T("\"") + launch + _T("\"");

	if( parms.size() )
		cmdline += _T(" ") + parms;

	ZeroMemory(&si, sizeof(si));
	ZeroMemory(&pi, sizeof(pi));

	si.cb = sizeof(si);

//	bool   aon    = false;
//	HANDLE hToken = ElevatedAccessOn(aon);
//
//	if( !hToken )
//	{
//		MessageBox(hDlg, _T("Couldn't elevate access."), JPEAPPNM, MB_OK);
//		return false;
//	}

#ifdef _DEBUG
	if( CreateProcess(launch.c_str(), (LPTSTR)cmdline.c_str(), NULL, NULL, FALSE, CREATE_SUSPENDED | NORMAL_PRIORITY_CLASS | CREATE_BREAKAWAY_FROM_JOB, NULL, NULL, &si, &pi) )
#else
	if( CreateProcess(launch.c_str(), (LPTSTR)cmdline.c_str(), NULL, NULL, FALSE, CREATE_SUSPENDED | NORMAL_PRIORITY_CLASS, NULL, NULL, &si, &pi) )
#endif
	{
		HANDLE hJob = CreateJobObject(NULL, JPEAPPNM _T("_InstallJob"));

		if( hJob )
		{
			HANDLE hCompPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 1);

			if( hCompPort )
			{
				JOBOBJECT_ASSOCIATE_COMPLETION_PORT jacp = { 0, hCompPort };

				if( SetInformationJobObject(hJob, JobObjectAssociateCompletionPortInformation, &jacp, sizeof(jacp)) )
				{
					if( AssignProcessToJobObject(hJob, pi.hProcess) )
					{
						DWORD       nbt = 0, ck = 0;
						OVERLAPPED* pO  = NULL;

						ResumeThread(pi.hThread);

						SetTitle(hDlg, true);
						main::SetStatusText(hDlg, main::LoadText(_T("Running...")));

						if( !unpkgd )
						{
							while( !DeleteFile(launch.c_str()) )
								Sleep(250);
						}

						while( !quit )
						{
							if( GetQueuedCompletionStatus(hCompPort, &nbt, &ck, &pO, 1000) )
							{
								if( nbt == JOB_OBJECT_MSG_ACTIVE_PROCESS_ZERO )
								{
									EndDialog(hMsg, IDOK);
									err =  false;
									break;
								}
							}
						}

						if( err )
						{
							le = GetLastError();
							rc = 6;
						}

						main::SetStatusText(hDlg);
					}
					else
					{
						le = GetLastError();
						rc = 5;
					}
				}
				else
				{
					le = GetLastError();
					rc = 4;
				}

				CloseHandle(hCompPort);
			}
			else
			{
				le = GetLastError();
				rc = 3;
			}

			if( err )
				TerminateJobObject(hJob, 0);

			CloseHandle(hJob);
		}
		else
		{
			le = GetLastError();
			rc = 2;
		}
	}
	else
	{
		le = GetLastError();
		rc = 1;
	}

	if( err )
	{
		if( pi.hProcess )
			TerminateProcess(pi.hProcess, 0);

//		LPTSTR  buf = NULL;
//
//		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
//					  NULL, le, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&buf, 0, NULL);
//
//		tstring msg = buf;
//
//		LocalFree(buf);
	}

	if( pi.hThread )
		CloseHandle(pi.hThread);

	if( pi.hProcess )
		CloseHandle(pi.hProcess);

//	if( aon && hToken )
//		ElevatedAccessOff(aon, hToken);

	return !err;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef BOOL (__stdcall *tdOpenThreadToken)(HANDLE hThread, DWORD access, BOOL asSelf, PHANDLE hToken);
typedef BOOL (__stdcall *tdImpersonateSelf)(SECURITY_IMPERSONATION_LEVEL ImpersonationLevel);
typedef BOOL (__stdcall *tdGetTokenInformation)(HANDLE hToken, TOKEN_INFORMATION_CLASS tic, LPVOID pTI, DWORD tiLen, PDWORD retLen);
typedef BOOL (__stdcall *tdLookupPrivilegeValueA)(LPCSTR sysName, LPCSTR name, PLUID pLUID);
typedef BOOL (__stdcall *tdAdjustTokenPrivileges)(HANDLE hToken, BOOL disableAll, PTOKEN_PRIVILEGES pNew, DWORD bufLen, PTOKEN_PRIVILEGES pOld, PDWORD retLen);

bool SetPrivilege(tdLookupPrivilegeValueA& pLookupPrivilegeValueA, tdAdjustTokenPrivileges& pAdjustTokenPrivileges, HANDLE hToken, LPCSTR privilege, bool enable);

#define SE_ELEVATEA "SeDebugPrivilege"
//#define SE_ELEVATEA "SeImpersonatePrivilege"
//#define SE_ELEVATEA "SeTcbPrivilege"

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

			if( pLookupPrivilegeValueA(NULL, SE_ELEVATEA, &luid) )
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

	if( !aon && !SetPrivilege(pLookupPrivilegeValueA, pAdjustTokenPrivileges, hToken, SE_ELEVATEA, TRUE) )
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
	if( !aon )  SetPrivilege(pLookupPrivilegeValueA, pAdjustTokenPrivileges, hToken, SE_ELEVATEA, FALSE);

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
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SavePkg(HWND hDlg, ctstring& wrkdir, ctstring& pkgdir, bool dellaunchs, bool saveJPE)
{
	tstring wrkjpe = wrkdir + _T("\\JPE");
	tstring pkgjpe = pkgdir + _T("\\JPE");

	if( saveJPE )
	{
		CreateDirectory(pkgjpe.c_str(), NULL); // need this on xp for some reason

		if( !main::CopyDir(wrkjpe.c_str(), pkgjpe.c_str()) )
		{
			ErrorMsg(hDlg, _T("Failed to copy the work folder's contents into the package folder."), pkgdir);
			return false;
		}
	}

	tstrings exes;

	if( main::FindFiles(wrkdir.c_str(), _T("*.exe"), exes) )
	{
		tstring pkgexe, pkgini;

		for( size_t e = 0; e < exes.size(); e++ )
		{
			pkgexe = pkgdir + _T("\\") + string::split(exes[e], false, false, true, true);
			pkgini = pkgdir + _T("\\") + string::split(exes[e], false, false, true, false) + _T("_jauntePE.ini");

			if( CopyFile(exes[e].c_str(), pkgexe.c_str(), FALSE) && dellaunchs )
			{
				DeleteFile(exes[e].c_str());
				DeleteFile(pkgini.c_str());
			}
		}
	}

	if( main::FindFiles(pkgdir.c_str(), _T("*.exe"), exes) )
	{
		tstring delexe;

		for( size_t d = 0; d < gRuntime.deletes.size(); d++ )
		{
			delexe = pkgdir + _T("\\") + string::split(gRuntime.deletes[d], false, false, true, true);

			if( path::Exists(delexe) )
				DeleteFile(delexe.c_str());
		}
	}

	gRuntime.deletes.clear();

	return true;
}

// ----------------------------------------------------------------------------
bool SavePkgAs(HWND hDlg, ctstring& wrkdir)
{
	tstring name    =  gRuntime.pkgname;;
	tstring title   = _T("Browse to the folder to save the package folder into");
	tstring begpath =  gRuntime.pkgpath + _T("\\..");
	tstring pkgpath =  main::GetSaveFile(hDlg, NULL, NULL, 0, title.c_str(), false, begpath, name, false);

	if( pkgpath.size() )
	{
		if( path::Exists(pkgpath) )
		{
			ErrorMsg(hDlg, _T("A file system entry with the same name as the new package folder already exists."), pkgpath);
			return false;
		}

		if( !CreateDirectory(pkgpath.c_str(), NULL) )
		{
			ErrorMsg(hDlg, _T("Failed to create the new package folder."), pkgpath);
			return false;
		}

		if( gRuntime.pkgpath.size() )
		{
			if( !SavePkg(hDlg, gRuntime.pkgpath, pkgpath, false, true) )
				return false;
		}

		if( SavePkg(hDlg, wrkdir, pkgpath, true, true) )
		{
			AddRecent(pkgpath);
			GetPkgsSize(hDlg, false);
			SetAppsList(hDlg, pkgpath.c_str());
			SetCfgsList(hDlg);
			SetTitle   (hDlg, false, false);
			return true;
		}
	}

	return false;
}

// ----------------------------------------------------------------------------
bool SavePkgPrompted(HWND hDlg, ctstring& wrkdir)
{
	bool ret;

	if( ret = path::Exists(wrkdir) ) // defaults to "can continue" if exists, otherwise no
	{
		tstrings                                   pths;
		main::FindFiles(wrkdir.c_str(), _T("*.*"), pths);

		if( pths.size () == 1 && pths[0] == (wrkdir + _T("\\JPE")) )
			pths.clear();

		if( pths.size () || gRuntime.pkgchgd )
		{
			tstring pkg = gRuntime.pkgname.size() ? gRuntime.pkgname : main::LoadText(_T("Untitled"));
			tstring msg = main::LoadText(_T("Save changes to")) + _T(" ")  + pkg + _T("?");
#ifdef _DEBUGNEW
			msg += _T("\n\n");
			for( size_t p = 0; p < pths.size(); p++ )
				msg += pths[p] + _T("\n");
#endif
			switch( MessageBox(hDlg, msg.c_str(), gRuntime.apptitl.c_str(), MB_YESNOCANCEL | MB_ICONQUESTION | MB_SETFOREGROUND) )
			{
			case IDCANCEL: ret = false; break;
			case IDNO:     ret = true;  break;
			case IDYES:
				{
					if( gRuntime.pkgpath.empty() )
					{
						ret = SavePkgAs(hDlg, wrkdir);
					}
					else
					if( ret = SavePkg(hDlg, wrkdir, gRuntime.pkgpath, true, true) )
					{
						GetPkgsSize(hDlg, false);
						SetAppsList(hDlg, gRuntime.pkgpath.c_str());
						SetCfgsList(hDlg);
						SetTitle   (hDlg, false, false);
					}
				}
				break;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
int SelApp(HWND hDlg, ctstring& path)
{
	int  item  = -1;
	HWND hApps =  GetDlgItem(hDlg, IDC_APPS);

	for( size_t i = 0; i < gRuntime.launchs.size(); i++ )
	{
		if( _tcsicmp(gRuntime.launchs[i].c_str(), path.c_str()) == 0 )
		{
/*			LVFINDINFO lvfi = { LVFI_PARAM, NULL, i, 0, 0, 0 };
			if( (item = ListView_FindItem(hApps, -1, &lvfi)) != -1 )
			{
				SelApp(hDlg, item);
			}*/

			LVFINDINFO lvfi1  = { LVFI_PARAM, NULL, i,                     0, 0, 0 };
			LVFINDINFO lvfi2  = { LVFI_PARAM, NULL, i | LVFF_FANCY_ERROR,  0, 0, 0 };
			int        item1  =   ListView_FindItem(hApps, -1, &lvfi1);
			int        item2  =   ListView_FindItem(hApps, -1, &lvfi2);

			if( item1  != -1 ||   item2 != -1 )
			{
				item          =   item1 != -1 ? item1 : item2;
				SelApp(hDlg, item);
			}

			break;
		}
	}

	return item;
}

// ----------------------------------------------------------------------------
void SelApp(HWND hDlg, int item)
{
	SelItem(GetDlgItem(hDlg, IDC_APPS), item);
}

// ----------------------------------------------------------------------------
void SelItem(HWND hLV, int item)
{
	int n = ListView_GetItemCount(hLV);

	if( n > 0 && item < n )
	{
		UINT state = LVIS_FOCUSED | LVIS_SELECTED;

		ListView_SetItemState (hLV, -1,    0,     state);
		ListView_SetItemState (hLV,  item, state, state);
		ListView_EnsureVisible(hLV,  item, FALSE);
	}
}

// ----------------------------------------------------------------------------
void SelPFS(HWND hDlg, int item)
{
	SelItem(GetDlgItem(hDlg, IDC_CONTENTS), item);
}

// ----------------------------------------------------------------------------
void SelReg(HWND hDlg, int item)
{
	SelItem(GetDlgItem(hDlg, IDC_REGISTRY), item);
}

// ----------------------------------------------------------------------------
void SetAppsList(HWND hDlg, LPCTSTR path, LPCTSTR name)
{
	HWND       hApps = GetDlgItem(hDlg, IDC_APPS);
	HIMAGELIST hIL   = ListView_GetImageList(hApps, LVSIL_SMALL);

	gRuntime.launchs.clear();

	ImageList_RemoveAll(hIL);
	ListView_DeleteAllItems(hApps);
	SetCurrentDirectory(gRuntime.dir.c_str());

	if( path ) // caller wants to "open" the "path" package folder
	{
		bool     newPkg  = path[0] == _T('\0');
		tstring  wndname = newPkg  ?  _T("Untitled") : string::split(path, false, false, true, true);

		gRuntime.pkgpath = path;
		gRuntime.pkgname = newPkg  ?  (name ? name : _T("")) : wndname;
		tstring  wfscurr = gRuntime.wrkpath + _T("\\JPE");

		SetWFSCurr(wfscurr);
		SetTitle(hDlg, gRuntime.pkgchgd, gRuntime.jpechgd);

		if( !newPkg )
		{
			tstring cfg      = tstring(path) + _T("\\JPE\\JauntePE_jauntePE.ini");
			gRuntime.pkgtype = GetPrivateProfileInt(_T("Package"), _T("Type"), -1, cfg.c_str()); 
			gRuntime.pkgdata = GetPrivateProfileInt(_T("Package"), _T("Data"), -1, cfg.c_str()); 
		}
	}

	tstring lcur   = gRuntime.dir + _T("\\Toolbox\\JPEPortable.exe");
	version ver(lcur);
	tstring cbld   = string::totstr(ver.GetSpecialBuild());

	if( gRuntime.pkgpath.size() )
		AddAppsList(hDlg, gRuntime.pkgpath, 0, cbld);

	tstring boxDir = gRuntime.dir + _T("\\Toolbox");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);

//	AddAppsList(hDlg, qwkDir, 1);
	AddAppsList(hDlg, qwkDir, 0, cbld);

	if( ListView_GetItemCount(hApps) == 0 )
	{
		// NOTE: do something here to get the group label shown plus
		//       to indicate to the user that no launchers were found
	}
}

// ----------------------------------------------------------------------------
void SetCfgsList(HWND hDlg, int tab, bool szonly)
{
	tstring lvtext;
	tstring lvtab   =  _T("  ");
	tstring notcurr =   main::LoadText(_T("< not current >"));
	tstring notgivn =   main::LoadText(_T("< not given >"));
	tstring unknown =   main::LoadText(_T("< unknown >"));
	LVITEM  lvi     = { LVIF_TEXT | LVIF_PARAM, -1, 0 };
	HWND    hApps   =   GetDlgItem(hDlg, IDC_APPS);
	HWND    hTabs   =   GetDlgItem(hDlg, IDC_TABS);
	HWND    hCfgs   =   GetDlgItem(hDlg, IDC_SETTINGS);
	HWND    hData   =   GetDlgItem(hDlg, IDC_CONTENTS);
	HWND    hRegr   =   GetDlgItem(hDlg, IDC_REGISTRY);
	int     curtab  =   TabCtrl_GetCurSel(hTabs);
	if(     curtab !=   tab && tab != -1 ) return;
	if(     tab    ==  -1 )    tab  =  curtab;

	if( tab == TABPACKAGE &&  szonly )
	{
		tstring    pkgsize =   string::tosize(gRuntime.pkgsz64);
		lvtext             =   lvtab + main::LoadText(_T("Size:"));
		LVFINDINFO fi      = { LVFI_STRING, lvtext.c_str(), };
		int        item    =   ListView_FindItem(hCfgs, -1, &fi);

		if( item != -1 )
			ListView_SetItemText(hCfgs, item, 1, (LPTSTR)pkgsize.c_str());

		return;
	}

	tchar curText[1024] =  _T("");
	HWND  hWnds[]       = { hCfgs, hCfgs, hData, hRegr };
	HWND  curList       =   hWnds[tab];
	int   curItem       =   ListView_GetNextItem(curList, -1, LVNI_SELECTED);

	SendMessage            (curList, WM_SETREDRAW, FALSE, 0);
	ListView_GetItemText   (curList, curItem, 0, curText, SIZEOF(curText));
	ListView_DeleteAllItems(curList);

	if( tab <  TABCONTENTS )
	{
		RECT                               cr;
		GetClientRect          (hCfgs,    &cr);
		ListView_SetColumnWidth(hCfgs, 0,  80);
		ListView_SetColumnWidth(hCfgs, 1,  cr.right-80);
	}

	if( tab == TABPACKAGE )
	{
		tchar   txtbuff[1024];
		int     curcfg  = -1;
		bool    curdll  =  false;
		int     rtptype =  gRuntime.pkgtype;
		int     rtpdata =  gRuntime.pkgdata;
		tstring applvl0 =  main::LoadText(_T("Most changes are stored portably.")) + _T(" ");
		tstring applvl1 =  main::LoadText(_T("No changes are stored portably.")) + _T(" ");
		tstring applvl2 =  main::LoadText(_T("App Data, Program Files, and Windows changes are stored portably.")) + _T(" ");
		tstring applvl3 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring applvl5 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring applvl6 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring applvl7 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring appiso0 =  main::LoadText(_T("All system folder's contents are visible."));
		tstring appiso1 =  main::LoadText(_T("The Program Files system folder's contents are not visible."));
		tstring usrlvl0 =  main::LoadText(_T("Most changes are stored portably.")) + _T(" ");
		tstring usrlvl1 =  main::LoadText(_T("No changes are stored portably.")) + _T(" ");
		tstring usrlvl2 =  main::LoadText(_T("Documents changes are stored portably.")) + _T(" ");
		tstring usrlvl3 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usrlvl5 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usrlvl6 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usrlvl7 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usriso0 =  main::LoadText(_T("All system folder's contents are visible."));
		tstring usriso1 =  main::LoadText(_T("The Documents system folder's contents are not visible."));
		tstring pkgdir  =  string::split(gRuntime.pkgpath, true, true);
		tstring jpepath =  gRuntime.wrkpath + _T("\\JPE");
		tstring cfgpath =  gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
		LPTSTR  pkgname = (LPTSTR)(gRuntime.pkgname.size() ? gRuntime.pkgname.c_str() : notgivn.c_str());
		LPTSTR  pkgpath = (LPTSTR)(gRuntime.pkgpath.size() ? pkgdir.c_str() : notgivn.c_str());
		tstring pkgtype =  unknown;
		tstring pkgdata =  unknown;
		tstring pkgsize =  string::tosize(gRuntime.pkgsz64);
		tstring applevl =  unknown;
		tstring appisol =  unknown;
		tstring usrlevl =  unknown;
		tstring usrisol =  unknown;
		tstring isoreg  =  unknown;
		tstring isowfs  =  unknown;
		tstring isoprc  =  unknown;
		tstring prttype =  unknown;
		tstring prtpver =  unknown;
		tstring prtsbld =  unknown;

		switch( rtptype )
		{
		case -1: pkgtype = _T("Default");                               break;
		case  0: pkgtype = _T("None");                                  break;
		case  1: pkgtype = _T("Basic");                                 break;
		case  2: pkgtype = _T("Basic Plus");                            break;
		case  3: pkgtype = _T("Restricted");                            break;
		case  4: pkgtype = _T("Sandbox");                               break;
		case  5: pkgtype = _T("User Profile");       rtpdata = rtptype; break;
		case  6: pkgtype = _T("All Users Profiles"); rtpdata = rtptype; break;
		case  7: pkgtype = _T("C Drive");            rtpdata = rtptype; break;
		}

		switch( rtpdata )
		{
		case -1: pkgdata = _T("Default");            break;
		case  0: pkgdata = _T("None");               break;
		case  1: pkgdata = _T("Basic");              break;
		case  2: pkgdata = _T("Basic Plus");         break;
		case  3: pkgdata = _T("Restricted");         break;
		case  4: pkgdata = _T("Sandbox");            break;
		case  5: pkgdata = _T("User Profile");       break;
		case  6: pkgdata = _T("All Users Profiles"); break;
		case  7: pkgdata = _T("C Drive");            break;
		}

		pkgtype = main::LoadText(pkgtype);
		pkgdata = main::LoadText(pkgdata);
		curcfg  = GetPrivateProfileInt(_T("Package"), _T("Vers"), -1, cfgpath.c_str());

		if( curcfg  == -1 )
		{
			pkgtype  =  unknown;
			pkgdata  =  unknown;
		}
		else
		if( curcfg  !=  CURPACKAGVERS )
		{
			pkgtype += _T(" ") + notcurr;
			pkgdata += _T(" ") + notcurr;
		}

		if( curcfg  >   0 )
		{
			switch( rtptype )
			{
			case -1: applevl = applvl0; appisol = appiso0; break;
			case  0: applevl = applvl1; appisol = appiso0; break;
			case  1: applevl = applvl2; appisol = appiso0; break;
			case  2: applevl = applvl2; appisol = appiso1; break;
			case  3: applevl = applvl3; appisol = appiso0; break;
			case  4: applevl = applvl3; appisol = appiso1; break;
			case  5: applevl = applvl5; appisol = appiso0; break;
			case  6: applevl = applvl6; appisol = appiso0; break;
			case  7: applevl = applvl7; appisol = appiso0; break;
			}

			switch( rtpdata )
			{
			case -1: usrlevl = usrlvl0; usrisol = usriso0; break;
			case  0: usrlevl = usrlvl1; usrisol = usriso0; break;
			case  1: usrlevl = usrlvl2; usrisol = usriso0; break;
			case  2: usrlevl = usrlvl2; usrisol = usriso1; break;
			case  3: usrlevl = usrlvl3; usrisol = usriso0; break;
			case  4: usrlevl = usrlvl3; usrisol = usriso1; break;
			case  5: usrlevl = usrlvl5; usrisol = usriso0; break;
			case  6: usrlevl = usrlvl6; usrisol = usriso0; break;
			case  7: usrlevl = usrlvl7; usrisol = usriso0; break;
			}
		}

		switch( GetPrivateProfileInt(_T("Registry"), _T("Use"), -1, cfgpath.c_str()) )
		{
		case 0: isoreg = _T("Not stored portably"); break;
		case 1: isoreg = _T("Stored portably");     break;
		}

		isoreg = main::LoadText(isoreg);

		if( GetPrivateProfileSection(_T("RegistryExclude"), txtbuff, SIZEOF(txtbuff), cfgpath.c_str()) ||
			GetPrivateProfileSection(_T("RegistryInclude"), txtbuff, SIZEOF(txtbuff), cfgpath.c_str()) ||
			GetPrivateProfileSection(_T("RegistryIgnore"),  txtbuff, SIZEOF(txtbuff), cfgpath.c_str()) )
			isoreg += _T(" (") + main::LoadText(_T("with exceptions")) + _T(")");

		switch( GetPrivateProfileInt(_T("Filesystem"), _T("Use"), -1, cfgpath.c_str()) )
		{
		case 0: isowfs = _T("Not stored portably"); break;
		case 1: isowfs = _T("Stored portably");     break;
		}

		isowfs = main::LoadText(isowfs);

		if( GetPrivateProfileSection(_T("FilesystemExclude"), txtbuff, SIZEOF(txtbuff), cfgpath.c_str()) ||
			GetPrivateProfileSection(_T("FilesystemInclude"), txtbuff, SIZEOF(txtbuff), cfgpath.c_str()) ||
			GetPrivateProfileSection(_T("FilesystemIgnore"),  txtbuff, SIZEOF(txtbuff), cfgpath.c_str()) )
			isowfs += _T(" (") + main::LoadText(_T("with exceptions")) + _T(")");

		switch( GetPrivateProfileInt(_T("Redirection"), _T("RedirMisc"), -1, cfgpath.c_str()) )
		{
		case 0: isoprc = _T("Not run portably"); break;
		case 1: isoprc = _T("Run portably");     break;
		}

		isoprc = main::LoadText(isoprc);

		if( GetPrivateProfileSection(_T("ChildExclude"), txtbuff, SIZEOF(txtbuff), cfgpath.c_str()) ||
			GetPrivateProfileSection(_T("ChildInclude"), txtbuff, SIZEOF(txtbuff), cfgpath.c_str()) )
			isoprc += _T(" (") + main::LoadText(_T("with exceptions")) + _T(")");

		{
			tstring     dllpath = gRuntime.wrkpath + _T("\\JPE\\jauntePE.dll");
			version ver(dllpath);

			wstring dlldesc = ver.GetFileDescription();
//			wstring dllpver = ver.GetProductVersion();
			wstring dllpver = ver.GetFileVersion();
			wstring dllsbld = ver.GetSpecialBuild();
#ifdef _UNICODE
			prttype         = dlldesc;
			prtpver         = dllpver;
			prtsbld         = dllsbld;
#else
			prttype         = string::totstr(dlldesc);
			prtpver         = string::totstr(dllpver);
			prtsbld         = string::totstr(dllsbld);
#endif
			{
				tstring     curpath = gRuntime.dir + _T("\\Runtime\\jauntePE\\min\\jauntePE.dll");
				version ver(curpath);
				wstring cursbld     = ver.GetSpecialBuild();
				curdll              = dllsbld == cursbld;
			}
		}

		if( prttype.find(_T("(def)")) != tstring::npos )
			prttype = _T("Default");
		else
		if( prttype.find(_T("(log)")) != tstring::npos )
			prttype = _T("Debug logging");
		else
		if( prttype.find(_T("(lrg)")) != tstring::npos )
			prttype = _T("Large");
		else
		if( prttype.find(_T("(min)")) != tstring::npos )
			prttype = _T("Minimum");
		else
			prttype =  unknown;

		prttype     = main::LoadText(prttype);

/*		lvi.iItem++;
		lvtext      =  main::LoadText(_T("General"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  LVFF_FANCY_HEADER | LVFF_FANCY_BOLD;
		ListView_InsertItem (hCfgs, &lvi);*/
		SetCfgsListLine(hCfgs, lvi, _T("General"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Type:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  curcfg == CURPACKAGVERS ? 0 : LVFF_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)pkgtype.c_str());*/
//		SetCfgsListLine(hCfgs, lvi, _T("Type:"), pkgtype.c_str(), curcfg == CURPACKAGVERS ? 0 : LVFF_FANCY_ERROR, true);
		lvi.lParam  =  curcfg == CURPACKAGVERS ? 0 : LVFF_FANCY_ERROR;
		SetCfgsListLine(hCfgs, lvi, _T("Type:"), pkgtype.c_str(), lvi.lParam, true, true);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Data:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  curcfg == CURPACKAGVERS ? 0 : LVFF_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)pkgdata.c_str());*/
//		SetCfgsListLine(hCfgs, lvi, _T("Data:"), pkgdata.c_str(), curcfg == CURPACKAGVERS ? 0 : LVFF_FANCY_ERROR, true);
		lvi.lParam  =  curcfg == CURPACKAGVERS ? 0 : LVFF_FANCY_ERROR;
		SetCfgsListLine(hCfgs, lvi, _T("Data:"), pkgdata.c_str(), lvi.lParam, true, true);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Name:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, pkgname);*/
		SetCfgsListLine(hCfgs, lvi, _T("Name:"), pkgname, 0, true, true);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Location:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, pkgpath);*/
		SetCfgsListLine(hCfgs, lvi, _T("Location:"), pkgpath, 0, true, true);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Size:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)pkgsize.c_str());*/
		SetCfgsListLine(hCfgs, lvi, _T("Size:"), pkgsize.c_str(), 0, true, true);

/*		lvi.iItem++;
		lvi.pszText = _T("");
		ListView_InsertItem (hCfgs, &lvi);*/
		SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

/*		lvi.iItem++;
		lvtext      =  main::LoadText(_T("Isolation"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  LVFF_FANCY_HEADER | LVFF_FANCY_BOLD;
		ListView_InsertItem (hCfgs, &lvi);*/
		SetCfgsListLine(hCfgs, lvi, _T("Isolation"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Application:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
//		lvi.lParam  =  applevl != unknown ? 0 : LVFF_FANCY_ERROR;
		lvi.lParam  =  curcfg == CURPACKAGVERS && applevl != unknown ? 0 : LVFF_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)applevl.c_str());*/
		lvi.lParam  =  curcfg == CURPACKAGVERS && applevl != unknown ? 0 : LVFF_FANCY_ERROR;
		SetCfgsListLine(hCfgs, lvi, _T("Application:"), applevl.c_str(), lvi.lParam, true, true);

		if( applevl != unknown || appisol != unknown )
		{
/*		lvi.iItem++;
		lvi.pszText = _T("");
		lvi.lParam  =  appisol != unknown ? 0 : LVFF_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)appisol.c_str());*/
		lvi.lParam  =  appisol != unknown ? 0 : LVFF_FANCY_ERROR;
		SetCfgsListLine(hCfgs, lvi, _T(""), appisol.c_str(), lvi.lParam, false, false);
		}

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("User Data:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
//		lvi.lParam  =  usrlevl != unknown ? 0 : LVFF_FANCY_ERROR;
		lvi.lParam  =  curcfg == CURPACKAGVERS && usrlevl != unknown ? 0 : LVFF_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)usrlevl.c_str());*/
		lvi.lParam  =  curcfg == CURPACKAGVERS && usrlevl != unknown ? 0 : LVFF_FANCY_ERROR;
		SetCfgsListLine(hCfgs, lvi, _T("User Data:"), usrlevl.c_str(), lvi.lParam, true, true);

		if( usrlevl != unknown || usrisol != unknown )
		{
/*		lvi.iItem++;
		lvi.pszText = _T("");
		lvi.lParam  =  usrisol != unknown ? 0 : LVFF_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)usrisol.c_str());*/
		lvi.lParam  =  usrisol != unknown ? 0 : LVFF_FANCY_ERROR;
		SetCfgsListLine(hCfgs, lvi, _T(""), usrisol.c_str(), lvi.lParam, false, false);
		}

/*		lvi.iItem++;
		lvi.pszText = _T("");
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);*/
		SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

/*		lvi.iItem++;
		lvtext      =  main::LoadText(_T("Portability"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_EDIT;
		ListView_InsertItem (hCfgs, &lvi);*/
		SetCfgsListLine(hCfgs, lvi, _T("Portability"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_EDIT, false, false);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Registry:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)isoreg.c_str());*/
		SetCfgsListLine(hCfgs, lvi, _T("Registry:"), isoreg.c_str(), 0, true, true);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("File system:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)isowfs.c_str());*/
		SetCfgsListLine(hCfgs, lvi, _T("File system:"), isowfs.c_str(), 0, true, true);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Child apps:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)isoprc.c_str());*/
		SetCfgsListLine(hCfgs, lvi, _T("Child apps:"), isoprc.c_str(), 0, true, true);

/*		lvi.iItem++;
		lvi.pszText = _T("");
		ListView_InsertItem (hCfgs, &lvi);*/
		SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

/*		lvi.iItem++;
		lvtext      =  curdll ? _T("Runtime") : tstring(_T("Runtime")) + _T(" ") + notcurr;
		lvtext      =  main::LoadText(lvtext);
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  curdll ? LVFF_FANCY_HEADER | LVFF_FANCY_BOLD : LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);*/
		lvtext      =  main::LoadText(_T("Runtime"));
		lvtext     +=  curdll ? _T("") : _T(" ")  + notcurr;
		lvi.lParam  =  curdll ? LVFF_FANCY_HEADER | LVFF_FANCY_BOLD : LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_ERROR;
		SetCfgsListLine(hCfgs, lvi, lvtext.c_str(), NULL, lvi.lParam, false, false);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Type:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)prttype.c_str());*/
		SetCfgsListLine(hCfgs, lvi, _T("Type:"), prttype.c_str(), 0, true, true);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Version:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)prtpver.c_str());*/
		SetCfgsListLine(hCfgs, lvi, _T("Version:"), prtpver.c_str(), 0, true, true);

/*		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Build date:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  curdll ? 0 : LVFF_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)prtsbld.c_str());*/
		SetCfgsListLine(hCfgs, lvi, _T("Build date:"), prtsbld.c_str(), 0, true, true);
	}
	else
	if( tab == TABLAUNCHER )
	{
		int item  =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
		if( item == -1 )
		{
			lvi.iItem++;
			lvi.pszText = _T("");
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			lvi.iItem++;
			ListView_InsertItem (hCfgs, &lvi);
			lvtext      =  main::LoadText(_T("< no application launcher selected >"));
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lvtext.c_str());
		}
		else
		{
			vervals vi;
			tstring apth;
			int     type = -1;
			int     vers = -1;
			tchar   name[64], path[MAX_PATH] = _T("");

			LVITEM  lvip = { LVIF_TEXT | LVIF_PARAM, item, 0, 0, 0, name, SIZEOF(name) };
			ListView_GetItem(hApps, &lvip);

			int     curcfg  = -1;
			bool    curlex  =  false;
			bool    appfnd  =  false;
			tstring lexpver =  unknown;
			tstring lexsbld =  unknown;
			tstring ltype   =  unknown;
			tstring lprio   =  unknown;
			tstring lwtyp   =  unknown;
			tstring lpth    =  gRuntime.launchs[lvip.lParam];
			tstring ldir    =  string::split(lpth, true,  true,  false, false);
			tstring lexe    =  string::split(lpth, false, false, true,  true);
			bool    temp    =  ldir == gRuntime.wrkpath + _T("\\");
			tstring lloc    =  temp ?  _T("Work folder") : _T("Package folder");

			pkgLauncher          lset;
			GetLauncherCfg(lpth, lset);

			type =  lset.ltype;
			vers =  lset.vers;
			apth =  lset.apath;

			_tcscpy(name, lset.name.c_str());

			tstring fpth    =  main::Detokenize(apth);
			fpth            =  path::RelPathToAbs(gRuntime.wrkpath, fpth);
			appfnd          =  path::Exists(fpth);

			if( appfnd )
				version::GetAllInfo(fpth, vi);

			switch( type )
			{
			case 0: ltype = main::LoadText(_T("Installer"));          break;
			case 1: ltype = main::LoadText(_T("In-package App"));     break;
			case 2: ltype = main::LoadText(_T("Out-of-package App")); break;
			}

			curcfg = vers;

			if( curcfg == -1 )
				ltype   =  unknown;
			else
			if( curcfg !=  CURLAUNCHVERS )
				ltype  += _T(" ") + notcurr;

			switch( lset.priority )
			{
			case 0: lprio = main::LoadText(_T("Normal"));   break;
			case 1: lprio = main::LoadText(_T("Idle"));     break;
			case 2: lprio = main::LoadText(_T("High"));     break;
			case 3: lprio = main::LoadText(_T("Realtime")); break;
			}

			switch( lset.wtype )
			{
			case 0: lwtyp = main::LoadText(_T("Normal"));    break;
			case 1: lwtyp = main::LoadText(_T("Hidden"));    break;
			case 2: lwtyp = main::LoadText(_T("Minimized")); break;
			case 3: lwtyp = main::LoadText(_T("Maximized")); break;
			}

			{
				version ver(lpth);

//				wstring exepver = ver.GetProductVersion();
				wstring exepver = ver.GetFileVersion();
				wstring exesbld = ver.GetSpecialBuild();
#ifdef _UNICODE
				lexpver         = exepver;
				lexsbld         = exesbld;
#else
				lexpver         = string::totstr(exepver);
				lexsbld         = string::totstr(exesbld);
#endif
				{
					tstring     curpath = gRuntime.dir + _T("\\Toolbox\\JPEPortable.exe");
					version ver(curpath);
					wstring cursbld     = ver.GetSpecialBuild();
					curlex              = exesbld == cursbld;
				}
			}

			tstring adir = string::split(apth, true,  true,  false, false);
			tstring aexe = string::split(apth, false, false, true,  true);

/*			lvi.iItem++;
			lvtext      =  curcfg == CURLAUNCHVERS && curlex ? _T("Launcher") : tstring(_T("Launcher")) + _T(" ") + notcurr;
			lvtext      =  main::LoadText(lvtext);
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  curlex ? LVFF_FANCY_HEADER | LVFF_FANCY_BOLD : LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_ERROR;
			ListView_InsertItem (hCfgs, &lvi);*/
			lvtext      =  main::LoadText(_T("Launcher"));
			lvtext     +=  curcfg == CURLAUNCHVERS && curlex ? _T("") : _T(" ") + notcurr;
			lvi.lParam  =  curlex ? LVFF_FANCY_HEADER | LVFF_FANCY_BOLD : LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_ERROR;
			SetCfgsListLine(hCfgs, lvi, lvtext.c_str(), NULL, lvi.lParam, false, false);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Name:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)name);*/
			SetCfgsListLine(hCfgs, lvi, _T("Name:"), name, 0, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Executable:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lexe.c_str());*/
			SetCfgsListLine(hCfgs, lvi, _T("Executable:"), lexe.c_str(), 0, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Location:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lloc.c_str());*/
			SetCfgsListLine(hCfgs, lvi, _T("Location:"), lloc.c_str(), 0, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Type:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  curcfg == CURLAUNCHVERS ? 0 : LVFF_FANCY_ERROR;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)ltype.c_str());*/
			lvi.lParam  =  curcfg == CURLAUNCHVERS ? 0 : LVFF_FANCY_ERROR;
			SetCfgsListLine(hCfgs, lvi, _T("Type:"), ltype.c_str(), lvi.lParam, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Version:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lexpver.c_str());*/
			SetCfgsListLine(hCfgs, lvi, _T("Version:"), lexpver.c_str(), 0, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Build date:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  curlex ? 0 : LVFF_FANCY_ERROR;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lexsbld.c_str());*/
			lvi.lParam  =  curlex ? 0 : LVFF_FANCY_ERROR;
			SetCfgsListLine(hCfgs, lvi, _T("Build date:"), lexsbld.c_str(), lvi.lParam, true, true);

/*			lvi.iItem++;
			lvi.pszText = _T("");
			ListView_InsertItem (hCfgs, &lvi);*/
			SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

/*			lvi.iItem++;
			lvtext      =  main::LoadText(_T("Application"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  LVFF_FANCY_HEADER | LVFF_FANCY_BOLD;
			ListView_InsertItem (hCfgs, &lvi);*/
			SetCfgsListLine(hCfgs, lvi, _T("Application"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Executable:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  appfnd ? 0 : LVFF_FANCY_ERROR;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)aexe.c_str());*/
			lvi.lParam  =  appfnd ? 0 : LVFF_FANCY_ERROR;
			SetCfgsListLine(hCfgs, lvi, _T("Executable:"), aexe.c_str(), lvi.lParam, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Location:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)adir.c_str());*/
			SetCfgsListLine(hCfgs, lvi, _T("Location:"), adir.c_str(), 0, true, true);

/*			lvi.iItem++;
			lvi.pszText = _T("");
			ListView_InsertItem (hCfgs, &lvi);*/
			SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

/*			lvi.iItem++;
			lvtext      =  main::LoadText(_T("Application Launch Settings"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_EDIT;
			ListView_InsertItem (hCfgs, &lvi);*/
			SetCfgsListLine(hCfgs, lvi, _T("Application Launch Settings"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_EDIT, false, false);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Run priority:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lprio.c_str());*/
			SetCfgsListLine(hCfgs, lvi, _T("Run priority:"), lprio.c_str(), 0, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Run window:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lwtyp.c_str());*/
			SetCfgsListLine(hCfgs, lvi, _T("Run window:"), lwtyp.c_str(), 0, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Run params:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lset.parms.c_str());*/
			SetCfgsListLine(hCfgs, lvi, _T("Run params:"), lset.parms.c_str(), 0, true, true);

/*			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("PATH paths:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lset.paths.c_str());*/
			SetCfgsListLine(hCfgs, lvi, _T("PATH paths:"), lset.paths.c_str(), 0, true, true);

/*			lvi.iItem++;
			lvi.pszText = _T("");
			ListView_InsertItem (hCfgs, &lvi);*/
			SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

/*			lvi.iItem++;
			lvtext      =  main::LoadText(_T("Application Version Information"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  LVFF_FANCY_HEADER | LVFF_FANCY_BOLD;
			ListView_InsertItem (hCfgs, &lvi);*/
			SetCfgsListLine(hCfgs, lvi, _T("Application Version Information"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);

			for( vervalIt it = vi.begin(); it != vi.end(); ++it )
			{
				if( it->second.size() )
				{
					lvi.iItem++;
#ifdef _UNICODE
					lvtext      =  lvtab + main::LoadText(it->first + _T(":"));
#else
					tstring it1 =  string::WCharToChar(it->first);
					lvtext      =  lvtab + main::LoadText(it1 + _T(":"));
#endif
					lvi.pszText = (LPTSTR)lvtext.c_str();
					lvi.lParam  =  0;
					ListView_InsertItem (hCfgs, &lvi);

#ifdef _UNICODE
					lvtext      =  string::strip(it->second);
					ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lvtext.c_str());
#else
					tstring it2 =  string::WCharToChar(it->second);
					lvtext      =  string::strip(it2);
					ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lvtext.c_str());
#endif
				}
			}
		}
	}
	else
	if( tab == TABCONTENTS )
	{
		SHFILEINFO sfi;
		tstrings   paths;
		int        ovi,    sfn;
		tstring    path,   sfp;
		bool       dir,    merged, included;
		tstring    curr  = ContentsDirGet();
		HIMAGELIST hILDA = ListView_GetImageList(hData, LVSIL_NORMAL);
		bool       root  = curr == (gRuntime.wrkpath + _T("\\JPE"));

		lvi.mask   = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM | LVIF_STATE;
		lvi.iImage = NUMOVLAYS - 1;

		if( !root )
			paths.push_back(GOBACKLABEL);

		main::FindFiles(curr.c_str(), _T("*.*"), paths);

		ImageList_SetImageCount(hILDA, NUMOVLAYS+paths.size());

		for( tstringIt it = paths.begin(); it != paths.end(); ++it )
		{
			path = *it;
			sfi.hIcon =  0;
			sfn       = -1;

			if( path == GOBACKLABEL )
			{
				SHGetFileInfo(gRuntime.wrkpath.c_str(), 0, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_ADDOVERLAYS);
				lvi.state = INDEXTOOVERLAYMASK(1);
			}
			else
			{
				dir = path::IsDir(path);
				if( root && !dir ) continue;

				if( string::split(path, false, false, false, true) == _T(".lnk") )
				{
					tstring exep, wdir, icop, jpep;
					tchar   exef[1024] = _T("");
					int     icon       = -1;

					shell::GetLinkInfo(path, &exep, &wdir, NULL, NULL, &icop, &icon);

					if( !icop.size() && exep.size() && wdir.size() )
					{
						int sfne  =  shell::GetSpecialFolder(exep, exep);
						if( sfne != -1 )
						{
							jpep  =  main::GetJPESpecialFolder(sfne);
							exep  =  gRuntime.wrkpath + _T("\\JPE\\") + jpep + exep;
						}

						int sfnd  =  shell::GetSpecialFolder(wdir, wdir);
						if( sfnd != -1 )
						{
							jpep  =  main::GetJPESpecialFolder(sfnd);
							wdir  =  gRuntime.wrkpath + _T("\\JPE\\") + jpep + wdir;
						}

						if( path::IsApp(exep) && path::IsDir(wdir) )
						{
							FindExecutable(exep.c_str(), wdir.c_str(), exef);
							icop  =  exef;
							icon  =  0;
						}
					}

					if( icop.size() && icon != -1 )
					{
						icop = main::GetJPESpecialFolderSystSubf(icop);

						if( path::Exists(icop) )
						{
							sfi.hIcon = ExtractIcon(gRuntime.hModule, icop.c_str(), icon);
						}
						else
						{
							SHGetFileInfo(path.c_str(), 0, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_ADDOVERLAYS);
						}
					}
					else
					{
						SHGetFileInfo(path.c_str(), 0, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_ADDOVERLAYS);
					}
				}
				else
				{
					SHGetFileInfo(path.c_str(), 0, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_ADDOVERLAYS);
				}

				sfp       =  main::GetJPESpecialFolderSystSubf(path);
				merged    =  IsPathMerged(sfp);
				included  =  IsPathIncluded(sfp);
				ovi       =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);
				lvi.state =  INDEXTOOVERLAYMASK(ovi);

				if( dir  && (sfn = main::GetJPESpecialFolder(path, true)) != -1 )
				{
					path  =  shell::GetSpecialFolder(sfn);
					path  =  path.size() ? main::LoadText(path) : *it;
				}
			}

			ImageList_ReplaceIcon(hILDA, lvi.iImage+1, sfi.hIcon);

			lvi.iItem++;
//			lvi.iImage    =  sfi.iIcon;
			lvi.iImage++;
			lvi.stateMask =  LVIS_OVERLAYMASK;
			lvtext        =  string::split(path, false, false, true, true);
			lvi.pszText   = (LPTSTR)lvtext.c_str();
			lvi.lParam    =  sfn;

			ListView_InsertItem(hData, &lvi);

			if( sfi.hIcon )
				DestroyIcon(sfi.hIcon);
		}
	}
	else
	if( tab == TABREGISTRY )
	{
		tstring jpereg = gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");

		if( path::Exists(jpereg) )
		{
			int       ovi;
			HKEY      hKey;
			tstring   hcursz;
			jpeRegKey reg;
			bool      merged, included;
			tstring   curr =  ContentsRegGet(hKey, hcursz);

			lvi.mask       =  LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM | LVIF_STATE;
			lvi.stateMask  =  LVIS_OVERLAYMASK;
			lvi.iItem      = -1;

			if( jpeRegKey::Init(jpereg.c_str()) )
			{
				if( !hKey && !curr.size() )
				{
					static HKEY    hKeys[] = {     HKEY_CLASSES_ROOT,       HKEY_CURRENT_CONFIG,       HKEY_CURRENT_USER,       HKEY_LOCAL_MACHINE,       HKEY_USERS   };
					static LPCTSTR keyps[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_CONFIG"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS") };
					static LPCTSTR names[] = { _T("Classes Root"),      _T("Current Config"),      _T("Current User"),      _T("Local Machine"),      _T("Users")      };

					for( int k = 0; k < SIZEOF(hKeys); k++ )
					{
						merged      =  IsKeyMerged(keyps[k]);
						included    =  IsKeyIncluded(keyps[k]);
						ovi         =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);

						lvi.iItem++;
						lvi.iImage  =  NUMOVLAYS;
						lvtext      =  main::LoadText(names[k]);
						lvi.pszText = (LPTSTR)lvtext.c_str();
						lvi.state   =  INDEXTOOVERLAYMASK(ovi);
						lvi.lParam  =  0; // mark as a key

						ListView_InsertItem (hRegr, &lvi);

						reg.Close();
					}
				}
				else
				{
					if( reg.Open(hKey, curr.c_str()) == ERROR_SUCCESS )
					{
						lvi.iItem++;
						lvi.iImage  = NUMOVLAYS;
						lvi.pszText = GOBACKLABEL;
						lvi.state   = INDEXTOOVERLAYMASK(1);
						lvi.lParam  = 0; // mark as a key

						ListView_InsertItem (hRegr, &lvi);

						tstring path;
						tchar   name[MAX_PATH];
						DWORD   sznm = SIZEOF(name), type;
						int     k    = 0, v = 0;

						while( reg.Enum(k++, name, sznm) == ERROR_SUCCESS )
						{
							if( name[0] )
							{
								path        =  hcursz + _T("\\") + curr + _T("\\") + name;
								merged      =  IsKeyMerged(path);
								included    =  IsKeyIncluded(path);
								ovi         =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);

								lvi.iItem++;
								lvi.iImage  =  NUMOVLAYS;
								lvi.pszText =  name;
								lvi.state   =  INDEXTOOVERLAYMASK(ovi);
								lvi.lParam  =  0; // mark as a key

								ListView_InsertItem (hRegr, &lvi);

								name[0]     = _T('\0');
							}
						}

						while( reg.EnumValue(v++, name, &sznm, NULL, &type, NULL, NULL) == ERROR_SUCCESS )
						{
							path        =  hcursz + _T("\\") + curr + _T("\\") + name;
							merged      =  IsKeyMerged(path);
							included    =  IsKeyIncluded(path);
							ovi         =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);

							lvi.iItem++;
							lvi.iImage  =  type + NUMOVLAYS + 1;
							lvi.pszText =  name;
							lvi.state   =  INDEXTOOVERLAYMASK(ovi);
							lvi.lParam  =  type + 1; // mark as a value

							if( !name[0] )
							{
								_tcscpy(name, main::LoadText(_T("<Default>")).c_str());
								lvi.lParam |= LVREG_DEFAULT;
							}

							ListView_InsertItem (hRegr, &lvi);

							name[0]     = _T('\0');
							sznm        =  SIZEOF(name);
						}

						reg.Close();
					}
				}
			}
		}
	}

	bool nstab1 = tab == TABLAUNCHER && ListView_GetNextItem(hApps, -1, LVNI_SELECTED) == -1;

	if( tab < TABCONTENTS && !nstab1 )
	{
		tchar text[1024];
		int   mw = 0, iw;
		int   ni = ListView_GetItemCount(curList);

		lvi.mask       = LVIF_TEXT | LVIF_PARAM;
		lvi.pszText    = text;
		lvi.cchTextMax = SIZEOF(text);

		for( lvi.iItem = 0; lvi.iItem < ni; lvi.iItem++ )
		{
			if( ListView_GetItem(hCfgs, &lvi) && *text )
			{
				if( (lvi.lParam  & LVFF_FANCY_HEADER) != LVFF_FANCY_HEADER )
				{
					if( mw < (iw = ListView_GetStringWidth(hCfgs, text)) )
						mw =  iw;
				}
			}
		}

		ListView_SetColumnWidth(hCfgs, 0, mw+8);
		ListView_SetColumnWidth(hCfgs, 1, LVSCW_AUTOSIZE);
	}
	else
	if( nstab1 )
	{
		tchar                             text[1024] = _T("");
		ListView_GetItemText(hCfgs, 1, 1, text, SIZEOF(text));

		if( *text )
		{
			RECT                  cr;
			GetClientRect(hCfgs, &cr);

			int sw =  ListView_GetStringWidth(hCfgs, text);
			int cw = (cr.right - sw)/2;

			ListView_SetColumnWidth(hCfgs, 0, cw);
			ListView_SetColumnWidth(hCfgs, 1, LVSCW_AUTOSIZE);
		}
	}

	if( curItem != -1 )
	{
		tchar                                      text[1024] = _T("");
		ListView_GetItemText (curList, curItem, 0, text, SIZEOF(text));

		if( *text && *curText && _tcscmp(text, curText) == 0 )
		{
			ListView_SetItemState(curList, curItem, LVNI_SELECTED, LVNI_SELECTED);
		}
		else
		{
			LVFINDINFO fi   = { LVFI_STRING, curText };
			int        item =   ListView_FindItem(curList, -1, &fi);

			if( item != -1 )
				ListView_SetItemState(curList, item, LVNI_SELECTED, LVNI_SELECTED);
		}
	}

	SendMessage(curList, WM_SETREDRAW, TRUE, 0);
}

// ----------------------------------------------------------------------------
int SetCfgsListLine(HWND hCfgs, LVITEM& lvi, LPCTSTR col1, LPCTSTR col2, LPARAM lParam, bool tabbed, bool wrap1)
{
	tstring lvtext,  lvnext;
	tstring lvtab = _T("  ");

	lvi.iItem++;
	lvtext   = tabbed ? lvtab : _T("");
	lvtext  += main::LoadText(col1);

	int clen = ListView_GetColumnWidth(hCfgs, 0);
	int tlen = ListView_GetStringWidth(hCfgs, lvtext.c_str());

	while( wrap1 && tlen > clen )
	{
		size_t pos = lvtext.rfind(_T(" "));

		if( pos   != tstring::npos )
		{
			lvnext = lvtext.substr(pos) + lvnext;
			lvtext = lvtext.substr(0, pos);
			tlen   = ListView_GetStringWidth(hCfgs, lvtext.c_str());
		}
	}

	lvi.pszText = (LPTSTR)lvtext.c_str();
	lvi.lParam  =  lParam;

	int ret = ListView_InsertItem(hCfgs, &lvi);

	if( lvnext.size() )
	{
		lvi.iItem++;
		lvnext      =  lvtab + lvnext;
		lvi.pszText = (LPTSTR)lvnext.c_str();
		ret         =  ListView_InsertItem(hCfgs, &lvi);
	}

	if( ret != -1 && col2 )
		ListView_SetItemText(hCfgs, ret, 1, (LPTSTR)col2);

	return  ret;
}

// ----------------------------------------------------------------------------
void SetHelpText(HWND hDlg, int id)
{
//	tstring labl  = _T("");
	tstring text  = _T("");
	HWND    hTabs =  GetDlgItem(hDlg, IDC_TABS);
	HWND    hData =  GetDlgItem(hDlg, IDC_CONTENTS);
	HWND    hRegr =  GetDlgItem(hDlg, IDC_REGISTRY);
	bool    ispfs =  GetFocus() == hData && TabCtrl_GetCurSel(hTabs) == TABCONTENTS;
	bool    isreg =  GetFocus() == hRegr && TabCtrl_GetCurSel(hTabs) == TABREGISTRY;

	switch( id )
	{
	case ID_APP_EXIT:
//		labl = _T("Exit");
		text = _T("Closes ") JPEAPPNM _T(".");
		break;

	case IDC_APPS:
//		labl = _T("Apps List");
		text = _T("A list of the package's portable app launchers. ")
			   _T("Double-click on one to portably run its associated package app. ")
			   _T("Drag-n-drop onto one to open the dropped file using the app.");
		break;

	case IDC_ADD_FONT:
//		labl = _T("Install Fonts");
		text = _T("Prompts for a set of font files you want copied ")
			   _T("to the package's portable Fonts folder.");
		break;

	case IDC_ALLUSERS:
//		labl = _T("All Users Profiles");
		text = _T("Creates a new package using the All Users Profiles package type. ")
			   _T("This package type portably stores most of the file system ")
			   _T("changes made within all of the special folders, including ")
			   _T("the \"Documents and Settings\" or \"Users\" folder and all ")
			   _T("of its sub-folders.");
		break;

	case IDC_BASIC:
//		labl = _T("Basic");
		text = _T("Creates a new package using the Basic app and user data isolation levels, ")
			   _T("portably storing changes to the App Data, Documents, Program Files, System, ")
			   _T("and Windows folders.");
		break;

	case IDC_BASICPLUS:
//		labl = _T("Basic Plus");
		text = _T("Creates a new package using the Basic Plus app and user data isolation levels, ")
			   _T("portably storing changes to the App Data, Documents, Program Files, System, ")
			   _T("and Windows folders, ")
			   _T("and hiding the system's Documents and Program Files folder's contents.");
		break;

	case IDC_CDRIVE:
//		labl = _T("C Drive");
		text = _T("Creates a new package using the C Drive package type. ")
			   _T("This package type portably stores most of the file system ")
			   _T("changes made within all of the special folders, as well as ")
			   _T("any changes made outside of the special folders but on the C: drive.");
		break;

	case IDC_CONTENTS:
//		labl = _T("Package Contents");
		text = _T("A list of the package's portable file system contents. ")
			   _T("Left click the folder icons to navigate around. ")
			   _T("Drag-n-drop files and folders from an Explorer window ")
			   _T("to import into one of the package's folders. ")
			   _T("Right click for a context menu. ")
			   _T("You can't add new folders or import into the root folder.");
		break;

	case IDC_DEFAULT:
//		labl = _T("Default");
		text = _T("Creates a new package using the Default package type. ")
			   _T("This package type portably stores most of the file system ")
			   _T("changes made within all of the special folders, excluding ")
			   _T("the high level user profile folder.");
		break;

	case IDC_EDIT_ADD:
//		labl = _T("Add");
		text = _T("Opens a wizard that allows you to add apps, app launchers, ")
			   _T("data, and fonts to the package.");
		break;

	case ID_EDIT_ADDDOC:
//		labl = _T("Import Documents");
		text = _T("Opens a wizard that allows you to add documents to the package.");
		break;

	case ID_EDIT_ADDFONT:
//		labl = _T("Install Fonts");
		text = _T("Opens a wizard that allows you to add fonts to the package.");
		break;

	case ID_EDIT_COPY:
//		labl = _T("Copy");
		if( ispfs )
			text = _T("Copies the selected files and folders from the portable file system to the clipboard.");
		else
		if( isreg )
			text = _T("Copies the selected values and keys from the portable registry to the clipboard.");
		break;

	case ID_EDIT_CPY_LAUNCHER:
//		labl = _T("Copy Launcher");
		text = _T("Allows you to make a copy of the selected launcher.");
		break;

	case ID_EDIT_DEL_LAUNCHER:
//		labl = _T("Delete Launcher");
		text = _T("Allows you to mark the selected launcher for deletion from the package.");
		break;

	case ID_EDIT_DELETE:
//		labl = _T("Delete");
		if( ispfs )
			text = _T("Deletes the selected files and folders from the portable file system.");
		else
		if( isreg )
			text = _T("Deletes the selected values and keys from the portable registry.");
		break;

	case ID_EDIT_LAUNCH_PREFS:
//		labl = _T("Launcher Settings");
		text = _T("Allows you to make changes to the selected launcher's settings.");
		break;

	case ID_EDIT_MERGE:
//		labl = _T("Merged Contents");
		if( ispfs )
			text = _T("Toggles whether the selected file or folder's equivalent system object is usable and viewable. ")
				   _T("If merged, the selected file or folder's equivalent system object is usable and viewable. ")
				   _T("If not merged, the selected file or folder's equivalent system object is treated as if it doesn't exist, ")
				   _T("i.e., it is not usable and it is hidden from view.");
		else
		if( isreg )
			text = _T("Toggles whether the selected value or key's equivalent system object is usable and viewable. ")
				   _T("If merged, the selected value or key's equivalent system object is usable and viewable. ")
				   _T("If not merged, the selected value or key's equivalent system object is treated as if it doesn't exist, ")
				   _T("i.e., it is not usable and it is hidden from view.");
		break;

	case ID_EDIT_NEW_CDRV:
//		labl = _T("Add C Drive Folder");
		text = _T("Creates the CDrive folder in the portable file system.");
		break;

	case ID_EDIT_NEW_DTOP:
//		labl = _T("Add Desktop Folder");
		text = _T("Creates the User Desktop folder in the portable file system.");
		break;

	case ID_EDIT_NEW_DWORD:
//		labl = _T("DWORD (32 bit) Value");
		text = _T("Creates a \"New Value\" DWORD value in the current portable registry key, ")
			   _T("which you can then rename.");
		break;

	case ID_EDIT_NEW_ESTRING:
//		labl = _T("Expanded String Value");
		text = _T("Creates a \"New Value\" expanded string value in the current portable registry key, ")
			   _T("which you can then rename.");
		break;

	case ID_EDIT_NEW_FOLDER:
//		labl = _T("Add New Folder");
		text = _T("Creates a \"New Folder\" folder in the current portable file system folder, ")
			   _T("which you can then rename.");
		break;

	case ID_EDIT_NEW_FONTS:
//		labl = _T("Add Fonts Folder");
		text = _T("Creates the Windows Fonts folder in the portable file system.");
		break;

	case ID_EDIT_NEW_HKCC:
//		labl = _T("Add New HKCC");
		text = _T("Creates a high-level HKEY_CURRENT_CONFIG key in the root portable registry key.");
		break;

	case ID_EDIT_NEW_HKCR:
//		labl = _T("Add New HKCR");
		text = _T("Creates a high-level HKEY_CLASSES_ROOT key in the root portable registry key.");
		break;

	case ID_EDIT_NEW_HKCU:
//		labl = _T("Add New HKCU");
		text = _T("Creates a high-level HKEY_CURRENT_USER key in the root portable registry key.");
		break;

	case ID_EDIT_NEW_HKLM:
//		labl = _T("Add New HKLM");
		text = _T("Creates a high-level HKEY_LOCAL_MACHINE key in the root portable registry key.");
		break;

	case ID_EDIT_NEW_HKU:
//		labl = _T("Add New HKU");
		text = _T("Creates a high-level HKEY_USERS key in the root portable registry key.");
		break;

	case ID_EDIT_NEW_KEY:
//		labl = _T("Add New Key");
		text = _T("Creates a \"New Key\" key in the current portable registry key, ")
			   _T("which you can then rename.");
		break;

	case ID_EDIT_NEW_MSTRING:
//		labl = _T("Multi-Strings Value");
		text = _T("Creates a \"New Value\" multiple-strings value in the current portable registry key, ")
			   _T("which you can then rename.");
		break;

	case ID_EDIT_NEW_MYDOCS:
//		labl = _T("Add Documents Folder");
		text = _T("Creates the User Documents folder in the portable file system.");
		break;

	case ID_EDIT_NEW_PRGFILES:
//		labl = _T("Add Program Files Folder");
		text = _T("Creates the Program Files folder in the portable file system.");
		break;

	case ID_EDIT_NEW_STRING:
//		labl = _T("String Value");
		text = _T("Creates a \"New Value\" string value in the current portable registry key, ")
			   _T("which you can then rename.");
		break;

	case ID_EDIT_NEW_SYST:
//		labl = _T("Add System Folder");
		text = _T("Creates the Windows System folder in the portable file system.");
		break;

	case ID_EDIT_NEW_WIND:
//		labl = _T("Add Windows Folder");
		text = _T("Creates the Windows folder in the portable file system.");
		break;

	case ID_EDIT_PASTE:
//		labl = _T("Paste");
		if( ispfs )
			text = _T("Copies any clipboard files and folders to the current portable file system folder.");
		else
		if( isreg )
			text = _T("Copies any clipboard values and keys to the current portable registry key.");
		break;

	case ID_EDIT_PKG_PREFS:
//		labl = _T("Package Settings");
		text = _T("Allows you to make changes to the package's settings.");
		break;

	case ID_EDIT_REDIRECT:
//		labl = _T("Portably Stored");
		if( ispfs )
			text = _T("Toggles whether the selected file or folder is portably stored. ")
				   _T("If portably stored, changes made to or in the selected file or folder ")
				   _T("will be stored here. If not portably stored, changes made to or in the ")
				   _T("selected file or folder will be stored in its normal file system location.");
		else
		if( isreg )
			text = _T("Toggles whether the selected value or key is portably stored. ")
				   _T("If portably stored, changes made to or in the selected value or key ")
				   _T("will be stored here. If not portably stored, changes made to or in the ")
				   _T("selected value or key will be stored in its normal system registry location.");
		break;

	case ID_EDIT_REFRESH:
//		labl = _T("Refresh");
		if( ispfs )
			text = _T("Re-displays the contents of the current portable file system folder.");
		else
		if( isreg )
			text = _T("Re-displays the contents of the current portable registry key.");
		break;

	case ID_EDIT_REN_LAUNCHER:
//		labl = _T("Rename Launcher");
		text = _T("Allows you to change the display name of the selected launcher.");
		break;

	case ID_EDIT_RENAME:
//		labl = _T("Rename");
		if( ispfs )
			text = _T("Allows you to rename the selected portable file system's file or folder.");
		else
		if( isreg )
			text = _T("Allows you to rename the selected portable registry's value or key.");
		break;

	case ID_EDIT_SET_DEF:
//		labl = _T("Choose Default App");
		text = _T("Allows you to choose the in-package app used to open the selected doc type.");
		break;

	case ID_EDIT_SETTINGS:
//		labl = _T("JauntePE Settings");
		text = _T("Allows you to make changes to the basic JauntePE settings.");
		break;

	case ID_EDIT_UPGRADERT:
//		labl = _T("Upgrade Package");
		text = _T("Copies the current runtime version to the package, converts ")
			   _T("the package's launchers to the current launcher version, and ")
			   _T("converts the package's runtime type settings as necessary, as required.");
		break;

	case  ID_FILE_ADD_APP:
	case IDC_FILE_ADD_APP:
//		labl = _T("Add");
		text = _T("Creates a new working storage portable app launcher. ")
			   _T("Once created, use it to portably run the associated ")
			   _T("app. When satisfied, use Save to make it a ")
			   _T("permanent part of the package.");
		break;

	case  ID_FILE_NEW:
	case IDC_FILE_NEW:
//		labl = _T("New");
		text = _T("Opens a wizard that allows you to create a new portable ")
			   _T("package. Once created, the wizard allows you to add apps, ")
			   _T("app launchers, data, and fonts to the package.");
		break;

	case  ID_FILE_OPEN:
	case IDC_FILE_OPEN:
//		labl = _T("Open");
		text = _T("Opens an existing portable package folder for editing ")
			   _T("or for portably running apps using the app launchers ")
			   _T("and data contained within it.");
		break;

	case  ID_FILE_RUN_APP:
	case IDC_FILE_RUN_APP:
//		labl = _T("Run");
		text = _T("Runs the currently selected app launcher, which in turn ")
			   _T("portably runs its associated app using the package's ")
			   _T("portable registry and file system.");
		break;

	case ID_FILE_SAVE:
//		labl = _T("Save");
		text = _T("Saves the current contents of the working folder ")
			   _T("to the package folder.");
		break;

	case ID_FILE_SAVE_AS:
//		labl = _T("Save As");
		text = _T("Prompts for a new package folder location and name ")
			   _T("and then saves the current contents of the working folder ")
			   _T("to the new package folder.");
		break;

	case IDC_IMPORT_APP:
//		labl = _T("Import App");
		text = _T("Prompts for the selection of an out-of-package app, copies ")
			   _T("it to an in-package Program Files folder, and then creates ")
			   _T("a launcher for it.");
		break;

	case IDC_IMPORT_DATA:
//		labl = _T("Add->Data->Import->Files");
		text = _T("Prompts for a set of \"document\" files you want copied ")
			   _T("to the package's portable \"Documents\" folder.");
		break;

	case IDC_IMPORT_DATADIR:
//		labl = _T("Add->Data->Import->Folders");
		text = _T("Prompts for a set of \"document\" folders you want copied ")
			   _T("to the package's portable \"Documents\" folder.");
		break;

	case IDC_IMPORT_DIR:
//		labl = _T("Import App");
		text = _T("Prompts for the selection of an out-of-package folder, copies ")
			   _T("its contents to an in-package Program Files folder, and then ")
			   _T("prompts for the selection of an in-package app and then ")
			   _T("creates a launcher for it.");
		break;

	case IDC_INSTALL:
//		labl = _T("Install");
		text = _T("Prompts for the selection of an installer or archive. ")
			   _T("A launcher is created for installers. Archives are extracted ")
			   _T("to an in-package Program Files folder and then it prompts ")
			   _T("for the selection of an in-package app and then ")
			   _T("creates a launcher for it.");
		break;

	case IDC_LAUNCHPKG:
//		labl = _T("In-Package App");
		text = _T("Prompts for the selection of an in-package app and then ")
			   _T("creates a launcher for it.");
		break;

	case IDC_LAUNCHSYS:
//		labl = _T("Out-of-Package App");
		text = _T("Prompts for the selection of an out-of-package app and then ")
			   _T("creates a launcher for it.");
		break;

	case IDC_NONE:
//		labl = _T("None");
		text = _T("Creates a new package using the None app and user data isolation levels. ")
			   _T("This package type does not portably store any file system changes ")
			   _T("nor hide any system folder's contents.");
		break;

	case IDC_REGISTRY:
//		labl = _T("Portable Registry");
		text = _T("A list of the package's portable registry contents. ")
			   _T("Left click the key icons to navigate around. ")
			   _T("Right click for a context menu. ")
			   _T("You can't add new keys or values into the root key.");
		break;

	case IDC_RESTRICTED:
//		labl = _T("Restricted");
		text = _T("Creates a new package using the Restricted app and user data isolation levels, ")
			   _T("portably storing changes made within all of the special folders.");
		break;

	case IDC_SANDBOX:
//		labl = _T("Sandbox");
		text = _T("Creates a new package using the Sandbox app and user data isolation levels, ")
			   _T("portably storing changes made within all of the special folders, ")
			   _T("and hiding the system's Documents and Program Files folder's contents.");
		break;

	case IDC_TABS:
//		labl = _T("Package Tab");
		text = _T("Displays high-level information about the current package.");
		break;

	case IDC_TABS+1:
//		labl = _T("Launcher Tab");
		text = _T("Displays high-level information about the currently selected app launcher.");
		break;

	case IDC_TABS+2:
//		labl = _T("Launcher Tab");
		text = _T("Displays the current package's portable file system's contents.");
		break;

	case IDC_TABS+3:
//		labl = _T("Portable Registry");
		text = _T("Displays the current package's portable registry's contents.");
		break;

	case IDC_USERPROF:
//		labl = _T("User Profile");
		text = _T("Creates a new package using the User Profile package type. ")
			   _T("This package type portably stores most of the file system ")
			   _T("changes made within all of the special folders, including ")
			   _T("the high level user profile folder.");
		break;

	default:
		if( id >= IDC_PACKAGE_1 && (size_t)(id-IDC_PACKAGE_1) < gProps.recents.size() )
		{
			tstring pth = gProps.recents[id-IDC_PACKAGE_1];
			tstring fnm = string::split(pth, false, false, true, true);

//			labl = _T("Previously Opened Package");
			text = main::LoadText(_T("Opens the %s package for editing and use."));

			tchar     buff[1024];
			_stprintf(buff, text.c_str(), fnm.c_str());
			text =    buff;
			break;
		}

//		labl = _T("");
		text = _T("");
		break;
	}

	if( text.size() )
		text = main::LoadText(text);

//	tchar                             told[1024];
//	GetDlgItemText(hDlg, IDC_HELPTXT, told, SIZEOF(told));
	tstring told = dlg::GetCtlTxt(hDlg, IDC_HELPTXT);

	if( text != told )
	{
//		SetDlgItemText(hDlg, IDC_HELPLBL, labl.c_str());
//		SetDlgItemText(hDlg, IDC_HELPTXT, text.c_str());
		dlg::SetCtlTxt(hDlg, IDC_HELPTXT, text);
	}
}

// ----------------------------------------------------------------------------
bool SetLauncherCfg(HWND hDlg, ctstring& lpth, const pkgLauncher& settings, tstring& jplRetPath)
{
	tstring boxDir = gRuntime.dir + _T("\\Toolbox");
	tstring cfgDir = boxDir       + _T("\\Configs");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);

	if( !path::Exists(boxDir) ) return false;
	if( !path::Exists(cfgDir) ) return false;
	if( !path::Exists(qwkDir) ) return false;

	tstring name       = string::split(lpth, false, false, true, false);
	tstring jplCurPath = boxDir + _T("\\JPEPortable.exe");
	tstring jplNewPath = qwkDir + _T("\\") + name + _T(".exe");
	tstring cfgCurPath = cfgDir + _T("\\_AppLaunch_jauntePE.ini");
	tstring cfgNewPath = qwkDir + _T("\\") + name + _T("_jauntePE.ini");

	CopyFile(jplCurPath.c_str(), jplNewPath.c_str(), FALSE);
	CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);

	tstring fpath = main::Detokenize(settings.apath);
	fpath         = path::RelPathToAbs(gRuntime.wrkpath, fpath);

	ChgLauncher(jplCurPath, jplNewPath, fpath, settings.name, settings.ltype == 0, true);

	tstring ppath = settings.ltype == 1 ? path::AbsToRelFile(cfgNewPath, settings.apath) : settings.apath;

//	ppath         = main::Tokenize(ppath, settings.apath.c_str());
	ppath         = main::Tokenize(ppath, NULL);

	tstring parms = settings.parms;
	tstring paths = settings.paths;
	tstring prio  = string::totstr(settings.priority);
	tstring wtype = string::totstr(settings.wtype);
	tstring ltype = string::totstr(settings.ltype);
	tstring vers  = string::totstr(CURLAUNCHVERS);

	WritePrivateProfileString(_T("Launch"), _T("Path"),        ppath.c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Launch"), _T("Params"),      parms.c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Launch"), _T("Runtime"),     paths.c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Launch"), _T("RunPriority"), prio.c_str(),  cfgNewPath.c_str());
	WritePrivateProfileString(_T("Launch"), _T("RunType"),     wtype.c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Launch"), _T("Type"),        ltype.c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Launch"), _T("Vers"),        vers.c_str(),  cfgNewPath.c_str());

	eresource newres;
	DWORD     sIni    = 0;
	bool      discard = false;
	BYTE*     pIni    = main::ReadFile(cfgNewPath, sIni);
	bool      began   = pIni  ?  newres.Begin(jplNewPath, false) : false;
	discard           = began ? !newres.PackData(2, RT_RCDATA, pIni, sIni) : true;
	newres.End(discard);
	if(       pIni )    delete [] pIni;
	if(      !discard ) DeleteFile(cfgNewPath.c_str());

	SetAppsList(hDlg);
	SetCfgsList(hDlg, TABLAUNCHER, false);
	SetTitle   (hDlg, true);

	jplRetPath = jplNewPath;

	return !discard;
}

// ----------------------------------------------------------------------------
void SetRecentsMenu(HMENU hPopup)
{
	if( !hPopup ) return;

	while( DeleteMenu(hPopup, 0, MF_BYPOSITION) );

	if( gProps.recents.empty() )
		AppendMenu(hPopup, MF_STRING | MF_GRAYED, IDC_PACKAGE_1, _T("< empty >"));
	else
	{
		int  r = 0;
		for( tstringIt it = gProps.recents.begin(); it != gProps.recents.end(); ++it )
		{
			AppendMenu(hPopup, MF_STRING | MF_ENABLED, IDC_PACKAGE_1+r++, it->c_str());
		}
	}
}

// ----------------------------------------------------------------------------
void SetRegCurr(HKEY hKey, ctstring& path)
{
	ContentsRegSet(hKey, path);
//	SetEvent(ghRegDirChgs);
//	Sleep(100);
}

// ----------------------------------------------------------------------------
void SetTitle(HWND hDlg, bool chgd, bool chgdjpe)
{
	gRuntime.pkgchgd = chgd;
	gRuntime.jpechgd = chgdjpe;
	tstring  pkgchgd = chgd    ? _T(" *") : _T("");
	tstring  pkgname = gRuntime.pkgname.size() ? gRuntime.pkgname : _T("Untitled");
	tstring  title   = pkgname + pkgchgd + _T(" - ") + gRuntime.apptitl;

	SetWindowText(hDlg, title.c_str());
}

// ----------------------------------------------------------------------------
void SetWFSCurr(ctstring& path)
{
	ContentsDirSet(path);
	SetEvent(ghPFSDirChgs);
	Sleep(100);
}

#pragma comment(lib, "mpr.lib")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD WINAPI PFSDirChngsFunc(LPVOID pParam)
{
	bool init  =  true;
	HWND hDlg  = (HWND)pParam;
	HWND hTabs =  GetDlgItem(hDlg, IDC_TABS);

	WaitForInputIdle(GetCurrentProcess(), 5000);

//	MessageBox(NULL, _T("PFSDirChngsFunc - past wait for input idle."), JPEAPPNM, MB_OK);

	while( IsWindow(hDlg) || init )
	{
		tstring path = ContentsDirGet();
//		tstring root = string::split(path, true) + _T("\\");
//
//		if( GetDriveType(root.c_str()) == DRIVE_REMOTE )
//		{
//			tchar   buff[4096] = _T("");
//			DWORD   size       =  SIZEOF(buff);
//			tstring drive      =  string::split(path, true);
//
//			if( WNetGetConnection(drive.c_str(), buff, &size) == NO_ERROR )
//			{
//				path = tstring(buff) + string::split(path, false, true, true, true);
//
//				tstring msg = _T("PFSDirChngsFunc - portable dir is on a mapped network drive.\n\n")
//							  _T("Local drive:\t") + root          + _T("\n")
//							  _T("Remote path:\t") + tstring(buff) + _T("\n")
//							  _T("Watchd path:\t") + path;
//
//				MessageBox(NULL, msg.c_str(), JPEAPPNM, MB_OK);
//			}
//		}

//		if( init )
//		{
//			tstring msg = _T("PFSDirChngsFunc - within main loop - watched path:\n") + path;
//			MessageBox(NULL, msg.c_str(), JPEAPPNM, MB_OK);
//		}

		init =  false;
//		tstring path  = ContentsDirGet();
		DWORD   flags = FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME;
		HANDLE  hChg  = FindFirstChangeNotification(path.c_str(), FALSE, flags);
		if(     hChg == INVALID_HANDLE_VALUE )
		{
/*			DWORD   le  = GetLastError();
			LPTSTR  buf = NULL;

			FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
						  NULL, le, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&buf, 0, NULL);

			tstring msg = _T("PFSDirChngsFunc - FindFirstChangeNotification call failed - last error:\n") + tstring(buf);

			LocalFree(buf);

			MessageBox(NULL, msg.c_str(), JPEAPPNM, MB_OK);*/
			break;
		}

//		tstring msg   = _T("PFSDirChngsFunc - watched path:\n") + path;
//		MessageBox(NULL, msg.c_str(), JPEAPPNM, MB_OK);

		while( true )
		{
			HANDLE hWaits[] = { hChg, ghPFSDirChgs };
			DWORD  wait     =   WaitForMultipleObjects(SIZEOF(hWaits), hWaits, FALSE, 1000);

			if( !IsWindow(hDlg) ) break;

			if( wait == WAIT_OBJECT_0 )
			{
//				MessageBox(NULL, _T("PFSDirChngsFunc - change notification triggered."), JPEAPPNM, MB_OK);
				if( TabCtrl_GetCurSel(hTabs) == TABCONTENTS )
					PostMessage(hDlg, WM_COMMAND, ID_EDIT_REFRESH, 0);
				FindNextChangeNotification(hChg);
			}
			else
			if( wait == WAIT_OBJECT_0+1 || wait == WAIT_TIMEOUT )
			{
				ResetEvent(ghPFSDirChgs);

				if( ContentsDirGet() != path )
					break; // user browsed to a different directory so restart
			}
			else
				break;
		}

		FindCloseChangeNotification(hChg);
	}

	return 0;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
[ object, uuid (00000000-0000-0000-0000-000000000000) ]
	interface IAppListDropTarget : IDropTarget
	{
//		import "base.idl" 
//		DragOver(); 
	}

// ----------------------------------------------------------------------------
void AppListInit(HWND hWnd)
{
//	static pAppListDropTarget pDT;
//	CoCreateInstance(,,,,&pDT);
//	RegisterDragDrop(hWnd,    pDT);
}*/

// ----------------------------------------------------------------------------
LRESULT CALLBACK AppsListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	WNDPROC wndProc = (WNDPROC)GetProp(hWnd, JPEWNDPROC);

	switch( uMsg )
	{
	case WM_MOUSEMOVE:
		{
			SetHelpText(GetParent(hWnd), GetWindowLong(hWnd, GWL_ID));
		}
		break;

	case WM_DROPFILES:
		{
			LVHITTESTINFO  hti;
			HDROP          hDrop = (HDROP)wParam;
			if(           !hDrop )  break;

			DragQueryPoint(hDrop, &hti.pt);

			int item =   ListView_HitTest(hWnd, &hti);
			if( item == -1 )
			{
				// NOTE: do something with the paths array here, like determining what type
				//       of paths were dropped (apps, fonts, data, folders, etc.) and then
				//       prompt the user for what they want done with it (install, import,
				//       create launcher, etc.)
			}
			else
			{
				HWND hDlg  = GetParent(hWnd);
				UINT state = LVIS_FOCUSED | LVIS_SELECTED;

				ListView_SetItemState (hWnd, -1,    0,     state);
				ListView_SetItemState (hWnd,  item, state, state);
				ListView_EnsureVisible(hWnd,  item, FALSE);

				RunApp(hDlg, hDlg, item, hDrop);
			}
		}
		break;
	}

	return CallWindowProc(wndProc, hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK DataListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	WNDPROC wndProc = (WNDPROC)GetProp(hWnd, JPEWNDPROC);

	switch( uMsg )
	{
	case WM_MOUSEMOVE:
		{
			SetHelpText(GetParent(hWnd), GetWindowLong(hWnd, GWL_ID));
		}
		break;

	case WM_DROPFILES:
		{
			HDROP hDrop = (HDROP)wParam;

			if( hDrop )
			{
				if( !CopyDroppedFiles(hWnd, hDrop) )
				{
				}
			}
		}
		break;
	}

	return CallWindowProc(wndProc, hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK RegrListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	WNDPROC wndProc = (WNDPROC)GetProp(hWnd, JPEWNDPROC);

	switch( uMsg )
	{
	case WM_MOUSEMOVE:
		{
			SetHelpText(GetParent(hWnd), GetWindowLong(hWnd, GWL_ID));
		}
		break;

/*	case WM_DROPFILES:
		{
			HDROP hDrop = (HDROP)wParam;

			if( hDrop )
			{
				if( !CopyDroppedFiles(hWnd, hDrop) )
				{
				}
			}
		}
		break;*/
	}

	return CallWindowProc(wndProc, hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK AboutDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			HICON hIcon = gfx::LoadIcon(gRuntime.hModule, IDI_MAIN);
			SendDlgItemMessage(hDlg, IDC_ABOUT_ICON, STM_SETICON, (WPARAM)hIcon, 0);
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK EditDWORDDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static regDWORD* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			const ulong maxnbr = 4294967295;
			ctstring    maxstr = string::totstr(maxnbr);

			SendDlgItemMessage(hDlg, IDC_DATA, EM_SETLIMITTEXT, maxstr.size(), 0);

			pData = (regDWORD*)lParam;

			if( pData )
			{
//				SetDlgItemText  (hDlg, IDC_NAME, pData->name.c_str());
				dlg::SetCtlTxt  (hDlg, IDC_NAME, pData->name);
				SetDlgItemInt   (hDlg, IDC_DATA, pData->data, FALSE);
				CheckRadioButton(hDlg, IDC_HEX,  IDC_DECIMAL, IDC_DECIMAL);
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pData )
			{
//				tchar                          data[16];
//				GetDlgItemText(hDlg, IDC_DATA, data, SIZEOF(data));
				tstring data = dlg::GetCtlTxt(hDlg, IDC_DATA);

				if( IsDlgButtonChecked(hDlg, IDC_HEX) == BST_CHECKED )
				{
					ulong                             valu;
					_stscanf(data.c_str(), _T("%X"), &valu);
					pData->data =                     valu;
				}
				else
				{
					pData->data =  _ttol(data.c_str());
				}
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_HEX )
			{
//				tchar                          dect[16], hext[16];
//				GetDlgItemText(hDlg, IDC_DATA, dect, SIZEOF(dect));
//				_stprintf(hext, _T("%X"),     _ttol(dect));
//				SetDlgItemText(hDlg, IDC_DATA, hext);
				tchar     hext[16];
				tstring   dect = dlg::GetCtlTxt(hDlg, IDC_DATA);
				_stprintf(hext, _T("%X"), _ttol(dect.c_str()));
				dlg::SetCtlTxt(hDlg, IDC_DATA,  hext);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_DECIMAL )
			{
//				ulong valu;
//				tchar                          hext[16], dect[16];
//				GetDlgItemText(hDlg, IDC_DATA, hext, SIZEOF(hext));
//				_stscanf (hext, _T("%X"),     &valu);
//				_stprintf(dect, _T("%lu"),     valu);
//				SetDlgItemText(hDlg, IDC_DATA, dect);
				ulong     valu;
				tchar     dect[16];
				tstring   hext = dlg::GetCtlTxt(hDlg, IDC_DATA);
				_stscanf (hext.c_str(), _T("%X"), &valu);
				_stprintf(dect,         _T("%lu"), valu);
				dlg::SetCtlTxt(hDlg, IDC_DATA,     dect);
			}
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK EditMultiSzDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static regMultiSz* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);
			pData = (regMultiSz*)lParam;

			if( pData )
			{
				dlg::SetCtlTxt(hDlg, IDC_NAME, pData->name);

				tstring data;

				for( tstringIt it = pData->data.begin(); it != pData->data.end(); ++it )
					data += *it + _T("\r\n");

				dlg::SetCtlTxt(hDlg, IDC_DATA, data);
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pData )
			{
				pData->data = dlg::GetCtlLines(hDlg, IDC_DATA);
			}
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK EditStringDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static regString* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);
			pData = (regString*)lParam;

			if( pData )
			{
//				SetDlgItemText(hDlg, IDC_NAME, pData->name.c_str());
//				SetDlgItemText(hDlg, IDC_DATA, pData->data.c_str());
				dlg::SetCtlTxt(hDlg, IDC_NAME, pData->name);
				dlg::SetCtlTxt(hDlg, IDC_DATA, pData->data);

				if( pData->type == REG_SZ )
					SetWindowText(hDlg, main::LoadText(_T("Edit String Value")).c_str());
				else
				if( pData->type == REG_EXPAND_SZ )
					SetWindowText(hDlg, main::LoadText(_T("Edit Expanded String Value")).c_str());
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pData )
			{
//				tchar                          data[1024];
//				GetDlgItemText(hDlg, IDC_DATA, data, SIZEOF(data));
//				pData->data = data;
				pData->data = dlg::GetCtlTxt(hDlg, IDC_DATA);
			}
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK LaunchDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgLauncher* pPrefs = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			static  LPCTSTR prios[] = { _T("Normal"), _T("Idle"),   _T("High"),      _T("Realtime")  };
			static  LPCTSTR types[] = { _T("Normal"), _T("Hidden"), _T("Minimized"), _T("Maximized") };
			tstring text;

			dlg::Init(hDlg);

			pPrefs = (pkgLauncher*)lParam;

			for( int p = 0; p < SIZEOF(prios); p++ )
			{
				text = main::LoadText(prios[p]);
				SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_SETCURSEL, 0, 0);

			for( int t = 0; t < SIZEOF(types); t++ )
			{
				text = main::LoadText(types[t]);
				SendDlgItemMessage(hDlg, IDC_TYPE, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			SendDlgItemMessage(hDlg, IDC_TYPE, CB_SETCURSEL, 0, 0);

			if( pPrefs )
			{
				SetDlgItemPath(hDlg, IDC_NAME,    pPrefs->name.c_str());
				SetDlgItemPath(hDlg, IDC_EXENAME, pPrefs->lexe.c_str());
				SetDlgItemPath(hDlg, IDC_PATH,    pPrefs->apath.c_str());
//				SetDlgItemText(hDlg, IDC_PARAMS,  pPrefs->parms.c_str());
//				SetDlgItemText(hDlg, IDC_RTPATH,  pPrefs->paths.c_str());
				dlg::SetCtlTxt(hDlg, IDC_PARAMS,  pPrefs->parms);
				dlg::SetCtlTxt(hDlg, IDC_RTPATH,  pPrefs->paths);

				SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_SETCURSEL, pPrefs->priority, 0);
				SendDlgItemMessage(hDlg, IDC_TYPE,     CB_SETCURSEL, pPrefs->wtype,    0);
			}

			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 50, 0);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pPrefs )
			{
//				tchar text[1024];

//				GetDlgItemText(hDlg, IDC_NAME,    text, SIZEOF(text));
//				pPrefs->name     = text;
//				GetDlgItemText(hDlg, IDC_PARAMS,  text, SIZEOF(text));
//				pPrefs->parms    = text;
//				GetDlgItemText(hDlg, IDC_RTPATH,  text, SIZEOF(text));
//				pPrefs->paths    = text;

//				GetDlgItemText(hDlg, IDC_EXENAME, text, SIZEOF(text));
//				pPrefs->lexe     = text;
				pPrefs->name     = dlg::GetCtlTxt(hDlg, IDC_NAME);
				pPrefs->parms    = dlg::GetCtlTxt(hDlg, IDC_PARAMS);
				pPrefs->paths    = dlg::GetCtlTxt(hDlg, IDC_RTPATH);
				pPrefs->lexe     = dlg::GetCtlTxt(hDlg, IDC_EXENAME);

				pPrefs->priority = SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_GETCURSEL, 0, 0);
				pPrefs->wtype    = SendDlgItemMessage(hDlg, IDC_TYPE,     CB_GETCURSEL, 0, 0);
			}
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK PackageDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
#ifdef _UNICODE
//	static tchar yes[] = { 0x2022,  _T('\0') };
	static tchar yes[] = { 0x25CF,  _T('\0') };
#else
	static tchar yes[] = { _T('*'), _T('\0') };
#endif

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			// set a "reasonable" length limit
			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 32, 0);

			tstring pkgpath = gRuntime.pkgpath.size() ? gRuntime.pkgpath : main::LoadText(_T("< not given >"));

//			SetDlgItemText(hDlg, IDC_NAME, gRuntime.pkgname.c_str());
			dlg::SetCtlTxt(hDlg, IDC_NAME, gRuntime.pkgname);
			SetDlgItemPath(hDlg, IDC_PATH, pkgpath.c_str());

			LVITEM   lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT,           LVCFMT_CENTER, LVCFMT_CENTER, LVCFMT_LEFT,         LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Portably Stored"), _T("Merged"),  _T("Folder"),  _T("Portable Path"), _T("System Path") };
			HWND     hList  =    GetDlgItem(hDlg, IDC_WFS_LIST);

			for( int c = 0; c < SIZEOF(ttls); c++ )
			{
				tstring  txt =  main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str() };

				ListView_InsertColumn(hList, c, &lvc);
			}

			ListView_SetExtendedListViewStyle(hList, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);

			int     item;
			bool    redird, merged;
			tstring ppath, spath, text1, text2, text3;

			for( int s = 0; s < 256; s++ )
			{
				if( s == 40 ) continue; // skip the user profile folder

				ppath = GetJPESpecialFolder(s);
//				ppath = main::GetJPESpecialFolder(s);
				spath = shell::GetSpecialFolderPath(s);

				if( ppath.size() && spath.size() )
				{
					text1       =  shell::GetSpecialFolder(s);
					text1       =  main::LoadText(text1);
					lvi.lParam  =  s;
					lvi.pszText = (LPTSTR)text1.c_str();
					item        =  ListView_InsertItem(hList, &lvi);
					redird      =  IsPathIncluded(spath);
					merged      =  IsPathMerged  (spath);
					text2       =  merged ? yes : _T("");
					text3       =  string::totstr(s);

					ListView_SetCheckState(hList, item, redird ? TRUE : FALSE);
					ListView_SetItemText  (hList, item, 1, (LPTSTR)text2.c_str());
					ListView_SetItemText  (hList, item, 2, (LPTSTR)text3.c_str());
					ListView_SetItemText  (hList, item, 3, (LPTSTR)ppath.c_str());
					ListView_SetItemText  (hList, item, 4, (LPTSTR)spath.c_str());
				}
			}

			for( int c = 0; c < SIZEOF(ttls); c++ )
				ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == EN_UPDATE && LOWORD(wParam) == IDC_NAME )
			{
				size_t  pos;
				tstring bads = _T("\\/:*?\"<>|");
				tstring name = main::GetWndText(GetDlgItem(hDlg, LOWORD(wParam)));
				tstring nbef = name;

				while( (pos  = name.find_first_of(bads)) != tstring::npos )
					name.replace(pos, 1, _T(""));

				if( name != nbef )
				{
					DWORD beg, end;
					SendDlgItemMessage(hDlg, LOWORD(wParam), EM_GETSEL, (WPARAM)&beg, (LPARAM)&end);
//					SetDlgItemText    (hDlg, LOWORD(wParam), name.c_str());
					dlg::SetCtlTxt    (hDlg, LOWORD(wParam), name);
					SendDlgItemMessage(hDlg, LOWORD(wParam), EM_SETSEL, (WPARAM) beg-1, (LPARAM) end-1);
				}

				break;
			}

			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				gRuntime.pkgname =   main::GetWndText(GetDlgItem(hDlg, IDC_NAME));

				tstring  cfgpath =   gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
				HWND     hList   =   GetDlgItem(hDlg, IDC_WFS_LIST);
				int      n       =   ListView_GetItemCount(hList);
				LVITEM   lvi     = { LVIF_PARAM, 0, 0 };

				for( int i = 0; i < n; i++ )
				{
					tchar szmerge[2] = _T("");
					lvi.iItem        =  i;

					ListView_GetItem(hList, &lvi);
					ListView_GetItemText(hList, i, 1, szmerge, SIZEOF(szmerge));

					tstring path       = shell::GetSpecialFolderPath(lvi.lParam);
					bool    oldredird  = IsPathIncluded(path);
					bool    newredird  = ListView_GetCheckState(hList, i) == TRUE;
					bool    oldmerged  = IsPathMerged(path);
					bool    newmerged  = szmerge[0] != _T('\0');

					if( newredird != oldredird )
					{
						tstring key    = string::totstr(lvi.lParam);
						LPCTSTR valexc = newredird ? NULL        : key.c_str();
						LPCTSTR valinc = newredird ? key.c_str() : NULL;

						WritePrivateProfileString(_T("FilesystemExclude"), key.c_str(), valexc, cfgpath.c_str());
						WritePrivateProfileString(_T("FilesystemInclude"), key.c_str(), valinc, cfgpath.c_str());
					}

					if( newmerged != oldmerged )
					{
						tstring key    = string::totstr(lvi.lParam);
						LPCTSTR valign = newmerged ? NULL : key.c_str();

						WritePrivateProfileString(_T("FilesystemIgnore"), key.c_str(), valign, cfgpath.c_str());
					}
				}

				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;
			if(     pNMH->idFrom != IDC_WFS_LIST ) break;
			if(     pNMH->code   != NM_CLICK )     break;

			LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
			if(          pNMLV->iSubItem != 1 )    break;

			tchar szmerge[2] = _T("");
			ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, szmerge, SIZEOF(szmerge));
			tstring merge    =  szmerge;

			if( merge.size() )
				merge = _T('\0');
			else
				merge = yes;

			ListView_SetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, (LPTSTR)merge.c_str());
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK PrefsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static const DWORD USRLANG1 = 0x0200;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			SendMessage(hDlg, WM_APP, 0, (LPARAM)gProps.locale.c_str());

#ifdef _DEBUG
			LANGID  langID = MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH);
			tstring locale = locale::GetLocale(langID);
			tstring lang   = locale::GetLanguage(langID, false, true, true);
#else
			tstring locale = locale::GetLocale();
			tstring lang   = locale::GetLanguage(false, true, true);
#endif
//			SetDlgItemText(hDlg, IDC_LANGUAGE, lang.c_str());
//			SetDlgItemText(hDlg, IDC_LOCALE,   locale.c_str());
			dlg::SetCtlTxt(hDlg, IDC_LANGUAGE, lang);
			dlg::SetCtlTxt(hDlg, IDC_LOCALE,   locale);

			tstring locdir     = gRuntime.dir + _T("\\Toolbox\\Locales");
			tstring localePath = locdir + _T("\\") + locale + _T(".cfg");

			if( !path::Exists(localePath) )
				ShowWindow(GetDlgItem(hDlg, IDC_TEXT1), SW_SHOW);
		}
		break;

	case WM_APP:
		{
			int      item;
			LANGID   langID;
			tstrings paths;
			tstring  locale,   lang;
			int      maxw   =  0;
			HWND     hCB    =  GetDlgItem(hDlg, IDC_LOCALES);
			HDC      hDC    =  GetDC(hCB);
			tstring  locaUS = _T("en-US");
			LANGID   langUS =  locale::GetLangID(locaUS.c_str());
			tstring  locdir =  gRuntime.dir + _T("\\Toolbox\\Locales");
			HFONT    hFont  = (HFONT)SendMessage(hCB, WM_GETFONT, 0, 0);
			HGDIOBJ  hFontO =  SelectObject(hDC, hFont);

			SendDlgItemMessage(hDlg, IDC_LOCALES, CB_RESETCONTENT, 0, 0);

			main::FindFiles(locdir.c_str(), _T("*.cfg"), paths);

			std::sort(paths.begin(), paths.end());

			for( size_t p = 0; p < paths.size(); p++ )
			{
				locale = string::split(paths[p], false, false, true, false);
				langID = locale::GetLangID(locale);

				if( langID != langUS || (langID == langUS && locale == locaUS) )
				{
					lang    = langID ? locale::GetLanguage(langID, false, true, true) : locale;
					item    = SendDlgItemMessage(hDlg, IDC_LOCALES, CB_ADDSTRING, 0, (LPARAM)lang.c_str());
					maxw    = max(maxw, (int)(GetTabbedTextExtent(hDC, lang.c_str(), lang.size(), 0, NULL) & 0xFFFF));

					if( item != CB_ERR )
					{
						SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETITEMDATA, item, langID ? langID : USRLANG1+p);

						if( locale == (LPCTSTR)lParam )
							SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETCURSEL, item, 0);
					}
				}
			}

			maxw  += GetSystemMetrics(SM_CXEDGE)*2;
			SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETDROPPEDWIDTH, maxw, 0);
			SelectObject(hDC, hFontO);
			ReleaseDC(hCB, hDC);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				int     item   =         SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETCURSEL,   0,    0);
				LANGID  langID = (LANGID)SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETITEMDATA, item, 0);
				tstring locale = locale::GetLocale(langID);

				if( locale == _T("-") )
				{
					if( langID >= USRLANG1 )
					{
						tstrings paths;
						size_t   p      =  langID - USRLANG1;
						tstring  locdir =  gRuntime.dir + _T("\\Toolbox\\Locales");

						main::FindFiles(locdir.c_str(), _T("*.cfg"), paths);
						std::sort(paths.begin(), paths.end());

						if( p < paths.size() )
						{
							locale = string::split(paths[p], false, false, true, false);
						}
						else
							locale = gProps.locale;
					}
					else
						locale = gProps.locale;
				}

				if( gProps.locale != locale )
				{
					gProps.locale  = locale;
				}
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_CREATE )
			{
				tstring locale;

				if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_PREFS_CREATE_LOCALE), hDlg, PrefsCLDlgProc, (LPARAM)&locale) == IDOK )
				{
					if( locale.size() )
						SendMessage(hDlg, WM_APP, 0, (LPARAM)locale.c_str());
				}
			}
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK PrefsCLDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static const DWORD USRLANG1 = 0x0200;
	static tstring*    pLocale  = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			pLocale = (tstring*)lParam;

			int      item;
			LANGID   langID;
			tstring  locale,    lang;
			int      maxw    =  0;
			HWND     hCB     =  GetDlgItem(hDlg, IDC_LOCALES);
			HDC      hDC     =  GetDC(hCB);
			tstring  locaUS  = _T("en-US");
			LANGID   langUS  =  locale::GetLangID(locaUS.c_str());
			tstring  locdir  =  gRuntime.dir + _T("\\Toolbox\\Locales");
			HFONT    hFont   = (HFONT)SendMessage(hCB, WM_GETFONT, 0, 0);
			HGDIOBJ  hFontO  =  SelectObject(hDC, hFont);
			tstrings locales =  locale::GetLocaleStrings();

			for( size_t p = 0; p < locales.size(); p++ )
			{
				locale = locales[p];
				langID = locale::GetLangID(locale);

				if( langID != langUS || (langID == langUS && locale == locaUS) )
				{
					lang    = langID ? locale::GetLanguage(langID, false, true, true) : locale;
					item    = SendDlgItemMessage(hDlg, IDC_LOCALES, CB_ADDSTRING, 0, (LPARAM)lang.c_str());
					maxw    = max(maxw, (int)(GetTabbedTextExtent(hDC, lang.c_str(), lang.size(), 0, NULL) & 0xFFFF));

					if( item != CB_ERR )
					{
						SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETITEMDATA, item, langID ? langID : USRLANG1+p);

						if( locale == gProps.locale )
							SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETCURSEL, item, 0);
					}
				}
			}

			maxw += GetSystemMetrics(SM_CXEDGE)*2;
			SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETDROPPEDWIDTH, maxw, 0);
			SelectObject(hDC, hFontO);
			ReleaseDC(hCB, hDC);

			if( OpenClipboard(hDlg) )
			{
				if( EmptyClipboard() )
				{
					static LPCTSTR locale = _T("http://jauntepe.sourceforge.net/files/en-US.txt");

					uint    flags   =  GMEM_MOVEABLE  | GMEM_DDESHARE;
					uint    mbytes  = (_tcslen(locale) + 1)*sizeof(tchar);
					HGLOBAL hGlobal =  GlobalAlloc(flags, mbytes);
					BYTE*   pData   = (BYTE*)GlobalLock(hGlobal);

					if( hGlobal && pData )
					{
						CopyMemory(pData, locale, mbytes);
						GlobalUnlock(hGlobal);
#ifdef _UNICODE
						SetClipboardData(CF_UNICODETEXT, hGlobal);
#else
						SetClipboardData(CF_TEXT, hGlobal);
#endif
					}
				}

				CloseClipboard();
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) != BN_CLICKED || LOWORD(wParam) != IDOK ) break;

			wParam         = MAKEWPARAM(BN_CLICKED, IDCANCEL);
			int     item   =         SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETCURSEL,   0,    0);
			LANGID  langID = (LANGID)SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETITEMDATA, item, 0);
			tstring locale = locale::GetLocale(langID);

			if( locale.empty() && langID >= USRLANG1 )
				locale = main::GetDlgCtlText(hDlg, IDC_LOCALES);

			if( !locale.size() )       break;
			if( !OpenClipboard(hDlg) ) break;

#ifdef _UNICODE
			HANDLE  hGlobal =  GetClipboardData(CF_UNICODETEXT);
#else
			HANDLE  hGlobal =  GetClipboardData(CF_TEXT);
#endif
			if(    !hGlobal )  break;

			tstring ldpath  =  gRuntime.dir    + _T("\\Toolbox\\Locales\\");
			tstring enpath  =  ldpath          + _T("en-US.cfg");
			tstring nupath  =  ldpath + locale + _T(".cfg");
			LPCTSTR pData   = (LPCTSTR)GlobalLock(hGlobal);
			DWORD   sData   =  GlobalSize(hGlobal);
			DWORD   ensize  = (DWORD)path::Size(enpath);
			DWORD   nusize  = _tcslen(pData);

//			if( !pData || !sData   || !ensize || !nusize || nusize*sizeof(tchar) > sData ||
//				nusize <  ensize/2 || nusize  >  ensize*2 )
			if( !pData || !sData   || !ensize || !nusize )
			{
				ErrorMsg(hDlg, _T("Unable to access the clipboard text."), _T(""));
				GlobalUnlock(hGlobal);
				break;
			}

			HWND hMain = GetParent(GetParent(hDlg));
			main::SetStatusText(hMain, main::LoadText(_T("Creating new locale...")));
			main::SetCursor(true);

			HANDLE  hNuFile =  CreateFile(nupath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
			bool    okay    =  hNuFile != INVALID_HANDLE_VALUE;

			if( okay )
			{
				DWORD bytes =  nusize*sizeof(tchar), writ = 0;
				WriteFile(hNuFile, pData, bytes, &writ, NULL);
				okay = writ == bytes;
			}

			GlobalUnlock(hGlobal);
			CloseHandle(hNuFile);

			if( !okay )
			{
				main::SetStatusText(hMain);
				main::SetCursor(false);
				ErrorMsg(hDlg, _T("Error writing the clipboard text to the locale file."), _T(""));
				break;
			}

			LPCTSTR  ensect,  enkey,  nuval;
			tstrings ensects, enkeys, envals, nusects, nukeys, nuvals;

			main::GetIniSects(NULL, 0, enpath.c_str(), ensects);
			main::GetIniSects(NULL, 0, nupath.c_str(), nusects);

			if( !(okay = nusects == ensects) )
			{
				main::SetStatusText(hMain);
				main::SetCursor(false);
				ErrorMsg(hDlg, _T("The clipboard text doesn't have the correct section headers in it."), _T(""));
				break;
			}

			for( size_t s = 0; s < ensects.size(); s++ )
			{
				ensect = ensects[s].c_str();

				enkeys.clear();
				envals.clear();
				nukeys.clear();
				nuvals.clear();

				main::GetIniSectVals(ensect, NULL, 0, enpath.c_str(), enkeys, envals, true);
				main::GetIniSectVals(ensect, NULL, 0, nupath.c_str(), nukeys, nuvals, true);

				if( envals.size() != enkeys.size() || nukeys.size() != enkeys.size() ||
					nuvals.size() != enkeys.size() )
				{
					okay = false;
					break;
				}

				WritePrivateProfileString(ensect, NULL, NULL, nupath.c_str());

				for( size_t k = 0; k < enkeys.size(); k++ )
				{
					enkey = enkeys[k].c_str();
					nuval = nuvals[k].size() ? nuvals[k].c_str() :  nukeys[k].c_str();
					WritePrivateProfileString(ensect, enkey, nuval, nupath.c_str());
				}
			}

			main::SetStatusText(hMain);
			main::SetCursor(false);

			if( okay )
			{
				wParam = MAKEWPARAM(IDOK, BN_CLICKED);

				if(  pLocale )
					*pLocale = locale;
			}
			else
			{
				ErrorMsg(hDlg, _T("The clipboard text doesn't have the correct number of strings in it."), _T(""));
			}
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddBeg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			wParam = IDI_INSTALL;
			CheckDlgButton(hDlg, IDC_ADD_APP, BST_CHECKED);
		}
		break;

	case WM_COMMAND:
		{
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_NEXT);
				}
				break;

			case PSN_WIZNEXT:
				{
					int idd = 0;

					if( IsDlgButtonChecked(hDlg, IDC_ADD_APP)  == BST_CHECKED )
						idd = IDD_MAIN_ADD_APP1;
					else
					if( IsDlgButtonChecked(hDlg, IDC_ADD_DATA) == BST_CHECKED )
						idd = IDD_MAIN_ADD_DAT1;
					else
					if( IsDlgButtonChecked(hDlg, IDC_ADD_FONT) == BST_CHECKED )
						idd = IDD_MAIN_ADD_FNT1;

					if( idd )
						PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;

			UINT cmdID = pData && pData->type ? pData->type : IDC_INSTALL;

			CheckDlgButton(hDlg, cmdID, BST_CHECKED);

			if( pData )
				pData->type = cmdID;
		}
		break;

	case WM_COMMAND:
		{
			if( pData && HIWORD(wParam) == BN_CLICKED )
			{
				if( LOWORD(wParam) != pData->type )
					pData->path = _T(""); // clear app path if app type is changed

				pData->type = LOWORD(wParam);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						int idd = 0;

						switch( pData->type )
						{
						case IDC_INSTALL:   idd = IDD_MAIN_ADD_APP2; break;
						case IDC_IMPORT:    idd = IDD_MAIN_ADD_APP9; break;
						case IDC_LAUNCHPKG: idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHSYS: idd = IDD_MAIN_ADD_APP4; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				bool    iszip;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetAppInstall(hDlg, path, iszip) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
//					SetDlgItemText(hDlg, IDC_PATH, path);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					// nothing to do since the page indexed previous to this one is the
					// one that needs to be this page's "Back" page
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							tstring ext   =  string::split(pData->path, false, false, false, true);
							bool    iszip = _tcsicmp(ext.c_str(), _T(".zip")) == 0;

							if( iszip )
							{
								if( ExtractZip(pSHN->hdr.hwndFrom, pData->path) )
								{
									pData->path = _T("");
									PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP6);
								}
							}
							else
							{
								HWND hMain = GetParent(pSHN->hdr.hwndFrom);

								tstring                                                 lpath;
								if( AddLauncher(hMain, pData->path, true, false, false, lpath) )
								{
									pData->path = _T("");
									SelApp(hMain, lpath);
									PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
								}
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp9DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( pData && HIWORD(wParam) == BN_CLICKED )
			{
				if( LOWORD(wParam) != pData->type )
					pData->path = _T(""); // clear app path if app type is changed

				pData->type = LOWORD(wParam);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					UINT cmdID = pData && pData->type == IDC_IMPORT_DIR ? pData->type : IDC_IMPORT_APP;

					CheckDlgButton(hDlg, cmdID, BST_CHECKED);

					if( pData )
						pData->type = cmdID;

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZBACK:
				{
					if( pData )
						pData->type = IDC_IMPORT;

					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						int idd = 0;

						switch( pData->type )
						{
						case IDC_IMPORT_APP: idd = IDD_MAIN_ADD_APP7; break;
						case IDC_IMPORT_DIR: idd = IDD_MAIN_ADD_APP8; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp7DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetAppOutPkg(hDlg, path) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
//					SetDlgItemText(hDlg, IDC_PATH, path);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP9);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							HWND hMain = GetParent(pSHN->hdr.hwndFrom);

							if( AddApp(hMain, IDC_IMPORT_APP, pData->path.c_str()) )
							{
								pData->path = _T("");
								PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp8DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetDirOutPkg(hDlg, path) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
//					SetDlgItemText(hDlg, IDC_PATH, path);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP9);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							HWND hMain = GetParent(pSHN->hdr.hwndFrom);

							if( AddApp(hMain, IDC_IMPORT_DIR, pData->path.c_str()) )
							{
								pData->path = _T("");
								PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetAppInPkg(hDlg, path) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
//					SetDlgItemText(hDlg, IDC_PATH, path);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							HWND hMain = GetParent(pSHN->hdr.hwndFrom);

							tstring                                                 lpath;
							if( AddLauncher(hMain, pData->path, false, true, false, lpath) )
							{
								pData->path = _T("");
								SelApp(hMain, lpath);
								PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddAp31DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstrings* pExes = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			HWND     hList =   GetDlgItem(hDlg, IDC_LIST);
			tstring  lvc1n =   main::LoadText(_T("Name"));
			tstring  lvc2n =   main::LoadText(_T("Type"));
			tstring  lvc3n =   main::LoadText(_T("Folder"));
			LVCOLUMN lvc1  = { LVCF_TEXT | LVCF_WIDTH, 0, 100, (LPTSTR)lvc1n.c_str() };
			LVCOLUMN lvc2  = { LVCF_TEXT | LVCF_WIDTH, 0, 100, (LPTSTR)lvc2n.c_str() };
			LVCOLUMN lvc3  = { LVCF_TEXT | LVCF_WIDTH, 0, 100, (LPTSTR)lvc3n.c_str() };

			pExes = (tstrings*)lParam;

			if( pExes && pExes->size() )
			{
				SHFILEINFO sfi = { 0 };
				HIMAGELIST hIL = (HIMAGELIST)SHGetFileInfo(_T("C:\\"), 0, &sfi, sizeof(sfi), SHGFI_SMALLICON | SHGFI_SYSICONINDEX);

				if( sfi.hIcon )
					DestroyIcon(sfi.hIcon);

				ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT);
				ListView_SetImageList(hList, hIL, LVSIL_SMALL);
				ListView_InsertColumn(hList, 0, &lvc1);
				ListView_InsertColumn(hList, 1, &lvc2);
				ListView_InsertColumn(hList, 2, &lvc3);

				shell::StartLinks();

				int     ico;
				tstring pth, dir, fnm, ext, exe, jpe;

				for( size_t e = 0; e < pExes->size(); e++ )
				{
					ico = -1;
					pth =  pExes->at(e);
					dir =  string::split(pth, true,  true,  false, false);
					fnm =  string::split(pth, false, false, true,  false);
					ext =  string::split(pth, false, false, false, true);

					if( _tcsicmp(ext.c_str(), _T(".exe")) == 0 )
					{
						if( !path::IsApp(pth) ) continue;

						SHGetFileInfo(pth.c_str(), 0, &sfi, sizeof(sfi), SHGFI_SMALLICON | SHGFI_SYSICONINDEX);
						ext = main::LoadText(_T("App"));
						ico = sfi.iIcon;
					}
					else
					if( _tcsicmp(ext.c_str(), _T(".lnk")) == 0 )
					{
						shell::GetLinkInfo(pth, &exe);

						int spn =   shell::GetSpecialFolder(exe, exe);
						if( spn == -1 ) continue;

						jpe = main::GetJPESpecialFolder(spn);
						exe = gRuntime.wrkpath + _T("\\JPE\\") + jpe + exe;

						if( !path::IsApp(exe) ) continue;

						SHGetFileInfo(exe.c_str(), 0, &sfi, sizeof(sfi), SHGFI_SMALLICON | SHGFI_SYSICONINDEX);
						ext = main::LoadText(_T("Shortcut"));
						ico = sfi.iIcon;

						pExes->at(e) = exe;
					}
					else
					if( _tcsicmp(ext.c_str(), _T(".scr")) == 0 )
					{
						if( !path::IsApp(pth) ) continue;

						SHGetFileInfo(pth.c_str(), 0, &sfi, sizeof(sfi), SHGFI_SMALLICON | SHGFI_SYSICONINDEX);
						ext = main::LoadText(_T("Screensaver"));
						ico = sfi.iIcon;
					}
					else
						continue;

					tstring loc =   main::GetJPESpecialFolderSyst(pth);
					LVITEM  lvi = { LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM, e, 0, 0, 0, (LPTSTR)fnm.c_str(), 0, ico, e };
					int     idx =   ListView_InsertItem(hList, &lvi);

					ListView_SetItemText(hList, idx, 1, (LPTSTR)ext.c_str());
					ListView_SetItemText(hList, idx, 2, (LPTSTR)loc.c_str());
				}

				shell::StopLinks();

				ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE);
				ListView_SetColumnWidth(hList, 1, LVSCW_AUTOSIZE);
				ListView_SetColumnWidth(hList, 2, LVSCW_AUTOSIZE_USEHEADER);
			}
			else
			{
			}
		}
		break;

	case WM_COMMAND:
		{
			if( pExes )
			{
				tstring path;

				if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
				{
					HWND hList =  GetDlgItem(hDlg, IDC_LIST);
					int  item  =  ListView_GetNextItem(hList, -1, LVNI_ALL | LVNI_SELECTED);
					if(  item != -1 )
					{
						LVITEM lvi = { LVIF_PARAM, item, 0 };

						if( ListView_GetItem(hList, &lvi) )
						{
							size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;
							path   =   pExes->at(launcher);
						}
					}
				}

				pExes->clear();

				if( path.size() )
					pExes->push_back(path);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;
			if(    !pNMH || pNMH->idFrom != IDC_LIST ) break;
			if(     pNMH->code != LVN_ITEMACTIVATE && pNMH->code != LVN_ITEMCHANGED ) break;

			bool okay = ListView_GetSelectedCount(pNMH->hwndFrom) > 0;
			HWND hOK  = GetDlgItem(hDlg, IDOK);

			EnableWindow(hOK, okay);

			if( okay && pNMH->code == LVN_ITEMACTIVATE )
				PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), (LPARAM)hOK);
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetAppOutPkg(hDlg, path) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
//					SetDlgItemText(hDlg, IDC_PATH, path);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							HWND hMain = GetParent(pSHN->hdr.hwndFrom);

							tstring                                                  lpath;
							if( AddLauncher(hMain, pData->path, false, false, false, lpath) )
							{
								pData->path = _T("");
								SelApp(hMain, lpath);
								PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);

					if( pData )
					{
						bool install = pData->type == IDC_INSTALL;

						ShowWindow(GetDlgItem(hDlg, IDC_INSTALL_NOTE), install ? SW_SHOW : SW_HIDE);

						if( install )
						{
//							SetDlgItemText(hDlg, IDC_PATH1, _T("Program Files"));
//							SetDlgItemText(hDlg, IDC_PATH2, _T(""));
//							SetDlgItemText(hDlg, IDC_PATH3, _T(""));
							dlg::SetCtlTxt(hDlg, IDC_PATH1, _T("Program Files"));
							dlg::SetCtlTxt(hDlg, IDC_PATH2, _T(""));
							dlg::SetCtlTxt(hDlg, IDC_PATH3, _T(""));
						}
						else
						{
//							SetDlgItemText(hDlg, IDC_PATH1, _T(""));
//							SetDlgItemText(hDlg, IDC_PATH2, _T(""));
//							SetDlgItemText(hDlg, IDC_PATH3, _T(""));
							dlg::SetCtlTxt(hDlg, IDC_PATH1, _T(""));
							dlg::SetCtlTxt(hDlg, IDC_PATH2, _T(""));
							dlg::SetCtlTxt(hDlg, IDC_PATH3, _T(""));
						}
					}
				}
				break;

			case PSN_WIZBACK:
				{
					if( pData )
					{
						int idd = 0;

						switch( pData->type )
						{
						case IDC_INSTALL:   idd = IDD_MAIN_ADD_APP2; break;
						case IDC_IMPORT:    idd = IDD_MAIN_ADD_APP9; break;
						case IDC_LAUNCHPKG: idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHSYS: idd = IDD_MAIN_ADD_APP4; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					HWND hMain =  GetParent(pSHN->hdr.hwndFrom);
					if( !hMain )  break;

					HWND hApps =  GetDlgItem(hMain, IDC_APPS);
					int  item  =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
					if(  item != -1 )
						 RunApp(hMain, hDlg, item, _T(""));
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddApp6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZBACK:
				{
					if( pData )
					{
						int idd = 0;

						switch( pData->type )
						{
						case IDC_INSTALL:   idd = IDD_MAIN_ADD_APP2; break;
						case IDC_IMPORT:    idd = IDD_MAIN_ADD_APP9; break;
						case IDC_LAUNCHPKG: idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHSYS: idd = IDD_MAIN_ADD_APP4; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						int idd = 0;

						if( pData && pData->type == IDC_INSTALL )
							pData->type = IDC_LAUNCHPKG; // switch to in-pkg launchers

						switch( pData->type )
						{
						case IDC_INSTALL:   idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHPKG: idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHSYS: idd = IDD_MAIN_ADD_APP4; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddDat1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			wParam = IDI_INSTALL;
			CheckDlgButton(hDlg, IDC_IMPORT_DATA, BST_CHECKED);
		}
		break;

	case WM_COMMAND:
		{
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					int idd = 0;

					if( IsDlgButtonChecked(hDlg, IDC_IMPORT_DATA)    == BST_CHECKED )
						idd = IDD_MAIN_ADD_DAT2;
					else
					if( IsDlgButtonChecked(hDlg, IDC_IMPORT_DATADIR) == BST_CHECKED )
						idd = IDD_MAIN_ADD_DAT3;

					if( idd )
						PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddDat2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgDocs* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgDocs*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam = IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstrings paths;
				DWORD    flags  = PSWIZB_BACK;

				if( GetDocs(hDlg, paths) )
				{
					for( size_t p = 0; p < paths.size(); p++ )
					{
						if( SendDlgItemMessage(hDlg, IDC_PATHS, LB_FINDSTRINGEXACT, -1, (LPARAM)paths[p].c_str()) == LB_ERR )
						{
							SendDlgItemMessage(hDlg, IDC_PATHS, LB_ADDSTRING,        0, (LPARAM)paths[p].c_str());

							if( pData )
								pData->paths.push_back(paths[p]);
						}
					}

					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					int   nlist = SendDlgItemMessage(hDlg, IDC_PATHS, LB_GETCOUNT, 0, 0);
					bool  okay  = nlist != LB_ERR && nlist > 0;
					DWORD flags = PSWIZB_BACK | (okay ? PSWIZB_NEXT : 0);

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_DAT1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData && pData->paths.size() )
					{
						AddDocs(GetParent(pSHN->hdr.hwndFrom), pData->paths);
						SendDlgItemMessage(hDlg, IDC_PATHS, LB_RESETCONTENT, 0, 0);
						pData->paths.clear();
					}

					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddDat3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgDocs* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgDocs*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam = IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstrings paths;
				DWORD    flags  = PSWIZB_BACK;

				if( GetDocDirs(hDlg, paths) )
				{
					for( size_t p = 0; p < paths.size(); p++ )
					{
						if( SendDlgItemMessage(hDlg, IDC_PATHS, LB_FINDSTRINGEXACT, -1, (LPARAM)paths[p].c_str()) == LB_ERR )
						{
							SendDlgItemMessage(hDlg, IDC_PATHS, LB_ADDSTRING,        0, (LPARAM)paths[p].c_str());

							if( pData )
								pData->paths.push_back(paths[p]);
						}
					}

					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					int   nlist = SendDlgItemMessage(hDlg, IDC_PATHS, LB_GETCOUNT, 0, 0);
					bool  okay  = nlist != LB_ERR && nlist > 0;
					DWORD flags = PSWIZB_BACK | (okay ? PSWIZB_NEXT : 0);

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_DAT1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData && pData->paths.size() )
					{
						AddDocDirs(GetParent(pSHN->hdr.hwndFrom), pData->paths);
						SendDlgItemMessage(hDlg, IDC_PATHS, LB_RESETCONTENT, 0, 0);
						pData->paths.clear();
					}

					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK AddFnt1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgFont* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgFont*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam = IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstrings paths;
				DWORD    flags  = PSWIZB_BACK;

				if( GetFonts(hDlg, paths) )
				{
					for( size_t p = 0; p < paths.size(); p++ )
					{
						if( SendDlgItemMessage(hDlg, IDC_PATHS, LB_FINDSTRINGEXACT, -1, (LPARAM)paths[p].c_str()) == LB_ERR )
						{
							SendDlgItemMessage(hDlg, IDC_PATHS, LB_ADDSTRING,        0, (LPARAM)paths[p].c_str());

							if( pData )
								pData->paths.push_back(paths[p]);
						}
					}

					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					int   nlist = SendDlgItemMessage(hDlg, IDC_PATHS, LB_GETCOUNT, 0, 0);
					bool  okay  = nlist != LB_ERR && nlist > 0;
					DWORD flags = PSWIZB_BACK | (okay ? PSWIZB_NEXT : 0);

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData && pData->paths.size() )
					{
						AddFonts(GetParent(pSHN->hdr.hwndFrom), pData->paths);
						SendDlgItemMessage(hDlg, IDC_PATHS, LB_RESETCONTENT, 0, 0);
						pData->paths.clear();
					}

					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK NewPkg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_NEW;

			// set a "reasonable" length limit
			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 32, 0);

			if( pData )
			{
//				SetDlgItemText(hDlg, IDC_NAME, pData->name.c_str());
				dlg::SetCtlTxt(hDlg, IDC_NAME, pData->name);
			}
		}
		break;

	case WM_COMMAND:
		{
			if( pData && LOWORD(wParam) == IDC_NAME )
			{
				switch( HIWORD(wParam) )
				{
				case EN_UPDATE:
				case EN_CHANGE:
					{
						HWND   hName = GetDlgItem(hDlg, LOWORD(wParam));
						if(   !hName ) break;

						tstring name = main::GetWndText(hName);

						if( HIWORD(wParam) == EN_UPDATE )
						{
							size_t  pos;
							tstring bads = _T("\\/:*?\"<>|");
							tstring nbef = name;

							while( (pos  = name.find_first_of(bads)) != tstring::npos )
								name.replace(pos, 1, _T(""));

							if( name != nbef )
							{
								DWORD beg, end;
								SendDlgItemMessage(hDlg, LOWORD(wParam), EM_GETSEL, (WPARAM)&beg, (LPARAM)&end);
//								SetDlgItemText    (hDlg, LOWORD(wParam), name.c_str());
								dlg::SetCtlTxt    (hDlg, LOWORD(wParam), name);
								SendDlgItemMessage(hDlg, LOWORD(wParam), EM_SETSEL, (WPARAM) beg-1, (LPARAM) end-1);
							}
						}
						else
							pData->name = name;
					}
					break;
				}
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_NEXT);
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK NewPkg2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData     = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam    =  IDI_NEW;

//			int cmdID =  pData && pData->appDataIsoCmd ? pData->appDataIsoCmd : IDC_STANDARD;
			int cmdID =  IDC_STANDARD;

			CheckDlgButton(hDlg, cmdID, BST_CHECKED);

			if( pData )
				pData->appDataIsoCmd = cmdID;
		}
		break;

	case WM_COMMAND:
		{
			if( pData && HIWORD(wParam) == BN_CLICKED )
				pData->appDataIsoCmd = LOWORD(wParam);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZNEXT:
				{
					int idd = 0;

					if( IsDlgButtonChecked(hDlg, IDC_DEFAULT)  == BST_CHECKED )
						idd = IDD_MAIN_NEW_PKG4;
					else
					if( IsDlgButtonChecked(hDlg, IDC_STANDARD) == BST_CHECKED )
					{
						idd = IDD_MAIN_NEW_PKG5;

						if( pData )
							pData->appDataIsoCmd = IDC_BASIC;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_USERPROF) == BST_CHECKED )
						idd = IDD_MAIN_NEW_PKG4;
					else
					if( IsDlgButtonChecked(hDlg, IDC_ALLUSERS) == BST_CHECKED )
						idd = IDD_MAIN_NEW_PKG4;
					else
					if( IsDlgButtonChecked(hDlg, IDC_CDRIVE)   == BST_CHECKED )
						idd = IDD_MAIN_NEW_PKG4;

					if( idd )
					{
						if( pData )
							pData->prevPage = IDD_MAIN_NEW_PKG2;

						PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK NewPkg5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMIN, FALSE, 0);
			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMAX, FALSE, 4);
		}
		break;

	case WM_HSCROLL:
		{
			int level = SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_GETPOS, 0, 0);

			if( pData )
			{
				switch( level )
				{
				case 0:  pData->appDataIsoCmd = IDC_NONE;    pData->appDataIgnCmd = IDC_NONE;    break;
				case 1:  pData->appDataIsoCmd = IDC_BASIC;   pData->appDataIgnCmd = IDC_NONE;    break;
				case 2:  pData->appDataIsoCmd = IDC_BASIC;   pData->appDataIgnCmd = IDC_SANDBOX; break;
				case 3:  pData->appDataIsoCmd = IDC_SANDBOX; pData->appDataIgnCmd = IDC_NONE;    break;
				case 4:  pData->appDataIsoCmd = IDC_SANDBOX; pData->appDataIgnCmd = IDC_SANDBOX; break;
				default: pData->appDataIsoCmd = IDC_DEFAULT; pData->appDataIgnCmd = IDC_DEFAULT; break;
				}
			}

			tstring type  = _T("Unknown");
			tstring text  = main::LoadText(_T("The isolation level has not been specified yet."));
			tstring textd = main::LoadText(_T("Most changes are stored portably."));
			tstring text0 = main::LoadText(_T("No changes are stored portably."));
			tstring text1 = main::LoadText(_T("App Data, Program Files, System, and Windows changes are stored portably."));
			tstring text2 = main::LoadText(_T("Almost all changes are stored portably."));
			tstring text3 = main::LoadText(_T("All system folder's contents are visible."));
			tstring text4 = main::LoadText(_T("The Program Files system folder's contents are not visible."));

			switch( level )
			{
			case -1: type = _T("Default");    text = text  + _T(" ") + textd; break;
			case  0: type = _T("None");       text = text0 + _T(" ") + text3; break;
			case  1: type = _T("Basic");      text = text1 + _T(" ") + text3; break;
			case  2: type = _T("Basic Plus"); text = text1 + _T(" ") + text4; break;
			case  3: type = _T("Restricted"); text = text2 + _T(" ") + text3; break;
			case  4: type = _T("Sandbox");    text = text2 + _T(" ") + text4; break;
			}

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);

			type = main::LoadText(type);

//			SetDlgItemText(hDlg, IDC_TYPE,  type.c_str());
//			SetDlgItemText(hDlg, IDC_TEXT1, text.c_str());
			dlg::SetCtlTxt(hDlg, IDC_TYPE,  type);
			dlg::SetCtlTxt(hDlg, IDC_TEXT1, text);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);

					int isoID =  pData && pData->appDataIsoCmd ? pData->appDataIsoCmd : IDC_BASIC;
					int ignID =  pData && pData->appDataIgnCmd ? pData->appDataIgnCmd : IDC_NONE;
					int level = -1;

					if( pData )
					{
						pData->appDataIsoCmd = isoID;
						pData->appDataIgnCmd = ignID;
					}

					switch( pData->appDataIsoCmd )
					{
					case IDC_NONE:    level = 0; break;
					case IDC_BASIC:   level = 1; break;
					case IDC_SANDBOX: level = 3; break;
					}

					if( level >= 0 && pData->appDataIgnCmd == IDC_SANDBOX )
						level++;

					SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);
					SendMessage(hDlg, WM_HSCROLL, 0, 0);
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK NewPkg6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMIN, FALSE, 0);
			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMAX, FALSE, 4);
		}
		break;

	case WM_HSCROLL:
		{
			int level = SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_GETPOS, 0, 0);

			if( pData )
			{
				switch( level )
				{
				case 0:  pData->usrDataIsoCmd = IDC_NONE;    pData->usrDataIgnCmd = IDC_NONE;    break;
				case 1:  pData->usrDataIsoCmd = IDC_BASIC;   pData->usrDataIgnCmd = IDC_NONE;    break;
				case 2:  pData->usrDataIsoCmd = IDC_BASIC;   pData->usrDataIgnCmd = IDC_SANDBOX; break;
				case 3:  pData->usrDataIsoCmd = IDC_SANDBOX; pData->usrDataIgnCmd = IDC_NONE;    break;
				case 4:  pData->usrDataIsoCmd = IDC_SANDBOX; pData->usrDataIgnCmd = IDC_SANDBOX; break;
				default: pData->usrDataIsoCmd = IDC_DEFAULT; pData->usrDataIgnCmd = IDC_DEFAULT; break;
				}
			}

			tstring type  = _T("Unknown");
			tstring text  = main::LoadText(_T("The isolation level has not been specified yet."));
			tstring textd = main::LoadText(_T("Most changes are stored portably."));
			tstring text0 = main::LoadText(_T("No changes are stored portably."));
			tstring text1 = main::LoadText(_T("Documents changes are stored portably."));
			tstring text2 = main::LoadText(_T("Almost all changes are stored portably."));
			tstring text3 = main::LoadText(_T("All system folder's contents are visible."));
			tstring text4 = main::LoadText(_T("The Documents system folder's contents are not visible."));

			switch( level )
			{
			case -1: type = _T("Default");    text = text  + _T(" ") + textd; break;
			case  0: type = _T("None");       text = text0 + _T(" ") + text3; break;
			case  1: type = _T("Basic");      text = text1 + _T(" ") + text3; break;
			case  2: type = _T("Basic Plus"); text = text1 + _T(" ") + text4; break;
			case  3: type = _T("Restricted"); text = text2 + _T(" ") + text3; break;
			case  4: type = _T("Sandbox");    text = text2 + _T(" ") + text4; break;
			}

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);

			type = main::LoadText(type);

//			SetDlgItemText(hDlg, IDC_TYPE,  type.c_str());
//			SetDlgItemText(hDlg, IDC_TEXT1, text.c_str());
			dlg::SetCtlTxt(hDlg, IDC_TYPE,  type);
			dlg::SetCtlTxt(hDlg, IDC_TEXT1, text);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);

					int isoID =  pData && pData->usrDataIsoCmd ? pData->usrDataIsoCmd : IDC_NONE;
					int ignID =  pData && pData->usrDataIgnCmd ? pData->usrDataIgnCmd : IDC_NONE;
					int level = -1;

					if( pData )
					{
						pData->usrDataIsoCmd = isoID;
						pData->usrDataIgnCmd = ignID;
					}

					switch( pData->usrDataIsoCmd )
					{
					case IDC_NONE:    level = 0; break;
					case IDC_BASIC:   level = 1; break;
					case IDC_SANDBOX: level = 3; break;
					}

					if( level >= 0 && pData->usrDataIgnCmd == IDC_SANDBOX )
						level++;

					SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);
					SendMessage(hDlg, WM_HSCROLL, 0, 0);
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
						pData->prevPage = IDD_MAIN_NEW_PKG6;
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}
/*
// ----------------------------------------------------------------------------
BOOL CALLBACK NewPkg3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData     = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam    =  IDI_NEW;

			int cmdID =  pData && pData->usrDataIsoCmd ? pData->usrDataIsoCmd : IDC_NONE;

			CheckDlgButton(hDlg, cmdID, BST_CHECKED);

			if( pData )
				pData->usrDataIsoCmd = cmdID;
		}
		break;

	case WM_COMMAND:
		{
			if( pData && HIWORD(wParam) == BN_CLICKED )
				pData->usrDataIsoCmd = LOWORD(wParam);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}*/

// ----------------------------------------------------------------------------
BOOL CALLBACK NewPkg4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_NEW;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
					if( !pData ) break;

					tstring text1    = _T("");
					tstring text2    = _T("");
					tstring text3    = _T("");
					tstring text4    = _T("");
					tstring prefx    = _T("o ");
					tstring unknown  = _T("Nothing specified");
					tstring name     =  pData->name.size() ? pData->name : unknown;
					tstring pkgLevel =  unknown;
					tstring appLevel =  unknown;
					tstring usrLevel =  unknown;
					tstring usrStore =  unknown;
					bool    appign   =  pData->appDataIgnCmd == IDC_SANDBOX;
					bool    usrign   =  pData->usrDataIgnCmd == IDC_SANDBOX;
					bool    standard =  pData->appDataIsoCmd == IDC_NONE  ||
										pData->appDataIsoCmd == IDC_BASIC ||
										pData->appDataIsoCmd == IDC_SANDBOX;

					if( standard )
					{
						pkgLevel = _T("Standard");

						switch( pData->appDataIsoCmd )
						{
						case IDC_NONE:    appLevel = appign ? _T("None")       : _T("None");       break;
						case IDC_BASIC:   appLevel = appign ? _T("Basic Plus") : _T("Basic");      break;
						case IDC_SANDBOX: appLevel = appign ? _T("Sandbox")    : _T("Restricted"); break;
						}

						switch( pData->usrDataIsoCmd )
						{
						case IDC_NONE:    usrLevel = usrign ? _T("None")       : _T("None");       break;
						case IDC_BASIC:   usrLevel = usrign ? _T("Basic Plus") : _T("Basic");      break;
						case IDC_SANDBOX: usrLevel = usrign ? _T("Sandbox")    : _T("Restricted"); break;
						}

						if( appLevel != unknown )
							appLevel  = _T("\"") + appLevel + _T("\"");

						if( usrLevel != unknown )
							usrLevel  = _T("\"") + usrLevel + _T("\"");

						text3 = appLevel + _T(" for its app isolation method");
						text4 = usrLevel + _T(" for its user data isolation method");
					}
					else
					{
						switch( pData->appDataIsoCmd )
						{
						case IDC_DEFAULT:  pkgLevel = _T("Default");            break;
						case IDC_USERPROF: pkgLevel = _T("User Profile");       break;
						case IDC_ALLUSERS: pkgLevel = _T("All Users Profiles"); break;
						case IDC_CDRIVE:   pkgLevel = _T("C Drive");            break;
						}

						switch( pData->appDataIsoCmd )
						{
						case IDC_DEFAULT:  text3 = _T("Non-system app data is stored portably"); break;
						case IDC_USERPROF: text3 = _T("Most app data is stored portably, regardless of type"); break;
						case IDC_ALLUSERS: text3 = _T("Most app data is stored portably, regardless of type or user"); break;
						case IDC_CDRIVE:   text3 = _T("All C: drive app data is stored portably"); break;
						}

						switch( pData->appDataIsoCmd )
						{
						case IDC_DEFAULT:  text4 = _T("Non-system user data is stored portably"); break;
						case IDC_USERPROF: text4 = _T("Most user data is stored portably, regardless of type"); break;
						case IDC_ALLUSERS: text4 = _T("Most user data is stored portably, regardless of type or user"); break;
						case IDC_CDRIVE:   text4 = _T("All C: drive user data is stored portably"); break;
						}
					}

					if( name != unknown )
						name  = _T("\"") + name  + _T("\"");

					if( pkgLevel != unknown )
						pkgLevel  = _T("\"") + pkgLevel  + _T("\"");

					text1 = prefx + name     + _T(" for its name");
					text2 = prefx + pkgLevel + _T(" for its package portability");
					text3 = prefx + text3;
					text4 = prefx + text4;

//					SetDlgItemText(hDlg, IDC_TEXT1, text1.c_str());
//					SetDlgItemText(hDlg, IDC_TEXT2, text2.c_str());
//					SetDlgItemText(hDlg, IDC_TEXT3, text3.c_str());
//					SetDlgItemText(hDlg, IDC_TEXT4, text4.c_str());
					dlg::SetCtlTxt(hDlg, IDC_TEXT1, text1);
					dlg::SetCtlTxt(hDlg, IDC_TEXT2, text2);
					dlg::SetCtlTxt(hDlg, IDC_TEXT3, text3);
					dlg::SetCtlTxt(hDlg, IDC_TEXT4, text4);
				}
				break;


			case PSN_WIZBACK:
				{
					if( pData )
					{
						PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, pData->prevPage);
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						return TRUE;
					}
				}
				break;

			case PSN_WIZNEXT:
				{
					NewPkg(GetParent(pSHN->hdr.hwndFrom), false, pData->appDataIsoCmd, pData->appDataIgnCmd, pData->usrDataIsoCmd, pData->usrDataIgnCmd, false, pData->name.c_str());

					// reset so the wizard's parent doesn't try to recreate the new package

					if( pData )
					{
						pData->appDataIsoCmd =  0;
						pData->name          = _T("");
					}
				}
				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK WizardDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HFONT  hHeadFont  = NULL;
	static HBRUSH hIconBrush = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			SetWindowLong(hDlg, GWL_ID, (UINT)(((PROPSHEETPAGE*)lParam)->pszTemplate));

			if( hHeadFont == NULL )
			{
				LOGFONT lf;

				GetObject((HFONT)SendDlgItemMessage(hDlg, IDC_HEAD_TXT1, WM_GETFONT, 0, 0), sizeof(lf), &lf);

				lf.lfWeight = FW_BOLD;
				hHeadFont   = CreateFontIndirect(&lf);
			}

			if( hIconBrush == NULL )
				hIconBrush  = CreateSolidBrush(RGB(166, 202, 240));

			HICON hIcon = gfx::LoadIcon(gRuntime.hModule, wParam);

			SendDlgItemMessage(hDlg, IDC_INSTALL_ICON, STM_SETICON, (WPARAM)hIcon, 0);

			// all of the following is to account for a width resizing made by the property
			// sheet api function, to all of its property page dialog box child windows

			HWND hHdr1 = GetDlgItem(hDlg, IDC_WIZHEAD1);
			HWND hHdr2 = GetDlgItem(hDlg, IDC_WIZHEAD2);
			int  width = GetSystemMetrics(SM_CXSIZEFRAME)*2 + GetSystemMetrics(SM_CXBORDER)*2;

			RECT rc, rb, rl;
			GetClientRect(hDlg,  &rc);
			GetWindowRect(hHdr1, &rb);
			GetWindowRect(hHdr2, &rl);

			MapWindowPoints(NULL, hDlg, (POINT*)&rb, 2);
			MapWindowPoints(NULL, hDlg, (POINT*)&rl, 2);

			width += rc.right - rc.left;

			MoveWindow(hHdr1, rb.left, rb.top, width, rb.bottom-rb.top, TRUE);
			MoveWindow(hHdr2, rl.left, rl.top, width, rl.bottom-rl.top, TRUE);

			hDlg = GetParent(hDlg);

			dlg::Init(hDlg);
		}
		break;

	case WM_CTLCOLORSTATIC:
		{
			int ctrlID =  GetDlgCtrlID((HWND)lParam);

			if( ctrlID == IDC_INSTALL_ICON )
			{
				return (BOOL)hIconBrush;
			}
			else
			if( ctrlID == IDC_HEAD_TXT1 )
			{
				SelectObject((HDC)wParam, hHeadFont);
			}

			if( ctrlID == IDC_HEAD_TXT1 || ctrlID == IDC_HEAD_TXT2 )
			{
				SetBkMode((HDC)wParam, TRANSPARENT);
				SetTextColor((HDC)wParam, RGB(0, 0, 0));

				return (BOOL)GetStockObject(NULL_BRUSH);
			}
		}
		break;

	case WM_NOTIFY:
		{
			BOOL        ret  =  FALSE;
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_HELP:
				{
				}
				break;

			case PSN_WIZFINISH:
				{
					PropSheet_Apply(pSHN->hdr.hwndFrom);
				}
				break;
			}
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDOK:
					case IDCANCEL:
						{
							if( hHeadFont )
							{
								DeleteObject(hHeadFont);
								hHeadFont  = NULL;
							}

							if( hIconBrush )
							{
								DeleteObject(hIconBrush);
								hIconBrush = NULL;
							}

							return FALSE;
						}
						break;
					}
				}
				break;
			}
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK BasicDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = TRUE;
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDOK:
					case IDCANCEL:
						EndDialog(hDlg, LOWORD(wParam));
						break;
					}
				}
				break;
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
int CALLBACK PropSheetProc(HWND hDlg, UINT uMsg, LPARAM lParam)
{
	dlg::Init(hDlg);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HDWP SetWindowPos(HDWP& hDWP, HWND hWnd, HWND hAft, int x, int y, int w, int h, UINT flags)
{
	if( hDWP )
		hDWP = DeferWindowPos(hDWP, hWnd, hAft, x, y, w, h, flags);
	else
		SetWindowPos(hWnd, hAft, x, y, w, h, flags);

	return hDWP;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
uint ErrorMsg(HWND hDlg, ctstring& txt, ctstring& add, uint type)
{
	tstring msg  = main::LoadText(txt);
	msg         += add.size() ? (_T("\n\n") + main::LoadText(add)) : _T("");
	tstring ttl  = gRuntime.apptitl;
	type        |= MB_SETFOREGROUND;

	return  MessageBox(hDlg, msg.c_str(), ttl.c_str(), type);
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT RetWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{

	WNDPROC wndProc = (WNDPROC)GetProp(hWnd, _T("OldWndProc"));
	return  CallWindowProc(wndProc, hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
void SetWndProc(HWND hWnd, WNDPROC pProc)
{
	SetProp(hWnd, _T("OldWndProc"), (HANDLE)SetWindowLong(hWnd, GWL_WNDPROC, (LONG)pProc));
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK SetTextModeProc(HWND hWnd, LPARAM lParam)
{
	EnumChildWindows(hWnd, SetTextModeProc, lParam);
	main::SetWndText(hWnd);

	InvalidateRect(hWnd, NULL, TRUE);

	return TRUE;
}

// ----------------------------------------------------------------------------
void SetTextModeText(ctstring& textMode, ctstring& locale, bool apply)
{
	tstring configPath = gRuntime.profile;
	tstring stringSect = JPEAPPNM + textMode + _T("StringText");
	tstring localeSect = JPEAPPNM + textMode + _T("LocaleText");
	tstring helperSect = JPEAPPNM + textMode + _T("HelperText");

	tstring localePath = gRuntime.dir + _T("\\Toolbox\\Locales\\") + locale + _T(".cfg");

	if( !path::Exists(localePath) )
	{
		localePath = gRuntime.dir + _T("\\Toolbox\\Locales\\") + _T("en-US") + _T(".cfg");

		if( !path::Exists(localePath) )
			localePath = gRuntime.profile;
	}

	configPath = localePath;

	main::GetIniSectVals(stringSect.c_str(), NULL, 0, configPath.c_str(), gStrings);
	main::GetIniSectVals(localeSect.c_str(), NULL, 0, configPath.c_str(), gLocales);
	main::GetIniSectVals(helperSect.c_str(), NULL, 0, configPath.c_str(), gHelpers);

#ifdef _DEBUG
	size_t ss = gStrings.size();
	size_t sl = gLocales.size();
	size_t sh = gHelpers.size();
#endif

	if( apply )
		EnumThreadWindows(GetCurrentThreadId(), SetTextModeProc, NULL);
}

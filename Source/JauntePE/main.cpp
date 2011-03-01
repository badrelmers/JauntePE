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
#include "version.h"
#include "config.h"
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
#pragma  comment(lib,    "delayimp")
#pragma  comment(linker, "/DELAYLOAD:comdlg32.dll")
#pragma  comment(linker, "/DELAYLOAD:uxtheme.dll")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dlg
{
	void Init    (HWND hDlg);;
	void BtnCheck(HWND hDlg, UINT ctrl, bool* check);
	void BtnCheck(HWND hDlg, UINT ctrl, BYTE* check);
	bool BtnCheck(HWND hDlg, UINT ctrl);
	RECT CtlPos  (HWND hDlg, UINT ctrl);
	void SetIcon (HWND hDlg, UINT icoID);
	void SndClick(HWND hDlg, UINT ctrl);
};

namespace gfx
{
	HICON LoadIcon(UINT    resID);
	HICON LoadIcon(LPCTSTR path);
	HICON LoadIcon(UINT    rgbID, UINT alfID, int      bkgndColorIndex);
	HICON LoadIcon(UINT    rgbID, UINT alfID, COLORREF rgbbg);
};

namespace locale
{
	LANGID  GetLangID(ctstring& locale);
	tstring GetLanguage(bool english, bool localized, bool native);
	tstring GetLanguage(LANGID langID, bool english, bool localized, bool native);
	tstring GetLocale();
//	tstring GetLocaleStrings();
	tstring GetLocale(LANGID langID);
};

#define IDC_CONTENTS     32765
#define IDC_TOOLBAR      32766
#define IDC_STATUSBAR    32767

#define WM_APP_COMMAND  (WM_APP+1)
#define WM_APP_LVRENAME (WM_APP+2)

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void    PagesChg(HWND hDlg, UINT btnID);
void    ErrorMsg(HWND hDlg, ctstring& txt, ctstring& add);

LRESULT RetWndProc(HWND hWnd, UINT    uMsg, WPARAM wParam, LPARAM lParam);
void    SetWndProc(HWND hWnd, WNDPROC pProc);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void    LoadProps(props& _props, bool all);
void    StorProps(props& _props);

void    SetTextModeText(ctstring& textMode, ctstring& locale, bool apply);
BOOL    CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

#define PAGECTRLID      _T("PageCtrlID")
#define SCROLLBTNPUSHED _T("ScrollBtnPushed")

props    gProps;
runtime  gRuntime;
tstrings gWndTxts;
tstrings gMnuItms;
keyvals  gStrings;
keyvals  gLocales;
keyvals  gHelpers;

std::list<HWND> gDlgs;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR cmdLine, int showCmd)
{
	InitCommonControls();

	tchar modpth[MAX_PATH], moddrv[_MAX_DRIVE], moddir[_MAX_DIR], modfnm[_MAX_FNAME], modext[_MAX_EXT], modexe[MAX_PATH];

	GetModuleFileName(NULL, modpth, SIZEOF(modpth));

	string::split(modpth, moddrv, moddir, modfnm, modext);

	_tcscpy(modexe, modfnm);
	_tcscat(modexe, modext);

	gRuntime.hModule =  GetModuleHandle(NULL);
	gRuntime.appname =  JPEAPPNM;

	gRuntime.apptitl =  gRuntime.appname;
	gRuntime.profIni = _T("JauntePE.cfg");
	gRuntime.pkgsz64 =  0;

	HWND    hMine    =  FindWindow(_T("#32770"), gRuntime.apptitl.c_str());
	tstring muname   =  gRuntime.appname + _T("_OneInstance");
	HANDLE  hMutex   =  CreateMutex(NULL, TRUE, muname.c_str());
	bool    twoinst  =  hMutex && GetLastError() == ERROR_ALREADY_EXISTS;

	if( !hMine && twoinst )
	{
		CloseHandle(hMutex);

		tstring text;
		HWND    hDBox = NULL;

		while(  hDBox = FindWindowEx(NULL, hDBox, _T("#32770"), NULL) )
		{
			text = main::GetWndText(hDBox);

			if( text.find(gRuntime.apptitl) != tstring::npos )
			{
				hMine = hDBox;
				break;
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

//#ifdef _DEBUG
//	tstring locales  = locale::GetLocaleStrings();
//
//	MessageBox(NULL, locales.c_str(), _T("Locales"), MB_OK);
//#endif

	SetCurrentDirectory(gRuntime.dir.c_str());

	LoadProps(gProps, true);

//	DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW), NULL, MainNewDlgProc, NULL);

	MSG    msg;
	HWND   hDlg   = CreateDialogParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW), NULL, MainNewDlgProc, NULL);
	HACCEL hAccel = LoadAccelerators (gRuntime.hModule, MAKEINTRESOURCE(IDR_ACCEL));

	if( hDlg )
	{
		bool xlate;
		HWND hFocus;
/*		HWND hApps     = GetDlgItem(hDlg, IDC_APPS);
		HWND hContents = GetDlgItem(hDlg, IDC_CONTENTS);
		HWND hSettings = GetDlgItem(hDlg, IDC_SETTINGS);
		HWND hTabs     = GetDlgItem(hDlg, IDC_TABS);
		HWND hTBar     = GetDlgItem(hDlg, IDC_TOOLBAR);*/

		while( GetMessage(&msg, NULL, NULL, NULL) )
		{
			hFocus = GetFocus();
/*			xlate  = hFocus == hDlg      || hFocus == hApps || hFocus == hContents ||
					 hFocus == hSettings || hFocus == hTabs || hFocus == hTBar;*/
			xlate  = hFocus == hDlg || GetParent(hFocus) == hDlg;

//			if( !(GetActiveWindow() == hDlg && TranslateAccelerator(hDlg, hAccel, &msg)) )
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
		return name == p.name && apath == p.apath && parms == p.parms && paths == p.paths &&
			   priority == p.priority && wtype == p.wtype && ltype == p.ltype && vers == p.vers;
	}

	bool operator !=(const pkgLauncher& p) const
	{
		return name != p.name || apath != p.apath || parms != p.parms || paths != p.paths ||
			   priority != p.priority || wtype != p.wtype || ltype != p.ltype || vers != p.vers;
	}

	tstring name;
	tstring apath; // same as pkgApp::path
	tstring parms;
	tstring paths;
	int     priority;
	int     wtype;
	int     ltype; // same as pkgApp::type
	int     vers;
};

// ----------------------------------------------------------------------------
struct runAppData
{
	HWND    hDlg;    // the app's main window
	HWND    hFocus;  // the window the popup message window sets as its parent
	HWND    hMsg;    // the popup message window
	tstring launch;  // path to the app launcher to run
	tstring cmdline; // parameters passed to the app launcher
	bool    unpkgd;  // true if the launcher is in the working storage folder
	bool    quit;    // app sets this to true to terminate the running apps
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
#define CURPACKAGVERS   1
#define CURLAUNCHVERS   1

#define LV_FANCY_DRAW
#define LV_FANCY_HEADER 0x0001
#define LV_FANCY_BOLD   0x0002
#define LV_FANCY_ERROR  0x0004
#define LV_FANCY_EDIT   0x0008

#define SetDlgItemPath  PathSetDlgItemPath

// ----------------------------------------------------------------------------
void  MainInit(HWND hDlg);
BOOL  MainCommand(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl);
BOOL  MainNotify(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL  MainNotifyApps(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL  MainNotifyContents(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL  MainNotifySettings(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
void  MainUpdateLocale(HWND hDlg);
void  AddApp(HWND hDlg, int ans, LPCTSTR apppath);
void  AddAppsList(HWND hDlg, ctstring& path, int group);
bool  AddDocs(HWND hDlg, ctstrings& paths);
bool  AddDocDirs(HWND hDlg, tstrings& paths);
bool  AddFonts(HWND hDlg, ctstrings& paths);
bool  AddLauncher(HWND hDlg, ctstring& path, bool installer, bool packaged, bool nooverride, tstring& jplRetPath);
void  AddRecent(ctstring& path);
void  ChgLauncher(ctstring& jplfrpath, ctstring& jpltopath, ctstring& appexpath, ctstring& name, bool install, bool nooverride);
void  ChgLauncherName(ctstring& launchpath, ctstring& name);
bool  ClearWork(HWND hDlg, bool save, int appDataIsoCmd=0, int appDataIgnCmd=0, int usrDataIsoCmd=0, int usrDataIgnCmd=0);
bool  CopyDroppedFiles(HWND hList, HDROP hDrop);
bool  ExtractZip(HWND hDlg, ctstring& path);
bool  GetAppInPkg(HWND hDlg, tstring& path);
bool  GetAppInstall(HWND hDlg, tstring& path, bool& iszip);
bool  GetAppOutPkg(HWND hDlg, tstring& path);
bool  GetDocs(HWND hDlg, tstrings& paths);
bool  GetDocDirs(HWND hDlg, tstrings& paths);
bool  GetFonts(HWND hDlg, tstrings& paths);
bool  GetLauncherCfg(ctstring& lpth, pkgLauncher& settings);
bool  GetLauncherCfg(ctstring& lpth, int& type, int& vers, tstring& apth);
int64 GetPkgsSize(HWND hDlg, bool show);
bool  MergeCfg(ctstring& fromCfg, ctstring& toCfg);
void  NewPkg(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd, bool addapp, LPCTSTR name);
bool  NewWorkSetup(int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd);
void  RemoveRecent(ctstring& path);
void  RunApp(HWND hDlg, HWND hFocus, int item, ctstring& cmdline);
bool  RunAppWatch(runAppData& rad);
bool  RunAppWatchJob(HWND hDlg, HWND hMsg, ctstring& launch, ctstring& cmdline, bool unpkgd, const bool& quit);
bool  SavePkg(HWND hDlg, ctstring& wrkdir, ctstring& pkgdir, bool dellaunchs);
bool  SavePkgAs(HWND hDlg, ctstring& wrkdir);
bool  SavePkgPrompted(HWND hDlg, ctstring& wrkdir);
int   SelApp(HWND hDlg, ctstring& path);
void  SelApp(HWND hDlg, int item);
void  SetAppsList(HWND hDlg, LPCTSTR path=NULL, LPCTSTR name=NULL);
void  SetCfgsList(HWND hDlg, int tab=-1, bool szonly=false);
void  SetHelpText(HWND hDlg, int id);
bool  SetLauncherCfg(HWND hDlg, ctstring& lpth, const pkgLauncher& settings, tstring& jplRetPath);
void  SetRecentsMenu(HMENU hPopup);
void  SetTitle(HWND hDlg, bool chgd);
void  SetWFSCurr(ctstring& path);

// ----------------------------------------------------------------------------
HANDLE ghPFSDirChgs = NULL;
DWORD  WINAPI PFSDirChngsFunc(LPVOID pParam);
DWORD  WINAPI RunAppWatchFunc(LPVOID pParam);

LRESULT CALLBACK AppsListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DataListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL CALLBACK AboutDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK LaunchDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK PrefsDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK RunAppDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL CALLBACK AddBeg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddAp31DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddDat1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddDat2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddDat3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddFnt1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL CALLBACK NewPkg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL CALLBACK WizardDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK BasicDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
int  CALLBACK PropSheetProc (HWND hDlg, UINT uMsg, LPARAM lParam);

// ----------------------------------------------------------------------------
//JPEBrowser gJPEBrowser;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret =  FALSE;

	if( uMsg == WM_INITDIALOG )
	{
		GetPkgsSize(hDlg, false);
		MainInit(hDlg);

		dlg::Init(NULL);
		dlg::SetIcon(hDlg, IDI_MAIN);

		SetTimer(hDlg, 0, 1000, NULL);

		ret = TRUE;

		if( !main::IsNTBased() || !main::Is2KPlus() )
		{
			ErrorMsg (hDlg, JPEAPPNM _T(" 0.6.0 only supports MS Windows 2000 or newer."), _T(""));
//			EndDialog(hDlg, IDCANCEL);
			DestroyWindow(hDlg);
		}

//		gJPEBrowser.ShowBrowser(hDlg);

		{
			DWORD tid;
			ghPFSDirChgs = CreateEvent(NULL, TRUE, FALSE, JPEAPPNM _T("PFSDirChgs"));
			CloseHandle(CreateThread(NULL, 0, PFSDirChngsFunc, hDlg, 0, &tid));
		}
	}
	else
	if( uMsg == WM_DESTROY )
	{
//		gJPEBrowser.CloseBrowser();
		PostQuitMessage(0);
		KillTimer(hDlg, 0);
	}
/*	else
	if( uMsg == WM_HELP )
	{
		ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
	}*/
	else
	if( uMsg == WM_SETTINGCHANGE )
	{
		ListView_SetBkColor(GetDlgItem(hDlg, IDC_SETTINGS),
							GetSysColor(main::IsAppThemed() ? COLOR_WINDOW : COLOR_3DFACE));
	}
	else
	if( uMsg == WM_TIMER )
	{
		KillTimer(hDlg, 0);

		UINT  delta   = 5000;
		int64 pkgsz64 = GetPkgsSize(hDlg, false);

		if( gRuntime.pkgsz64 != pkgsz64 )
		{
			SetCfgsList(hDlg, 0, true);
			delta = 1000;
		}

		SetTimer(hDlg, 0, delta, NULL);
	}
	else
	if( uMsg == WM_MOUSEMOVE )
	{
		SetHelpText(hDlg, 0);
	}
	else
	if( uMsg == WM_COMMAND )
	{
		ret  =  MainCommand(hDlg, HIWORD(wParam), LOWORD(wParam), (HWND)lParam);
	}
	else
	if( uMsg == WM_SYSCOMMAND )
	{
		if( wParam == SC_CLOSE )
			ret    =  MainCommand(hDlg, 0, ID_APP_EXIT, 0);
	}
	else
	if( uMsg == WM_NOTIFY )
	{
		LPNMHDR pNMH = (LPNMHDR)lParam;
		ret = MainNotify(hDlg, pNMH->code, pNMH->idFrom, pNMH->hwndFrom, pNMH);
	}
	else
	if( uMsg == WM_INITMENU )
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
	else
	if( uMsg == WM_INITMENUPOPUP )
	{
		main::LoadText((HMENU)wParam);
	}
	else
	if( uMsg == WM_MENUSELECT )
	{
		bool popup = (HIWORD(wParam) & MF_POPUP) == MF_POPUP;
		SetHelpText(hDlg, popup ? 0 : LOWORD(wParam));
	}
	else
	if( uMsg == WM_APP_COMMAND ) // misc. sub-commands due to a toolbar dropdown menu item selection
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

				if( !ClearWork(hDlg, true) ) break;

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
				SetTitle   (hDlg, false);
			}
			break;

//		case IDC_FILE_ADD_APP:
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
	else
	if( uMsg == WM_APP_LVRENAME ) // begin label editing on a list view item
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

	return ret;
}

// ----------------------------------------------------------------------------
void MainInit(HWND hDlg)
{
	tstring     uzdll =   gRuntime.dir + _T("\\Runtime\\unzip32.dll");
	LoadLibrary(uzdll.c_str());

	RECT       cr;
	SHFILEINFO sfi;
	HMENU      hMenu  =   GetMenu(hDlg);
	HWND       hApps  =   GetDlgItem(hDlg, IDC_APPS);
	HWND       hTabs  =   GetDlgItem(hDlg, IDC_TABS);
	HWND       hCfgs  =   GetDlgItem(hDlg, IDC_SETTINGS);
	UINT       color  =   main::IsXPPlus() ? ILC_COLOR32 : ILC_COLOR24;
	HIMAGELIST hILAP  =   ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HIMAGELIST hILDA  =  (HIMAGELIST)SHGetFileInfo(_T("C:\\"), 0, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_SYSICONINDEX);
	HIMAGELIST hILTB  =   ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HWND       hData  =   CreateWindowEx(WS_EX_ACCEPTFILES, WC_LISTVIEW, NULL, LVS_AUTOARRANGE | LVS_EDITLABELS | LVS_ICON | LVS_SHAREIMAGELISTS | LVS_SORTASCENDING | WS_BORDER | WS_CHILD | WS_TABSTOP, 0, 0, 0, 0, hDlg, (HMENU)IDC_CONTENTS, gRuntime.hModule, NULL);
	HWND       hTBar  =   CreateWindowEx(0, TOOLBARCLASSNAME, NULL, CCS_NODIVIDER | CCS_NOPARENTALIGN | CCS_NORESIZE | TBSTYLE_FLAT | WS_CHILD | WS_TABSTOP | WS_VISIBLE, 4, 4, 208, 62, hDlg, (HMENU)IDC_TOOLBAR, gRuntime.hModule, NULL);
	HWND       hSBar  =   CreateWindowEx(0, STATUSCLASSNAME, NULL, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hDlg, (HMENU)IDC_STATUSBAR, gRuntime.hModule, NULL);

	static TCITEM         tci1     = { TCIF_TEXT, 0,  0, _T("Package"),          0, 0, 0 };
	static TCITEM         tci2     = { TCIF_TEXT, 0,  0, _T("Launcher"),         0, 0, 0 };
	static TCITEM         tci3     = { TCIF_TEXT, 0,  0, _T("Package Contents"), 0, 0, 0 };
	static LVCOLUMN       lvc      = { LVCF_SUBITEM,  0, 0, 0, 0, 0, 0,  0 };
	static LVGROUP        lvg1     = { sizeof(lvg1),  LVGF_ALIGN | LVGF_GROUPID | LVGF_HEADER | LVGF_STATE, L"Available Launchers",    0, NULL, 0, 0, LVGS_NORMAL, LVGS_NORMAL, LVGA_HEADER_LEFT };
	static LVGROUP        lvg2     = { sizeof(lvg2),  LVGF_ALIGN | LVGF_GROUPID | LVGF_HEADER | LVGF_STATE, L"New/Modified Launchers", 0, NULL, 0, 1, LVGS_NORMAL, LVGS_NORMAL, LVGA_HEADER_LEFT };
	static LVTILEVIEWINFO lvtvi    = { sizeof(lvtvi), LVTVIM_TILESIZE | LVTVIM_COLUMNS | LVTVIM_LABELMARGIN, LVTVIF_AUTOSIZE, 100, 1, 0, 0, 100, 100 };
	static int            tbIcos[] = { IDI_NEW,          IDI_OPEN,         IDI_INSTALL,      IDI_RUN };
//	static int            tbCmds[] = { IDC_FILE_NEW,     IDC_FILE_OPEN,    IDC_FILE_ADD_APP, IDC_FILE_RUN_APP };
	static int            tbCmds[] = { IDC_FILE_NEW,     IDC_FILE_OPEN,    IDC_EDIT_ADD,     IDC_FILE_RUN_APP };
	static LPCTSTR        tbStrs[] = { _T("&New"),       _T("&Open"),      _T("&Add"),       _T("&Run") };
	static BYTE           tbTyps[] = { TBSTYLE_DROPDOWN, TBSTYLE_DROPDOWN, TBSTYLE_DROPDOWN, 0 };
	static TBBUTTON       tbBtns[3]; // only new, open, and add for now
	static tstring        tbTxts[SIZEOF(tbBtns)];

	main::LoadText(hMenu);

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
		HWND hTTip = TabCtrl_GetToolTips(hTabs);

		if( hTTip )
		{
			SendMessage(hTTip, TTM_SETDELAYTIME, TTDT_INITIAL, MAKELPARAM(0,      0));
			SendMessage(hTTip, TTM_SETDELAYTIME, TTDT_AUTOPOP, MAKELPARAM(0xFFFF, 0));
			SendMessage(hTTip, TTM_SETDELAYTIME, TTDT_RESHOW,  MAKELPARAM(0,      0));
		}
	}

	for( int i = 0; i < SIZEOF(tbBtns); i++ )
	{
		HICON hIcon = gfx::LoadIcon(tbIcos[i]);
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
	ListView_InsertColumn  (hApps, 0, &lvc);
	ListView_SetColumnWidth(hApps, 0, cr.right);

	GetClientRect          (hCfgs,    &cr);
	ListView_InsertColumn  (hCfgs, 0, &lvc);
	ListView_InsertColumn  (hCfgs, 1, &lvc);
	ListView_SetColumnWidth(hCfgs, 0, 80);
	ListView_SetColumnWidth(hCfgs, 1, cr.right-80);

	ListView_SetImageList(hApps, hILAP, LVSIL_SMALL);
	ListView_SetExtendedListViewStyle(hApps, LVS_EX_FULLROWSELECT);

	ListView_SetHoverTime(hCfgs, 0x7FFFFFFF);
	ListView_SetExtendedListViewStyle(hCfgs, LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT);

	ListView_SetImageList(hData, hILDA, LVSIL_NORMAL);
	ListView_SetExtendedListViewStyle(hData, LVS_EX_ONECLICKACTIVATE);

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
	tci1.pszText    = (LPTSTR)tci1txt.c_str();
	tci2.pszText    = (LPTSTR)tci2txt.c_str();
	tci3.pszText    = (LPTSTR)tci3txt.c_str();

	TabCtrl_InsertItem(hTabs, 0, &tci1);
	TabCtrl_InsertItem(hTabs, 1, &tci2);
	TabCtrl_InsertItem(hTabs, 2, &tci3);

//	SetDlgItemText(hDlg, IDC_HELPLBL, _T(""));
	SetDlgItemText(hDlg, IDC_HELPTXT, _T(""));

	main::SetStatusText(hDlg);

	gRuntime.pkgchgd =  false;
	gRuntime.pkgtype = -1;
	gRuntime.pkgdata = -1;
	gRuntime.appinst =  false;

	ClearWork  (hDlg,   false);
	SetAppsList(hDlg,  _T(""));
	SetCfgsList(hDlg,   0);
	SelApp     (hDlg,   0);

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
			if( !ClearWork(hDlg, true) ) break;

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
//			if( !ClearWork(hDlg, true) ) break;

			tstring path;
			tstring init =  gRuntime.pkgpath.size() ? gRuntime.pkgpath + _T("\\..") : _T("");
			tstring titl = _T("Browse to and select the ") JPEAPPNM _T(" 0.6.0 or newer package folder to open:");
			bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), false, true, path);
			if(    !gotp )  break;

			if( !ClearWork(hDlg, true) ) break;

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
			if( SavePkg(hDlg, gRuntime.wrkpath, gRuntime.pkgpath, true) )
			{
				GetPkgsSize(hDlg, false);
				SetAppsList(hDlg, gRuntime.pkgpath.c_str());
				SetCfgsList(hDlg);
				SetTitle   (hDlg, false);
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

	case ID_EDIT_DEL_LAUNCHER:
		{
			HWND hApps  =  GetDlgItem(hDlg, IDC_APPS);
			int  item   =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
			if(  item  != -1)
			{
				LVITEM                   lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };
				ListView_GetItem(hApps, &lvi);

				if( lvi.lParam >= 0 && lvi.lParam <= (LPARAM)gRuntime.launchs.size() )
				{
					if( path::Exists(gRuntime.launchs[lvi.lParam]) )
					{
						gRuntime.deletes.push_back(gRuntime.launchs[lvi.lParam]);

						SetAppsList(hDlg);
						SetCfgsList(hDlg);
						SetTitle   (hDlg, true);
					}
				}
			}
		}
		break;

	case ID_EDIT_LAUNCH_PREFS:
		{
			HWND hApps  =  GetDlgItem(hDlg, IDC_APPS);
			int  item   =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
			if(  item  != -1)
			{
				LVITEM                   lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };
				ListView_GetItem(hApps, &lvi);

				if( lvi.lParam >= 0 && lvi.lParam <= (LPARAM)gRuntime.launchs.size() )
				{
					if( path::Exists(gRuntime.launchs[lvi.lParam]) )
					{
						pkgLauncher prefsold;
						GetLauncherCfg(gRuntime.launchs[lvi.lParam], prefsold);
						pkgLauncher prefsnew = prefsold;

						if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_LAUNCH_PREFS), hDlg, LaunchDlgProc, (LPARAM)&prefsnew) == IDOK )
						{
							if( prefsnew != prefsold )
							{
								tstring                                                      lpath;
								SetLauncherCfg(hDlg, gRuntime.launchs[lvi.lParam], prefsnew, lpath);
								SelApp(hDlg, lpath);
							}
						}
					}
				}
			}
		}
		break;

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
			int sfn  = -1;

			switch( ctrlID )
			{
			case ID_EDIT_NEW_DTOP:     sfn = CSIDL_DESKTOP;       break;
			case ID_EDIT_NEW_FONTS:    sfn = CSIDL_FONTS;         break;
			case ID_EDIT_NEW_MYDOCS:   sfn = CSIDL_PERSONAL;      break;
			case ID_EDIT_NEW_PRGFILES: sfn = CSIDL_PROGRAM_FILES; break;
			case ID_EDIT_NEW_SYST:     sfn = CSIDL_SYSTEM;        break;
			case ID_EDIT_NEW_WIND:     sfn = CSIDL_WINDOWS;       break;
			}

			if( sfn >=  0 )
			{
				tstring dir = gRuntime.wrkpath + _T("\\JPE\\");
				tstring pfd = dir + main::GetJPESpecialFolder(sfn);
				size_t  beg = dir.size();
				size_t  end;

				if( beg < pfd.size() )
				{
					while( (end = pfd.find_first_of(_T("\\"), beg)) != tstring::npos )
					{
						dir += pfd.substr(beg, end-beg+1);
						CreateDirectory(dir.c_str(), NULL);
						beg  = end + 1;
					}

					CreateDirectory(pfd.c_str(), NULL);

					SetCfgsList(hDlg);
					SetTitle(hDlg, true);
				}
			}
		}
		break;

	case ID_EDIT_NEW_FOLDER:
		{
			bool root = gRuntime.wfscurr == (gRuntime.wrkpath + _T("\\JPE"));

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
				tstring base  = gRuntime.wfscurr + _T("\\");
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

	case ID_EDIT_PASTE:
		{
			HWND hData = GetDlgItem(hDlg, IDC_CONTENTS);

			if( GetFocus() == hData )
			{
				if( TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == 2 )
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
			}
		}
		break;

	case ID_EDIT_REFRESH:
		{
			SetCfgsList(hDlg, 2);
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
			tstring hkcr     = _T("HKEY_CLASSES_ROOT\\");
			tstring hkcrkey1 =  hkcr         + _T(".") +  docext;
			tstring hkcrkey2 =  hkcr         +  docext + _T("file");
			tstring hkcrkey3 =  hkcrkey2     + _T("\\shell\\open\\command");
			tstring hkcrval1 = _T("hex(1):") +  string::tohext(docfile);
			tstring hkcrval2 = _T("hex(1):") +  string::tohext(docdesc);
			tstring hkcrval3 = _T("hex(2):") +  string::tohext(exeregp);
			tstring hkcukey1 = _T("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\.") + docext;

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
			}

			GetPkgsSize(hDlg, false);
			SetCfgsList(hDlg);
			SetTitle   (hDlg, true);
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
			int      type, vers;
			tstring  apth, fpth, lpth;
			tstring  jpeDir     = gRuntime.wrkpath + _T("\\JPE\\");
			tstring  cfgCurPath = gRuntime.dir     + _T("\\Toolbox\\Configs\\");
			tstring  cfgNewPath = jpeDir           + _T("JauntePE_jauntePE.ini");
			tstring  dllCurPath = gRuntime.dir     + _T("\\Runtime\\jauntePE\\min\\jauntePE.dll");
			tstring  dllNewPath = jpeDir           + _T("jauntePE.dll");
			int      curcfg     = GetPrivateProfileInt(_T("Package"), _T("Vers"), -1, cfgNewPath.c_str());
			LPCTSTR  jpthsz     = jpeDir.c_str();
			size_t   jpthlen    = jpeDir.size();
			bool     installer  = false;
			bool     packaged   = false;
			bool     changed    = false;

			if( CopyFile(dllCurPath.c_str(), dllNewPath.c_str(), FALSE) )
			{
				changed = true;

				if( curcfg == -1 )
					NewWorkSetup(0, 0, 0, 0);

				for( size_t l = 0; l < gRuntime.launchs.size(); l++ )
				{
					if( !GetLauncherCfg(gRuntime.launchs[l], type, vers, apth) )
					{
						fpth = main::Detokenize(apth);
						fpth = path::RelPathToAbs(gRuntime.wrkpath, fpth);

						if( path::IsApp(fpth) )
						{
							installer = type == 0;
							packaged  = fpth.size() > jpthlen && 
									   _tcsnicmp(fpth.substr(0, jpthlen).c_str(), jpthsz, jpthlen) == 0;

							AddLauncher(hDlg, fpth.c_str(), installer, packaged, false, lpth);
						}
					}
				}

				GetPkgsSize(hDlg, false);
				SetCfgsList(hDlg, 0);
				SetTitle   (hDlg, changed);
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

				tstring path = gRuntime.wfscurr + _T("\\") + text;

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
					if( (lvi.lParam & LV_FANCY_EDIT) == LV_FANCY_EDIT )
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
			int tab = TabCtrl_GetCurSel(hCtrl);

			SetCfgsList(hDlg, tab);

			HWND hCfgs = GetDlgItem(hDlg, IDC_SETTINGS);
			HWND hData = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hShow = tab < 2 ? hCfgs : hData;
			HWND hHide = tab < 2 ? hData : hCfgs;

			EnableWindow(hShow, TRUE);
			ShowWindow  (hShow, SW_SHOW);
			EnableWindow(hHide, FALSE);
			ShowWindow  (hHide, SW_HIDE);

			DragAcceptFiles(hData, hShow == hData);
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
					subMenu = 0;
				}
				break;

			case IDC_FILE_OPEN:
				{
					subMenu = 1;

					HMENU hSubMenu = GetSubMenu(hMenu, subMenu);

					if( hSubMenu )
						SetRecentsMenu(hSubMenu);
				}
				break;

//			case IDC_FILE_ADD_APP:
			case IDC_EDIT_ADD:
				{
					subMenu = 2;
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
		SetCfgsList(hDlg, 1);

		LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

		int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
		if( item != -1 )
		{
			LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };

			if( ListView_GetItem(hCtrl, &lvi) )
			{
				if( lvi.lParam >= 0 && (size_t)lvi.lParam < gRuntime.launchs.size() )
				{
					RunApp(hDlg, hDlg, item, _T(""));
				}
			}
		}
	}
	else
	if( cmdID == LVN_ITEMCHANGED )
	{
		SetCfgsList(hDlg, 1);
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
				{
					SetWindowText(hEdit, name.c_str());
				}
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
			if( lvi.lParam >= 0 && (size_t)lvi.lParam < gRuntime.launchs.size() )
			{
				if( pDI->item.pszText && *pDI->item.pszText )
				{
					tstring name   =  string::strip(pDI->item.pszText);
					tstring pkgexe =  gRuntime.launchs[lvi.lParam];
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
							ChgLauncherName(launch, name);
							SetAppsList(hDlg);
							SelApp     (hDlg, launch);
							SetCfgsList(hDlg, 1);
							SetTitle   (hDlg, true);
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
			HMENU hPopup =  GetSubMenu(hMenu, 3);

			if( hPopup )
			{
				MapWindowPoints(hCtrl, NULL, (POINT*)&pLV->ptAction, 2);

				main::LoadText(hPopup);
				TrackPopupMenu(hPopup, 0, pLV->ptAction.x, pLV->ptAction.y, 0, hDlg, 0);
			}

			DestroyMenu(hMenu);
		}
	}
#ifdef LV_FANCY_DRAW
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
				LVITEM     lvi    = { LVIF_IMAGE | LVIF_STATE | LVIF_TEXT, item, 0, 0, LVIS_FOCUSED | LVIS_SELECTED, text, SIZEOF(text), -1 };

				ListView_GetItem(hList, &lvi);

				HIMAGELIST hIL    =  ListView_GetImageList(hList, LVSIL_SMALL);
				bool       focus  = (lvi.state & LVIS_FOCUSED)  == LVIS_FOCUSED;
				bool       high   = (lvi.state & LVIS_SELECTED) == LVIS_SELECTED;
				int        bgmode =  SetBkMode(hDC, TRANSPARENT);
				COLORREF   bgcolr =  GetSysColor(high ? COLOR_HIGHLIGHT : COLOR_WINDOW);
				COLORREF   fgprev =  SetTextColor(hDC, high ? GetSysColor(COLOR_HIGHLIGHTTEXT) : pNMCD->clrText);
				HBRUSH     hBrush =  CreateSolidBrush(bgcolr);
				HFONT      hFont  = (HFONT)GetCurrentObject(hDC, OBJ_FONT);
				HFONT      hFNew  =  NULL;

				ListView_GetItemRect(hList, item, &rb, LVIR_BOUNDS);
				ListView_GetItemRect(hList, item, &ri, LVIR_ICON);
				ListView_GetItemRect(hList, item, &rl, LVIR_LABEL);

				rl.right -= rl.left; rl.bottom -= rl.top;

				FillRect(hDC, &rb, hBrush);
				DeleteObject(hBrush);

				if( focus )
				{
//					DrawFocusRect(hDC, &rb);
					FrameRect(hDC, &rb, (HBRUSH)GetStockObject(BLACK_BRUSH));
				}

				ImageList_Draw(hIL, lvi.iImage, hDC, ri.left, ri.top, ILD_NORMAL);

				if( high )
				{
					LOGFONT lf;
					GetObject(hFont, sizeof(lf), &lf);
					lf.lfWeight = FW_BOLD;
					if( hFNew   = CreateFontIndirect(&lf) )
						SelectObject(hDC, hFNew);
				}

				RECT rt = { 0, 0, rl.right, rl.bottom };

				DrawText(hDC, text, -1, &rt, DT_CALCRECT | DT_WORDBREAK | DT_WORD_ELLIPSIS);

				rt.right  -= rt.left;
				rt.bottom -= rt.top;

				rt.left    = rl.left;
				rt.right  += rt.left;
				rt.top     = rl.top + (rl.bottom - rt.bottom)/2;
				rt.bottom += rt.top;

				DrawText(hDC, text, -1, &rt, DT_WORDBREAK | DT_WORD_ELLIPSIS);

				if( hFNew )
				{
					SelectObject(hDC, hFont);
					DeleteObject(hFNew);
				}

				SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_SKIPDEFAULT);
				SetTextColor(hDC, fgprev);
				SetBkMode(hDC, bgmode);
			}
			break;
		}
	}
#endif // LV_FANCY_DRAW

	return ret;
}

// ----------------------------------------------------------------------------
BOOL MainNotifyContents(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	BOOL ret  = FALSE;
	bool root = gRuntime.wfscurr == (gRuntime.wrkpath + _T("\\JPE"));

	switch( cmdID )
	{
	case LVN_ITEMACTIVATE:
		{
			KillTimer(hDlg, 0);

			LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

			int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
			if( item == -1 ) break;

			tchar                                text[1024] = _T("");
			ListView_GetItemText(hCtrl, item, 0, text, SIZEOF(text));
			tstring name = text;

			if( name.empty() ) break;

//			if( root )
//				name = main::GetJPESpecialFolder(shell::GetSpecialFolderName(name));

			tstring path = gRuntime.wfscurr + _T("\\") + name;

			if( name == _T("..") )
			{
				tchar                             curr[1024];
				GetCurrentDirectory(SIZEOF(curr), curr);
				SetCurrentDirectory(path.c_str());
				GetCurrentDirectory(SIZEOF(text), text);
				SetCurrentDirectory(curr);
				SetWFSCurr(text);
				SetCfgsList(hDlg, 2);
				break;
			}

			if( !path::Exists(path) )
			{
				SetCfgsList(hDlg, 2);
				break;
			}

			if( path::IsDir(path) )
			{
				SetWFSCurr(path);
				SetCfgsList(hDlg, 2);
				break;
			}

			if( path::IsApp(path) )
			{
				tstring   file = string::split(path, false, false, true, true);
				tstring   lpth = gRuntime.wrkpath + _T("\\") + file;
				tstringIt it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);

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
					tstring  msg = _T("There is no launcher for this app.\n\nRight click to add one.");
					ErrorMsg(hDlg, msg, _T(""));
				}

				break;
			}

			// find the associated portable app path for the non-executable file, if any

			tstring hex,    docext, hkey;
			bool    gotapp, gotext, gotval;

			tchar   val[1024] = _T("");
			tstring hkcr      = _T("HKEY_CLASSES_ROOT\\");
			tstring jpereg    =  gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");
			docext            =  string::split(text, false, false, false, true);

			while( true )
			{
				gotapp = false;
				gotext = false;
				gotval = false;
				hkey   = hkcr + docext + _T("\\shell\\open\\command");

				if( GetPrivateProfileString(hkey.c_str(), _T("@"), _T(""), val, SIZEOF(val), jpereg.c_str()) )
				{
					gotapp = true;
					gotval = true;
				}
				else
				{
					hkey = hkcr + docext;

					if( GetPrivateProfileString(hkey.c_str(), _T("@"), _T(""), val, SIZEOF(val), jpereg.c_str()) )
					{
						gotext = true;
						gotval = true;
					}
				}

				if( gotval )
				{
					hex = val;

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
					}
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

					tstring   file = string::split(app, false, false, true, true);
					file           = string::strip(file);
					tstring   lpth = gRuntime.wrkpath + _T("\\") + file;
					tstringIt it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);

					if( it  == gRuntime.launchs.end() )
					{
						lpth = gRuntime.pkgpath + _T("\\") + file;
						it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);
					}

					if( it  != gRuntime.launchs.end() )
					{
						path = main::GetJPESpecialFolderSystSubf(path);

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
				tstring  msg = _T("There is no in-package app associated with this doc type.\n\nRight click to select one.");
				ErrorMsg(hDlg, msg, _T(""));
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

			tstring newName = string::strip(pDI->item.pszText);
			tstring oldPath = gRuntime.wfscurr + _T("\\") + oldName;
			tstring newPath = gRuntime.wfscurr + _T("\\") + newName;

			if( path::Exists(newPath) ) break;

			MoveFile(oldPath.c_str(), newPath.c_str());

			SetTitle(hDlg, true);

			ret = TRUE;
		}
		break;

	case NM_RCLICK:
		{
			NMLISTVIEW* pLV     = (NMLISTVIEW*)pNMH;
			int         submenu = -1;

			if( pLV->iItem == -1 )
			{
				submenu = 4;
			}
			else
			{
				tchar                                      text[1024] = _T("");
				ListView_GetItemText(hCtrl, pLV->iItem, 0, text, SIZEOF(text));

				tstring path = gRuntime.wfscurr + _T("\\") + text;

				if( path::IsApp(path) )
					submenu = 5;
				else
				if( path::IsDir(path) )
				{
				}
				else
				{
					submenu = 6;
				}
			}

			if( submenu >= 0 )
			{
				HMENU hMenu  = LoadMenu(gRuntime.hModule, MAKEINTRESOURCE(IDR_POPUP));
				HMENU hPopup = GetSubMenu(hMenu, submenu);

				if( hPopup )
				{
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
				if( (lvi.lParam & LV_FANCY_EDIT) == LV_FANCY_EDIT )
				{
					if( TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == 0 ) // package info
					{
						ErrorMsg(hDlg, _T("This functionality has not been implemented yet."), _T(""));
					}
					else
					{
						PostMessage(hDlg, WM_COMMAND, ID_EDIT_LAUNCH_PREFS, 0);
					}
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

			if( TabCtrl_GetCurSel(hTabs) == 0 && item == 1 ) // Package name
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
#ifdef LV_FANCY_DRAW
	else
	if( cmdID == NM_CUSTOMDRAW )
	{
		NMLVCUSTOMDRAW* pNMCD = (NMLVCUSTOMDRAW*)pNMH;

		HWND     hList  = pNMCD->nmcd.hdr.hwndFrom;
		HDC      hDC    = pNMCD->nmcd.hdc;
		int      item   = pNMCD->nmcd.dwItemSpec;
		bool     styled = main::IsAppThemed();
		COLORREF bgclr  = GetSysColor(styled ? COLOR_WINDOW : COLOR_3DFACE);
		COLORREF fgtxt  = pNMCD->clrText;
		COLORREF bgtxt  = pNMCD->clrTextBk;
		COLORREF erclr  = RGB(255, 0, 0);
		COLORREF bgprev = SetBkColor  (hDC, bgtxt);
		COLORREF fgprev = SetTextColor(hDC, fgtxt);
		int      bgmode = SetBkMode   (hDC, TRANSPARENT);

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
				RECT  r;
				tchar text[1024];
				HFONT hFont =  NULL;
				HFONT hFNew =  NULL;
				bool  bold  = (pNMCD->nmcd.lItemlParam & LV_FANCY_BOLD)   == LV_FANCY_BOLD;
				bool  errr  = (pNMCD->nmcd.lItemlParam & LV_FANCY_ERROR)  == LV_FANCY_ERROR;
				bool  head  = (pNMCD->nmcd.lItemlParam & LV_FANCY_HEADER) == LV_FANCY_HEADER;

				ListView_GetItemText(hList, item, pNMCD->iSubItem, text, SIZEOF(text));

				if( pNMCD->iSubItem == 0 )
					ListView_GetItemRect(hList, item, &r, LVIR_LABEL);
				else
					ListView_GetSubItemRect(hList, item, pNMCD->iSubItem, LVIR_LABEL, &r);

				if( bold )
				{
					LOGFONT lf;
					hFont       = (HFONT)GetCurrentObject(hDC, OBJ_FONT);
					int     osz =  GetObject(hFont, sizeof(lf), &lf);
					lf.lfWeight =  FW_BOLD;
					hFNew       =  CreateFontIndirect(&lf);

					if( hFNew )
						SelectObject(hDC, hFNew);
				}

				if( head )
				{
					if( pNMCD->iSubItem == 0 )
					{
						RECT r2;
						ListView_GetSubItemRect(hList, item, 1, LVIR_LABEL, &r2);
						r.right += r2.right - r2.left;
					}
				}

				if( errr )
				SetTextColor(hDC, erclr);

				DrawText(hDC, text, -1, &r, DT_LEFT | DT_SINGLELINE | DT_VCENTER);

				if( errr )
					SetTextColor(hDC, fgtxt);

				if( hFNew )
				{
					SelectObject(hDC, hFont);
					DeleteObject(hFNew);
				}

				SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_SKIPDEFAULT);
			}
			break;
		}

		SetTextColor(hDC, fgprev);
		SetBkColor(hDC, bgprev);
		SetBkMode(hDC, bgmode);
	}
#endif // LV_FANCY_DRAW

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
	static LPCTSTR ttStrs[] = { _T("Package"), _T("Launcher"), _T("Package Contents") };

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
	SetTitle   (hDlg, false);

	main::SetStatusText(hDlg);
	main::LoadText(hMenu);

	DrawMenuBar(hDlg);
}

// ----------------------------------------------------------------------------
void AddApp(HWND hDlg, int ans, LPCTSTR apppath)
{
	tstring path = apppath ? apppath : _T("");

	if( ans == IDC_INSTALL )
	{
		bool iszip;
		if( !apppath && !GetAppInstall(hDlg, path, iszip) ) return;

		if( iszip )
		{
			if( ExtractZip(hDlg, path) )
			{
				ans = IDC_LAUNCHPKG;
			}
		}
		else
		{
			tstring                                          lpath;
			if( !AddLauncher(hDlg, path, true, false, false, lpath) ) return;

			SelApp(hDlg, lpath);
			return;
		}
	}

	if( ans == IDC_IMPORT_APP )
	{
		if( !apppath )
		{
			static LPCTSTR typs[] = { _T("Apps (*.exe)") };
			static LPCTSTR exts[] = { _T("*.exe") };

			tstring ttl = _T("Browse to and select the out-of-package app to import");
			tstring dir = _T("");
			tstring fnm = _T("");
			path        =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true, false);
			if( path.empty() ) return;

			tstring pfd = gRuntime.wrkpath + _T("\\JPE\\") + main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES);
			dir         = pfd              + _T("\\")      + string::split(path, false, false, true, false);
			tstring inp = dir              + _T("\\")      + string::split(path, false, false, true, true);

			CreateDirectory(pfd.c_str(), NULL);
			CreateDirectory(dir.c_str(), NULL);

			CopyFile(path.c_str(), inp.c_str(), FALSE);

			path = inp;
		}

		tstring                                          lpath;
		if( !AddLauncher(hDlg, path, false, true, false, lpath) ) return;

		SetCfgsList(hDlg, 0);
		SelApp(hDlg, lpath);

		return;
	}

	if( ans == IDC_IMPORT_DIR )
	{
		tstring path;
		tstring init = _T("");
		tstring titl = _T("Browse to and select the out-of-package app folder to import:");
		bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), false, false, path);
		if(    !gotp )  return;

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
			SetCfgsList(hDlg, 0);
			ans = IDC_LAUNCHPKG;
		}
		else
		{
			ErrorMsg(hDlg, _T("Failed to copy the out-of-package app folder's contents into the work folder."), path);
			return;
		}
	}

	if( ans == IDC_LAUNCHPKG )
	{
		if( !apppath )
		{
			if( !GetAppInPkg(hDlg, path) ) return;
		}

		tstring                                          lpath;
		if( !AddLauncher(hDlg, path, false, true, false, lpath) ) return;

		SelApp(hDlg, lpath);

		return;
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
			if( path.empty() ) return;
		}

		tstring                                           lpath;
		if( !AddLauncher(hDlg, path, false, false, false, lpath) ) return;

		SelApp(hDlg, lpath);

		return;
	}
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
void AddAppsList(HWND hDlg, ctstring& path, int group)
{
	HICON         hIco;
	tstrings      exes;
	tstring       inam, pnam, ename, fname, iname;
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
		if( std::find(gRuntime.deletes.begin(), gRuntime.deletes.end(), *eIt) !=
					  gRuntime.deletes.end() )  continue;

		version ver(*eIt);
		inam =  string::totstr(ver.GetInternalName());

		if( inam.compare(0, jpeTag.size(), jpeTag) == 0 )
		{
			hIco         = NULL;
			pnam         = string::totstr(ver.GetProductName());
			ename        = string::split (eIt->c_str(), false, false, true, false);
			fname        = string::split (eIt->c_str(), false, false, true, true);
			iname        = pnam.size() && pnam[0] != L'?' ? pnam : ename;
			eitem.name   = iname;
			eitem.launch = gRuntime.launchs.size();
			eitem.icon   = ImageList_GetImageCount(hIL);
			eitem.type   = group;

			if( !ExtractIconEx(eIt->c_str(), 0, &hIco, NULL, 1) )
				hIco = LoadIcon(NULL, IDI_APPLICATION);

			if( work )
			{
				bool  modd  =  false;
				eitem.name += _T(" *");

				for( size_t i = 0; i < gRuntime.launchs.size(); i++ )
				{
					if( string::split(gRuntime.launchs[i], false, false, true, true) == fname )
					{
						LVFINDINFO lvfi = { LVFI_PARAM, NULL, i, 0, 0, 0 };
						int        item =   ListView_FindItem(hApps, -1, &lvfi);
						if(        item != -1 )
						{
							ListView_SetItemText(hApps, item, 0, (LPTSTR)eitem.name.c_str());
							gRuntime.launchs[i] = *eIt;
							modd = true;
							break;
						}
					}
				}

				if( modd )
				{
					DestroyIcon(hIco);
					continue;
				}
			}

			alist.push_back(eitem);
			gRuntime.launchs.push_back(*eIt);
			ImageList_AddIcon(hIL, hIco);
			DestroyIcon(hIco);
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
	SetCfgsList(hDlg, 0);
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
	SetCfgsList(hDlg, 0);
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
void ChgLauncherName(ctstring& launchpath, ctstring& name)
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

			if( pnn.size() > pno.size() ) pnn.resize(pno.size());
			if( pdn.size() > pdo.size() ) pdn.resize(pdo.size());

			bool updOk1 = jplres.ChgProductName(pnn);
			bool updOk2 = jplres.ChgDescription(pdn); // added since XP Explorer displays this
			discard     = !updOk1 || !updOk2;
			jplres.ChgEnd();
		}

		jplres.End(discard);
	}
}

// ----------------------------------------------------------------------------
bool ClearWork(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd)
{
	tstring boxDir = gRuntime.dir + _T("\\Toolbox");
	tstring cfgDir = boxDir       + _T("\\Configs");
	tstring qwkDir = boxDir       +  main::QuickDir(true, false);
	tstring jpeDir = qwkDir       + _T("\\JPE");

	if( path::Exists(boxDir) == false ) return false;
	if( path::Exists(cfgDir) == false ) return false;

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
				if( cmd == IDCANCEL ) return false;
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

	gRuntime.deletes.clear();
	gRuntime.pkgtype = -1;
	gRuntime.pkgdata = -1;

	bool   ret = NewWorkSetup(appDataIsoCmd, appDataIgnCmd, usrDataIsoCmd, usrDataIgnCmd);

	SetWFSCurr(jpeDir);

	return ret;
}

// ----------------------------------------------------------------------------
bool CopyDroppedFiles(HWND hList, HDROP hDrop)
{
	tstrings      paths;
	tstring       pathstr;
	tchar         path[1024];
	LVHITTESTINFO hti;
	UINT          nDrop = DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);
	if(           nDrop < 1 ) return false;
	bool          okay  = true;

	DragQueryPoint(hDrop, &hti.pt);

	for( UINT p = 0; p < nDrop; p++ )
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
		HWND hDlg = GetParent(hList);
		bool root = gRuntime.wfscurr == (gRuntime.wrkpath + _T("\\JPE"));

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
			tstring path, newp;

			main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

			for( size_t p = 0; p < paths.size(); p++ )
			{
				path = paths[p];
				newp = gRuntime.wfscurr + _T("\\") + string::split(path, false, false, true, true);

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
				exes[e].clear();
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
}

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
bool MergeCfg(ctstring& fromCfg, ctstring& toCfg)
{
	tstrings sects, keys, vals;

	main::GetIniSectVals(NULL, NULL, 0, fromCfg.c_str(), sects, vals);

	for( size_t s = 0; s < sects.size(); s++ )
	{
		keys.clear();
		vals.clear();

		main::GetIniSectVals(sects[s].c_str(), NULL, 0, fromCfg.c_str(), keys, vals);

		for( size_t k = 0; k < keys.size(); k++ )
			WritePrivateProfileString(sects[s].c_str(), keys[k].c_str(), vals[k].c_str(), toCfg.c_str());
	}

	return true;
}

// ----------------------------------------------------------------------------
void NewPkg(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd, bool addapp, LPCTSTR name)
{
	if( !ClearWork(hDlg, save, appDataIsoCmd, appDataIgnCmd, usrDataIsoCmd, usrDataIgnCmd) ) return;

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
	SetTitle   (hDlg,  false);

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

//	tstring  cfgCurPath = cfgDir;
	tstring  cfgCurPath;
	tstring  cfgNewPath = jpeDir + _T("\\JauntePE_jauntePE.ini");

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

	switch( appDataIsoCmd )
	{
	case IDC_NONE:     type = 0; cfgCurPath = _T("\\_1None_1None.ini");                break;
	case IDC_BASIC:    type = 1; cfgCurPath = _T("\\_2Basic_1None.ini");               break;
	case IDC_SANDBOX:  type = 3; cfgCurPath = _T("\\_4Restricted_1None.ini");          break;
	case IDC_USERPROF: type = 5; cfgCurPath = _T("\\_UserProf_JauntePE_jauntePE.ini"); break;
	case IDC_ALLUSERS: type = 6; cfgCurPath = _T("\\_AllUsers_JauntePE_jauntePE.ini"); break;
	case IDC_CDRIVE:   type = 7; cfgCurPath = _T("\\_CDrive_JauntePE_jauntePE.ini");   break;
	default:                     cfgCurPath = _T("\\_Default_JauntePE_jauntePE.ini");  break;
	}

	cfgCurPath = cfgDir + cfgCurPath;

	if( type < 0 || type > 4 )
		CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);
	else
	{
		tstring appDataPath = cfgCurPath;
		cfgCurPath          = cfgDir + _T("\\_0Base_0Base.ini");

		CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);
		MergeCfg(appDataPath, cfgNewPath);
	}

	if( uign )
	{
		WritePrivateProfileString(_T("FilesystemIgnore"), _T("5"),  _T("5"),  cfgNewPath.c_str());
		tstring path1 = jpeDir + _T("\\") + main::GetJPESpecialFolder(40);
		CreateDirectory(path1.c_str(), NULL);
		tstring path2 = jpeDir + _T("\\") + main::GetJPESpecialFolder(5);
		CreateDirectory(path2.c_str(), NULL);
	}

	if( aign )
	{
		WritePrivateProfileString(_T("FilesystemIgnore"), _T("38"), _T("38"), cfgNewPath.c_str());
		tstring path1 = jpeDir + _T("\\") + main::GetJPESpecialFolder(38);
		CreateDirectory(path1.c_str(), NULL);
		type++;
	}

	if( type > -1 && type < 5 )
	{
		tstring userDataPath = cfgDir;

		switch( usrDataIsoCmd )
		{
		case IDC_NONE:
			{
				userDataPath += _T("\\_1None_1None.ini");
				data = 0;
			}
			break;

		case IDC_BASIC:
			{
				userDataPath += _T("\\_1None_2Basic.ini");
				data = !uign ? 1 : 2;
			}
			break;

		case IDC_SANDBOX:
			{
				userDataPath += _T("\\_1None_4Restricted.ini");
				data = !uign ? 3 : 4;
			}
			break;
		}

		MergeCfg(userDataPath, cfgNewPath);
	}

	WritePrivateProfileString(_T("Package"), _T("Type"), string::totstr(type).c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Package"), _T("Data"), string::totstr(data).c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Package"), _T("Vers"), string::totstr(vers).c_str(), cfgNewPath.c_str());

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
void RunApp(HWND hDlg, HWND hFocus, int item, ctstring& cmdline)
{
	HWND   hApps =   GetDlgItem(hDlg, IDC_APPS);
	LVITEM lvi   = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1 };

	if( !ListView_GetItem(hApps, &lvi) )             return;
	if( lvi.lParam <   0 )                           return;
	if( lvi.lParam >= (int)gRuntime.launchs.size() ) return;

	tstring pkgexe =  gRuntime.launchs[lvi.lParam];
	tstring exefnm =  string::split(pkgexe, false, false, true, true);
	tstring wrkexe =  gRuntime.wrkpath + _T("\\") + exefnm;
	tstring launch =  pkgexe;
	bool    unpkgd = _tcsicmp(pkgexe.c_str(), wrkexe.c_str()) == 0;
	bool    okay   =  unpkgd; // launcher is in work dir

	if( !unpkgd )  // run packaged launchers from work dir to use its storage
	{
		if( (okay  =  CopyFile(pkgexe.c_str(), wrkexe.c_str(), FALSE) == TRUE) )
			launch =  wrkexe;
	}

	if( okay )
	{
#ifdef _DEBUG
		tchar                                text[1024];
		ListView_GetItemText(hApps, item, 0, text, SIZEOF(text));

		tstring dir  =  string::split(launch, true, true, false, false);
		tstring msg  = _T("Run ") + tstring(text) + _T("?\n\nExe:\t") + exefnm + _T("\nDir:\t") + dir + _T("\nParms:\t") + cmdline;
		int     cmd  =  MessageBox(hDlg, msg.c_str(), gRuntime.apptitl.c_str(), MB_YESNO | MB_ICONQUESTION | MB_SETFOREGROUND);
		if(     cmd !=  IDYES )
		{
			if( !unpkgd )
				DeleteFile(launch.c_str());
			return;
		}
#endif
		runAppData rad;

		rad.hDlg    = hDlg;
		rad.hFocus  = hFocus;
		rad.hMsg    = NULL;
		rad.launch  = launch;
		rad.cmdline = cmdline;
		rad.unpkgd  = unpkgd;
		rad.quit    = false;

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
	runAppData* pRAD = (runAppData*)pParam;

	if( !RunAppWatchJob(pRAD->hDlg, pRAD->hMsg, pRAD->launch, pRAD->cmdline, pRAD->unpkgd, pRAD->quit) )
		return 1;

	return 0;
}
// ----------------------------------------------------------------------------
bool RunAppWatchJob(HWND hDlg, HWND hMsg, ctstring& launch, ctstring& cmdline, bool unpkgd, const bool& quit)
{
	DWORD               le;
	STARTUPINFO         si;
	PROCESS_INFORMATION pi;
	bool                err = true;

	ZeroMemory(&si, sizeof(si));
	ZeroMemory(&pi, sizeof(pi));
	si.cb = sizeof(si);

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
							le = GetLastError();

						main::SetStatusText(hDlg);
					}
					else
						le = GetLastError();
				}
				else
					le = GetLastError();

				CloseHandle(hCompPort);
			}
			else
				le = GetLastError();

			if( err )
				TerminateJobObject(hJob, 0);

			CloseHandle(hJob);
		}
		else
			le = GetLastError();
	}
	else
		le = GetLastError();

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

	return !err;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SavePkg(HWND hDlg, ctstring& wrkdir, ctstring& pkgdir, bool dellaunchs)
{
	tstring wrkjpe = wrkdir + _T("\\JPE");
	tstring pkgjpe = pkgdir + _T("\\JPE");

	CreateDirectory(pkgjpe.c_str(), NULL); // need this on xp for some reason

	if( !main::CopyDir(wrkjpe.c_str(), pkgjpe.c_str()) )
	{
		ErrorMsg(hDlg, _T("Failed to copy the work folder's contents into the package folder."), pkgdir);
		return false;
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
			if( !SavePkg(hDlg, gRuntime.pkgpath, pkgpath, false) )
				return false;
		}

		if( SavePkg(hDlg, wrkdir, pkgpath, true) )
		{
			AddRecent(pkgpath);
			GetPkgsSize(hDlg, false);
			SetAppsList(hDlg, pkgpath.c_str());
			SetCfgsList(hDlg);
			SetTitle   (hDlg, false);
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
					if( ret = SavePkg(hDlg, wrkdir, gRuntime.pkgpath, true) )
					{
						GetPkgsSize(hDlg, false);
						SetAppsList(hDlg, gRuntime.pkgpath.c_str());
						SetCfgsList(hDlg);
						SetTitle   (hDlg, false);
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
			LVFINDINFO lvfi = { LVFI_PARAM, NULL, i, 0, 0, 0 };
			if( (item = ListView_FindItem(hApps, -1, &lvfi)) != -1 )
			{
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
	HWND hApps = GetDlgItem(hDlg, IDC_APPS);
	int  n     = ListView_GetItemCount(hApps);

	if( n >  0 && item < n )
	{
		UINT state = LVIS_FOCUSED | LVIS_SELECTED;

		ListView_SetItemState (hApps, -1,    0,     state);
		ListView_SetItemState (hApps,  item, state, state);
		ListView_EnsureVisible(hApps,  item, FALSE);
	}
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
		SetTitle(hDlg, gRuntime.pkgchgd);

		if( !newPkg )
		{
			tstring cfg      = tstring(path) + _T("\\JPE\\JauntePE_jauntePE.ini");
			gRuntime.pkgtype = GetPrivateProfileInt(_T("Package"), _T("Type"), -1, cfg.c_str()); 
			gRuntime.pkgdata = GetPrivateProfileInt(_T("Package"), _T("Data"), -1, cfg.c_str()); 
		}
	}

	if( gRuntime.pkgpath.size() )
		AddAppsList(hDlg, gRuntime.pkgpath, 0);

	tstring boxDir = gRuntime.dir + _T("\\Toolbox");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);

//	AddAppsList(hDlg, qwkDir, 1);
	AddAppsList(hDlg, qwkDir, 0);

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
	int     curtab  =   TabCtrl_GetCurSel(hTabs);
	if(     curtab !=   tab && tab != -1 ) return;
	if(     tab    ==  -1 )    tab  =  curtab;

	if( tab == 0 &&  szonly )
	{
		tstring    pkgsize =   string::tosize(gRuntime.pkgsz64);
		lvtext             =   lvtab + main::LoadText(_T("Size:"));
		LVFINDINFO fi      = { LVFI_STRING, lvtext.c_str(), };
		int        item    =   ListView_FindItem(hCfgs, -1, &fi);

		if( item != -1 )
			ListView_SetItemText(hCfgs, item, 1, (LPTSTR)pkgsize.c_str());

		return;
	}

	if( tab < 2 )
	{
		SendMessage(hCfgs, WM_SETREDRAW, FALSE, 0);
		ListView_DeleteAllItems(hCfgs);
	}
	else
	{
		SendMessage(hData, WM_SETREDRAW, FALSE, 0);
		ListView_DeleteAllItems(hData);
	}

	if( tab == 0 )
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
		tstring usrlvl2 =  main::LoadText(_T("My Documents changes are stored portably.")) + _T(" ");
		tstring usrlvl3 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usrlvl5 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usrlvl6 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usrlvl7 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usriso0 =  main::LoadText(_T("All system folder's contents are visible."));
		tstring usriso1 =  main::LoadText(_T("The My Documents system folder's contents are not visible."));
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

		if( curcfg  ==  CURPACKAGVERS )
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
			wstring dllpver = ver.GetProductVersion();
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

		lvi.iItem++;
		lvtext      =  main::LoadText(_T("General"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  LV_FANCY_HEADER | LV_FANCY_BOLD;
		ListView_InsertItem (hCfgs, &lvi);

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Type:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  curcfg == CURPACKAGVERS ? 0 : LV_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)pkgtype.c_str());

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Data:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  curcfg == CURPACKAGVERS ? 0 : LV_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)pkgdata.c_str());

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Name:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, pkgname);

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Location:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, pkgpath);

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Size:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)pkgsize.c_str());

		lvi.iItem++;
		lvi.pszText = _T("");
		ListView_InsertItem (hCfgs, &lvi);

		lvi.iItem++;
		lvtext      =  main::LoadText(_T("Isolation"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  LV_FANCY_HEADER | LV_FANCY_BOLD;
		ListView_InsertItem (hCfgs, &lvi);

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Application:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  applevl != unknown ? 0 : LV_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)applevl.c_str());

		if( applevl != unknown || appisol != unknown )
		{
		lvi.iItem++;
		lvi.pszText = _T("");
		lvi.lParam  =  appisol != unknown ? 0 : LV_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)appisol.c_str());
		}

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("User Data:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  usrlevl != unknown ? 0 : LV_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)usrlevl.c_str());

		if( usrlevl != unknown || usrisol != unknown )
		{
		lvi.iItem++;
		lvi.pszText = _T("");
		lvi.lParam  =  usrisol != unknown ? 0 : LV_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)usrisol.c_str());
		}

		lvi.iItem++;
		lvi.pszText = _T("");
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);

		lvi.iItem++;
		lvtext      =  main::LoadText(_T("Portability"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  LV_FANCY_HEADER | LV_FANCY_BOLD;
		ListView_InsertItem (hCfgs, &lvi);

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Registry:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)isoreg.c_str());

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("File system:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)isowfs.c_str());

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Child apps:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)isoprc.c_str());

		lvi.iItem++;
		lvi.pszText = _T("");
		ListView_InsertItem (hCfgs, &lvi);

		lvi.iItem++;
		lvtext      =  curdll ? _T("Runtime") : tstring(_T("Runtime")) + _T(" ") + notcurr;
		lvtext      =  main::LoadText(lvtext);
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  curdll ? LV_FANCY_HEADER | LV_FANCY_BOLD : LV_FANCY_HEADER | LV_FANCY_BOLD | LV_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Type:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)prttype.c_str());

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Version:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)prtpver.c_str());

		lvi.iItem++;
		lvtext      =  lvtab + main::LoadText(_T("Build date:"));
		lvi.pszText = (LPTSTR)lvtext.c_str();
		lvi.lParam  =  curdll ? 0 : LV_FANCY_ERROR;
		ListView_InsertItem (hCfgs, &lvi);
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)prtsbld.c_str());
	}
	else
	if( tab == 1 )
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
			tstring apth;
			int     type = -1;
			int     vers = -1;
			tchar   name[64], path[MAX_PATH] = _T("");

			LVITEM  lvip = { LVIF_TEXT | LVIF_PARAM, item, 0, 0, 0, name, SIZEOF(name) };
			ListView_GetItem(hApps, &lvip);

			int     curcfg  = -1;
			bool    curlex  =  false;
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

//			GetLauncherCfg(lpth, type, vers, apth);
			pkgLauncher          lset;
			GetLauncherCfg(lpth, lset);

			type =  lset.ltype;
			vers =  lset.vers;
			apth =  lset.apath;

			_tcscpy(name, lset.name.c_str());

			tstring fpth    =  main::Detokenize(apth);
			fpth            =  path::RelPathToAbs(gRuntime.wrkpath, fpth);

			vervals                   vi;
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

				wstring exepver = ver.GetProductVersion();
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

			lvi.iItem++;
			lvtext      =  curcfg == CURLAUNCHVERS && curlex ? _T("Launcher") : tstring(_T("Launcher")) + _T(" ") + notcurr;
			lvtext      =  main::LoadText(lvtext);
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  curlex ? LV_FANCY_HEADER | LV_FANCY_BOLD : LV_FANCY_HEADER | LV_FANCY_BOLD | LV_FANCY_ERROR;
			ListView_InsertItem (hCfgs, &lvi);

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Name:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)name);

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Executable:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lexe.c_str());

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Location:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lloc.c_str());

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Type:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  curcfg == CURLAUNCHVERS ? 0 : LV_FANCY_ERROR;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)ltype.c_str());

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Version:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lexpver.c_str());

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Build date:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  curlex ? 0 : LV_FANCY_ERROR;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lexsbld.c_str());

			lvi.iItem++;
			lvi.pszText = _T("");
			ListView_InsertItem (hCfgs, &lvi);

			lvi.iItem++;
			lvtext      =  main::LoadText(_T("Application"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  LV_FANCY_HEADER | LV_FANCY_BOLD;
			ListView_InsertItem (hCfgs, &lvi);

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Executable:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)aexe.c_str());

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Location:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)adir.c_str());

			lvi.iItem++;
			lvi.pszText = _T("");
			ListView_InsertItem (hCfgs, &lvi);

			lvi.iItem++;
			lvtext      =  main::LoadText(_T("Application Launch Settings"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  LV_FANCY_HEADER | LV_FANCY_BOLD | LV_FANCY_EDIT;
			ListView_InsertItem (hCfgs, &lvi);

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Run priority:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lprio.c_str());

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Run window:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lwtyp.c_str());

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("Run params:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lset.parms.c_str());

			lvi.iItem++;
			lvtext      =  lvtab + main::LoadText(_T("PATH paths:"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  0;
			ListView_InsertItem (hCfgs, &lvi);
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lset.paths.c_str());

			lvi.iItem++;
			lvi.pszText = _T("");
			ListView_InsertItem (hCfgs, &lvi);

			lvi.iItem++;
			lvtext      =  main::LoadText(_T("Application Version Information"));
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.lParam  =  LV_FANCY_HEADER | LV_FANCY_BOLD;
			ListView_InsertItem (hCfgs, &lvi);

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
	if( tab == 2 )
	{
		bool       dir;
		SHFILEINFO sfi;
		tstring    path;
		tstrings   paths;
		bool       root = gRuntime.wfscurr == (gRuntime.wrkpath + _T("\\JPE"));

		lvi.mask   = LVIF_TEXT | LVIF_IMAGE;
		lvi.iImage = 0;

		if( !root )
			paths.push_back(_T(".."));

		main::FindFiles(gRuntime.wfscurr.c_str(), _T("*.*"), paths);

		for( tstringIt it = paths.begin(); it != paths.end(); ++it )
		{
			path = *it;

			if( *it == _T("..") )
			{
				SHGetFileInfo(gRuntime.wrkpath.c_str(), 0, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_SYSICONINDEX);
			}
			else
			{
				dir  =  path::IsDir(path);
				if( root && !dir ) continue;

				SHGetFileInfo(path.c_str(), 0, &sfi, 0, SHGFI_ICON | SHGFI_LARGEICON | SHGFI_SYSICONINDEX);
/*
				if( dir )
				{
					path     = main::GetJPESpecialFolder(path, true);
					if( path.empty() )
						path = *it;
				}*/
			}

			lvi.iItem++;
			lvi.iImage  =  sfi.iIcon;
			lvtext      =  string::split(path, false, false, true, true);
			lvi.pszText = (LPTSTR)lvtext.c_str();
			ListView_InsertItem(hData, &lvi);
		}
	}

	if( tab < 2 )
	{
		ListView_SetColumnWidth(hCfgs, 1, LVSCW_AUTOSIZE);
		SendMessage(hCfgs, WM_SETREDRAW, TRUE, 0);
	}
	else
		SendMessage(hData, WM_SETREDRAW, TRUE, 0);
}

// ----------------------------------------------------------------------------
void SetHelpText(HWND hDlg, int id)
{
//	tstring labl = _T("");
	tstring text = _T("");

	switch( id )
	{
	case IDC_APPS:
//		labl = _T("Apps List");
		text = _T("A list of the package's portable app launchers. ")
			   _T("Double-click on one to portably run its associated package app. ")
			   _T("Drag-n-drop onto one to open the dropped file using the app.");
		break;

	case IDC_CONTENTS:
//		labl = _T("Package Contents");
		text = _T("A list of the package's portable file system contents. ")
			   _T("Click the folder icons to navigate around. ")
			   _T("Drag-n-drop files and folders from an Explorer window ")
			   _T("to import into one of the package's folders. ")
			   _T("You can't import into the root folder.");
		break;

	case  ID_FILE_NEW:
	case IDC_FILE_NEW:
//		labl = _T("New");
//		text = _T("Creates a new portable package folder containing a ")
//			   _T("portable registry and file system. Once created, use ")
//			   _T("Add to create portable app launchers to be contained ")
//			   _T("within it.");
		text = _T("Opens a wizard that allows you to create a new portable ")
			   _T("package. Once created, the wizard allows you to add apps, ")
			   _T("app launchers, data, and fonts to the package.");
		break;

	case  ID_FILE_OPEN:
	case IDC_FILE_OPEN:
//		labl = _T("Open");
		text = _T("Opens an existing portable package folder for editing ")
			   _T("or for portably running apps using the app launchers ")
			   _T("contained within it.");
		break;

	case  ID_FILE_ADD_APP:
	case IDC_FILE_ADD_APP:
//		labl = _T("Add");
		text = _T("Creates a new working storage portable app launcher. ")
			   _T("Once created, use it to portably run the associated ")
			   _T("app. When satisfied, use Save to make it a ")
			   _T("permanent part of the package.");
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

	case ID_APP_EXIT:
//		labl = _T("Exit");
		text = _T("Closes ") JPEAPPNM _T(".");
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

	case ID_EDIT_DEL_LAUNCHER:
//		labl = _T("Delete Launcher");
		text = _T("Allows you to mark the selected launcher for deletion from the package.");
		break;

	case ID_EDIT_LAUNCH_PREFS:
//		labl = _T("Launcher Settings");
		text = _T("Allows you to make changes to the selected launcher's settings.");
		break;

	case ID_EDIT_NEW_CDRV:
//		labl = _T("Add C:\ Drive Folder");
		text = _T("Creates the CDrive folder in the portable file system.");
		break;

	case ID_EDIT_NEW_DTOP:
//		labl = _T("Add Desktop");
		text = _T("Creates the User Desktop folder in the portable file system.");
		break;

	case ID_EDIT_NEW_FOLDER:
//		labl = _T("Add New Folder");
		text = _T("Creates a \"New Folder\" folder in the current portable file system folder, ")
			   _T("which you can then rename.");
		break;

	case ID_EDIT_NEW_FONTS:
//		labl = _T("Add Font Folder");
		text = _T("Creates the Font folder in the portable file system.");
		break;

	case ID_EDIT_NEW_MYDOCS:
//		labl = _T("Add My Documents");
		text = _T("Creates the User Documents folder in the portable file system.");
		break;

	case ID_EDIT_NEW_PRGFILES:
//		labl = _T("Add Program Files");
		text = _T("Creates the Program Files folder in the portable file system.");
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
		text = _T("Copies Windows Explorer's \"copy\" or \"cut\" selected files and folders to the current portable file system folder.");
		break;

	case ID_EDIT_REN_LAUNCHER:
//		labl = _T("Rename Launcher");
		text = _T("Allows you to change the display name of the selected launcher.");
		break;

	case ID_EDIT_REFRESH:
//		labl = _T("Refresh");
		text = _T("Re-displays the contents of the current portable file system folder.");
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

	case IDC_ADD_FONT:
//		labl = _T("Install Fonts");
		text = _T("Prompts for a set of font files you want copied ")
			   _T("to the package's portable Fonts folder.");
		break;

	case IDC_BASIC:
//		labl = _T("Basic");
		text = _T("Creates a new package folder using the Basic package type, ")
			   _T("which provides a mildly restricted write access to the registry ")
			   _T("and file system.");
		break;

	case IDC_BASICPLUS:
//		labl = _T("Basic Plus");
		text = _T("Creates a new package folder using the Basic Plus package type, ")
			   _T("which provides a mildly restricted write access to the registry ")
			   _T("and file system.");
		break;

	case IDC_DEFAULT:
//		labl = _T("Default");
		text = _T("Creates a new package folder using the Default package type, ")
			   _T("which provides a medium restricted write access to the registry ")
			   _T("and file system.");
		break;

	case IDC_NONE:
//		labl = _T("None");
		text = _T("Creates a new package folder using the None package type, ")
			   _T("which provides a full write access to the registry ")
			   _T("and file system.");
		break;

	case IDC_RESTRICTED:
//		labl = _T("Restricted");
		text = _T("Creates a new package folder using the Restricted package type, ")
			   _T("which provides a heavily restricted write access to the registry ")
			   _T("and file system.");
		break;

/*	case IDC_STANDARD:
//		labl = _T("Standard");
		text = _T("Creates a new package folder using the Default package type, ")
			   _T("which provides a full write access to the registry ")
			   _T("and file system.");
		break;*/
/*
	case IDC_STORAGE:
//		labl = _T("Storage");
		text = _T("Creates a new package folder using the Default package type, ")
			   _T("which provides a medium write access to the registry ")
			   _T("and file system.");
		break;*/

	case IDC_SANDBOX:
//		labl = _T("Sandbox");
		text = _T("Creates a new package folder using the Sandbox package type, ")
			   _T("which provides a completely restricted write access to the registry ")
			   _T("and file system.");
		break;

	case IDC_INSTALL:
//		labl = _T("Install");
		text = _T("Prompts for the selection of an installer or archive. ")
			   _T("A launcher is created for installers. Archives are extracted ")
			   _T("to an in-package Program Files folder and then it prompts ")
			   _T("for the selection of an in-package app and then ")
			   _T("creates a launcher for it.");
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
			   _T("to the package's portable \"My Documents\" folder.");
		break;

	case IDC_IMPORT_DATADIR:
//		labl = _T("Add->Data->Import->Folders");
		text = _T("Prompts for a set of \"document\" folders you want copied ")
			   _T("to the package's portable \"My Documents\" folder.");
		break;

	case IDC_IMPORT_DIR:
//		labl = _T("Import App");
		text = _T("Prompts for the selection of an out-of-package folder, copies ")
			   _T("its contents to an in-package Program Files folder, and then ")
			   _T("prompts for the selection of an in-package app and then ")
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

	default:
		if( id >= IDC_PACKAGE_1 && (size_t)(id-IDC_PACKAGE_1) < gProps.recents.size() )
		{
			tstring pth = gProps.recents[id-IDC_PACKAGE_1];
			tstring fnm = string::split(pth, false, false, true, true);

//			labl = _T("Previously Opened Package");
			text = main::LoadText(_T("Opens the %s package for editing and use."));

			tchar     buff[1024];
			_stprintf(buff, text.c_str(), fnm);
			text =    buff;
			break;
		}

//		labl = _T("");
		text = _T("");
		break;
	}

	if( text.size() )
		text = main::LoadText(text);

	tchar                             told[1024];
	GetDlgItemText(hDlg, IDC_HELPTXT, told, SIZEOF(told));

	if( text != told )
	{
//		SetDlgItemText(hDlg, IDC_HELPLBL, labl.c_str());
		SetDlgItemText(hDlg, IDC_HELPTXT, text.c_str());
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
	SetCfgsList(hDlg, false);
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
void SetTitle(HWND hDlg, bool chgd)
{
	gRuntime.pkgchgd = chgd;
	tstring  pkgchgd = chgd    ? _T(" *") : _T("");
	tstring  pkgname = gRuntime.pkgname.size() ? gRuntime.pkgname : _T("Untitled");
	tstring  title   = pkgname + pkgchgd + _T(" - ") + gRuntime.apptitl;

	SetWindowText(hDlg, title.c_str());
}

// ----------------------------------------------------------------------------
void SetWFSCurr(ctstring& path)
{
	gRuntime.wfscurr = path;
	SetEvent(ghPFSDirChgs);
	Sleep(100);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD WINAPI PFSDirChngsFunc(LPVOID pParam)
{
	HWND hDlg = (HWND)pParam;

	while( IsWindow(hDlg) )
	{
		tstring path  = gRuntime.wfscurr;
		DWORD   flags = FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME;
		HANDLE  hChg  = FindFirstChangeNotification(path.c_str(), FALSE, flags);
		if(     hChg == INVALID_HANDLE_VALUE ) break;

		while( true )
		{
			HANDLE hWaits[] = { hChg, ghPFSDirChgs };
			DWORD  wait     =   WaitForMultipleObjects(SIZEOF(hWaits), hWaits, FALSE, 1000);

			if( !IsWindow(hDlg) ) break;

			if( wait == WAIT_OBJECT_0 )
			{
				PostMessage(hDlg, WM_COMMAND, ID_EDIT_REFRESH, 0);
				FindNextChangeNotification(hChg);
			}
			else
			if( wait == WAIT_OBJECT_0+1 || wait == WAIT_TIMEOUT )
			{
				ResetEvent(ghPFSDirChgs);

				if( gRuntime.wfscurr != path )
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
			tstrings       paths;
			tstring        pathstr;
			tchar          path[1024];
			LVHITTESTINFO  hti;
			HDROP          hDrop = (HDROP)wParam;
			UINT           nDrop =  DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);
			if(            nDrop <  1 ) break;

			DragQueryPoint(hDrop, &hti.pt);

			for( UINT p = 0; p < nDrop; p++ )
			{
				if( DragQueryFile(hDrop, p, path, SIZEOF(path)) )
				{
					if( p ) pathstr += _T(" ");
					pathstr         += _T("\"") + tstring(path) + _T("\"");
					paths.push_back(path);
				}
			}

			DragFinish(hDrop);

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
				HWND   hDlg  = GetParent(hWnd);
				UINT   state = LVIS_FOCUSED | LVIS_SELECTED;

				ListView_SetItemState (hWnd, -1,    0,     state);
				ListView_SetItemState (hWnd,  item, state, state);
				ListView_EnsureVisible(hWnd,  item, FALSE);

				RunApp(hDlg, hDlg, item, pathstr);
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
/*			tstrings       paths;
			tstring        pathstr;
			tchar          path[1024];
			LVHITTESTINFO  hti;*/
			HDROP          hDrop = (HDROP)wParam;
			if(           !hDrop )  break;

			CopyDroppedFiles(hWnd, hDrop);

/*			UINT           nDrop =  DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);
			if(            nDrop <  1 ) break;

			DragQueryPoint(hDrop, &hti.pt);

			for( UINT p = 0; p < nDrop; p++ )
			{
				if( DragQueryFile(hDrop, p, path, SIZEOF(path)) )
				{
					if( p ) pathstr += _T(" ");
					pathstr         += _T("\"") + tstring(path) + _T("\"");
					paths.push_back(path);
				}
			}

			DragFinish(hDrop);

			int item =   ListView_HitTest(hWnd, &hti);
			if( item == -1 )
			{
				bool root = gRuntime.wfscurr == gRuntime.wrkpath + _T("\\JPE");

				if( root )
				{
				}
				else
				{
					tstring path,  newp;
					bool    okay = true;
					HWND    hDlg = GetParent(hWnd);

					main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

					for( size_t p = 0; p < paths.size(); p++ )
					{
						path = paths[p];
						newp = gRuntime.wfscurr + _T("\\") + string::split(path, false, false, true, true);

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
					SetCfgsList(hDlg);
					SetTitle   (hDlg, true);

					main::SetStatusText(hDlg);
				}
			}
			else
			{
//				HWND   hDlg  = GetParent(hWnd);
//				UINT   state = LVIS_FOCUSED | LVIS_SELECTED;
//				ListView_SetItemState (hWnd, -1,    0,     state);
//				ListView_SetItemState (hWnd,  item, state, state);
//				ListView_EnsureVisible(hWnd,  item, FALSE);
//				RunApp(hDlg, hDlg, item, pathstr);
			}*/
		}
		break;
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

			HICON hIcon = gfx::LoadIcon(IDI_MAIN);
			SendDlgItemMessage(hDlg, IDC_ABOUT_ICON, STM_SETICON, (WPARAM)hIcon, 0);
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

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
				SetDlgItemPath(hDlg, IDC_NAME,   pPrefs->name.c_str());
				SetDlgItemPath(hDlg, IDC_PATH,   pPrefs->apath.c_str());
				SetDlgItemText(hDlg, IDC_PARAMS, pPrefs->parms.c_str());
				SetDlgItemText(hDlg, IDC_RTPATH, pPrefs->paths.c_str());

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
				tchar text[1024];

				GetDlgItemText(hDlg, IDC_NAME,   text, SIZEOF(text));
				pPrefs->name     = text;
				GetDlgItemText(hDlg, IDC_PARAMS, text, SIZEOF(text));
				pPrefs->parms    = text;
				GetDlgItemText(hDlg, IDC_RTPATH, text, SIZEOF(text));
				pPrefs->paths    = text;

				pPrefs->priority = SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_GETCURSEL, 0, 0);
				pPrefs->wtype    = SendDlgItemMessage(hDlg, IDC_TYPE,     CB_GETCURSEL, 0, 0);
			}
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

						if( locale == gProps.locale )
							SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETCURSEL, item, 0);
					}
				}
			}

			maxw  += GetSystemMetrics(SM_CXEDGE)*2;
			SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETDROPPEDWIDTH, maxw, 0);
			SelectObject(hDC, hFontO);
			ReleaseDC(hCB, hDC);

#ifdef _DEBUG
			langID = MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH);
			locale = locale::GetLocale(langID);
			lang   = locale::GetLanguage(langID, false, true, true);
#else
			locale = locale::GetLocale();
			lang   = locale::GetLanguage(false, true, true);
#endif
			SetDlgItemText(hDlg, IDC_LANGUAGE, lang.c_str());
			SetDlgItemText(hDlg, IDC_LOCALE,   locale.c_str());

			tstring localePath = locdir + _T("\\") + locale + _T(".cfg");

			if( !path::Exists(localePath) )
				ShowWindow(GetDlgItem(hDlg, IDC_TEXT1), SW_SHOW);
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
					SetDlgItemText(hDlg, IDC_PATH, path);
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
					SetDlgItemText(hDlg, IDC_PATH, path);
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
				SHFILEINFO sfi;
				HIMAGELIST hIL = (HIMAGELIST)SHGetFileInfo(_T("C:\\"), 0, &sfi, sizeof(sfi), SHGFI_SMALLICON | SHGFI_SYSICONINDEX);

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
							path   =   pExes->at(lvi.lParam);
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
					SetDlgItemText(hDlg, IDC_PATH, path);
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
							SetDlgItemText(hDlg, IDC_PATH1, _T("Program Files"));
							SetDlgItemText(hDlg, IDC_PATH2, _T(""));
							SetDlgItemText(hDlg, IDC_PATH3, _T(""));
						}
						else
						{
							SetDlgItemText(hDlg, IDC_PATH1, _T(""));
							SetDlgItemText(hDlg, IDC_PATH2, _T(""));
							SetDlgItemText(hDlg, IDC_PATH3, _T(""));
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

			if( pData )
				SetDlgItemText(hDlg, IDC_NAME, pData->name.c_str());

			// set a "reasonable" length limit
			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 32, 0);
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
								SetDlgItemText    (hDlg, LOWORD(wParam), name.c_str());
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

			int cmdID =  pData && pData->appDataIsoCmd ? pData->appDataIsoCmd : IDC_STANDARD;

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
			tstring text1 = main::LoadText(_T("App Data, Program Files, and Windows changes are stored portably."));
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

			SetDlgItemText(hDlg, IDC_TYPE,  type.c_str());
			SetDlgItemText(hDlg, IDC_TEXT1, text.c_str());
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
			tstring text1 = main::LoadText(_T("My Documents changes are stored portably."));
			tstring text2 = main::LoadText(_T("Almost all changes are stored portably."));
			tstring text3 = main::LoadText(_T("All system folder's contents are visible."));
			tstring text4 = main::LoadText(_T("The My Documents system folder's contents are not visible."));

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

			SetDlgItemText(hDlg, IDC_TYPE,  type.c_str());
			SetDlgItemText(hDlg, IDC_TEXT1, text.c_str());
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

					SetDlgItemText(hDlg, IDC_TEXT1, text1.c_str());
					SetDlgItemText(hDlg, IDC_TEXT2, text2.c_str());
					SetDlgItemText(hDlg, IDC_TEXT3, text3.c_str());
					SetDlgItemText(hDlg, IDC_TEXT4, text4.c_str());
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

			HICON hIcon = gfx::LoadIcon(wParam);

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
void ErrorMsg(HWND hDlg, ctstring& txt, ctstring& add)
{
	tstring msg  = main::LoadText(txt);
	msg         += add.size() ? (_T("\n\n") + main::LoadText(add)) : _T("");
	tstring ttl  = gRuntime.apptitl;

	MessageBox(hDlg, msg.c_str(), ttl.c_str(), MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
}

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
}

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

	if( apply )
		EnumThreadWindows(GetCurrentThreadId(), SetTextModeProc, NULL);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{

struct BTFData
{
	tstring start;
	bool    jpepkg;
};

// ----------------------------------------------------------------------------
static int CALLBACK BrowseToFolderCB(HWND hWnd, UINT uMsg, LPARAM lParam, LPARAM pData)
{
	BTFData* pBTFData = (BTFData*)pData;

	switch( uMsg )
	{
	case BFFM_INITIALIZED:
	case BFFM_SELCHANGED:
		{
			if( uMsg == BFFM_INITIALIZED && pBTFData )
			{
				bool okpath = pBTFData->start.size() && pBTFData->start[0] > _T(' ');

				// form own path - shell can't handle embedded relative paths

				if( okpath )
				{
					tchar curr[4096], path[4096];

					GetCurrentDirectory(SIZEOF(curr), curr);
					SetCurrentDirectory(pBTFData->start.c_str());
					GetCurrentDirectory(SIZEOF(path), path);
					SetCurrentDirectory(curr);

					SendMessage(hWnd, BFFM_SETSELECTION, TRUE,  (LPARAM)path);
				}
				else
					SendMessage(hWnd, BFFM_SETSELECTION, FALSE, (LPARAM)pBTFData->start.c_str());
			}

			bool okay = true;

			if( pBTFData && pBTFData->jpepkg )
			{
				tstrings     jpes;
				tchar        path[MAX_PATH];
				LPITEMIDLIST pIDL = (LPITEMIDLIST)lParam;

				SHGetPathFromIDList(pIDL, path);

				okay = _tcsicmp(path, gRuntime.wrkpath.c_str()) != 0;
				okay =  okay && main::FindFiles(path, JPESHORT, jpes) && jpes.size() == 1 &&
					   (GetFileAttributes(jpes.front().c_str()) & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;

				if( okay )
				{
					jpes.clear();

					_tcscat(path, CHILDDIR JPESHORT);

					okay = main::FindFiles(path, _T("JauntePE_jauntePE.ini"), jpes) && jpes.size() == 1 &&
						   GetPrivateProfileInt(_T("Package"), _T("Type"), -2, jpes.front().c_str()) != -2;
				}

/*				if( okay )
				{
					okay = false;

					 tstring inam;
					ctstring jpeTag = JPEAPPNM _T(" Portable");

					if( main::FindFiles(path, _T("*.exe"), jpes) )
					{
						for( tstringIt it = jpes.begin(); it != jpes.end(); ++it )
						{
							version ver(*it);
							inam =  string::totstr(ver.GetInternalName());

							if( inam.compare(0, jpeTag.size(), jpeTag) == 0 )
							{
								okay = true;
								break;
							}
						}
					}
				}*/
			}

			SendMessage(hWnd, BFFM_ENABLEOK, 0, okay ? TRUE : FALSE);
		}
		break;
	}

	return 0;
}
} // main namespace

// ----------------------------------------------------------------------------
bool main::BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, bool create, bool jpepkg, tstring& path)
{
	BTFData dataCB;
	tchar   displayName[MAX_PATH];

	dataCB.start  = start;
	dataCB.jpepkg = jpepkg;

	UINT          flags  =   BIF_NEWDIALOGSTYLE | BIF_RETURNFSANCESTORS | BIF_RETURNONLYFSDIRS;
	if( jpepkg )  flags |=   BIF_NONEWFOLDERBUTTON;
	if( !create ) flags |=   BIF_NONEWFOLDERBUTTON;
	tstring       ttlstr =   LoadText(prompt);
	BROWSEINFO    bi     = { hWnd, NULL, displayName, ttlstr.c_str(), flags, BrowseToFolderCB, (LPARAM)&dataCB, 0 };
	bool          ret    =   false;
	LPITEMIDLIST  pIDL   =   SHBrowseForFolder(&bi);

	if( pIDL )
	{
		tchar                     folder[4096] = _T("");
		SHGetPathFromIDList(pIDL, folder);
		path = folder;

		IMalloc*     pMalloc;
		SHGetMalloc(&pMalloc);
		pMalloc->Free(pIDL);
		pMalloc->Release();

		ret = true;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::IsAppThemed()
{
	return IsXPPlus() && ::IsAppThemed();
}

// ----------------------------------------------------------------------------
bool main::IsNTBased()
{
	OSVERSIONINFO vi = { sizeof(vi) };
	GetVersionEx(&vi);
	return vi.dwPlatformId == VER_PLATFORM_WIN32_NT;
}

// ----------------------------------------------------------------------------
bool main::Is2KPlus()
{
	OSVERSIONINFO vi = { sizeof(vi) };
	GetVersionEx(&vi);
	return (vi.dwMajorVersion >  5) ||
		   (vi.dwMajorVersion == 5  && vi.dwMinorVersion >= 0);
}

// ----------------------------------------------------------------------------
bool main::IsXPPlus()
{
	OSVERSIONINFO vi = { sizeof(vi) };
	GetVersionEx(&vi);
	return (vi.dwMajorVersion >  5) ||
		   (vi.dwMajorVersion == 5  && vi.dwMinorVersion > 0);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::Detokenize(ctstring& str, LPCTSTR app)
{
	return TokDetokEnize(str, app, false);
}

// ----------------------------------------------------------------------------
tstring main::Tokenize(ctstring& str, LPCTSTR app)
{
	return TokDetokEnize(str, app, true);
}

// ----------------------------------------------------------------------------
tstring main::TokDetokEnize(ctstring& str, LPCTSTR app, bool tokenize)
{
	tchar prg[ MAX_PATH],  sys[ MAX_PATH], win[ MAX_PATH];
	tchar drv[_MAX_DRIVE], dir[_MAX_DIR],  fnm[_MAX_FNAME], adir[MAX_PATH];

	tstring ret = str;

	if( app )
	{
		string::split(app, drv, dir, fnm, NULL);
		_stprintf(adir, _T("%s%s"), drv, dir);
		adir[_tcslen(adir)-1] = _T('\0'); // get rid of trailing slash
	}

	SHGetSpecialFolderPath(NULL, prg, CSIDL_PROGRAM_FILES, FALSE);
	GetSystemDirectory (sys, SIZEOF(sys));
	GetWindowsDirectory(win, SIZEOF(win));

//	LPCTSTR  tokens[] = { _T("%ProgramFiles%"), _T("%System%"), _T("%Windows%"), _T("%appdrive%"), _T("%appdir%"), _T("%appname%") };
//	LPCTSTR  values[] = { prg,                  sys,            win,             drv,              adir,           fnm };
	LPCTSTR  tokens[] = { _T("%ProgramFiles%"), _T("%System%"), _T("%Windows%") };
	LPCTSTR  values[] = { prg,                  sys,            win };
	int      numtok   =   SIZEOF(tokens) - (app ? 0 : 3);
	LPCTSTR* fnds     =   tokenize ? values : tokens;
	LPCTSTR* reps     =   tokenize ? tokens : values;

	for( int t = 0; t < SIZEOF(tokens); t++ )
		ret = Tokenize(ret, fnds[t], reps[t]);

	return ret;
}

// ----------------------------------------------------------------------------
tstring main::Tokenize(ctstring& str, LPCTSTR fnd, LPCTSTR rep)
{
	tstring ret = str;

	if( ret.size() && fnd && *fnd && rep )
	{
		int l = tstring::npos;
		int n = _tcslen (fnd);
		while( (l = ret.find(fnd)) != tstring::npos )
			ret.replace(l, n, rep);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void main::GetIniSects(BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings& sects)
{
	tstrings dummy;
	GetIniSectVals(NULL, pIni, nIni, iniPath, sects, dummy);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetIniSectVal(LPCTSTR sect, LPCTSTR key, BYTE* pIni, int nIni)
{
	tstring  ret;
	tstrings keys, vals;

	GetIniSectVals(sect, pIni, nIni, NULL, keys, vals);

	for( size_t k = 0; k < keys.size(); k++ )
	{
		if( _tcsicmp(keys[k].c_str(), key) == 0 )
		{
			ret = vals[k];
			break;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
void main::GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, keyvals& kvs)
{
	kvs.clear();

	tstrings keys, vals;
	GetIniSectVals(sect, pIni, nIni, iniPath, keys, vals);

	tstringIt kIt = keys.begin();
	tstringIt vIt = vals.begin();

	for( ; kIt != keys.end(); ++kIt, ++vIt )
		kvs.insert(keyvalVT(*kIt, *vIt));
}

// ----------------------------------------------------------------------------
void main::GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, jpeKeyVal* jkvs, int njkvs)
{
	tstrings                                  keys, vals;
	GetIniSectVals(sect, pIni, nIni, iniPath, keys, vals);

	tstringIt kbIt = keys.begin();
	tstringIt keIt = keys.end();
	tstringIt vbIt = vals.begin();

	for( tstringIt kIt = kbIt, vIt = vbIt; kIt != keIt; ++kIt, ++vIt )
	{
		for( int s = 0; s < njkvs; s++ )
		{
			if( _tcsicmp(kIt->c_str(), jkvs[s].str) ) continue;

			switch( jkvs[s].typ )
			{
			case jkvBool:  *((bool*)    jkvs[s].val) =                   *vIt == _T("1");          break;
			case jkvByte:  *((BYTE*)    jkvs[s].val) = (BYTE)    _ttoi   (vIt->c_str());           break;
			case jkvColor: *((COLORREF*)jkvs[s].val) = (COLORREF)_tcstoul(vIt->c_str(), NULL, 10); break;
			case jkvDword: *((DWORD*)   jkvs[s].val) = (DWORD)   _tcstoul(vIt->c_str(), NULL, 10); break;
			case jkvInt64: *((int64*)   jkvs[s].val) = (int64)   _ttoi64 (vIt->c_str());           break;
			case jkvTStr:  *((tstring*) jkvs[s].val) =                   *vIt;                     break;
			}

			break;
		}
	}
}

// ----------------------------------------------------------------------------
void main::GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings& keys, tstrings& vals)
{
	if( pIni && nIni )
	{
		BYTE* pData = pIni;
		LPSTR text  = NULL;
		int   size  = 0;

		if( pData )
		{
			size =  nIni;
			text = (LPSTR)(new BYTE[size]);
			memcpy (text,  pData, size);
		}

		if( text && size )
		{
			if( sect )
			{
				#ifdef _UNICODE
				astring asect = string::WCharToChar(sect);
				#else
				astring asect = sect;
				#endif
				int     slen  = asect.size();
				int     e     = size - slen - 2;
				bool    fnd   = false;
				int     b;

				for( b = 0; b < size; b++ )
				{
					if( text[b] < ' ' )
						text[b] = '\0';
				}

				for( b = 0; b < e; b++ )
				{
					if( text[b] == '[' )
					{
						if( !b || (b && text[b-1] != ';') )
						{
							fnd = true;
							for( int s = 0; s < slen; s++ )
							{
								if( text[b+1+s] != asect[s] )
								{
									fnd = false;
									break;
								}
							}

							if( fnd )
							{
								if( text[b+1+slen] != ']' )
									fnd = false;
								else
									break;
							}
						}
					}
				}

				if( fnd )
				{
					int   l;
					LPSTR eq;
					l  =  strlen(text+b);
					b +=  l + 2;
					e  =  size;

					while( b < e )
					{
						l = strlen(text+b);
						if( text[b] == '[' ) break;
						if( text[b] != ';' && (eq = strchr(text+b, '=')) )
						{
							*eq = '\0';

							#ifdef _UNICODE
							keys.push_back(string::CharToWChar(text+b));
							vals.push_back(string::CharToWChar(eq  +1));
							#else
							keys.push_back(text+b);
							vals.push_back(eq  +1);
							#endif
						}

						b += l + 2;
					}
				}
			}
			else
			{
				int  b;
				for( b = 0; b < size; b++ )
				{
					if( text[b] < ' ' )
						text[b] = '\0';
				}

				b = 0;
				tstring  line;
				tstrings lines;
				int      s;

				while( b < size )
				{
					#ifdef _UNICODE
					line = string::CharToWChar(text+b);
					#else
					line = text+b;
					#endif
					if( line.size() )
						lines.push_back(line);
					b += line.size() + 1;
				}

				for( tstringIt lIt = lines.begin(); lIt != lines.end(); ++lIt )
				{
					s = lIt->size();

					if( s            >   2      &&
						lIt->at(0)   == _T('[') &&
						lIt->at(s-1) == _T(']') )
					{
						keys.push_back(lIt->substr(1, s-2));
					}
				}
			}

			delete [] text;
		}

		return;
	}

	DWORD  size = 4096, res;
	tchar* data = NULL;

	while( true )
	{
		data  = new tchar[size];
		res   = sect ? GetPrivateProfileSection(sect, data, size, iniPath)
					 : GetPrivateProfileSectionNames (data, size, iniPath);
		if( res <  size-2 ) break;
		delete  [] data;
		size *= 2;
	}

	int    s;
	tchar *e, *v, *k = data;

	// from VC win64 tchar.h
	#define _strspnp(_cpc1, _cpc2) ((*((_cpc1)+strspn(_cpc1,_cpc2))) ? ((_cpc1)+strspn(_cpc1,_cpc2)) : NULL)

	while( *k )
	{
		s = _tcslen(k);

		if( sect )
		{
			if( (e = _tcschr(k, _T('='))) && (v = _tcsspnp(e+1, _T(" \t"))) && *v )
			{
				*e = _T('\0');
				keys.push_back(k);
				vals.push_back(v);
			}
		}
		else
		{
			keys.push_back(k);
		}

		k += s + 1;
	}

	delete [] data;
}

// ----------------------------------------------------------------------------
void main::GetIniSects(BYTE* pIni, int nIni, tstrings& keys)
{
	if( !pIni || !nIni ) return;

	LPSTR  text = (LPSTR)(new BYTE[nIni]);
	memcpy(text, pIni, nIni);

	int  b;
	for( b = 0; b < nIni; b++ )
	{
		if( text[b] < ' ' )
			text[b] = '\0';
	}

	tstring  line;
	tstrings lines;
	int      s;

	b = 0;
	while( b < nIni )
	{
		#ifdef _UNICODE
		line = string::CharToWChar(text+b);
		#else
		line = text+b;
		#endif
		if( line.size() )
			lines.push_back(line);
		b   += line.size() + 1;
	}

	for( tstringIt lIt = lines.begin(); lIt != lines.end(); ++lIt )
	{
		s = lIt->size();

		if( s            >   2      &&
			lIt->at(0)   == _T('[') &&
			lIt->at(s-1) == _T(']') )
		{
			keys.push_back(lIt->substr(1, s-2));
		}
	}

	delete [] text;
}

// ----------------------------------------------------------------------------
void main::GetIniSectsVals(BYTE* pIni, int nIni, iniData& data)
{
	if( !pIni || !nIni ) return;

	LPTSTR text = (LPTSTR)(new tchar[nIni]);
	memcpy(text, pIni, nIni*sizeof(tchar));

	int  p;
	for( p = 0; p < nIni; p++ )
	{
		if( text[p] < _T(' ') )
			text[p] = _T('\0');
	}

	array<LPTSTR> lines;
	int           s;

	p = 0;
	while( p < nIni )
	{
		s  = _tcslen(text+p);
		if( s ) lines.push_back(text+p);
		p += s + 1;
	}

	LPTSTR   b, e;
	sectData datum;
	sectVal  keyval;
	tstring  line;

	for( array<LPTSTR>::iterator lIt = lines.begin(); lIt != lines.end(); ++lIt )
	{
		b = *lIt;
		s = _tcslen(b);

		if( (s > 2) && (b[0] == _T('[')) && (b[s-1] == _T(']')) )
		{
			if( datum.sect.size() )
				data.push_back(datum);

			b[s-1]     = _T('\0');
			datum.sect = b+1;
			datum.data.clear();
		}
		else
		{
			e = NULL;

			if( (s > 2) && (b[0] != _T(';')) && ((e = _tcsrchr(b, _T('='))) != NULL) )
			{
				*e         = _T('\0');
				keyval.key = b;
				keyval.val = e+1;
				datum.data.push_back(keyval);
			}
		}
	}

	if( datum.sect.size() )
		data.push_back(datum);

	delete [] text;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetJPESpecialFolder(int folder)
{
	// default redirected special folder relative paths
	// taken from jauntePE dll's portaWFS::SetWFSA function

	static LPCTSTR relPaths[] =
	{
		_T("User\\Desktop"),							// 00  0
		_T("Internet"),									// 01  1
		_T("User\\StartMenu\\Programs"),				// 02  2
		_T("Computer\\Controls"),						// 03  3
		_T("Computer\\Printers"),						// 04  4
		_T("User\\Documents"),							// 05  5
		_T("User\\Favorites"),							// 06  6
		_T("User\\StartMenu\\Programs\\Startup"),		// 07  7
		_T("User\\Recent"),								// 08  8
		_T("User\\SendTo"),								// 09  9
		_T("Desktop\\RecycleBin"),						// 0a 10
		_T("User\\StartMenu"),							// 0b 11
		_T("User\\Documents"),							// 0c 12
		_T("User\\Documents\\Music"),					// 0d 13
		_T("User\\Documents\\Video"),					// 0e 14
		_T("Unknown"),									// 0f 15
		_T("User\\Desktop"),							// 10 16
		_T("Drives"),									// 11 17
		_T("Network"),									// 12 18
		_T("User\\NetHood"),							// 13 19
		_T("Windows\\Fonts"),							// 14 20
		_T("User\\Templates"),							// 15 21
		_T("Common\\StartMenu"),						// 16 22
		_T("Common\\StartMenu\\Programs"),				// 17 23
		_T("Common\\StartMenu\\Programs\\Startup"),		// 18 24
		_T("Common\\Desktop"),							// 19 25
		_T("User\\AppData"),							// 1a 26
		_T("User\\PrintHood"),							// 1b 27
		_T("User\\Local\\AppData"),						// 1c 28
		_T("Alt\\Startup"),								// 1d 29
		_T("Common\\Alt\\Startup"),						// 1e 30
		_T("Common\\Favorites"),						// 1f 31
		_T("User\\Local\\INetCache"),					// 20 32
		_T("User\\Cookies"),							// 21 33
		_T("User\\Local\\History"),						// 22 34
		_T("Common\\AppData"),							// 23 35
		_T("Windows"),									// 24 36
		_T("Windows\\System"),							// 25 37
		_T("ProgramFiles"),								// 26 38
		_T("User\\Documents\\Pictures"),				// 27 39
		_T("User"),										// 28 40
		_T("Windows\\System"),							// 29 41
		_T("ProgramFiles"),								// 2a 42
		_T("ProgramFiles\\Common"),						// 2b 43
		_T("ProgramFiles\\Common"),						// 2c 44
		_T("Common\\Templates"),						// 2d 45
		_T("Common\\Documents"),						// 2e 46
		_T("Common\\StartMenu\\Programs\\AdminTools"),	// 2f 47
		_T("User\\StartMenu\\Programs\\AdminTools"),	// 30 48
		_T("Connections"),								// 31 49
		_T("Unknown"),									// 32 50
		_T("Unknown"),									// 33 51
		_T("Unknown"),									// 34 52
		_T("Common\\Documents\\Music"),					// 35 53
		_T("Common\\Documents\\Pictures"),				// 36 54
		_T("Common\\Documents\\Video"),					// 37 55
		_T("Windows\\Resources"),						// 38 56
		_T("User\\Local\\Resources"),					// 39 57
		_T("Common\\OEM"),								// 3a 58
		_T("User\\Local\\AppData\\CDBurnArea"),			// 3b 59
		_T("Unknown"),									// 3c 60
		_T("ComputersNearMe"),							// 3d 61
		_T("")                                          // 3e 62
	};

	tstring ret;

	if( folder >= 0 && folder < SIZEOF(relPaths) )
		ret     = relPaths[folder];

	return  ret;
}

// ----------------------------------------------------------------------------
int main::GetJPESpecialFolder(ctstring& path)
{
	int     ret  = -1;
	tstring jpep =  gRuntime.wrkpath + _T("\\JPE\\");

	if( _tcsnicmp(path.c_str(), jpep.c_str(), jpep.size()) == 0 )
	{
		tstring fold;
		size_t  size, len = 0;

		jpep = path.substr(jpep.size());

		for( int f = 0; f < 256; f++ )
		{
			fold = GetJPESpecialFolder(f);
			size = fold.size();

			if( size && _tcsnicmp(jpep.c_str(), fold.c_str(), size) == 0 )
			{
				if( size > len )
				{
					len  = size;
					ret  = f;
				}
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
int main::GetJPESpecialFolder(ctstring& path, tstring& subf)
{
	int fold  =  GetJPESpecialFolder(path);
	if( fold != -1 )
	{
		tstring  jpep = gRuntime.wrkpath + _T("\\JPE\\");
		tstring  spcl = GetJPESpecialFolder(fold);
		subf          = path.substr(jpep.size()+spcl.size());
	}

	return fold;
}

// ----------------------------------------------------------------------------
tstring main::GetJPESpecialFolderPath(ctstring& path)
{
	tstring fold;
	tstring retp = path;
	tstring jpep = gRuntime.wrkpath + _T("\\JPE\\");

	if( _tcsnicmp(path.c_str(), jpep.c_str(), jpep.size()) == 0 )
	{
		tstring fold;
		size_t  size, len = 0;

		jpep = path.substr(jpep.size());

		for( int f = 0; f < 256; f++ )
		{
			fold = GetJPESpecialFolder(f);
			size = fold.size();

			if( size && _tcsnicmp(jpep.c_str(), fold.c_str(), size) == 0 )
			{
				if( size > len )
				{
					len  = size;
					retp = fold;
				}
			}
		}
	}

	return retp;
}

// ----------------------------------------------------------------------------
tstring main::GetJPESpecialFolderSyst(ctstring& path, bool exact)
{
	tstring fold;
	tstring retp = path;
	tstring jpep = gRuntime.wrkpath + _T("\\JPE\\");

	if( _tcsnicmp(path.c_str(), jpep.c_str(), jpep.size()) == 0 )
	{
		tstring fold;
		size_t  size, len = 0;

		jpep = path.substr(jpep.size());

		for( int f = 0; f < 256; f++ )
		{
			fold = GetJPESpecialFolder(f);
			size = fold.size();

			if( exact )
			{
				if( size && _tcsicmp(jpep.c_str(), fold.c_str()) == 0 )
				{
					if( size > len )
					{
						len  = size;
						retp = main::LoadText(shell::GetSpecialFolder(f));
					}
				}
			}
			else
			{
				if( size && _tcsnicmp(jpep.c_str(), fold.c_str(), size) == 0 )
				{
					if( size > len )
					{
						len  = size;
						retp = main::LoadText(shell::GetSpecialFolder(f));
					}
				}
			}
		}
	}

	return retp;
}

// ----------------------------------------------------------------------------
tstring main::GetJPESpecialFolderSystSubf(ctstring& path)
{
	tstring retp = path, subf;
	int     fold = GetJPESpecialFolder(path, subf);

	if( fold != -1 )
	{
		tstring spcl = shell::GetSpecialFolderPath(fold);
		if( spcl.size() )
			retp = spcl + subf;
	}

	return retp;
}

// ----------------------------------------------------------------------------
int main::GetJPESpecialFolderName(ctstring& name)
{
	int ret = -1;

	for( int f = 0; f < 256; f++ )
	{
		if( GetJPESpecialFolder(f) == name )
		{
			ret = f;
			break;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT CALLBACK GOFNHookProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( uMsg == WM_INITDIALOG )
	{
		HWND hCtrl;

		if(  hCtrl = GetDlgItem(GetParent(hDlg), cmb2) ) // dropdown combobox for path hierarchy
			 EnableWindow(hCtrl, FALSE);

		hCtrl = NULL;
		while( hCtrl = FindWindowEx(GetParent(hDlg), hCtrl, _T("ToolbarWindow32"), NULL) )
			 EnableWindow(hCtrl, FALSE);
	}

	return 1;
}

// ----------------------------------------------------------------------------
tstring main::GetOpenFile(HWND hWnd, LPCTSTR* typs, LPCTSTR* exts, int numExt, LPCTSTR title, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly, bool jpeOnly)
{
	OPENFILENAME ofn;
	#define      FSIZE          MAX_PATH*100
	tchar*       file         = new tchar[FSIZE];
	tchar*       fileName     = new tchar[FSIZE];
	LPCTSTR      filterToken  = _T("@");
	tchar        filter[1024] = _T("");
	tstring      path         = _T("");

	*file       = _T('\0');
	*fileName   = _T('\0');
	fileNameStr = _T("");

	for( int e = 0; e < numExt; e++ )
	{
		_stprintf(filter+_tcslen(filter), _T("%s%s%s%s%s"),
				  main::LoadText(typs[e]).c_str(), filterToken, exts[e], filterToken,
				  e == numExt-1 ? filterToken : _T(""));
	}

	LPTSTR  f  =  filter;

	while( *f )
	{
		if( *f == filterToken[0] )
			*f = _T('\0');
		f++;
	}

	ZeroMemory(&ofn, sizeof(ofn));

	tstring ttlstr      = main::LoadText(title);

//#ifdef _WIN2K
//	ofn.lStructSize     = OSVersion() >= osWin2K ? sizeof(ofn) : OPENFILENAME_SIZE_VERSION_400;
//	ofn.lStructSize     = OPENFILENAME_SIZE_VERSION_400;
//#else
	ofn.lStructSize     = sizeof(ofn);
//#endif

	ofn.hwndOwner       = hWnd;
	ofn.lpstrFilter     = filter;
	ofn.lpstrFile       = file;
	ofn.nMaxFile        = FSIZE;
	ofn.lpstrFileTitle  = fileName;
	ofn.nMaxFileTitle   = FSIZE;
	ofn.lpstrInitialDir = initialDir.size() ? initialDir.c_str()   : NULL;
	ofn.lpstrTitle      = ttlstr.c_str();

//	ofn.Flags           = OFN_ENABLEHOOK    | OFN_ENABLESIZING     | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	ofn.Flags           = OFN_ENABLESIZING  | OFN_EXPLORER         | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	ofn.Flags          |= multiple          ? OFN_ALLOWMULTISELECT : 0;
#ifdef _WIN2K
	ofn.Flags          |= OFN_DONTADDTORECENT;
#endif

//	ofn.lpfnHook        = GetFNHookProc;
	ofn.lpfnHook        = NULL;

	if( jpeOnly )
	{
		ofn.Flags      |= OFN_ENABLEHOOK;
		ofn.lpfnHook    = GOFNHookProc;
	}

	if( readOnly )
		ofn.Flags |= OFN_HIDEREADONLY;

	if( ofn.lpstrInitialDir == NULL )
	{
		tchar                        dtopPath[MAX_PATH];
		SHGetSpecialFolderPath(NULL, dtopPath, CSIDL_DESKTOP, FALSE);

		initialDir          = dtopPath;
		ofn.lpstrInitialDir = initialDir.c_str();
	}

	if( GetOpenFileName(&ofn) )
	{
		tchar curDir[MAX_PATH];
		GetCurrentDirectory(SIZEOF(curDir), curDir);

		if( multiple )
		{
			path     = _T("");
			tchar* p =  file + _tcslen(file) + 1;

			if( !(*p) )
			{
				path =  tstring(_T("\"")) + file + _T("\"");
			}
			else
			{
				while( *p )
				{
					if( path.size() ) path += _T(" ");

					path +=  tstring(_T("\"")) + file + CHILDDIR + p + _T("\"");
					p    += _tcslen(p) + 1;
				}
			}
		}
		else
			path = file;

		initialDir  = curDir;
		fileNameStr = fileName;
	}

	delete [] file;
	delete [] fileName;

	return tstring(path);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT CALLBACK GSFNHookProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( uMsg == WM_INITDIALOG )
	{
		HWND hCtrl;

		if(  hCtrl = GetDlgItem(GetParent(hDlg), cmb1) ) // "Save as type:" combo box
			 EnableWindow(hCtrl, FALSE);

		if(  hCtrl = GetDlgItem(GetParent(hDlg), stc3) ) // "File name:" static control
			 SetWindowText(hCtrl, _T("Folder name:"));
	}

	return 1;
}

// ----------------------------------------------------------------------------
tstring main::GetSaveFile(HWND hWnd, LPCTSTR* typs, LPCTSTR* exts, int numExt, LPCTSTR title, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly)
{
	OPENFILENAME ofn;
	#define      FSIZE          MAX_PATH*100
	tchar*       file         = new tchar[FSIZE];
	tchar*       fileName     = new tchar[FSIZE];
	LPCTSTR      filterToken  = _T("@");
	tchar        filter[1024] = _T("");
	tstring      path         = _T("");

	_tcscpy(file, fileNameStr.c_str());

//	*file       = _T('\0');
	*fileName   = _T('\0');
	fileNameStr = _T("");

	for( int e = 0; e < numExt; e++ )
	{
		_stprintf(filter+_tcslen(filter), _T("%s%s%s%s%s"),
				  typs[e], filterToken, exts[e], filterToken,
				  e == numExt-1 ? filterToken : _T(""));
	}

	LPTSTR  f  =  filter;

	while( *f )
	{
		if( *f == filterToken[0] )
			*f = _T('\0');
		f++;
	}

	ZeroMemory(&ofn, sizeof(ofn));

	tstring ttlstr      = main::LoadText(title);

//#ifdef _WIN2K
//	ofn.lStructSize     = OSVersion() >= osWin2K ? sizeof(ofn) : OPENFILENAME_SIZE_VERSION_400;
//	ofn.lStructSize     = OPENFILENAME_SIZE_VERSION_400;
//#else
	ofn.lStructSize     = sizeof(ofn);
//#endif

	ofn.hwndOwner       = hWnd;
	ofn.lpstrFilter     = filter;
	ofn.lpstrFile       = file;
	ofn.nMaxFile        = FSIZE;
	ofn.lpstrFileTitle  = fileName;
	ofn.nMaxFileTitle   = FSIZE;
	ofn.lpstrInitialDir = initialDir.size() ? initialDir.c_str()   : NULL;
	ofn.lpstrTitle      = ttlstr.c_str();

//	ofn.Flags           = OFN_ENABLEHOOK    | OFN_ENABLESIZING     | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
//	ofn.Flags           = OFN_ENABLESIZING  | OFN_EXPLORER         | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	ofn.Flags           = OFN_ENABLESIZING  | OFN_EXPLORER         | OFN_NOCHANGEDIR;
	ofn.Flags          |= multiple          ? OFN_ALLOWMULTISELECT : 0;
#ifdef _WIN2K
	ofn.Flags          |= OFN_DONTADDTORECENT;
#endif

//	ofn.lpfnHook        = GetFNHookProc;
	ofn.lpfnHook        = NULL;

	ofn.Flags          |= OFN_ENABLEHOOK;
	ofn.lpfnHook        = GSFNHookProc;

	if( readOnly )
		ofn.Flags |= OFN_HIDEREADONLY;

	if( ofn.lpstrInitialDir == NULL )
	{
		tchar                        dtopPath[MAX_PATH];
		SHGetSpecialFolderPath(NULL, dtopPath, CSIDL_DESKTOP, FALSE);

		initialDir          = dtopPath;
		ofn.lpstrInitialDir = initialDir.c_str();
	}

	if( GetSaveFileName(&ofn) )
	{
		tchar curDir[MAX_PATH];
		GetCurrentDirectory(SIZEOF(curDir), curDir);

		if( multiple )
		{
			path     = _T("");
			tchar* p =  file + _tcslen(file) + 1;

			if( !(*p) )
			{
				path =  file;
			}
			else
			{
				while( *p )
				{
					if( path.size() ) path += _T(" ");

					path +=  tstring(_T("\"")) + file + CHILDDIR + p + _T("\"");
					p    += _tcslen(p) + 1;
				}
			}
		}
		else
			path = file;

		initialDir  = curDir;
		fileNameStr = fileName;
	}

	delete [] file;
	delete [] fileName;

	return tstring(path);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetWndText(HWND hWnd)
{
	int     size = GetWindowTextLength(hWnd);
	tchar*  text = new tchar[size+2];
	tstring str;

	if( GetWindowText(hWnd, text, size+1) ) str = text;
	delete [] text;

	return str;
}

// ----------------------------------------------------------------------------
void main::SetWndText(HWND hWnd)
{
	tstring sProp = gRuntime.appname + _T("WndTxt");
	int     index = (int)GetProp(hWnd, sProp.c_str());
	tstring text;

	if( index )
	{
		text  = gWndTxts[index-1];
	}
	else
	{
		text  = GetWndText(hWnd);
		index = gWndTxts.size() + 1;
		SetProp(hWnd, sProp.c_str(), (HANDLE)index);
		gWndTxts.push_back(text);
	}

	if( text.size() )
	{
		text = LoadText(text);
		::SetWindowText(hWnd, text.c_str());
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::ConvText(ctstring& txt, ctstring* sis, ctstring* sos, int cnt)
{
	tstring ret = txt;

	for( int s = 0; s < cnt; s++ )
	{
		int     i = tstring::npos;
		while( (i = ret.find(sis[s])) != tstring::npos )
			ret.replace(i, sis[s].size(), sos[s]);
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring main::LoadText(LPCTSTR txt)
{
	static ctstring sis[] = { _T("\\n"), _T("\\N"), _T("\\r"), _T("\\R") };
	static ctstring sos[] = { _T("\n"),  _T("\n"),  _T("\r"),  _T("\r")  };
	static const    cnt   =   SIZEOF(sis);

	tstring  ret = ConvText(txt, sos, sis, cnt);
	keyvalIt it  = gLocales.find(ret);

	if( it != gLocales.end() )
		ret = it->second;

	return ConvText(ret, sis, sos, cnt);
}

// ----------------------------------------------------------------------------
tstring main::LoadText(ctstring& txt)
{
	return LoadText(txt.c_str());
}

// ----------------------------------------------------------------------------
tstring main::LoadText(UINT tid)
{
	tstring  ret;
//	tstring  nbr = string::totstr((ulong)tid);
	tstring  nbr = string::totstr((int)tid);
	keyvalIt it  = gStrings.find (nbr);

	if( it != gStrings.end() )
		ret = it->second;
	else
	{
		const  len = 32767;
		tchar* str = new tchar[len+1];
		*str       = _T('\0');
		bool   ok1 = LoadString(gRuntime.hModule, tid, str, len) > 0;
		ret        = str;
		delete []    str;
	}

	return LoadText(ret);
}

// ----------------------------------------------------------------------------
void main::LoadText(HMENU hMenu)
{
	size_t  tab;
	tstring str, key;
	tchar   txt[1024];

	int          n   =   GetMenuItemCount(hMenu);
	MENUITEMINFO mii = { sizeof(mii), MIIM_DATA | MIIM_ID | MIIM_TYPE, 0, 0, 0, NULL, NULL, NULL, 0, txt, SIZEOF(txt) };

	for( int i = 0; i < n; i++ )
	{
		mii.dwTypeData = txt;
		mii.cch        = SIZEOF(txt);

		if( !GetMenuItemInfo(hMenu, i, TRUE, &mii) || !mii.cch ) continue;
		if( mii.wID >= IDC_PACKAGE_1 && mii.wID < IDC_PACKAGE_1+gProps.recents.size() ) continue;

		if( mii.dwItemData )
		{
			_tcscpy(txt, gMnuItms[mii.dwItemData-1].c_str());
		}
		else
		{
			gMnuItms.push_back(txt);
			mii.dwItemData = gMnuItms.size();
		}

		str = txt;
		tab = str.find(_T("\t"));

		if( tab == tstring::npos )
			str =  LoadText(str);
		else
		{
			key =  str.substr(tab);
			str =  str.substr(0, tab);
//			str =  LoadText(str) + _T("\t") + key;
			str =  LoadText(str) + key;
		}

		_tcscpy(txt, str.c_str());

		SetMenuItemInfo(hMenu, i, TRUE, &mii);

		if( GetSubMenu(hMenu, i) )
			LoadText(GetSubMenu(hMenu, i));
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::CleanDir(LPCTSTR path, LPCTSTR match)
{
	tchar   from[MAX_PATH+1];
	_tcscpy(from, path);
	_tcscat(from, CHILDDIR);
	_tcscat(from, match);
	from[_tcslen(from)+1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_DELETE, from, NULL };
	return shell::FileOps(fo);
}

// ----------------------------------------------------------------------------
bool main::CopyDir(LPCTSTR _from, LPCTSTR _to)
{
	tchar   from[MAX_PATH+1], to[MAX_PATH+1];
	_tcscpy(from, _from);
	_tcscat(from, _T("\\*.*"));
	_tcscpy(to,   _to);
	from[_tcslen(from)+1] = _T('\0');
	to  [_tcslen(to)  +1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_COPY, from, to };
	return shell::FileOps(fo);
}

// ----------------------------------------------------------------------------
bool main::MoveDir(LPCTSTR _from, LPCTSTR _to)
{
	tchar   from[MAX_PATH+1], to[MAX_PATH+1];
	_tcscpy(from, _from);
	_tcscat(from, _T("\\*.*"));
	_tcscpy(to,   _to);
	from[_tcslen(from)+1] = _T('\0');
	to  [_tcslen(to)  +1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_MOVE, from, to };
	return shell::FileOps(fo);
}

// ----------------------------------------------------------------------------
int64 main::SizeDir(LPCTSTR path)
{
	tstrings files;
	int64    tsize = 0;

	if( FindFiles(path, NULL, 0, true, files) )
	{
		tstringIt fbIt = files.begin();
		tstringIt feIt = files.end();

		for( tstringIt fIt = fbIt; fIt != feIt; ++fIt )
		{
			tsize += path::Size(*fIt);
		}
	}

	return tsize;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::FindFiles(LPCTSTR dirpath, LPCTSTR filter, tstrings& fndpaths)
{
	WIN32_FIND_DATA wfd;
	tstring         fulpath;
	tstring         dirp  = dirpath;
	tstring         mask  = dirp + CHILDDIR + filter;
	HANDLE          hFind = FindFirstFile(mask.c_str(), &wfd);
	bool            okay  = hFind != INVALID_HANDLE_VALUE;

	while( okay )
	{
#ifdef _DEBUG
		if( wfd.cFileName[0] != _T('.') )
#else
		if( _tcscmp(wfd.cFileName, _T(".")) && _tcscmp(wfd.cFileName, _T("..")) )
#endif
		{
			fulpath = dirp + CHILDDIR + wfd.cFileName;
			fndpaths.push_back(fulpath);
		}

		okay = FindNextFile(hFind, &wfd) == TRUE;
	}

	if( hFind != INVALID_HANDLE_VALUE ) FindClose(hFind);

	return fndpaths.size() > 0;
}

// ----------------------------------------------------------------------------
bool main::FindFiles(LPCTSTR dirpath, LPCTSTR exts[], int nexts, bool fndsubs, tstrings& fndpaths)
{
	WIN32_FIND_DATA wfd;
	tstring         fulpath;
	tchar           ext[_MAX_EXT];
	tstring         dirp  = dirpath;
	tstring         mask  = dirp + _T("\\*.*");
	HANDLE          hFind = FindFirstFile(mask.c_str(), &wfd);
	bool            okay  = hFind != INVALID_HANDLE_VALUE;

	while( okay )
	{
#ifdef _DEBUG
		if( wfd.cFileName[0] != _T('.') )
#else
		if( _tcscmp(wfd.cFileName, _T(".")) && _tcscmp(wfd.cFileName, _T("..")) )
#endif
		{
			fulpath = dirp + CHILDDIR + wfd.cFileName;

			if( !exts || !nexts )
			{
				fndpaths.push_back(fulpath);
			}
			else
			{
				string::split(fulpath, NULL, NULL, NULL, ext);

				for( int e = 0; e < nexts; e++ )
				{
					if( _tcsicmp(ext, exts[e]) == 0 )
					{
						fndpaths.push_back(fulpath);
						break;
					}
				}
			}

			if( fndsubs )
			{
				if( (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
					FindFiles(fulpath.c_str(), exts, nexts, fndsubs, fndpaths);
			}
		}

		okay = FindNextFile(hFind, &wfd) == TRUE;
	}

	if( hFind != INVALID_HANDLE_VALUE ) FindClose(hFind);

	return fndpaths.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::PathsList(ctstring& pathsQuoted, tstrings& paths)
{
	tstring path, newf;
	size_t  b = 0; // double quote to start off the first path

	while( b < pathsQuoted.size() )
	{
		size_t e =  pathsQuoted.find(_T('\"'), b+1); // double quote to end the current path
		if(    e == tstring::npos ) break;

		path = e > b+1 ? pathsQuoted.substr(b+1, e-b-1) : _T("");

		if( path.size() && path::Exists(path) )
		{
			paths.push_back(path);
		}

		b = e + 2; // point to the next path's starting double quote
	}

	return paths.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BYTE* main::ReadFile(ctstring& path, DWORD& size)
{
	size = 0;
	if( !path::Exists(path) ) return NULL;

	HANDLE hFile = NULL;
	int    tryit = 4;

	while( --tryit )
	{
		hFile = CreateFile(path.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
		if( hFile != INVALID_HANDLE_VALUE ) break;
	}

	if( hFile  == INVALID_HANDLE_VALUE ) return NULL;

	DWORD fSize = GetFileSize(hFile, NULL);
	if(  !fSize ) return NULL;

	DWORD nRead = 0;
	BYTE* pBuff = new BYTE[fSize];
	bool  rOkay = ::ReadFile(hFile, pBuff, fSize, &nRead, NULL) == TRUE;

	CloseHandle(hFile);

	if( !rOkay || !nRead || (nRead != fSize) )
	{
		delete [] pBuff;
		return NULL;
	}

	size = fSize;
	return pBuff;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::QuickDir(bool predir, bool postdir)
{
//	tstring       ret = gProps.lastQwk.size() ? tstring(QWIKSDNM)+CHILDDIR+gProps.lastQwk : QUICKDNM;
	tstring       ret = _T("Quickie");
	if( predir  ) ret = CHILDDIR + ret;
	if( postdir ) ret = ret + CHILDDIR;
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void main::SetCursor(bool wait)
{
	::SetCursor(LoadCursor(NULL, wait ? IDC_WAIT : IDC_ARROW));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void main::SetStatusText(HWND hDlg, ctstring& text)
{
	SetStatusText(hDlg, text.c_str());
}

// ----------------------------------------------------------------------------
void main::SetStatusText(HWND hDlg, LPCTSTR text)
{
	tstring stat = text && *text ? text : main::LoadText(_T("Ready"));
	SendDlgItemMessage(hDlg, IDC_STATUSBAR, SB_SETTEXT, 0, (LPARAM)stat.c_str());
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dlg
{
void Init(HWND hDlg);
void Quit(HWND hDlg);
void Hook(int thread, bool on, HWND hWnd=NULL, HICON hIconSm=NULL, HICON hIconLg=NULL);

LRESULT CALLBACK CallWndProc(int nCode, WPARAM wParam, LPARAM lParam);

static HHOOK ghCWHook[] = { NULL, NULL, NULL, NULL };
static DWORD ghCWThrd[] = { 0,    0,    0,    0    };
static HWND  ghWnd      =   NULL;
static HICON ghIconSm   =   NULL;
static HICON ghIconLg   =   NULL;
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void dlg::Hook(int thread, bool on, HWND hWnd, HICON hIconSm, HICON hIconLg)
{
	if( thread >= 0 && thread < SIZEOF(ghCWHook) )
	{
		if( on )
		{
			if( ghCWHook[thread] == NULL )
			{
				ghCWThrd[thread] =  GetCurrentThreadId();
				ghCWHook[thread] =  SetWindowsHookEx(WH_CALLWNDPROC, CallWndProc, NULL, ghCWThrd[thread]);

				ghWnd    = hWnd;
				ghIconSm = hIconSm;
				ghIconLg = hIconLg;
			}
		}
		else
		{
			if( ghCWHook[thread] )
				UnhookWindowsHookEx(ghCWHook[thread]);

			ghCWHook[thread] = NULL;
			ghCWThrd[thread] = 0;
		}
	}
}

// ----------------------------------------------------------------------------
void dlg::Init(HWND hDlg)
{
	RECT pr, cr;

	GetWindowRect(IsWindow(ghWnd) ? ghWnd : GetDesktopWindow(), &pr);
	GetWindowRect(hDlg, &cr);

	int x = pr.left + ((pr.right  - pr.left) - (cr.right  - cr.left))/2;
	int y = pr.top  + ((pr.bottom - pr.top ) - (cr.bottom - cr.top ))/2;

	SetWindowPos(hDlg, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

	SendMessage (hDlg, WM_SETICON, ICON_SMALL, (LPARAM)ghIconSm);
	SendMessage (hDlg, WM_SETICON, ICON_BIG,   (LPARAM)ghIconLg);

	main::SetWndText(hDlg);

	HWND   hChild = GetWindow(hDlg, GW_CHILD);
	while( hChild )
	{
		main::SetWndText(hChild);
		hChild = GetWindow(hChild, GW_HWNDNEXT);
	}
}

// ----------------------------------------------------------------------------
void dlg::Quit(HWND hDlg)
{
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK dlg::CallWndProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	DWORD threadID = GetCurrentThreadId();

	for( int t = 0; t < SIZEOF(ghCWThrd); t++ )
	{
		if( ghCWThrd[t] && ghCWThrd[t] == threadID )
		{
			if( nCode == HC_ACTION )
			{
				CWPSTRUCT* pCWPS = (CWPSTRUCT*)lParam;

				switch( pCWPS->message )
				{
				case WM_INITDIALOG:
					{
						Init(pCWPS->hwnd);
					}
					break;

/*				case WM_HELP:
					{
						bool breakit = true;
						help::GetHelp(pCWPS->hwnd, pCWPS->message, wParam, lParam);
					}
					break;*/
				}
			}

			return CallNextHookEx(ghCWHook[t], nCode, wParam, lParam);
		}
	}

	return 0;
}

// ----------------------------------------------------------------------------
bool dlg::BtnCheck(HWND hDlg, UINT ctrl)
{
	UINT    state = IsDlgButtonChecked(hDlg, ctrl);
	bool    check = state == BST_CHECKED || state == BST_INDETERMINATE;
	tstring prop2 = gRuntime.appname + _T("BtnCheck2");
	tstring prop3 = gRuntime.appname + _T("BtnCheck3");

	bool*   pBool = (bool*)GetProp(GetDlgItem(hDlg, ctrl), prop2.c_str());
	if(     pBool ) *pBool = check;

	BYTE*   pByte = (BYTE*)GetProp(GetDlgItem(hDlg, ctrl), prop3.c_str());
	if(     pByte ) *pByte = check ? (state == BST_INDETERMINATE ? 2 : 1) : 0;

	return  check;
}

// ----------------------------------------------------------------------------
void dlg::BtnCheck(HWND hDlg, UINT ctrl, bool* check)
{
	tstring prop2 = gRuntime.appname + _T("BtnCheck2");
	SetProp(GetDlgItem(hDlg, ctrl), prop2.c_str(), check);
	CheckDlgButton(hDlg, ctrl, *check ? BST_CHECKED : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void dlg::BtnCheck(HWND hDlg, UINT ctrl, BYTE* check)
{
	tstring prop3 = gRuntime.appname + _T("BtnCheck3");
	SetProp(GetDlgItem(hDlg, ctrl), prop3.c_str(), check);
	CheckDlgButton(hDlg, ctrl, *check ? (*check == 2 ? BST_INDETERMINATE : BST_CHECKED) : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
RECT dlg::CtlPos(HWND hDlg, UINT ctrl)
{
	RECT r;
	HWND hCtl = GetDlgItem(hDlg, ctrl);

	GetWindowRect  (hCtl, &r);
	MapWindowPoints(NULL, hDlg, (POINT*)&r, 2);

	return r;
}

// ----------------------------------------------------------------------------
void dlg::SetIcon(HWND hDlg, UINT icoID)
{
	static  int    szs[] = { SM_CXSMICON, SM_CXICON };
	static  WPARAM wps[] = { ICON_SMALL,  ICON_BIG  };
	static  HICON  his[] = { NULL,        NULL      };
	HMODULE hMod         =   gRuntime.hModule;
	int     size;

	for( int s = 0; s < SIZEOF(szs); s++ )
	{
		size   = GetSystemMetrics(szs[s]);
		his[s] = (HICON)LoadImage(hMod, MAKEINTRESOURCE(icoID), IMAGE_ICON, size, size, LR_SHARED);
		SendMessage(hDlg, WM_SETICON, wps[s], (LPARAM)his[s]);
	}

	Hook(0, true, hDlg, his[0], his[1]);
}

// ----------------------------------------------------------------------------
void dlg::SndClick(HWND hDlg, UINT ctrl)
{
	SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(ctrl, BN_CLICKED), (LPARAM)GetDlgItem(hDlg, ctrl));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HICON gfx::LoadIcon(UINT resID)
{
	return (HICON)LoadImage(gRuntime.hModule, MAKEINTRESOURCE(resID), IMAGE_ICON, 0, 0, LR_CREATEDIBSECTION);
}

// ----------------------------------------------------------------------------
HICON gfx::LoadIcon(LPCTSTR path)
{
	return (HICON)LoadImage(NULL, path, IMAGE_ICON, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);
}

// ----------------------------------------------------------------------------
HICON gfx::LoadIcon(UINT rgbID, UINT alfID, int bkgndColorIndex)
{
	COLORREF rgbbg = GetSysColor(bkgndColorIndex);
	return LoadIcon(rgbID, alfID, rgbbg);
}

// ----------------------------------------------------------------------------
HICON gfx::LoadIcon(UINT rgbID, UINT alfID, COLORREF rgbbg)
{
	HMODULE hMod = gRuntime.hModule;
	HBITMAP hRGB = (HBITMAP)LoadImage(hMod, MAKEINTRESOURCE(rgbID), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
	HBITMAP hAlf = (HBITMAP)LoadImage(hMod, MAKEINTRESOURCE(alfID), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
	HICON   hIco = NULL;

	if( hRGB && hAlf )
	{
		BITMAP   bmRGB, bmAlf;
		GetObject(hRGB, sizeof(bmRGB), &bmRGB);
		GetObject(hAlf, sizeof(bmAlf), &bmAlf);

		if( bmRGB.bmWidth     ==       bmAlf.bmWidth          &&
			bmRGB.bmHeight    ==       bmAlf.bmHeight         &&
			bmRGB.bmBitsPixel == 24 && bmAlf.bmBitsPixel == 8 &&
			bmRGB.bmPlanes    == 1  && bmAlf.bmPlanes    == 1 &&
			bmRGB.bmBits            && bmAlf.bmBits )
		{
			ICONINFO   ii;
			VOID*      pBits = NULL;
			int        bw    = bmRGB.bmWidth;
			int        bh    = bmRGB.bmHeight;
			UINT       redbg = (UINT)GetRValue(rgbbg);
			UINT       grnbg = (UINT)GetGValue(rgbbg);
			UINT       blubg = (UINT)GetBValue(rgbbg);
			BITMAPINFO bmi   = { sizeof(BITMAPINFOHEADER), bw, bh, 1, 24, BI_RGB, 0, 0, 0, 0, 0 };

			ii.hbmColor = CreateDIBSection(NULL, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
			ii.hbmMask  = CreateBitmap(bw, bh, 1, 1, NULL);
			ii.fIcon    = TRUE;
			ii.xHotspot = 0;
			ii.yHotspot = 0;

			if( ii.hbmColor && ii.hbmMask )
			{
				BITMAP    bmCol;
				GetObject(ii.hbmColor, sizeof(bmCol), &bmCol);

				if( bmCol.bmBits )
				{
					UINT   o24,   alf;
					BYTE* pRGB = (BYTE*)bmRGB.bmBits - bmRGB.bmWidthBytes;
					BYTE* pAlf = (BYTE*)bmAlf.bmBits - bmAlf.bmWidthBytes;
					BYTE* pCol = (BYTE*)bmCol.bmBits - bmCol.bmWidthBytes;

					for( int y = 0; y < bh; y++ )
					{
						pRGB += bmRGB.bmWidthBytes;
						pAlf += bmAlf.bmWidthBytes;
						pCol += bmCol.bmWidthBytes;
						o24   = 0;

						for( int x = 0; x < bw; x++ )
						{
							alf  = (UINT)pAlf[x];
							pCol[o24+0] = (BYTE)((UINT)pRGB[o24+0]*alf/255) + (BYTE)(blubg*(255-alf)/255);
							pCol[o24+1] = (BYTE)((UINT)pRGB[o24+1]*alf/255) + (BYTE)(grnbg*(255-alf)/255);
							pCol[o24+2] = (BYTE)((UINT)pRGB[o24+2]*alf/255) + (BYTE)(redbg*(255-alf)/255);
							o24 += 3;
						}
					}

					HDC      hDC    = CreateCompatibleDC(NULL);
					HGDIOBJ  hDCBmp = SelectObject(hDC, ii.hbmMask);
					BitBlt  (hDC, 0, 0, bw, bh, NULL, 0, 0, BLACKNESS);
					SelectObject(hDC, hDCBmp);
					DeleteDC(hDC);

					hIco = CreateIconIndirect(&ii);
				}
			}

			if( ii.hbmColor ) DeleteObject(ii.hbmColor);
			if( ii.hbmMask )  DeleteObject(ii.hbmMask);
		}
	}

	if( hRGB ) DeleteObject(hRGB);
	if( hAlf ) DeleteObject(hAlf);

	return hIco;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace locale
{

USHORT  GetSubLangID(ctstring& locale);
tstring GetSubLocale(LANGID langID);

// ----------------------------------------------------------------------------
tstring GetCfg()
{
	tstring cfg = GetLocale() + _T(".cfg");
	return  cfg;
}

// ----------------------------------------------------------------------------
tstring GetInfo(LCTYPE type, LCID lcid)
{
	int    size = GetLocaleInfo(lcid, type, NULL, 0);
	if(   !size ) return _T("");
	TCHAR* info = new tchar[size+1];

	GetLocaleInfo(lcid, type, info, size);

	tstring retn = info;

	delete [] info;

	return  retn;
}
/*
// ----------------------------------------------------------------------------
LANGID GetLangID(ctstring& locale)
{
	USHORT pri = LANG_ENGLISH;

	switch( locale[0] )
	{
	case _T('a'):
		{
			switch( locale[1] )
			{
			case _T('f'): pri = LANG_AFRIKAANS; break;
			case _T('l'): pri = LANG_ALBANIAN;  break;
			case _T('r'): pri = LANG_ARABIC;    break;
			case _T('m'): pri = LANG_ARMENIAN;  break;
			case _T('s'): pri = LANG_ASSAMESE;  break;
			case _T('z'): pri = LANG_AZERI;     break;
			}
		}
		break;

	case _T('b'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_BASQUE;     break;
			case _T('r'): pri = LANG_BELARUSIAN; break;
			case _T('e'): pri = LANG_BENGALI;    break;
			case _T('o'): pri = LANG_BOSNIAN;    break;
			case _T('u'): pri = LANG_BULGARIAN;  break;
			}
		}
		break;

	case _T('c'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_CATALAN;  break;
			case _T('h'): pri = LANG_CHINESE;  break;
//			case _T('r'): pri = LANG_CROATIAN; break;
			case _T('z'): pri = LANG_CZECH;    break;
			}
		}
		break;

	case _T('d'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_DANISH; break;
			case _T('e'): pri = LANG_GERMAN; break;
			case _T('i'): pri = LANG_DIVEHI; break;
			}
		}
		break;

	case _T('e'):
		{
			switch( locale[1] )
			{
			case _T('n'): pri = LANG_ENGLISH;  break;
			case _T('s'): pri = LANG_ESTONIAN; break;
			}
		}
		break;

	case _T('f'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_FAEROESE; break;
			case _T('s'): pri = LANG_FARSI;    break;
			case _T('i'): pri = LANG_FINNISH;  break;
			case _T('r'): pri = LANG_FRENCH;   break;
			}
		}
		break;

	case _T('g'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_GALICIAN; break;
			case _T('e'): pri = LANG_GEORGIAN; break;
			case _T('r'): pri = LANG_GREEK;    break;
			case _T('u'): pri = LANG_GUJARATI; break;
			}
		}
		break;

	case _T('h'):
		{
			switch( locale[1] )
			{
			case _T('e'): pri = LANG_HEBREW;    break;
			case _T('i'): pri = LANG_HINDI;     break;
			case _T('u'): pri = LANG_HUNGARIAN; break;
			}
		}
		break;

	case _T('i'):
		{
			switch( locale[1] )
			{
			case _T('c'): pri = LANG_ICELANDIC;  break;
			case _T('n'): pri = LANG_INDONESIAN; break;
			case _T('t'): pri = LANG_ITALIAN;    break;
			}
		}
		break;

	case _T('j'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_JAPANESE; break;
			}
		}
		break;

	case _T('k'):
		{
			switch( locale[1] )
			{
			case _T('n'): pri = LANG_KANNADA;  break;
			case _T('m'): pri = LANG_KASHMIRI; break;
			case _T('z'): pri = LANG_KAZAK;    break;
			case _T('k'): pri = LANG_KONKANI;  break;
			case _T('o'): pri = LANG_KOREAN;   break;
			case _T('y'): pri = LANG_KYRGYZ;   break;
			}
		}
		break;

	case _T('l'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_LATVIAN;    break;
			case _T('i'): pri = LANG_LITHUANIAN; break;
			}
		}
		break;

	case _T('m'):
		{
			switch( locale[1] )
			{
			case _T('d'): pri = LANG_MACEDONIAN; break;
			case _T('a'): pri = LANG_MALAY;      break;
			case _T('l'): pri = LANG_MALAYALAM;  break;
			case _T('t'): pri = LANG_MALTESE;    break;
			case _T('p'): pri = LANG_MANIPURI;   break;
			case _T('o'): pri = LANG_MAORI;      break;
			case _T('r'): pri = LANG_MARATHI;    break;
			case _T('g'): pri = LANG_MONGOLIAN;  break;
			}
		}
		break;

	case _T('n'):
		{
			switch( locale[1] )
			{
			case _T('l'): pri = LANG_DUTCH;     break;
			case _T('p'): pri = LANG_NEPALI;    break;
			case _T('w'): pri = LANG_NORWEGIAN; break;
			}
		}
		break;

	case _T('o'):
		{
			switch( locale[1] )
			{
			case _T('y'): pri = LANG_ORIYA; break;
			}
		}
		break;

	case _T('p'):
		{
			switch( locale[1] )
			{
			case _T('o'): pri = LANG_POLISH;     break;
			case _T('g'): pri = LANG_PORTUGUESE; break;
			case _T('j'): pri = LANG_PUNJABI;    break;
			}
		}
		break;

	case _T('q'):
		{
			switch( locale[1] )
			{
			case _T('u'): pri = LANG_QUECHUA; break;
			}
		}
		break;

	case _T('r'):
		{
			switch( locale[1] )
			{
			case _T('o'): pri = LANG_ROMANIAN; break;
			case _T('u'): pri = LANG_RUSSIAN;  break;
			}
		}
		break;

	case _T('s'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_SAMI;      break;
			case _T('s'): pri = LANG_SANSKRIT;  break;
//			case _T('b'): pri = LANG_SERBIAN;   break;
			case _T('n'): pri = LANG_SINDHI;    break;
			case _T('l'): pri = LANG_SLOVAK;    break;
			case _T('v'): pri = LANG_SLOVENIAN; break;
			case _T('o'): pri = LANG_SOTHO;     break;
			case _T('p'): pri = LANG_SPANISH;   break;
			case _T('h'): pri = LANG_SWAHILI;   break;
			case _T('w'): pri = LANG_SWEDISH;   break;
			case _T('y'): pri = LANG_SYRIAC;    break;
			}
		}
		break;

	case _T('t'):
		{
			switch( locale[1] )
			{
			case _T('a'): pri = LANG_TAMIL;   break;
			case _T('t'): pri = LANG_TATAR;   break;
			case _T('e'): pri = LANG_TELUGU;  break;
			case _T('h'): pri = LANG_THAI;    break;
			case _T('s'): pri = LANG_TSWANA;  break;
			case _T('u'): pri = LANG_TURKISH; break;
			}
		}
		break;

	case _T('u'):
		{
			switch( locale[1] )
			{
			case _T('k'): pri = LANG_UKRAINIAN; break;
			case _T('r'): pri = LANG_URDU;      break;
			case _T('z'): pri = LANG_UZBEK;     break;
			}
		}
		break;

	case _T('v'):
		{
			switch( locale[1] )
			{
			case _T('i'): pri = LANG_VIETNAMESE; break;
			}
		}
		break;

	case _T('w'):
		{
			switch( locale[1] )
			{
			case _T('e'): pri = LANG_WELSH; break;
			}
		}
		break;

	case _T('x'):
		{
			switch( locale[1] )
			{
			case _T('h'): pri = LANG_XHOSA; break;
			}
		}
		break;

//	case _T('y'):
//		{
//			switch( locale[1] )
//			{
//			}
//		}
//		break;

	case _T('z'):
		{
			switch( locale[1] )
			{
			case _T('u'): pri = LANG_ZULU; break;
			}
		}
	}

	USHORT sub = GetSubLangID(locale);

	return MAKELANGID(pri, sub);
}

// ----------------------------------------------------------------------------
USHORT GetSubLangID(ctstring& locale)
{
	USHORT   ret  = SUBLANG_NEUTRAL;
	tstring  pri  = locale.substr(0, 2);
	tstring  sub  = locale.substr(3, 2);
	LPCTSTR* txts = NULL;
	USHORT*  ids  = NULL;
	int      num  = 0;

	if( pri == _T("ar") )
	{
		static LPCTSTR subTxts[] =
		{
			_T("AL"), _T("BA"), _T("EG"), _T("IR"), _T("JO"), _T("KU"), _T("LE"), _T("LI"),
			_T("MO"), _T("OM"), _T("QA"), _T("SA"), _T("SY"), _T("TU"), _T("UA"), _T("YE")
		};
		static USHORT  subIDs[] =
		{
			SUBLANG_ARABIC_ALGERIA,
			SUBLANG_ARABIC_BAHRAIN,
			SUBLANG_ARABIC_EGYPT,
			SUBLANG_ARABIC_IRAQ,
			SUBLANG_ARABIC_JORDAN,
			SUBLANG_ARABIC_KUWAIT,
			SUBLANG_ARABIC_LEBANON,
			SUBLANG_ARABIC_LIBYA,
			SUBLANG_ARABIC_MOROCCO,
			SUBLANG_ARABIC_OMAN,
			SUBLANG_ARABIC_QATAR,
			SUBLANG_ARABIC_SAUDI_ARABIA,
			SUBLANG_ARABIC_SYRIA,
			SUBLANG_ARABIC_TUNISIA,
			SUBLANG_ARABIC_UAE,
			SUBLANG_ARABIC_YEMEN
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("az") )
	{
		static LPCTSTR subTxts[] = { _T("CY"), _T("LA") };
		static USHORT  subIDs [] = { SUBLANG_AZERI_CYRILLIC, SUBLANG_AZERI_LATIN };

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("ch") )
	{
		static LPCTSTR subTxts[] = { _T("HK"), _T("MA"), _T("SI"), _T("SP"), _T("TR") };
		static USHORT  subIDs [] =
		{
			SUBLANG_CHINESE_HONGKONG,
			SUBLANG_CHINESE_MACAU,
			SUBLANG_CHINESE_SIMPLIFIED,
			SUBLANG_CHINESE_SINGAPORE,
			SUBLANG_CHINESE_TRADITIONAL
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("de") )
	{
		static LPCTSTR subTxts[] = { _T("AU"), _T("DE"), _T("LI"), _T("LU"), _T("SW") };
		static USHORT  subIDs [] =
		{
			SUBLANG_GERMAN_AUSTRIAN,
			SUBLANG_GERMAN,
			SUBLANG_GERMAN_LIECHTENSTEIN,
			SUBLANG_GERMAN_LUXEMBOURG,
			SUBLANG_GERMAN_SWISS
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("en") )
	{
		static LPCTSTR subTxts[] =
		{
			_T("AU"), _T("BE"), _T("CA"), _T("CR"), _T("EI"), _T("JA"), _T("NZ"), _T("PH"),
			_T("SA"), _T("TR"), _T("UK"), _T("US"), _T("ZI")
		};
		static USHORT  subIDs[] =
		{
			SUBLANG_ENGLISH_AUS,
			SUBLANG_ENGLISH_BELIZE,
			SUBLANG_ENGLISH_CAN,
			SUBLANG_ENGLISH_CARIBBEAN,
			SUBLANG_ENGLISH_EIRE,
			SUBLANG_ENGLISH_JAMAICA,
			SUBLANG_ENGLISH_NZ,
			SUBLANG_ENGLISH_PHILIPPINES,
			SUBLANG_ENGLISH_SOUTH_AFRICA,
			SUBLANG_ENGLISH_TRINIDAD,
			SUBLANG_ENGLISH_UK,
			SUBLANG_ENGLISH_US,
			SUBLANG_ENGLISH_ZIMBABWE
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("fr") )
	{
		static LPCTSTR subTxts[] = { _T("FR"), _T("BE"), _T("CA"), _T("SW"), _T("LU"), _T("MO") };
		static USHORT  subIDs [] =
		{
			SUBLANG_FRENCH,
			SUBLANG_FRENCH_BELGIAN,
			SUBLANG_FRENCH_CANADIAN,
			SUBLANG_FRENCH_SWISS,
			SUBLANG_FRENCH_LUXEMBOURG,
			SUBLANG_FRENCH_MONACO
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("it") )
	{
		static LPCTSTR subTxts[] = { _T("IT"), _T("SW") };
		static USHORT  subIDs [] = { SUBLANG_ITALIAN, SUBLANG_ITALIAN_SWISS };

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("nl") )
	{
		static LPCTSTR subTxts[] = { _T("NL"), _T("DB") };
		static USHORT  subIDs [] = { SUBLANG_DUTCH, SUBLANG_DUTCH_BELGIAN };

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}
	else
	if( pri == _T("sp") )
	{
		static LPCTSTR subTxts[] =
		{
			_T("SP"), _T("MX"), _T("MO"), _T("GU"), _T("CR"), _T("PA"), _T("DR"), _T("VE"),
			_T("CO"), _T("PE"), _T("AR"), _T("CH"), _T("UR"), _T("PG"), _T("BO"), _T("ES"),
			_T("HO"), _T("NI"), _T("PR")
		};
		static USHORT  subIDs[] =
		{
			SUBLANG_SPANISH,
			SUBLANG_SPANISH_MEXICAN,
			SUBLANG_SPANISH_MODERN,
			SUBLANG_SPANISH_GUATEMALA,
			SUBLANG_SPANISH_COSTA_RICA,
			SUBLANG_SPANISH_PANAMA,
			SUBLANG_SPANISH_DOMINICAN_REPUBLIC,
			SUBLANG_SPANISH_VENEZUELA,
			SUBLANG_SPANISH_COLOMBIA,
			SUBLANG_SPANISH_PERU,
			SUBLANG_SPANISH_ARGENTINA,
			SUBLANG_SPANISH_CHILE,
			SUBLANG_SPANISH_URUGUAY,
			SUBLANG_SPANISH_PARAGUAY,
			SUBLANG_SPANISH_BOLIVIA,
			SUBLANG_SPANISH_EL_SALVADOR,
			SUBLANG_SPANISH_HONDURAS,
			SUBLANG_SPANISH_NICARAGUA,
			SUBLANG_SPANISH_PUERTO_RICO
		};

		txts = subTxts;
		ids  = subIDs;
		num  = SIZEOF(subIDs);
	}

	for( int i = 0; i < num; i++ )
	{
		if( sub == txts[i] )
		{
			ret =  ids [i];
			break;
		}
	}

	return ret;
}*/

// ----------------------------------------------------------------------------
tstring GetLanguage(bool english, bool localized, bool native)
{
	return GetLanguage(LOCALE_USER_DEFAULT, english, localized, native);
}

// ----------------------------------------------------------------------------
tstring GetLanguage(LANGID langID, bool english, bool localized, bool native)
{
	tstring ret;
	LCID    lcid = MAKELCID(langID, SORT_DEFAULT);

	if( english )
		ret += GetInfo(LOCALE_SENGLANGUAGE, lcid);

	if( localized )
	{
		bool bracket = !ret.empty();
		if(  bracket )
			 ret += _T(" (");
		ret      +=  GetInfo(LOCALE_SLANGUAGE, lcid);
		if(  bracket )
			 ret += _T(") ");
	}

	if( native )
	{
		bool bracket = !ret.empty();
		if(  bracket )
			 ret += _T(" (");
		ret      +=  GetInfo(LOCALE_SNATIVELANGNAME, lcid);
		if(  bracket )
			 ret += _T(") ");
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring GetLocale()
{
	return GetLocale(GetUserDefaultLangID());
}
/*
// ----------------------------------------------------------------------------
tstring GetLocale(LANGID langID)
{
	LPTSTR  ps;
	tstring ss;

	switch( PRIMARYLANGID(langID) )
	{
	case LANG_AFRIKAANS:  ps = _T("af"); ss = _T("AF"); break;
	case LANG_ALBANIAN:   ps = _T("al"); ss = _T("AL"); break;
	case LANG_ARABIC:     ps = _T("ar"); ss =  GetSubLocale(langID); break;
	case LANG_ARMENIAN:   ps = _T("am"); ss = _T("AM"); break;
	case LANG_ASSAMESE:   ps = _T("as"); ss = _T("AS"); break;
	case LANG_AZERI:      ps = _T("az"); ss =  GetSubLocale(langID); break;
	case LANG_BASQUE:     ps = _T("ba"); ss = _T("BA"); break;
	case LANG_BELARUSIAN: ps = _T("br"); ss = _T("BR"); break;
	case LANG_BENGALI:    ps = _T("be"); ss = _T("BE"); break;
	case LANG_BOSNIAN:    ps = _T("bo"); ss = _T("BO"); break;
	case LANG_BULGARIAN:  ps = _T("bu"); ss = _T("BU"); break;
	case LANG_CATALAN:    ps = _T("ca"); ss = _T("CA"); break;
	case LANG_CHINESE:    ps = _T("ch"); ss =  GetSubLocale(langID); break;
//	case LANG_CROATIAN:   ps = _T("cr"); ss = _T("CR"); break;
	case LANG_CZECH:      ps = _T("cz"); ss = _T("CZ"); break;
	case LANG_DANISH:     ps = _T("da"); ss = _T("DA"); break;
	case LANG_DIVEHI:     ps = _T("di"); ss = _T("DI"); break;
//	case LANG_DUTCH:      ps = _T("du"); ss =  GetSubLocale(langID); break;
	case LANG_DUTCH:      ps = _T("nl"); ss =  GetSubLocale(langID); break;
	case LANG_ENGLISH:    ps = _T("en"); ss =  GetSubLocale(langID); break;
	case LANG_ESTONIAN:   ps = _T("es"); ss = _T("ES"); break;
	case LANG_FAEROESE:   ps = _T("fa"); ss = _T("FA"); break;
	case LANG_FARSI:      ps = _T("fs"); ss = _T("FS"); break;
	case LANG_FINNISH:    ps = _T("fi"); ss = _T("FI"); break;
	case LANG_FRENCH:     ps = _T("fr"); ss =  GetSubLocale(langID); break;
	case LANG_GALICIAN:   ps = _T("ga"); ss = _T("GA"); break;
	case LANG_GEORGIAN:   ps = _T("ge"); ss = _T("GE"); break;
	case LANG_GERMAN:     ps = _T("de"); ss =  GetSubLocale(langID); break;
	case LANG_GREEK:      ps = _T("gr"); ss = _T("GR"); break;
	case LANG_GUJARATI:   ps = _T("gu"); ss = _T("GU"); break;
	case LANG_HEBREW:     ps = _T("he"); ss = _T("HE"); break;
	case LANG_HINDI:      ps = _T("hi"); ss = _T("HI"); break;
	case LANG_HUNGARIAN:  ps = _T("hu"); ss = _T("HU"); break;
	case LANG_ICELANDIC:  ps = _T("ic"); ss = _T("IC"); break;
	case LANG_INDONESIAN: ps = _T("in"); ss = _T("IN"); break;
	case LANG_ITALIAN:    ps = _T("it"); ss =  GetSubLocale(langID); break;
	case LANG_JAPANESE:   ps = _T("ja"); ss = _T("JA"); break;
	case LANG_KANNADA:    ps = _T("kn"); ss = _T("KN"); break;
	case LANG_KASHMIRI:   ps = _T("km"); ss = _T("KM"); break;
	case LANG_KAZAK:      ps = _T("kz"); ss = _T("KZ"); break;
	case LANG_KONKANI:    ps = _T("kk"); ss = _T("KK"); break;
	case LANG_KOREAN:     ps = _T("ko"); ss = _T("KO"); break;
	case LANG_KYRGYZ:     ps = _T("ky"); ss = _T("KY"); break;
	case LANG_LATVIAN:    ps = _T("la"); ss = _T("LA"); break;
	case LANG_LITHUANIAN: ps = _T("li"); ss = _T("LI"); break;
	case LANG_MACEDONIAN: ps = _T("md"); ss = _T("MD"); break;
	case LANG_MALAY:      ps = _T("ma"); ss = _T("MA"); break;
	case LANG_MALAYALAM:  ps = _T("ml"); ss = _T("ML"); break;
	case LANG_MALTESE:    ps = _T("mt"); ss = _T("MT"); break;
	case LANG_MANIPURI:   ps = _T("mp"); ss = _T("MP"); break;
	case LANG_MAORI:      ps = _T("mo"); ss = _T("MO"); break;
	case LANG_MARATHI:    ps = _T("mr"); ss = _T("MR"); break;
	case LANG_MONGOLIAN:  ps = _T("mg"); ss = _T("MG"); break;
	case LANG_NEPALI:     ps = _T("np"); ss = _T("NP"); break;
	case LANG_NORWEGIAN:  ps = _T("nw"); ss = _T("NW"); break;
	case LANG_ORIYA:      ps = _T("oy"); ss = _T("OY"); break;
	case LANG_POLISH:     ps = _T("po"); ss = _T("PO"); break;
	case LANG_PORTUGUESE: ps = _T("pg"); ss = _T("PG"); break;
	case LANG_PUNJABI:    ps = _T("pj"); ss = _T("PJ"); break;
	case LANG_QUECHUA:    ps = _T("qu"); ss = _T("QU"); break;
	case LANG_ROMANIAN:   ps = _T("ro"); ss = _T("RO"); break;
	case LANG_RUSSIAN:    ps = _T("ru"); ss = _T("RU"); break;
	case LANG_SAMI:       ps = _T("sa"); ss = _T("SA"); break;
	case LANG_SANSKRIT:   ps = _T("ss"); ss = _T("SS"); break;
//	case LANG_SERBIAN:    ps = _T("sb"); ss = _T("SB"); break;
	case LANG_SINDHI:     ps = _T("sn"); ss = _T("SN"); break;
	case LANG_SLOVAK:     ps = _T("sl"); ss = _T("SL"); break;
	case LANG_SLOVENIAN:  ps = _T("sv"); ss = _T("SV"); break;
	case LANG_SOTHO:      ps = _T("so"); ss = _T("SO"); break;
	case LANG_SPANISH:    ps = _T("sp"); ss = _T("SP"); break;
	case LANG_SWAHILI:    ps = _T("sh"); ss = _T("SH"); break;
	case LANG_SWEDISH:    ps = _T("sw"); ss = _T("SW"); break;
	case LANG_SYRIAC:     ps = _T("sy"); ss = _T("SY"); break;
	case LANG_TAMIL:      ps = _T("ta"); ss = _T("TA"); break;
	case LANG_TATAR:      ps = _T("tt"); ss = _T("TT"); break;
	case LANG_TELUGU:     ps = _T("te"); ss = _T("TE"); break;
	case LANG_THAI:       ps = _T("th"); ss = _T("TH"); break;
	case LANG_TSWANA:     ps = _T("ts"); ss = _T("TS"); break;
	case LANG_TURKISH:    ps = _T("tu"); ss = _T("TU"); break;
	case LANG_UKRAINIAN:  ps = _T("uk"); ss = _T("UK"); break;
	case LANG_URDU:       ps = _T("ur"); ss = _T("UR"); break;
	case LANG_UZBEK:      ps = _T("uz"); ss = _T("UZ"); break;
	case LANG_VIETNAMESE: ps = _T("vi"); ss = _T("VI"); break;
	case LANG_WELSH:      ps = _T("we"); ss = _T("WE"); break;
	case LANG_XHOSA:      ps = _T("xh"); ss = _T("XH"); break;
	case LANG_ZULU:       ps = _T("zu"); ss = _T("ZU"); break;

	default:
		ps = _T("en"); ss = _T("US"); break;
	}

	tstring locale = tstring(ps) + _T("-") + ss;
	return  locale;
}

// ----------------------------------------------------------------------------
tstring GetSubLocale(LANGID langID)
{
	LPTSTR ss;

	switch( PRIMARYLANGID(langID) )
	{
	case LANG_ARABIC:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_ARABIC_ALGERIA:             ss = _T("AL"); break;
		case SUBLANG_ARABIC_BAHRAIN:             ss = _T("BA"); break;
		case SUBLANG_ARABIC_EGYPT:               ss = _T("EG"); break;
		case SUBLANG_ARABIC_IRAQ:                ss = _T("IR"); break;
		case SUBLANG_ARABIC_JORDAN:              ss = _T("JO"); break;
		case SUBLANG_ARABIC_KUWAIT:              ss = _T("KU"); break;
		case SUBLANG_ARABIC_LEBANON:             ss = _T("LE"); break;
		case SUBLANG_ARABIC_LIBYA:               ss = _T("LI"); break;
		case SUBLANG_ARABIC_MOROCCO:             ss = _T("MO"); break;
		case SUBLANG_ARABIC_OMAN:                ss = _T("OM"); break;
		case SUBLANG_ARABIC_QATAR:               ss = _T("QA"); break;
		case SUBLANG_ARABIC_SAUDI_ARABIA:        ss = _T("SA"); break;
		case SUBLANG_ARABIC_SYRIA:               ss = _T("SY"); break;
		case SUBLANG_ARABIC_TUNISIA:             ss = _T("TU"); break;
		case SUBLANG_ARABIC_UAE:                 ss = _T("UA"); break;
		case SUBLANG_ARABIC_YEMEN:               ss = _T("YE"); break;
		default:                                 ss = _T("AR"); break;
		}
		break;

	case LANG_AZERI:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_AZERI_CYRILLIC:             ss = _T("CY"); break;
		case SUBLANG_AZERI_LATIN:                ss = _T("LA"); break;
		default:                                 ss = _T("AZ"); break;
		}
		break;

	case LANG_CHINESE:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_CHINESE_HONGKONG:           ss = _T("HK"); break;
		case SUBLANG_CHINESE_MACAU:              ss = _T("MA"); break;
		case SUBLANG_CHINESE_SIMPLIFIED:         ss = _T("SI"); break;
		case SUBLANG_CHINESE_SINGAPORE:          ss = _T("SP"); break;
		case SUBLANG_CHINESE_TRADITIONAL:        ss = _T("TR"); break;
		default:                                 ss = _T("CH"); break;
		}
		break;

	case LANG_DUTCH:
		switch( SUBLANGID(langID) )
		{
//		case SUBLANG_DUTCH:                      ss = _T("DU"); break;
		case SUBLANG_DUTCH:                      ss = _T("NL"); break;
		case SUBLANG_DUTCH_BELGIAN:              ss = _T("DB"); break;
//		default:                                 ss = _T("DU"); break;
		default:                                 ss = _T("NL"); break;
		}
		break;

	case LANG_ENGLISH:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_ENGLISH_AUS:                ss = _T("AU"); break;
		case SUBLANG_ENGLISH_BELIZE:             ss = _T("BE"); break;
		case SUBLANG_ENGLISH_CAN:                ss = _T("CA"); break;
		case SUBLANG_ENGLISH_CARIBBEAN:          ss = _T("CR"); break;
		case SUBLANG_ENGLISH_EIRE:               ss = _T("EI"); break;
		case SUBLANG_ENGLISH_JAMAICA:            ss = _T("JA"); break;
		case SUBLANG_ENGLISH_NZ:                 ss = _T("NZ"); break;
		case SUBLANG_ENGLISH_PHILIPPINES:        ss = _T("PH"); break;
		case SUBLANG_ENGLISH_SOUTH_AFRICA:       ss = _T("SA"); break;
		case SUBLANG_ENGLISH_TRINIDAD:           ss = _T("TR"); break;
		case SUBLANG_ENGLISH_UK:                 ss = _T("UK"); break;
		case SUBLANG_ENGLISH_US:                 ss = _T("US"); break;
		case SUBLANG_ENGLISH_ZIMBABWE:           ss = _T("ZI"); break;
		default:                                 ss = _T("US"); break;
		}
		break;

	case LANG_FRENCH:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_FRENCH:                     ss = _T("FR"); break;
		case SUBLANG_FRENCH_BELGIAN:             ss = _T("BE"); break;
		case SUBLANG_FRENCH_CANADIAN:            ss = _T("CA"); break;
		case SUBLANG_FRENCH_SWISS:               ss = _T("SW"); break;
		case SUBLANG_FRENCH_LUXEMBOURG:          ss = _T("LU"); break;
		case SUBLANG_FRENCH_MONACO:              ss = _T("MO"); break;
		default:                                 ss = _T("FR"); break;
		}
		break;

	case LANG_GERMAN:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_GERMAN_AUSTRIAN:            ss = _T("AU"); break;
		case SUBLANG_GERMAN:                     ss = _T("DE"); break;
		case SUBLANG_GERMAN_LIECHTENSTEIN:       ss = _T("LI"); break;
		case SUBLANG_GERMAN_LUXEMBOURG:          ss = _T("LU"); break;
		case SUBLANG_GERMAN_SWISS:               ss = _T("SW"); break;
		default:                                 ss = _T("DE"); break;
		}
		break;

	case LANG_ITALIAN:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_ITALIAN:                    ss = _T("IT"); break;
		case SUBLANG_ITALIAN_SWISS:              ss = _T("SW"); break;
		default:                                 ss = _T("IT"); break;
		}
		break;

	case LANG_SPANISH:
		switch( SUBLANGID(langID) )
		{
		case SUBLANG_SPANISH:                    ss = _T("SP"); break;
		case SUBLANG_SPANISH_MEXICAN:            ss = _T("MX"); break;
		case SUBLANG_SPANISH_MODERN:             ss = _T("MO"); break;
		case SUBLANG_SPANISH_GUATEMALA:          ss = _T("GU"); break;
		case SUBLANG_SPANISH_COSTA_RICA:         ss = _T("CR"); break;
		case SUBLANG_SPANISH_PANAMA:             ss = _T("PA"); break;
		case SUBLANG_SPANISH_DOMINICAN_REPUBLIC: ss = _T("DR"); break;
		case SUBLANG_SPANISH_VENEZUELA:          ss = _T("VE"); break;
		case SUBLANG_SPANISH_COLOMBIA:           ss = _T("CO"); break;
		case SUBLANG_SPANISH_PERU:               ss = _T("PE"); break;
		case SUBLANG_SPANISH_ARGENTINA:          ss = _T("AR"); break;
		case SUBLANG_SPANISH_CHILE:              ss = _T("CH"); break;
		case SUBLANG_SPANISH_URUGUAY:            ss = _T("UR"); break;
		case SUBLANG_SPANISH_PARAGUAY:           ss = _T("PG"); break;
		case SUBLANG_SPANISH_BOLIVIA:            ss = _T("BO"); break;
		case SUBLANG_SPANISH_EL_SALVADOR:        ss = _T("ES"); break;
		case SUBLANG_SPANISH_HONDURAS:           ss = _T("HO"); break;
		case SUBLANG_SPANISH_NICARAGUA:          ss = _T("NI"); break;
		case SUBLANG_SPANISH_PUERTO_RICO:        ss = _T("PR"); break;
		default:                                 ss = _T("SP"); break;
		}
		break;

	default:
		ss = _T("US"); break;
	}

	return tstring(ss);
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct langInfo
{
//	bool operator < (const langInfo& p) const { return name <  p.name; }
//	bool operator ==(const langInfo& p) const { return name == p.name; }

	DWORD   pid;
	DWORD   sid;
//	tstring name;
//	tstring locale;
	LPCTSTR locale;
};

static langInfo langInfos[] =
{
	0x36, 0x00, _T("af-ZA"),
	0x1c, 0x00, _T("sq-AL"),
	0x84, 0x01, _T("gsw-FR"),
	0x5e, 0x00, _T("am-ET"),
	0x01, 0x05, _T("ar-DZ"),
	0x01, 0x0f, _T("ar-BH"),
	0x01, 0x03, _T("ar-EG"),
	0x01, 0x02, _T("ar-IQ"),
	0x01, 0x0b, _T("ar-JO"),
	0x01, 0x0d, _T("ar-KW"),
	0x01, 0x0c, _T("ar-LB"),
	0x01, 0x04, _T("ar-LY"),
	0x01, 0x06, _T("ar-MA"),
	0x01, 0x08, _T("ar-OM"),
	0x01, 0x01, _T("ar-SA"),
	0x01, 0x0a, _T("ar-SY"),
	0x01, 0x07, _T("ar-TN"),
	0x01, 0x0e, _T("ar-AE"),
	0x01, 0x09, _T("ar-YE"),
	0x2b, 0x01, _T("hy-AM"),
	0x4d, 0x00, _T("as-IN"),
	0x2c, 0x02, _T("az-AZ"),
	0x2c, 0x01, _T("az-AZ"),
	0x6d, 0x01, _T("ba-RU"),
	0x2d, 0x00, _T("eu-ES"),
	0x23, 0x00, _T("be-BY"),
	0x45, 0x02, _T("bn-BD"),
	0x45, 0x00, _T("bn-IN"),
	0x1a, 0x08, _T("bs-BA"),
	0x1a, 0x05, _T("bs-BA"),
	0x7e, 0x00, _T("br-FR"),
	0x02, 0x01, _T("bg-BG"),
	0x03, 0x01, _T("ca-ES"),
	0x04, 0x02, _T("zh-CN"),
	0x04, 0x04, _T("zh-SG"),
	0x04, 0x03, _T("zh-HK"),
	0x04, 0x05, _T("zh-MO"),
	0x04, 0x01, _T("zh-TW"),
	0x83, 0x00, _T("co-FR"),
	0x1a, 0x01, _T("hr-HR"),
	0x1a, 0x04, _T("hr-BA"),
	0x05, 0x01, _T("cs-CZ"),
	0x06, 0x01, _T("da-DK"),
	0x8c, 0x00, _T("prs-AF"),
	0x65, 0x01, _T("dv-MV"),
	0x13, 0x02, _T("nl-BE"),
	0x13, 0x00, _T("nl-NL"),
	0x09, 0x03, _T("en-AU"),
	0x09, 0x0a, _T("en-BZ"),
	0x09, 0x04, _T("en-CA"),
	0x09, 0x09, _T("en-029"),
	0x09, 0x06, _T("en-IE"),
	0x09, 0x08, _T("en-JM"),
	0x09, 0x05, _T("en-NZ"),
	0x09, 0x0d, _T("en-PH"),
	0x09, 0x07, _T("en-ZA"),
	0x09, 0x0b, _T("en-TT"),
	0x09, 0x02, _T("en-GB"),
	0x09, 0x01, _T("en-US"),
	0x09, 0x0c, _T("en-ZW"),
	0x25, 0x00, _T("et-EE"),
	0x38, 0x01, _T("fo-FO"),
	0x64, 0x01, _T("fil-PH"),
	0x0b, 0x01, _T("fi-FI"),
	0x0c, 0x02, _T("fr-BE"),
	0x0c, 0x03, _T("fr-CA"),
	0x0c, 0x01, _T("fr-FR"),
	0x0c, 0x05, _T("fr-LU"),
	0x0c, 0x06, _T("fr-MC"),
	0x0c, 0x04, _T("fr-CH"),
	0x62, 0x00, _T("fy-NL"),
	0x56, 0x01, _T("gl-ES"),
	0x37, 0x00, _T("ka-GE"),
	0x07, 0x03, _T("de-AT"),
	0x07, 0x00, _T("de-DE"),
	0x07, 0x05, _T("de-LI"),
	0x07, 0x04, _T("de-LU"),
	0x07, 0x02, _T("de-CH"),
	0x08, 0x01, _T("el-GR"),
	0x6f, 0x00, _T("kl-GL"),
	0x47, 0x00, _T("gu-IN"),
	0x68, 0x00, _T("ha-NG"),
	0x0d, 0x01, _T("he-IL"),
	0x39, 0x01, _T("hi-IN"),
	0x0e, 0x00, _T("hu-HU"),
	0x0f, 0x01, _T("is-IS"),
	0x70, 0x01, _T("ig-NG"),
	0x21, 0x00, _T("id-ID"),
	0x5d, 0x02, _T("iu-CA"),
	0x5d, 0x00, _T("iu-CA"),
	0x7f, 0x00, _T("iv-IV"),
	0x3c, 0x02, _T("ga-IE"),
	0x10, 0x00, _T("it-IT"),
	0x10, 0x02, _T("it-CH"),
	0x11, 0x00, _T("ja-JP"),
	0x86, 0x01, _T("qut-GT"),
	0x4b, 0x01, _T("kn-IN"),
	0x3f, 0x00, _T("kk-KZ"),
	0x53, 0x01, _T("km-KH"),
	0x87, 0x00, _T("rw-RW"),
	0x41, 0x01, _T("sw-KE"),
	0x57, 0x00, _T("kok-IN"),
	0x12, 0x01, _T("ko-KR"),
	0x40, 0x01, _T("ky-KG"),
	0x54, 0x00, _T("lo-LA"),
	0x26, 0x01, _T("lv-LV"),
	0x27, 0x00, _T("lt-LT"),
	0x2e, 0x02, _T("dsb-DE"),
	0x6e, 0x00, _T("lb-LU"),
	0x2f, 0x01, _T("mk-MK"),
	0x3e, 0x02, _T("ms-BN"),
	0x3e, 0x00, _T("ms-MY"),
	0x4c, 0x00, _T("ml-IN"),
	0x3a, 0x00, _T("mt-MT"),
	0x81, 0x00, _T("mi-NZ"),
	0x7a, 0x00, _T("arn-CL"),
	0x4e, 0x01, _T("mr-IN"),
	0x7c, 0x01, _T("moh-CA"),
	0x50, 0x00, _T("mn-MN"),
	0x50, 0x02, _T("mn-CN"),
	0x61, 0x01, _T("ne-NP"),
	0x14, 0x01, _T("nb-NO"),
	0x14, 0x02, _T("nn-NO"),
	0x82, 0x00, _T("oc-FR"),
	0x48, 0x01, _T("or-IN"),
	0x63, 0x00, _T("ps-AF"),
	0x29, 0x00, _T("fa-IR"),
	0x15, 0x00, _T("pl-PL"),
	0x16, 0x00, _T("pt-BR"),
	0x16, 0x02, _T("pt-PT"),
	0x46, 0x00, _T("pa-IN"),
	0x6b, 0x01, _T("quz-BO"),
	0x6b, 0x02, _T("quz-EC"),
	0x6b, 0x03, _T("quz-PE"),
	0x18, 0x00, _T("ro-RO"),
	0x17, 0x01, _T("rm-CH"),
	0x19, 0x01, _T("ru-RU"),
	0x3b, 0x09, _T("smn-FI"),
	0x3b, 0x04, _T("smj-NO"),
	0x3b, 0x05, _T("smj-SE"),
	0x3b, 0x03, _T("se-FI"),
	0x3b, 0x01, _T("se-NO"),
	0x3b, 0x02, _T("se-SE"),
	0x3b, 0x08, _T("sms-FI"),
	0x3b, 0x06, _T("sma-NO"),
	0x3b, 0x07, _T("sma-SE"),
	0x4f, 0x00, _T("sa-IN"),
	0x1a, 0x07, _T("sr-BA"),
	0x1a, 0x03, _T("sr-CS"),
	0x1a, 0x06, _T("sr-BA"),
	0x1a, 0x02, _T("sr-CS"),
	0x6c, 0x00, _T("nso-ZA"),
	0x32, 0x00, _T("tn-ZA"),
	0x5b, 0x00, _T("si-LK"),
	0x1b, 0x01, _T("sk-SK"),
	0x24, 0x00, _T("sl-SI"),
	0x0a, 0x0b, _T("es-AR"),
	0x0a, 0x0d, _T("es-CL"),
	0x0a, 0x09, _T("es-CO"),
	0x0a, 0x05, _T("es-CR"),
	0x0a, 0x07, _T("es-DO"),
	0x0a, 0x0c, _T("es-EC"),
	0x0a, 0x04, _T("es-GT"),
	0x0a, 0x02, _T("es-MX"),
	0x0a, 0x06, _T("es-PA"),
	0x0a, 0x0f, _T("es-PY"),
	0x0a, 0x0a, _T("es-PE"),
	0x0a, 0x03, _T("es-ES"),
	0x0a, 0x01, _T("es-ES"),
	0x0a, 0x0e, _T("es-UY"),
	0x0a, 0x08, _T("es-VE"),
	0x1d, 0x02, _T("sv-FI"),
	0x1d, 0x00, _T("sv-SE"),
	0x5a, 0x01, _T("syr-SY"),
	0x28, 0x00, _T("tg-TJ"),
	0x5f, 0x02, _T("tzm-DZ"),
	0x49, 0x01, _T("ta-IN"),
	0x44, 0x00, _T("tt-RU"),
	0x4a, 0x01, _T("te-IN"),
	0x1e, 0x01, _T("th-TH"),
	0x51, 0x01, _T("bo-CN"),
	0x1f, 0x01, _T("tr-TR"),
	0x42, 0x00, _T("tk-TM"),
	0x80, 0x00, _T("ug-CN"),
	0x22, 0x00, _T("uk-UA"),
	0x2e, 0x00, _T("hsb-DE"),
	0x20, 0x01, _T("ur-PK"),
	0x43, 0x02, _T("uz-UZ"),
	0x43, 0x00, _T("uz-UZ"),
	0x2a, 0x01, _T("vi-VN"),
	0x52, 0x00, _T("cy-GB"),
	0x88, 0x00, _T("wo-SN"),
	0x85, 0x00, _T("sah-RU"),
	0x78, 0x01, _T("ii-CN"),
	0x6a, 0x01, _T("yo-NG"),
	0x34, 0x00, _T("xh-ZA"),
	0x35, 0x00, _T("zu-ZA"),
};

// ----------------------------------------------------------------------------
LANGID GetLangID(ctstring& locale)
{
	LANGID ret = MAKELANGID(0, 0);

	for( int l = 0; l < SIZEOF(langInfos); l++ )
	{
		if( _tcsicmp(langInfos[l].locale, locale.c_str()) == 0 )
		{
			ret = MAKELANGID(langInfos[l].pid, langInfos[l].sid);
			break;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring GetLocale(LANGID langID)
{
	tstring ps     = GetInfo(LOCALE_SISO639LANGNAME,  MAKELCID(langID, SORT_DEFAULT));
	tstring ss     = GetInfo(LOCALE_SISO3166CTRYNAME, MAKELCID(langID, SORT_DEFAULT));
	tstring locale = ps + _T("-") + ss;
	return  locale;
}

/*
// ----------------------------------------------------------------------------
tstring GetLocaleStrings()
{
	langInfo lang;
	tstring  name, ret;
	tchar    buff[1024];
	size_t   maxloc = 0, maxnam = 0;
	size_t   n = 0;

	std::vector<langInfo> locales;

	for( size_t p = 0; p < 256; p++ )
	{
		for( size_t s = 0; s < 16; s++ )
		{
			lang.locale = GetLocaleTest(MAKELANGID(p, s));

			if( lang.locale.size() )
			{
				lang.name = GetLanguage(MAKELANGID(p, s));

				if( lang.name.size() )
				{
					lang.pid = p;
					lang.sid = s;
					locales.push_back(lang);
				}
			}
		}
	}

	std::vector<langInfo>::iterator begIt, endIt, it;

	begIt = locales.begin();
	endIt = locales.end  ();

			std::sort  (begIt, endIt);
	endIt = std::unique(begIt, endIt);

	n = locales.size();

	for( it = begIt; it != endIt; ++it )
	{
		if( maxloc < it->locale.size() )
			maxloc = it->locale.size();
	}

	for( it = begIt; it != endIt; ++it )
	{
		if( maxnam < it->name.size() )
			maxnam = it->name.size();
	}

	maxloc++;
	maxnam++;

	for( it = begIt; it != endIt; ++it )
	{
		name = it->name + _T(":");
//		_stprintf(buff, _T("%-*.*s\t%-*.*s"),
//				  maxnam, maxnam, name.c_str(),
//				  maxloc, maxloc, it->locale.c_str());
		_stprintf(buff, _T("\t0x%2.2x, 0x%2.2x, _T(\"%s\"),"),
				  it->pid, it->sid, it->locale.c_str());
		ret +=    buff;
		ret += _T("\n");
	}

	return ret;
}*/

}; // locale

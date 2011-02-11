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

//#define  VER030 // also need to add this as a Resources preprocessor define
//#define  VER040 // also need to add this as a Resources preprocessor define
//#define  VER060 // also need to add this as a Resources preprocessor define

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
	tstring GetLanguage();
	tstring GetLanguage(LANGID langID);
	tstring GetLocale();
	tstring GetLocale(LANGID langID);
	USHORT  GetSubLangID(ctstring& locale);
	tstring GetSubLocale(LANGID langID);
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void    PagesChg(HWND hDlg, UINT btnID);
void    ErrorMsg(HWND hDlg, ctstring& txt, ctstring& add);

LRESULT RetWndProc(HWND hWnd, UINT    uMsg, WPARAM wParam, LPARAM lParam);
void    SetWndProc(HWND hWnd, WNDPROC pProc);

void    LaunchTool(ctstring& opn, ctstring& prm, bool helpDocs, bool cmdLine, bool launcher);
void    LaunchCmdLine(ctstring& path, bool launch);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void    LoadProps(props& _props, bool all);
void    StorProps(props& _props);

#ifdef  VER030
void    SetTextModeText(ctstring& textMode, bool apply);
BOOL    CALLBACK MainDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK ArrowProc  (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK ButtonProc (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK ChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
#endif

#ifdef  VER040
void    SetTextModeText(ctstring& textMode, bool apply);
BOOL    CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
#endif

#ifdef  VER060
void    SetTextModeText(ctstring& textMode, ctstring& locale, bool apply);
BOOL    CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
#endif

#define PAGECTRLID      _T("PageCtrlID")
#define SCROLLBTNPUSHED _T("ScrollBtnPushed")

props    gProps;
runtime  gRuntime;
tstrings gWndTxts;
tstrings gMnuItms;
keyvals  gStrings;
keyvals  gLocales;
keyvals  gHelpers;

#ifndef VER060
std::list<HWND> gDlgs;
#endif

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

#ifdef VER030
	gRuntime.apptitl =  gRuntime.appname + _T(" v Alpha 0.3.0");
	gRuntime.profIni = _T("JauntePE.ini");
#elif  VER040
	gRuntime.apptitl =  gRuntime.appname + _T(" 0.4.0 Beta");
	gRuntime.profIni = _T("JauntePE.ini");
#elif  VER060
	gRuntime.apptitl =  gRuntime.appname;
	gRuntime.profIni = _T("JauntePE.cfg");
#endif

	HWND hMine = FindWindow(_T("#32770"), gRuntime.apptitl.c_str());

#ifdef VER060
	tstring muname   = gRuntime.appname + _T("_OneInstance");
	HANDLE  hMutex   = CreateMutex(NULL, TRUE, muname.c_str());
	bool    twoinst  = hMutex && GetLastError() == ERROR_ALREADY_EXISTS;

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
#endif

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

#ifdef VER060
	gRuntime.wrkpath = gRuntime.dir    + _T("\\Toolbox\\") + _T("Quickie");
#ifdef _DEBUG
	gProps.locale    = locale::GetLocale(MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH));
#else
	gProps.locale    = locale::GetLocale();
#endif
#endif

	SetCurrentDirectory(gRuntime.dir.c_str());

	LoadProps(gProps, true);

#if   defined(VER030)
	DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN),     NULL, MainDlgProc,    NULL);
#elif defined(VER040)
	DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW), NULL, MainNewDlgProc, NULL);
#elif defined(VER060)
	DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW), NULL, MainNewDlgProc, NULL);
#endif

#ifdef VER060
	CloseHandle(hMutex);
	StorProps(gProps);
#else
	for( std::list<HWND>::iterator it = gDlgs.begin(); it != gDlgs.end(); ++it )
	{
		if( IsWindow(*it) )
			SendMessage(*it, WM_CLOSE, 0, 0);
	}
#endif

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
#ifdef VER060
			jkvTStr, _T("Locale"),   &loaded.locale,
#endif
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
#ifdef VER060
			SetTextModeText(loaded.textMode, loaded.locale, false);
#else
			SetTextModeText(loaded.textMode, false);
#endif
		}

#ifdef VER060
		{
			tstrings                                              keys, vals;
			main::GetIniSectVals(_T("Recents"), NULL, 0, profile, keys, vals);

			for( size_t r = 0; r < keys.size(); r++ )
			{
				vals[r] = path::RelPathToAbs(gRuntime.dir, vals[r]);
				loaded.recents.push_back(vals[r]);
			}
		}
#endif
		_props = loaded;
	}
}

#ifdef VER060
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
#endif

#ifdef VER060
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <afxres.h>

struct pkgApp
{
	int     type;
	tstring path;
};

struct pkgData
{
	int     appDataIsoCmd;
	int     appDataIgnCmd;
	int     usrDataIsoCmd;
	int     usrDataIgnCmd;
	tstring name;
};

struct pkgFont
{
	tstrings paths;
};

#define CURPACKAGVERS   1
#define CURLAUNCHVERS   1
#define IDC_TOOLBAR     32766
#define IDC_STATUSBAR   32767

#define LV_FANCY_DRAW
#define LV_FANCY_HEADER 0x0001
#define LV_FANCY_BOLD   0x0002
#define LV_FANCY_ERROR  0x0004

void MainInit(HWND hDlg);
BOOL MainCommand(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl);
BOOL MainNotify(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
void MainUpdateLocale(HWND hDlg);
void AddApp(HWND hDlg, int ans, LPCTSTR apppath);
void AddAppsList(HWND hDlg, ctstring& path, int group);
bool AddLauncher(HWND hDlg, ctstring& path, bool installer, bool packaged, tstring& exeNewPath, bool nooverride);
void AddRecent(ctstring& path);
void ChgLauncher(ctstring& jplfrpath, ctstring& jpltopath, ctstring& appexpath, ctstring& name, bool install, bool nooverride);
void ChgLauncherName(ctstring& launchpath, ctstring& name);
bool ClearWork(HWND hDlg, bool save, int appDataIsoCmd=0, int appDataIgnCmd=0, int usrDataIsoCmd=0, int usrDataIgnCmd=0);
bool ExtractZip(HWND hDlg, ctstring& path);
bool GetAppInPkg(HWND hDlg, tstring& path);
bool GetAppInstall(HWND hDlg, tstring& path, bool& iszip);
bool GetAppOutPkg(HWND hDlg, tstring& path);
bool GetDocs(HWND hDlg, tstrings& paths);
bool GetFonts(HWND hDlg, tstrings& paths);
bool GetLauncherCfg(ctstring& lpth, int& type, int& vers, tstring& apth);
void NewPkg(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd, bool addapp, LPCTSTR name);
bool NewWorkSetup(int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd);
void RemoveRecent(ctstring& path);
bool SavePkg(HWND hDlg, ctstring& wrkdir, ctstring& pkgdir, bool dellaunchs);
bool SavePkgAs(HWND hDlg, ctstring& wrkdir);
bool SavePkgPrompted(HWND hDlg, ctstring& wrkdir);
void SelApp(HWND hDlg, ctstring& path);
void SelApp(HWND hDlg, int item);
void SetAppsList(HWND hDlg, LPCTSTR path=NULL, LPCTSTR name=NULL);
void SetCfgsList(HWND hDlg, bool package);
void SetHelpText(HWND hDlg, int id);
void SetRecentsMenu(HMENU hPopup);
void SetTitle(HWND hDlg, bool chgd);

BOOL CALLBACK AboutDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK PrefsDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddBeg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddAp31DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddDat1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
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
// ----------------------------------------------------------------------------
BOOL CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret =  FALSE;

	if( uMsg == WM_INITDIALOG )
	{
		MainInit(hDlg);

		dlg::Init(NULL);
		dlg::SetIcon(hDlg, IDI_MAIN);

		ret = TRUE;

		if( !main::IsNTBased() || !main::Is2KPlus() )
		{
			ErrorMsg (hDlg, JPEAPPNM _T(" 0.6.0 only supports MS Windows 2000 or newer."), _T(""));
			EndDialog(hDlg, IDCANCEL);
		}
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
	if( uMsg == WM_MOUSEMOVE )
	{
		SetHelpText(hDlg, 0);
	}
	else
	if( uMsg == WM_COMMAND )
	{
		ret = MainCommand(hDlg, HIWORD(wParam), LOWORD(wParam), (HWND)lParam);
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
	if( uMsg == WM_APP ) // misc. sub-commands due to a toolbar dropdown menu item selection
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

				SetAppsList(hDlg, path.c_str());
				SetCfgsList(hDlg, false);
				SetCfgsList(hDlg, true);
				SetTitle(hDlg, false);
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

	return ret;
}

// ----------------------------------------------------------------------------
void MainInit(HWND hDlg)
{
	tstring     uzdll = gRuntime.dir + _T("\\Runtime\\unzip32.dll");
	LoadLibrary(uzdll.c_str());

	HMENU      hMenu = GetMenu(hDlg);
	HWND       hApps = GetDlgItem(hDlg, IDC_APPS);
	HWND       hTabs = GetDlgItem(hDlg, IDC_TABS);
	HWND       hCfgs = GetDlgItem(hDlg, IDC_SETTINGS);
	UINT       color = main::IsXPPlus() ? ILC_COLOR32 : ILC_COLOR24;
	HIMAGELIST hILLV = ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HIMAGELIST hILTB = ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HWND       hTBar = CreateWindowEx(0, TOOLBARCLASSNAME, NULL, CCS_NODIVIDER | CCS_NOPARENTALIGN | CCS_NORESIZE | TBSTYLE_FLAT | WS_CHILD | WS_TABSTOP | WS_VISIBLE, 4, 4, 208, 62, hDlg, (HMENU)IDC_TOOLBAR, gRuntime.hModule, NULL);
	HWND       hSBar = CreateWindowEx(0, STATUSCLASSNAME,  NULL, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, hDlg, (HMENU)IDC_STATUSBAR, gRuntime.hModule, NULL);

	static TCITEM         tci1     = { TCIF_TEXT, 0,  0, _T("Package"),  0, 0, 0 };
	static TCITEM         tci2     = { TCIF_TEXT, 0,  0, _T("Launcher"), 0, 0, 0 };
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

	ListView_InsertColumn  (hCfgs, 0, &lvc);
	ListView_InsertColumn  (hCfgs, 1, &lvc);
	ListView_SetColumnWidth(hCfgs, 0,   80);
	ListView_SetColumnWidth(hCfgs, 1,  280);

	ListView_SetExtendedListViewStyle(hCfgs, LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT);
	ListView_SetHoverTime(hCfgs, 0x7FFFFFFF);

	ListView_SetImageList(hApps, hILLV, LVSIL_SMALL);
	ListView_SetExtendedListViewStyle(hApps, LVS_EX_FULLROWSELECT);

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
	tci1.pszText    = (LPTSTR)tci1txt.c_str();
	tci2.pszText    = (LPTSTR)tci2txt.c_str();

	TabCtrl_InsertItem(hTabs, 0, &tci1);
	TabCtrl_InsertItem(hTabs, 1, &tci2);

//	SetDlgItemText(hDlg, IDC_HELPLBL, _T(""));
	SetDlgItemText(hDlg, IDC_HELPTXT, _T(""));

	main::SetStatusText(hDlg);

	gRuntime.pkgchgd =  false;
	gRuntime.pkgtype = -1;
	gRuntime.pkgdata = -1;
	gRuntime.appinst =  false;

	ClearWork  (hDlg,   false);
	SetAppsList(hDlg,  _T(""));
	SetCfgsList(hDlg,   true);
	SelApp     (hDlg,   0);

	const int maxW = 320;
	help::Init(hDlg, gRuntime.hModule, maxW, gWndTxts, gHelpers);
}

// ----------------------------------------------------------------------------
BOOL MainCommand(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl)
{
	BOOL ret = FALSE;

	if( cmdID != BN_CLICKED ) return ret;

	switch( ctrlID )
	{
	case  ID_APP_ABOUT:
//	case IDC_APP_ABOUT:
		{
			DialogBox(gRuntime.hModule, MAKEINTRESOURCE(IDD_ABOUT_NEW), hDlg, AboutDlgProc);
		}
		break;

	case  ID_FILE_NEW:
	case IDC_FILE_NEW:
		{
			if( !SavePkgPrompted(hDlg, gRuntime.wrkpath) ) break;

			pkgApp  ad;
			pkgData pd;
			pkgFont pf;

			pd.appDataIsoCmd = 0;
			pd.appDataIgnCmd = 0;
			pd.usrDataIsoCmd = 0;
			pd.usrDataIgnCmd = 0;
			pd.name          = gRuntime.pkgname;
			ad.type          = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;

			DWORD   size     = sizeof(PROPSHEETPAGE);
			DWORD   flags    = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr   = main::LoadText(_T("New Portable Package Wizard"));
			LPCTSTR title    = ttlstr.c_str();

			switch( gRuntime.pkgtype )
			{
			case 0: pd.appDataIsoCmd = IDC_NONE;    pd.appDataIgnCmd = IDC_NONE;    break;
			case 1: pd.appDataIsoCmd = IDC_BASIC;   pd.appDataIgnCmd = IDC_NONE;    break;
			case 2: pd.appDataIsoCmd = IDC_BASIC;   pd.appDataIgnCmd = IDC_SANDBOX; break;
			case 3: pd.appDataIsoCmd = IDC_SANDBOX; pd.appDataIgnCmd = IDC_NONE;    break;
			case 4: pd.appDataIsoCmd = IDC_SANDBOX; pd.appDataIgnCmd = IDC_SANDBOX; break;
			}

			switch( gRuntime.pkgdata )
			{
			case 0: pd.usrDataIsoCmd = IDC_NONE;    pd.usrDataIgnCmd = IDC_NONE;    break;
			case 1: pd.usrDataIsoCmd = IDC_BASIC;   pd.usrDataIgnCmd = IDC_NONE;    break;
			case 2: pd.usrDataIsoCmd = IDC_BASIC;   pd.usrDataIgnCmd = IDC_SANDBOX; break;
			case 3: pd.usrDataIsoCmd = IDC_SANDBOX; pd.usrDataIgnCmd = IDC_NONE;    break;
			case 4: pd.usrDataIsoCmd = IDC_SANDBOX; pd.usrDataIgnCmd = IDC_SANDBOX; break;
			}

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG1), NULL,
				title, NewPkg1DlgProc, (LPARAM)&pd, NULL, NULL, NULL, NULL, NULL,
//				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG2), NULL,
//				title, NewPkg2DlgProc, (LPARAM)&pd, NULL, NULL, NULL, NULL, NULL,
//				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG3), NULL,
//				title, NewPkg3DlgProc, (LPARAM)&pd, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG5), NULL,
				title, NewPkg5DlgProc, (LPARAM)&pd, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG6), NULL,
				title, NewPkg6DlgProc, (LPARAM)&pd, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG4), NULL,
				title, NewPkg4DlgProc, (LPARAM)&pd, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD),      NULL,
				title, AddBeg1DlgProc,  NULL,       NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
				title, AddApp1DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
				title, AddApp2DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
				title, AddApp3DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
				title, AddApp4DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
				title, AddApp5DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
				title, AddApp6DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT1), NULL,
				title, AddDat1DlgProc,  NULL,       NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
				title, AddFnt1DlgProc, (LPARAM)&pf, NULL, NULL, NULL, NULL, NULL,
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
				if( pd.appDataIsoCmd && pd.usrDataIsoCmd )
					NewPkg(hDlg, false,  pd.appDataIsoCmd, pd.appDataIgnCmd, pd.usrDataIsoCmd, pd.usrDataIgnCmd, false, pd.name.c_str());

				if( ad.type && ad.path.size() )
				{
					AddApp(hDlg, ad.type, ad.path.c_str());
				}
			}
		}
		break;

	case  ID_FILE_OPEN:
	case IDC_FILE_OPEN:
		{
			if( !ClearWork(hDlg, true) ) break;

			tstring path;
			tstring init =  gRuntime.pkgpath.size() ? gRuntime.pkgpath + _T("\\..") : _T("");
			tstring titl = _T("Browse to and select the ") JPEAPPNM _T(" 0.6.0 or newer package folder to open:");
			bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), true, path);
			if(    !gotp )  break;

			main::SetStatusText(hDlg, main::LoadText(_T("Loading...")));

			tstring opnpath = path             + _T("\\JPE");
			tstring wrkpath = gRuntime.wrkpath + _T("\\JPE");
			bool    okay    = main::CopyDir(opnpath.c_str(), wrkpath.c_str());

			main::SetStatusText(hDlg);

			if( okay )
			{
				AddRecent(path);
				SetAppsList(hDlg, path.c_str());
				SetCfgsList(hDlg, false);
				SetCfgsList(hDlg, true);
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
			pkgApp ad;

			ad.type        = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;
			DWORD   size   = sizeof(PROPSHEETPAGE);
			DWORD   flags  = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr = main::LoadText(_T("Add App to Package Wizard"));
			LPCTSTR title  = ttlstr.c_str();

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
				title, AddApp1DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
				title, AddApp2DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
				title, AddApp3DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
				title, AddApp4DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
				title, AddApp5DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
				title, AddApp6DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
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
				if( ad.type && ad.path.size() )
				{
					AddApp(hDlg, ad.type, ad.path.c_str());
				}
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
			UINT cmdID  =  LVN_ITEMACTIVATE;
			UINT ctrlID =  IDC_APPS;
			HWND hCtrl  =  GetDlgItem(hDlg, ctrlID);
			int  item   =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
			if(  item  != -1 )
			{
				NMITEMACTIVATE nmia = { hCtrl, ctrlID, cmdID, item, 0, 0, 0, 0, 0, 0, 0 };

				ret = MainNotify(hDlg, cmdID, ctrlID, hCtrl, (LPNMHDR)&nmia);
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
				SetAppsList(hDlg, gRuntime.pkgpath.c_str());
				SetCfgsList(hDlg, false);
				SetCfgsList(hDlg, true);
				SetTitle(hDlg, false);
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
			pkgApp  ad;
			pkgFont pf;

			ad.type        = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;
			DWORD   size   = sizeof(PROPSHEETPAGE);
			DWORD   flags  = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr = main::LoadText(_T("Add to Package Wizard"));
			LPCTSTR title  = ttlstr.c_str();

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD),      NULL,
				title, AddBeg1DlgProc,  NULL,       NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
				title, AddApp1DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
				title, AddApp2DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
				title, AddApp3DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
				title, AddApp4DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
				title, AddApp5DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
				title, AddApp6DlgProc, (LPARAM)&ad, NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT1), NULL,
				title, AddDat1DlgProc,  NULL,       NULL, NULL, NULL, NULL, NULL,
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
				title, AddFnt1DlgProc, (LPARAM)&pf, NULL, NULL, NULL, NULL, NULL,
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
				if( ad.type && ad.path.size() )
				{
					AddApp(hDlg, ad.type, ad.path.c_str());
				}
			}
			else
			{
				gRuntime.appinst = false;
			}
		}
		break;

	case ID_EDIT_ADDDOC:
		{
			ErrorMsg(hDlg, _T("Not implemented yet"), _T(""));
		}
		break;

	case ID_EDIT_ADDFONT:
		{
			pkgFont pf;
			DWORD   size   = sizeof(PROPSHEETPAGE);
			DWORD   flags  = PSP_PREMATURE | PSP_USETITLE;
			tstring ttlstr = main::LoadText(_T("Add Fonts to Package Wizard"));
			LPCTSTR title  = ttlstr.c_str();

			PROPSHEETPAGE psp[] =
			{
				size,  flags, gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
				title, AddFnt1DlgProc, (LPARAM)&pf, NULL, NULL, NULL, NULL, NULL,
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
				if( pf.paths.size() )
				{
//					for( size_t f = 0; f < pf.paths.size(); f++ )
//						AddFont(hDlg, pf.paths[f].c_str());
				}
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
						SetCfgsList(hDlg, false);
						SetCfgsList(hDlg, true);
						SetTitle(hDlg, true);
					}
				}
			}
		}
		break;

	case ID_EDIT_REN_LAUNCHER:
		{
			HWND hApps  =  GetDlgItem(hDlg, IDC_APPS);
			int  item   =  ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
			if(  item  != -1)
			{
				ListView_EditLabel(hApps, item);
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
	
							AddLauncher(hDlg, fpth.c_str(), installer, packaged, lpth, false);
						}
					}
				}

				SetCfgsList(hDlg, true);
				SetTitle(hDlg, changed);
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
			{
				tstring path,    newf;
				tstring wnddir = gRuntime.wrkpath + _T("\\JPE\\Windows");
				tstring fntdir = gRuntime.wrkpath + _T("\\JPE\\Windows\\Fonts");

				CreateDirectory(wnddir.c_str(), NULL);
				CreateDirectory(fntdir.c_str(), NULL);

				for( size_t p = 0; p < paths.size(); p++ )
				{
					path = paths[p];
					newf = fntdir + _T("\\") + string::split(path, false, false, true, true);
					CopyFile(path.c_str(), newf.c_str(), FALSE);
				}
			}
		}
		break;

	case IDC_IMPORT_DATA:
		{
			tstrings          paths;
			if( GetDocs(hDlg, paths) )
			{
				tstring path,    newf;
				tstring usrdir = gRuntime.wrkpath + _T("\\JPE\\User");
				tstring docdir = gRuntime.wrkpath + _T("\\JPE\\User\\Documents");

				CreateDirectory(usrdir.c_str(), NULL);
				CreateDirectory(docdir.c_str(), NULL);

				for( size_t p = 0; p < paths.size(); p++ )
				{
					path = paths[p];
					newf = docdir + _T("\\") + string::split(path, false, false, true, true);
					CopyFile(path.c_str(), newf.c_str(), FALSE);
				}
			}
		}
		break;

	case IDC_IMPORT_DATADIR:
		{
			tstring path;
			tstring init = _T("");
			tstring titl = _T("Browse to and select the documents folders to import:");
			bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), false, path);
			if(    !gotp )  break;

			main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

			tstring usrdir = gRuntime.wrkpath + _T("\\JPE\\User");
			tstring docdir = usrdir           + _T("\\Documents");
			tstring newdir = docdir           + _T("\\") + string::split(path, false, false, true, true);

			CreateDirectory(usrdir.c_str(), NULL);
			CreateDirectory(docdir.c_str(), NULL);
			CreateDirectory(newdir.c_str(), NULL);

			bool okay = main::CopyDir(path.c_str(), newdir.c_str());

			main::SetStatusText(hDlg);

			if( !okay )
				ErrorMsg(hDlg, _T("Failed to copy the document folder's contents into the work folder."), path);
		}
		break;

	case IDCANCEL:
	case ID_APP_EXIT:
		{
			if( !ClearWork(hDlg, true) ) break;

			EndDialog(hDlg, IDOK);
		}
		break;

	default:
		{
			if( ctrlID >= IDC_PACKAGE_1 )
			{
				if( ctrlID - IDC_PACKAGE_1 < gProps.recents.size() )
					PostMessage(hDlg, WM_APP, IDC_FILE_OPEN, ctrlID);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK EditLabelProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static RECT lr = { 0, 0, 0, 0 };

	if( uMsg == WM_APP )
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
}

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
				LVITEM lvi = { LVIF_GROUPID | LVIF_PARAM, pLV->iItem, 0, 0, 0, 0, 0, 0, -1, 0, 0 };

				if( ListView_GetItem(hCtrl, &lvi) )
				{
					if( (lvi.lParam & LV_FANCY_HEADER) == LV_FANCY_HEADER )
						SetCursor(LoadCursor(NULL, IDC_HAND));
				}
			}
		}

		// don't ever allow auto-selection - this doesn't work on Vista so we get
		// around that bug by calling ListView_SetHoverTime with a very large value

		pLV->iItem = -1;
		return 1;
	}

/*	if( cmdID == NM_HOVER )
	{
		SetCursor(LoadCursor(NULL, IDC_HAND));
		return ret;
	}*/

/*	if( cmdID == NM_SETCURSOR )
	{
		SetCursor(LoadCursor(NULL, IDC_HAND));
		return ret;
	}*/

	if( ctrlID == IDC_APPS )
	{
		if( cmdID == LVN_ITEMACTIVATE )
		{
			SetCfgsList(hDlg, false);

			LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

			int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
			if( item != -1 )
			{
				LVITEM lvi = { LVIF_GROUPID | LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1, 0, 0 };

				if( ListView_GetItem(hCtrl, &lvi) )
				{
					if( lvi.lParam >= 0 && (size_t)lvi.lParam < gRuntime.launchs.size() )
					{
						tstring pkgexe = gRuntime.launchs[lvi.lParam];
						tstring exefnm = string::split(pkgexe, false, false, true, true);
						tstring wrkexe = gRuntime.wrkpath + _T("\\") + exefnm;
						tstring launch = pkgexe;
						bool    unpkgd = lvi.iGroupId == 1;
						bool    okay   = unpkgd; // launcher is in work dir

						if( !unpkgd ) // run packaged launchers from work dir to use its storage
						{
							if( (okay  = CopyFile(pkgexe.c_str(), wrkexe.c_str(), FALSE) == TRUE) )
								launch = wrkexe;
						}

						if( okay )
						{
#ifdef _DEBUG
							tchar                                text[1024];
							ListView_GetItemText(hCtrl, item, 0, text, SIZEOF(text));

							tstring dir  =  string::split(launch, true, true, false, false);
							tstring msg  = _T("Run ") + tstring(text) + _T("?\n\nExe:\t") + exefnm + _T("\nDir:\t") + dir;
							int     cmd  =  MessageBox(hDlg, msg.c_str(), gRuntime.apptitl.c_str(), MB_YESNO | MB_ICONQUESTION | MB_SETFOREGROUND);
							if(     cmd !=  IDYES ) return ret;
#endif
							ShellExecute(hDlg, NULL, launch.c_str(), NULL, NULL, SW_SHOW);
							SetTitle(hDlg, true);

							if( !unpkgd )
							{
								while( !DeleteFile(launch.c_str()) )
									Sleep(250);
							}
						}
						else
						{
							ErrorMsg(hDlg, _T("Failed to copy the launcher into the work folder."), launch);
						}
					}
				}
			}
		}
		else
		if( cmdID == LVN_ITEMCHANGED )
		{
			SetCfgsList(hDlg, false);
		}
		else
		if( cmdID == LVN_ENDLABELEDIT )
		{
			NMLVDISPINFO* pDI = (NMLVDISPINFO*)pNMH;

			if( pDI->item.pszText && *pDI->item.pszText )
			{
				LVITEM lvi = { LVIF_GROUPID | LVIF_PARAM, pDI->item.iItem, 0, 0, 0, 0, 0, 0, -1, 0, 0 };

				if( ListView_GetItem(hCtrl, &lvi) )
				{
					if( lvi.lParam >= 0 && (size_t)lvi.lParam < gRuntime.launchs.size() )
					{
						tstring pkgexe = gRuntime.launchs[lvi.lParam];
						tstring exefnm = string::split(pkgexe, false, false, true, true);
						tstring wrkexe = gRuntime.wrkpath + _T("\\") + exefnm;
						tstring launch = pkgexe;
						bool    unpkgd = lvi.iGroupId == 1;
						bool    okay   = unpkgd; // launcher is in work dir

						if( !unpkgd )
						{
							if( (okay  = CopyFile(pkgexe.c_str(), wrkexe.c_str(), FALSE) == TRUE) )
								launch = wrkexe;
						}

						if( okay )
						{
							ChgLauncherName(launch, pDI->item.pszText);
							SetAppsList(hDlg);
							SetTitle(hDlg, true);
							ret = TRUE;
						}
					}
				}
			}
		}

		return ret;
	}

	if( ctrlID == IDC_SETTINGS )
	{
		if( cmdID == NM_CLICK )
		{
			NMLISTVIEW* pLV = (NMLISTVIEW*)pNMH;

			if( pLV->iSubItem == 0 )
			{
				LVITEM lvi = { LVIF_GROUPID | LVIF_PARAM, pLV->iItem, 0, 0, 0, 0, 0, 0, -1, 0, 0 };

				if( ListView_GetItem(hCtrl, &lvi) )
				{
					if( (lvi.lParam & LV_FANCY_HEADER) == LV_FANCY_HEADER )
					{
						ErrorMsg(hDlg, _T("This functionality has not been implemented yet."), _T(""));
					}
				}
			}
		}

/*		if( cmdID == LVN_ITEMACTIVATE )
		{
			LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

			int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
			if( item != -1 )
			{
				HWND hTabs = GetDlgItem(hDlg, IDC_TABS);

				if( TabCtrl_GetCurSel(hTabs) == 0 && item == 1 ) // Package name
					ListView_EditLabel(hCtrl, item);
			}
		}
		else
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
						SendMessage(hEdit, WM_APP, 0, (LPARAM)&lr);
					}
				}
			}
		}
		else*/
#ifdef LV_FANCY_DRAW
		if( cmdID == NM_CUSTOMDRAW )
		{
			NMLVCUSTOMDRAW* pNMCD = (NMLVCUSTOMDRAW*)pNMH;

			HWND     hList  = pNMH->hwndFrom;
			HDC      hDC    = pNMCD->nmcd.hdc;
			int      item   = pNMCD->nmcd.dwItemSpec;
			bool     styled = main::IsAppThemed();
			COLORREF bgclr  = GetSysColor(styled ? COLOR_WINDOW : COLOR_3DFACE);
			COLORREF fgclr  = GetSysColor(COLOR_WINDOWTEXT);
//			COLORREF erclr  = GetSysColor(COLOR_HOTLIGHT);
			COLORREF erclr  = RGB(255, 0, 0);
			COLORREF bgprev = SetBkColor  (hDC, bgclr);
			COLORREF fgprev = SetTextColor(hDC, fgclr);

			switch( pNMCD->nmcd.dwDrawStage )
			{
			case CDDS_PREPAINT:
				{
					SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_NOTIFYITEMDRAW);
				}
				break;

			case CDDS_ITEMPREPAINT:
				{
					HBRUSH hBrush = CreateSolidBrush(bgclr);
					FillRect(hDC, &pNMCD->nmcd.rc, hBrush);
					DeleteObject(hBrush);

					SetWindowLong(hDlg, DWL_MSGRESULT, ret = CDRF_NOTIFYSUBITEMDRAW);
				}
				break;

			case CDDS_SUBITEM | CDDS_ITEMPREPAINT:
				{
					RECT  r;
					tchar text[128];
					HFONT hFont =  NULL;
					HFONT hFNew =  NULL;
					bool  bold  = (pNMCD->nmcd.lItemlParam & LV_FANCY_BOLD)   == LV_FANCY_BOLD;
					bool  errr  = (pNMCD->nmcd.lItemlParam & LV_FANCY_ERROR)  == LV_FANCY_ERROR;
					bool  head  = (pNMCD->nmcd.lItemlParam & LV_FANCY_HEADER) == LV_FANCY_HEADER;

					ListView_GetItemText(hList, item, pNMCD->iSubItem, text, SIZEOF(text));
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
						SetTextColor(hDC, fgclr);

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
		}
#endif // LV_FANCY_DRAW

		return ret;
	}

	if( ctrlID == IDC_TABS )
	{
		if( cmdID == TCN_SELCHANGE )
		{
			SetCfgsList(hDlg, TabCtrl_GetCurSel(hCtrl) == 0);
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
						PostMessage(hDlg, WM_APP, pNMTB->iItem, cmd);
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
	static LPCTSTR ttStrs[] = { _T("Package"), _T("Launcher") };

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

	SetCfgsList(hDlg, false);
	SetCfgsList(hDlg, true);
	SetTitle(hDlg, false);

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
			tstring                                   exeNewPath;
			if( !AddLauncher(hDlg, path, true, false, exeNewPath, false) ) return;

			SelApp(hDlg, exeNewPath);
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

			tstring pfd = gRuntime.wrkpath + _T("\\JPE\\ProgramFiles");
			dir         = pfd              + _T("\\") + string::split(path, false, false, true, false);
			tstring inp = dir              + _T("\\") + string::split(path, false, false, true, true);

			CreateDirectory(pfd.c_str(), NULL);
			CreateDirectory(dir.c_str(), NULL);

			CopyFile(path.c_str(), inp.c_str(), FALSE);

			path = inp;
		}

		tstring                                   exeNewPath;
		if( !AddLauncher(hDlg, path, false, true, exeNewPath, false) ) return;

		SetCfgsList(hDlg, true);
		SelApp(hDlg, exeNewPath);

		return;
	}

	if( ans == IDC_IMPORT_DIR )
	{
		tstring path;
		tstring init = _T("");
		tstring titl = _T("Browse to and select the out-of-package app folder to import:");
		bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), false, path);
		if(    !gotp )  return;

		main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

		tstring opnpath = path;
		tstring pgfpath = gRuntime.wrkpath + _T("\\JPE\\ProgramFiles");
		tstring wrkpath = pgfpath          + _T("\\") + string::split(path, false, false, true, true);

		CreateDirectory(pgfpath.c_str(), NULL);
		CreateDirectory(wrkpath.c_str(), NULL);

		bool    okay    = main::CopyDir(opnpath.c_str(), wrkpath.c_str());

		main::SetStatusText(hDlg);

		if( okay )
		{
			SetCfgsList(hDlg, true);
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
/*			static LPCTSTR typs[] = { _T("Apps (*.exe)") };
			static LPCTSTR exts[] = { _T("*.exe") };

			tstring ttl = _T("Browse to and select the in-package app");
			tstring dir =  gRuntime.wrkpath + _T("\\JPE");
			tstring fnm = _T("");
			path        =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true, true);
			if( path.empty() ) return;*/

			if( !GetAppInPkg(hDlg, path) ) return;
		}

		tstring                                   exeNewPath;
		if( !AddLauncher(hDlg, path, false, true, exeNewPath, false) ) return;

		SelApp(hDlg, exeNewPath);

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

		tstring                                    exeNewPath;
		if( !AddLauncher(hDlg, path, false, false, exeNewPath, false) ) return;

		SelApp(hDlg, exeNewPath);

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
	tstring       inam, pnam, ename, iname;
	appsListItem  eitem;
	appsListItems alist;

	tstring       jpeTag =   JPEAPPNM _T(" Portable");
	HWND          hApps  =   GetDlgItem(hDlg, IDC_APPS);
	HIMAGELIST    hIL    =   ListView_GetImageList(hApps, LVSIL_SMALL);
	LVITEM        lvi    = { LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM | LVIF_GROUPID | LVIF_COLUMNS, 0, 0, 0, 0, 0 };
	UINT          lvc[]  = { 0, 100 };

	main::FindFiles(path.c_str(), _T("*.exe"), exes);

	for( tstringIt it = exes.begin(); it != exes.end(); ++it )
	{
		if( std::find(gRuntime.deletes.begin(), gRuntime.deletes.end(), *it) !=
					  gRuntime.deletes.end() ) continue;

		version ver(*it);
		inam =  string::totstr(ver.GetInternalName());

		if( inam.compare(0, jpeTag.size(), jpeTag) == 0 )
		{
			hIco         = NULL;
			pnam         = string::totstr(ver.GetProductName());
			ename        = string::split(it->c_str(), false, false, true, false);
			iname        = pnam.size() && pnam[0] != L'?' ? pnam : ename;
			eitem.name   = iname;
			eitem.launch = gRuntime.launchs.size();
			eitem.icon   = ImageList_GetImageCount(hIL);

			if( !ExtractIconEx(it->c_str(), 0, &hIco, NULL, 1) )
				hIco = LoadIcon(NULL, IDI_APPLICATION);

			alist.push_back(eitem);
			gRuntime.launchs.push_back(*it);
			ImageList_AddIcon(hIL, hIco);
			DestroyIcon(hIco);
		}
	}

	alist.sort();

	for( appsListItems::const_iterator it = alist.begin(); it != alist.end(); ++it )
	{
		lvi.pszText   = (LPTSTR)it->name.c_str();
		lvi.iItem     =  ListView_GetItemCount(hApps);
		lvi.iImage    =  it->icon;
		lvi.lParam    =  it->launch;
		lvi.iGroupId  =  group;
		lvi.cColumns  =  1;
		lvi.puColumns =  lvc;

		ListView_InsertItem(hApps, &lvi);
	}
}

// ----------------------------------------------------------------------------
bool AddLauncher(HWND hDlg, ctstring& path, bool installer, bool packaged, tstring& exeRetPath, bool nooverride)
{

	tstring name   = string::split(path, false, false, true, false);
	tstring boxDir = gRuntime.dir + _T("\\Toolbox");
	tstring cfgDir = boxDir       + _T("\\Configs");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);

	if( !path::IsApp (path)   ) return false;
	if( !path::Exists(boxDir) ) return false;
	if( !path::Exists(cfgDir) ) return false;
	if( !path::Exists(qwkDir) ) return false;

	tstring exeCurPath = boxDir + _T("\\JPEPortable.exe");
	tstring exeNewPath = qwkDir + _T("\\") + name + _T(".exe");
	tstring cfgCurPath = cfgDir + _T("\\_AppLaunch_jauntePE.ini");
	tstring cfgNewPath = qwkDir + _T("\\") + name + _T("_jauntePE.ini");

	CopyFile(exeCurPath.c_str(), exeNewPath.c_str(), FALSE);
	CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);

	ChgLauncher(exeCurPath, exeNewPath, path, name, installer, nooverride);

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
	bool      began   = pIni  ?  newres.Begin(exeNewPath, false) : false;
	discard           = began ? !newres.PackData(2, RT_RCDATA, pIni, sIni) : true;
	newres.End(discard);
	if(       pIni )    delete [] pIni;
	if(      !discard ) DeleteFile(cfgNewPath.c_str());

	SetAppsList(hDlg);
	SetCfgsList(hDlg, false);
	SetTitle(hDlg, true);

	exeRetPath = exeNewPath;

	return true;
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
		wstring   pnm;
		eresource jplres;
		bool      discard = false;
		bool      began   = jplres.Begin(jpltopath, false);

		if( began )
		{
			if( nooverride && name.size() )
				pnm = TCHARTOWCHAR(name);
			else
			{
				version appver(appexpath);
				wstring wnm = TCHARTOWCHAR(name);
				wstring apn = appver.GetProductName();
				wstring dsc = appver.GetFileDescription();         // added since MS apps have app name in FD
				wstring nnm = apn.size() < dsc.size() ? apn : dsc; // and a PN of "MS Windows OS" rather than
				pnm         = nnm.size() ? nnm : wnm;              // than of app name
			}

			wstring pno = jplres.GetProductName();
			wstring pnn = pnm + L" Portable";

			if( install )
				pnn += L" Install";

			if( !discard && pnn != pno )
			{
				bool okay = jplres.ChgBeg();
				if(  okay )
				{
					bool updOk1 = jplres.ChgProductName(pnn);
					bool updOk2 = jplres.ChgDescription(pnn); // added since XP Explorer displays
					discard     = !updOk1 || !updOk2;
					jplres.ChgEnd();
				}
			}

			if( !discard )
			{
				bool updOk1 = jplres.DelIcons(hModJPL);
				bool updOk2 = jplres.ChgIcon (hModApp, 113);
				discard     = !updOk1 || !updOk2;
			}

			jplres.End(discard);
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
		bool    okay = jplres.ChgBeg();

		if( okay )
		{
			bool updOk1 = jplres.ChgProductName(pnn);
			bool updOk2 = jplres.ChgDescription(pnn); // added since XP Explorer displays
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

		if( objs.size() == 1 && objs[0] == jpeDir )
		{
			objs.clear();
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

			main::CleanDir(qwkDir.c_str(), _T("*.exe"));
			main::CleanDir(qwkDir.c_str(), _T("*.ini"));
			main::CleanDir(qwkDir.c_str(), JPESHORT);
		}
	}

	gRuntime.deletes.clear();

	return NewWorkSetup(appDataIsoCmd, appDataIgnCmd, usrDataIsoCmd, usrDataIgnCmd);
}

// ----------------------------------------------------------------------------
bool ExtractZip(HWND hDlg, ctstring& path)
{
	bool ret = zip::IsValid(path.c_str());

	if( ret )
	{
		tstring zipdir = gRuntime.wrkpath + _T("\\Zip");
		tstring pgfdir = gRuntime.wrkpath + _T("\\JPE\\ProgramFiles");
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
/*	static LPCTSTR typs[] = { _T("Apps (*.exe)") };
	static LPCTSTR exts[] = { _T("*.exe") };

	bool    ret  =  false;
	tstring ttl  = _T("Browse to and select the in-package app");
	tstring dir  =  gRuntime.wrkpath + _T("\\JPE");
	tstring fnm  = _T("");

	path =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true, true);

	if( path.size() )
	{
		if( ret = path::IsApp(path) )
		{
		}
		else
		{
			ErrorMsg(hDlg, _T("Only 32 bit executables are supported at this time."), path);
		}
	}*/

	tstrings exes;
	LPCTSTR  exts[] = { _T(".exe"), _T(".lnk"), _T(".scr") };
	bool     ret    = false;
	tstring  dir    = gRuntime.wrkpath + _T("\\JPE");

	if( main::FindFiles(dir.c_str(), exts, SIZEOF(exts), true, exes) )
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

	tstring usrdir =  gRuntime.wrkpath + _T("\\JPE\\User");
	tstring docdir =  gRuntime.wrkpath + _T("\\JPE\\User\\Documents");
	tstring ttl    = _T("Browse to and select the documents to import");
	tstring dir    =  mydocs;
	tstring fnm    = _T("");
	tstring pathsq =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), true, dir, fnm, true, false);

	return  pathsq.size() && main::PathsList(pathsq, paths);
}

// ----------------------------------------------------------------------------
bool GetFonts(HWND hDlg, tstrings& paths)
{
	static LPCTSTR typs[] = { _T("Font Files (*.fon, *.ttc, *.ttf)") };
	static LPCTSTR exts[] = { _T("*.fon;*.ttc;*.ttf") };

	tstring wnddir =  gRuntime.wrkpath + _T("\\JPE\\Windows");
	tstring fntdir =  gRuntime.wrkpath + _T("\\JPE\\Windows\\Fonts");
	tstring ttl    = _T("Browse to and select the fonts to install");
	tstring dir    = _T("");
	tstring fnm    = _T("");
	tstring pathsq =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), true, dir, fnm, true, false);

	return  pathsq.size() && main::PathsList(pathsq, paths);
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
void NewPkg(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd, bool addapp, LPCTSTR name)
{
	if( !ClearWork(hDlg, save, appDataIsoCmd, appDataIgnCmd, usrDataIsoCmd, usrDataIgnCmd) ) return;

	switch( appDataIsoCmd )
	{
	case IDC_NONE:    gRuntime.pkgtype =  0; break;
	case IDC_BASIC:   gRuntime.pkgtype =  1; break;
	case IDC_SANDBOX: gRuntime.pkgtype =  3; break;
	default:          gRuntime.pkgtype = -1; break;
	}

	if( appDataIgnCmd == IDC_SANDBOX )
		gRuntime.pkgtype++;

	switch( usrDataIsoCmd )
	{
	case IDC_NONE:    gRuntime.pkgdata =  0; break;
	case IDC_BASIC:   gRuntime.pkgdata =  1; break;
	case IDC_SANDBOX: gRuntime.pkgdata =  3; break;
	default:          gRuntime.pkgdata = -1; break;
	}

	if( usrDataIgnCmd == IDC_SANDBOX )
		gRuntime.pkgdata++;

	SetAppsList(hDlg, _T(""), name);
	SetCfgsList(hDlg, false);
	SetCfgsList(hDlg, true);
	SetTitle(hDlg, false);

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

	tstring  cfgCurPath = cfgDir;
	tstring  cfgNewPath = jpeDir + _T("\\JauntePE_jauntePE.ini");

	if( appDataIsoCmd <= 0 )
	{
		switch( gRuntime.pkgtype )
		{
		case -1: appDataIsoCmd = IDC_DEFAULT; appDataIgnCmd = IDC_NONE;    break;
		case  0: appDataIsoCmd = IDC_NONE;    appDataIgnCmd = IDC_NONE;    break;
		case  1: appDataIsoCmd = IDC_BASIC;   appDataIgnCmd = IDC_NONE;    break;
		case  2: appDataIsoCmd = IDC_BASIC;   appDataIgnCmd = IDC_SANDBOX; break;
		case  3: appDataIsoCmd = IDC_SANDBOX; appDataIgnCmd = IDC_NONE;    break;
		case  4: appDataIsoCmd = IDC_SANDBOX; appDataIgnCmd = IDC_SANDBOX; break;
		}
	}

	if( usrDataIsoCmd <= 0 )
	{
		switch( gRuntime.pkgdata )
		{
		case -1: usrDataIsoCmd = IDC_DEFAULT; usrDataIgnCmd = IDC_NONE;    break;
		case  0: usrDataIsoCmd = IDC_NONE;    usrDataIgnCmd = IDC_NONE;    break;
		case  1: usrDataIsoCmd = IDC_BASIC;   usrDataIgnCmd = IDC_NONE;    break;
		case  2: usrDataIsoCmd = IDC_BASIC;   usrDataIgnCmd = IDC_SANDBOX; break;
		case  3: usrDataIsoCmd = IDC_SANDBOX; usrDataIgnCmd = IDC_NONE;    break;
		case  4: usrDataIsoCmd = IDC_SANDBOX; usrDataIgnCmd = IDC_SANDBOX; break;
		}
	}

	int  type = -1;
	int  data = -1;
	int  vers =  CURPACKAGVERS;
	bool aign =  appDataIgnCmd == IDC_SANDBOX;
	bool uign =  usrDataIgnCmd == IDC_SANDBOX;

	switch( appDataIsoCmd )
	{
	case IDC_NONE:    type = 0; cfgCurPath += _T("\\_None_JauntePE_jauntePE.ini");    break;
	case IDC_BASIC:   type = 1; cfgCurPath += _T("\\_Basic_JauntePE_jauntePE.ini");   break;
	case IDC_SANDBOX: type = 3; cfgCurPath += _T("\\_Sandbox_JauntePE_jauntePE.ini"); break;
	default:                    cfgCurPath += _T("\\_Default_JauntePE_jauntePE.ini"); break;
	}

	CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);

	if( aign )
	{
		WritePrivateProfileString(_T("FilesystemIgnore"), _T("1"), _T("38"), cfgNewPath.c_str());
		type++;
	}

	if( type > -1 )
	{
		switch( usrDataIsoCmd )
		{
		case IDC_NONE:
			{
				data = 0;
			}
			break;

		case IDC_BASIC:
			{
				WritePrivateProfileString(_T("FilesystemInclude"), _T("99"), _T("5"), cfgNewPath.c_str());
				data = !uign ? 1 : 2;
			}
			break;

		case IDC_SANDBOX:
			{
				WritePrivateProfileString(_T("FilesystemInclude"), _T("98"),   _T("5"),      cfgNewPath.c_str());
				WritePrivateProfileString(_T("FilesystemInclude"), _T("99"),   _T("C:\\"),   cfgNewPath.c_str());
				WritePrivateProfileString(_T("SpecialFolders"),    _T("C:\\"), _T("CDrive"), cfgNewPath.c_str());
				data = !uign ? 3 : 4;
			}
			break;
		}
	}

	WritePrivateProfileString(_T("Package"), _T("Type"), string::totstr(type).c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Package"), _T("Data"), string::totstr(data).c_str(), cfgNewPath.c_str());
	WritePrivateProfileString(_T("Package"), _T("Vers"), string::totstr(vers).c_str(), cfgNewPath.c_str());

	if( uign )
		WritePrivateProfileString(_T("FilesystemIgnore"), _T("99"), _T("5"), cfgNewPath.c_str());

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
			SetAppsList(hDlg, pkgpath.c_str());
			SetCfgsList(hDlg, false);
			SetCfgsList(hDlg, true);
			SetTitle(hDlg, false);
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
						SetAppsList(hDlg, gRuntime.pkgpath.c_str());
						SetCfgsList(hDlg, false);
						SetCfgsList(hDlg, true);
						SetTitle(hDlg, false);
					}
				}
				break;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
void SelApp(HWND hDlg, ctstring& path)
{
	HWND hApps = GetDlgItem(hDlg, IDC_APPS);

	for( size_t i = 0; i < gRuntime.launchs.size(); i++ )
	{
		if( _tcsicmp(gRuntime.launchs[i].c_str(), path.c_str()) == 0 )
		{
			LVFINDINFO lvfi = { LVFI_PARAM, NULL, i, 0, 0, 0 };
			int        item =   ListView_FindItem(hApps, -1, &lvfi);
			if(        item != -1 )
			{
				SelApp(hDlg, item);
			}
			break;
		}
	}
}

// ----------------------------------------------------------------------------
void SelApp(HWND hDlg, int item)
{
	HWND hApps = GetDlgItem(hDlg, IDC_APPS);
	int  n     = ListView_GetItemCount(hApps);

	if( n >  0 && item < n )
	{
		UINT state = LVIS_FOCUSED | LVIS_SELECTED;

		ListView_SetItemState (hApps, -1,   0,     state);
		ListView_SetItemState (hApps, item, state, state);
		ListView_EnsureVisible(hApps, item, FALSE);
	}
}
/*
// ----------------------------------------------------------------------------
int CALLBACK SetAppsListLVSortCompare(LPARAM p1, LPARAM p2, LPARAM param)
{
	return _tcsicmp(gRuntime.launchs[p1].c_str(), gRuntime.launchs[p2].c_str());
}*/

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
		tstring  wndname = newPkg ? _T("Untitled") : string::split(path, false, false, true, true);
		gRuntime.pkgpath = path;
		gRuntime.pkgname = newPkg  ? (name ? name : _T("")) : wndname;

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

	AddAppsList(hDlg, qwkDir, 1);

//	ListView_SortItems(hApps, SetAppsListLVSortCompare, 0);
}

// ----------------------------------------------------------------------------
void SetCfgsList(HWND hDlg, bool package)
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
	bool    pkgtab  =   TabCtrl_GetCurSel(hTabs) == 0;

	if(  package && !pkgtab ) return;
	if( !package &&  pkgtab ) return;

	SendMessage(hCfgs, WM_SETREDRAW, FALSE, 0);
	ListView_DeleteAllItems(hCfgs);

	if( package )
	{
		tchar   txtbuff[1024];
		int     curcfg  = -1;
		bool    curdll  =  false;
		tstring applvl0 =  main::LoadText(_T("Most changes are stored portably.")) + _T(" ");
		tstring applvl1 =  main::LoadText(_T("No changes are stored portably.")) + _T(" ");
		tstring applvl2 =  main::LoadText(_T("App Data, Program Files, and Windows changes are stored portably.")) + _T(" ");
		tstring applvl3 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring appiso0 =  main::LoadText(_T("All system folder's contents are visible."));
		tstring appiso1 =  main::LoadText(_T("The Program Files system folder's contents are not visible."));
		tstring usrlvl0 =  main::LoadText(_T("Most changes are stored portably.")) + _T(" ");
		tstring usrlvl1 =  main::LoadText(_T("No changes are stored portably.")) + _T(" ");
		tstring usrlvl2 =  main::LoadText(_T("My Documents changes are stored portably.")) + _T(" ");
		tstring usrlvl3 =  main::LoadText(_T("Almost all changes are stored portably.")) + _T(" ");
		tstring usriso0 =  main::LoadText(_T("All user data folder's contents are visible."));
		tstring usriso1 =  main::LoadText(_T("The My Documents system folder's contents are not visible."));
		tstring jpepath =  gRuntime.wrkpath + _T("\\JPE");
		tstring cfgpath =  gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
		LPTSTR  pkgname = (LPTSTR)(gRuntime.pkgname.size() ? gRuntime.pkgname.c_str() : notgivn.c_str());
		LPTSTR  pkgpath = (LPTSTR)(gRuntime.pkgpath.size() ? gRuntime.pkgpath.c_str() : notgivn.c_str());
		tstring pkgtype =  unknown;
		tstring pkgdata =  unknown;
		int64   pkgsz64 =  main::SizeDir(jpepath.c_str());
		tstring pkgsize =  string::tosize(pkgsz64);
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

		switch( gRuntime.pkgtype )
		{
		case -1: pkgtype = _T("Default");    break;
		case  0: pkgtype = _T("None");       break;
		case  1: pkgtype = _T("Basic");      break;
		case  2: pkgtype = _T("Basic Plus"); break;
		case  3: pkgtype = _T("Restricted"); break;
		case  4: pkgtype = _T("Sandbox");    break;
		}

		switch( gRuntime.pkgdata )
		{
		case -1: pkgdata = _T("Default");    break;
		case  0: pkgdata = _T("None");       break;
		case  1: pkgdata = _T("Basic");      break;
		case  2: pkgdata = _T("Basic Plus"); break;
		case  3: pkgdata = _T("Restricted"); break;
		case  4: pkgdata = _T("Sandbox");    break;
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
			switch( gRuntime.pkgtype )
			{
			case -1: applevl = applvl0; appisol = appiso0; break;
			case  0: applevl = applvl1; appisol = appiso0; break;
			case  1: applevl = applvl2; appisol = appiso0; break;
			case  2: applevl = applvl2; appisol = appiso1; break;
			case  3: applevl = applvl3; appisol = appiso0; break;
			case  4: applevl = applvl3; appisol = appiso1; break;
			}

			switch( gRuntime.pkgdata )
			{
			case -1: usrlevl = usrlvl0; usrisol = usriso0; break;
			case  0: usrlevl = usrlvl1; usrisol = usriso0; break;
			case  1: usrlevl = usrlvl2; usrisol = usriso0; break;
			case  2: usrlevl = usrlvl2; usrisol = usriso1; break;
			case  3: usrlevl = usrlvl3; usrisol = usriso0; break;
			case  4: usrlevl = usrlvl3; usrisol = usriso1; break;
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
			tstring ltyp    =  unknown;
			tstring lpth    =  gRuntime.launchs[lvip.lParam];
			tstring ldir    =  string::split(lpth, true,  true,  false, false);
			tstring lexe    =  string::split(lpth, false, false, true,  true);
			bool    temp    =  ldir == gRuntime.wrkpath + _T("\\");
			tstring lloc    =  temp ?  _T("Work folder") : _T("Package folder");

			GetLauncherCfg(lpth, type, vers, apth);

			tstring fpth    =  main::Detokenize(apth);
			fpth            =  path::RelPathToAbs(gRuntime.wrkpath, fpth);

			vervals                   vi;
			version::GetAllInfo(fpth, vi);

			switch( type )
			{
			case 0: ltyp = _T("Installer");          break;
			case 1: ltyp = _T("In-package App");     break;
			case 2: ltyp = _T("Out-of-package App"); break;
			}

			curcfg = vers;

			if( curcfg == -1 )
				ltyp    =  unknown;
			else
			if( curcfg !=  CURLAUNCHVERS )
				ltyp   += _T(" ") + notcurr;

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
			ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)ltyp.c_str());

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
					ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)it->second.c_str());
#else
					tstring it2 =  string::WCharToChar(it->second);
					ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)it2.c_str());
#endif
				}
			}
		}
	}

	ListView_SetColumnWidth(hCfgs, 1, LVSCW_AUTOSIZE);

	SendMessage(hCfgs, WM_SETREDRAW, TRUE, 0);
}

// ----------------------------------------------------------------------------
void SetHelpText(HWND hDlg, int id)
{
//	tstring labl = _T("");
	tstring text = _T("");

	switch( id )
	{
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

	case ID_EDIT_UPGRADERT:
//		labl = _T("Upgrade Package");
		text = _T("Copies the current runtime version to the package, converts ")
			   _T("the package's launchers to the current launcher version, and ")
			   _T("converts the package's runtime type settings as necessary, as required.");
		break;

	case ID_EDIT_SETTINGS:
//		labl = _T("JauntePE Settings");
		text = _T("Allows you to make changes to the basic JauntePE settings.");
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
		text = _T("Displays high-level information about the currently selected app launcher, if any");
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

//	SetDlgItemText(hDlg, IDC_HELPLBL, labl.c_str());
	SetDlgItemText(hDlg, IDC_HELPTXT, text.c_str());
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
// ----------------------------------------------------------------------------
BOOL CALLBACK AboutDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			HICON hIcon = gfx::LoadIcon(IDI_MAIN);
			SendDlgItemMessage(hDlg, IDC_ABOUT_ICON, STM_SETICON, (WPARAM)hIcon, 0);
			dlg::Init(hDlg);
		}
		break;
	}

	return BasicDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK PrefsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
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

			main::FindFiles(locdir.c_str(), _T("*.cfg"), paths);

			std::sort(paths.begin(), paths.end());

			for( size_t p = 0; p < paths.size(); p++ )
			{
				locale = string::split(paths[p], false, false, true, false);
				langID = locale::GetLangID(locale);

				if( langID != langUS || (langID == langUS && locale == locaUS) )
				{
					lang    = locale::GetLanguage(langID);
					item    = SendDlgItemMessage(hDlg, IDC_LOCALES, CB_ADDSTRING, 0, (LPARAM)lang.c_str());
					maxw    = max(maxw, (int)(GetTabbedTextExtent(hDC, lang.c_str(), lang.size(), 0, NULL) & 0xFFFF));

					if( item != CB_ERR )
					{
						SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETITEMDATA, item, langID);

						if( locale == gProps.locale )
							SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETCURSEL, item, 0);
					}
				}
			}

			SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETDROPPEDWIDTH, maxw, 0);
			ReleaseDC(hCB, hDC);

#ifdef _DEBUG
			langID = MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH);
			locale = locale::GetLocale(langID);
			lang   = locale::GetLanguage(langID);
#else
			locale = locale::GetLocale();
			lang   = locale::GetLanguage();
#endif
			SetDlgItemText(hDlg, IDC_LANGUAGE, lang.c_str());
			SetDlgItemText(hDlg, IDC_LOCALE,   locale.c_str());

			tstring localePath = locdir + _T("\\") + locale + _T(".cfg");

			if( !path::Exists(localePath) )
				ShowWindow(GetDlgItem(hDlg, IDC_TEXT1), SW_SHOW);

//			dlg::Init(hDlg);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				int     item   =         SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETCURSEL,   0,    0);
				LANGID  langID = (LANGID)SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETITEMDATA, item, 0);
				tstring locale = locale::GetLocale(langID);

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

					PathSetDlgItemPath(hDlg, IDC_PATH, path.c_str());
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

								tstring                                          exeNewPath;
								if( AddLauncher(hMain, pData->path, true, false, exeNewPath, false) )
								{
									pData->path = _T("");
									SelApp(hMain, exeNewPath);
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

					PathSetDlgItemPath(hDlg, IDC_PATH, path.c_str());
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

							tstring                                          exeNewPath;
							if( AddLauncher(hMain, pData->path, false, true, exeNewPath, false) )
							{
								pData->path = _T("");
								SelApp(hMain, exeNewPath);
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

					tstring loc =   main::GetJPESpecialFolder(pth);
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

					PathSetDlgItemPath(hDlg, IDC_PATH, path.c_str());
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

							tstring                                           exeNewPath;
							if( AddLauncher(hMain, pData->path, false, false, exeNewPath, false) )
							{
								pData->path = _T("");
								SelApp(hMain, exeNewPath);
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
					HWND hMain = GetParent(pSHN->hdr.hwndFrom);
					if( !hMain ) break;

					HWND       hApps =   GetDlgItem(hMain, IDC_APPS);
					int        item  =   ListView_GetNextItem(hApps, -1, LVNI_SELECTED);
					if(        item  == -1 ) break;
					LVITEM     lvi   = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1, 0, 0 };

					if( ListView_GetItem(hApps, &lvi) && lvi.lParam >= 0 && lvi.lParam < (int)gRuntime.launchs.size() )
					{
						tstring app =  gRuntime.launchs[lvi.lParam];
#ifdef _DEBUG
						tstring dir =  string::split(app, true, true, false, false);
						tstring exe =  string::split(app, false, false, true, true);
						tstring msg = _T("Run?\n\nExe:\t") + exe + _T("\nDir:\t") + dir;
						int     cmd =  MessageBox(hDlg, msg.c_str(), gRuntime.apptitl.c_str(), MB_YESNO | MB_ICONQUESTION | MB_SETFOREGROUND);
						if(     cmd != IDYES ) break;
#endif
						ShellExecute(NULL, NULL, app.c_str(), NULL, NULL, SW_NORMAL);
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
						idd = IDD_MAIN_ADD_FNT1;
					else
					if( IsDlgButtonChecked(hDlg, IDC_IMPORT_DATADIR) == BST_CHECKED )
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
BOOL CALLBACK AddFnt1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			wParam = IDI_INSTALL;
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
BOOL CALLBACK NewPkg5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData     = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam    =  IDI_NEW;

			int isoID =  pData && pData->appDataIsoCmd ? pData->appDataIsoCmd : IDC_BASIC;
			int ignID =  pData && pData->appDataIgnCmd ? pData->appDataIgnCmd : IDC_NONE;

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMIN, FALSE, 0);
			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMAX, FALSE, 4);

			if( pData )
			{
				pData->appDataIsoCmd = isoID;
				pData->appDataIgnCmd = ignID;
			}

			int  level = -1;

			switch( pData->appDataIsoCmd )
			{
			case IDC_NONE:    level = 0; break;
			case IDC_BASIC:   level = 1; break;
			case IDC_SANDBOX: level = 3; break;
			}

			if( level >= 0 && pData->appDataIgnCmd == IDC_SANDBOX )
				level++;

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);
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
					SendMessage(hDlg, WM_HSCROLL, 0, 0);
				}
				break;

//			case PSN_WIZNEXT:
//				{
//					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_NEW_PKG3);
//					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
//					return TRUE;
//				}
//				break;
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
			pData     = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam    =  IDI_NEW;

			int isoID =  pData && pData->usrDataIsoCmd ? pData->usrDataIsoCmd : IDC_NONE;
			int ignID =  pData && pData->usrDataIgnCmd ? pData->usrDataIgnCmd : IDC_NONE;

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMIN, FALSE, 0);
			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMAX, FALSE, 4);

			if( pData )
			{
				pData->usrDataIsoCmd = isoID;
				pData->usrDataIgnCmd = ignID;
			}

			int  level = -1;

			switch( pData->usrDataIsoCmd )
			{
			case IDC_NONE:    level = 0; break;
			case IDC_BASIC:   level = 1; break;
			case IDC_SANDBOX: level = 3; break;
			}

			if( level >= 0 && pData->usrDataIgnCmd == IDC_SANDBOX )
				level++;

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);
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
					SendMessage(hDlg, WM_HSCROLL, 0, 0);
				}
				break;

//			case PSN_WIZNEXT:
//				{
//					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_NEW_PKG3);
//					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
//					return TRUE;
//				}
//				break;
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}
/*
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

			int cmdID =  pData && pData->appDataIsoCmd ? pData->appDataIsoCmd : IDC_BASIC;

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
			}
		}
		break;
	}

	return WizardDlgProc(hDlg, uMsg, wParam, lParam);
}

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

					if( pData )
					{
						tstring prefx    = _T("o ");
						tstring unknown  = _T("Nothing specified");
						tstring name     =  pData->name.size() ? pData->name : unknown;
						tstring appLevel =  unknown;
						tstring usrLevel =  unknown;
						tstring usrStore =  unknown;
						bool    appign   =  pData->appDataIgnCmd == IDC_SANDBOX;
						bool    usrign   =  pData->usrDataIgnCmd == IDC_SANDBOX;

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

						if( name     != unknown )
							name      = _T("\"") + name     + _T("\"");

						if( appLevel != unknown )
							appLevel  = _T("\"") + appLevel + _T("\"");

						if( usrLevel != unknown )
							usrLevel  = _T("\"") + usrLevel + _T("\"");

						tstring text1 = prefx + name     + _T(" for its name");
						tstring text2 = prefx + appLevel + _T(" for its app isolation method");
						tstring text3 = prefx + usrLevel + _T(" for its user data isolation method");
						tstring text4 = prefx + usrStore + _T(" for its user data storage method");

						SetDlgItemText(hDlg, IDC_TEXT1, text1.c_str());
						SetDlgItemText(hDlg, IDC_TEXT2, text2.c_str());
						SetDlgItemText(hDlg, IDC_TEXT3, text3.c_str());
						SetDlgItemText(hDlg, IDC_TEXT4, text4.c_str());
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
						EndDialog (hDlg, LOWORD(wParam));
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

#endif // VER060

#ifdef VER040
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "pkgsList.h"
#include <uxtheme.h>
#include <tmschema.h>
#define  SCHEME_STRINGS
#include <tmschema.h>

#include <afxres.h>
//#pragma  comment(lib,    "uxtheme")
//#pragma  comment(lib,    "delayimp")
//#pragma  comment(linker, "/DELAYLOAD:comdlg32.dll")
//#pragma  comment(linker, "/DELAYLOAD:uxtheme.dll")

struct tab
{
	LPCTSTR text;
	UINT    iDlg;
	HWND    hWnd;
	DLGPROC proc;
};

struct tool
{
	UINT irgbID;
	UINT ialfID;
	UINT ctrlID;
	UINT chldID;
	UINT toolID;
};

LRESULT CALLBACK FrameWndProc  (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK HorzSplitProc (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK VertSplitProc (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK CntrDlgProc   (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK NewPkgDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK BasicDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL    CALLBACK ActChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK InstlDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK RunApDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK DiscvDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL    CALLBACK SetChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK WarningDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK StoPathDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

void MainNewDlgInit(HWND hDlg, HMODULE hModule);
void MainNewMakeTabs(HMODULE hModule, HWND hPar1, HWND hPar2, tab* pTabs, int nTabs, HWND hCmd);
void MainNewSetTabVS(HWND hDlg);
void MainNewResize(HWND hDlg, bool justActC, UINT uMsg=0, WPARAM wParam=0, LPARAM lParam=0);
void MainNewChgTab(HWND hDlg, HWND hTab, int tab);
int  MainNewTabSelChg(HWND hDlg, NMHDR* pNMH, HWND& hTab);
void MainNewDlgPkgsNotify(HWND hDlg, NMHDR* pNMH);
void MainNewDlgActsNotify(HWND hDlg, NMHDR* pNMH);
void MainNewDlgSetsNotify(HWND hDlg, NMHDR* pNMH);

HDWP SetWindowPos(HDWP& hDWP, HWND hWnd, HWND hAft, int x, int y, int w, int h, UINT flags);

#define  IDC_CONTAINER   32765
#define  IDC_TOOLSBAR    32766
#define  IDC_STATUSBAR   32767
HWND     ghMain, ghTBar, ghSBar, ghFrame, ghActs, ghPkgs, ghSets, ghHorz, ghVert, ghActC, ghSetC;
int      gnPrjCols;
packages gPkgs;
UINT     gViewMode = ID_VIEW_BASIC;

tab gActs[] =
{
	_T("Introduction"),        IDD_NEW_INTRO,          NULL, ActChldDlgProc,
	_T("Package Settings"),    IDD_NEW_PACKG,          NULL, ActChldDlgProc,
	_T("Install App"),         IDD_NEW_INSTL,          NULL, InstlDlgProc,
	_T("Run App"),             IDD_NEW_RUNAP,          NULL, RunApDlgProc,
	_T("Discover Usage"),      IDD_NEW_DISCV,          NULL, DiscvDlgProc,
	_T("Optimize Settings"),   IDD_NEW_OPCFG,          NULL, ActChldDlgProc,
	_T("Package Up"),          IDD_NEW_PAKUP,          NULL, ActChldDlgProc
};

tab gSets0[] = // Introduction
{
	_T("General"),             IDD_NEW_INTRO_GENERAL,  NULL, SetChldDlgProc,
	_T("Packages"),            IDD_NEW_INTRO_PACKAGES, NULL, SetChldDlgProc,
	_T("Actions"),             IDD_NEW_INTRO_ACTIONS,  NULL, SetChldDlgProc,
	_T("Settings"),            IDD_NEW_INTRO_SETTINGS, NULL, SetChldDlgProc
};

tab gSets1[] = // Package Settings
{
	_T("General"),             IDD_NEW_PACKG_GENERAL,  NULL, SetChldDlgProc,
	_T("Desktop"),             IDD_NEW_PACKG_DESKTOP,  NULL, SetChldDlgProc,
	_T("Documents"),           IDD_NEW_PACKG_DOCUMNT,  NULL, SetChldDlgProc,
	_T("User Profile"),        IDD_NEW_PACKG_PROFILE,  NULL, SetChldDlgProc,
	_T("Fake Drives"),         IDD_NEW_PACKG_FAKEDRV,  NULL, SetChldDlgProc,
	_T("Fonts"),               IDD_NEW_PACKG_FONTS,    NULL, SetChldDlgProc,
	_T("Temp"),                IDD_NEW_PACKG_TEMP,     NULL, SetChldDlgProc
};

tab gSets2[] = // Install App
{
	_T("General"),             IDD_NEW_INSTL_GENERAL,  NULL, SetChldDlgProc,
	_T("Configuration"),       IDD_NEW_INSTL_INSTALL,  NULL, SetChldDlgProc
};

tab gSets3[] = // Run App
{
	_T("General"),             IDD_NEW_RUNAP_GENERAL,  NULL, SetChldDlgProc,
	_T("Configuration"),       IDD_NEW_RUNAP_CONFIG,   NULL, SetChldDlgProc
};

tab gSets4[] = // Discover Usage
{
	_T("General"),             IDD_NEW_DISCV_GENERAL,  NULL, SetChldDlgProc,
	_T("Registry Changes"),    IDD_NEW_DISCV_WARNINGS, NULL, WarningDlgProc,
	_T("File System Changes"), IDD_NEW_DISCV_WARNINGS, NULL, WarningDlgProc,
	_T("Process Changes"),     IDD_NEW_DISCV_WARNINGS, NULL, WarningDlgProc,
	_T("Stored Paths"),        IDD_NEW_DISCV_STOPATHS, NULL, StoPathDlgProc
};

tab gSets5[] = // Optimize Configs
{
	_T("General"),             IDD_NEW_OPCFG_GENERAL,  NULL, SetChldDlgProc,
	_T("Identification"),      IDD_NEW_OPCFG_IDENTIFY, NULL, SetChldDlgProc,
	_T("Registry"),            IDD_NEW_OPCFG_REGISTRY, NULL, SetChldDlgProc,
	_T("File System"),         IDD_NEW_OPCFG_FILESYST, NULL, SetChldDlgProc,
	_T("Logging"),             IDD_NEW_OPCFG_LOGGING,  NULL, SetChldDlgProc,
	_T("Discovery"),           IDD_NEW_OPCFG_DISCOVER, NULL, SetChldDlgProc,
	_T("Processes"),           IDD_NEW_OPCFG_PROCESS,  NULL, SetChldDlgProc,
	_T("Modules"),             IDD_NEW_OPCFG_MODULES,  NULL, SetChldDlgProc,
	_T("API Hooks"),           IDD_NEW_OPCFG_APIHOOKS, NULL, SetChldDlgProc,
	_T("Fake Drives"),         IDD_NEW_OPCFG_FAKEDRV,  NULL, SetChldDlgProc,
	_T("Shell Usage"),         IDD_NEW_OPCFG_SHUSAGE,  NULL, SetChldDlgProc,
	_T("No Annoyers"),         IDD_NEW_OPCFG_NOANNOY,  NULL, SetChldDlgProc
};

tab gSets6[] = // Package Up
{
	_T("General"),             IDD_NEW_PAKUP_GENERAL,  NULL, SetChldDlgProc,
	_T("Location"),            IDD_NEW_PAKUP_LOCATION, NULL, SetChldDlgProc,
	_T("Characteristics"),     IDD_NEW_PAKUP_CHARACTS, NULL, SetChldDlgProc
};

tab* gSets[] = {        gSets0,         gSets1,         gSets2,         gSets3,         gSets4,         gSets5,         gSets6  };
int  gSizs[] = { SIZEOF(gSets0), SIZEOF(gSets1), SIZEOF(gSets2), SIZEOF(gSets3), SIZEOF(gSets4), SIZEOF(gSets5), SIZEOF(gSets6) };

tool gTools[] =
{
	IDB_HOMERGB,      IDB_HOMEALF,      IDC_HOME,      IDD_HOME,      IDC_TOOL1,
	IDB_CONFIGURERGB, IDB_CONFIGUREALF, IDC_CONFIGURE, IDD_CONFIGURE, IDC_TOOL2,
	IDB_QUICKIERGB,   IDB_QUICKIEALF,   IDC_QUICKIE,   IDD_QUICKIE,   IDC_TOOL3,
	IDB_BUILDERRGB,   IDB_BUILDERALF,   IDC_BUILDER,   IDD_BUILDER,   IDC_TOOL4,
	IDB_DISCOVERRGB,  IDB_DISCOVERALF,  IDC_DISCOVER,  IDD_DISCOVER,  0,
	IDB_DESKTOPRGB,   IDB_DESKTOPALF,   IDC_DESKTOP,   IDD_DESKTOP,   0,
	IDB_DRIVERGB,     IDB_DRIVEALF,     IDC_DRIVE,     IDD_DRIVE,     0,
	IDB_TOKENIZERRGB, IDB_TOKENIZERALF, IDC_TOKENIZER, IDD_TOKENIZER, 0,
	IDB_REGGERRGB,    IDB_REGGERALF,    IDC_REGGER,    IDD_REGGER,    0,
	IDB_SNAPSHOTRGB,  IDB_SNAPSHOTALF,  IDC_SNAPSHOT,  IDD_SNAPSHOT,  0,
	IDB_LOGGERRGB,    IDB_LOGGERALF,    IDC_LOGGER,    IDD_LOGGER,    0,
	IDB_CMDLINERGB,   IDB_CMDLINEALF,   IDC_CMDLINE,   IDD_CMDLINE,   0,
	IDB_LAUNCHERRGB,  IDB_LAUNCHERALF,  IDC_LAUNCHER,  IDD_LAUNCHER,  0,
	IDB_HELPDOCSRGB,  IDB_HELPDOCSALF,  IDC_HELPDOCS,  IDD_HELPDOCS,  0,
	IDB_ABOUTRGB,     IDB_ABOUTALF,     IDC_ABOUT,     IDD_ABOUT,     0
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HMODULE hMod;
	static HWND    hBef;
	static POINT   minWin;

	BOOL ret =  FALSE;

	if( uMsg == WM_INITDIALOG )
	{
		RECT    wr;
		hBef =  GetFocus();
		hMod =  gRuntime.hModule;

		GetWindowRect (hDlg, &wr);
		dlg::SetIcon  (hDlg, IDI_MAIN);
		help::Init    (NULL, hMod,   375*4/5, gWndTxts, gHelpers);
		MainNewDlgInit(hDlg, hMod);
		PostMessage   (hDlg, WM_APP, 0, 0);

		minWin.x = wr.right  - wr.left;
		minWin.y = wr.bottom - wr.top;
	}
	else
	if( uMsg == WM_APP )
	{
		SendMessage(ghPkgs, WM_SETREDRAW, FALSE, 0);
		PkgsList(ghPkgs, gnPrjCols, gPkgs);
		if( ListView_GetItemCount(ghPkgs) )
			ListView_SetItemState(ghPkgs, 0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
		SendMessage(ghPkgs, WM_SETREDRAW, TRUE,  0);
	}
	else
	if( uMsg == WM_HELP )
	{
		ret  =  help::GetHelp(hDlg, uMsg, wParam, lParam);
	}
	else
	if( uMsg == WM_GETMINMAXINFO )
	{
		LPMINMAXINFO pMMI    = (LPMINMAXINFO)lParam;
		pMMI->ptMinTrackSize =  minWin;
	}
	else
	if( uMsg == WM_SIZE )
	{
		MainNewResize(hDlg, false, uMsg, wParam, lParam);
	}
	else
	if( uMsg == WM_INITMENUPOPUP )
	{
		if( !HIWORD(lParam) )
			CheckMenuRadioItem((HMENU)wParam, ID_VIEW_BASIC, ID_VIEW_EXPERT, gViewMode, MF_BYCOMMAND);
	}
/*	else
	if( uMsg == WM_ERASEBKGND )
	{
		ret  =  1;
		SetWindowLong(hDlg, DWL_MSGRESULT, ret);
	}*/
	else
	if( uMsg == WM_COMMAND )
	{
		UINT code = HIWORD(wParam);
		UINT ctrl = LOWORD(wParam);

		if( code == BN_CLICKED )
		{
			if( ctrl == IDCANCEL || ctrl == ID_APP_EXIT )
			{
				EndDialog(hDlg, IDOK);
			}
			else
			if( ctrl == IDOK )
			{
				if( GetFocus() == ghPkgs )
				{
					NMHDR nmh = { ghPkgs, GetDlgCtrlID(ghPkgs), LVN_ITEMACTIVATE };
					MainNewDlgPkgsNotify(hDlg, &nmh);
				}
			}
			else
			if( ctrl == ID_FILE_NEW )
			{
				if( DialogBox(hMod, MAKEINTRESOURCE(IDD_NEW_PACKAGE), hDlg, NewPkgDlgProc) == IDOK )
				{
					MainNewChgTab(hDlg, ghActs, 1); // package settings - general
					SetFocus(ghSets);
					#ifndef _DEBUG
					tstring msg = _T("File->New Package use within ") + main::GetWndText(hDlg);
					ErrorMsg(GetWindow(hDlg, GW_CHILD), msg, _T(""));
					#endif
				}
			}
			else
			if( ctrl == ID_FILE_OPEN )
			{
				#ifndef _DEBUG
				tstring msg = _T("File->Open use within ") + main::GetWndText(hDlg);
				ErrorMsg(GetWindow(hDlg, GW_CHILD), msg, _T(""));
				#endif
			}
			else
			if( ctrl == ID_FILE_SAVE )
			{
				#ifndef _DEBUG
				tstring msg = _T("File->Save use within ") + main::GetWndText(hDlg);
				ErrorMsg(GetWindow(hDlg, GW_CHILD), msg, _T(""));
				#endif
			}
			else
			if( ctrl == ID_FILE_CLOSE )
			{
				#ifndef _DEBUG
				tstring msg = _T("File->Delete use within ") + main::GetWndText(hDlg);
				ErrorMsg(GetWindow(hDlg, GW_CHILD), msg, _T(""));
				#endif
			}
			else
			if( ctrl == ID_VIEW_BASIC || ctrl == ID_VIEW_ADVANCED || ctrl == ID_VIEW_EXPERT )
			{
				gViewMode = ctrl;
			}
			else
			if( ctrl == ID_HELP_CONTENT || ctrl == IDC_HELPDOCS )
			{
				LaunchTool(_T("readme.html"),      _T(""), true, false, false);
			}
			else
			if( ctrl == ID_HELP_CNTXTHLP )
			{
				SendMessage(hDlg,   WM_SYSCOMMAND,  SC_CONTEXTHELP, MAKELPARAM(0,     0));
				SendMessage(ghTBar, TB_CHECKBUTTON, ctrl,           MAKELPARAM(FALSE, 0));
			}
			else
			if( ctrl == ID_HELP_INDEX )
			{
				LaunchTool(_T("help\\index.html"), _T(""), true, false, false);
			}
			else
			if( ctrl == ID_APP_ABOUT || ctrl == IDC_ABOUT )
			{
				DialogBox(hMod, MAKEINTRESOURCE(IDD_ABOUT_NEW), hDlg, BasicDlgProc);
			}
			else
			{
				tstring opn;
				switch( ctrl )
				{
				case ID_TOOLS_BUILDER:
				case IDC_BUILDER:        opn = _T("JPEBuilder.exe");   break;
				case ID_TOOLS_CMDLINE:
				case IDC_CMDLINE:
					{
						tstring msg = _T("JPE Cmdline use within ") + main::GetWndText(hDlg);
						ErrorMsg(GetWindow(hDlg, GW_CHILD), msg, _T(""));
					}
					break;
				case ID_TOOLS_DESKTOP:
				case IDC_DESKTOP:
					{
						tstring msg = _T("JPE Desktop use within ") + main::GetWndText(hDlg);
						ErrorMsg(GetWindow(hDlg, GW_CHILD), msg, _T(""));
					}
					break;
				case ID_TOOLS_DISCOVER:
				case IDC_DISCOVER:
					{
						tstring msg = _T("JPE Discover use within ") + main::GetWndText(hDlg);
						ErrorMsg(GetWindow(hDlg, GW_CHILD), msg, _T(""));
					}
					break;
				case IDC_DRIVE:          opn = _T("JPEDrive.exe");     break;
				case ID_TOOLS_LAUNCHER:
				case IDC_LAUNCHER:       opn = _T("JPELauncher.exe");  break;
				case ID_TOOLS_LOGGER:
				case IDC_LOGGER:         opn = _T("JPELogger.exe");    break;
				case ID_TOOLS_QUICKIE:
				case IDC_QUICKIE:        opn = _T("JPEQuickie.exe");   break;
				case ID_TOOLS_REGGER:
				case IDC_REGGER:         opn = _T("JPERegger.exe");    break;
				case ID_TOOLS_SETTINGS:
				case IDC_CONFIGURE:      opn = _T("JPEConfigure.exe"); break;
				case ID_TOOLS_SNAPSHOT:
				case IDC_SNAPSHOT:       opn = _T("JPESnapShot.exe");  break;
				case ID_TOOLS_TOKENIZER:
				case IDC_TOKENIZER:      opn = _T("JPETokenizer.exe"); break;
				}

				if( opn.size() )
					LaunchTool(opn, _T(""), false, false, LOWORD(wParam) == ID_TOOLS_LAUNCHER);
			}
		}
	}
	else
	if( uMsg == WM_NOTIFY )
	{
		UINT    ctrl = wParam;
	    NMHDR*  pNMH = (NMHDR*)lParam;

		switch( pNMH->idFrom )
		{
		case IDC_PACKAGES: MainNewDlgPkgsNotify(hDlg, pNMH); break;
		case IDC_ACTIONS:  MainNewDlgActsNotify(hDlg, pNMH); break;
		case IDC_SETTINGS: MainNewDlgSetsNotify(hDlg, pNMH); break;
		default:
			{
				if( pNMH->hwndFrom == ListView_GetHeader(ghPkgs) )
					MainNewDlgPkgsNotify(hDlg, pNMH);
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK FrameWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( uMsg == WM_NOTIFY )
		return  SendMessage(ghMain, uMsg, wParam, lParam);
/*	else
	if( uMsg == WM_ERASEBKGND )
		return  1;*/
/*	else
	if( uMsg == WM_PAINT )
	{
//		ValidateRect(hWnd, NULL);
		return  0;
	}*/

	return RetWndProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK HorzSplitProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_SETCURSOR:
		{
			SetCursor(LoadCursor(NULL, IDC_SIZEWE));
			return TRUE;
		}
	}

	return RetWndProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK VertSplitProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_SETCURSOR:
		{
			SetCursor(LoadCursor(NULL, IDC_SIZENS));
			return TRUE;
		}
	}

	return RetWndProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK CntrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
/*	case WM_ERASEBKGND:
		{
			ret  =  1;
			SetWindowLong(hDlg, DWL_MSGRESULT, ret);
		}
		break;*/

	case WM_NOTIFY:
		{
			SetWindowLong(hDlg, DWL_MSGRESULT, SendMessage(ghMain, uMsg, wParam, lParam));
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool NewPkgDlgGoodName(HWND hDlg)
{
	tchar name[MAX_PATH];
	bool  good = GetDlgItemText(hDlg, IDC_PKGNAME, name, SIZEOF(name)) > 0;

	if( good )
	{
		tchar  temp[MAX_PATH];
		good = GetTempPath(SIZEOF(temp), temp) > 0;

		if( good )
		{
			_tcscat(temp, name);

			good =     CreateDirectory(temp, NULL) == TRUE;
			if( good ) RemoveDirectory(temp);
		}
	}

	EnableWindow(GetDlgItem(hDlg, IDOK), good ? TRUE : FALSE);
	return good;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK NewPkgDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( uMsg == WM_COMMAND )
	{
		WORD ctrl = LOWORD(wParam);
		WORD code = HIWORD(wParam);

		if( ctrl == IDC_SANDBOX && code == BN_CLICKED )
		{
			bool sbox = IsDlgButtonChecked(hDlg, ctrl) == TRUE;
			EnableWindow(GetDlgItem(hDlg, IDC_PKGNAME), !sbox ? TRUE : FALSE);

			if( sbox )
				EnableWindow(GetDlgItem(hDlg, IDOK), TRUE);
			else
				NewPkgDlgGoodName(hDlg);
		}
		else
		if( ctrl == IDC_PKGNAME && code == EN_CHANGE )
		{
			NewPkgDlgGoodName(hDlg);
		}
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
						EndDialog (hDlg, LOWORD(wParam));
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
// ----------------------------------------------------------------------------
BOOL CALLBACK ActChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			MainNewSetTabVS(hDlg);
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK SetChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			MainNewSetTabVS(hDlg);
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			HWND hCmd = (HWND)GetProp(hDlg, _T("CmdWnd"));
			if(  hCmd ) SendMessage(hCmd, uMsg, wParam, lParam);
		}
		break;
	}

	return ret;
}
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetsTabsInit(HWND hDlg, bool cfg, HWND& hGen, tstring& pkgname, tstring& appname, tstring& appdir, discovery::job& runs)
{
	bool cnt = ListView_GetItemCount(ghPkgs)  >  0;
	int  pkg = ListView_GetNextItem (ghPkgs, -1, LVNI_SELECTED);
	bool oka = cnt && pkg != -1;

	EnableWindow(GetDlgItem(hDlg, IDC_ACTION), oka ? TRUE : FALSE);
	if( !oka ) return;

	TCITEM tci  = { TCIF_PARAM };
	TabCtrl_GetItem(ghSets, 0, &tci); hGen = (HWND)tci.lParam;
	TabCtrl_GetItem(ghSets, 1, &tci); HWND hCfg = (HWND)tci.lParam;

	tstring  appruns;
	tchar    txt[1024];
	UINT     ids[] = { IDC_PKGNAME, IDC_APPNAME, IDC_JOBRUNS, IDC_APPRUNS };
	tstring* str[] = {    &pkgname,    &appname, NULL,           &appruns };

	for( int c = 0; c < SIZEOF(ids); c++ )
	{
		ListView_GetItemText(ghPkgs, pkg, c, txt, SIZEOF(txt));

		if( c == 0 && !txt[0] )
		{
			int bef = pkg;
			while( --bef > -1 && !txt[0] )
				ListView_GetItemText(ghPkgs, bef, 0, txt, SIZEOF(txt));
		}

		SetDlgItemText(hGen, ids[c], txt);

		if( str[c] ) *str[c] = txt;
	}

	if( pkgname == SANDBOX )
		pkgname = _T("Toolbox\\Quickie");
	else
		pkgname = _T("Toolbox\\Quickies\\") + pkgname;

	if( discovery::JobResults(pkgname, appname.c_str(), runs, true) )
	{
		appdir  =  runs[0].apppth;
		appdir  =  string::split(appdir, true, true);
		appdir  =  appdir.substr(0, appdir.size()-1);

		if( runs.size() )
		{
			discovery::crunIt rbIt = runs.begin(), reIt = runs.end(), rIt;
			tstrings          apps;

			for( rIt = rbIt; rIt != reIt; ++rIt )
			{
				if( rIt->apppth.size() )
					apps.push_back(string::split(rIt->apppth, false, false, true, true));
			}

			if( apps.size() )
			{
				int       nruns;
				tstrings  savs = apps;
				tstringIt sbIt = savs.begin(), seIt = savs.end(), sIt;
				tstringIt abIt = apps.begin(), aeIt = apps.end(), aIt;
				std::sort(abIt,  aeIt);        aeIt = std::unique(abIt, aeIt);

				appruns += _T(" ( ");

				for( aIt = abIt; aIt != aeIt; ++aIt )
				{
					nruns = 0;
					for( sIt = sbIt; sIt != seIt; ++sIt )
					{
						if( *sIt == *aIt ) nruns++;
					}

					if( aIt != abIt ) appruns += _T(" - ");
					appruns += *aIt + _T(" <") +  string::totstr(nruns) + _T(">");
				}

				appruns += _T(" )");
				SetDlgItemText(hGen, IDC_APPRUNS, appruns.c_str());
			}
		}
	}

	PathSetDlgItemPath(hGen, IDC_APPDIR, appdir.c_str());

	if( !cfg ) return;

	SendDlgItemMessage(hCfg, IDC_CFGLIST, CB_RESETCONTENT,  0, 0);
	SendDlgItemMessage(hCfg, IDC_CFGLIST, CB_ADDSTRING,     0, (LPARAM)gProps.config.c_str());
	SendDlgItemMessage(hCfg, IDC_CFGLIST, CB_SELECTSTRING, -1, (LPARAM)gProps.config.c_str());

//	main::FindFiles(cfgpath.c_str(), _T("*.ini"), cfgs);

	tstring         fnm;
	WIN32_FIND_DATA wfd;
	tstring         mask  = gRuntime.dir + _T("\\Toolbox\\Configs\\") + appname + _T("*.ini");
	HANDLE          hFile = FindFirstFile(mask.c_str(), &wfd);
	bool            okay  = hFile != INVALID_HANDLE_VALUE;
	bool            first = true;

	while( okay )
	{
		fnm  = string::split(wfd.cFileName, false, false, true, false);
		okay = FindNextFile(hFile, &wfd) == TRUE;
		SendDlgItemMessage(hCfg, IDC_CFGLIST, CB_ADDSTRING, 0, (LPARAM)fnm.c_str());
	}

	FindClose(hFile);

	SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDC_CFGLIST, CBN_SELCHANGE), (LPARAM)GetDlgItem(hCfg, IDC_CFGLIST));
}

// ----------------------------------------------------------------------------
void SetsTabsListInit(HWND hList, LPCTSTR* cols, int ncols)
{
	int      col;
	LVCOLUMN lvc = { LVCF_TEXT, LVCFMT_LEFT, 0, NULL, 0,  0, 0, 0 };

	for( col = 0; col < ncols; col++ )
	{
//		colt         = main::LoadText(cols[col]);
		lvc.iSubItem = col;
		lvc.iOrder   = col;
//		lvc.pszText  = (LPTSTR)colt.c_str();
		lvc.pszText  = (LPTSTR)cols[col];
		ListView_InsertColumn(hList, col, &lvc);
	}

	if( ListView_GetItemCount(hList) )
	{
		ListView_SetItemState(hList, -1, 0,                            LVIS_FOCUSED | LVIS_SELECTED);
		ListView_SetItemState(hList,  0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	}

	for( col = 0; col < ncols; col++ )
		ListView_SetColumnWidth(hList, col, LVSCW_AUTOSIZE_USEHEADER);

	ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE | LVS_EX_SUBITEMIMAGES | LVS_EX_LABELTIP);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK InstlDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = ActChldDlgProc(hDlg, uMsg, wParam, lParam);

	switch( uMsg )
	{
	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED    && LOWORD(wParam) == IDC_ACTION )
			{
				tstring err = main::GetWndText(GetDlgItem(hDlg, IDC_ACTION));
				tstring msg = main::Tokenize(err, _T("&"), _T(""));
				ErrorMsg(GetParent(hDlg), msg, _T(""));
			}
			else
			if( HIWORD(wParam) == CBN_SELCHANGE && LOWORD(wParam) == IDC_CFGLIST )
			{
				tstring cfg = main::GetWndText((HWND)lParam);
				if( !cfg.size() ) break;

				tstring acfg,  apps, desc, usag;
				tstring sdir = gRuntime.dir + _T("\\Toolbox\\Configs\\");
				tstring cfgp = sdir +   cfg + _T(".ini");

				jpeKeyVal jkvas[] =
				{
					jkvTStr, _T("Config"), &acfg
				};

				main::GetIniSectVals(_T("BuildApps"), NULL, 0, cfgp.c_str(), jkvas, SIZEOF(jkvas));

				if( acfg.size() )
					cfgp = sdir + acfg + _T(".ini");

				jpeKeyVal jkvbs[] =
				{
					jkvTStr, _T("Applications"), &apps,
					jkvTStr, _T("Description"),  &desc,
					jkvTStr, _T("Usage"),        &usag
				};

				main::GetIniSectVals(_T("Build"),  NULL, 0, cfgp.c_str(), jkvbs, SIZEOF(jkvbs));

				HWND hCfg = GetParent((HWND)lParam);
				SetDlgItemText(hCfg, IDC_CFGAPPS,  apps.size() ? apps.c_str() : _T("<any>") );
				SetDlgItemText(hCfg, IDC_CFGDESC,  desc.size() ? desc.c_str() : _T("<none>"));
				SetDlgItemText(hCfg, IDC_CFGUSAGE, usag.size() ? usag.c_str() : _T("<none>"));
			}
		}
		break;

	case WM_NOTIFY:
		{
			NMHDR* pNMH = (NMHDR*)lParam;

			if( pNMH->code == TCN_SELCHANGE )
			{
				HWND             hGen;
				discovery::job   runs;
				tstring pkgname, appname, appdir;

				SetsTabsInit(hDlg, true, hGen, pkgname, appname, appdir, runs);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK RunApDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = ActChldDlgProc(hDlg, uMsg, wParam, lParam);

	switch( uMsg )
	{
	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED    && LOWORD(wParam) == IDC_ACTION )
			{
				tstring err = main::GetWndText(GetDlgItem(hDlg, IDC_ACTION));
				tstring msg = main::Tokenize(err, _T("&"), _T(""));
				ErrorMsg(GetParent(hDlg), msg, _T(""));
			}
			else
			if( HIWORD(wParam) == CBN_SELCHANGE && LOWORD(wParam) == IDC_CFGLIST )
			{
				tstring cfg = main::GetWndText((HWND)lParam);
				if( !cfg.size() ) break;

				tstring acfg,  apps, desc, usag;
				tstring sdir = gRuntime.dir + _T("\\Toolbox\\Configs\\");
				tstring cfgp = sdir +   cfg + _T(".ini");

				jpeKeyVal jkvas[] =
				{
					jkvTStr, _T("Config"), &acfg
				};

				main::GetIniSectVals(_T("BuildApps"), NULL, 0, cfgp.c_str(), jkvas, SIZEOF(jkvas));

				if( acfg.size() )
					cfgp = sdir + acfg + _T(".ini");

				jpeKeyVal jkvbs[] =
				{
					jkvTStr, _T("Applications"), &apps,
					jkvTStr, _T("Description"),  &desc,
					jkvTStr, _T("Usage"),        &usag
				};

				main::GetIniSectVals(_T("Build"),  NULL, 0, cfgp.c_str(), jkvbs, SIZEOF(jkvbs));

				HWND hCfg = GetParent((HWND)lParam);
				SetDlgItemText(hCfg, IDC_CFGAPPS,  apps.size() ? apps.c_str() : _T("<any>") );
				SetDlgItemText(hCfg, IDC_CFGDESC,  desc.size() ? desc.c_str() : _T("<none>"));
				SetDlgItemText(hCfg, IDC_CFGUSAGE, usag.size() ? usag.c_str() : _T("<none>"));
			}
		}
		break;

	case WM_NOTIFY:
		{
			NMHDR* pNMH = (NMHDR*)lParam;

			if( pNMH->code == TCN_SELCHANGE )
			{
				HWND             hGen;
				discovery::job   runs;
				tstring pkgname, appname, appdir;

				SetsTabsInit(hDlg, true, hGen, pkgname, appname, appdir, runs);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring DiscGetDirPath(ctstring& _path, int s);
tstring DiscGetRegPath(ctstring& _path);
HKEY    DiscGetRegHKEY(ctstring& _path, LPCTSTR* _subs);

// ----------------------------------------------------------------------------
BOOL CALLBACK DiscvDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = ActChldDlgProc(hDlg, uMsg, wParam, lParam);

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
		}
		break;

	case WM_COMMAND:
		{
		}
		break;

	case WM_NOTIFY:
		{
			NMHDR* pNMH = (NMHDR*)lParam;

			if( pNMH->code == TCN_SELCHANGE )
			{
				discovery::job runs;
				tstring        pkgname,  appname, appdir;
				HWND           hGen,     hList[4];
				int            nwarn[3], t;

				TCITEM         tci  = { TCIF_PARAM };

				nwarn[0] = nwarn[1] = nwarn[2] = 0;

				for( t = 0; t < SIZEOF(hList); t++ )
				{
					TabCtrl_GetItem(ghSets, t+1, &tci);
					hList[t] = GetDlgItem((HWND)tci.lParam, IDC_LIST);
					ListView_DeleteAllItems(hList[t]);
				}

				iniData             discv;
				discovery::captures probs;
				tstrings            regexcs, wfsexcs;

				SetsTabsInit(hDlg, false, hGen, pkgname, appname, appdir, runs);

				if( discovery::CheckDiscovery(pkgname, appname.c_str(), regexcs, wfsexcs, discv, probs, true) )
				{
					LVITEM                lvi;
					tstring               path;
					discovery::ccaptureIt probIt;
					LPCTSTR               type, action;
					int                   i, p = 0;

					for( probIt = probs.begin(); probIt != probs.end(); ++probIt )
					{
/*						switch( ? )
						{
						case 0: type = _T("Allowed"); break;
						case 1: type = _T("Missed");  break;
						}*/
						type = _T("Allowed");

						nwarn[probIt->type]++;

						switch( probIt->action )
						{
						case 0: action = _T("Create"); break;
						case 1: action = _T("Access"); break;
						case 2: action = _T("Modify"); break;
						case 3: action = _T("Delete"); break;
						}

						path = probIt->type == 0 ? DiscGetRegPath(probIt->path) :
												   DiscGetDirPath(probIt->path, probIt->folder);

						lvi.mask     = LVIF_TEXT | LVIF_PARAM;
						lvi.iItem    = p;
						lvi.iSubItem = 0;
						lvi.pszText  = (LPTSTR)type;
						lvi.lParam   = p;
						i            = ListView_InsertItem(hList[probIt->type], &lvi);

						ListView_SetItemText(hList[probIt->type], i, 1, (LPTSTR)action);
						ListView_SetItemText(hList[probIt->type], i, 2, (LPTSTR)path.c_str());
						ListView_SetItemText(hList[probIt->type], i, 3, (LPTSTR)probIt->call.c_str());
						ListView_SetItemText(hList[probIt->type], i, 4, (LPTSTR)probIt->func.c_str());

//						ListView_SetCheckState(hList[probIt->type], lvi.iItem, TRUE);
					}
				}

				tchar   txt[1024];
				sprintf(txt, _T("Registry: %d, File System: %d, Process: %d"), nwarn[0], nwarn[1], nwarn[2]);
				SetDlgItemText(hGen, IDC_ALLOWS, txt);
				SetDlgItemText(hGen, IDC_MISSES, _T("<unknown>"));

				for( t = 0; t < SIZEOF(hList); t++ )
				{
					bool empty = ListView_GetItemCount(hList[t]) == 0;
					int  width = empty ? LVSCW_AUTOSIZE_USEHEADER : LVSCW_AUTOSIZE;
					HWND hHead = ListView_GetHeader(hList[t]);
					int  ncols = Header_GetItemCount(hHead);

					for( int c = 0; c < ncols; c++ )
						ListView_SetColumnWidth(hList[t], c, width);
				}
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK WarningDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = SetChldDlgProc(hDlg, uMsg, wParam, lParam);

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			LPCTSTR cols[] = { _T("Type"), _T("Action"), _T("Path"), _T("Module"), _T("Function") };
			SetsTabsListInit(GetDlgItem(hDlg, IDC_LIST), cols, SIZEOF(cols));
			ret = TRUE;
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK StoPathDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = SetChldDlgProc(hDlg, uMsg, wParam, lParam);

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			LPCTSTR cols[] = { _T("Path") };
			SetsTabsListInit(GetDlgItem(hDlg, IDC_LIST), cols, SIZEOF(cols));
			ret = TRUE;
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MainNewDlgInit(HWND hDlg, HMODULE hModule)
{
	RECT  dr, cr;
	DWORD style   = WS_CHILD | WS_VISIBLE       | WS_CLIPCHILDREN  | WS_CLIPSIBLINGS;
	DWORD styleTB = style    | TBSTYLE_TOOLTIPS | TBSTYLE_LIST;
	DWORD exStyle = WS_EX_CONTROLPARENT         | WS_EX_STATICEDGE | WS_EX_TRANSPARENT;
//	int   ww      = 800*4/5;
//	int   wh      = 600*8/9;
//	int   ww      = 800;
//	int   wh      = 600;

	GetWindowRect(GetDesktopWindow(), &dr);
//	SetWindowPos (hDlg, NULL, (dr.right-dr.left-ww)/2, (dr.bottom-dr.top-wh)/2, ww, wh, SWP_NOZORDER);
	GetClientRect(hDlg, &cr);

	ghMain  = hDlg;
	ghTBar  = CreateWindowEx(0,       TOOLBARCLASSNAME, NULL,        styleTB, 0, 0, 0,       0,        hDlg, (HMENU)IDC_TOOLSBAR,  hModule, NULL);
	ghSBar  = CreateWindowEx(0,       STATUSCLASSNAME,  _T("Ready"), style,   0, 0, 0,       0,        hDlg, (HMENU)IDC_STATUSBAR, hModule, NULL);
//	ghFrame = CreateWindowEx(exStyle, _T("Static"),     NULL,        style,   0, 0, r.right, r.bottom, hDlg, (HMENU)IDC_CONTAINER, hModule, NULL);
//	ghFrame = CreateWindowEx(exStyle, _T("Static"),     NULL,        style,   0, 0, 0,       0,        hDlg, (HMENU)IDC_CONTAINER, hModule, NULL);
	ghFrame = CreateDialogParam(hModule, MAKEINTRESOURCE(IDD_CONTAINER), hDlg, CntrDlgProc, NULL);

	MainNewMakeTabs(hModule, hDlg, ghFrame, gActs, SIZEOF(gActs), NULL);

	for( int s = 0; s < SIZEOF(gSets); s++ )
		MainNewMakeTabs(hModule, hDlg, ghFrame, gSets[s], gSizs[s], gActs[s].hWnd);

	ghActC = gActs[0].hWnd;
	ghSetC = gSets[0][0].hWnd;

	ghPkgs = GetDlgItem(hDlg, IDC_PACKAGES);
	ghActs = GetDlgItem(hDlg, IDC_ACTIONS);
	ghSets = GetDlgItem(hDlg, IDC_SETTINGS);
	ghHorz = GetDlgItem(hDlg, IDC_HSPLIT);
	ghVert = GetDlgItem(hDlg, IDC_VSPLIT);

//	SetWindowLong(ghActs, GWL_STYLE,   GetWindowLong(ghActs, GWL_STYLE)   | WS_CLIPSIBLINGS);
//	SetWindowLong(ghSets, GWL_STYLE,   GetWindowLong(ghSets, GWL_STYLE)   | WS_CLIPSIBLINGS);
//	SetWindowLong(ghActs, GWL_EXSTYLE, GetWindowLong(ghActs, GWL_EXSTYLE) | WS_EX_TRANSPARENT);
//	SetWindowLong(ghSets, GWL_EXSTYLE, GetWindowLong(ghSets, GWL_EXSTYLE) | WS_EX_TRANSPARENT);

	SetWndProc(ghFrame, FrameWndProc);
	SetWndProc(ghHorz,  HorzSplitProc);
	SetWndProc(ghVert,  VertSplitProc);
	SetParent (ghActs,  ghFrame);
	SetParent (ghPkgs,  ghFrame);
	SetParent (ghSets,  ghFrame);
	SetParent (ghHorz,  ghFrame);
	SetParent (ghVert,  ghFrame);

	TBBUTTON   tbbs[SIZEOF(gTools)+1];
	LPCTSTR    lbls[] = { _T("Introduction"), _T("Configure"), _T("Quickie"), _T("Builder"), _T("Discover"), _T("Desktop"), _T("Drive"), _T("Tokenizer"), _T("Regger"), _T("Snapshot"), _T("Logger"), _T("Cmdline"), _T("Launcher"), _T("Help"), _T("About"), _T("Context Sensitive Help"), _T("") };
	HTHEME     hTheme =    main::IsAppThemed() ? OpenThemeData(ghTBar, L"TOOLBAR") : NULL;
	HIMAGELIST hIL    =    ImageList_Create(28, 28, ILC_COLOR32, 0,  0);
	HICON      hIcon  =    NULL;
	COLORREF   btnFace;

	if( hTheme )
		GetThemeColor(hTheme, TP_BUTTON, TS_NORMAL, TMT_FILLCOLOR, &btnFace);

	for( int t = 0; t < SIZEOF(tbbs); t++ )
	{
		bool csh = t == SIZEOF(gTools);

		if( hTheme )
			hIcon = gfx::LoadIcon(csh ? IDB_CNTXTHLPRGB : gTools[t].irgbID,
								  csh ? IDB_CNTXTHLPALF : gTools[t].ialfID, btnFace);
		else
			hIcon = gfx::LoadIcon(csh ? IDB_CNTXTHLPRGB : gTools[t].irgbID,
								  csh ? IDB_CNTXTHLPALF : gTools[t].ialfID, COLOR_BTNFACE);

		ImageList_AddIcon(hIL, hIcon);
		DestroyIcon(hIcon);

		tbbs[t].iBitmap   = t;
		tbbs[t].idCommand = csh ? ID_HELP_CNTXTHLP : gTools[t].ctrlID;
		tbbs[t].fsState   = TBSTATE_ENABLED;
		tbbs[t].fsStyle   = BTNS_AUTOSIZE | BTNS_BUTTON | (csh ? BTNS_CHECK : 0);
		tbbs[t].dwData    = 0;
		tbbs[t].iString   = (int)lbls[t];
	}

	if( hTheme ) CloseThemeData(hTheme);

	DWORD tbexStyle = TBSTYLE_EX_MIXEDBUTTONS | (main::IsXPPlus() ? TBSTYLE_EX_DOUBLEBUFFER : 0);

	SendMessage(ghTBar, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON),  0);
	SendMessage(ghTBar, TB_SETMAXTEXTROWS,   1,                 0);
	SendMessage(ghTBar, TB_SETBITMAPSIZE,    0,                (LPARAM)MAKELONG(32, 32));
	SendMessage(ghTBar, TB_SETEXTENDEDSTYLE, 0,                 tbexStyle);
	SendMessage(ghTBar, TB_SETIMAGELIST,     0,                (LPARAM)hIL);
	SendMessage(ghTBar, TB_ADDBUTTONS,       SIZEOF(gTools)+1, (LPARAM)tbbs);

	LPCTSTR prjs[] = { _T("Package"), _T("Application"), _T("Job Runs"), _T("App Runs"), _T("")       };
	UINT    flgs[] = {  LVCFMT_LEFT,   LVCFMT_LEFT,       LVCFMT_CENTER,  LVCFMT_CENTER,  LVCFMT_LEFT };
	gnPrjCols      =    SIZEOF(prjs);

	for( int a = 0; a < SIZEOF(gActs); a++ )
	{
		TCITEM tci = { TCIF_TEXT | TCIF_PARAM, 0, 0, (LPTSTR)gActs[a].text, 0, 0, (LPARAM)gActs[a].hWnd };
		TabCtrl_InsertItem(ghActs, a, &tci);
	}

	for( int p1 = 0; p1 < gnPrjCols; p1++ )
	{
		LVCOLUMN lvc = { LVCF_TEXT | LVCF_FMT | LVCF_WIDTH, flgs[p1], 100, (LPTSTR)prjs[p1], 0, p1 };
		ListView_InsertColumn(ghPkgs, p1, &lvc);
	}

	ListView_SetExtendedListViewStyle(ghPkgs, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE | LVS_EX_SUBITEMIMAGES | LVS_EX_LABELTIP);

	MainNewResize(hDlg, false);
	MainNewChgTab(hDlg, ghSets, 0);
	MainNewChgTab(hDlg, ghActs, 0);
}

// ----------------------------------------------------------------------------
void MainNewMakeTabs(HMODULE hModule, HWND hPar1, HWND hPar2, tab* pTabs, int nTabs, HWND hCmd)
{
	for( int t = 0; t < nTabs; t++ )
	{
		pTabs[t].hWnd = CreateDialogParam(hModule, MAKEINTRESOURCE(pTabs[t].iDlg), hPar1, pTabs[t].proc, NULL);
//		pTabs[t].hWnd = CreateDialogParam(hModule, MAKEINTRESOURCE(pTabs[t].iDlg), hPar2, pTabs[t].proc, NULL);
		SetWindowLong(pTabs[t].hWnd, GWL_ID, pTabs[t].iDlg);
		SetProp(pTabs[t].hWnd, _T("CmdWnd"), hCmd);
		SetParent(pTabs[t].hWnd, hPar2);
	}
}

// ----------------------------------------------------------------------------
void MainNewSetTabVS(HWND hDlg)
{
	if( main::IsAppThemed() )
		EnableThemeDialogTexture(hDlg, ETDT_ENABLETAB);
}

// ----------------------------------------------------------------------------
void MainNewResize(HWND hDlg, bool justActC, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( uMsg )
	{
		SendMessage(GetDlgItem(hDlg, IDC_TOOLSBAR),  uMsg, wParam, lParam);
		SendMessage(GetDlgItem(hDlg, IDC_STATUSBAR), uMsg, wParam, lParam);
		// status bar pixels are left over on this window if making the frame window taller
		InvalidateRect(ghHorz, NULL, TRUE);
	}

	RECT cr, tr, br, fr, ar, pr, sr, hr, vr;

	GetClientRect(hDlg,    &cr);
	GetWindowRect(ghTBar,  &tr);
	GetWindowRect(ghSBar,  &br);
	SetWindowPos (ghFrame, NULL, 0, tr.bottom-tr.top, cr.right-cr.left, cr.bottom-cr.top-(tr.bottom-tr.top)-(br.bottom-br.top), SWP_NOZORDER);

	GetClientRect(ghFrame, &fr);
	GetWindowRect(ghActs,  &ar);
	GetWindowRect(ghPkgs,  &pr);
	GetWindowRect(ghSets,  &sr);
	GetWindowRect(ghHorz,  &hr);
	GetWindowRect(ghVert,  &vr);

	int fw = fr.right  - fr.left;
	int fh = fr.bottom - fr.top;
	int aw = ar.right  - ar.left;
	int ph = pr.bottom - pr.top;
	int hw = hr.right  - hr.left;
	int vh = vr.bottom - vr.top;
	int px = aw        + 5;
	int hx = aw        + 0;
	int sy = ph        + 4;
	int vy = ph        + 2;

	RECT acr  = { 0, 0, aw, fh };
	TabCtrl_AdjustRect(ghActs, FALSE, &acr);

	RECT scr  = { 0, 0, fw-px, fh-sy };
	TabCtrl_AdjustRect(ghSets, FALSE, &scr);
	scr.left +=   px;   scr.right  += px;
	scr.top  +=   sy;   scr.bottom += sy;

/*	SetWindowPos(ghActs, NULL, 0,  0,    aw,    fh,    SWP_NOZORDER);
	SetWindowPos(ghPkgs, NULL, px, 0,    fw-px, ph,    SWP_NOZORDER);
	SetWindowPos(ghSets, NULL, px, sy,   fw-px, fh-sy, SWP_NOZORDER);
	SetWindowPos(ghHorz, NULL, hx, 0,    hw,    fh,    SWP_NOZORDER);
	SetWindowPos(ghVert, NULL, px, vy,   fw-px, vh,    SWP_NOZORDER);

	SetWindowPos(ghActC, NULL, acr.left, acr.top, acr.right-acr.left, acr.bottom-acr.top, SWP_NOZORDER);
	SetWindowPos(ghSetC, NULL, scr.left, scr.top, scr.right-scr.left, scr.bottom-scr.top, SWP_NOZORDER);*/

	HDWP hDWP = BeginDeferWindowPos(7);
	hDWP      = SetWindowPos(hDWP, ghActs, NULL, 0,        0,       aw,                 fh,                 SWP_NOZORDER);
	hDWP      = SetWindowPos(hDWP, ghPkgs, NULL, px,       0,       fw-px,              ph,                 SWP_NOZORDER);
	hDWP      = SetWindowPos(hDWP, ghSets, NULL, px,       sy,      fw-px,              fh-sy,              SWP_NOZORDER);
	hDWP      = SetWindowPos(hDWP, ghHorz, NULL, hx,       0,       hw,                 fh,                 SWP_NOZORDER);
	hDWP      = SetWindowPos(hDWP, ghVert, NULL, px,       vy,      fw-px,              vh,                 SWP_NOZORDER);
	hDWP      = SetWindowPos(hDWP, ghActC, NULL, acr.left, acr.top, acr.right-acr.left, acr.bottom-acr.top, SWP_NOZORDER);
	hDWP      = SetWindowPos(hDWP, ghSetC, NULL, scr.left, scr.top, scr.right-scr.left, scr.bottom-scr.top, SWP_NOZORDER);
	BOOL okay = hDWP != NULL ? EndDeferWindowPos(hDWP) : TRUE;

	ListView_SetColumnWidth(ghPkgs, gnPrjCols-1, LVSCW_AUTOSIZE_USEHEADER);
}

// ----------------------------------------------------------------------------
void MainNewChgTab(HWND hDlg, HWND hTab, int tab)
{
	if( TabCtrl_GetCurSel(hTab) != tab )
		TabCtrl_SetCurSel(hTab, tab);

	NMHDR nmh = { hTab, GetDlgCtrlID(hTab), TCN_SELCHANGE };
	SendMessage(hDlg, WM_NOTIFY, nmh.idFrom, (LPARAM)&nmh);
}

// ----------------------------------------------------------------------------
int MainNewTabSelChg(HWND hDlg, NMHDR* pNMH, HWND& hTab)
{
	if( pNMH->code != TCN_SELCHANGE ) return -1;
	int i =   TabCtrl_GetCurSel(pNMH->hwndFrom);
	if( i == -1 )                     return -1;

	int    numd =   hTab ? 1 : 0;
	int    numt =   TabCtrl_GetItemCount(pNMH->hwndFrom);
	HDWP   hDWP =   BeginDeferWindowPos(numd+numt+1);
	TCITEM tci  = { TCIF_PARAM };
	HWND   hBef =   hTab;

//	if( hTab )
//	{
//		DeferWindowPos(hDWP, hTab, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_HIDEWINDOW);
//		hTab = NULL;
//	}

	for( int t = 0; t < numt; t++ )
	{
		TabCtrl_GetItem(pNMH->hwndFrom, t, &tci);

		if( t == i )
		{
			hTab = (HWND)tci.lParam;
			hDWP =  SetWindowPos(hDWP, hTab, pNMH->hwndFrom, 0, 0, 0, 0,SWP_NOMOVE | SWP_NOSIZE);
		}

		SetWindowPos(hDWP, (HWND)tci.lParam, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | (t == i ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
	}

	if( hBef && hTab != hBef )
		SetWindowPos(hDWP, hBef, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_HIDEWINDOW);

	if( hDWP )
		EndDeferWindowPos(hDWP);

	MainNewResize(hDlg, true);
	return i;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MainNewDlgPkgsNotify(HWND hDlg, NMHDR* pNMH)
{
	if( pNMH->code == LVN_ITEMACTIVATE )
	{
		if( ListView_GetItemCount(ghPkgs) &&
			ListView_GetNextItem (ghPkgs, -1, LVNI_SELECTED) != -1 )
		{
//			if( TabCtrl_GetCurSel(ghActs) == 3 )
//				MainNewChgTab(hDlg, ghSets,  0); // run app - general
//			else
				MainNewChgTab(hDlg, ghActs,  3); // run app - general

			SetFocus(ghSets);
		}
	}

	if( pNMH->code == HDN_ENDTRACK || pNMH->code == HDN_DIVIDERDBLCLICK )
	{
		ListView_SetColumnWidth(ghPkgs, gnPrjCols-1, LVSCW_AUTOSIZE_USEHEADER);
	}
}

// ----------------------------------------------------------------------------
void MainNewDlgActsNotify(HWND hDlg, NMHDR* pNMH)
{
	int  i;
	if( (i = MainNewTabSelChg(hDlg, pNMH, ghActC)) != -1 && i >= 0 && i < SIZEOF(gSets) )
	{
		TabCtrl_DeleteAllItems(ghSets);

		for( int s = 0; s < gSizs[i]; s++ )
		{
			TCITEM tci = { TCIF_TEXT | TCIF_PARAM, 0, 0, (LPTSTR)gSets[i][s].text, 0, 0, (LPARAM)gSets[i][s].hWnd };
			TabCtrl_InsertItem(ghSets, s, &tci);
		}

		MainNewChgTab(hDlg, ghSets, 0);
		SendMessage  (ghActC, WM_NOTIFY, pNMH->idFrom, (LPARAM)pNMH);
	}
}

// ----------------------------------------------------------------------------
void MainNewDlgSetsNotify(HWND hDlg, NMHDR* pNMH)
{
	if( MainNewTabSelChg(hDlg, pNMH, ghSetC) != -1 )
		MainNewResize(hDlg, true);
}

#endif // VER040

#if defined(VER030) || defined(VER040)
void EasterEggHunt(HWND hWnd, tchar key);
HWND ghEgg = NULL;
#endif

#ifdef VER030
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK MainDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static int top = 0;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::SetIcon(hDlg, IDI_MAIN);

			RECT    wr;
			HWND    hPar = GetParent(hDlg);
			HMODULE hMod = gRuntime.hModule;

			wr.left  = 0;
			wr.right = 375;
			int maxW = (wr.right - wr.left)*4/5;

			help::Init(hPar, hMod, maxW, gWndTxts, gHelpers);

			for( int i = 0; i < SIZEOF(gTools); i++ )
			{
				HWND  hCtrl = GetDlgItem(hDlg, gTools[i].ctrlID);
				HICON hIcon = gfx::LoadIcon(gTools[i].irgbID, gTools[i].ialfID, COLOR_BTNFACE);

				SetWndProc (hCtrl, ButtonProc);
				SetProp    (hCtrl, PAGECTRLID, (HANDLE)gTools[i].chldID);
				SendMessage(hCtrl, BM_SETIMAGE, IMAGE_ICON, (LPARAM)hIcon);

				if( gTools[i].toolID )
				{
					RECT rTool = dlg::CtlPos(hDlg, gTools[i].toolID);
					SetWindowPos(hCtrl, NULL, rTool.left, rTool.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
					ShowWindow  (hCtrl, SW_SHOW);
					EnableWindow(hCtrl, TRUE);
				}

				if( gTools[i].chldID )
				{
					hCtrl = CreateDialog(hMod, MAKEINTRESOURCE(gTools[i].chldID), hDlg, ChldDlgProc);
					SetWindowLong(hCtrl, GWL_ID, gTools[i].chldID);
					if( gTools[i].chldID == IDD_HOME )
						ghEgg = GetDlgItem(hCtrl, IDC_EGG);
				}
			}

			SetWndProc(GetDlgItem(hDlg, IDC_UP),   ArrowProc);
			SetWndProc(GetDlgItem(hDlg, IDC_DOWN), ArrowProc);

			PagesChg(hDlg, gTools[0].ctrlID);

#if defined(VER040) && defined(_DEBUG)
			EasterEggHunt(hDlg, _T('j'));
			EasterEggHunt(hDlg, _T('p'));
			EasterEggHunt(hDlg, _T('e'));
#endif
			PostMessage(hDlg, WM_APP+256, 0, 0);
		}
		break;

	case WM_APP+256:
		{
			tchar   path[MAX_PATH];
			LPCTSTR home = gRuntime.dir.c_str();

			{
				typedef BOOL (__stdcall *tdIsWow64Process)(HANDLE hProcess, PBOOL Wow64Process);
				tdIsWow64Process pIsWow64Process = (tdIsWow64Process)GetProcAddress(GetModuleHandle(_T("kernel32.dll")), "IsWow64Process");
				BOOL             isWow64 = FALSE;

				if( pIsWow64Process && pIsWow64Process(GetCurrentProcess(), &isWow64) && isWow64 )
				{
					tstring ttl =  JPEAPPNM;
					tstring msg = _T("For technical reasons, any application run via JauntePE or any of its tools, or from a JauntePE-\n")
								  _T("built application launcher, will not be portablized when run on 64-bit versions of Windows.\n\n")
								  _T("The changelog gives more detail regarding the problem if you're interested.");
					MessageBox(hDlg, msg.c_str(), ttl.c_str(), MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
				}
			}

			for( int f = 0; f < 256; f++ )
			{
				*path = _T('\0');

				if( SHGetSpecialFolderPath(NULL, path, f, FALSE) && *path )
				{
					if( _tcsnicmp(home, path, _tcslen(path)) == 0 )
					{
						tstring ttl =  JPEAPPNM;
						tstring msg = _T("For technical reasons, any application portably run via JauntePE or any of its tools, or from a\n")
									  _T("portablized application launcher, should not be run with a portable file system that is rooted\n")
									  _T("within a non-portable special folder such as the one JauntePE is currently running from.\n\n")
									  _T("In other words, please move the JauntePE home directory to a non-special folder directory.\n")
									  _T("One that is not on your Desktop or in your My Documents folder or in the Program Files folder\n")
									  _T("or in your User Profile (Documents and Settings\\%user%) folder, etc.\n\n")
									  _T("Please see the Known Limitations section of the documentation for a more detailed reason why.");
						MessageBox(hDlg, msg.c_str(), ttl.c_str(), MB_OK | MB_ICONWARNING | MB_SETFOREGROUND);
						break;
					}
				}
			}
		}
		break;

	case WM_CLOSE:
	case WM_DESTROY:
		{
			PostQuitMessage(0);
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_APP:
		{
			if( wParam )
				gDlgs.push_back((HWND)lParam);
			else
				gDlgs.remove((HWND)lParam);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctrl  = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctrl )
					{
					case IDC_UP:
					case IDC_DOWN:
						{
							int inc = ctrl == IDC_UP ? -1 : 1;
							int beg = top  +  inc; // the new top, if valid
							int num = 4;           // # of visible tools
							int end = beg  +  num;

							if( beg < 0 ) break;
							if( beg > (int)(SIZEOF(gTools) - num) ) break;

							for( int i = 0; i < SIZEOF(gTools); i++ )
							{
								HWND hCtrl = GetDlgItem(hDlg, gTools[i].ctrlID);
								bool show  = i >= beg && i < end;

								if( show && gTools[i-beg].toolID )
								{
									RECT rTool = dlg::CtlPos(hDlg, gTools[i-beg].toolID);
									SetWindowPos(hCtrl, NULL, rTool.left, rTool.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
								}

								ShowWindow  (hCtrl, show ? SW_SHOW : SW_HIDE);
								EnableWindow(hCtrl, show ? TRUE    : FALSE);
							}

							top = beg;
						}
						break;

					case IDOK:
					case IDCANCEL:
						{
							EndDialog(hDlg, IDCANCEL);
						}
						break;

					default:
						{
							for( int i = 0; i < SIZEOF(gTools); i++ )
							{
								if( ctrl == gTools[i].ctrlID )
								{
									PagesChg(hDlg, ctrl);
									break;
								}
							}
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_MOUSEWHEEL:
		{
			short n = ((short)HIWORD(wParam))/WHEEL_DELTA;
			UINT  ctrl = n > 0 ? IDC_UP : IDC_DOWN;
			HWND  hCtl = GetDlgItem(hDlg, ctrl);
			PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(ctrl, BN_CLICKED), (LPARAM)hCtl);
			return 1;
		}
		break;
	}

	return ret;
}

#endif // VER030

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

#if defined(VER030) && defined(VER040)
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void EasterEggHunt(HWND hWnd, tchar key)
{
	static int     egg   =    0;
	static LPCTSTR txt[] = { _T(""), _T("e"), _T("eg"), _T("egg") };

	if(      (key == _T('J') || key == _T('j')) && egg == 0 ) egg = 1;
	else if( (key == _T('P') || key == _T('p')) && egg == 1 ) egg = 2;
	else if( (key == _T('E') || key == _T('e')) && egg == 2 ) egg = 3;
	else                                                      egg = 0;

	if( ghEgg )
		SetWindowText(ghEgg, txt[egg]);

	if( egg == 3 )
	{
		DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW),
					   GetParent(hWnd), MainNewDlgProc, NULL);
		SetWindowText (ghEgg, _T(""));
		egg =  0;

#ifdef _DEBUG
		DestroyWindow(hWnd);
#endif
	}
}
#endif

#if defined(VER030)
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ScrollBtnDraw(HWND hWnd, HDC hDC)
{
	RECT r;
	GetWindowRect(hWnd, &r);
	r.right    -= r.left;
	r.bottom   -= r.top;
	r.left      = 0;
	r.top       = 0;
	bool up     = GetDlgCtrlID(hWnd) == IDC_UP;
	bool pushed = (BOOL)GetProp(hWnd, SCROLLBTNPUSHED) == TRUE;
	UINT state  = DFCS_FLAT   | DFCS_TRANSPARENT;
	state      |= up          ? DFCS_SCROLLUP : DFCS_SCROLLDOWN;
	state      |= pushed      ? DFCS_PUSHED   : 0;
	HDC  hBC    = hDC != NULL ? hDC           : GetDC(hWnd);

	DrawFrameControl(hBC, &r, DFC_SCROLL, state);

	if( GetFocus() == hWnd )
	{
		InflateRect(&r, -GetSystemMetrics(SM_CXEDGE), -GetSystemMetrics(SM_CYEDGE));
		DrawFocusRect(hBC, &r);
	}

	if( hBC != hDC ) ReleaseDC(hWnd, hBC);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT CALLBACK ArrowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_SETCURSOR:
		{
			SetCursor(LoadCursor(NULL, IDC_HAND));
			return TRUE;
		}

	case WM_PAINT:
	case WM_NCPAINT:
		{
			PAINTSTRUCT          ps;
			BeginPaint   (hWnd, &ps);
			ScrollBtnDraw(hWnd,  ps.hdc);
			EndPaint     (hWnd, &ps);
			return 0;
		}

	case WM_KEYDOWN:
	case WM_KEYUP:
		{
			if( wParam == VK_SPACE )
			{
				BOOL pushed = uMsg != WM_KEYUP;

				SetProp(hWnd, SCROLLBTNPUSHED, (HANDLE)pushed);
				ScrollBtnDraw(hWnd, NULL);

				if( !pushed )
					dlg::SndClick(GetParent(hWnd), GetDlgCtrlID(hWnd));

				return 0;
			}
		}
		break;

	case WM_LBUTTONDOWN:
	case WM_LBUTTONDBLCLK:
	case WM_LBUTTONUP:
		{
			BOOL pushed = uMsg != WM_LBUTTONUP;

			SetProp(hWnd, SCROLLBTNPUSHED, (HANDLE)pushed);
			ScrollBtnDraw(hWnd, NULL);

			if( !pushed )
				dlg::SndClick(GetParent(hWnd), GetDlgCtrlID(hWnd));

			return 0;
		}
	}

	return RetWndProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT CALLBACK ButtonProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_SETCURSOR:
		{
			SetCursor(LoadCursor(NULL, IDC_HAND));
			return TRUE;
		}
	}

	return RetWndProc(hWnd, uMsg, wParam, lParam);
}

#endif // VER030

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LaunchTool(ctstring& opn, ctstring& prm, bool helpDocs, bool cmdLine, bool launcher)
{
	tstring open = opn;
	tstring parm = prm;
	tstring tdir = gRuntime.dir;

	if( helpDocs )
	{
		if( gProps.htmPath.size() )
		{
			parm = tdir + CHILDDIR + open;
			open = gProps.htmPath;
		}
	}
	else
	{
		tdir +=            _T("\\Toolbox");
		tdir += cmdLine  ? _T("\\Cmdline")  : _T("");
		tdir += launcher ? _T("\\Launcher") : _T("");
		open  = tdir     +  CHILDDIR + open;
	}

	tchar               cdir[MAX_PATH];
	GetCurrentDirectory(SIZEOF(cdir), cdir);
	SetCurrentDirectory(tdir.c_str());
	ShellExecute(NULL,  NULL, open.c_str(), parm.size() ? parm.c_str() : NULL, tdir.c_str(), SW_SHOWNORMAL);
	SetCurrentDirectory(cdir);
}

// ----------------------------------------------------------------------------
void LaunchCmdLine(ctstring& path, bool launch)
{
	tstring opn  = _T("JPECmdline.exe");
	tstring prm  = launch ? _T("-l -r -f ") : _T("-b -a ");
	prm         += _T("\"") + path + _T("\"");

	LaunchTool(opn, prm, false, true, false);
}

#if defined(VER030)
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK ChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			HWND hPar =  GetParent(hDlg);
			UINT ctrl =  GetDlgCtrlID(GetDlgItem(hPar, IDC_CHILD));
			RECT r    =  dlg::CtlPos(hPar, ctrl);
			SetWindowPos(hDlg, NULL, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

			if( main::IsAppThemed() )
				EnableThemeDialogTexture(hDlg, ETDT_ENABLETAB);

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
			UINT ctrl  = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					if( ctrl != IDC_LAUNCH && ctrl != IDC_LAUNCH2 ) break;

					tstring opn, prm;
					UINT    pagID = GetDlgCtrlID(hDlg);

					switch( pagID )
					{
					case IDD_CONFIGURE: opn = _T("JPEConfigure.exe");       break;
					case IDD_QUICKIE:   opn = _T("JPEQuickie.exe");         break;
					case IDD_BUILDER:   opn = _T("JPEBuilder.exe");         break;
					case IDD_DRIVE:     opn = _T("JPEDrive.exe");           break;
					case IDD_TOKENIZER: opn = _T("JPETokenizer.exe");       break;
					case IDD_REGGER:    opn = _T("JPERegger.exe");          break;
					case IDD_SNAPSHOT:  opn = _T("JPESnapShot.exe");        break;
					case IDD_LOGGER:    opn = _T("JPELogger.exe");          break;
					case IDD_LAUNCHER:  opn = _T("JPELauncher.exe");        break;
					case IDD_HELPDOCS:  opn = _T("readme.html");            break;

					case IDD_DISCOVER:
						ErrorMsg(hDlg, _T("JPE Discover"),
								_T("Using JPE Quickie to portably run an application and then\n")
								_T("creating an optimized package, will yield similar results."));
						break;

					case IDD_DESKTOP:
						ErrorMsg(hDlg, _T("JPE Desktop"),
								_T("There is an example that may interest you that shows how to\n")
								_T("portably run Explorer to make use of a portable SendTo directory."));
						break;

					case IDD_CMDLINE:
						{
							static LPCTSTR typs[] =
							{
								_T("Supported Files (*.exe, *.scr)"),
								_T("Applications (*.exe)"),
								_T("Screen savers (*.scr)")
							};
							static LPCTSTR exts[] =
							{
								_T("*.exe;*.scr"),
								_T("*.exe"),
								_T("*.scr")
							};

//							tstring ttl  =  main::LoadText(IDS_SELECTAPP);
							tstring ttl  = _T("Browse to and select the application:");
							tstring dir  =  gRuntime.dir + _T("\\..");
							tstring fnm  = _T("");
							tstring path =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true);

							if( path.size() )
							{
								LaunchCmdLine(path, ctrl == IDC_LAUNCH);
							}
						}
						break;
					}

					if( opn.size() )
					{
						LaunchTool(opn, prm, pagID == IDD_HELPDOCS, false, pagID == IDD_LAUNCHER);
					}
				}
				break;
			}
		}
		break;

	case WM_DROPFILES:
		{
			tstrings apps;
			tchar    path[MAX_PATH];
			HDROP    hDrop = (HDROP)wParam;
			int      napps = DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);

			for( int i = 0; i < napps; i++ )
			{
				DragQueryFile(hDrop, i, path, SIZEOF(path));

				if( path::IsApp(path) )
					apps.push_back(path);
			}

			POINT dp;
			bool  okay = apps.size() > 0 && DragQueryPoint(hDrop, &dp);

			DragFinish(hDrop);
			if( !okay ) break;

			RECT  rl, rb;
			GetWindowRect (GetDlgItem(hDlg, IDC_LAUNCH),  &rl);
			GetWindowRect (GetDlgItem(hDlg, IDC_LAUNCH2), &rb);
			ClientToScreen(hDlg, &dp);

			bool launch =   dp.x  > rl.left && dp.x < rl.right && dp.y > rl.top && dp.y < rl.bottom;
			bool build  =   dp.x  > rb.left && dp.x < rb.right && dp.y > rb.top && dp.y < rb.bottom;
			if( !launch && !build ) break;

			for( size_t a = 0; a < apps.size(); a++ )
				LaunchCmdLine(apps[a].c_str(), launch);
		}
		break;

//	case WM_CTLCOLORDLG:
//		{
//			ret = (BOOL)GetSysColorBrush(COLOR_WINDOW);
//		}
//		break;
//
//	case WM_CTLCOLORSTATIC:
//		{
//			SetTextColor((HDC)wParam, GetSysColor(COLOR_WINDOWTEXT));
//			SetBkColor((HDC)wParam, GetSysColor(COLOR_WINDOW));
//			ret = (BOOL)GetStockObject(NULL_BRUSH);
//		}
//		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void PagesChg(HWND hDlg, UINT btnID)
{
	HWND hBtn  = GetDlgItem(hDlg, btnID);
	UINT pagID = (UINT)GetProp(hBtn, PAGECTRLID);

	if( pagID )
	{
		HWND hBef  = GetWindow(hDlg, GW_CHILD);
		UINT befID = GetDlgCtrlID(hBef);

		if( pagID != befID )
		{
			HWND hPag = GetDlgItem(hDlg, pagID);
			SetWindowPos(hPag, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
			ShowWindow  (hPag, SW_SHOW);
			ShowWindow  (hBef, SW_HIDE);
		}
	}
}
#endif // VER030

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ErrorMsg(HWND hDlg, ctstring& txt, ctstring& add)
{
#ifdef VER060
	tstring msg  = main::LoadText(txt);
	msg         += add.size() ? (_T("\n\n") + main::LoadText(add)) : _T("");
	tstring ttl  = gRuntime.apptitl;
#else
	tstring msg  = txt + _T(" is not implemented yet.");
	msg         += add.size() ? (_T("\n\n") + add) : _T("");
	tstring ttl  = main::GetWndText(GetParent(hDlg));
#endif

	MessageBox(hDlg, msg.c_str(), ttl.c_str(), MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT RetWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
#if defined(VER030) && defined(VER040)
	if( uMsg == WM_KEYDOWN )
		EasterEggHunt(hWnd, wParam);
#endif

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
#ifdef VER060
void SetTextModeText(ctstring& textMode, ctstring& locale, bool apply)
#else
void SetTextModeText(ctstring& textMode, bool apply)
#endif
{
	tstring configPath = gRuntime.profile;
	tstring stringSect = JPEAPPNM + textMode + _T("StringText");
	tstring localeSect = JPEAPPNM + textMode + _T("LocaleText");
	tstring helperSect = JPEAPPNM + textMode + _T("HelperText");

#ifdef  VER060
	tstring localePath = gRuntime.dir + _T("\\Toolbox\\Locales\\") + locale + _T(".cfg");

	if( !path::Exists(localePath) )
	{
		localePath = gRuntime.dir + _T("\\Toolbox\\Locales\\") + _T("en-US") + _T(".cfg");

		if( !path::Exists(localePath) )
			localePath = gRuntime.profile;
	}

	configPath = localePath;
#endif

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

#ifdef VER060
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
#endif
		}
		break;
	}

	return 0;
}
} // main namespace

// ----------------------------------------------------------------------------
bool main::BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, bool jpepkg, tstring& path)
{
	BTFData dataCB;
	tchar   displayName[MAX_PATH];

	dataCB.start        =   start;
	dataCB.jpepkg       =   jpepkg;

	UINT         flags  =   BIF_NEWDIALOGSTYLE | BIF_RETURNFSANCESTORS | BIF_RETURNONLYFSDIRS;
	if( jpepkg ) flags |=   BIF_NONEWFOLDERBUTTON;
//	else         flags |=   BIF_EDITBOX;
	tstring      ttlstr =   LoadText(prompt);
	BROWSEINFO   bi     = { hWnd, NULL, displayName, ttlstr.c_str(), flags, BrowseToFolderCB, (LPARAM)&dataCB, 0 };
	bool         ret    =   false;
	LPITEMIDLIST pIDL   =   SHBrowseForFolder(&bi);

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
tstring main::GetJPESpecialFolder(ctstring& path)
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
					retp = main::LoadText(shell::GetSpecialFolder(f));
				}
			}
		}
	}

	return  retp;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef VER060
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
#endif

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

#ifdef VER060
	if( jpeOnly )
	{
		ofn.Flags      |= OFN_ENABLEHOOK;
		ofn.lpfnHook    = GOFNHookProc;
	}
#endif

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
#ifdef VER060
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
#endif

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

#ifdef VER060
	ofn.Flags          |= OFN_ENABLEHOOK;
	ofn.lpfnHook        = GSFNHookProc;
#endif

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
			str =  LoadText(str) + _T("\t") + key;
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
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::RunUPX(LPCTSTR exepath, bool pack)
{
	STARTUPINFO         si;
	PROCESS_INFORMATION pi;
	tstring             cmdLine;

	if( pack )
	{
		tstring ext = string::split(exepath, false, false, false, true);
		bool    dll = stricmp(ext.c_str(), _T(".dll")) == 0;
		cmdLine     = dll ? gProps.upxDllPack : gProps.upxExePack;
	}
	else
		cmdLine     = gProps.upxUnpack;

	cmdLine += _T(" \"") + tstring(exepath) + _T("\"");
	cmdLine  = _T("\"")  +  gProps.upxPath  + _T("\" ") + cmdLine;

	ZeroMemory(&pi,  sizeof(pi));
	ZeroMemory(&si,  sizeof(si));

	si.cb          = sizeof(si);
	si.wShowWindow = SW_HIDE;
	si.dwFlags     = STARTF_FORCEOFFFEEDBACK | STARTF_USESHOWWINDOW | STARTF_USEPOSITION | STARTF_USESIZE;

	BOOL okay      = CreateProcess(NULL, (LPTSTR)cmdLine.c_str(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);

	if( pi.hThread ) CloseHandle(pi.hThread);
	if( pi.hProcess == NULL ) return false;

	DWORD ec = 0;
	WaitForSingleObject(pi.hProcess, INFINITE);
	GetExitCodeProcess (pi.hProcess, &ec);
	CloseHandle(pi.hProcess);

	return true;
}*/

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
	TCHAR* info = new tchar[size+1];

	GetLocaleInfo(lcid, type, info, size);

	tstring retn = info;

	delete [] info;

	return  retn;
}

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
}

// ----------------------------------------------------------------------------
tstring GetLanguage()
{
	return GetInfo(LOCALE_SLANGUAGE, LOCALE_USER_DEFAULT);
}

// ----------------------------------------------------------------------------
tstring GetLanguage(LANGID langID)
{
	return GetInfo(LOCALE_SLANGUAGE, MAKELCID(langID, SORT_DEFAULT));
}

// ----------------------------------------------------------------------------
tstring GetLocale()
{
	return GetLocale(GetUserDefaultLangID());
}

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
}

}; // locale

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring DiscGetDirPath(ctstring& _path, int s)
{
	tstring special          = shell::GetSpecialFolder(s);
	tstring path             = _path;
	tchar   folder[MAX_PATH] = _T("");
	int     p;

	SHGetSpecialFolderPath(NULL, folder, s, FALSE);

	if( special.size() && *folder && ((p = path.find(folder)) != tstring::npos) )
	{
		special = _T("%") + special + _T("%");
		path.replace(p, _tcslen(folder), special);
	}

	return path;
}

// ----------------------------------------------------------------------------
HKEY DiscGetRegHKEY(ctstring& _path, LPCTSTR* _subs)
{
	static ctstring hkeys[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS"), _T("HKEY_CURRENT_CONFIG") };
	static HKEY     hsubs[] = {     HKEY_CLASSES_ROOT,       HKEY_CURRENT_USER,       HKEY_LOCAL_MACHINE,       HKEY_USERS,       HKEY_CURRENT_CONFIG };
	HKEY   path =   NULL;

	for( int s = 0; s < SIZEOF(hkeys); s++ )
	{
		if( _tcsnicmp(_path.c_str(), hkeys[s].c_str(), hkeys[s].size()) == 0 )
		{
			path = hsubs[s];
			if(    _subs )
				  *_subs = _path.c_str() + hkeys[s].size() + 1;
			break;
		}
	}

	return path;
}

// ----------------------------------------------------------------------------
tstring DiscGetRegPath(ctstring& _path)
{
	static  ctstring hkeys[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS"), _T("HKEY_CURRENT_CONFIG") };
	static  ctstring hsubs[] = { _T("HKCR"),              _T("HKCU"),              _T("HKLM"),               _T("HKU"),        _T("HKCC") };
	tstring path =  _path;
	int     p;

	for( int s = 0; s < SIZEOF(hkeys); s++ )
	{
		while( (p = path.find(hkeys[s])) != tstring::npos )
			path.replace(p, hkeys[s].size(), hsubs[s]);
	}

	return path;
}

/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define TSTERR
#ifdef  TSTERR

// ----------------------------------------------------------------------------
#pragma comment(lib, "advapi32")
#pragma comment(lib, "lz32")

// ----------------------------------------------------------------------------
void CheckError(LPCTSTR pth, LPCTSTR ttl)
{
	SetLastError(0);
//	int     ret = AddFontResource(pth);
//	BOOL    ret = CopyFile(pth, _T("C:\\temp.tmp"), TRUE);
//	BOOL    can = FALSE;
//	BOOL    ret = CopyFileEx(pth, _T("C:\\temp.tmp"), NULL, 0, &can, COPY_FILE_FAIL_IF_EXISTS);
//	HANDLE  ret = CreateFile(pth, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
//	BOOL    ret = DeleteFile(pth);
//	WIN32_FIND_DATA ffd;
//	HANDLE  ret = FindFirstFile(pth, &ffd);
//	WIN32_FIND_DATA ffd;
//	HANDLE  ret = FindFirstFileEx(pth, FindExInfoStandard, &ffd, FindExSearchNameMatch, NULL, 0);
//	DWORD   typ;
//	BOOL    ret = GetBinaryType(pth, &typ);
//	DWORD   ret = GetCompressedFileSize(pth, NULL);
//	tchar   tmp[MAX_PATH];
//	int     ret = GetExpandedName((LPTSTR)pth, tmp);
//	DWORD   ret = GetFileAttributes(pth);
//	WIN32_FILE_ATTRIBUTE_DATA fi;
//	BOOL    ret = GetFileAttributesEx(pth, GetFileExInfoStandard, &fi);
//	DWORD   sds;
//	BYTE    sec[1024];
//	BOOL    ret = GetFileSecurity(pth, OWNER_SECURITY_INFORMATION, &sec, SIZEOF(sec), &sds);
//	tchar   tmp[MAX_PATH];
//	DWORD   ret = GetLongPathName(pth, tmp, SIZEOF(tmp));
//	HMODULE ret = GetModuleHandle(_T("C:\\Program Files\\kernel32.dll"));
//	UINT    ret = GetPrivateProfileInt(_T("App"), _T("Key"), 0, pth);
//	tchar   tmp[1024];
//	DWORD   ret = GetPrivateProfileSection(_T("App"), tmp, SIZEOF(tmp), pth);
//	tchar   tmp[MAX_PATH];
//	DWORD   ret = GetShortPathName(pth, tmp, SIZEOF(tmp));
//	HMODULE ret = LoadLibrary(pth);
//	HMODULE ret = LoadLibraryEx(pth, NULL, LOAD_LIBRARY_AS_DATAFILE);
//	BOOL    ret = MoveFile(pth, _T("C:\\temp.tmp"));
//	BOOL    ret = MoveFileEx(pth, _T("C:\\temp.tmp"), MOVEFILE_WRITE_THROUGH);
//	BOOL    ret = MoveFileWithProgress(pth, _T("C:\\temp.tmp"), NULL, NULL, MOVEFILE_WRITE_THROUGH);
//	OFSTRUCT rob;
//	HFILE   ret = OpenFile(pth, &rob, OF_EXIST);
//	ReplaceFile(
//	BOOL    ret = SetFileAttributes(pth, FILE_ATTRIBUTE_NORMAL);
//	BYTE    sec[1024];
//	BOOL    ret = SetFileSecurity(pth, OWNER_SECURITY_INFORMATION, &sec);
//	HFILE   ret = _lcreat(pth, 0);
//	HFILE   ret = _lopen(pth, OF_READ);
//	BOOL    ret = SetCurrentDirectory(pth);
	BOOL    ret = CreateDirectory(pth, NULL);
	DWORD   err = GetLastError();
	LPVOID  msg;
	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				  NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&msg, 0, NULL);
	MessageBox(NULL, (LPCTSTR)msg, ttl, MB_OK | MB_ICONINFORMATION);
	LocalFree(msg);
}

#endif
*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define TSTMAIL
#ifdef  TSTMAIL

// ----------------------------------------------------------------------------
void TestMailslot()
{
	tchar  clntMail[MAX_PATH];
	tchar  srvrMail[MAX_PATH] = _T("\\\\.\\mailslot\\");
	HANDLE hSrvMail           =  NULL;
	HANDLE hCltMail           =  NULL;

	GetModuleFileName(NULL, srvrMail+_tcslen(srvrMail), SIZEOF(srvrMail)-_tcslen(srvrMail));
//	_tcscpy(clntMail, srvrMail);
	_stprintf(clntMail, _T("%s\\*"), srvrMail);

	_stprintf(srvrMail+_tcslen(srvrMail), _T("\\%ld"), GetCurrentProcessId());

	if( (hSrvMail = CreateMailslot(srvrMail, 0, MAILSLOT_WAIT_FOREVER, NULL)) != INVALID_HANDLE_VALUE )
	{
		if( (hCltMail = CreateFile(clntMail, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL)) != INVALID_HANDLE_VALUE )
		{
			DWORD   wrt;
			LPCTSTR msg = _T("This is a test message");

			WriteFile  (hCltMail, msg, _tcslen(msg)+1, &wrt, NULL);
			CloseHandle(hCltMail);
		}

		while( true )
		{
			DWORD siz = 0, num = 0;
			GetMailslotInfo(hSrvMail, NULL, &siz, &num, NULL);

			if( siz == MAILSLOT_NO_MESSAGE || !num ) break;

			DWORD  red = 0;
			tchar* msg = (tchar*)new BYTE[siz];
			ReadFile(hSrvMail, msg, siz, &red, NULL);
			delete [] msg;
		}

		CloseHandle(hSrvMail);
	}
}

#endif
*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define TSTSPINLOCK
#ifdef  TSTSPINLOCK

#define TSTSHARED
#ifdef  TSTSHARED
// ----------------------------------------------------------------------------
bool InitShared(HANDLE& hShared, LONG*& pShared, size_t mapSize, LPCTSTR name)
{
	hShared =  CreateFileMapping((HANDLE)0xFFFFFFFF, NULL, PAGE_READWRITE, 0, 1024*1024, name);
	if( !hShared ) return false;
	pShared = (LONG*)MapViewOfFile(hShared, FILE_MAP_ALL_ACCESS, 0, 0, mapSize);
	if( !pShared ) return false;
	return true;
}
#endif

// ----------------------------------------------------------------------------
tstring MakeObjName(LPCTSTR suffix)
{
	tchar   module[MAX_PATH];
	GetModuleFileName(NULL, module, SIZEOF(module));
	tstring name = tstring(JPEAPPNM) + suffix + _T(".{") + module + _T("}");
	size_t  p    = tstring::npos;
	while( (p    = name.find(_T('\\'))) != tstring::npos ) name[p] = _T('/');
	return  name;
}

// ----------------------------------------------------------------------------
void TestSpinLock()
{
	SYSTEMTIME st;
	tstring    msg;
	DWORD      tm [4];
	LONG       lb [4];
	LONG*      plb[4] = { &lb[0], &lb[1], &lb[2], &lb[3] };
//	size_t     nt     =    20000000;
	size_t     nt     =    1000;
	bool       okay   =    true;

#ifdef TSTSHARED
	msg             = _T("Multi-process test");
	size_t  np      =  4;
	size_t  mapSize =  sizeof(LONG)*3;
	tstring mapName =  MakeObjName(_T(" shared_fsmap"));
	tstring mtxName =  MakeObjName(_T(" shared_mutex"));
	tstring synName =  MakeObjName(_T(" shared_syncr"));
	HANDLE  hMutex  =  CreateMutex(NULL, TRUE, mtxName.c_str());
	if(    !hMutex )   return;

	DWORD  lastErr  =  GetLastError();
	HANDLE hShared  =  NULL;
	LONG*  pShared  =  NULL;

	if( lastErr    !=  ERROR_ALREADY_EXISTS )
	{
		msg        += _T(" - parent:\n\n");

		if( okay    =  InitShared(hShared, pShared, mapSize, mapName.c_str()) )
		{
			pShared[0] = pShared[1] = pShared[2] = 0;

			LPTSTR cmdLine = GetCommandLine();
			HANDLE hSyncr  = CreateEvent(NULL, TRUE, FALSE, synName.c_str());
			if(   !hSyncr )  okay = false;

			if( okay )
			{
				for( size_t p = 0; p < np - 1; p++ )
				{
					STARTUPINFO         si;
					PROCESS_INFORMATION pi;
					ZeroMemory(&si, sizeof(si));
					ZeroMemory(&pi, sizeof(pi));
					okay = CreateProcess(NULL, cmdLine, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi) == TRUE;
					if( !okay )     break;
					CloseHandle(pi.hProcess);
					CloseHandle(pi.hThread);
					WaitForSingleObject(hSyncr, INFINITE);
				}

				CloseHandle(hSyncr);
			}
		}
	}
	else
	{
		msg          += _T(" - child:\n\n");
		HANDLE hSyncr = OpenEvent(EVENT_MODIFY_STATE, FALSE, synName.c_str());
		if(   !hSyncr ) okay = false;
		if( okay )
		{
			PulseEvent (hSyncr);
			CloseHandle(hSyncr);
			WaitForSingleObject(hMutex, INFINITE);
			if( !InitShared(hShared, pShared, mapSize, mapName.c_str()) ) okay = false;
		}
	}

	ReleaseMutex(hMutex);
	CloseHandle (hMutex);

	if( okay )
	{
		// ----------------------------
		LONG* pLock = &pShared[0];
		plb[2]      = &pShared[1];
		plb[3]      = &pShared[2];

		// ----------------------------
		size_t i2 = 0;
		tm[2]     = GetTickCount();
		while( i2++ < nt/np )
		{
			while( InterlockedExchange(pLock, 1) != 0 ) SwitchToThread();
			(*plb[2])++;
			InterlockedExchange(pLock, 0);
			GetSystemTime(&st);
		}
		tm[2] = GetTickCount() - tm[2];

		// ----------------------------
		size_t i3 = 0;
		tm[3]     = GetTickCount();
		while( i3++ < nt/np )
		{
			while( InterlockedExchange(pLock, 1) != 0 ) Sleep(0);
			(*plb[3])++;
			InterlockedExchange(pLock, 0);
			GetSystemTime(&st);
		}
		tm[3] = GetTickCount() - tm[3];
	}

#else // TSTSHARED

	msg = _T("Single process test:\n\n");

	if( okay )
	{
		// ----------------------------
		size_t np        =   1;
		LONG   shared[3] = { 0, 0, 0 };
		LONG*  pShared   =  &shared[0];
		pShared[0]       = 0;
		pShared[1]       = 0;

		// ----------------------------
		(*plb[0]) = 0;
		size_t i0 = 0;
		tm[0]     = GetTickCount();
		while( i0++ < nt/np )
		{
			GetSystemTime(&st);
			(*plb[0])++;
		}
		tm[0] = GetTickCount() - tm[0];

		// ----------------------------
		CRITICAL_SECTION           cs;
		InitializeCriticalSection(&cs);

		(*plb[1]) = 0;
		size_t i1 = 0;
		tm[1]     = GetTickCount();
		while( i1++ < nt/np )
		{
			EnterCriticalSection(&cs);
			GetSystemTime(&st);
			(*plb[1])++;
			LeaveCriticalSection(&cs);
		}
		tm[1] = GetTickCount() - tm[1];

		DeleteCriticalSection(&cs);

		// ----------------------------
		LONG* pLock = &pShared[0];
		plb[2]      = &pShared[1];
		plb[3]      = &pShared[2];

		// ----------------------------
		size_t i2 = 0;
		tm[2]     = GetTickCount();
		while( i2++ < nt/np )
		{
			while( InterlockedExchange(pLock, 1) != 0 ) SwitchToThread();
			(*plb[2])++;
			InterlockedExchange(pLock, 0);
			GetSystemTime(&st);
		}
		tm[2] = GetTickCount() - tm[2];

		// ----------------------------
		size_t i3 = 0;
		tm[3]     = GetTickCount();
		while( i3++ < nt/np )
		{
			while( InterlockedExchange(pLock, 1) != 0 ) Sleep(0);
			(*plb[3])++;
			InterlockedExchange(pLock, 0);
			GetSystemTime(&st);
		}
		tm[3] = GetTickCount() - tm[3];
	}

#endif // TSTSHARED

	if( okay )
	{
#ifndef TSTSHARED
		msg += _T("Using Nothing:\t(")   + string::totstr((int)tm[0]) + _T(",") + string::totstr((int)(*plb[0])) + _T(")\n");
		msg += _T("Using CS:\t\t(")      + string::totstr((int)tm[1]) + _T(",") + string::totstr((int)(*plb[1])) + _T(")\n");
#endif
		msg += _T("Using Spinlock1:\t(") + string::totstr((int)tm[2]) + _T(",") + string::totstr((int)(*plb[2])) + _T(")\n");
		msg += _T("Using Spinlock2:\t(") + string::totstr((int)tm[3]) + _T(",") + string::totstr((int)(*plb[3])) + _T(")\n");
	}
	else
		msg = _T("Error.");

	InitCommonControls();
	MessageBox(NULL, msg.c_str(), _T("Test"), MB_OK);

#ifdef TSTSHARED
	UnmapViewOfFile(pShared);
	CloseHandle(hShared);
#endif
}

#endif
*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR cmdLine, int showCmd)
{*/
/*#ifdef TSTERR
	{
//		CheckError(_T("C:\\Program Files\\Riven\\start.rvn"), _T("Path Error"));
//		CheckError(_T("C:\\Program Files\\start.rvn"),        _T("File Error"));
		CheckError(_T("\\\\Computer"), _T("CreateDirectory Test"));
		return 0;
	}
#endif*/
/*#ifdef TSTMAIL
	{
		void TestMailslot()
		return 0;
	}
#endif*/
/*#ifdef TSTSPINLOCK
	{
		TestSpinLock();
		return 0;
	}
#endif*/
/*}
*/

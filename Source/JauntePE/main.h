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
#ifndef _main_h_
#define _main_h_

#include "frameWork.h"
#include "support.h"
#include "config.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define CHILDDIR         _T("\\")
#define JPESHORT         _T("JPE")
#define JPEAPPNM         _T("JauntePE")
#define JPESHPTH          CHILDDIR _T("JPE")
#define JPEWNDPROC        JPEAPPNM _T("WndProc")

#define LVFF_FANCY_DRAW
#define LVFF_FANCY_EDIT   0x10000000
#define LVFF_FANCY_ERROR  0x20000000
#define LVFF_FANCY_BOLD   0x40000000
#define LVFF_FANCY_HEADER 0x80000000
#define LVFF_FANCY_MASK   0xF0000000

#define IDC_MAINTABS     (32763-4)
#define IDC_CONTTREE      32763
#define IDC_CONTLIST      32764
#define IDC_CONTBTNS      32765
#define IDC_TOOLBAR       32766
#define IDC_STATUSBAR     32767

#define CURPACKAGVERS     4
#define CURLAUNCHVERS     1

#define GOBACKLABEL      _T(" ..")

#define LVREG_DEFAULT     0x10000000

#define OVLGOBACK         1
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
#define POPUPPFSNEW       11
#define POPUPREGNEW       12

#define TABPACKAGE        0
#define TABLAUNCHER       1
#define TABCONTENTS       2
#define TABREGISTRY       3

#define PAGECTRLID       _T("PageCtrlID")
#define SCROLLBTNPUSHED  _T("ScrollBtnPushed")

#define TESTADVPAGES // define to have advanced pages only shown when advanced button used

#define JPE_USER_DATA     0x4A504531
#define WM_APP_APPINIT   (WM_APP+1)
#define WM_APP_COMMAND   (WM_APP+2)
#define WM_APP_LVRENAME  (WM_APP+3)

#ifdef  TESTADVPAGES
#define WM_APP_SHOWADV   (WM_APP+4)
#endif
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define SetDlgItemPath PathSetDlgItemPath

#ifndef TreeView_SetExtendedStyle
#define TreeView_SetExtendedStyle(hWnd, flags, flagmask) \
		SendMessage((hWnd), TVM_SETEXTENDEDSTYLE, (WPARAM)flags, (LPARAM)flagmask)
#endif

#ifndef TVM_SETEXTENDEDSTYLE
#define TVM_SETEXTENDEDSTYLE (TV_FIRST+44)
#endif

#ifndef TVS_EX_DOUBLEBUFFER
#define TVS_EX_DOUBLEBUFFER   0x0004
#endif

#ifndef LVS_EX_AUTOAUTOARRANGE
#define LVS_EX_AUTOAUTOARRANGE  0x01000000
#endif

#ifndef LVS_EX_HEADERINALLVIEWS
#define LVS_EX_HEADERINALLVIEWS 0x02000000
#endif*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct props
{
	props()
	{
		textMode = _T("Default");
		htmPath  = _T("");
		config   = _T("");
#ifdef VER060
		oneclick =  true;
		cnttree  =  false;
		cntvirt  =  true;
		useadvs  =  false;
		pfstype  =  2;  // default to large icon view
		regtype  =  0;  // default to details view
		locale   = _T("en-US");
		pkgpath  = _T("");
#endif
	};

	tstring   textMode; // mode for displaying text
	tstring   htmPath;  // app relative path to html viewer app
	tstring   config;   // default jpe launch/runtime config
#ifdef VER060
	bool      oneclick; // one click activation
	bool      cnttree;  // show a tree view when showing a content tab
	bool      cntvirt;  // show "virtual" special folders in package's contents
	bool      useadvs;  // display advanced package settings for use
	uint      pfstype;  // portable file system's view type
	uint      regtype;  // portable registry's view type
	tstring   locale;   // user's selected locale
	tstring   pkgpath;  // last package worked with
	tstrings  recents;  // previously opened packages list
#endif
};

// ----------------------------------------------------------------------------
struct runtime
{
	HMODULE   hModule;
	tstring   appname;
	tstring   apptitl;
	tstring   profIni;
	tstring   profile;
	tstring   dir;
#ifdef VER060
	tstring   wrkpath;   // current package's contents are worked on here
	tstring   wfscurr;   // current package's current portable file system contents navigation parent path
	HKEY      regckey;   // current package's current portable registry contents navigation parent path
	tstring   regcurr;   // current package's current portable registry contents navigation parent path
	bool      pkgchgd;   // current package's edited indicator
	bool      jpechgd;   // current package's edited indicator for JPE dir's contents
	int       pkgtype;   // current package's type (none, basic, sandbox, ...)
	int       pkgdata;   // current package's user data type (none, basic, sandbox, ...)
	int64     pkgsz64;   // current package's file system work storage used bytes
	tstring   pkgpath;   // current package being worked on
	tstring   pkgname;   // current package's folder name
	tstringsi launchs;   // current package's launchers list
	tstringsi deletes;   // launchers marked for deletion
	int       regtype;   // current package's registry usage type (none, ...)
	bool      regredi;   // current package's registry portablization indicator
	tstring   regpath;   // current package's registry data path
	tstrings  regexck;   // current package's registry excludes key list
	tstrings  regexcv;   // current package's registry excludes val list - detokenized
	tstrings  regexcvo;  // current package's registry excludes val list - original
	tstrings  reginck;   // current package's registry includes key list
	tstrings  regincv;   // current package's registry includes val list - detokenized
	tstrings  regincvo;  // current package's registry includes val list - original
	tstrings  regignk;   // current package's registry ignores key list
	tstrings  regignv;   // current package's registry ignores val list - detokenized
	tstrings  regignvo;  // current package's registry ignores val list - original
	tstrings  prsexck;   // current package's portable registry excludes key list
	tstrings  prsexcv;   // current package's portable registry excludes val list - detokenized
	tstrings  prsexcvo;  // current package's portable registry excludes val list - original
	tstrings  prsinck;   // current package's portable registry includes key list
	tstrings  prsincv;   // current package's portable registry includes val list - detokenized
	tstrings  prsincvo;  // current package's portable registry includes val list - original
	bool      wfsredi;   // current package's file system portablization indicator
	tstring   wfspath;   // current package's file system data path
	tstrings  wfsexck;   // current package's file system excludes key list
	tstrings  wfsexcv;   // current package's file system excludes val list - detokenized
	tstrings  wfsexcvo;  // current package's file system excludes val list - original
	tstrings  wfsinck;   // current package's file system includes key list
	tstrings  wfsincv;   // current package's file system includes val list - detokenized
	tstrings  wfsincvo;  // current package's file system includes val list - original
	tstrings  wfsignk;   // current package's file system ignores key list
	tstrings  wfsignv;   // current package's file system ignores val list - detokenized
	tstrings  wfsignvo;  // current package's file system ignores val list - original
	tstrings  wfspclk;   // current package's file system special folders key list
	tstrings  wfspclv;   // current package's file system special folders val list - detokenized
	tstrings  wfspclvo;  // current package's file system special folders val list - original
	bool      prcredi;   // current package's child apps portablization indicator
	tstrings  prcexck;   // current package's child apps excludes key list
	tstrings  prcexcv;   // current package's child apps excludes val list - detokenized
	tstrings  prcexcvo;  // current package's child apps excludes val list - original
	tstrings  prcinck;   // current package's child apps includes key list
	tstrings  prcincv;   // current package's child apps includes val list - detokenized
	tstrings  prcincvo;  // current package's child apps includes val list - original
	bool      appinst;   // true if user in a "select package apps to add from install" loop
	HFONT     hFntApps;  // second font used for the apps list view
	HFONT     hFntCfgs;  // second font used for the settings list view
	uint      cfRegDrop; // registered clipboard format id
	bool      norefresh; // true if app is not to refresh contents listview
#endif
};

#ifdef VER060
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
struct pkgFnts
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
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool    AddApp(HWND hDlg, int ans, LPCTSTR apppath);
bool    AddDocs(HWND hDlg, ctstrings& paths);
bool    AddDocDirs(HWND hDlg, tstrings& paths);
bool    AddFonts(HWND hDlg, ctstrings& paths);
bool    AddLauncher(HWND hDlg, ctstring& path, bool installer, bool packaged, bool nooverride, tstring& jplRetPath);
bool    ClearWork(HWND hDlg, bool save, bool exit, int appDataIsoCmd=0, int appDataIgnCmd=0, int usrDataIsoCmd=0, int usrDataIgnCmd=0);
tstring ContentsDirGet();
tstring ContentsRegGet(HKEY& hKey, tstring& hKeystr);
bool    CopyDroppedFiles(HWND hList, HDROP hDrop);
uint    ErrorMsg(HWND hDlg, ctstring& txt, ctstring& add, uint type=MB_OK | MB_ICONINFORMATION);
bool    ExtractZip(HWND hDlg, ctstring& path);
bool    GetAppInPkg(HWND hDlg, tstring& path);
bool    GetAppInstall(HWND hDlg, tstring& path, bool& iszip);
bool    GetAppOutPkg(HWND hDlg, tstring& path);
bool    GetDirOutPkg(HWND hDlg, tstring& path);
bool    GetDocs(HWND hDlg, tstrings& paths);
bool    GetDocDirs(HWND hDlg, tstrings& paths);
bool    GetFonts(HWND hDlg, tstrings& paths);
bool    GetLauncherCfg(ctstring& lpth, pkgLauncher& settings);
//bool  GetLauncherCfg(ctstring& lpth, int& type, int& vers, tstring& apth);
int64   GetPkgsSize(HWND hDlg, bool show);
bool    IsKeyIncluded(ctstring& path);
bool    IsKeyMerged(ctstring& path);
bool    IsKeyStored(ctstring& path);
bool    IsRuntimeOkay(HWND hDlg=NULL);
void    LoadCfgWFS();
void    MainUpdateLocale(HWND hDlg);
void    NewPkg(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd, bool addapp, LPCTSTR name);
bool    NewWorkSetup(int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd);
bool    OpnPkg(HWND hDlg, ctstring& path);
bool    PkgRegInit(LPCTSTR path=NULL);
void    PkgRegDeInit();
void    RenameLVItem(HWND hDlg, HWND hLV, int item);
void    RunApp(HWND hDlg, HWND hFocus, int item, ctstring& parms);
void    RunApp(HWND hDlg, HWND hFocus, int item, HDROP     hDrop);
bool    SavePkg(HWND hDlg, ctstring& wrkdir, ctstring& pkgdir, bool dellaunchs, bool saveJPE);
bool    SavePkgAs(HWND hDlg, ctstring& wrkdir);
bool    SavePkgPrompted(HWND hDlg, ctstring& wrkdir);
int     SelApp(HWND hDlg, ctstring& path);
void    SelPFS(HWND hDlg, int item);
void    SelReg(HWND hDlg, int item);
void    SetAppsList(HWND hDlg, LPCTSTR path=NULL, LPCTSTR name=NULL);
void    SetCfgsList(HWND hDlg, int tab=-1, bool szonly=false, bool updonly=false, bool updpaths=true);
void    SetCfgsView(HWND hDlg, bool init, bool pfs, uint viewType);
void    SetContentPath(HWND hDlg, ctstring& text, bool updpath);
void    SetContentPaths(HWND hDlg, HWND hTree, HWND hPick, bool pfs);
bool    SetLauncherCfg(HWND hDlg, ctstring& lpth, const pkgLauncher& settings, tstring& jplRetPath);
void    SetListViewStyles(HWND hDlg);
void    SetRegCurr(HKEY hKey, ctstring& path);
void    SetWFSCurr(ctstring& path);
void    SetTitle(HWND hDlg, bool chgd, bool chgdjpe=true);

BOOL    CALLBACK BasicDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
int     CALLBACK PropSheetProc(HWND hDlg, UINT uMsg, LPARAM lParam);
BOOL    CALLBACK WizardDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

extern  CritSect gContents;

#endif // VER060

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern  props    gProps;
extern  runtime  gRuntime;
extern  tstrings gWndTxts;
extern  keyvals  gStrings;
extern  keyvals  gLocales;
extern  keyvals  gHelpers;

#endif

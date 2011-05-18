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

#define IDC_MAINTABS     (32764-4)
#define IDC_CONTLIST      32764
#define IDC_CONTBTNS      32765
#define IDC_TOOLBAR       32766
#define IDC_STATUSBAR     32767

#define SetDlgItemPath    PathSetDlgItemPath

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
	bool      regredi;   // current package's registry redirection indicator
	tstrings  regexck;   // current package's registry excludes key list
	tstrings  regexcv;   // current package's registry excludes val list
	tstrings  reginck;   // current package's registry includes key list
	tstrings  regincv;   // current package's registry includes val list
	tstrings  regignk;   // current package's registry ignores key list
	tstrings  regignv;   // current package's registry ignores val list
	bool      wfsredi;   // current package's file system redirection indicator
	tstrings  wfsexck;   // current package's file system excludes key list
	tstrings  wfsexcv;   // current package's file system excludes val list
	tstrings  wfsinck;   // current package's file system includes key list
	tstrings  wfsincv;   // current package's file system includes val list
	tstrings  wfsignk;   // current package's file system ignores key list
	tstrings  wfsignv;   // current package's file system ignores val list
	tstrings  wfspclk;   // current package's file system special folders key list
	tstrings  wfspclv;   // current package's file system special folders val list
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
bool AddApp(HWND hDlg, int ans, LPCTSTR apppath);
bool AddDocs(HWND hDlg, ctstrings& paths);
bool AddDocDirs(HWND hDlg, tstrings& paths);
bool AddFonts(HWND hDlg, ctstrings& paths);
bool AddLauncher(HWND hDlg, ctstring& path, bool installer, bool packaged, bool nooverride, tstring& jplRetPath);
bool ExtractZip(HWND hDlg, ctstring& path);
bool GetAppInPkg(HWND hDlg, tstring& path);
bool GetAppInstall(HWND hDlg, tstring& path, bool& iszip);
bool GetAppOutPkg(HWND hDlg, tstring& path);
bool GetDirOutPkg(HWND hDlg, tstring& path);
bool GetDocs(HWND hDlg, tstrings& paths);
bool GetDocDirs(HWND hDlg, tstrings& paths);
bool GetFonts(HWND hDlg, tstrings& paths);
void NewPkg(HWND hDlg, bool save, int appDataIsoCmd, int appDataIgnCmd, int usrDataIsoCmd, int usrDataIgnCmd, bool addapp, LPCTSTR name);
void RunApp(HWND hDlg, HWND hFocus, int item, ctstring& parms);
int  SelApp(HWND hDlg, ctstring& path);

#endif // VER060

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern props    gProps;
extern runtime  gRuntime;
extern tstrings gWndTxts;
extern keyvals  gStrings;
extern keyvals  gLocales;
extern keyvals  gHelpers;

#endif

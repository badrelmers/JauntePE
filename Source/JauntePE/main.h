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
#include "config.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define CHILDDIR  _T("\\")
#define JPESHORT  _T("JPE")
#define JPEAPPNM  _T("JauntePE")
#define JPESHPTH   CHILDDIR _T("JPE")
#define JPEWNDPROC JPEAPPNM _T("WndProc")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct props
{
	props()
	{
		textMode = _T("Default");
		htmPath  = _T("");
		config   = _T("");
	};

	tstring  textMode; // mode for displaying text
	tstring  htmPath;  // app relative path to html viewer app
	tstring  config;   // default jpe launch/runtime config
#ifdef VER060
	tstring  locale;   // user's selected locale
	tstring  pkgpath;  // last package worked with
	tstrings recents;  // previously opened packages list
#endif
};

struct runtime
{
	HMODULE  hModule;
	tstring  appname;
	tstring  apptitl;
	tstring  profIni;
	tstring  profile;
	tstring  dir;
#ifdef VER060
	tstring  wrkpath;  // current package's contents are worked on here
	tstring  wfscurr;  // current package's current "contents" navigation parent folder
	bool     pkgchgd;  // current package's edited indicator
	int      pkgtype;  // current package's type (none, basic, sandbox, ...)
	int      pkgdata;  // current package's user data type (none, basic, sandbox, ...)
	int64    pkgsz64;  // current package's file system work storage used bytes
	tstring  pkgpath;  // current package being worked on
	tstring  pkgname;  // current package's folder name
	tstrings launchs;  // current package's launchers list
	tstrings deletes;  // launchers marked for deletion
	bool     appinst;  // true if user in a "select package apps to add from install" loop
#endif
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{

bool    BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, bool create, bool jpepkg, tstring& folder);
tstring Detokenize   (ctstring& str, LPCTSTR app=NULL);
tstring Tokenize     (ctstring& str, LPCTSTR app=NULL);
tstring TokDetokEnize(ctstring& str, LPCTSTR app, bool tokenize);
tstring Tokenize     (ctstring& str, LPCTSTR fnd, LPCTSTR rep);
int     ErrorMsg(HWND hWnd, LPCTSTR app, int     errID,  bool error, UINT type);
int     ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR errMsg, bool error, UINT type);
tstring GetDlgCtlText(HWND hDlg, int ctlID);
void    GetIniSects    (              BYTE* pIni, int nIni, tstrings& keys);
void    GetIniSects    (              BYTE* pIni, int nIni, LPCTSTR   iniPath, tstrings&  sects);
void    GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, keyvals&    kvs);
void    GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, jpeKeyVal* jkvs, int       njkvs);
void    GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, tstrings&  keys, tstrings& vals);
tstring GetIniSectVal  (LPCTSTR sect, LPCTSTR key, BYTE* pIni, int nIni);
void    GetIniSectsVals(              BYTE* pIni, int nIni, iniData&  data);
tstring GetJPESpecialFolder(int folder);
int     GetJPESpecialFolder(ctstring& path);
int     GetJPESpecialFolder(ctstring& path, tstring& subf);
tstring GetJPESpecialFolderPath(ctstring& path);
tstring GetJPESpecialFolderSyst(ctstring& path, bool exact=false);
tstring GetJPESpecialFolderSystSubf(ctstring& path);
int     GetJPESpecialFolderName(ctstring& name);
tstring GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR title, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly, bool jpeOnly);
tstring GetSaveFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR title, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly);
tstring GetWndText(HWND hWnd);
void    SetWndText(HWND hWnd);
bool    IsAppThemed();
bool    IsNTBased();
bool    Is2KPlus();
bool    IsXPPlus();
tstring ConvText(ctstring& txt, ctstring* sis, ctstring* sos, int cnt);
tstring LoadText(LPCTSTR   txt);
tstring LoadText(ctstring& txt);
tstring LoadText(UINT      id);
void    LoadText(HMENU     hMenu);
void    SetCursor (bool wait);
void    SetDlgCtlMode(HWND hDlg, UINT ctlID, bool      enable);
void    SetDlgCtlPath(HWND hDlg, UINT ctlID, ctstring& path);
void    SetDlgCtlPath(HWND hDlg, UINT ctlID, LPCTSTR   path);
void    SetStatusText(HWND hDlg, LPCTSTR   text=NULL);
void    SetStatusText(HWND hDlg, ctstring& text);
bool    CleanDir (LPCTSTR   path, LPCTSTR  match);
bool    CopyDir  (LPCTSTR  _from, LPCTSTR _to);
bool    MoveDir  (LPCTSTR  _from, LPCTSTR _to);
int64   SizeDir  (LPCTSTR   path);
bool    FindFiles(LPCTSTR   dirpath, LPCTSTR filter, tstrings& fndpaths);
bool    FindFiles(LPCTSTR   dirpath, LPCTSTR exts[], int nexts, bool fndsubs, tstrings& fndpaths);
bool    PathsList(ctstring& pathsQuoted, tstrings& paths);
BYTE*   ReadFile (ctstring& path,    DWORD&  size);
tstring QuickDir (bool      predir,  bool    postdir);
bool    RunUPX   (LPCTSTR   exepath, bool    pack);

};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern props    gProps;
extern runtime  gRuntime;
extern tstrings gWndTxts;
extern keyvals  gStrings;
extern keyvals  gLocales;
extern keyvals  gHelpers;

#endif

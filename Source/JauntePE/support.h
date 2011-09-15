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
#ifndef _support_h_
#define _support_h_

#include "frameWork.h"
#include "config.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{

bool     BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, bool create, bool jpepkg, tstring& folder);
void     CreateDirHierarchy(LPCTSTR path);
void     CreateJPEDirHierarchy(int folder);
tstring  Detokenize   (ctstring& str, LPCTSTR app=NULL);
tstring  Tokenize     (ctstring& str, LPCTSTR app=NULL);
tstring  TokDetokEnize(ctstring& str, LPCTSTR app, bool tokenize);
tstring  Tokenize     (ctstring& str, LPCTSTR fnd, LPCTSTR rep);
int      ErrorMsg(HWND hWnd, LPCTSTR app, int     errID,  bool error, UINT type);
int      ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR errMsg, bool error, UINT type);
tstring  GetDlgCtlText(HWND hDlg, int ctlID);
void     GetIniSects    (              BYTE* pIni, int nIni, tstrings& keys);
void     GetIniSects    (              BYTE* pIni, int nIni, LPCTSTR   iniPath, tstrings&  sects);
void     GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, keyvals&    kvs);
void     GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, jpeKeyVal* jkvs, int       njkvs);
void     GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, tstrings&  keys, tstrings& vals, bool all=false);
tstring  GetIniSectVal  (LPCTSTR sect, LPCTSTR key, BYTE* pIni, int nIni);
void     GetIniSectsVals(              BYTE* pIni, int nIni, iniData&  data);
tstring  GetJPERegKeyName(HKEY hKey, bool friendly=true, bool abbrev=false);
tstring  GetJPESpecialFolder(int folder, bool retvirt=true);
int      GetJPESpecialFolder(ctstring& path, bool     exact=false);
int      GetJPESpecialFolder(ctstring& path, tstring& subf);
int      GetJPESpecialFolderName(ctstring& name);
tstring  GetJPESpecialFolderPath(ctstring& path);
tstrings GetJPESpecialFolderSubs(int folder, bool full, array<int>& sfns, tstrings* names, bool abbrev, bool getall, bool virts);
tstring  GetJPESpecialFolderSyst(ctstring& path, bool exact=false, bool abbrev=false, int* spcl=NULL, tstring* subf=NULL);
tstring  GetJPESpecialFolderSystSubf(ctstring& path, tstring* tpath=NULL);
tstring  GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR title, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly, bool jpeOnly);
tstring  GetSaveFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR title, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly);
tstring  GetSpecialFolderPathDetokenize(ctstring& path, bool syspath=true);
tstring  GetSpecialFolderPathTokenize(ctstring& path);
void     GetSpecialFolderPaths(tstrings& paths);
tstring  GetWndText(HWND hWnd);
void     SetWndText(HWND hWnd);
void     SetWndText(HWND hWnd, LPCTSTR text);
bool     IsAppThemed();
bool     IsNTBased();
bool     Is2KPlus();
bool     IsXPPlus();
bool     IsVistaPlus();
tstring  ConvText(ctstring& txt, ctstring* sis, ctstring* sos, int cnt);
tstring  LoadText(LPCTSTR   txt);
tstring  LoadText(ctstring& txt);
tstring  LoadText(UINT      id);
void     LoadText(HMENU     hMenu);
void     SetCursor(bool wait=false, bool hand=false);
void     SetDlgCtlMode(HWND hDlg, UINT ctlID, bool      enable);
void     SetDlgCtlPath(HWND hDlg, UINT ctlID, ctstring& path);
void     SetDlgCtlPath(HWND hDlg, UINT ctlID, LPCTSTR   path);
void     SetStatusText(HWND hDlg, LPCTSTR   text=NULL);
void     SetStatusText(HWND hDlg, ctstring& text);
bool     CleanDir (HWND hDlg, LPCTSTR  path, LPCTSTR  match, bool showWait, bool showUI);
bool     CopyDir  (HWND hDlg, LPCTSTR _from, LPCTSTR _to,    bool showWait, bool showUI);
bool     MoveDir  (HWND hDlg, LPCTSTR _from, LPCTSTR _to,    bool showWait, bool showUI);
int64    SizeDir  (LPCTSTR   path);
bool     FindFiles(LPCTSTR   dirpath, LPCTSTR filter, tstrings& fndpaths, bool dirs=true, bool files=true, bool sorted=false, bool fndsubs=false, bool names=false);
bool     FindFiles(LPCTSTR   dirpath, LPCTSTR exts[], int nexts, bool fndsubs, tstrings& fndpaths);
bool     PathsList(ctstring& pathsQuoted, tstrings& paths);
BYTE*    ReadFile (ctstring& path,    DWORD&  size);
tstring  QuickDir (bool      predir,  bool    postdir);
bool     RunUPX   (LPCTSTR   exepath, bool    pack);

};

#endif

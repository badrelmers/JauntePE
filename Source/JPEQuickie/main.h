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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define CHILDDIR _T("\\")
#define JPESHORT _T("JPE")
#define JPEAPPNM _T("Quickie")
#define JPECONFG _T("Configs")
#define JPERTDEF _T("..\\Runtime\\jauntePE")
#define JPEDLLNM _T("jauntePE.dll")
#define JPESHPTH CHILDDIR JPESHORT
#define JPESHDIR JPESHPTH CHILDDIR
#define QUICKDNM JPEAPPNM
#define QUICKPTH CHILDDIR QUICKDNM
#define QUICKDIR QUICKPTH CHILDDIR
#define QWIKSDNM JPEAPPNM _T("s")
#define QWIKSPTH CHILDDIR QWIKSDNM
#define QWIKSDIR QWIKSPTH CHILDDIR
#define CONFGPTH CHILDDIR JPECONFG
#define CONFGDIR CONFGPTH CHILDDIR

#define WM_SWITCHTO   WM_APP
#define WM_QUICKSEL   WM_APP+1
#define WM_CHANGETAB  WM_APP+2

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef stdmap<tstring, tstring>             keyvals;
typedef stdmap<tstring, tstring>::iterator   keyvalIt;
typedef stdmap<tstring, tstring>::value_type keyvalVT;

struct lockStrs
{
	bool     done;
	tstrings list;

	lockStrs() { done = false; }

	void WaitDone()
	{
		while( true )
		{
			if( done ) break;
			Sleep(250);
		}
	}
};

struct sectVal
{
	tstring key;
	tstring val;

	bool operator ==(const sectVal& p) const
	{
		return _tcsicmp(key.c_str(), p.key.c_str()) == 0;
	}
};

typedef array<sectVal>                  sectVals;
typedef array<sectVal>::iterator        sectValIt;
typedef array<sectVal>::const_iterator csectValIt;

struct sectData
{
	tstring  sect;
	sectVals data;

	bool operator ==(const sectData& p) const
	{
		return _tcsicmp(sect.c_str(), p.sect.c_str()) == 0;
	}
};

typedef array<sectData>                  iniData;
typedef array<sectData>::iterator        iniDataIt;
typedef array<sectData>::const_iterator ciniDataIt;

typedef array<iniData>                   iniFiles;
typedef array<iniData>::iterator         iniFileIt;
typedef array<iniData>::const_iterator  ciniFileIt;

enum jkvType
{
	jkvBool = 0,
	jkvByte,
	jkvColor,
	jkvDword,
	jkvInt64,
	jkvTStr,
};

struct jpeKeyVal
{
	jkvType typ;
	LPCTSTR str;
	void*   val;
};

struct props
{
	props()
	{
		noPrompts  = false;
		delInsts   = true;
		upxApps    = false;
		optStartup = false;
		storeCfg   = false;
		bestFit    = false;
		excTemp    = true;
		reuseApp   = false;
		useDefault = false;
		config     = _T("_Normal2");
		lastApp    = _T("");
		lastQwk    = _T("");
		textMode   = _T("Default");
		htmPath    = _T("");
		dllPath    = _T(".") CHILDDIR;
		upxPath    = _T("");
		upxDllPack = _T("");
		upxExePack = _T("");
		upxUnpack  = _T("");
		identMode  = _T("3");
		useIcon    = _T("");
		modFrame   = _T("");
		flashDisco = _T("");
		iconDisco  = _T("");
		innerColor = _T("");
		outerColor = _T("");
		regTokens  = _T("0");
	};

	bool operator !=(const props& p) const
	{
		return  noPrompts  != p.noPrompts  ||
				delInsts   != p.delInsts   ||
				upxApps    != p.upxApps    ||
				optStartup != p.optStartup ||
				storeCfg   != p.storeCfg   ||
				bestFit    != p.bestFit    ||
				excTemp    != p.excTemp    ||
				reuseApp   != p.reuseApp   ||
				useDefault != p.useDefault ||
				config     != p.config     ||
				lastApp    != p.lastApp    ||
				lastQwk    != p.lastQwk;
	};

	bool    noPrompts;  // ?
	bool    delInsts;   // ?
	bool    upxApps;    // ?
	bool    optStartup; // ?
	bool    storeCfg;   // ?
	bool    bestFit;    // ?
	bool    excTemp;    // ?
	bool    reuseApp;   // ?
	bool    useDefault; // ?
	tstring config;     // ?
	tstring lastApp;    // ?
	tstring lastQwk;    // ?

	tstring textMode;   // ?
	tstring htmPath;    // app relative path to html viewer app
	tstring dllPath;    // app relative path to jauntePE dll directory
	tstring upxPath;    // app relative path to UPX directory
	tstring upxDllPack; // ?
	tstring upxExePack; // ?
	tstring upxUnpack;  // ?
	tstring identMode;  // ?
	tstring useIcon;    // ?
	tstring modFrame;   // ?
	tstring flashDisco; // ?
	tstring iconDisco;  // ?
	tstring innerColor; // ?
	tstring outerColor; // ?
	tstring regTokens;  // ?
};

struct runtime
{
	tstring appname;
	tstring apptitl;
	tstring profIni;
	tstring profile;
	tstring dir;
//	tstring jpeconf;
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct run
{
	DWORD    job;
	DWORD    pid;
	BYTE     stat;
	DWORD    load;
	DWORD    init;
	DWORD    start;
	DWORD    stop;
	DWORD    idle;
	tstring  apppth;
	tstring  dscini;
	tstring  logini;
	tstrings idlehks;
	tstrings usedhks;
};

typedef array<run>                  job;
typedef array<run>::iterator        runIt;
typedef array<run>::const_iterator crunIt;

struct capture
{
	BYTE    type;   // 0=registry, 1=file system, 2=create process
	BYTE    action; // 0=create,   1=access,      2=modify, 3=delete
	bool    redir;  // true if was subsequently redirected
	tstring path;   // the object's path as passed (could be relative, wildcard, ...)
	tstring full;   // the full path of object's path as passed (filesystem only)
	tstring func;   // the api function called
	tstring call;   // the module that called the api function

	BYTE    valtyp; // value type (registry only)
	tstring valnam; // value name, if any - empty if key    (registry only)
	tstring valbef; // value before modify was made, if any (registry only)
	tstring valaft; // value after  modify was made, if any (registry only)

	int     folder;  // special folder # matched to, otherwise -1
	bool    include; // true  if user wants to explicitly include it
	                 // false if user wants to explicitly exclude it

	capture operator =(const capture& p) const
	{
		capture c;
		c.type    = p.type;
		c.action  = p.action;
		c.redir   = p.redir;
		c.path    = p.path;
		c.full    = p.full;
		c.func    = p.func;
		c.call    = p.call;
		c.valtyp  = p.valtyp;
		c.valnam  = p.valnam;
		c.valbef  = p.valbef;
		c.valaft  = p.valaft;
		c.folder  = p.folder;
		c.include = p.include;
		return  c;
	}

	bool operator ==(const capture& p) const
	{
		return  type   == p.type   &&
				action == p.action &&
			   (_tcsicmp(call.c_str(),   p.call.c_str())   == 0) &&
			   (_tcsicmp(func.c_str(),   p.func.c_str())   == 0) &&
			   (_tcsicmp(path.c_str(),   p.path.c_str())   == 0) &&
			   (_tcsicmp(valnam.c_str(), p.valnam.c_str()) == 0);
	}

	bool operator <(const capture& p) const
	{
		if( type   < p.type )   return true;
		if( type   > p.type )   return false;
		if( action < p.action ) return true;
		if( action > p.action ) return false;
		int ret;
		if( ret = _tcsicmp(call.c_str(),   p.call.c_str()) )   return ret < 0;
		if( ret = _tcsicmp(func.c_str(),   p.func.c_str()) )   return ret < 0;
		if( ret = _tcsicmp(path.c_str(),   p.path.c_str()) )   return ret < 0;
		if( ret = _tcsicmp(valnam.c_str(), p.valnam.c_str()) ) return ret < 0;
		return false;
	}

	void reset()
	{
		path    = full   = func   = call = _T("");
		type    = 0;
		action  = 1;
		redir   = false;
		valtyp  = 0;
		valnam  = valbef = valaft = _T("");
		folder  = -1;
		include = false;
	}
};

typedef array<capture>                  captures;
typedef array<capture>::iterator        captureIt;
typedef array<capture>::const_iterator ccaptureIt;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{

bool    BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, LPTSTR folder);
tstring Detokenize(tstring& str, LPCTSTR app=NULL);
tstring Tokenize  (tstring& str, LPCTSTR app=NULL, bool tokenize=true);
tstring Tokenize  (tstring& str, LPCTSTR fnd, LPCTSTR rep);
int     ErrorMsg(HWND hWnd, LPCTSTR app, int     errID,  bool  error=false, UINT type=0);
int     ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR errMsg, bool  error=false, UINT type=0);
int     ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR errMsg, DWORD error, UINT type=0);
tstring GetDlgCtlText(HWND hDlg, int ctlID);
void    GetIniSects    (              BYTE* pIni, int nIni, tstrings& keys);
void    GetIniSects    (              BYTE* pIni, int nIni, LPCTSTR   iniPath, tstrings&  sects);
void    GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, keyvals&    kvs);
void    GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, jpeKeyVal* jkvs, int       njkvs);
void    GetIniSectVals (LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR   iniPath, tstrings&  keys, tstrings& vals);
void    GetIniSectsVals(              BYTE* pIni, int nIni, iniData&  data);
tstring GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR titleID, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly);
tstring GetWindowText(HWND hWnd);
void    SetWindowText(HWND hWnd);
void    UpdateWindowText(HWND hWnd, LPCTSTR text);
bool    IsNTBased();
bool    Is2KPlus ();
bool    IsXPPlus ();
tstring LoadText(UINT id);
tstring LoadText(LPCTSTR txt);
void    SetCursor(bool wait);
void    SetDlgCtlMode(HWND hDlg, UINT ctlID, bool      enable);
void    SetDlgCtlPath(HWND hDlg, UINT ctlID, ctstring& path);
void    SetDlgCtlPath(HWND hDlg, UINT ctlID, LPCTSTR   path);

bool    CleanDir  (LPCTSTR   path, LPCTSTR match=_T("*.*"));
bool    CopyDir   (LPCTSTR   from, LPCTSTR to);
bool    MoveDir   (LPCTSTR   from, LPCTSTR to);
int64   SizeDir   (LPCTSTR   path);
bool    FindFiles (LPCTSTR   dirpath, LPCTSTR filter,  tstrings& fndpaths);
bool    FindFiles (LPCTSTR   dirpath, LPCTSTR exts[],  int  nexts, bool fndsubs, tstrings& fndpaths);
bool    JobResults(ctstring& qwikdir, LPCTSTR appname, job& runs, bool getExtra);
tstring PathToJPE (ctstring& path,    ctstring& jpe);
tstring QuickDir  (bool      predir=false, bool postdir=false);
BYTE*   ReadFile  (ctstring& path,    DWORD& size);
bool    RunUPX    (LPCTSTR   exepath, bool pack);

};

void    LoadProps(props& _props, bool all, bool globalOnly);
tstring ListView_GetSubItem(HWND hList, LPARAM lParam, int subItem);
BOOL    CALLBACK ChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern props    gProps;
extern runtime  gRuntime;
extern tstrings gWndTxts;
extern keyvals  gStrings;
extern keyvals  gLocales;
extern keyvals  gHelpers;
extern keyvals  gIsInsts;
extern tstrings gAppDirs;
extern tstrings gPkgDirs;
extern lockStrs gInstDirs;

#endif

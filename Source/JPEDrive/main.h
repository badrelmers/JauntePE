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
typedef stdmap<tstring, tstring>             keyvals;
typedef stdmap<tstring, tstring>::iterator   keyvalIt;
typedef stdmap<tstring, tstring>::value_type keyvalVT;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define CHILDDIR _T("\\")
#define JPESHORT _T("JPE")
#define JPEAPPNM _T("Drive")
#define JPECONFG _T("Configs")
#define JPEDLLNM _T("jauntePE.dll")
#define QUICKPTH CHILDDIR JPEAPPNM
#define QUICKDIR QUICKPTH CHILDDIR
#define QKJPEPTH QUICKDIR JPESHORT
#define QKJPEDIR QKJPEPTH CHILDDIR
#define CONFGPTH CHILDDIR JPECONFG
#define CONFGDIR CONFGPTH CHILDDIR

struct sectVal
{
	tstring key;
	tstring val;

	bool operator ==(const sectVal& p)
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

	bool operator ==(const sectData& p)
	{
		return _tcsicmp(sect.c_str(), p.sect.c_str()) == 0;
	}
};

typedef array<sectData>                  iniData;
typedef array<sectData>::iterator        iniDataIt;
typedef array<sectData>::const_iterator ciniDataIt;

enum jkvType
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

struct props
{
	props()
	{
		textMode = _T("Default");
		htmPath  = _T("");
	}

	tstring textMode; // ?
	tstring htmPath;  // path to html viewer app
};

struct runtime
{
	tstring appname;
	tstring apptitl;
	tstring profIni;
	tstring profile;
	tstring dir;
	tstring jpeconf;
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring ListView_GetSubItem(HWND hList, LPARAM lParam, int subItem);

BOOL CALLBACK ChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{

bool    BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, LPTSTR folder);
tstring Detokenize(tstring& str, LPCTSTR app=NULL);
tstring Tokenize  (tstring& str, LPCTSTR app=NULL, bool tokenize=true);
tstring Tokenize  (tstring& str, LPCTSTR fnd, LPCTSTR rep);
int     ErrorMsg(HWND hWnd, LPCTSTR app, int     errID,  bool error, UINT type);
int     ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR errMsg, bool error, UINT type);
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
bool    IsNTBased();
bool    Is2KPlus ();
bool    IsXPPlus ();
tstring LoadText(UINT id);
tstring LoadText(LPCTSTR txt);
void    SetDlgCtlMode(HWND hDlg, UINT ctlID, bool      enable);
void    SetDlgCtlPath(HWND hDlg, UINT ctlID, ctstring& path);
void    SetDlgCtlPath(HWND hDlg, UINT ctlID, LPCTSTR   path);

bool    CleanDir (LPCTSTR   path,    LPCTSTR match=_T("*.*"));
bool    CopyDir  (LPCTSTR   from,    LPCTSTR to);
bool    MoveDir  (LPCTSTR   from,    LPCTSTR to);
int64   SizeDir  (LPCTSTR   path);
bool    FindFiles(LPCTSTR   dirpath, LPCTSTR exts[], int nexts, bool fndsubs, tstrings& fndpaths);
BYTE*   ReadFile (ctstring& path,    DWORD&  size);
bool    RunUPX   (LPCTSTR   exepath, bool    pack);

};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace pwd
{
bool GetPassword(astring* pwd, castring& vol, char drv);
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern props    gProps;
extern runtime  gRuntime;
extern tstrings gWndTxts;
extern tstrings gSects;
extern keyvals  gTxtMods;
extern keyvals  gStrings;
extern keyvals  gLocales;
extern keyvals  gHelpers;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "fakeDir.h"

typedef std::list<WIN32_FIND_DATAW>                  dirEntries;
typedef std::list<WIN32_FIND_DATAW>::iterator        dirEntryIt;
typedef std::list<WIN32_FIND_DATAW>::const_iterator cdirEntryIt;

class fakeDirEx : public fakeDir
{
public:
	fakeDirEx() { _cryp = 0; _virt = false; }

	void Init(int cryp, LPBYTE pwrd, int pwrdlen, bool virt)
	{
		_cryp    = cryp;
		_pwrdlen = min(pwrdlen, sizeof(_pwrd));
		_virt    = virt;

		if( _pwrdlen )
			memcpy(_pwrd, pwrd, _pwrdlen);
	}

	bool InitFromDir (                 cwstring&  dir, cwstring& wild, cwstring& sub=L"");
	bool InitFromFake(cwstring& pfake, cwstring&  dir, cwstring& wild, cwstring& sub=L"");
	bool MakeFake    (cwstring& pfake, cwstring& pdir) const;

	wstring Dir() const { return _dir; }
	bool    IsVirtual() const { return _virt; }

	const WIN32_FIND_DATAW& Root() const { return _root; }
	const dirEntries& Entries() const { return _entries; }
	dirEntries& Entries() { return _entries; }

private:
	bool MakeFDir(cwstring& pfake, cwstring& pdir) const;
	bool MakeVirt(cwstring& pfake, cwstring& pdir) const;

	bool             _virt;
	int              _cryp;
	int              _pwrdlen;
	BYTE             _pwrd[256];
	wstring          _dir;
	WIN32_FIND_DATAW _root;    // real fs info for real dir used to init the entries list
	dirEntries       _entries; // list of directory infos, either from real fs or fake dir file
};

// ----------------------------------------------------------------------------
bool MakeFake(HWND hDlg, cwstring& pfake, fakeDirEx& fdir, cwstring& pdir, cwstring& wild);
bool ChekDir (HWND hDlg,                  fakeDirEx& fdir, cwstring& pdir, cwstring& wild, cwstring& sub=L"");
bool ChekFake(HWND hDlg, cwstring& pfake, fakeDirEx& fdir, cwstring& pdir, cwstring& wild);
void ShowFake(HWND hDlg, cwstring& title, fakeDirEx& fdir);

#endif

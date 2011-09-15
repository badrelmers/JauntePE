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
#include "eresource.h"
#include "resource.h"
#include "pipeData.h"
#include "version.h"

#include <commdlg.h>
#include <shlwapi.h>
#include <shlobj.h>
#include <stdio.h>
#include <uxtheme.h>

namespace dialog
{
void BtnCheck(HWND hDlg, UINT ctlID, bool* check);
void BtnCheck(HWND hDlg, UINT ctlID, BYTE* check);
bool BtnCheck(HWND hDlg, UINT ctlID);
void SetIcon (HWND hDlg, UINT icoID);
void SetTabVS(HWND hDlg);
};

namespace help
{
BOOL GetHelp(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

namespace md5
{
tstring CalcMD5(ctstring& fname, bool check);
};

#pragma  comment(lib, "comctl32")
#pragma  comment(lib, "comdlg32")
#pragma  comment(lib, "version")
#pragma  comment(lib, "shell32")
#pragma  comment(lib, "shlwapi")
#pragma  comment(lib, "uxtheme")

#pragma  comment(lib, "delayimp")
#pragma  comment(linker, "/DELAYLOAD:uxtheme.dll")

#define  uchar        unsigned char
#define  wchar        wchar_t
#define  ulong        unsigned long
typedef  array<uchar> bytes;

typedef  stdmap<tstring, tstring>             keyvals;
typedef  stdmap<tstring, tstring>::iterator   keyvalIt;
typedef  stdmap<tstring, tstring>::value_type keyvalVT;

#define  MAINRES1 116 // must be the same as was used to build the standalone exe
#define  MAINRES3 113 // must be the same as was used to build the standalone exe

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

struct props
{
	props()
	{
		storeExe     = 2;
		storeIni     = 2;
		storeReg     = 2;
		useAppIco    = true;
		warnNoRel    = true;
		makeBackup   = true;
		packExe      = true;
		renameExe    = false;
		textMode     = _T("Default");
		htmPath      = _T("");
		dllPath      = _T(".");
		upxPath      = _T("");
		jpeDLLLaunch = _T(".");
	};

	bool operator !=(const props& p)
	{
		return storeExe     != p.storeExe    ||
			   storeIni     != p.storeIni    ||
			   storeReg     != p.storeReg    ||
			   useAppIco    != p.useAppIco   ||
			   warnNoRel    != p.warnNoRel   ||
			   makeBackup   != p.makeBackup  ||
			   packExe      != p.packExe     ||
			   renameExe    != p.renameExe   ||
			   textMode     != p.textMode    ||
			   htmPath      != p.htmPath     ||
			   dllPath      != p.dllPath     ||
			   upxPath      != p.upxPath     ||
			   jpeDLLLaunch != p.jpeDLLLaunch;
	};

	BYTE    storeExe;
	BYTE    storeIni;
	BYTE    storeReg;
	bool    useAppIco;
	bool    warnNoRel;
	bool    makeBackup;
	bool    packExe;
	bool    renameExe;
	tstring textMode;
	tstring htmPath;      // JPEBuilder relative path to html viewer app
	tstring dllPath;      // JPEBuilder relative path to jauntePE.dll directory
	tstring upxPath;      // JPEBuilder relative path to upx app executable
	tstring jpeDLLLaunch; // launcher relative path to jauntePE.dll directory
};

struct portData
{
	portData()
	{
		pPipeData = NULL;
		pExeData  = NULL;
		pIniData  = NULL;
		pRegData  = NULL;

		reset();
	}

	portData(portData& p)
	{
		*this = p;
	}

	~portData()
	{
		reset();
	}

	portData& operator =(portData& p)
	{
		_tcscpy(blddrv, p.blddrv);
		_tcscpy(blddir, p.blddir);
		_tcscpy(bldfnm, p.bldfnm);
		_tcscpy(bldext, p.bldext);
		_tcscpy(appdrv, p.appdrv);
		_tcscpy(appdir, p.appdir);
		_tcscpy(appfnm, p.appfnm);
		_tcscpy(appext, p.appext);

		bldpth    = p.bldpth;
		bldexe    = p.bldexe;
		newpth    = p.newpth;
		apppth    = p.apppth;
		appexe    = p.appexe;
		hasExeDat = p.hasExeDat;
		hasIniDat = p.hasIniDat;
		hasRegDat = p.hasRegDat;
		pipeVers  = p.pipeVers;
		exeSize   = p.exeSize;
		iniSize   = p.iniSize;
		regSize   = p.regSize;
		pPipeData = p.pPipeData;
		pExeData  = p.pExeData;
		pIniData  = p.pIniData;
		pRegData  = p.pRegData;
		launchIni = p.launchIni;
		runtimJPE = p.runtimJPE;
		runtimIni = p.runtimIni;
		runtimReg = p.runtimReg;
		runtimWFS = p.runtimWFS;
		runtimExe = p.runtimExe;

		p.pPipeData = NULL;
		p.pExeData  = NULL;
		p.pIniData  = NULL;
		p.pRegData  = NULL;

		return *this;
	}

	void reset()
	{
		if( pPipeData )
			delete pPipeData;
		if( pExeData )
			delete pExeData;
		if( pIniData )
			delete pIniData;
		if( pRegData )
			delete pRegData;

		bldpth    = _T("");
		bldexe    = _T("");
		newpth    = _T("");
		blddrv[0] = _T('\0');
		blddir[0] = _T('\0');
		bldfnm[0] = _T('\0');
		bldext[0] = _T('\0');
		apppth    = _T("");
		appexe    = _T("");
		appdrv[0] = _T('\0');
		appdir[0] = _T('\0');
		appfnm[0] = _T('\0');
		appext[0] = _T('\0');
		hasExeDat = false;
		hasIniDat = false;
		hasRegDat = false;
		pipeVers  = 3;
		exeSize   = 0;
		iniSize   = 0;
		regSize   = 0;
		pPipeData = NULL;
		pExeData  = NULL;
		pIniData  = NULL;
		pRegData  = NULL;
		launchIni = _T("");
		runtimJPE = _T("");
		runtimIni = _T("");
		runtimReg = _T("");
		runtimWFS = _T("");
		runtimExe = _T("");
	}

	tstring   bldpth;
	tstring   bldexe;
	tstring   newpth;
	tchar     blddrv[_MAX_DRIVE];
	tchar     blddir[_MAX_DIR];
	tchar     bldfnm[_MAX_FNAME];
	tchar     bldext[_MAX_EXT];
	tstring   apppth;
	tstring   appexe;
	tchar     appdrv[_MAX_DRIVE];
	tchar     appdir[_MAX_DIR];
	tchar     appfnm[_MAX_FNAME];
	tchar     appext[_MAX_EXT];
	bool      hasExeDat;
	bool      hasIniDat;
	bool      hasRegDat;
	int       pipeVers;
	int       exeSize;
	int       iniSize;
	int       regSize;
	pipeData* pPipeData;
	BYTE*     pExeData;
	BYTE*     pIniData;
	BYTE*     pRegData;
	tstring   launchIni;
	tstring   runtimJPE;
	tstring   runtimIni;
	tstring   runtimReg;
	tstring   runtimWFS;
	tstring   runtimExe;
};

struct runtime
{
	tstring  appname;
	tstring  profIni;
	tstring  profile;
	tstring  dir;
	portData portnfo;
	pipeData pipenfo;
	HWND     hLLV;
	int      llvCat;
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL     CALLBACK MainDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK PortDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK BSetDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK LSetDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK HelpDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK ChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK CNfoDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK SHlpDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL     CALLBACK LSt1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
//BOOL     CALLBACK LSt2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK LSt3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL     CALLBACK LSt4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

void     LoadProps(props& _props);
void     StorProps(props& _props);

void     CheckPortable(HWND hDlg, int ptype, LPCTSTR newpth, tstring& jplpth, tstring& apppth, tstring& jpldir, portData& portnfo, pipeData& pipenfo);
int      CheckPortable(ctstring& path, portData* pBuild, pipeData* pRunData);
void     BuildPortable(HWND hPar, LPCTSTR msgttl, portData& portnfo, pipeData& npd);

bool     RunUPX(LPCTSTR exepth, bool pack);
void     SetTextModeText(ctstring& textMode, bool apply);
void     ShowLaunchProps(HWND hList, int cat, const portData& portnfo, const pipeData& pipenfo);

bool     BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, LPTSTR folder);
tstring  Detokenize(tstring& str, LPCTSTR app=NULL);
tstring  Tokenize  (tstring& str, LPCTSTR app=NULL, bool tokenize=true);
int      ErrorMsg(HWND hWnd, LPCTSTR app, int      errID);
int      ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR  errMsg);
tstring  GetDlgCtlText(HWND hDlg, int ctlID);
void     GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, keyvals&    kvs);
void     GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, jpeKeyVal* jkvs, int       njkvs);
void     GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings&  keys, tstrings& vals);
tstring  GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR titleID, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly);
tstring  GetWindowText(HWND hWnd);
bool     IsNTBased();
bool     Is2KPlus ();
bool     IsXPPlus ();
tstring  LoadText(UINT id);
tstring  LoadText(LPCTSTR txt);
tstring  PathAbsToRelDir (ctstring& iniFile, ctstring& absDir);
tstring  PathAbsToRelFile(ctstring& absFile, ctstring& relFile);
tstring  PathRelPathToAbs(ctstring& absDir,  ctstring& relPath);
bool     PathExists(LPCTSTR path);
bool     PathIsApp (LPCTSTR path);
bool     PathIsDir (LPCTSTR path);
void     SetDlgCtlMode(HWND hDlg, UINT ctlID, bool enable);
wstring  CharToWChar(LPCSTR  astr);
astring  WCharToChar(LPCWSTR wstr);

#ifdef  _UNICODE
#define  CHARTOTCHAR(t) CharToWChar(t).c_str()
#else
#define  CHARTOTCHAR(t) t
#endif

props    gProps;
runtime  gRuntime;
tstrings gWndTxts;
keyvals  gStrings;
keyvals  gLocales;
keyvals  gHelpers;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void _tsplit(LPCTSTR path, LPTSTR drv, LPTSTR dir, LPTSTR fnm, LPTSTR ext)
{
	_tsplitpath(path, drv, dir, fnm, ext);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR  cmdLine, int showCmd)
#elif _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR  cmdLine, int showCmd)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR cmdLine, int showCmd)
#endif
{
	InitCommonControls(); // gotta have this now for XP

	tchar modpth[MAX_PATH], moddrv[_MAX_DRIVE], moddir[_MAX_DIR], modfnm[_MAX_FNAME], modext[_MAX_EXT], modexe[MAX_PATH];
	GetModuleFileName(NULL, modpth, SIZEOF(modpth));

	_tsplit(modpth, moddrv, moddir, modfnm, modext);
	_tcscpy(modexe, modfnm);
	_tcscat(modexe, modext);

	gRuntime.appname = _T("JPE Builder");
	gRuntime.profIni = _T("JauntePE.ini");

	{
		// NOTE: ANY WAY TO GET THE REST OF THE TITLE & THE CLASS W/O HARDCODING?
		tstring title = gRuntime.appname + _T(" v Alpha 0.3.0");
		HWND    hMine = FindWindow(_T("#32770"), title.c_str());

		if( hMine )
		{
			ShowWindow(hMine, SW_RESTORE);
			SetForegroundWindow(hMine);
			return 0;
		}
	}

#ifdef _DEBUG
	tchar   cdir[MAX_PATH];
	GetCurrentDirectory(SIZEOF(cdir), cdir);
	_tcscat(cdir, _T("\\"));
	_tsplit(cdir, moddrv, moddir, NULL, NULL);
#endif

	moddir[_tcslen(moddir)-1] = _T('\0');
	gRuntime.dir     = tstring(moddrv) + moddir;
	gRuntime.profile = gRuntime.dir    + _T("\\") + gRuntime.profIni;

	SetCurrentDirectory(gRuntime.dir.c_str());

	LoadProps(gProps);

	if( IsNTBased() )
	{
		HMODULE hMod = GetModuleHandle(NULL);
//		HWND    hOwn = FindWindow(NULL, _T("JauntePE v Alpha 0.3.0"));
		HWND    hOwn = NULL;

		if( hOwn )
		{
			MSG  msg;
			HWND hDlg = CreateDialogParam(hMod, MAKEINTRESOURCE(IDD_MAIN), hOwn, MainDlgProc, NULL);

			if( hDlg )
			{
				PostMessage(hOwn, WM_APP, TRUE, (LPARAM)hDlg);

				while( GetMessage(&msg, NULL, 0, 0) )
				{
					if( IsWindow(hDlg) && IsDialogMessage(hDlg, &msg) )
						;
					else
					{
						TranslateMessage(&msg);
						DispatchMessage (&msg);
					}
				}

				if( IsWindow(hOwn) )
					PostMessage(hOwn, WM_APP, FALSE, (LPARAM)hDlg);
			}
		}
		else
			DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_MAIN), NULL, MainDlgProc, NULL);

		StorProps(gProps);
	}
	else
		MessageBox(NULL, LoadText(IDS_NO9X).c_str(), modfnm,
				   MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadProps(props& _props)
{
	if( PathExists(gRuntime.profile.c_str()) )
	{
		props loaded = _props;

		jpeKeyVal jkvgs[] =
		{
			jkvTStr, _T("TextMode"),     &loaded.textMode,
			jkvTStr, _T("HTMLPath"),     &loaded.htmPath,
			jkvTStr, _T("JPEDLLPath"),   &loaded.dllPath,
			jkvTStr, _T("UPXPath"),      &loaded.upxPath
		};

		jpeKeyVal jkvbs[] =
		{
			jkvByte, _T("StoreExe"),     &loaded.storeExe,
			jkvByte, _T("StoreIni"),     &loaded.storeIni,
			jkvByte, _T("StoreReg"),     &loaded.storeReg,
			jkvBool, _T("UseAppIcon"),   &loaded.useAppIco,
			jkvBool, _T("WarnNoRel"),    &loaded.warnNoRel,
			jkvBool, _T("MakeBackup"),   &loaded.makeBackup,
			jkvBool, _T("PackExe"),      &loaded.packExe,
			jkvBool, _T("RenameExe"),    &loaded.renameExe,
			jkvTStr, _T("JPEDLLLaunch"), &loaded.jpeDLLLaunch
		};

		LPCTSTR profile = gRuntime.profile.c_str();
		GetIniSectVals(_T("GeneralSettings"), NULL, 0, profile, jkvgs, SIZEOF(jkvgs));
		GetIniSectVals(_T("BuilderSettings"), NULL, 0, profile, jkvbs, SIZEOF(jkvbs));

		Detokenize(loaded.htmPath, profile);
		Detokenize(loaded.dllPath, profile);
		Detokenize(loaded.upxPath, profile);
//		Detokenize(loaded.jpeDLLLaunch, profile);

		loaded.htmPath = PathRelPathToAbs(gRuntime.dir, loaded.htmPath);
		loaded.dllPath = PathRelPathToAbs(gRuntime.dir, loaded.dllPath);
		loaded.upxPath = PathRelPathToAbs(gRuntime.dir, loaded.upxPath);
//		loaded.jpeDLLLaunch = path::RelPathToAbs(gRuntime.dir, loaded.jpeDLLLaunch);

		SetTextModeText(loaded.textMode, false);

		_props = loaded;
	}
}

// ----------------------------------------------------------------------------
void StorProps(props& _props)
{
//	if( PathExists(gRuntime.profile.c_str()) )
	{
		props     loaded;
		LoadProps(loaded);

		if( loaded != _props )
		{
			tstring string;
			tstring eqs = _T("="),  yes = _T("1"), no = _T("0"), mbe = _T("2");
			tchar   eol = _T('\n'), eos = _T('\0');

			string += _T("StoreExe")     + eqs + (_props.storeExe     ? (_props.storeExe == 2 ? mbe : yes) : no) + eol;
			string += _T("StoreIni")     + eqs + (_props.storeIni     ? (_props.storeIni == 2 ? mbe : yes) : no) + eol;
			string += _T("StoreReg")     + eqs + (_props.storeReg     ? (_props.storeReg == 2 ? mbe : yes) : no) + eol;
			string += _T("UseAppIcon")   + eqs + (_props.useAppIco    ? yes : no) + eol;
			string += _T("WarnNoRel")    + eqs + (_props.warnNoRel    ? yes : no) + eol;
			string += _T("MakeBackup")   + eqs + (_props.makeBackup   ? yes : no) + eol;
			string += _T("PackExe")      + eqs + (_props.packExe      ? yes : no) + eol;
			string += _T("RenameExe")    + eqs + (_props.renameExe    ? yes : no) + eol;
//			string += _T("TextMode")     + eqs +  _props.textMode     + eol;
//			string += _T("HTMLPath")     + eqs +  _props.htmPath      + eol;
//			string += _T("UPXPath")      + eqs +  _props.upxPath      + eol;
//			string += _T("JPEDLLBuild")  + eqs +  _props.jpeDLLBuild  + eol;
			string += _T("JPEDLLLaunch") + eqs +  _props.jpeDLLLaunch + eol;
			string += eol;

			int     len = string.size();
			tchar*  kvs = new tchar[len+1];
			_tcscpy(kvs,  string.c_str());
			LPTSTR  chr = kvs - 1;

			while( chr = _tcschr(++chr, eol) )
				*chr = eos;

			WritePrivateProfileSection(_T("BuilderSettings"), kvs, gRuntime.profile.c_str());

			delete [] kvs;
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ListView_Append(HWND hList, LVITEM& lvi, LPCTSTR name, LPCTSTR desc=NULL, int icon=0)
{
	lvi.iSubItem = 0;
	lvi.iImage   = icon;
	lvi.pszText  = (LPTSTR)name;
	lvi.iItem    = ListView_InsertItem(hList, &lvi);

	if( desc )
	{
	lvi.iSubItem = 1;
	lvi.pszText  = (LPTSTR)desc;
	ListView_SetItem(hList, &lvi);
	}

	lvi.iItem++;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool RunUPX(LPCTSTR exepth, bool pack)
{
	STARTUPINFO         si;
	PROCESS_INFORMATION pi;
	tstring             cmdLine;

//	all icons but 1st w/lzma
//	upx.exe --lzma  --force --compress-resources=1 --compress-icons=2 --best --crp-ms=999999 --strip-relocs=1

//	all icons but 1st w/nrvb
//	upx.exe --nrv2b --force --compress-resources=1 --compress-icons=2 --best --crp-ms=999999 --strip-relocs=1

//	unpack
//	upx.exe -d

	if( pack )
		cmdLine = _T("--nrv2b --force --compress-resources=1 --compress-icons=2 --best --crp-ms=999999 --strip-relocs=1");
	else
		cmdLine = _T("-d --no-env");

	cmdLine    += _T(" \"") + tstring(exepth) + _T("\"");
	cmdLine     = _T("\"")  + gProps.upxPath  + _T("\" ") + cmdLine;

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
	GetExitCodeProcess(pi.hProcess, &ec);
	CloseHandle(pi.hProcess);

	return true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetWindowText(HWND hWnd)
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
		text  = GetWindowText(hWnd);
		index = gWndTxts.size() + 1;
		SetProp(hWnd, sProp.c_str(), (HANDLE)index);
		gWndTxts.push_back(text);
	}

	if( text.size() )
	{
		text = LoadText(text.c_str());
		SetWindowText(hWnd, text.c_str());
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK SetTextModeProc(HWND hWnd, LPARAM lParam)
{
	EnumChildWindows(hWnd, SetTextModeProc, lParam);
	SetWindowText(hWnd);
	return TRUE;
}

// ----------------------------------------------------------------------------
void SetTextModeText(ctstring& textMode, bool apply)
{
	tstring stringSect = _T("Builder") + textMode + _T("StringText");
	tstring localeSect = _T("Builder") + textMode + _T("LocaleText");
	tstring helperSect = _T("Quickie") + textMode + _T("HelperText");

	GetIniSectVals(stringSect.c_str(), NULL, 0, gRuntime.profile.c_str(), gStrings);
	GetIniSectVals(localeSect.c_str(), NULL, 0, gRuntime.profile.c_str(), gLocales);
	GetIniSectVals(helperSect.c_str(), NULL, 0, gRuntime.profile.c_str(), gHelpers);

	if( apply )
		EnumThreadWindows(GetCurrentThreadId(), SetTextModeProc, NULL);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK MainDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND hPar = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			hPar = GetParent(hDlg);

			HMODULE hMod  =   GetModuleHandle(NULL);
			HWND    hTab  =   GetDlgItem(hDlg, IDC_TAB);
			TCITEM  tci   = { TCIF_TEXT | TCIF_PARAM };
			tstring title =   gRuntime.appname + GetWindowText(hDlg);

			struct tab
			{
				UINT    strID;
				UINT    dlgID;
				DLGPROC proc;
				HWND    hTab;
			};

			tab tabs[] =
			{
				IDS_TABBUILD,   IDD_BUILD,   PortDlgProc, NULL,
//				IDS_TABREBUILD, IDD_REBUILD, PortDlgProc, NULL,
				IDS_TABLPROPS,  IDD_LPROPS,  LSetDlgProc, NULL,
				IDS_TABBPROPS,  IDD_BPROPS,  BSetDlgProc, NULL,
				IDS_TABHELP,    IDD_HELP,    HelpDlgProc, NULL,
				IDS_TABABOUT,   IDD_ABOUT,   ChldDlgProc, NULL
			};

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

			for( int t = 0; t < SIZEOF(tabs); t++ )
			{
				tstring tab  = LoadText(tabs[t].strID);
				tabs[t].hTab = CreateDialogParam(hMod, MAKEINTRESOURCE(tabs[t].dlgID), hDlg, tabs[t].proc, lParam);

				if( tabs[t].hTab ) SetWindowLong(tabs[t].hTab, GWL_ID, tabs[t].dlgID);

				tci.pszText = (LPTSTR)tab.c_str();
				tci.lParam  = (LPARAM)tabs[t].hTab;
				TabCtrl_InsertItem(hTab, t, &tci);
			}

			tstring jpedll = gProps.dllPath + _T("\\jauntePE.dll");
			bool    jpenf  = !PathExists(jpedll.c_str());

			if( jpenf )
				TabCtrl_SetCurSel(hTab, 2);

			NMHDR nmh      = { hTab, IDC_TAB, TCN_SELCHANGE };
			SendMessage(hDlg, WM_NOTIFY, IDC_TAB, (LPARAM)&nmh);

			if( jpenf )
				PostMessage(tabs[2].hTab, WM_COMMAND, MAKEWPARAM(IDC_BROWSE, BN_CLICKED),
							(LPARAM)GetDlgItem(tabs[2].hTab, IDC_BROWSE));

			ret = FALSE;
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

	case WM_NOTIFY:
		{
			UINT   ctlID = wParam;
		    NMHDR* pNMH  = (NMHDR*)lParam;

			switch( ctlID )
			{
			case IDC_TAB:
				{
					switch( pNMH->code )
					{
					case TCN_SELCHANGE:
						{
							int ntab  =  TabCtrl_GetItemCount(pNMH->hwndFrom);
							int ctab  =  TabCtrl_GetCurSel   (pNMH->hwndFrom);
							if( ctab != -1 )
							{
								TCITEM tci = { TCIF_PARAM };
								TabCtrl_GetItem(pNMH->hwndFrom, ctab, &tci);

								if( tci.lParam )
								{
									SetWindowPos((HWND)tci.lParam, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
									ShowWindow((HWND)tci.lParam, SW_NORMAL);
									SetActiveWindow((HWND)tci.lParam);
									SetFocus((HWND)tci.lParam);
								}

								for( int t = 0; t < ntab; t++ )
								{
									if( t != ctab )
									{
										TabCtrl_GetItem(pNMH->hwndFrom, t, &tci);
										if( tci.lParam )
											ShowWindow((HWND)tci.lParam, SW_HIDE);
									}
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

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDOK:
					case IDCANCEL:
					case IDC_BUILD:
						{
							TCITEM tci  = { TCIF_PARAM };
							HWND   hTab =   GetDlgItem(hDlg, IDC_TAB);
							int    ntab =   TabCtrl_GetItemCount(hTab);

							for( int t = ntab-1; t >= 0; t-- )
							{
								TabCtrl_GetItem(hTab, t, &tci);
								if( tci.lParam )
									SendMessage((HWND)tci.lParam, uMsg, wParam, lParam);
							}

							if( ctlID != IDC_BUILD )
							{
								if( hPar )
									DestroyWindow(hDlg);
								else
									EndDialog(hDlg, wParam);
							}
						}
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
void ProfileOut(LPCTSTR value, ctstring& valpth, ctstring& apppth, ctstring& ini)
{
	if( valpth.size() )
	{
		tstring path = PathAbsToRelFile(ini, valpth);
		path         = Tokenize(path, apppth.c_str());

		WritePrivateProfileString(_T("Launch"), value, path.c_str(), ini.c_str());
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ListConfigs(HWND hDlg)
{
	tstring  str;
	LVCOLUMN lvc    = { LVCF_TEXT };
	LVITEM   lvi    = { LVIF_TEXT, 0, 0 };
	UINT     cids[] = { IDS_CFGNAME, IDS_CFGAPP, IDS_CFGDESC };
	HWND     hList  =   GetDlgItem(hDlg, IDC_CONFIGS);

	for( int c = 0; c < SIZEOF(cids); c++ )
	{
		str         = LoadText(cids[c]);
		lvc.pszText = (LPTSTR)str.c_str();
		ListView_InsertColumn(hList, c, &lvc);
	}

	tstring   desc;
	tstring   anyapp = LoadText(IDS_CFGANYAPP);
	tstring   apps   = anyapp;

	jpeKeyVal jkvs[] =
	{
		jkvTStr, _T("Applications"), &apps,
		jkvTStr, _T("Description"),  &desc
	};

	tstring            ini;
	WIN32_FIND_DATA    wfd;
	tchar              fnm[_MAX_FNAME];
	tstring cfgdir   = gRuntime.dir + _T("\\Configs\\");
	tstring search   = cfgdir       + _T("*.ini");
	HANDLE  hFile    = FindFirstFile(search.c_str(), &wfd);
	bool    okay     = hFile != INVALID_HANDLE_VALUE;

	while(  okay )
	{
		ini          = cfgdir + wfd.cFileName;
		_tsplit(wfd.cFileName, NULL, NULL, fnm, NULL);

		GetIniSectVals(_T("Build"), NULL, 0, ini.c_str(), jkvs, SIZEOF(jkvs));

		if( desc.size() )
		{
			lvi.iSubItem = 0;
			lvi.pszText  = fnm;
			lvi.iItem    = ListView_InsertItem(hList, &lvi);

			lvi.iSubItem = 1;
			lvi.pszText  = (LPTSTR)apps.c_str();
			ListView_SetItem(hList, &lvi);

			lvi.iSubItem = 2;
			lvi.pszText  = (LPTSTR)desc.c_str();
			ListView_SetItem(hList, &lvi);

			lvi.iItem    = ListView_GetItemCount(hList);
		}

		okay = FindNextFile(hFile, &wfd) == TRUE;
		apps = anyapp;
		desc = _T("");
	}

	FindClose(hFile);

	bool empty = ListView_GetItemCount(hList)  == 0;
	ListView_SetExtendedListViewStyle (hList,  LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
	ListView_SetColumnWidth(hList, 0,  empty ? LVSCW_AUTOSIZE_USEHEADER : LVSCW_AUTOSIZE);
	ListView_SetColumnWidth(hList, 1,  empty ? LVSCW_AUTOSIZE_USEHEADER : LVSCW_AUTOSIZE);
	ListView_SetColumnWidth(hList, 2,          LVSCW_AUTOSIZE_USEHEADER);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK PortDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstrings paths;
	static bool     okayd = false;

	BOOL   ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			okayd = false;
			ret   = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			SetDlgItemText(hDlg, IDC_JPLPATH, LoadText(IDS_ERRNOSEL).c_str());
			SetDlgItemText(hDlg, IDC_APPPATH, LoadText(IDS_ERRNOSEL).c_str());

			paths.clear();
			paths.push_back(_T("")); // JauntePE Launcher  path
			paths.push_back(_T("")); // To-be-Launched App path
			paths.push_back(_T("")); // JauntePE Launcher  dir

			DragAcceptFiles(hDlg, TRUE);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_DROPFILES:
		{
			tchar pDrop[MAX_PATH];
			HDROP hDrop = (HDROP)wParam;
			int   nDrop = DragQueryFile(hDrop, 0xFFFFFFFF, 0, 0);

			for( int d = 0; d < nDrop; d++ )
			{
				pDrop[0] = _T('\0');
				DragQueryFile(hDrop, d, pDrop, SIZEOF(pDrop));
				CheckPortable(hDlg, -1, pDrop, paths[0], paths[1], paths[2], gRuntime.portnfo, gRuntime.pipenfo);
				ShowLaunchProps(gRuntime.hLLV, gRuntime.llvCat, gRuntime.portnfo, gRuntime.pipenfo);
			}

			DragFinish(hDrop);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_SELJPL:
						{
							static  LPCTSTR extn[] =
							{
								_T("JauntePE Application Launchers"),
								_T("JauntePE Screen Saver Launchers")
							};
							static  LPCTSTR exts[] =
							{
								_T("exe"),
								_T("scr")
							};

							tstring ttl   = LoadText(IDS_SELECTJPL);
							tstring dir   = gRuntime.dir;
							tstring fnm   = _T("");
							tstring epath = GetOpenFile(hDlg, extn, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true);

							if( epath.size() )
							{
								CheckPortable(hDlg, 0, epath.c_str(), paths[0], paths[1], paths[2], gRuntime.portnfo, gRuntime.pipenfo);
								ShowLaunchProps(gRuntime.hLLV, gRuntime.llvCat, gRuntime.portnfo, gRuntime.pipenfo);
							}
						}
						break;

					case IDC_SELAPP:
						{
							static  LPCTSTR extn[] =
							{
								_T("Applications"),
								_T("Screen savers")
							};
							static  LPCTSTR exts[] =
							{
								_T("exe"),
								_T("scr")
							};

							tstring ttl   = LoadText(IDS_SELECTAPP);
							tstring dir   = gRuntime.dir;
							tstring fnm   = _T("");
							tstring epath = GetOpenFile(hDlg, extn, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true);

							if( epath.size() )
							{
								CheckPortable(hDlg, 1, epath.c_str(), paths[0], paths[1], paths[2], gRuntime.portnfo, gRuntime.pipenfo);
								ShowLaunchProps(gRuntime.hLLV, gRuntime.llvCat, gRuntime.portnfo, gRuntime.pipenfo);
								SetDlgCtlMode(hDlg, IDC_SELDIR, true);
							}
						}
						break;

					case IDC_SELDIR:
						{
							tchar   folder[MAX_PATH];
							tstring ttl = LoadText(IDS_SELECTDIR1);
							tstring beg = paths[0].size() ? paths[0] : gRuntime.dir;

							if( BrowseToFolder(hDlg, ttl.c_str(), beg.c_str(), folder) )
							{
								CheckPortable(hDlg, 2, folder, paths[0], paths[1], paths[2], gRuntime.portnfo, gRuntime.pipenfo);
								ShowLaunchProps(gRuntime.hLLV, gRuntime.llvCat, gRuntime.portnfo, gRuntime.pipenfo);
								if( GetWindowText(GetDlgItem(hDlg, IDC_JPLPATH)).size() )
									SetDlgCtlMode(hDlg, IDC_JPLPATH, true);
							}
						}
						break;

					case IDOK:
					case IDCANCEL:
					case IDC_BUILD:
						{
							if( okayd == false )
							{
								okayd =  true;
								SendMessage(GetParent(hDlg), uMsg, wParam, lParam);

								if( ctlID == IDC_BUILD )
								{
									if( !PathExists(gRuntime.portnfo.bldpth.c_str()) )
									{
										tchar    jpepth[MAX_PATH];
										_tcscpy (jpepth, gRuntime.dir.c_str());
										_tcscat (jpepth, _T("\\JPEPortable.exe"));

										CopyFile(jpepth, gRuntime.portnfo.newpth.c_str(), FALSE);

										tstring       path;
										portData      tempnfo = gRuntime.portnfo;
										CheckPortable(gRuntime.portnfo.newpth.c_str(), &tempnfo, &gRuntime.pipenfo);
										ShowLaunchProps(gRuntime.hLLV, gRuntime.llvCat, gRuntime.portnfo, gRuntime.pipenfo);

										ProfileOut(_T("Path"),          gRuntime.portnfo.runtimExe, gRuntime.portnfo.apppth, gRuntime.portnfo.launchIni);
										ProfileOut(_T("JPERuntime"),    gRuntime.portnfo.runtimJPE, gRuntime.portnfo.apppth, gRuntime.portnfo.launchIni);
										ProfileOut(_T("JPERuntimeIni"), gRuntime.portnfo.runtimIni, gRuntime.portnfo.apppth, gRuntime.portnfo.launchIni);
										ProfileOut(_T("JPERuntimeReg"), gRuntime.portnfo.runtimReg, gRuntime.portnfo.apppth, gRuntime.portnfo.launchIni);
										ProfileOut(_T("JPERuntimeWFS"), gRuntime.portnfo.runtimWFS, gRuntime.portnfo.apppth, gRuntime.portnfo.launchIni);
									}

									tstring ttl = GetWindowText(GetParent(hDlg));
									BuildPortable(hDlg, ttl.c_str(), gRuntime.portnfo, gRuntime.pipenfo);
								}

								okayd =  false;
							}
						}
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
void CheckPortable(HWND hDlg, int ptype, LPCTSTR newpth, tstring& jplpth, tstring& apppth, tstring& jpldir, portData& portnfo, pipeData& pipenfo)
{
	static int errB4 = 0;

	portData   portdat;
	pipeData   pipedat;
	tstring    title = GetWindowText(GetParent(hDlg));
	int        errID = CheckPortable(newpth, &portdat, &pipedat);
	bool       okay  = errID == 0;

	if( errID )
	{
		DWORD msgt = MB_SETFOREGROUND;

		switch( errID )
		{
		case IDS_ERRBIN:
		case IDS_ERRBIN32:
			{
				if( PathIsDir(portdat.bldpth.c_str()) )
				{
					if( ptype == -1 || ptype == 2 )
					{
						msgt   = 0;
						errID  = 0;
						jpldir = newpth;

						if( apppth.size() )
						{
							_tsplit(apppth.c_str(),  portdat.appdrv, portdat.appdir, portdat.appfnm, portdat.appext);
							_tcscat(portdat.blddir, portdat.bldfnm);
							_tcscat(portdat.blddir, _T("\\"));
							_tcscpy(portdat.bldfnm, portdat.appfnm);
							_tcscpy(portdat.bldext, portdat.appext);
							portdat.bldexe    = tstring(portdat.bldfnm) + _T("_portable") + portdat.bldext;
							portdat.bldpth   += _T("\\")                + portdat.bldexe;
							portdat.newpth    = tstring(portdat.blddrv) + portdat.blddir;
							portdat.newpth   += tstring(portdat.bldfnm) + _T("_new");
							portdat.newpth   += portdat.bldext;
//							portdat.newpth    = portdat.bldpth;
							portdat.apppth    = apppth;
							portdat.appexe    = tstring(portdat.appfnm) + portdat.appext;
							portdat.launchIni = tstring(portdat.blddrv) + portdat.blddir  + portdat.bldfnm + _T("_jauntePE.ini");
							portdat.runtimJPE = gProps.jpeDLLLaunch     + _T("\\jauntePE.dll");
							portdat.runtimJPE = PathRelPathToAbs(gRuntime.dir, portdat.runtimJPE);
							portdat.runtimIni = tstring(portdat.appdrv) + portdat.appdir  + portdat.appfnm + _T("_jauntePE.ini");
							portdat.runtimReg = tstring(portdat.appdrv) + portdat.appdir  + portdat.appfnm + _T("_registry.reg");
							portdat.runtimWFS = tstring(portdat.appdrv) + portdat.appdir;
							portdat.runtimExe = portdat.apppth;
							jplpth            = portdat.bldpth;
							portnfo           = portdat;
							pipenfo           = pipedat;
							okay = true;
						}

						PathSetDlgItemPath(hDlg, IDC_JPLPATH, jplpth.c_str());
					}
				}
				else
				{
//					msgt |= MB_YESNO | MB_ICONQUESTION;
					msgt |= MB_OK    | MB_ICONQUESTION;
				}
			}
			break;

		case IDS_ERRJPE:
			{
				msgt = 0;
			}
			break;

		case IDS_ERRVER:
			{
				if( PathIsApp(newpth) && gProps.upxPath.size() && PathIsApp(gProps.upxPath.c_str()) )
				{
					tstring tmppth = tstring(newpth) + _T(".") + gRuntime.appname;

					if( MoveFile(newpth,         tmppth.c_str()) == FALSE ) break;
					if( CopyFile(tmppth.c_str(), newpth, FALSE)  == FALSE )
					{
						MoveFile(tmppth.c_str(), newpth);
						break;
					}

					// attempt to unpack it
					if( RunUPX(newpth, false) )
					{
						// run it through again to see if unpacking worked
						if( CheckPortable(newpth, &portdat, &pipedat) == 0 )
						{
							jplpth  = newpth;
							apppth  = portdat.runtimExe;
							jpldir  = portdat.blddrv + tstring(portdat.blddir);
							portnfo = portdat;
							pipenfo = pipedat;

							PathSetDlgItemPath(hDlg, IDC_JPLPATH, jplpth.c_str());
							PathSetDlgItemPath(hDlg, IDC_APPPATH, apppth.size() ? apppth.c_str() : LoadText(IDS_ERRNOSEL).c_str());

							okay  = true;
							errID = 0;
							msgt  = 0;
						}
					}

					DeleteFile(newpth);
					MoveFile  (tmppth.c_str(), newpth);
				}
			}
			break;

		default:
			{
				msgt |= MB_OK | MB_ICONINFORMATION;
			}
			break;
		}

//		SetDlgCtlMode(hDlg, IDC_INFO,  okay);
		SetDlgCtlMode(hDlg, IDC_BUILD, okay);
		SetDlgCtlMode(hDlg, IDOK,      okay);

		int cmd = msgt ? MessageBox(hDlg, LoadText(errID).c_str(), title.c_str(), msgt) : 0;

		switch( errID )
		{
		case IDS_ERRAPP:
			{
				jplpth  = newpth;
				apppth  = portdat.runtimExe;
				jpldir  = portdat.blddrv + tstring(portdat.blddir);
				portnfo = portdat;
				pipenfo = pipedat;

				PathSetDlgItemPath(hDlg, IDC_JPLPATH, jplpth.c_str());
				PathSetDlgItemPath(hDlg, IDC_APPPATH, apppth.size() ? apppth.c_str() : LoadText(IDS_ERRNOSEL).c_str());

				errB4   = errID;
			}
			break;

		case IDS_ERRBIN:
			{
				if( cmd == IDYES )
					MessageBox(hDlg, LoadText(IDS_ERRNOIMPL).c_str(), title.c_str(), MB_SETFOREGROUND | MB_OK | MB_ICONINFORMATION);
			}
			break;

		case IDS_ERRJPE:
			{
				if( errB4  != IDS_ERRAPP )
				{
					jplpth  = _T("");
					jpldir  = _T("");
					portnfo = portdat;
					pipenfo = pipedat;
					PathSetDlgItemPath(hDlg, IDC_JPLPATH, LoadText(IDS_ERRNOSEL).c_str());
				}
				else
				{
					_tsplit(newpth, portnfo.appdrv, portnfo.appdir, portnfo.appfnm, portnfo.appext);
					portnfo.apppth    = newpth;
					portnfo.appexe    = tstring(portnfo.appfnm) + portnfo.appext;
					portnfo.runtimJPE = gProps.jpeDLLLaunch     + _T("\\jauntePE.dll");
					portnfo.runtimJPE = PathRelPathToAbs(gRuntime.dir, portnfo.runtimJPE);
					portnfo.runtimIni = tstring(portnfo.appdrv) + portnfo.appdir  + portnfo.appfnm + _T("_jauntePE.ini");
					portnfo.runtimReg = tstring(portnfo.appdrv) + portnfo.appdir  + portnfo.appfnm + _T("_registry.reg");
					portnfo.runtimWFS = tstring(portnfo.appdrv) + portnfo.appdir;
					portnfo.runtimExe = portnfo.apppth;
					okay  = true;
					errID = 0;
					msgt  = 0;
				}

				apppth = newpth;

				PathSetDlgItemPath(hDlg, IDC_APPPATH, apppth.c_str());
			}
			break;

		default:
			break;
		}
	}
	else
	{
		jplpth  = newpth;
		apppth  = portdat.runtimExe;
		jpldir  = portdat.blddrv + tstring(portdat.blddir);
		portnfo = portdat;
		pipenfo = pipedat;

		PathSetDlgItemPath(hDlg, IDC_JPLPATH, jplpth.c_str());
		PathSetDlgItemPath(hDlg, IDC_APPPATH, apppth.size() ? apppth.c_str() : LoadText(IDS_ERRNOSEL).c_str());
	}

//	SetDlgCtlMode(hDlg, IDC_INFO,  okay);
	SetDlgCtlMode(hDlg, IDC_BUILD, okay);
	SetDlgCtlMode(hDlg, IDOK,      okay);

	errB4 = errID;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void InitComboBox(HWND hDlg, UINT ctlID, const tstrings& strs, ctstring& sel, HWND hWnds[]=NULL)
{
	HWND hCombo = GetDlgItem(hDlg, ctlID);

	for( size_t s = 0; s < strs.size(); s++ )
	{
		int i  = SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)strs[s].c_str());
		if( i != CB_ERR )
		{
			if( hWnds )
				SendMessage(hCombo, CB_SETITEMDATA, i, (LPARAM)hWnds[s]);

			if( strs[s] == sel )
			{
				SendMessage(hCombo, CB_SETCURSEL, i, 0);
				SendMessage(hDlg,   WM_COMMAND,   MAKEWPARAM(ctlID, CBN_SELCHANGE), (LPARAM)hCombo);
			}
		}
	}
}

// ----------------------------------------------------------------------------
void InitComboBox(HWND hDlg, UINT ctlID, LPCTSTR strs[], int count, int sel, HWND hWnds[]=NULL)
{
	HWND hCombo = GetDlgItem(hDlg, ctlID);

	for( int s = 0; s < count; s++ )
	{
		int i  = SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)strs[s]);
		if( i != CB_ERR )
		{
			if( hWnds )
				SendMessage(hCombo, CB_SETITEMDATA, i, (LPARAM)hWnds[s]);

			if( s == sel )
			{
				SendMessage(hCombo, CB_SETCURSEL, i, 0);
				SendMessage(hDlg,   WM_COMMAND,   MAKEWPARAM(ctlID, CBN_SELCHANGE), (LPARAM)hCombo);
			}
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK BSetDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			dialog::BtnCheck(hDlg, IDC_WARNNOREL,  &gProps.warnNoRel);
			dialog::BtnCheck(hDlg, IDC_MAKEBACKUP, &gProps.makeBackup);
			dialog::BtnCheck(hDlg, IDC_PACKEXE,    &gProps.packExe);
			dialog::BtnCheck(hDlg, IDC_RENAMEEXE,  &gProps.renameExe);

			tstrings pths, keys, vals;

			pths.push_back(LoadText(IDS_PTHJPEDLL));
			pths.push_back(LoadText(IDS_PTHUPXEXE));
			pths.push_back(LoadText(IDS_PTHHTMEXE));

			GetIniSectVals(_T("TextModes"), NULL, 0, gRuntime.profile.c_str(), keys, vals);

			if( vals.size() == 0 )
				vals.push_back(gProps.textMode);

			InitComboBox(hDlg, IDC_STORE, pths, pths[0]);
			InitComboBox(hDlg, IDC_MODES, vals, gProps.textMode);

			DragAcceptFiles(hDlg, TRUE);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_DROPFILES:
		{
			POINT p;
			tchar pDrop[MAX_PATH];
			tchar drv [_MAX_DRIVE], dir[_MAX_DIR], fnm[MAX_PATH], ext[_MAX_EXT];
			HDROP hDrop = (HDROP)wParam;
			int   nDrop = DragQueryFile (hDrop, 0xFFFFFFFF, 0, 0);
			BOOL  bDrop = DragQueryPoint(hDrop, &p);

			for( int d = 0; d < nDrop; d++ )
			{
				pDrop[0] = _T('\0');
				DragQueryFile(hDrop, d, pDrop, SIZEOF(pDrop));

				if( PathExists(pDrop) )
				{
					if( PathIsDir(pDrop) )
					{
						tstring jpepath = pDrop + tstring(_T("\\jauntePE.dll"));
						tstring upxpath = pDrop + tstring(_T("\\upx.exe"));
						bool    jpeokay = PathExists(jpepath.c_str());
						bool    upxokay = PathExists(upxpath.c_str());

						if( jpeokay && !upxokay )
							_tcscpy(pDrop, jpepath.c_str());
						else
						if( !jpeokay && upxokay )
							_tcscpy(pDrop, upxpath.c_str());
						else
							_tcscpy(pDrop, _T(""));
					}

					if( pDrop[0] )
					{
						_tsplit(pDrop, drv, dir, fnm, ext);
						_tcscat(fnm,   ext);

						bool jpeokay = _tcsicmp(fnm, _T("jauntePE.dll")) == 0;
						bool upxokay = _tcsicmp(fnm, _T("upx.exe"))      == 0;

						if( jpeokay )
						{
							_tcscpy(pDrop, drv);
							_tcscat(pDrop, dir);
							pDrop[_tcslen(pDrop)-1] = _T('\0');
							gProps.dllPath = PathAbsToRelDir(gRuntime.profile, pDrop);
							PathSetDlgItemPath(hDlg, IDC_JPERELPATH, gProps.dllPath.c_str());
							PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, pDrop);
						}

						if( upxokay && PathIsApp(pDrop) )
						{
							gProps.upxPath = PathAbsToRelDir(gRuntime.profile, pDrop);
							PathSetDlgItemPath(hDlg, IDC_UPXRELPATH, gProps.upxPath.c_str());
							PathSetDlgItemPath(hDlg, IDC_UPXABSPATH, pDrop);
						}
					}
				}
			}

			DragFinish(hDrop);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_BROWSE:
						{
							int i =  SendDlgItemMessage(hDlg, IDC_STORE, CB_GETCURSEL, 0, 0);
							if( i == 0 )
							{
								tchar   folder[MAX_PATH];
								tstring ttl = LoadText(IDS_SELECTDIR2);
								tstring beg = gProps.dllPath.size() ? PathRelPathToAbs(gRuntime.dir, gProps.dllPath) : gRuntime.dir;

								if( BrowseToFolder(hDlg, ttl.c_str(), beg.c_str(), folder) )
								{
									gProps.dllPath = PathAbsToRelDir(gRuntime.profile, folder);
									PathSetDlgItemPath(hDlg, IDC_RELPATH, gProps.dllPath.c_str());
									PathSetDlgItemPath(hDlg, IDC_ABSPATH, folder);
								}
							}
							else
							if( i != CB_ERR )
							{
								static  LPCTSTR extn[] = { _T("Applications") };
								static  LPCTSTR exts[] = { _T("exe") };

								bool    upx   = i == 1;
								tstring ttl   = LoadText(upx ? IDS_SELECTUPX  : IDS_SELECTHTML);
								tstring exep  = upx          ? gProps.upxPath : gProps.htmPath;
								tstring dir   = exep.size()  ? PathRelPathToAbs(gRuntime.dir, exep) : gRuntime.dir;
								tstring fnm   = _T("");
								tstring epath = GetOpenFile(hDlg, extn, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true);

								if( epath.size() )
								{
									tstring relPath = PathAbsToRelDir(gRuntime.profile, epath);
									PathSetDlgItemPath(hDlg, IDC_RELPATH, relPath.c_str());
									PathSetDlgItemPath(hDlg, IDC_ABSPATH, epath.c_str());
									if( upx )
										gProps.upxPath = relPath;
									else
										gProps.htmPath = relPath;
								}
							}
						}
						break;

					case IDC_WARNNOREL:
					case IDC_MAKEBACKUP:
					case IDC_PACKEXE:
					case IDC_RENAMEEXE:
						{
							dialog::BtnCheck(hDlg, ctlID);
						}
						break;
					}
				}
				break;

			case CBN_SELCHANGE:
				{
					switch( ctlID )
					{
					case IDC_STORE:
						{
							tstring relPath;
							int     i = SendDlgItemMessage(hDlg, ctlID, CB_GETCURSEL, 0, 0);

							switch( i )
							{
							case 0: relPath = gProps.dllPath; break;
							case 1: relPath = gProps.upxPath; break;
							case 2: relPath = gProps.htmPath; break;
							}

							if( relPath.size() )
							{
								tstring absPath =  PathRelPathToAbs(gRuntime.dir, relPath);
								PathSetDlgItemPath(hDlg, IDC_RELPATH, relPath.c_str());
								PathSetDlgItemPath(hDlg, IDC_ABSPATH, absPath.c_str());
							}
							else
							{
								SetDlgItemText(hDlg, IDC_RELPATH, LoadText(IDS_NONEGIVEN).c_str());
								SetDlgItemText(hDlg, IDC_ABSPATH, LoadText(IDS_NONEGIVEN).c_str());
							}

//							SetDlgCtlMode(hDlg, IDC_BROWSE, relPath.size() > 0);
						}
						break;

					case IDC_MODES:
						{
							tstring textMode = GetDlgCtlText(hDlg, ctlID);

							if( textMode.size() && textMode != gProps.textMode )
							{
								SetTextModeText(textMode, true);
								gProps.textMode = textMode;
							}
						}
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
BOOL CALLBACK LSetDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			struct cat
			{
				UINT    strID;
				UINT    dlgID;
				DLGPROC proc;
			};

			cat  cats[] =
			{
				IDS_CATGENRAL, IDD_LPROPS1, LSt1DlgProc,
				IDS_CATCONFIG, IDD_LPROPS3, LSt3DlgProc,
//				IDS_CATJPEDLL, IDD_LPROPS2, LSt2DlgProc,
				IDS_CATLAUNCH, IDD_LPROPS4, LSt4DlgProc
			};
			HWND wnds[SIZEOF(cats)];

			tstrings strs;
			HMODULE  hMod = GetModuleHandle(NULL);

			for( int c = 0; c < SIZEOF(cats); c++ )
			{
				tstring tab = LoadText(cats[c].strID);
				wnds[c]     = CreateDialogParam(hMod, MAKEINTRESOURCE(cats[c].dlgID), hDlg, cats[c].proc, lParam);

				if( wnds[c] ) SetWindowLong(wnds[c], GWL_ID, cats[c].dlgID);

				strs.push_back(tab);
			}

			InitComboBox(hDlg, IDC_CATEGORY, strs, strs[0], wnds);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case CBN_SELCHANGE:
				{
					switch( ctlID )
					{
					case IDC_CATEGORY:
						{
							int n  = SendDlgItemMessage(hDlg, ctlID, CB_GETCOUNT,  0, 0);
							int i  = SendDlgItemMessage(hDlg, ctlID, CB_GETCURSEL, 0, 0);
							if( i != CB_ERR )
							{
								HWND hCat  = (HWND)SendDlgItemMessage(hDlg, ctlID, CB_GETITEMDATA, i, 0);
								if(  hCat != (HWND)CB_ERR )
								{
									SetWindowPos(hCat, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
									ShowWindow(hCat, SW_NORMAL);
									SetActiveWindow(hCat);
									SetFocus(hCat);

									for( int c = 0; c < n; c++ )
									{
										if( c != i )
										{
											hCat = (HWND)SendDlgItemMessage(hDlg, ctlID, CB_GETITEMDATA, c, 0);
											ShowWindow(hCat, SW_HIDE);
										}
									}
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
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK LSt1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			dialog::BtnCheck(hDlg, IDC_USEAPPICO, &gProps.useAppIco);
			dialog::BtnCheck(hDlg, IDC_STOREEXE,  &gProps.storeExe);
			dialog::BtnCheck(hDlg, IDC_STOREINI,  &gProps.storeIni);
			dialog::BtnCheck(hDlg, IDC_STOREREG,  &gProps.storeReg);

			if( gProps.jpeDLLLaunch.size() )
			{
				PathSetDlgItemPath(hDlg, IDC_JPERELPATH, gProps.jpeDLLLaunch.c_str());

				if( gRuntime.portnfo.runtimJPE.size() )
				{
//					tstring absPath =  PathRelPathToAbs(gRuntime.dir, gProps.jpeDLLLaunch);
//					PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, absPath.c_str());
					PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, gRuntime.portnfo.runtimJPE.c_str());
				}
				else
				{
//					PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, LoadText(IDS_NONEGIVEN).c_str());
					PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, LoadText(IDS_ERRNOSEL).c_str());
				}
			}

			SetDlgCtlMode(hDlg, IDC_SELDIR, gProps.jpeDLLLaunch.size() > 0);

			DragAcceptFiles(hDlg, TRUE);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_DROPFILES:
		{
			POINT p;
			tchar pDrop[MAX_PATH];
			tchar drv [_MAX_DRIVE], dir[_MAX_DIR], fnm[MAX_PATH], ext[_MAX_EXT];
			HDROP hDrop = (HDROP)wParam;
			int   nDrop = DragQueryFile (hDrop, 0xFFFFFFFF, 0, 0);
			BOOL  bDrop = DragQueryPoint(hDrop, &p);

			for( int d = 0; d < nDrop; d++ )
			{
				pDrop[0] = _T('\0');
				DragQueryFile(hDrop, d, pDrop, SIZEOF(pDrop));

				if( PathExists(pDrop) )
				{
					if( PathIsDir(pDrop) )
					{
						tstring jpepath = pDrop + tstring(_T("\\jauntePE.dll"));
						bool    jpeokay = PathExists(jpepath.c_str());

						if( jpeokay )
							_tcscpy(pDrop, jpepath.c_str());
						else
							_tcscpy(pDrop, _T(""));
					}

					if( pDrop[0] )
					{
						_tsplit(pDrop, drv, dir, fnm, ext);
						_tcscat(fnm,   ext);

						bool jpeokay = _tcsicmp(fnm, _T("jauntePE.dll")) == 0;

						if( jpeokay )
//						if( jpeokay && PathIsApp(pDrop) )
						{
							_tcscpy(pDrop, drv);
							_tcscat(pDrop, dir);
							pDrop[_tcslen(pDrop)-1] = _T('\0');
							gProps.jpeDLLLaunch = PathAbsToRelDir(gRuntime.profile, pDrop);
							PathSetDlgItemPath(hDlg, IDC_JPERELPATH, gProps.jpeDLLLaunch.c_str());
							PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, pDrop);
							SetDlgCtlMode(hDlg, IDC_SELDIR, gProps.jpeDLLLaunch.size() > 0);
						}
					}
				}
			}

			DragFinish(hDrop);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_STOREEXE:
					case IDC_STOREINI:
					case IDC_STOREREG:
					case IDC_USEAPPICO:
						{
							dialog::BtnCheck(hDlg, ctlID);
						}
						break;

					case IDC_SELDIR:
						{
							tchar   folder[MAX_PATH];
							tstring ttl = LoadText(IDS_SELECTDIR3);
							tstring beg = gProps.jpeDLLLaunch.size() ? PathRelPathToAbs(gRuntime.dir, gProps.jpeDLLLaunch) : gRuntime.dir;

							if( BrowseToFolder(hDlg, ttl.c_str(), beg.c_str(), folder) )
							{
								gProps.jpeDLLLaunch = PathAbsToRelDir(gRuntime.profile, folder);
								PathSetDlgItemPath(hDlg, IDC_JPERELPATH, gProps.jpeDLLLaunch.c_str());
								PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, folder);
								SetDlgCtlMode(hDlg, IDC_SELDIR, gProps.jpeDLLLaunch.size() > 0);
							}
						}
						break;
					}
				}
				break;

			case EN_CHANGE:
				{
					if( ctlID == IDC_JPERELPATH )
					{
						gProps.jpeDLLLaunch = GetDlgCtlText(hDlg, ctlID);
						SetDlgCtlMode(hDlg, IDC_SELDIR, gProps.jpeDLLLaunch.size() > 0);
					}
				}
				break;
			}
		}
		break;
	}

	return ret;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK LSt2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			if( gProps.jpeDLLLaunch.size() )
			{
				tstring absPath =  PathRelPathToAbs(gRuntime.dir, gProps.jpeDLLLaunch);
				PathSetDlgItemPath(hDlg, IDC_JPERELPATH, gProps.jpeDLLLaunch.c_str());
				PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, absPath.c_str());
			}

			DragAcceptFiles(hDlg, TRUE);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_DROPFILES:
		{
			POINT p;
			tchar pDrop[MAX_PATH];
			tchar drv [_MAX_DRIVE], dir[_MAX_DIR], fnm[MAX_PATH], ext[_MAX_EXT];
			HDROP hDrop = (HDROP)wParam;
			int   nDrop = DragQueryFile (hDrop, 0xFFFFFFFF, 0, 0);
			BOOL  bDrop = DragQueryPoint(hDrop, &p);

			for( int d = 0; d < nDrop; d++ )
			{
				pDrop[0] = _T('\0');
				DragQueryFile(hDrop, d, pDrop, SIZEOF(pDrop));

				if( PathExists(pDrop) )
				{
					if( PathIsDir(pDrop) )
					{
						tstring jpepath = pDrop + tstring(_T("\\jauntePE.dll"));
						bool    jpeokay = PathExists(jpepath.c_str());

						if( jpeokay )
							_tcscpy(pDrop, jpepath.c_str());
						else
							_tcscpy(pDrop, _T(""));
					}

					if( pDrop[0] )
					{
						_tsplit(pDrop, drv, dir, fnm, ext);
						_tcscat(fnm,   ext);

						bool jpeokay = _tcsicmp(fnm, _T("jauntePE.dll")) == 0;

						if( jpeokay )
//						if( jpeokay && PathIsApp(pDrop) )
						{
							_tcscpy(pDrop, drv);
							_tcscat(pDrop, dir);
							pDrop[_tcslen(pDrop)-1] = _T('\0');
							gProps.jpeDLLLaunch = PathAbsToRelDir(gRuntime.profile, pDrop);
							PathSetDlgItemPath(hDlg, IDC_JPERELPATH, gProps.jpeDLLLaunch.c_str());
							PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, pDrop);
						}
					}
				}
			}

			DragFinish(hDrop);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_SELDIR:
						{
							tchar   folder[MAX_PATH];
							tstring ttl = LoadText(IDS_SELECTDIR3);
							tstring beg = gProps.jpeDLLLaunch.size() ? PathRelPathToAbs(gRuntime.dir, gProps.jpeDLLLaunch) : gRuntime.dir;

							if( BrowseToFolder(hDlg, ttl.c_str(), beg.c_str(), folder) )
							{
								gProps.jpeDLLLaunch = PathAbsToRelDir(gRuntime.profile, folder);
								PathSetDlgItemPath(hDlg, IDC_JPERELPATH, gProps.jpeDLLLaunch.c_str());
								PathSetDlgItemPath(hDlg, IDC_JPEABSPATH, folder);
							}
						}
						break;

//					case IDC_SELAPP:
//						{
//							static  LPCTSTR extn[] = { _T("JauntePE Runtime DLL") };
//							static  LPCTSTR exts[] = { _T("dll") };
//
//							tstring ttl   = LoadText(IDS_SELECTJPE);
//							tstring dir   = gRuntime.dir;
//							tstring fnm   = _T("");
//							tstring epath = GetOpenFile(hDlg, extn, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true);
//
//							if( epath.size() )
//							{
//								gProps.upxPath = PathAbsToRelDir(gRuntime.profile, epath);
//								PathSetDlgItemPath(hDlg, IDC_UPXRELPATH, gProps.upxPath.c_str());
//								PathSetDlgItemPath(hDlg, IDC_UPXABSPATH, epath.c_str());
//							}
//						}
//						break;
					}
				}
				break;
			}
		}
		break;
	}

	return ret;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK LSt3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			ListConfigs(hDlg);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_NOTIFY:
		{
			UINT    ctlID =  wParam;
			NMHDR*  pNMH  = (NMHDR*)lParam;

			switch( pNMH->code )
			{
			case LVN_ITEMACTIVATE:
				{
					tchar name[MAX_PATH];
					HWND  hList = GetDlgItem(hDlg, IDC_CONFIGS);
					int   i     = ListView_GetNextItem(hList, -1, LVNI_SELECTED);
					if(   i    != -1 )
					{
						ListView_GetItemText(hList, i, 0, name, SIZEOF(name));
						tstring cfgdir = gRuntime.dir + _T("\\Configs\\") + name + _T(".ini");
						DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_CFGINFO), hDlg, CNfoDlgProc, (LPARAM)&cfgdir);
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
BOOL CALLBACK LSt4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			int        c;
			tstring    str;
			LVCOLUMN   lvc    = { LVCF_TEXT };
			LVITEM     lvi    = { LVIF_TEXT | LVIF_IMAGE, 0, 0 };
			UINT       cids[] = { IDS_COLITEM, IDS_COLVALUE };
			UINT       cats[] = { IDS_RUNTIME, IDS_APP, IDS_LAUNCHER, IDS_IDENTIFIER, IDS_PORTABLIZER, IDS_FAKEDRIVES, IDS_SHELLUSAGE, IDS_NOANNOYERS };
			UINT       iids[] = { IDI_RUNTIME, IDI_APP, IDI_LAUNCHER, IDI_IDENTIFIER, IDI_PORTABLIZER, IDI_FAKEDRIVES, IDI_SHELLUSAGE, IDI_NOANNOYERS };
//			HIMAGELIST hIL16  =   ImageList_Create(16, 16, ILC_COLOR24 | ILC_MASK, 0, 0);
			HIMAGELIST hIL32  =   ImageList_Create(32, 32, ILC_COLOR24 | ILC_MASK, 0, 0);
			HWND       hCats  =   GetDlgItem(hDlg, IDC_CATEGORY);
			HWND       hList  =   GetDlgItem(hDlg, IDC_PROPS);
			HMODULE    hMod   =   GetModuleHandle(NULL);
//			HICON      hIcon16, hIcon32;
			HICON      hIcon32;
//			HICON      hIcon16;

			gRuntime.hLLV     =   hList;
			gRuntime.llvCat   =   0;

//			str         = LoadText(IDS_PLUGIN);
//			lvc.pszText = (LPTSTR)str.c_str();
//			ListView_InsertColumn(hCats, 0, &lvc);

			for( c = 0; c < SIZEOF(cats); c++ )
			{
				str     = LoadText(cats[c]);
//				hIcon16 = (HICON)LoadImage(hMod, MAKEINTRESOURCE(iids[c]), IMAGE_ICON, 16, 16, LR_DEFAULTCOLOR);
//				int i16 = ImageList_ReplaceIcon(hIL16, -1, hIcon16);
				hIcon32 = (HICON)LoadImage(hMod, MAKEINTRESOURCE(iids[c]), IMAGE_ICON, 32, 32, LR_DEFAULTCOLOR);
				int i32 = ImageList_ReplaceIcon(hIL32, -1, hIcon32);
				ListView_Append(hCats, lvi, str.c_str(), NULL, c);
//				DestroyIcon(hIcon16);
				DestroyIcon(hIcon32);
			}

			for( c = 0; c < SIZEOF(cids); c++ )
			{
				str         = LoadText(cids[c]);
				lvc.pszText = (LPTSTR)str.c_str();
				ListView_InsertColumn(hList, c, &lvc);
			}

			RECT r;
//			ListView_GetViewRect   (hCats, &r);
			GetClientRect          (hCats, &r);
//			ListView_SetImageList  (hCats, hIL16, LVSIL_SMALL);
			ListView_SetImageList  (hCats, hIL32, LVSIL_NORMAL);
//			ListView_SetIconSpacing(hCats, (r.right-r.left)/4-4, r.bottom-r.top);
			ListView_SetIconSpacing(hCats, (r.right-GetSystemMetrics(SM_CXVSCROLL))/4, r.bottom);
			ListView_SetItemState  (hCats, gRuntime.llvCat, LVIS_FOCUSED  | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			ListView_SetExtendedListViewStyle(hCats, LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
			ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
			ListView_SetColumnWidth(hCats, 0, LVSCW_AUTOSIZE_USEHEADER);

			ShowLaunchProps(gRuntime.hLLV, gRuntime.llvCat, gRuntime.portnfo, gRuntime.pipenfo);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_NOTIFY:
		{
			UINT    ctlID =  wParam;
			NMHDR*  pNMH  = (NMHDR*)lParam;

			switch( pNMH->code )
			{
//			case LVN_ITEMACTIVATE:
			case LVN_ITEMCHANGED:
				{
					switch( ctlID )
					{
					case IDC_CATEGORY:
						{
							int  i  = ListView_GetNextItem(pNMH->hwndFrom, -1, LVNI_SELECTED);
							if(  i == -1 ) break;

							gRuntime.llvCat = i;
							ShowLaunchProps(gRuntime.hLLV, gRuntime.llvCat, gRuntime.portnfo, gRuntime.pipenfo);
						}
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
void ShowLaunchProps(HWND hList, int cat, const portData& portnfo, const pipeData& pipenfo)
{
	tchar    msg[1024];
	LVITEM   lvi     = { LVIF_TEXT, 0, 0 };
	LPCTSTR  yes     = _T("Yes"), no = _T("No"), nul = _T("");
	pipeData pipedat = portnfo.pPipeData ? *portnfo.pPipeData : pipenfo;

	SendMessage(hList, WM_SETREDRAW, FALSE, 0);
	ListView_DeleteAllItems(hList);

	switch( cat )
	{
	case 0: // runtime
		{
			tstrings sffi;
			version  fvi(portnfo.runtimJPE);
			bool     okay = portnfo.runtimJPE.size() && PathExists(portnfo.runtimJPE.c_str());
			tstring  _md5 = okay ? md5::CalcMD5(portnfo.runtimJPE, false) : _T("");

			fvi.GetFileInfo(sffi);

			ListView_Append(hList, lvi, _T("Runtime JPE"),         portnfo.runtimJPE.c_str());
			ListView_Append(hList, lvi, _T("JPE DLL Found"),       okay ? yes : no);
			ListView_Append(hList, lvi, _T("MD5 Checksum"),        okay ? _md5.c_str() : _T(""));
			ListView_Append(hList, lvi, _T("FFI File Version"),    sffi[0].c_str());
			ListView_Append(hList, lvi, _T("FFI Product Version"), sffi[1].c_str());
			ListView_Append(hList, lvi, _T("Company Name"),        fvi.GetCompanyName().c_str());
			ListView_Append(hList, lvi, _T("File Description"),    fvi.GetFileDescription().c_str());
			ListView_Append(hList, lvi, _T("File Version"),        fvi.GetFileVersion().c_str());
			ListView_Append(hList, lvi, _T("Internal Name"),       fvi.GetInternalName().c_str());
			ListView_Append(hList, lvi, _T("Legal Copyright"),     fvi.GetLegalCopyright().c_str());
			ListView_Append(hList, lvi, _T("Legal Trademarks"),    fvi.GetLegalTrademarks().c_str());
			ListView_Append(hList, lvi, _T("Original Filename"),   fvi.GetOriginalFilename().c_str());
			ListView_Append(hList, lvi, _T("Private Build"),       fvi.GetPrivateBuild().c_str());
			ListView_Append(hList, lvi, _T("Product Name"),        fvi.GetProductName().c_str());
			ListView_Append(hList, lvi, _T("Product Version"),     fvi.GetProductVersion().c_str());
			ListView_Append(hList, lvi, _T("Special Build"),       fvi.GetSpecialBuild().c_str());
		}
		break;

	case 1: // app
		{
			tstrings sffi;
			version  fvi(portnfo.runtimExe);
			bool     okay  = portnfo.runtimExe.size() && PathExists(portnfo.runtimExe.c_str());
			tstring  _md5  = okay ? md5::CalcMD5(portnfo.runtimExe, false) : _T("");
			bool     match = okay ? true : false;

			fvi.GetFileInfo(sffi);

			ListView_Append(hList, lvi, _T("App Path"),            portnfo.apppth.c_str());
			ListView_Append(hList, lvi, _T("Runtime Exe"),         portnfo.runtimExe.c_str());
			ListView_Append(hList, lvi, _T("App Exe Found"),       okay  ? yes : no);
			ListView_Append(hList, lvi, _T("MD5 Checksum"),        okay  ? _md5.c_str() : _T(""));
			ListView_Append(hList, lvi, _T("App Config(s) Match"), match ? yes : no);
			ListView_Append(hList, lvi, _T("FFI File Version"),    sffi[0].c_str());
			ListView_Append(hList, lvi, _T("FFI Product Version"), sffi[1].c_str());
			ListView_Append(hList, lvi, _T("Company Name"),        fvi.GetCompanyName().c_str());
			ListView_Append(hList, lvi, _T("File Description"),    fvi.GetFileDescription().c_str());
			ListView_Append(hList, lvi, _T("File Version"),        fvi.GetFileVersion().c_str());
			ListView_Append(hList, lvi, _T("Internal Name"),       fvi.GetInternalName().c_str());
			ListView_Append(hList, lvi, _T("Legal Copyright"),     fvi.GetLegalCopyright().c_str());
			ListView_Append(hList, lvi, _T("Legal Trademarks"),    fvi.GetLegalTrademarks().c_str());
			ListView_Append(hList, lvi, _T("Original Filename"),   fvi.GetOriginalFilename().c_str());
			ListView_Append(hList, lvi, _T("Private Build"),       fvi.GetPrivateBuild().c_str());
			ListView_Append(hList, lvi, _T("Product Name"),        fvi.GetProductName().c_str());
			ListView_Append(hList, lvi, _T("Product Version"),     fvi.GetProductVersion().c_str());
			ListView_Append(hList, lvi, _T("Special Build"),       fvi.GetSpecialBuild().c_str());
		}
		break;

	case 2: // launcher
		{
			ListView_Append(hList, lvi, _T("Launcher Path"),   portnfo.bldpth.c_str());
			ListView_Append(hList, lvi, _T("Launcher Ini"),    portnfo.launchIni.c_str());
			ListView_Append(hList, lvi, _T("Runtime Exe"),     portnfo.runtimExe.c_str());
			ListView_Append(hList, lvi, _T("Runtime Ini"),     portnfo.runtimIni.c_str());
			ListView_Append(hList, lvi, _T("Runtime JPE"),     portnfo.runtimJPE.c_str());
			ListView_Append(hList, lvi, _T("Runtime Reg"),     portnfo.runtimReg.c_str());
			ListView_Append(hList, lvi, _T("Runtime WFS"),     portnfo.runtimWFS.c_str());
			ListView_Append(hList, lvi, _T("Embedded Pipe"),   portnfo.pPipeData   ? yes : no);
			ListView_Append(hList, lvi, _T("Embedded Exe"),    portnfo.hasExeDat   ? yes : no);
			ListView_Append(hList, lvi, _T("Embedded Ini"),    portnfo.hasIniDat   ? yes : no);
			ListView_Append(hList, lvi, _T("Embedded Reg"),    portnfo.hasRegDat   ? yes : no);
			ListView_Append(hList, lvi, _T("Pipe Type"),       _itot(portnfo.pipeVers, msg, 10));
			ListView_Append(hList, lvi, _T("Pipe Version"),    _itot(pipedat.version,  msg, 10));
			ListView_Append(hList, lvi, _T("Only Use Pipe"),   pipedat.justPipeDat ? yes : no);
			ListView_Append(hList, lvi, _T("Log Run Info"),    pipedat.logRunInfo  ? yes : no);
			ListView_Append(hList, lvi, _T("Launch App"),      pipedat.launchApp   ? yes : no);
			ListView_Append(hList, lvi, _T("Start Suspended"), pipedat.suspended   ? yes : no);
		}
		break;

	case 3: // identifier
		{
			_sntprintf(msg, SIZEOF(msg), _T("%3.3d, %3.3d, %3.3d"), GetRValue(pipedat.frameInner),
					   GetGValue(pipedat.frameInner),  GetBValue(pipedat.frameInner));
			tstring    inn = msg;
			_sntprintf(msg, SIZEOF(msg), _T("%3.3d, %3.3d, %3.3d"), GetRValue(pipedat.frameOuter),
					   GetGValue(pipedat.frameOuter),  GetBValue(pipedat.frameOuter));
			tstring    out = msg;

			ListView_Append(hList, lvi, _T("Border Frame"),     pipedat.drawFrame ? yes : no);
			ListView_Append(hList, lvi, _T("Titlebar Icons"),   pipedat.drawIcon  ? yes : no);
			ListView_Append(hList, lvi, _T("Disconnect Flash"), pipedat.flashDisc ? yes : no);
			ListView_Append(hList, lvi, _T("Disconnect Icon"),  pipedat.iconDisc  ? yes : no);
			ListView_Append(hList, lvi, _T("Inner Color"),      inn.c_str());
			ListView_Append(hList, lvi, _T("Outer Color"),      out.c_str());
		}
		break;

	case 4: // portablizer
		{
			ListView_Append(hList, lvi, _T("Single Thread"),       false ? yes : no);
			ListView_Append(hList, lvi, _T("Discovery Mode"),      _itot(pipedat.discovery, msg,  10));
			ListView_Append(hList, lvi, _T("API Hooks"));
			ListView_Append(hList, lvi, _T("Modules"));
			ListView_Append(hList, lvi, _T("Processes"));
			ListView_Append(hList, lvi, _T("  Inject Children"),   pipedat.redirMisc ? yes : no);
			ListView_Append(hList, lvi, _T("  Stop MS Installs"),  pipedat.redirMSI  ? yes : no);
			ListView_Append(hList, lvi, _T("Portable Registry"));
			ListView_Append(hList, lvi, _T("  Use"),               pipedat.redirReg  ? yes : no);
			ListView_Append(hList, lvi, _T("  In-memory Version"), _itot(pipedat.memReg, msg,  10));
			ListView_Append(hList, lvi, _T("  Fill in Hierarchy"), pipedat.filReg    ? yes : no);
			ListView_Append(hList, lvi, _T("  Browse W/Real Reg"), pipedat.regMerge  ? yes : no);
			ListView_Append(hList, lvi, _T("  Stop Delete Loops"), pipedat.regIgnDel ? yes : no);
			ListView_Append(hList, lvi, _T("  Ini"),               CHARTOTCHAR(pipedat.regIni));
			ListView_Append(hList, lvi, _T("  Reg"),               CHARTOTCHAR(pipedat.regDat));
			ListView_Append(hList, lvi, _T("Portable File System"));
			ListView_Append(hList, lvi, _T("  Use"),               pipedat.redirWFS  ? yes : no);
			ListView_Append(hList, lvi, _T("  Exclude App Dir"),   pipedat.excAppDir ? yes : no);
			ListView_Append(hList, lvi, _T("  Browse W/Real WFS"), pipedat.wfsMerge  ? yes : no);
			ListView_Append(hList, lvi, _T("  Ini"),               CHARTOTCHAR(pipedat.wfsIni));
			ListView_Append(hList, lvi, _T("  Reg"),               CHARTOTCHAR(pipedat.wfsDat));
		}
		break;

	case 5: // fake drives
		{
			ListView_Append(hList, lvi, _T("Use"), pipedat.drvFakes ? yes : no);
		}
		break;

	case 6: // shell usage
		{
			ListView_Append(hList, lvi, _T("Use"),               pipedat.stopMRU ? yes : no);
			ListView_Append(hList, lvi, _T("Prevent MRUs"),      pipedat.stopMRU ? yes : no);
			ListView_Append(hList, lvi, _T("Prevent Bin Usage"), false           ? yes : no);
		}
		break;

	case 7: // no annoyers
		{
			ListView_Append(hList, lvi, _T("Use"), false ? yes : no);
		}
		break;
	}

	bool empty = ListView_GetItemCount(hList)  == 0;
//	ListView_SetExtendedListViewStyle (hList,  LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
	ListView_SetExtendedListViewStyle (hList,  LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	ListView_SetColumnWidth(hList, 0,  empty ? LVSCW_AUTOSIZE_USEHEADER : LVSCW_AUTOSIZE);
	ListView_SetColumnWidth(hList, 1,          LVSCW_AUTOSIZE_USEHEADER);

	SendMessage(hList, WM_SETREDRAW, TRUE, 0);
	InvalidateRect(hList, NULL, TRUE);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND hShoHlp  =   NULL;
RECT hShoRect = { 0, 0, 0, 0 };

// ----------------------------------------------------------------------------
BOOL CALLBACK HelpDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			tstring eol   = _T("\r\n");
			tstring split = eol + eol + eol;
			HWND    hHelp = GetDlgItem(hDlg, IDC_HELPTEXT);
			tstring sHelp = LoadText(IDS_HELPTEXT1) + split + LoadText(IDS_HELPTEXT2) + split + LoadText(IDS_HELPTEXT3) + eol;
			SetWindowText(hHelp, sHelp.c_str());
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_SHOWPOPUP:
						{
							if( hShoHlp == NULL )
							{
								hShoHlp =  CreateDialogParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_SHOHLP), NULL, SHlpDlgProc, (LPARAM)hCtl);
								EnableWindow(hCtl, FALSE);
							}
						}
						break;

					case IDC_HELPDOCS:
						{
							tstring html = PathRelPathToAbs(gRuntime.dir, gProps.htmPath);
							tstring docs = gRuntime.dir + _T("\\help\\jpebuilder.html");

							if( html.size() && PathIsApp(html.c_str()) )
								ShellExecute(NULL, NULL, html.c_str(), docs.c_str(), NULL, SW_SHOW);
							else
								ShellExecute(NULL, NULL, docs.c_str(), NULL, NULL, SW_SHOW);
						}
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
BOOL CALLBACK ChldDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			HWND hChild = GetDlgItem(GetParent(hDlg), IDC_CHILD);
			RECT r;

			dialog::SetTabVS(hDlg);

			GetWindowRect(hChild, &r);
			MapWindowPoints(NULL, GetParent(hDlg), (POINT*)&r, 2);
			SetWindowPos(hDlg, NULL, r.left, r.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

			ret = TRUE;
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
// ----------------------------------------------------------------------------
BOOL CALLBACK CNfoDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = TRUE;

			tchar   fnm[_MAX_FNAME];
			tstring ini   = *((tstring*)lParam);
			tstring apps  = LoadText(IDS_CFGANYAPP);
			tstring desc  = LoadText(IDS_NONEGIVEN);
			tstring usage = LoadText(IDS_NONEGIVEN);

			jpeKeyVal jkvs[] =
			{
				jkvTStr, _T("Applications"), &apps,
				jkvTStr, _T("Description"),  &desc,
				jkvTStr, _T("Usage"),        &usage
			};

			_tsplit(ini.c_str(), NULL, NULL, fnm, NULL);

			GetIniSectVals(_T("Build"), NULL, 0, ini.c_str(), jkvs, SIZEOF(jkvs));

			SetDlgItemText(hDlg, IDC_NAME,  fnm);
			SetDlgItemText(hDlg, IDC_APPS,  apps.c_str());
			SetDlgItemText(hDlg, IDC_DESC,  desc.c_str());
			SetDlgItemText(hDlg, IDC_USAGE, LoadText(usage.c_str()).c_str());

			tstring ttl = gRuntime.appname + _T(" - ") + fnm + _T(" ") + GetWindowText(hDlg);
			SetWindowText(hDlg, ttl.c_str());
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
					EndDialog(hDlg, wParam);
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
BOOL CALLBACK SHlpDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool init = true;
	static HWND hCtl = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			hCtl = (HWND)lParam;

			int     ww, wh;
			tstring eol   = _T("\r\n");
			tstring split = eol + eol + eol;
			tstring title = gRuntime.appname + GetWindowText(hDlg);
			HWND    hHelp = GetDlgItem(hDlg, IDC_HELPTEXT);
			tstring sHelp = LoadText(IDS_HELPTEXT1) + split + LoadText(IDS_HELPTEXT2) + split + LoadText(IDS_HELPTEXT3) + eol;

			SetWindowText(hHelp, sHelp.c_str());
			SetWindowText(hDlg,  title.c_str());

			if( (ww=hShoRect.right-hShoRect.left) && (wh=hShoRect.bottom-hShoRect.top) )
				SetWindowPos(hDlg, NULL, hShoRect.left, hShoRect.top, ww, wh, 0);

			ShowWindow(hDlg, SW_SHOW);

			init = false;
		}
		break;

	case WM_CLOSE:
		{
			DestroyWindow(hDlg);
		}
		break;

	case WM_DESTROY:
		{
			EnableWindow(hCtl, TRUE);
			hShoHlp = NULL;
			hCtl = NULL;
			init = true;
		}
		break;

	case WM_MOVE:
		{
			if( !init )
				GetWindowRect(hDlg, &hShoRect);
		}
		break;

	case WM_SIZE:
		{
			if( wParam == SIZE_MAXIMIZED || wParam == SIZE_RESTORED )
			{
				SetWindowPos (GetDlgItem(hDlg, IDC_HELPTEXT), NULL, 0, 0, LOWORD(lParam), HIWORD(lParam), SWP_NOMOVE | SWP_NOZORDER);
				GetWindowRect(hDlg, &hShoRect);
			}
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
// ----------------------------------------------------------------------------
int CheckPortable(ctstring& path, portData* pBuild, pipeData* pRunData)
{
	if( pBuild )
		pBuild->reset();

	if( pRunData )
		pRunData->reset();

	tchar     bldpth[ MAX_PATH],  bldexe[ MAX_PATH], newpth[ MAX_PATH],  apppth[ MAX_PATH], appexe[ MAX_PATH];
	tchar     blddrv[_MAX_DRIVE], blddir[_MAX_DIR],  bldfnm[_MAX_FNAME], bldext[_MAX_EXT];
	tchar     appdrv[_MAX_DRIVE], appdir[_MAX_DIR],  appfnm[_MAX_FNAME], appext[_MAX_EXT];

	bool      hasExeDat = false;
	bool      hasIniDat = false;
	bool      hasRegDat = false;
	int       pipeVers  = 0;
	int       exeSize   = 0;
	int       iniSize   = 0;
	int       regSize   = 0;
	pipeData* pPipeData = NULL;
	BYTE*     pExeData  = NULL;
	BYTE*     pIniData  = NULL;
	BYTE*     pRegData  = NULL;
	UINT      errID     = 0;

	while( true ) // an easy "skip rest of code" mechanism (a slightly better goto)
	{
		if( !path.size() ) { errID = IDS_ERRPTH; break; }

		tchar   tmppth[MAX_PATH], tmpfnm[_MAX_FNAME];

		_tcscpy(bldpth, path.c_str());
		_tcscpy(tmppth, path.c_str());
		_tcslwr(tmppth);
		_tsplit(tmppth, NULL,   NULL,   tmpfnm, NULL);
		tchar*  ports = _tcsstr(tmpfnm, _T("_portable"));
		_tsplit(bldpth, blddrv, blddir, bldfnm, bldext);
		_tcscpy(newpth, blddrv);
		_tcscat(newpth, blddir);
		_tcscat(newpth, bldfnm);
		_tcscat(newpth, _T("_new"));
		_tcscat(newpth, bldext);
		if(     ports ) bldfnm[ports-tmpfnm] = _T('\0');
//		_tcscpy(bldexe, bldfnm);
//		_tcscat(bldexe, bldext);
		_tcscpy(appdrv, blddrv);
		_tcscpy(appdir, blddir);
		_tcscpy(appfnm, bldfnm);
		_tcscpy(appext, bldext);
		if(    !ports ) _tcscpy(appext, _T(".jpe"));
		_tcscpy(appexe, appfnm);
		_tcscat(appexe, appext);
		_tcscpy(apppth, appdrv);
		_tcscat(apppth, appdir);
		_tcscat(apppth, appexe);

		if( !PathExists(bldpth) ) { errID = IDS_ERRPTH;   break; }
		if( !PathIsApp (bldpth) ) { errID = IDS_ERRBIN32; break; };

		static LPCTSTR cms[] =
		{
			_T("A registry-to-ini and system directory-to-app directory re-directing utility"),
			_T(""),
			_T("An application-specific JauntePE portable launcher")
		};
		static LPCTSTR fds[] =
		{
			_T("JauntePE application (ANSI - 2000 or newer)"),
			_T(""),
			_T("JauntePE portable launcher (ANSI - 2000 or newer)")
		};
		static LPCTSTR ins[] =
		{
			_T("JauntePE"),
			_T(""),
			_T("JauntePE Portable")
		};

		version fvi(bldpth);
		tstring cmo        = fvi.GetComments();
		tstring cno        = fvi.GetCompanyName();
		tstring fdo        = fvi.GetFileDescription();
		tstring ino        = fvi.GetInternalName();
		bool    jpecm      = cmo   == cms[0] || cmo == cms[1] || cmo == cms[2];
		bool    jpecn      = cno   == _T("JauntePE on SourceForge");
		bool    jpefd      = fdo   == fds[0] || fdo == fds[1] || fdo == fds[2];
		bool    jpein      = ino   == ins[0] || ino == ins[1] || ino == ins[2];
		bool    jpe        = jpecm && jpecn  && jpefd  && jpein;
		if( !jpe ) { errID = IDS_ERRJPE; break; }

		// from here on it's safe to assume that the path being worked with is
		// a JPE launcher of some sort

		HMODULE hModBld    = jpe   ?  LoadLibraryEx(bldpth, NULL, LOAD_LIBRARY_AS_DATAFILE) : NULL;
		int     pipeSize   = PIPESIZE;
		int     pi1Size    = 0;
		int     pi3Size    = 0;
		int     datSize    = 0;
		bool    hasPipe1   = eresource::IsThere(hModBld, MAINRES1, pi1Size);
		bool    hasPipe3   = eresource::IsThere(hModBld, MAINRES3, pi3Size);
		bool    hasExe     = eresource::IsThere(hModBld, 1,        exeSize);
		bool    hasIni     = eresource::IsThere(hModBld, 2,        iniSize);
		bool    hasReg     = eresource::IsThere(hModBld, 3,        regSize);
		bool    hasData1   = hasPipe1 && pi1Size > 0 && (datSize = eresource::Extract(hModBld, MAINRES1, (BYTE**)&pPipeData)) && pPipeData;
		bool    hasData3   = hasPipe3 && pi3Size > 0 && (datSize = eresource::Extract(hModBld, MAINRES3, (BYTE**)&pPipeData)) && pPipeData;
		hasExeDat          = hasExe   && exeSize > 0 && (exeSize = eresource::Extract(hModBld, 1,                &pExeData))  && pExeData;
		hasIniDat          = hasIni   && iniSize > 0 && (iniSize = eresource::Extract(hModBld, 2,                &pIniData))  && pIniData;
		hasRegDat          = hasReg   && regSize > 0 && (regSize = eresource::Extract(hModBld, 3,                &pRegData))  && pRegData;

		if( hasData1 || hasData3 )
		{
			if( pPipeData && datSize <= pipeSize )
			{
				switch( pPipeData->version )
				{
				case PIPEVERS1: pipeVers = 1;  pipeSize = PIPESIZE1; break;
				case PIPEVERS2: pipeVers = 2;  pipeSize = PIPESIZE2; break;
				case PIPEVERS3: pipeVers = 3;  pipeSize = PIPESIZE3; break;
				case PIPEVERS4: pipeVers = 4;  pipeSize = PIPESIZE4; break;
				case PIPEVERS5: pipeVers = 5;  pipeSize = PIPESIZE5; break;
				default:        errID    = IDS_ERRVER; break;
				}
			}
			else
				errID = IDS_ERRVER;
		}
		else
		{
			// no pipe data, so it's a copy of the generic launcher?
			if( !hasPipe1 && !hasPipe3 )
				pipeVers  =  PIPEVERS;
			else
				errID     =  IDS_ERRVER;
		}

		FreeLibrary(hModBld);

		if( !pipeVers ) break;
		if( datSize &&  datSize != pipeSize ) break;

		break;
	}

	if( pBuild )
	{
		pBuild->bldpth    = bldpth;
		pBuild->bldexe    = bldexe;
		pBuild->newpth    = newpth;
		_tcscpy(pBuild->blddrv, blddrv);
		_tcscpy(pBuild->blddir, blddir);
		_tcscpy(pBuild->bldfnm, bldfnm);
		_tcscpy(pBuild->bldext, bldext);
		pBuild->apppth    = apppth;
		pBuild->appexe    = appexe;
		_tcscpy(pBuild->appdrv, appdrv);
		_tcscpy(pBuild->appdir, appdir);
		_tcscpy(pBuild->appfnm, appfnm);
		_tcscpy(pBuild->appext, appext);
		pBuild->hasExeDat = hasExeDat;
		pBuild->hasIniDat = hasIniDat;
		pBuild->hasRegDat = hasRegDat;
		pBuild->pipeVers  = pipeVers;
		pBuild->exeSize   = exeSize;
		pBuild->iniSize   = iniSize;
		pBuild->regSize   = regSize;
		pBuild->pPipeData = pPipeData;
		pBuild->pExeData  = pExeData;
		pBuild->pIniData  = pIniData;
		pBuild->pRegData  = pRegData;

//		if( errID == 0 && pRunData )
		if( pRunData )
		{
			pRunData->version   = PIPEVERS;
			pRunData->launchApp = true;
			strcpy(pRunData->regIni, ".");
			strcpy(pRunData->regDat, ".");
			strcpy(pRunData->wfsIni, ".");
			strcpy(pRunData->wfsDat, ".");

			if( pBuild->pPipeData )
			{
				switch( pBuild->pipeVers )
				{
				case 1:
					{
						pipeData1* pPipeData1 =  (pipeData1*)pBuild->pPipeData;
						pRunData->redirMisc   =  pPipeData1->redirMisc;
						pRunData->redirMSI    =  pPipeData1->redirMSI;
						pRunData->redirReg    =  pPipeData1->redirReg;
						pRunData->redirWFS    =  pPipeData1->redirWFS;
						pRunData->memReg      =  pPipeData1->memReg;
						pRunData->filReg      =  pPipeData1->filReg;
						pRunData->discovery   =  pPipeData1->discovery;
						pRunData->drawIcon    =  pPipeData1->drawIcon;
						pRunData->drawFrame   =  pPipeData1->drawFrame;
						pRunData->flashDisc   =  pPipeData1->flashDisc;
						pRunData->iconDisc    =  pPipeData1->iconDisc;
						pRunData->suspended   =  pPipeData1->suspended;
						pRunData->frameInner  =  pPipeData1->frameInner;
						pRunData->frameOuter  =  pPipeData1->frameOuter;
						strcpy(pRunData->regIni, pPipeData1->regIni);
						strcpy(pRunData->regDat, pPipeData1->regDat);
						strcpy(pRunData->wfsIni, pPipeData1->wfsIni);
						strcpy(pRunData->wfsDat, pPipeData1->wfsDat);
					}
					break;

				case 2:
					{
						pipeData2* pPipeData2 =  (pipeData2*)pBuild->pPipeData;
						pRunData->redirMisc   =  pPipeData2->redirMisc;
						pRunData->redirMSI    =  pPipeData2->redirMSI;
						pRunData->redirReg    =  pPipeData2->redirReg;
						pRunData->redirWFS    =  pPipeData2->redirWFS;
						pRunData->memReg      =  pPipeData2->memReg;
						pRunData->filReg      =  pPipeData2->filReg;
						pRunData->discovery   =  pPipeData2->discovery;
						pRunData->drawIcon    =  pPipeData2->drawIcon;
						pRunData->drawFrame   =  pPipeData2->drawFrame;
						pRunData->flashDisc   =  pPipeData2->flashDisc;
						pRunData->iconDisc    =  pPipeData2->iconDisc;
						pRunData->suspended   =  pPipeData2->suspended;
						pRunData->frameInner  =  pPipeData2->frameInner;
						pRunData->frameOuter  =  pPipeData2->frameOuter;
						strcpy(pRunData->regIni, pPipeData2->paths+pPipeData2->regIni);
						strcpy(pRunData->regDat, pPipeData2->paths+pPipeData2->regDat);
						strcpy(pRunData->wfsIni, pPipeData2->paths+pPipeData2->wfsIni);
						strcpy(pRunData->wfsDat, pPipeData2->paths+pPipeData2->wfsDat);
					}
					break;

				case 3:
					{
						pipeData3* pPipeData3 =   (pipeData3*)pBuild->pPipeData;
						pRunData->redirMisc   =   pPipeData3->redirMisc;
						pRunData->redirMSI    =   pPipeData3->redirMSI;
						pRunData->redirReg    =   pPipeData3->redirReg;
						pRunData->redirWFS    =   pPipeData3->redirWFS;
						pRunData->memReg      =   pPipeData3->memReg;
						pRunData->filReg      =   pPipeData3->filReg;
						pRunData->discovery   =   pPipeData3->discovery;
						pRunData->drawIcon    =   pPipeData3->drawIcon;
						pRunData->drawFrame   =   pPipeData3->drawFrame;
						pRunData->flashDisc   =   pPipeData3->flashDisc;
						pRunData->iconDisc    =   pPipeData3->iconDisc;
						pRunData->suspended   =   pPipeData3->suspended;
						pRunData->frameInner  =   pPipeData3->frameInner;
						pRunData->frameOuter  =   pPipeData3->frameOuter;
						pRunData->logRunInfo  =   pPipeData3->logRunInfo;
						pRunData->justPipeDat =   pPipeData3->justPipeDat;
						pRunData->launchApp   =   pPipeData3->launchApp;
						pRunData->regMerge    =   pPipeData3->regMerge;
						pRunData->regIgnDel   =   pPipeData3->regIgnDel;
						pRunData->excAppDir   =   pPipeData3->excAppDir;
						pRunData->wfsMerge    =   pPipeData3->wfsMerge;
						pRunData->stopMRU     =   pPipeData3->stopMRU;
						pRunData->drvFakes    =   pPipeData3->drvFakes;
						pRunData->drvCount    =   pPipeData3->drvCount;
						strcpy(pRunData->regIni,  pPipeData3->regIni);
						strcpy(pRunData->regDat,  pPipeData3->regDat);
						strcpy(pRunData->wfsIni,  pPipeData3->wfsIni);
						strcpy(pRunData->wfsDat,  pPipeData3->wfsDat);
						strcpy(pRunData->drvBase, pPipeData3->drvBase);

						for( int d = 0; d < pRunData->drvCount; d++ )
							memcpy(&pRunData->drvList[d], &pPipeData3->drvList[d], sizeof(pipeDrive));
					}
					break;

				case 4:
					{
						pipeData4* pPipeData4 =   (pipeData4*)pBuild->pPipeData;
						pRunData->redirMisc   =   pPipeData4->redirMisc;
						pRunData->redirMSI    =   pPipeData4->redirMSI;
						pRunData->redirReg    =   pPipeData4->redirReg;
						pRunData->redirWFS    =   pPipeData4->redirWFS;
						pRunData->memReg      =   pPipeData4->memReg;
						pRunData->filReg      =   pPipeData4->filReg;
						pRunData->discovery   =   pPipeData4->discovery;
						pRunData->drawIcon    =   pPipeData4->drawIcon;
						pRunData->drawFrame   =   pPipeData4->drawFrame;
						pRunData->flashDisc   =   pPipeData4->flashDisc;
						pRunData->iconDisc    =   pPipeData4->iconDisc;
						pRunData->suspended   =   pPipeData4->suspended;
						pRunData->frameInner  =   pPipeData4->frameInner;
						pRunData->frameOuter  =   pPipeData4->frameOuter;
						pRunData->logRunInfo  =   pPipeData4->logRunInfo;
						pRunData->justPipeDat =   pPipeData4->justPipeDat;
						pRunData->launchApp   =   pPipeData4->launchApp;
						pRunData->regMerge    =   pPipeData4->regMerge;
						pRunData->regIgnDel   =   pPipeData4->regIgnDel;
						pRunData->excAppDir   =   pPipeData4->excAppDir;
						pRunData->wfsMerge    =   pPipeData4->wfsMerge;
						pRunData->stopMRU     =   pPipeData4->stopMRU;
						pRunData->drvFakes    =   pPipeData4->drvFakes;
						pRunData->drvCount    =   pPipeData4->drvCount;
						strcpy(pRunData->regIni,  pPipeData4->regIni);
						strcpy(pRunData->regDat,  pPipeData4->regDat);
						strcpy(pRunData->wfsIni,  pPipeData4->wfsIni);
						strcpy(pRunData->wfsDat,  pPipeData4->wfsDat);
						strcpy(pRunData->drvBase, pPipeData4->drvBase);

						for( int d = 0; d < pRunData->drvCount; d++ )
							memcpy(&pRunData->drvList[d], &pPipeData4->drvList[d], sizeof(pipeDrive));
					}
					break;

				case 5:
					{
						pipeData5* pPipeData5 = (pipeData5*)pBuild->pPipeData;
						pRunData->logRunInfo  = pPipeData5->logRunInfo;
						pRunData->justPipeDat = pPipeData5->justPipeDat;
						pRunData->suspended   = pPipeData5->suspended;
						pRunData->launchApp   = pPipeData5->launchApp;
						pRunData->redirMisc   = pPipeData5->redirMisc;
//						pRunData->numPlugins  = pPipeData5->numPlugins;
					}
					break;
				}
			}

			tstring launchDir = tstring(pBuild->blddrv)    + pBuild->blddir;
			tstring runtimDir = tstring(pBuild->appdrv)    + pBuild->appdir;
			pBuild->launchIni = launchDir + pBuild->bldfnm + _T("_jauntePE.ini");
			pBuild->runtimJPE = gProps.jpeDLLLaunch        + _T("\\jauntePE.dll");
			pBuild->runtimJPE = PathRelPathToAbs(gRuntime.dir, pBuild->runtimJPE);
			pBuild->runtimIni = runtimDir + pBuild->appfnm + _T("_jauntePE.ini");
			pBuild->runtimReg = runtimDir + pBuild->appfnm + _T("_registry.reg");
			pBuild->runtimWFS = runtimDir;
			pBuild->runtimExe = runtimDir + pBuild->appexe;

			if( pBuild->pIniData || pBuild->launchIni.size() )
			{
				#ifdef _UNICODE
				tstring jperuntimeini = CharToWChar(pRunData->regIni);
				tstring jperuntimereg = CharToWChar(pRunData->regDat);
				tstring jperuntimewfs = CharToWChar(pRunData->wfsDat);
				#else
				tstring jperuntimeini = pRunData->regIni;
				tstring jperuntimereg = pRunData->regDat;
				tstring jperuntimewfs = pRunData->wfsDat;
				#endif
				BYTE    memreg        = pRunData->memReg;
				tstring path          = pBuild->runtimExe;
				bool    pipeonly      = pRunData->justPipeDat;
				bool    usereg        = pRunData->redirReg;
				bool    usewfs        = pRunData->redirWFS;

				jpeKeyVal jkvs[] =
				{
//					jkvBool, _T("AppReg"),        &appreg,
//					jkvBool, _T("AppWFS"),        &appwfs,
//					jkvBool, _T("ExeDir"),        &exedir,
//					jkvBool, _T("InjectOnly"),    &injectonly,
//					jkvTStr, _T("JPERuntime"),    &jperuntime,
					jkvTStr, _T("JPERuntimeIni"), &jperuntimeini,
					jkvTStr, _T("JPERuntimeReg"), &jperuntimereg,
					jkvTStr, _T("JPERuntimeWFS"), &jperuntimewfs,
//					jkvByte, _T("Logging"),       &logrun,
					jkvByte, _T("MemRegistry"),   &memreg,
//					jkvBool, _T("NoPlugins"),     &noplugins,
//					jkvTStr, _T("Params"),        &params,
					jkvTStr, _T("Path"),          &path,
					jkvBool, _T("PipeOnly"),      &pipeonly,
//					jkvBool, _T("Prompt"),        &prompt,
					jkvBool, _T("RedirReg"),      &usereg,
					jkvBool, _T("RedirWFS"),      &usewfs,
//					jkvByte, _T("RunPriority"),   &runpriority,
//					jkvBool, _T("RunScr"),        &runscr,
//					jkvTStr, _T("Runtime"),       &runtime,
//					jkvByte, _T("RunType"),       &runtype,
//					jkvTStr, _T("StartIn"),       &startin
				};

				GetIniSectVals(_T("Launch"), pBuild->pIniData, pBuild->iniSize, pBuild->launchIni.c_str(), jkvs, SIZEOF(jkvs));

				if( path.size() && path != pBuild->runtimExe )
				{
					tchar   inidir[MAX_PATH], dir[_MAX_DIR];
					_tsplit(pBuild->launchIni.c_str(), inidir, dir, NULL, NULL);
					_tcscat(inidir, dir);
					inidir[_tcslen(inidir)-1] = _T('\0');

					pBuild->runtimExe = path;
					pBuild->runtimExe = Detokenize(pBuild->runtimExe, pBuild->apppth.c_str());
					pBuild->runtimExe = PathRelPathToAbs(inidir, pBuild->runtimExe);
				}

				if( pRunData->memReg      != memreg )   pRunData->memReg      = memreg;
				if( pRunData->justPipeDat != pipeonly ) pRunData->justPipeDat = pipeonly;
				if( pRunData->redirReg    != usereg )   pRunData->redirReg    = usereg;
				if( pRunData->redirWFS    != usewfs )   pRunData->redirWFS    = usewfs;
			}
		}

		if( pBuild->runtimExe.size() )
		{
			if( !PathExists(pBuild->runtimExe.c_str()) )
			{
				if( !errID ) errID = IDS_ERRAPP;
			}
			else
			{
				DWORD btype;

				if( GetBinaryType(pBuild->runtimExe.c_str(), &btype) == FALSE )
				{
					if( !errID ) errID = IDS_ERRBIN;
				}
				else
				{
					if( btype != SCS_32BIT_BINARY )
					{
						if( !errID ) errID = IDS_ERRBIN32;
					}
				}
			}
		}
	}
	else
	{
		if( pPipeData ) delete pPipeData;
		if( pExeData )  delete pExeData;
		if( pIniData )  delete pIniData;
		if( pRegData )  delete pRegData;
	}

	return errID;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void BuildPortable(HWND hPar, LPCTSTR msgttl, portData& bldData, pipeData& npd)
{
	UINT errID = 0;

	while( true ) // an easy "skip rest of code" mechanism (a slightly better goto)
	{
		tchar   jpepth[MAX_PATH];
		_tcscpy(jpepth, gRuntime.dir.c_str());
		_tcscat(jpepth, _T("\\JPEPortable.exe"));

		if( !PathExists(jpepth) ) { errID = IDS_ERRPTH; break; }
		if( !CopyFile(jpepth, bldData.newpth.c_str(), FALSE) ) { errID = IDS_ERRPTH; break; }
		if( !PathExists(bldData.newpth.c_str()) ) { errID = IDS_ERRPTH; break; }

		eresource newres;
		bool      discard = false;
		bool      began   = newres.Begin(bldData.newpth, false);
		if(      !began )   break;

		tstring pno = newres.GetProductName();
		tstring pnn = tstring(bldData.bldfnm) + _T(" Portable");
		bool    set = pno != _T("JauntePE") && pno != _T("????????????????????????????????????????????????????????????????");

		if( !discard && pnn != pno )
		{
			#ifdef _UNICODE
			newres.ChgProductName(pnn);
			#else
			newres.ChgProductName(CharToWChar(pnn.c_str()));
			#endif
		}

		if( !discard && gProps.useAppIco )
		{
			HMODULE hModDel = LoadLibraryEx(bldData.newpth.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
			HMODULE hModChg = LoadLibraryEx(bldData.runtimExe.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
			bool    updOk1  = newres.DelIcons(hModDel);
			bool    updOk2  = newres.ChgIcon (hModChg, MAINRES3);
			discard         = !updOk1 || !updOk2;
			if( discard )   errID = IDS_ERRICON;
			FreeLibrary(hModDel);
			FreeLibrary(hModChg);
		}

		if( !discard )
		{
			bool updOk1 = newres.PackData(MAINRES1, RT_RCDATA, (void*)NULL, 0);
			bool updOk2 = newres.PackData(MAINRES3, RT_RCDATA, (void*)&npd, PIPESIZE);
//			discard     = !updOk1 || !updOk2;
//			if( discard ) errID = IDS_ERRPDPIPE;
		}

		if( !discard && gProps.storeExe )
		{
			if( bldData.hasExeDat )
				discard = !newres.PackData(1, RT_RCDATA, bldData.pExeData, bldData.exeSize);
			else
				discard = !newres.PackFile(1, bldData.runtimExe.c_str());
			if( discard ) errID = IDS_ERRPDEXE;
		}

		if( !discard && gProps.storeIni )
		{
			if( bldData.hasIniDat )
				discard = !newres.PackData(2, RT_RCDATA, bldData.pIniData, bldData.iniSize);
			else
				discard = !newres.PackFile(2, bldData.runtimIni.c_str());
			if( discard ) errID = IDS_ERRPDINI;
		}

		if( !discard && gProps.storeReg )
		{
			if( bldData.hasRegDat )
				discard = !newres.PackData(3, RT_RCDATA, bldData.pRegData, bldData.regSize);
			else
				discard = !newres.PackFile(3, bldData.runtimReg.c_str());
			if( discard ) errID = IDS_ERRPDREG;
		}

		newres.End(discard);

		if( !discard )
		{
			if( gProps.packExe && gProps.upxPath.size() && PathIsApp(gProps.upxPath.c_str()) )
				RunUPX(bldData.newpth.c_str(), true);

			if( gProps.makeBackup )
			{
				tstring    bakpth = bldData.bldpth + _T(".bak");
				DeleteFile(bakpth.c_str());
				MoveFile  (bldData.bldpth.c_str(), bakpth.c_str());
			}

			DeleteFile(bldData.bldpth.c_str());
			MoveFile  (bldData.newpth.c_str(), bldData.bldpth.c_str());

			if( gProps.renameExe )
			{
			}
		}

		break;
	}

	MessageBox(hPar, LoadText(errID ? errID : IDS_ERRNONE).c_str(), msgttl, MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int CALLBACK BrowseToFolderCB(HWND hWnd, UINT uMsg, LPARAM lParam, LPARAM pData)
{
	switch( uMsg )
	{
	case BFFM_INITIALIZED:
		{
			if( pData )
				SendMessage(hWnd, BFFM_SETSELECTION, TRUE, pData);
		}
		break;
	}

	return 0;
}

// ----------------------------------------------------------------------------
bool BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, LPTSTR folder)
{
	tchar      displayName[MAX_PATH];
	BROWSEINFO bi  = { hWnd, NULL, displayName, prompt, BIF_RETURNONLYFSDIRS, BrowseToFolderCB, (LPARAM)start, 0 };
	bool       ret = false;

	LPITEMIDLIST pIDL = SHBrowseForFolder(&bi);

	if( pIDL )
	{
		SHGetPathFromIDList(pIDL, folder);

		IMalloc* pMalloc;
		SHGetMalloc(&pMalloc);
		pMalloc->Free(pIDL);
		pMalloc->Release();

		ret = true;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring Detokenize(tstring& str, LPCTSTR app)
{
	return Tokenize(str, app, false);
}

// ----------------------------------------------------------------------------
tstring Tokenize(tstring& str, LPCTSTR app, bool tokenize)
{
	tchar prg[ MAX_PATH],  sys[ MAX_PATH], win[ MAX_PATH];
	tchar drv[_MAX_DRIVE], dir[_MAX_DIR],  fnm[_MAX_FNAME], adir[MAX_PATH];

	if( app )
	{
		_tsplitpath(app, drv, dir, fnm, NULL);
		_sntprintf(adir, SIZEOF(adir), _T("%s%s"), drv, dir);
		adir[_tcslen(adir)-1] = _T('\0'); // get rid of trailing slash
	}

	SHGetSpecialFolderPath(NULL, prg, CSIDL_PROGRAM_FILES, FALSE);
	GetSystemDirectory (sys, SIZEOF(sys));
	GetWindowsDirectory(win, SIZEOF(win));

	LPCTSTR tokens[] = { _T("%ProgramFiles%"), _T("%System%"), _T("%Windows%"), _T("%appdrive%"), _T("%appdir%"), _T("%appname%") };
	LPCTSTR values[] = { prg,                  sys,            win,             drv,              adir,           fnm };
	int     numtok   =   SIZEOF(tokens) - (app ? 0 : 3);

	for( int t = 0; t < SIZEOF(tokens); t++ )
	{
		int  l = tstring::npos;

		if( tokenize )
		{
			if( (l = str.find(values[t])) != tstring::npos )
				str.replace(l, _tcslen(values[t]), tokens[t]);
		}
		else
		{
			if( (l = str.find(tokens[t])) != tstring::npos )
				str.replace(l, _tcslen(tokens[t]), values[t]);
		}
	}

	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetDlgCtlMode(HWND hDlg, UINT ctlID, bool enable)
{
	EnableWindow(GetDlgItem(hDlg, ctlID), enable ? TRUE : FALSE);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int ErrorMsg(HWND hWnd, LPCTSTR app, int errID)
{
	tstring errMsg = LoadText(errID);
	return  ErrorMsg(hWnd, app, errMsg.c_str());
}

// ----------------------------------------------------------------------------
int ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR errMsg)
{
	LPTSTR  buf;
	DWORD   err = GetLastError();
	tstring msg = LoadText(IDS_ERROR1);
	tstring ttl = tstring(app) + LoadText(IDS_ERRTTL);

	if( errMsg )
		msg += LoadText(IDS_ERROR2) + errMsg + _T("\"");

	msg += _T(":\n\n");

	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				  NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&buf, 0, NULL);

	msg += buf;

	MessageBox(hWnd, msg.c_str(), ttl.c_str(), MB_OK | MB_ICONINFORMATION);

	LocalFree(buf);
	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring GetDlgCtlText(HWND hDlg, int ctlID)
{
	return GetWindowText(GetDlgItem(hDlg, ctlID));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, keyvals& kvs)
{
	kvs.clear();

	tstrings keys, vals;
	GetIniSectVals(sect, pIni, nIni, iniPath, keys, vals);

	for( size_t k = 0; k < keys.size(); k++ )
		kvs.insert(keyvalVT(keys[k], vals[k]));
}

// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, jpeKeyVal* jkvs, int njkvs)
{
	tstrings                                  keys, vals;
	GetIniSectVals(sect, pIni, nIni, iniPath, keys, vals);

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
void GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings& keys, tstrings& vals)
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
			#ifdef _UNICODE
			astring asect = WCharToChar(sect);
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
						keys.push_back(CharToWChar(text+b));
						vals.push_back(CharToWChar(eq  +1));
						#else
						keys.push_back(text+b);
						vals.push_back(eq  +1);
						#endif
					}

					b += l + 2;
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
		res   = GetPrivateProfileSection(sect, data, size, iniPath);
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
// ----------------------------------------------------------------------------
tstring GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR titleID, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly)
{
	OPENFILENAME ofn;
	#define      FSIZE          MAX_PATH*16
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
		_sntprintf(filter+_tcslen(filter), SIZEOF(filter)-_tcslen(filter), _T("%s (*.%s)%s*.%s%s%s"),
				   extID[e], ext[e], filterToken, ext[e], filterToken,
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

//#ifdef _WIN2K
//	ofn.lStructSize     = OSVersion() >= osWin2K ? sizeof(ofn) : OPENFILENAME_SIZE_VERSION_400;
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
	ofn.lpstrTitle      = titleID;

	ofn.Flags           = OFN_ENABLEHOOK    | OFN_ENABLESIZING     | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	ofn.Flags          |= multiple          ? OFN_ALLOWMULTISELECT : 0;
#ifdef _WIN2K
	ofn.Flags          |= OFN_DONTADDTORECENT;
#endif

//	ofn.lpfnHook        = GetFNHookProc;
	ofn.lpfnHook        = NULL;

	if( readOnly ) ofn.Flags |= OFN_HIDEREADONLY;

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
				path =  file;
			}
			else
			{
				while( *p )
				{
					if( path.size() ) path += _T(" ");

					path +=  tstring(_T("\"")) + file + _T("\\") + p + _T("\"");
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
tstring GetWindowText(HWND hWnd)
{
	int     size = GetWindowTextLength(hWnd);
	tchar*  text = new tchar[size+2];
	tstring str;

	if( ::GetWindowText(hWnd, text, size+1) ) str = text;
	delete [] text;

	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsNTBased()
{
	OSVERSIONINFO vi = { sizeof(vi) };
	GetVersionEx(&vi);
	return (vi.dwPlatformId == VER_PLATFORM_WIN32_NT) ||
		   (vi.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS && vi.dwMajorVersion >= 5);
}

// ----------------------------------------------------------------------------
bool Is2KPlus()
{
	OSVERSIONINFO vi = { sizeof(vi) };
	GetVersionEx(&vi);
	return (vi.dwMajorVersion >= 5);
}

// ----------------------------------------------------------------------------
bool IsXPPlus()
{
	OSVERSIONINFO vi = { sizeof(vi) };
	GetVersionEx(&vi);
	return (vi.dwMajorVersion >  5) ||
		   (vi.dwMajorVersion == 5  && vi.dwMinorVersion > 0);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring ConvText(ctstring& txt, ctstring* sis, ctstring* sos, int cnt)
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
tstring LoadText(UINT tid)
{
	tstring ret;
	tchar   nbr[16];
	_itot  (tid, nbr, 10);

	keyvalIt it = gStrings.find(nbr);

	if( it != gStrings.end() )
		ret = it->second;
	else
	{
		const int len = 32767;
		tchar*    str = new tchar[len+1];
		*str          = _T('\0');
		bool      ok1 = LoadString(GetModuleHandle(NULL), tid, str, len) > 0;
		ret           = str;
		delete []       str;
	}

	return LoadText(ret.c_str());
}

// ----------------------------------------------------------------------------
tstring LoadText(LPCTSTR txt)
{
	static ctstring  sis[] = { _T("\\n"), _T("\\N"), _T("\\r"), _T("\\R") };
	static ctstring  sos[] = { _T("\n"),  _T("\n"),  _T("\r"),  _T("\r")  };
	static const int cnt   =   SIZEOF(sis);

	tstring  ret = ConvText(txt, sos, sis, cnt);
	keyvalIt it  = gLocales.find(ret);

	if( it != gLocales.end() )
		ret = it->second;

	return ConvText(ret, sis, sos, cnt);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring PathAbsToRelDir(ctstring& iniFile, ctstring& absDir)
{
	tchar  relpath[MAX_PATH] = _T("");
	if( !PathRelativePathTo(relpath, iniFile.c_str(), 0, absDir.c_str(), FILE_ATTRIBUTE_DIRECTORY) )
		_tcscpy(relpath, absDir.c_str());
	return relpath;
}

// ----------------------------------------------------------------------------
tstring PathAbsToRelFile(ctstring& iniFile, ctstring& absFile)
{
	tchar  relpath[MAX_PATH] = _T("");
	if( !PathRelativePathTo(relpath, iniFile.c_str(), 0, absFile.c_str(), 0) )
		_tcscpy(relpath, absFile.c_str());
	return relpath;
}

// ----------------------------------------------------------------------------
tstring PathRelPathToAbs(ctstring& absDir, ctstring& relPath)
{
	tchar* file;
	tchar  curdir[MAX_PATH], abspath[MAX_PATH] = _T("");

	GetCurrentDirectory(SIZEOF(curdir), curdir);
	SetCurrentDirectory(absDir.c_str());
	GetFullPathName(relPath.c_str(), SIZEOF(abspath), abspath, &file);
	SetCurrentDirectory(curdir);

	return abspath;
}

// ----------------------------------------------------------------------------
bool PathExists(LPCTSTR path)
{
	return GetFileAttributes(path) != 0xFFFFFFFF;
}

// ----------------------------------------------------------------------------
bool PathIsApp(LPCTSTR path)
{
	DWORD  type;
	return GetBinaryType(path, &type) && type == SCS_32BIT_BINARY;
}

// ----------------------------------------------------------------------------
bool PathIsDir(LPCTSTR path)
{
	DWORD   attrs  = GetFileAttributes(path);
	return (attrs != 0xFFFFFFFF) && ((attrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring CharToWChar(LPCSTR astr)
{
	int     len  = strlen(astr);
	wchar*  wstr = new wchar[len+2];
	for( int c   = 0; c <   len+1; c++ )
		wstr[c]  = (wchar)astr[c];
	wstring ret  = wstr;
	delete  []     wstr;
	return  ret;
}

// ----------------------------------------------------------------------------
astring WCharToChar(LPCWSTR wstr)
{
	int     len  = wcslen(wstr);
	char*   astr = new char[len+2];
	for( int c   = 0; c <   len+1; c++ )
		astr[c]  = (char)wstr[c];
	astring ret  = astr;
	delete  []     astr;
	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dialog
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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Hook(int thread, bool on, HWND hWnd, HICON hIconSm, HICON hIconLg)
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
void Init(HWND hDlg)
{
	RECT pr, cr, sr;
	HWND hPar = IsWindow(ghWnd) ? ghWnd : GetDesktopWindow();

	GetWindowRect(hPar, &pr);
	GetWindowRect(hDlg, &cr);

	int w  = cr.right  - cr.left;
	int h  = cr.bottom - cr.top;
	int x  = pr.left   + ((pr.right  - pr.left) - w)/2;
	int y  = pr.top    + ((pr.bottom - pr.top ) - h)/2;

	MONITORINFO mi   = { sizeof(mi) };
	HMONITOR    hMon =   MonitorFromWindow(hPar, MONITOR_DEFAULTTONEAREST);

	if( hMon && GetMonitorInfo(hMon, &mi) )
	{
		sr = mi.rcMonitor;
	}
	else
	{
		sr.left   = sr.top = 0;
		sr.right  = GetSystemMetrics(SM_CXSCREEN);
		sr.bottom = GetSystemMetrics(SM_CYSCREEN);
	}

	if( x   < sr.left   ) x = sr.left;
	if( y   < sr.top    ) y = sr.top;
	if( x+w > sr.right  ) x = sr.right  - w - 1;
	if( y+h > sr.bottom ) x = sr.bottom - h - 1;

	SetWindowPos(hDlg, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

	SendMessage (hDlg, WM_SETICON, ICON_SMALL, (LPARAM)ghIconSm);
	SendMessage (hDlg, WM_SETICON, ICON_BIG,   (LPARAM)ghIconLg);

	HWND   hChild = GetWindow(hDlg, GW_CHILD);
	while( hChild )
	{
		SetWindowText(hChild);
		hChild = GetWindow(hChild, GW_HWNDNEXT);
	}
}

// ----------------------------------------------------------------------------
void Quit(HWND hDlg)
{
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK CallWndProc(int nCode, WPARAM wParam, LPARAM lParam)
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
				}
			}

			return CallNextHookEx(ghCWHook[t], nCode, wParam, lParam);
		}
	}

	return 0;
}

// ----------------------------------------------------------------------------
void SetIcon(HWND hDlg, UINT icoID)
{
	static  int    szs[] = { SM_CXSMICON, SM_CXICON };
	static  WPARAM wps[] = { ICON_SMALL,  ICON_BIG  };
	static  HICON  his[] = { NULL,        NULL      };
	HMODULE hMod         =   GetModuleHandle(NULL);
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
bool BtnCheck(HWND hDlg, UINT ctlID)
{
	UINT    state = IsDlgButtonChecked(hDlg, ctlID);
	bool    check = state == BST_CHECKED || state == BST_INDETERMINATE;
	tstring prop2 = gRuntime.appname + _T("BtnCheck2");
	tstring prop3 = gRuntime.appname + _T("BtnCheck3");

	bool*   pBool = (bool*)GetProp(GetDlgItem(hDlg, ctlID), prop2.c_str());
	if(     pBool ) *pBool = check;

	BYTE*   pByte = (BYTE*)GetProp(GetDlgItem(hDlg, ctlID), prop3.c_str());
	if(     pByte ) *pByte = check ? (state == BST_INDETERMINATE ? 2 : 1) : 0;

	return  check;
}

// ----------------------------------------------------------------------------
void BtnCheck(HWND hDlg, UINT ctlID, bool* check)
{
	tstring prop2 = gRuntime.appname + _T("BtnCheck2");
	SetProp(GetDlgItem(hDlg, ctlID), prop2.c_str(), check);
	CheckDlgButton(hDlg, ctlID, *check ? BST_CHECKED : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void BtnCheck(HWND hDlg, UINT ctlID, BYTE* check)
{
	tstring prop3 = gRuntime.appname + _T("BtnCheck3");
	SetProp(GetDlgItem(hDlg, ctlID), prop3.c_str(), check);
	CheckDlgButton(hDlg, ctlID, *check ? (*check == 2 ? BST_INDETERMINATE : BST_CHECKED) : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void SetTabVS(HWND hDlg)
{
	if( IsXPPlus() && IsAppThemed() )
		EnableThemeDialogTexture(hDlg, ETDT_ENABLETAB);
}

}; // dialog namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace md5
{
#include "md5.h"

// ----------------------------------------------------------------------------
tstring CalcMD5(ctstring& fname, bool check)
{
	tstring ret;
	FILE*   file = fname.size() ? _tfopen(fname.c_str(), _T("rb")) : NULL;
	if(    !file ) return ret;

	DWORD   size;
	BYTE*   buff;

	fseek (file, 0, SEEK_END);
	size = ftell(file);
	buff = new BYTE[size];
	fseek (file, 0, SEEK_SET);
	fread (buff, size, 1, file);
	fclose(file);

	md5_state_t state;
	md5_byte_t  digest[16];

	md5_init  (&state);
	md5_append(&state, (const md5_byte_t*)buff, check ? size-16 : size);
	md5_finish(&state, digest);

	tchar str[33];

	for( int b = 0; b < 16; b++ )
		_sntprintf(str+b*2, SIZEOF(str)-b*2, _T("%2.2X"), *(digest+b));

	ret = str;

	if( check )
	{
		for( int b = 0; b < 16; b++ )
		{
			if( *(digest+b) != *(buff+size-16+b) )
			{
				ret = _T("");
				break;
			}
		}
	}

	delete [] buff;

	return ret;
}

}; // md5 namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace help
{

// ----------------------------------------------------------------------------
BOOL GetHelp(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	HELPINFO* pHI = (HELPINFO*)lParam;
	tstring   msg;

	if( pHI )
	{
		switch( pHI->iContextType )
		{
		case HELPINFO_WINDOW:
			{
				HWND hCtl = (HWND)pHI->hItemHandle;

				if( hCtl )
				{
					msg           = GetWindowText(hCtl);
					tstring sProp = gRuntime.appname + _T("WndTxt");
					int     index = (int)GetProp(hCtl, sProp.c_str());

					if( index )
					{
						msg       = gWndTxts[index-1];
						keyvalIt it = gHelpers.find(msg);

						if( it != gHelpers.end() )
							msg = it->second;
//						ErrorMsg(GetParent(hCtl), NULL, msg.c_str(), false, 0);
						tstring ttl = gRuntime.appname;
						MessageBox(GetParent(hCtl), msg.c_str(), ttl.c_str(), MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
					}
				}
			}
			break;

		case HELPINFO_MENUITEM:
			{
			}
			break;
		}
	}

	return TRUE;
}

}; // help namespace

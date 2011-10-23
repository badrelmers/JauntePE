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
#include "main.h"
#include "frameWork.h"
#include "eresource.h"
#include "registry.h"
#include "syncDirs.h"
#include "graphics.h"
#include "listView.h"
#include "version.h"
#include "msgDlg.h"
#include "config.h"
#include "dialog.h"
#include "locale.h"
#include "string.h"
#include "shell.h"
#include "path.h"
#include "help.h"
#include "msiX.h"
#include "zip.h"

#include "pkgEdit.h"
#include "pkgMake.h"
#include "resource.h"
//#include "discovery.h"

#include <shlobj.h>
#include "commctrlx.h"

#ifdef _MSC_VER
#include <crtdbg.h>

#pragma  comment(lib,    "comctl32")
#pragma  comment(lib,    "comdlg32")
#pragma  comment(lib,    "ole32")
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
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void     LoadProps(props& _props, bool all);
void     StorProps(props& _props);

HFONT    GetGUIFont();
HFONT    GetMsgBoxFont();
void     SetTextModeText(ctstring& textMode, ctstring& locale, bool apply);

HDWP     BegWindowPos(int   nw);
bool     EndWindowPos(HDWP& hDWP);
HDWP     SetWindowPos(HDWP& hDWP, HWND hWnd, HWND hAft, int x, int y, int w, int h, UINT flags);

BOOL     CALLBACK MainNewDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
DWORD    WINAPI   PFSDirChngsFunc(LPVOID pParam);
DWORD    WINAPI   PorRegChngsFunc(LPVOID pParam);

props    gProps;
runtime  gRuntime;
tstrings gWndTxts;
keyvals  gStrings;
keyvals  gLocales;
keyvals  gHelpers;
HANDLE   ghPFSDirChgs = NULL;
HANDLE   ghRegDirChgs = NULL;

//#define _MINHOOKTEST
#ifndef _MINHOOKTEST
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
#ifdef _DEBUGCHK
//	_CrtSetDbgFlag(_CRTDBG_LEAK_CHECK_DF | _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG));
	_CrtMemState s1, s2, s3;
	_CrtMemCheckpoint(&s1);
#endif

	INITCOMMONCONTROLSEX  icc = { sizeof(icc), ICC_COOL_CLASSES | ICC_WIN95_CLASSES };
	InitCommonControlsEx(&icc);
	CoInitialize(0);

//	Test();

	tchar modpth[MAX_PATH], moddrv[_MAX_DRIVE], moddir[_MAX_DIR], modfnm[_MAX_FNAME], modext[_MAX_EXT];

	GetModuleFileName(NULL, modpth, SIZEOF(modpth));

	string::split(modpth, moddrv, moddir, modfnm, modext);

	gRuntime.hModule   =  GetModuleHandle(NULL);
	gRuntime.appname   =  JPEAPPNM;
	gRuntime.hFont     =  NULL;
	gRuntime.hFntApps  =  NULL;
	gRuntime.hFntCfgs  =  NULL;
	gRuntime.hFntLogC  =  NULL;
	gRuntime.hFntMsgs  =  NULL;
	gRuntime.cfRegDrop =  RegisterClipboardFormat(JPEAPPNM _T("_CBFormat"));
	gRuntime.norefresh =  false;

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
	_tcscat(cdir, PATHSEP);
	string::split(cdir, moddrv, moddir, NULL, NULL);
#endif

	moddir[_tcslen(moddir)-1] = _T('\0');

	gRuntime.dir     = tstring(moddrv) + moddir;
	gRuntime.profile = gRuntime.dir    + PATHSEP + _T("Toolbox") + PATHSEP +  gRuntime.profIni;

	gRuntime.wrkpath = gRuntime.dir    + PATHSEP + _T("Toolbox") + PATHSEP + _T("Quickie");

#ifdef _DEBUG
	gProps.locale    = locale::GetLocale(MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH));
#else
	gProps.locale    = locale::GetLocale();
#endif

	SetCurrentDirectory(gRuntime.dir.c_str());

	LoadProps(gProps, true);

//	gRuntime.hFont    = GetGUIFont();
	gRuntime.hFntMsgs = GetMsgBoxFont();

	MSG    msg;
	BYTE*  pTmplt  = (BYTE*)dlg::Load (gRuntime.hModule, IDD_MAIN_NEW, gRuntime.hFont);
	HWND   hDlg    =  pTmplt ? CreateDialogIndirectParam(gRuntime.hModule, (LPCDLGTEMPLATE)pTmplt,        (HWND)NULL, MainNewDlgProc, (LPARAM)NULL) :
							   CreateDialogParam        (gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_NEW), (HWND)NULL, MainNewDlgProc, (LPARAM)NULL);
	HACCEL hAccel  =  LoadAccelerators(gRuntime.hModule, MAKEINTRESOURCE(IDR_ACCEL));

	if( pTmplt )
		GlobalFree((HGLOBAL)pTmplt);

	if( hDlg )
	{
		DWORD tid;
		bool  xlate;
		HWND  hFocus;

		SetWindowLong(hDlg, GWL_USERDATA, JPE_USER_DATA);

		ghPFSDirChgs = CreateEvent(NULL, TRUE, FALSE, JPEAPPNM _T("PFSDirChgs"));
		ghRegDirChgs = CreateEvent(NULL, TRUE, FALSE, JPEAPPNM _T("RegDirChgs"));

		CloseHandle(CreateThread(NULL, 0, PFSDirChngsFunc, hDlg, 0, &tid));
		CloseHandle(CreateThread(NULL, 0, PorRegChngsFunc, hDlg, 0, &tid));

		while( GetMessage(&msg, (HWND)NULL, (UINT)NULL, (UINT)NULL) )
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

		CloseHandle(ghRegDirChgs);
		CloseHandle(ghPFSDirChgs);
	}

	CloseHandle(hMutex);
	StorProps(gProps);

#ifdef _DEBUGCHK
//	_CrtDumpMemoryLeaks();
	_CrtMemCheckpoint(&s2);

	if( _CrtMemDifference(&s3, &s1, &s2) )
	{
		_RPT0(_CRT_WARN, "\n\nCrt Memory Dump Stats\n\n");
		_CrtMemDumpStatistics(&s3);
		_RPT0(_CRT_WARN, "\n\n");
	}
#endif
	return 0;
}

#else // _MINHOOKTEST

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "MinHook.h"
#ifdef _DEBUG
#pragma comment(lib, "MinHook32d.lib")
#else
#pragma comment(lib, "MinHook32.lib")
#endif

typedef DWORD (WINAPI *GETFULLPATHNAMEW)(LPCWSTR, DWORD, LPWSTR, LPWSTR*);
GETFULLPATHNAMEW   gotoGetFullPathNameW = NULL;
DWORD WINAPI       hookGetFullPathNameW (LPCWSTR lpFileName, DWORD nBufferLength, LPWSTR lpBuffer, LPWSTR* lpFilePart)
{
	MessageBoxW(0, L"GetFullPathNameW hook", L"Hook Test", MB_OK);
	return gotoGetFullPathNameW(lpFileName, nBufferLength, lpBuffer, lpFilePart);
}

int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR  cmdLine, int showCmd)
{
	BYTE pAPIF[] =
	{
		0xeb, 0xf2,
		0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
		0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
		0xeb, 0x06,
		0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
		0xff, 0x25, 0x5a, 0x6b, 0x08, 0x00,
		0x83, 0xfa, 0x0b,
		0x0f, 0x87, 0x50, 0xe6, 0x01, 0x00,
		0x8b, 0xc2,
		0x48, 0x8d, 0x15, 0x60, 0x97, 0xfe, 0xff,
		0x8b, 0x8c, 0x82, 0x80, 0x35, 0x02, 0x00,
		0x48, 0x03, 0xca,
		0xff, 0xe1,
		0x41, 0xf6, 0xc2, 0x02,
		0x0f, 0x85, 0xf8, 0xa1, 0x00, 0x00,
		0x41, 0xb9, 0x5e, 0x06, 0x00, 0x00,
		0x41, 0x8b, 0xc1,
		0xc3
	};

	DWORD                                                              oldProtect;
	if( !VirtualProtect(pAPIF, sizeof(pAPIF), PAGE_EXECUTE_READWRITE, &oldProtect) )
		return 1;

	if( MH_Initialize(16) != MH_OK )
		return 2;

	DWORD rc  = MH_CreateHook(false, (void*)pAPIF, (void*)hookGetFullPathNameW, (void**)&gotoGetFullPathNameW);
	if(   rc != MH_OK )
		return 3;

	if( MH_EnableHooks() != MH_OK )
		return 4;

	WCHAR path[1024], *file = NULL;
	DWORD len = GetFullPathNameW(L"MYFILE", 1024, path, &file);

	MessageBoxW(0, path, L"GetFullPathNameW Returned Path", MB_OK);

	return 0;
}

#endif // _MINHOOKTEST

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadProps(props& _props, bool all)
{
	if( path::Exists(gRuntime.profile) )
	{
		props   loaded    = _props;
		LPCTSTR profile   = gRuntime.profile.c_str();

		jpeKeyVal jkvgs[] = // general
		{
			jkvTStr,  _T("TextMode"),        &loaded.textMode,
			jkvTStr,  _T("HTMLPath"),        &loaded.htmPath,
			jkvTStr,  _T("Locale"),          &loaded.locale,
			jkvBool,  _T("OneClick"),        &loaded.oneclick,
			jkvBool,  _T("CntTree"),         &loaded.cnttree,
			jkvBool,  _T("UseAdvanced"),     &loaded.useadvs,
		};
		jpeKeyVal jkvqs[] = // quickie
		{
			jkvTStr,  _T("Config"),          &loaded.config,
		};
		jpeKeyVal jkvps[] = // pfs view
		{
			jkvDword, _T("Type"),            &loaded.pfsview,
			jkvBool,  _T("ShowVirts"),       &loaded.cntvirt,
		};
		jpeKeyVal jkvrs[] = // reg view
		{
			jkvDword, _T("Type"),            &loaded.regview,
		};
		jpeKeyVal jkvss[] = // stop showing msg prompts
		{
			jkvBool,  _T("FileOpenDSynchd"), &loaded.noshowFODS,
			jkvBool,  _T("FileOpenInPlace"), &loaded.noshowFOIP,
			jkvBool,  _T("InstallMSI"),      &loaded.noshowIMSI,
		};

		main::GetIniSectVals(_T("GeneralSettings"), NULL, 0, profile, jkvgs, SIZEOF(jkvgs));
		main::GetIniSectVals(_T("QuickieSettings"), NULL, 0, profile, jkvqs, SIZEOF(jkvqs));
		main::GetIniSectVals(_T("PFSView"),         NULL, 0, profile, jkvps, SIZEOF(jkvps));
		main::GetIniSectVals(_T("RegView"),         NULL, 0, profile, jkvrs, SIZEOF(jkvrs));
		main::GetIniSectVals(_T("StopShowing"),     NULL, 0, profile, jkvss, SIZEOF(jkvss));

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
				bool    dsynchd = vals[r].find(TAGDSYNCHD) == 0;
				bool    inplace = vals[r].find(TAGINPLACE) == 0;
				tstring path    = dsynchd ? vals[r].substr(SIZEOF(TAGDSYNCHD)-1) :
								 (inplace ? vals[r].substr(SIZEOF(TAGINPLACE)-1) : vals[r]);

				path = path::RelPathToAbs(gRuntime.dir, path);

				if( dsynchd )
					path = TAGDSYNCHD + path;
				if( inplace )
					path = TAGINPLACE + path;

				loaded.recents.push_back(path);
			}
		}

		_props = loaded;
	}
}

// ----------------------------------------------------------------------------
void StorProps(props& _props)
{
/*	LPCTSTR yes        = _T("1");
	LPCTSTR no         = _T("0");
	tstring oneclick   = _props.oneclick   ? yes : no;
	tstring cnttree    = _props.cnttree    ? yes : no;
	tstring cntvirt    = _props.cntvirt    ? yes : no;
	tstring useadvs    = _props.useadvs    ? yes : no;
	tstring pfsview    =  string::totstr((ulong)_props.pfsview);
	tstring regview    =  string::totstr((ulong)_props.regview);
	tstring noshowFODS = _props.noshowFODS ? yes : no;
	tstring noshowFOIP = _props.noshowFOIP ? yes : no;
	tstring noshowIMSI = _props.noshowIMSI ? yes : no;*/

	WritePrivateProfile(_T("GeneralSettings"), _T("Locale"),          _props.locale,     gRuntime.profile);
	WritePrivateProfile(_T("GeneralSettings"), _T("OneClick"),        _props.oneclick,   gRuntime.profile);
	WritePrivateProfile(_T("GeneralSettings"), _T("CntTree"),         _props.cnttree,    gRuntime.profile);
	WritePrivateProfile(_T("GeneralSettings"), _T("UseAdvanced"),     _props.useadvs,    gRuntime.profile);
	WritePrivateProfile(_T("PFSView"),         _T("Type"),       (int)_props.pfsview,    gRuntime.profile);
	WritePrivateProfile(_T("PFSView"),         _T("ShowVirts"),       _props.cntvirt,    gRuntime.profile);
	WritePrivateProfile(_T("RegView"),         _T("Type"),       (int)_props.regview,    gRuntime.profile);
	WritePrivateProfile(_T("StopShowing"),     _T("FileOpenDSynchd"), _props.noshowFODS, gRuntime.profile);
	WritePrivateProfile(_T("StopShowing"),     _T("FileOpenInPlace"), _props.noshowFOIP, gRuntime.profile);
	WritePrivateProfile(_T("StopShowing"),     _T("InstallMSI"),      _props.noshowIMSI, gRuntime.profile);

//	WritePrivateProfile(_T("Recents"),         (LPCTSTR)NULL,         (LPCTSTR)NULL,     gRuntime.profile); // clear the list first
	{
		tstrings                                                               keys, vals;
		main::GetIniSectVals(_T("Recents"), NULL, 0, gRuntime.profile.c_str(), keys, vals);
		for( int r = (int)keys.size()-1; r >= 0; r-- )
			WritePrivateProfile(_T("Recents"), keys[r].c_str(), (LPCTSTR)NULL, gRuntime.profile);
	}

	for( size_t r = 0; r < _props.recents.size(); r++ )
	{
		tstring pini    =  gRuntime.dir + PATHSEP + _T("dummy");
		bool    dsynchd = _props.recents[r].find(TAGDSYNCHD) == 0;
		bool    inplace = _props.recents[r].find(TAGINPLACE) == 0;
		tstring path    =  dsynchd ? _props.recents[r].substr(SIZEOF(TAGDSYNCHD)-1) :
						  (inplace ? _props.recents[r].substr(SIZEOF(TAGINPLACE)-1) : _props.recents[r]);
		path            =  path::AbsToRelDir(pini, path);
		tstring pkey    =  string::totstr((int)r+1);

		if( dsynchd )
			path = TAGDSYNCHD + path;
		if( inplace )
			path = TAGINPLACE + path;

		WritePrivateProfile(_T("Recents"), pkey.c_str(), path, gRuntime.profile);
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
			tstring     jpedir = gRuntime.wrkpath + JPESHPTH;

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
// ----------------------------------------------------------------------------
void    MainInit(HWND hDlg);
BOOL    MainCommand(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl);
BOOL    MainNotify(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL    MainNotifyApps(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL    MainNotifyContTree(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL    MainNotifyRegistry(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);
BOOL    MainNotifySettings(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH);

void    AddAppsList(HWND hDlg, ctstring& path, int group, ctstring& cbld);
void    AddRecent(ctstring& path, bool dsynchd, bool inplace);
void    ChgLauncher(ctstring& jplfrpath, ctstring& jpltopath, ctstring& appexpath, ctstring& name, bool install, bool nooverride);
void    ChgLauncherName(ctstring& launchpath, ctstring& name, bool namechk);
void    ClearWFSLists();
void    ContentsLockBeg();
void    ContentsLockEnd();
void    ContentsDirSet(ctstring& path);
void    ContentsRegSet(HKEY  hKey, ctstring& path);
bool    MergeCfg(ctstring& fromCfg, ctstring& toCfg, ctstring& comboSect);
void    RemoveRecent(ctstring& path, bool dsynchd, bool inplace);
bool    RunAppWatch(runAppData& rad);
bool    RunAppWatchJob(HWND hMain, HWND hMsg, ctstring& launch, ctstring& parms, bool unpkgd, const bool& quit, int& rc, DWORD& le);
void    SelApp(HWND hDlg, int item);
void    SetCfgsListPackage (HWND hDlg, HWND hCfgs);
void    SetCfgsListLauncher(HWND hDlg, HWND hCfgs, HWND hApps);
void    SetCfgsListContents(HWND hDlg, HWND hCPFS, bool updpaths);
void    SetCfgsListRegistry(HWND hDlg, HWND hCReg, bool updpaths, bool updonly);
void    SetCfgsListLogging (HWND hDlg, HWND hLogC);
int     SetCfgsListLine(HWND hCfgs, LVITEM& lvi, LPCTSTR col1, LPCTSTR col2, LPARAM lParam, bool tabbed, bool wrap1);
void    SetContentPathsPFS(HWND hTree, HWND hPick, HTREEITEM hRoot, ctstring& jpedir, ctstring& curdir, ctstring& dir, tstring& curr);
void    SetContentPathsReg(HWND hTree, HWND hPick, HTREEITEM hRoot, HKEY hBase, HKEY hCur, ctstring& curkey, HKEY hKey, LPCTSTR subKey, ctstring& keyname, ctstring& keypath, tstring& curr);
void    SetHelpText(HWND hDlg, int id);
void    SetRecentsMenu(HMENU hPopup);
void    SortContents(HWND hList, int column, bool pfs);
void    TabSwitch(HWND hDlg);

// ----------------------------------------------------------------------------
DWORD   WINAPI   RunAppWatchFunc(LPVOID pParam);

LRESULT CALLBACK AppsListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK ContTreeWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RegrListWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void    CALLBACK RenameTimerProc(HWND hWnd, UINT uMsg, UINT   event,  DWORD  time);
BOOL    CALLBACK RunAppDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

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
			if( gRuntime.hFont )
				DeleteObject(gRuntime.hFont);
			if( gRuntime.hFntApps )
				DeleteObject(gRuntime.hFntApps);
			if( gRuntime.hFntCfgs )
				DeleteObject(gRuntime.hFntCfgs);
			if( gRuntime.hFntLogC )
				DeleteObject(gRuntime.hFntLogC);
			if( gRuntime.hFntMsgs )
				DeleteObject(gRuntime.hFntMsgs);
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

	case WM_SIZE:
		{
			static bool first  =   true;
			static uint ids[]  = { IDC_APPS, IDC_HELPFRAME, IDC_HELPTXT, IDC_TABS, IDC_SETTINGS, IDC_CONTTREE, IDC_CONTLIST, IDC_CONTBTNS, IDC_CONTENTS, IDC_REGISTRY, IDC_LOGCONTS };
			static bool cls[]  = { false,    false,         false,       false,    false,        false,        false,        true,         false,        false,        false };
			static bool cts[]  = { false,    true,          true,        false,    false,        false,        false,        false,        false,        false,        false };
			static bool cws[]  = { false,    true,          true,        true,     true,         false,        true,         false,        true,         true,         true  };
			static bool chs[]  = { true,     false,         false,       true,     true,         true,         false,        false,        true,         true,         true  };
			static bool hws[]  = { false,    true,          false,       false,    false,        false,        false,        false,        false,        false,        false };
			const  int  nctrls =   SIZEOF(ids);

			static RECT rmain, crs[nctrls];
			static HWND hCtrls[nctrls];

			if( wParam == SIZE_MINIMIZED ) break;

			if( first )
			{
				first  =  false;
				GetClientRect(hDlg, &rmain);

				for( int c = 0; c < nctrls; c++ )
				{
					hCtrls[c]      = GetDlgItem(hDlg, ids[c]);
					GetWindowRect(hCtrls[c],         &crs[c]);
					MapWindowPoints(0, hDlg, (POINT*)&crs[c], 2);
					crs[c].right  -= crs[c].left; // width
					crs[c].bottom -= crs[c].top;  // height
				}
				break;
			}

			RECT cr;
			HWND hSBar =  GetDlgItem(hDlg, IDC_STATUSBAR);
			int  nw    = (int)LOWORD(lParam);
			int  nh    = (int)HIWORD(lParam);
			int  dw    =  nw - rmain.right;
			int  dh    =  nh - rmain.bottom;

			SendMessage(hSBar, uMsg, wParam,  lParam);

			for( int c = 0; c < nctrls; c++ )
			{
				if( hws[c] )
					ShowWindow(hCtrls[c], SW_HIDE);
			}

			HDWP hDWP = BegWindowPos(nctrls);

			for( int c = 0; c < nctrls; c++ )
			{
				cr = crs[c];
				if(  cls[c] ) cr.left   += dw;
				if(  cts[c] ) cr.top    += dh;
				if(  cws[c] ) cr.right  += dw;
				if(  chs[c] ) cr.bottom += dh;

				hDWP = SetWindowPos(hDWP, hCtrls[c], 0, cr.left, cr.top, cr.right, cr.bottom, SWP_NOZORDER);
			}

			EndWindowPos(hDWP);

			for( int c = 0; c < nctrls; c++ )
			{
				if( hws[c] )
					ShowWindow(hCtrls[c], SW_SHOW);
			}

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
			ret = MainCommand(hDlg, HIWORD(wParam), LOWORD(wParam), (HWND)lParam);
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

			if( pNMH->idFrom == IDC_CONTENTS )
				SendMessage(pNMH->hwndFrom, uMsg, wParam, lParam);
		}
		break;

	case WM_INITMENU:
		{
			HMENU hMenu = (HMENU)wParam;

			if( hMenu  ==  GetMenu(hDlg) )
			{
				HMENU        hFile =   GetSubMenu(hMenu, 0);
				MENUITEMINFO mii   = { sizeof(mii), MIIM_SUBMENU, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

				if( hFile && GetMenuItemInfo(hFile, PKGSMENUITEM, TRUE, &mii) && mii.hSubMenu )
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
			SetCfgsList(hDlg, TABPACKAGE);
			LoadCfgWFS();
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

					if( (int)cmdID2 < 0 || cmdID2 >= gProps.recents.size() ) break;

					tstring path    = gProps.recents[cmdID2];
					bool    dsynchd = path.find(TAGDSYNCHD) == 0;
					bool    inplace = path.find(TAGINPLACE) == 0;

					if( dsynchd )
						path = path.substr(SIZEOF(TAGDSYNCHD)-1);
					if( inplace )
						path = path.substr(SIZEOF(TAGINPLACE)-1);

					if( path::Exists(path) )
					{
						OpnPkg(hDlg, path, dsynchd, inplace);
					}
					else
					{
						RemoveRecent(path, dsynchd, inplace);
						ErrorMsg(hDlg, _T("Failed to open the package folder.\n\nIt has been removed from the Recent Packages list."), path);
						break;
					}
				}
				break;

//			case IDC_FILE_ADD_APP:
			case IDC_EDIT_ADD:
				{
					switch( cmdID2 )
					{
					case IDC_ADD_FONT:
					case IDC_IMPORT_DATA:
					case IDC_IMPORT_DATADIR:
						{
							PostMessage(hDlg, WM_COMMAND, cmdID2, 0);
//							PostMessage(hDlg, WM_COMMAND, cmdID2, 0); why is this here?
//							PostMessage(hDlg, WM_COMMAND, cmdID2, 0); why is this here?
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
			if(  item != -1 && hList && IsWindow(hList) )
			{
				SetFocus          (hList);
				SelItem           (hList, item);
				ListView_EditLabel(hList, item);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
void MainInit(HWND hDlg)
{
	static TCITEM         tci    = {  TCIF_TEXT, 0,  0, 0, 0, 0, 0 };
	static LVCOLUMN       lvca   = {  LVCF_SUBITEM,  0, 0, 0, 0, 0,  0, 0 };
	static LVCOLUMN       lvcc   = {  LVCF_SUBITEM,  0, 0, 0, 0, 0,  0, 0 };
	static LVGROUP        lvg1   = {  sizeof(lvg1),  LVGF_ALIGN | LVGF_GROUPID | LVGF_HEADER | LVGF_STATE, L"Available Launchers",    0, NULL, 0, 0, LVGS_NORMAL, LVGS_NORMAL, LVGA_HEADER_LEFT };
	static LVGROUP        lvg2   = {  sizeof(lvg2),  LVGF_ALIGN | LVGF_GROUPID | LVGF_HEADER | LVGF_STATE, L"New/Modified Launchers", 0, NULL, 0, 1, LVGS_NORMAL, LVGS_NORMAL, LVGA_HEADER_LEFT };
	static LPCTSTR        tabs[] = { _T("Package"), _T("Launcher"), _T("Package Contents"), _T("Portable Registry"), _T("Logging") };

//#ifdef LVTILEVIEWINFO
//	static LVTILEVIEWINFO lvtvi  = {  sizeof(lvtvi), LVTVIM_TILESIZE | LVTVIM_COLUMNS | LVTVIM_LABELMARGIN, LVTVIF_AUTOSIZE, 100, 1,  0, 0,  100, 100 };
//#endif

	RECT       cr, wr;
	DWORD      exStyle =  WS_EX_ACCEPTFILES;
	HMENU      hMenu   =  GetMenu(hDlg);
	HWND       hApps   =  GetDlgItem(hDlg,   IDC_APPS);
	HWND       hTabs   =  GetDlgItem(hDlg,   IDC_TABS);
	HWND       hCfgs   =  GetDlgItem(hDlg,   IDC_SETTINGS);
	UINT       color   =  main::IsXPPlus() ? ILC_COLOR32 : ILC_COLOR24;
	HIMAGELIST hILAppS =  ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HIMAGELIST hILDatL =  ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HIMAGELIST hILDatS =  ImageList_Create(16, 16, color | ILC_MASK, 0, 1);
	HIMAGELIST hILRegL =  ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HIMAGELIST hILRegS =  ImageList_Create(16, 16, color | ILC_MASK, 0, 1);
	HIMAGELIST hILTbrL =  ImageList_Create(32, 32, color | ILC_MASK, 0, 1);
	HIMAGELIST hILBtnS =  ImageList_Create(16, 16, color | ILC_MASK, 0, 1);
	HWND       hTree   =  CreateWindowEx  (exStyle, WC_TREEVIEW,      NULL, TVS_EDITLABELS     | TVS_HASBUTTONS    | TVS_HASLINES     | TVS_SHOWSELALWAYS | WS_BORDER | WS_CHILD   | WS_TABSTOP | WS_VISIBLE, 0, 0, 0,   0,  hDlg, (HMENU)IDC_CONTTREE,  gRuntime.hModule, NULL);
	HWND       hPick   =  CreateWindowEx  (0,       WC_COMBOBOX,      NULL, CBS_DROPDOWNLIST   | CBS_SORT          | WS_CHILD         | WS_TABSTOP        | WS_VSCROLL,                                       0, 0, 0,   0,  hDlg, (HMENU)IDC_CONTLIST,  gRuntime.hModule, NULL);
	HWND       hBtns   =  CreateWindowEx  (0,       TOOLBARCLASSNAME, NULL, CCS_NODIVIDER      | CCS_NOPARENTALIGN | CCS_NORESIZE     | TBSTYLE_LIST      | WS_CHILD  | WS_TABSTOP,                           0, 0, 0,   0,  hDlg, (HMENU)IDC_CONTBTNS,  gRuntime.hModule, NULL);
	HWND       hCPFS   =  CreateWindowEx  (exStyle, WC_LISTVIEW,      NULL, LVS_AUTOARRANGE    | LVS_EDITLABELS    | LVS_NOSORTHEADER | LVS_ICON          | WS_BORDER | WS_CHILD   | WS_TABSTOP,              0, 0, 0,   0,  hDlg, (HMENU)IDC_CONTENTS,  gRuntime.hModule, NULL);
	HWND       hCReg   =  CreateWindowEx  (0,       WC_LISTVIEW,      NULL, LVS_AUTOARRANGE    | LVS_EDITLABELS    | LVS_NOSORTHEADER | LVS_REPORT        | WS_BORDER | WS_CHILD   | WS_TABSTOP,              0, 0, 0,   0,  hDlg, (HMENU)IDC_REGISTRY,  gRuntime.hModule, NULL);
	HWND       hLogC   =  CreateWindowEx  (0,       WC_LISTVIEW,      NULL, LVS_NOCOLUMNHEADER | LVS_SINGLESEL     | LVS_NOSORTHEADER | LVS_REPORT        | WS_CHILD,                                         0, 0, 0,   0,  hDlg, (HMENU)IDC_LOGCONTS,  gRuntime.hModule, NULL);
	HWND       hTBar   =  CreateWindowEx  (0,       TOOLBARCLASSNAME, NULL, CCS_NODIVIDER      | CCS_NOPARENTALIGN | CCS_NORESIZE     | TBSTYLE_FLAT      | WS_CHILD  | WS_TABSTOP | WS_VISIBLE,              4, 4, 208, 62, hDlg, (HMENU)IDC_TOOLBAR,   gRuntime.hModule, NULL);
	HWND       hSBar   =  CreateWindowEx  (0,       STATUSCLASSNAME,  NULL, SBARS_SIZEGRIP     | WS_CHILD          | WS_VISIBLE,                                                                              0, 0, 0,   0,  hDlg, (HMENU)IDC_STATUSBAR, gRuntime.hModule, NULL);

	main::LoadText(hMenu);

//	tstring     uzdll  =  gRuntime.dir + PATHSEP + _T("Runtime") + PATHSEP + _T("unzip32.dll");
//	LoadLibrary(uzdll.c_str());
	{
		tstring runt = gRuntime.dir + PATHSEP + _T("Runtime;");
		DWORD   size = GetEnvironmentVariable(_T("Path"), 0, 0) + 1;
		TCHAR*  envv = new TCHAR[size+2];
		GetEnvironmentVariable(_T("Path"), envv, size);
		tstring path = runt + envv;
		SetEnvironmentVariable(_T("Path"), path.c_str());
		delete [] envv;
	}

	uint tbExStyle = TBSTYLE_EX_MIXEDBUTTONS | TBSTYLE_EX_DRAWDDARROWS;
	tbExStyle     |= main::IsXPPlus() ?        TBSTYLE_EX_DOUBLEBUFFER : 0;

/*	{
		// sets main dialog box's control's fonts to what the system ui uses
		// e.g. Segoe UI 9 pt for Vista, Tahoma 8 pt for older
		// this does not take care of any other dialog boxes
		// those must be handled differently - see dlg::CreateModal for an implementation

//		HFONT   hFont   =  (HFONT)GetStockObject(DEFAULT_GUI_FONT);     // just returns "MS Shell Dlg"
		HFONT   hFont   =  (HFONT)SendMessage(hLogC, WM_GETFONT, 0, 0); // has correct font
		HWND    hChild  =   GetWindow(hDlg, GW_CHILD);

		LOGFONT lf;
		int     osz     =   GetObject(hFont, sizeof(lf), &lf);

		while(  hChild )
		{
			if( hChild !=   hLogC )
				SendMessage(hChild, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(FALSE, 0));

			hChild = GetWindow(hChild, GW_HWNDNEXT);
		}

		SendMessage(hDlg, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(FALSE, 0));
		gRuntime.hFont  = hFont;
	}*/
/*	{
		HWND   hChild = GetWindow(hDlg, GW_CHILD);
		while( hChild )
		{
			SendMessage(hChild, WM_SETFONT, (WPARAM)gRuntime.hFont, MAKELPARAM(FALSE, 0));
			hChild = GetWindow(hChild, GW_HWNDNEXT);
		}
	}*/
	{
		LOGFONT lf;
//		HFONT   hFont     = (HFONT)SendMessage(hApps, WM_GETFONT, 0, 0);
		HFONT   hFont     = (HFONT)SendMessage(hTBar, WM_GETFONT, 0, 0);
		int     osz       =  GetObject(hFont, sizeof(lf), &lf);
		lf.lfWeight       =  FW_BOLD;
		gRuntime.hFntApps =  CreateFontIndirect(&lf);

		SendMessage(hApps, WM_SETFONT, (WPARAM)hFont, MAKELPARAM(TRUE, 0));
	}
	{
		LOGFONT lf;
		HFONT   hFont     = (HFONT)SendMessage(hCfgs, WM_GETFONT, 0, 0);
		int     osz       =  GetObject(hFont, sizeof(lf), &lf);
		lf.lfWeight       =  FW_BOLD;
		gRuntime.hFntCfgs =  CreateFontIndirect(&lf);
	}
	{
/*		LOGFONT lf;
		HFONT   hFont     = (HFONT)SendMessage(hLogC, WM_GETFONT, 0, 0);
		int     osz       =  GetObject(hFont, sizeof(lf), &lf);
		lf.lfWeight       =  FW_BOLD;
		gRuntime.hFntLogC =  CreateFontIndirect(&lf);*/
		HDC hDC =  GetDC(0);
		int h   = -MulDiv(10, GetDeviceCaps(hDC, LOGPIXELSY), 72);
		int rok =  ReleaseDC(0, hDC);
		gRuntime.hFntLogC = CreateFont(h, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, _T("Courier New"));
		SendMessage(hLogC, WM_SETFONT, (WPARAM)gRuntime.hFntLogC, MAKELPARAM(FALSE, 0));
	}
	{
		LONG wndProc;

		wndProc = GetWindowLong(hApps, GWL_WNDPROC);
		SetProp(hApps, JPEWNDPROC, (HANDLE)wndProc);
		SetWindowLong(hApps, GWL_WNDPROC, (LONG)AppsListWndProc);

		wndProc = GetWindowLong(hTree, GWL_WNDPROC);
		SetProp(hTree, JPEWNDPROC, (HANDLE)wndProc);
		SetWindowLong(hTree, GWL_WNDPROC, (LONG)ContTreeWndProc);

		wndProc = GetWindowLong(hPick, GWL_WNDPROC);
		SetProp(hPick, JPEWNDPROC, (HANDLE)wndProc);
		SetWindowLong(hPick, GWL_WNDPROC, (LONG)HelpTextWndProc);

		DataListInit(hCPFS);

		wndProc = GetWindowLong(hCReg, GWL_WNDPROC);
		SetProp(hCReg, JPEWNDPROC, (HANDLE)wndProc);
		SetWindowLong(hCReg, GWL_WNDPROC, (LONG)RegrListWndProc);
	}
	{
		RECT ar;
		GetWindowRect(hApps,  &ar);  wr = ar;
		MapWindowPoints(NULL, hDlg, (POINT*)&ar,  2);
		MapWindowPoints(NULL, hDlg, (POINT*)&wr,  2);
		SetWindowPos (hTree,  hApps, wr.left,     wr.top, wr.right-wr.left,     wr.bottom-wr.top, 0);
		GetWindowRect(hCfgs,  &wr);
		MapWindowPoints(NULL, hDlg, (POINT*)&wr,  2);
		SetWindowPos (hPick,  hCfgs, wr.left,     wr.top, wr.right-wr.left-52, (wr.bottom-wr.top)*2/3, 0);
		GetWindowRect(hPick,  &cr);  cr.bottom -= cr.top;
		SetWindowPos (hBtns,  hPick, wr.right-48, wr.top, 48,                   cr.bottom, 0);
		SetWindowPos (hCPFS,  hBtns, wr.left,     ar.top, wr.right-wr.left,     wr.bottom-ar.top, 0);

		SendMessage(hPick, WM_SETFONT,      (WPARAM)SendMessage(hCPFS, WM_GETFONT, 0, 0), 0);
		SendMessage(hPick, CB_SETEXTENDEDUI, TRUE,  0);
	}
	{
		GetWindowRect(hCPFS,  &wr);
		MapWindowPoints(NULL, hDlg, (POINT*)&wr, 2);
		SetWindowPos (hCReg,  hCPFS, wr.left, wr.top, wr.right-wr.left, wr.bottom-wr.top, 0);
	}
	{
		GetWindowRect(hCfgs,  &wr);
		MapWindowPoints(NULL, hDlg, (POINT*)&wr, 2);
		SetWindowPos (hLogC,  hCReg, wr.left, wr.top, wr.right-wr.left, wr.bottom-wr.top, 0);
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
	{
		static int ovIcos[] = { IDI_BACK, IDI_MERGEDINC, IDI_MERGEDEXC, IDI_INCLUDED, IDI_EXCLUDED };

		for( size_t i = 0; i < SIZEOF(ovIcos); i++ )
		{
			HICON hIcon  = gfx::LoadIcon(gRuntime.hModule, ovIcos[i], false);
			int   image1 = ImageList_AddIcon(hILDatL,  hIcon);
			ImageList_SetOverlayImage(hILDatL, image1, i+1);
			int   image2 = ImageList_AddIcon(hILDatS,  hIcon);
			ImageList_SetOverlayImage(hILDatS, image2, i+1);
			int   image3 = ImageList_AddIcon(hILRegL,  hIcon);
			ImageList_SetOverlayImage(hILRegL, image3, i+1);
			int   image4 = ImageList_AddIcon(hILRegS,  hIcon);
			ImageList_SetOverlayImage(hILRegS, image4, i+1);
			DestroyIcon(hIcon);
		}
	}
	{
		static int     tbIcos[] = { IDI_NEW,          IDI_OPEN,         IDI_INSTALL,      IDI_RUN };
//		static int     tbCmds[] = { IDC_FILE_NEW,     IDC_FILE_OPEN,    IDC_FILE_ADD_APP, IDC_FILE_RUN_APP };
		static int     tbCmds[] = { IDC_FILE_NEW,     IDC_FILE_OPEN,    IDC_EDIT_ADD,     IDC_FILE_RUN_APP };
		static LPCTSTR tbStrs[] = { _T("&New"),       _T("&Open"),      _T("&Add"),       _T("&Run") };
		static BYTE    tbTyps[] = { TBSTYLE_DROPDOWN, TBSTYLE_DROPDOWN, TBSTYLE_DROPDOWN, 0 };

		TBBUTTON tbBtns[3]; // only new, open, and add for now
		tstring  tbTxts[SIZEOF(tbBtns)];

		for( size_t i = 0; i < SIZEOF(tbBtns); i++ )
		{
			HICON hIcon = gfx::LoadIcon(gRuntime.hModule, tbIcos[i]);
			ImageList_AddIcon(hILTbrL, hIcon);
			DestroyIcon(hIcon);

			tbTxts[i]           =  main::LoadText(tbStrs[i]);
			tbBtns[i].iBitmap   =  i;
			tbBtns[i].idCommand =  tbCmds[i];
			tbBtns[i].fsState   =  TBSTATE_ENABLED;
			tbBtns[i].fsStyle   =  TBSTYLE_BUTTON | tbTyps[i];
			tbBtns[i].dwData    =  0;
			tbBtns[i].iString   = (int)tbTxts[i].c_str();
		}

		SendMessage(hTBar, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
		SendMessage(hTBar, TB_SETEXTENDEDSTYLE, 0,                tbExStyle);
		SendMessage(hTBar, TB_SETBITMAPSIZE,    0,                MAKELPARAM(24, 24));
//		SendMessage(hTBar, TB_SETBUTTONSIZE,    0,                MAKELPARAM(48, 48));
//		SendMessage(hTBar, TB_SETBUTTONWIDTH,   0,                MAKELPARAM(48, 48));
		SendMessage(hTBar, TB_SETIMAGELIST,     0,               (LPARAM)hILTbrL);
		SendMessage(hTBar, TB_ADDBUTTONS,       SIZEOF(tbBtns),  (LPARAM)tbBtns);
		SendMessage(hTBar, TB_SETPARENT,       (WPARAM)hDlg,      0);
		SendMessage(hTBar, TB_AUTOSIZE,         0,                0);

		RECT ar, tb;
		GetWindowRect(hApps, &ar);
		GetWindowRect(hTBar, &tb);
		MapWindowPoints(NULL, hDlg, (POINT*)&ar, 2);
		MapWindowPoints(NULL, hDlg, (POINT*)&tb, 2);
		SetWindowPos (hApps, 0, ar.left, tb.bottom+8, ar.right-ar.left, ar.bottom-tb.bottom-8, SWP_NOZORDER);
	}
	{
		static int tbIcos[] = { IDI_VIEWCHOOSE, IDI_NEWFOLDER };
		static int tbCmds[] = { IDC_VIEW,       IDC_NEW };

		TBBUTTON tbBtns[2]; // only view-choose and new-folder for now

		for( size_t i = 0; i < SIZEOF(tbBtns); i++ )
		{
			HICON hIcon = gfx::LoadIcon(gRuntime.hModule, tbIcos[i]);
			ImageList_AddIcon(hILBtnS, hIcon);
			DestroyIcon(hIcon);

			tbBtns[i].iBitmap   =  i;
			tbBtns[i].idCommand =  tbCmds[i];
			tbBtns[i].fsState   =  TBSTATE_ENABLED;
			tbBtns[i].fsStyle   =  TBSTYLE_BUTTON;
			tbBtns[i].dwData    =  0;
			tbBtns[i].iString   = (int)_T("");
		}

		GetWindowRect(hPick, &wr);
		SendMessage(hBtns, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
		SendMessage(hBtns, TB_SETEXTENDEDSTYLE, 0,                tbExStyle);
		SendMessage(hBtns, TB_SETBITMAPSIZE,    0,                MAKELPARAM(16, 16));
		SendMessage(hBtns, TB_SETBUTTONSIZE,    0,                MAKELPARAM(24, wr.bottom-wr.top));
		SendMessage(hBtns, TB_SETBUTTONWIDTH,   0,                MAKELPARAM(24, 24));
		SendMessage(hBtns, TB_SETIMAGELIST,     0,               (LPARAM)hILBtnS);
		SendMessage(hBtns, TB_ADDBUTTONS,       SIZEOF(tbBtns),  (LPARAM)tbBtns);
		SendMessage(hBtns, TB_SETPARENT,       (WPARAM)hDlg,      0);
		SendMessage(hBtns, TB_AUTOSIZE,         0,                0);
	}
	{
		static uint ids[] = { IDI_TYPENONE,    IDI_TYPESZ,      IDI_TYPEEXPANDSZ, IDI_TYPEBINARY,
							  IDI_TYPEDWORD,   IDI_TYPEDWORD,   IDI_TYPELINK,     IDI_TYPEMULTISZ,
							  IDI_TYPERESLIST, IDI_TYPERESLIST, IDI_TYPERESLIST,  IDI_TYPEDWORD,
							  IDI_TYPENONE,    IDI_TYPENONE,    IDI_TYPENONE,     IDI_TYPENONE };
		SHFILEINFO  sfi;

		SHGetFileInfo(_T("dir"), FILE_ATTRIBUTE_DIRECTORY, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON | SHGFI_USEFILEATTRIBUTES);
		ImageList_AddIcon(hILRegL, sfi.hIcon);
		ImageList_AddIcon(hILRegS, sfi.hIcon);
		DestroyIcon(sfi.hIcon);

		for( size_t i = 0; i < SIZEOF(ids); i++ )
		{
			HICON hIcon = gfx::LoadIcon(gRuntime.hModule, ids[i]);
			ImageList_AddIcon(hILRegL, hIcon);
			ImageList_AddIcon(hILRegS, hIcon);
			DestroyIcon(hIcon);
		}
	}

//	TreeView_SetImageList(hTree, hILDatS, TVSIL_NORMAL);

	if( main::IsVistaPlus() )
		TreeView_SetExtendedStyle(hTree, TVS_EX_DOUBLEBUFFER, TVS_EX_DOUBLEBUFFER);

	GetClientRect          (hApps,    &cr);
	ListView_InsertColumn  (hApps, 0, &lvca);
	ListView_SetColumnWidth(hApps, 0,  cr.right);
	ListView_SetImageList  (hApps, hILAppS, LVSIL_SMALL);

	GetClientRect          (hCfgs,    &cr);
	ListView_InsertColumn  (hCfgs, 0, &lvcc);
	ListView_InsertColumn  (hCfgs, 1, &lvcc);
	ListView_SetColumnWidth(hCfgs, 0,  80);
	ListView_SetColumnWidth(hCfgs, 1,  cr.right-80);
	ListView_SetHoverTime  (hCfgs, 0x7FFFFFFF);

	ListView_SetImageList(hCPFS, hILDatL, LVSIL_NORMAL);
	ListView_SetImageList(hCPFS, hILDatS, LVSIL_SMALL);

	ListView_SetImageList(hCReg, hILRegL, LVSIL_NORMAL);
	ListView_SetImageList(hCReg, hILRegS, LVSIL_SMALL);

	GetClientRect          (hLogC,    &cr);
	ListView_InsertColumn  (hLogC, 0, &lvcc);
	ListView_InsertColumn  (hLogC, 1, &lvcc);
	ListView_SetColumnWidth(hLogC, 0,  80);
	ListView_SetColumnWidth(hLogC, 1,  cr.right-80);
	ListView_SetHoverTime  (hLogC, 0x7FFFFFFF);

	SetListViewStyles(hDlg); // must go before SetCfgsView calls

	// play games with the content listviews to get their column widths set properly
	// regardless of their initial view type

	uint pfsview   = gProps.pfsview;
	uint regview   = gProps.regview;

	SetCfgsView(hDlg, true,  true,   ID_VIEW_LVDETAILS);
	SetCfgsView(hDlg, true,  false,  ID_VIEW_LVDETAILS);

	gProps.pfsview = pfsview;
	gProps.regview = regview;

	SetCfgsView(hDlg, false, true,  (uint)-1);
	SetCfgsView(hDlg, false, false, (uint)-1);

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

	for( size_t t = 0; t < SIZEOF(tabs); t++ )
	{
		tstring txt =  main::LoadText(tabs[t]);
		tci.pszText = (LPTSTR)txt.c_str();
		TabCtrl_InsertItem(hTabs, t, &tci);
	}

//	dlg::SetCtlTxt(hDlg, IDC_HELPLBL, _T(""));
	dlg::SetCtlTxt(hDlg, IDC_HELPTXT, _T(""));

	help::Init(hDlg, gRuntime.hModule, 400, gWndTxts, gHelpers);

	main::SetStatusText(hDlg);

	gRuntime.regckey         =  0;
	gRuntime.dsynchd         =  false;
	gRuntime.inplace         =  false;
	gRuntime.pkgchgd         =  false;
	gRuntime.jpechgd         =  false;
	gRuntime.package.pkgtype = -1;
	gRuntime.package.pkgdata = -1;
	gRuntime.appinst         =  false;

//	ClearWork  (hDlg,   false, false);
	SetAppsList(hDlg,  _T(""));
//	SetCfgsList(hDlg,   TABPACKAGE);
	SelApp     (hDlg,   0);
//	LoadCfgWFS ();

	TabSwitch(hDlg);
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
						SetHelpText(hDlg, IDC_MAINTABS+i);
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

#ifdef LVN_HOTTRACK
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
						main::SetCursor(false, true);
				}
			}

			// don't ever allow auto-selection - this doesn't work on Vista so we get
			// around that bug by calling ListView_SetHoverTime with a very large value

			pLV->iItem = -1;
			return 1;
		}
	}
#endif

	if( ctrlID == IDC_TABS )
	{
		if( cmdID == TCN_SELCHANGE )
		{
			TabSwitch(hDlg);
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

					int cmd = (int)TrackPopupMenu(hPopup, TPM_NONOTIFY | TPM_RETURNCMD, br.left, br.bottom, 0, hDlg, 0);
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

	if( ctrlID == IDC_CONTBTNS )
	{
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
		ret = MainNotifyApps(hDlg, cmdID, ctrlID, hCtrl, pNMH);

	if( ctrlID == IDC_CONTENTS )
		ret = MainNotifyContents(hDlg, cmdID, ctrlID, hCtrl, pNMH);

	if( ctrlID == IDC_CONTTREE )
		ret = MainNotifyContTree(hDlg, cmdID, ctrlID, hCtrl, pNMH);

	if( ctrlID == IDC_REGISTRY )
		ret = MainNotifyRegistry(hDlg, cmdID, ctrlID, hCtrl, pNMH);

	if( ctrlID == IDC_SETTINGS )
		ret = MainNotifySettings(hDlg, cmdID, ctrlID, hCtrl, pNMH);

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

		int item  =  ListView_GetNextItem(hCtrl, (WPARAM)-1, LVNI_SELECTED);
		if( item != -1 )
		{
			LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0 };

			if( ListView_GetItem(hCtrl, &lvi) )
			{
				size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;

				if( (int)launcher >= 0 && launcher < gRuntime.launchs.size() )
				{
					RunApp(hDlg, hDlg, item, _T(""));
				}
			}
		}
	}
	else
	if( cmdID == LVN_ITEMCHANGED )
	{
//		SetCfgsList(hDlg, TABLAUNCHER);

		if( TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABLAUNCHER )
		{
			static bool  chgsel =  false;
			LPNMLISTVIEW pNMLV  = (LPNMLISTVIEW)pNMH;

			if( (pNMLV->uChanged & LVIF_STATE) == LVIF_STATE )
			{
				if( (pNMLV->uNewState & LVIS_SELECTED) == LVIS_SELECTED )
				{
					SetCfgsList(hDlg, TABLAUNCHER);
					chgsel = false;
				}
				else
				if( (pNMLV->uOldState & LVIS_SELECTED) == LVIS_SELECTED )
				{
					if( chgsel )
						chgsel = false;
					else
						SetCfgsList(hDlg, TABLAUNCHER);
				}
				else
				if( (pNMLV->uOldState & LVIS_FOCUSED)  == LVIS_FOCUSED )
				{
					chgsel = true;
				}
			}
		}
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
		LVITEM        lvi = { LVIF_PARAM, pDI->item.iItem, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0 };

		if( ListView_GetItem(hCtrl, &lvi) )
		{
			size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;

			if( (int)launcher >= 0 && launcher < gRuntime.launchs.size() )
			{
				if( pDI->item.pszText && *pDI->item.pszText )
				{
					tstring name   =  string::strip(pDI->item.pszText);
					tstring pkgexe =  gRuntime.launchs[launcher];
					tstring exefnm =  string::split(pkgexe, false, false, true, true);
					tstring wrkexe =  gRuntime.wrkpath + PATHSEP + exefnm;
					tstring launch =  pkgexe;
					bool    unpkgd = _tcsicmp(pkgexe.c_str(), wrkexe.c_str()) == 0;
					bool    okay   =  unpkgd; // launcher is in work dir

					if( name.size() )
					{
						if( !unpkgd )
						{
							if( (okay  = CopyFile(pkgexe.c_str(), wrkexe.c_str(), FALSE) == TRUE) )
								launch = wrkexe;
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
	if( cmdID == (UINT)NM_RCLICK )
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
	if( cmdID == (UINT)NM_CUSTOMDRAW )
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
				LVITEM     lvi    = { LVIF_IMAGE | LVIF_PARAM | LVIF_STATE | LVIF_TEXT, item, 0, 0, LVIS_FOCUSED | LVIS_SELECTED, text, SIZEOF(text), -1, 0, 0, 0, 0, 0 };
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
BOOL MainNotifyContTree(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	BOOL ret = FALSE;

	switch( cmdID )
	{
	case TVN_SELCHANGED:
		{
			if( !gProps.cnttree ) break;

			LPNMTREEVIEW pNMTV = (LPNMTREEVIEW)pNMH;

			if( (pNMTV->itemNew.mask  & TVIF_STATE)    != TVIF_STATE )    break;
			if( (pNMTV->itemNew.state & TVIS_SELECTED) != TVIS_SELECTED ) break;

			tchar   text[1024] =  _T("");
			TVITEM  tvi        = { TVIF_PARAM | TVIF_TEXT, pNMTV->itemNew.hItem, 0, 0, text, SIZEOF(text), 0, 0, 0, -1 };

			if( !TreeView_GetItem(hCtrl, &tvi) ) break;

			tstring tstr, path1, path2;
			tstring rfld  = main::LoadText(_T("<Root Folder>"));
			tstring rkey  = main::LoadText(_T("<Root Key>"));
			bool    pfs   = TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS;

			if( tvi.lParam != -1 )
			{
				if( pfs )
				{
					path1 = shell::GetSpecialFolder(tvi.lParam, false);
					path2 = main ::GetJPESpecialFolder(tvi.lParam);
				}
				else
				{
					path1 = main ::GetJPERegKeyName((HKEY)tvi.lParam);
					path2 = path1;
				}
			}
			else
			{
				path1 = path2 = text;

				while(  tvi.hItem = TreeView_GetNextItem(hCtrl, tvi.hItem, TVGN_PARENT) )
				{
					if( !TreeView_GetItem(hCtrl, &tvi) ) break;

					if( tvi.lParam != -1 )
					{
						if( pfs )
						{
							path1 = shell::GetSpecialFolder(tvi.lParam, false) + PATHSEP + path1;
							path2 = main ::GetJPESpecialFolder(tvi.lParam)     + PATHSEP + path2;
						}
						else
						{
							path1 = main ::GetJPERegKeyName((HKEY)tvi.lParam)  + PATHSEP + path1;
							path2 = path1;
						}

						break;
					}
					else
					{
						tstr = text;

						if( tstr != rfld && tstr != rkey )
						{
							path1 = tstr + PATHSEP + path1;
							path2 = tstr + PATHSEP + path2;
						}
					}
				}
			}

			SendDlgItemMessage(hDlg, IDC_CONTLIST, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)path1.c_str());
			SetContentPath(hDlg, path2, false);

		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
BOOL MainNotifySettings(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	BOOL ret = FALSE;

	if( cmdID == (UINT)NM_CLICK )
	{
		NMLISTVIEW* pLV = (NMLISTVIEW*)pNMH;

		if( pLV->iSubItem == 0 )
		{
			LVITEM lvi = { LVIF_PARAM, pLV->iItem, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0 };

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
	if( cmdID == (UINT)NM_CUSTOMDRAW )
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
//				HFONT    hFont  =  (HFONT)SendMessage(hList,  WM_GETFONT, 0, 0);
				HGDIOBJ  hDCFnt =   GetCurrentObject(hDC, OBJ_FONT);
				LVITEM   lvi    = { LVIF_IMAGE | LVIF_PARAM | LVIF_STATE | LVIF_TEXT, item, pNMCD->iSubItem, 0, LVIS_FOCUSED | LVIS_SELECTED, text, SIZEOF(text), -1, 0, 0, 0, 0, 0 };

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
//				else
//					SelectObject(hDC, hFont);

				if( head )
				{
					RECT r2;
					ListView_GetSubItemRect(hList, item, 1, LVIR_LABEL, &r2);
					r.right += r2.right - r2.left;
				}

				DrawText(hDC, text, -1, &r, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
				SelectObject(hDC, hDCFnt);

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
	static LPCTSTR ttStrs[] = { _T("Package"), _T("Launcher"), _T("Package Contents"), _T("Portable Registry"), _T("Logging") };

	tstring      str;
	TBBUTTON     tbb;
	TBBUTTONINFO tbbi = { sizeof(tbbi), TBIF_TEXT,  0, 0, 0, 0, 0, 0, 0, 0 };
	TCITEM       tci  = { TCIF_TEXT, 0, 0, 0, 0, 0, 0 };
	LVGROUP      lvg  = { sizeof(lvg), LVGF_HEADER, 0, 0, 0, 0, 0, 0, 0, 0 };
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

	for( size_t g = 0; g < SIZEOF(lvStrs); g++ )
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
	SetCfgsView(hDlg, false, true,  (uint)-1);
	SetCfgsView(hDlg, false, false, (uint)-1);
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
		bool                                       iszip, ismsi;
		if( !apppath && !GetAppInstall(hDlg, path, iszip, ismsi) ) return false;

		if( iszip )
		{
			bool                       quit;
			if( ExtractZip(hDlg, path, quit) && !quit )
				ans = IDC_LAUNCHPKG;
		}
		else
		if( ismsi )
		{
			bool                       quit;
			if( ExtractMSI(hDlg, path, quit) && !quit )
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

		tstring pfd = gRuntime.wrkpath + JPESHPTH2 + main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES);
		tstring dir = pfd              + PATHSEP   + string::split(path, false, false, true, false);
		tstring inp = dir              + PATHSEP   + string::split(path, false, false, true, true);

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

		main::SetCursor(true);
		main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

		tstring opnpath = path;
		tstring pgfpath = gRuntime.wrkpath + JPESHPTH2 + main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES);
		tstring wrkpath = pgfpath          + PATHSEP   + string::split(path, false, false, true, true);

		CreateDirectory(pgfpath.c_str(), NULL);
		CreateDirectory(wrkpath.c_str(), NULL);

		bool    okay    = main::CopyDir(hDlg, opnpath.c_str(), wrkpath.c_str(), false, true);

		main::SetStatusText(hDlg);
		main::SetCursor();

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
		if( !apppath && !GetAppOutPkg(hDlg, path) ) return false;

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

class appsListItems : public array<appsListItem>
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
	bool          work   =  _tcsnicmp(path.c_str(), gRuntime.wrkpath.c_str(), gRuntime.wrkpath.size()) == 0 && !gRuntime.inplace;
	LVITEM        lvi    = { LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM | LVIF_GROUPID | LVIF_COLUMNS, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
//			if( !SHGetFileInfo(eIt->c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON | SHGFI_ADDOVERLAYS) )
			if( !SHGetFileInfo(eIt->c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON) )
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
						LVITEM     lvig   = { LVIF_IMAGE,                              0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
						LVITEM     lvis   = { LVIF_TEXT | LVIF_PARAM | LVIF_GROUPID,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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

//			ImageList_AddIcon(hIL, hIco);
//			ImageList_AddIcon(hIL, sfi.hIcon);
			eitem.icon = ImageList_AddIcon(hIL, sfi.hIcon);
//			DestroyIcon(hIco);
			DestroyIcon(sfi.hIcon);

			gRuntime.launchs.push_back(*eIt);
			alist.push_back(eitem);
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
	tstring jpedir = gRuntime.wrkpath + JPESHPTH2;
	tstring usrdir = jpedir           + main::GetJPESpecialFolder(CSIDL_PROFILE);
//	tstring docdir = jpedir           + main::GetJPESpecialFolder(CSIDL_MYDOCUMENTS);
	tstring docdir = jpedir           + main::GetJPESpecialFolder(CSIDL_PERSONAL);
	bool    okay   = true;

	main::SetCursor(true);
	main::SetStatusText(hDlg, main::LoadText(_T("Importing...")));

	CreateDirectory(usrdir.c_str(), NULL);
	CreateDirectory(docdir.c_str(), NULL);

	for( size_t p = 0; p < paths.size(); p++ )
	{
		path = paths[p];
		newp = docdir + PATHSEP + string::split(path, false, false, true, true);

		if( path::IsDir(path) )
		{
			CreateDirectory(newp.c_str(), NULL);

			if( !main::CopyDir(hDlg, path.c_str(), newp.c_str(), false, true) )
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
	main::SetCursor();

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
	tstring jpedir = gRuntime.wrkpath + JPESHPTH2;
	tstring wnddir = jpedir           + main::GetJPESpecialFolder(CSIDL_WINDOWS);
	tstring fntdir = jpedir           + main::GetJPESpecialFolder(CSIDL_FONTS);
	bool    okay   = true;

	main::SetCursor(true);
	main::SetStatusText(hDlg, main::LoadText(_T("Installing...")));

	CreateDirectory(wnddir.c_str(), NULL);
	CreateDirectory(fntdir.c_str(), NULL);

	for( size_t p = 0; p < paths.size(); p++ )
	{
		path = paths[p];
		newp = fntdir + PATHSEP + string::split(path, false, false, true, true);

		if( !CopyFile(path.c_str(), newp.c_str(), FALSE) )
			okay = false;
	}

	GetPkgsSize(hDlg, false);
	SetCfgsList(hDlg, TABPACKAGE);
	SetTitle   (hDlg, true);

	main::SetStatusText(hDlg);
	main::SetCursor();

	return okay;
}

// ----------------------------------------------------------------------------
bool AddLauncher(HWND hDlg, ctstring& path, bool installer, bool packaged, bool nooverride, tstring& jplRetPath)
{
	tstring boxDir = gRuntime.dir + PATHSEP + _T("Toolbox");
	tstring cfgDir = boxDir       + PATHSEP + _T("Configs");
	tstring jrtDir = gRuntime.dir + PATHSEP + _T("Runtime") + PATHSEP + _T("jauntePE");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);
	tstring jpeDir = qwkDir       + JPESHPTH;

	if( !path::IsApp (path)   ) return false;
	if( !path::Exists(boxDir) ) return false;
	if( !path::Exists(cfgDir) ) return false;
	if( !path::Exists(qwkDir) ) return false;
	if( !path::Exists(jpeDir) ) return false;

	int     logtype    = gRuntime.package.logtype;
	tstring dlltype    = logtype == 2 ? _T("dbg") : (logtype == 1 ? _T("log") : _T("min"));
	bool    app64      = path::BinaryType(path.c_str()) == SCS_64BIT_BINARY;
	tstring name       = string::split(path, false, false, true, false);

	tstring jplCurPath = boxDir + PATHSEP + (app64 ? JPERUNNM64 : JPERUNNM32);
	tstring jplNewPath = qwkDir + PATHSEP +  name    + _T(".exe");
	tstring cfgCurPath = cfgDir + PATHSEP + _T("_AppLaunch_jauntePE.ini");
	tstring cfgNewPath = qwkDir + PATHSEP +  name    + _T("_jauntePE.ini");
	tstring dllCurPath = jrtDir + PATHSEP +  dlltype + PATHSEP  + (app64 ? JPEDLLNM64 : JPEDLLNM32);
	tstring dllNewPath = jpeDir + PATHSEP + (app64 ? JPEDLLNM64 : JPEDLLNM32);

	CopyFile(jplCurPath.c_str(), jplNewPath.c_str(), FALSE);
	CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);
	CopyFile(dllCurPath.c_str(), dllNewPath.c_str(), FALSE);

	ChgLauncher(jplCurPath, jplNewPath, path, name, installer, nooverride);

	tstring ppath =  packaged  ?  path::AbsToRelFile(cfgNewPath, path) : path;

//	ppath         =  main::Tokenize(ppath, path.c_str());
	ppath         =  main::Tokenize(ppath, NULL);

	tstring type  = (installer ? _T("0") : (packaged ? _T("1") : _T("2")));
	tstring vers  =  string::totstr(CURLAUNCHVERS);

	WritePrivateProfile(_T("Launch"), _T("Path"), ppath, cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("Type"), type,  cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("Vers"), vers,  cfgNewPath);

	// 2K and XP sometimes fail to get launcher icon when newres is still in scope, i.e.,
	// the handle it opens has not yet been released during SetAppsList processing

	bool discard = false;

	{
		eresource  newres;
		DWORD      sIni  =   0;
		BYTE*      pIni  =   main::ReadFile(cfgNewPath, sIni);
		bool       began =   pIni  ?  newres.Begin(jplNewPath, false) : false;
		discard          =   began ? !newres.PackData(2, RT_RCDATA, pIni, sIni) : true;

		newres.End(discard);

		if(        pIni )    delete [] pIni;
		if(       !discard ) DeleteFile(cfgNewPath.c_str());
	}

	tstringiIt dIt  = std::find(gRuntime.deletes.begin(), gRuntime.deletes.end(), tstringi(jplNewPath));
	if(        dIt != gRuntime.deletes.end() )
			   gRuntime.deletes.erase(dIt);

	if( gRuntime.inplace )
	{
		tstring    lpath = gRuntime.wrkpath + PATHSEP + string::split(jplNewPath, false, false, true, true);
		CopyFile  (jplNewPath.c_str(), lpath.c_str(), FALSE);
		DeleteFile(jplNewPath.c_str());
		jplNewPath       = lpath;

		tstringiIt dIt   = std::find(gRuntime.deletes.begin(), gRuntime.deletes.end(), tstringi(jplNewPath));
		if(        dIt  != gRuntime.deletes.end() )
				   gRuntime.deletes.erase(dIt);
	}

	GetPkgsSize(hDlg, false);
	SetAppsList(hDlg);
	SetCfgsList(hDlg);
	SetTitle   (hDlg, true);

	jplRetPath = jplNewPath;

	return !discard;
}

// ----------------------------------------------------------------------------
void AddRecent(ctstring& path, bool dsynchd, bool inplace)
{
	tstring   rpath = dsynchd ? TAGDSYNCHD + path : (inplace ? TAGINPLACE + path : path);
	tstringIt it    = std::find(gProps.recents.begin(), gProps.recents.end(), rpath);

	if( it == gProps.recents.end() )
	{
		gProps.recents.push_back(rpath);
		std::sort(gProps.recents.begin(), gProps.recents.end());
	}
}

// ----------------------------------------------------------------------------
void ChgLauncher(ctstring& jplfrpath, ctstring& jpltopath, ctstring& appexpath, ctstring& name, bool install, bool nooverride)
{
	HMODULE hModJPL = LoadLibraryEx(jplfrpath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
	HMODULE hModApp = LoadLibraryEx(appexpath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
	tstring exepath = appexpath;

	if(!hModApp )
	{
		tstring ext = string::split(appexpath, false, false, false, true);

		if( _tcsicmp(ext.c_str(), _T(".bat")) == 0 || _tcsicmp(ext.c_str(), _T(".cmd")) == 0 )
		{
			tchar                                 cmdexpath[MAX_PATH];
			GetEnvironmentVariable(_T("ComSpec"), cmdexpath, SIZEOF(cmdexpath));
			hModApp = LoadLibraryEx(cmdexpath, NULL, LOAD_LIBRARY_AS_DATAFILE);
			exepath = cmdexpath;
		}
	}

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
//				version appver(appexpath);
				version appver(exepath);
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
//				bool updOk2 = jplres.ChgIcon (hModApp, 113);
				bool updOk2 = jplres.ChgIcon (hModApp, 113, 0);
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
void ChgLauncherIcon(ctstring& jplfrpath, ctstring& jpltopath, ctstring& iconpath, int iconindx)
{
	HMODULE hModJPL = LoadLibraryEx(jplfrpath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
	HMODULE hModIco = LoadLibraryEx(iconpath.c_str(),  NULL, LOAD_LIBRARY_AS_DATAFILE);

	if( hModJPL && hModIco )
	{
		eresource jplres;
		wstring   pnn, pdn;
		bool      discard = false;
		bool      began   = jplres.Begin(jpltopath, false);

		if( began )
		{
			bool updOk1 = jplres.DelIcons(hModJPL);
			bool updOk2 = jplres.ChgIcon (hModIco, 113, iconindx);
			discard     = !updOk1 || !updOk2;
		}

		jplres.End(discard);
	}

	if( hModJPL )
		FreeLibrary(hModJPL);
	if( hModIco )
		FreeLibrary(hModIco);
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
	gRuntime.package.regexck.clear();
	gRuntime.package.regexcv.clear();
	gRuntime.package.regexcvo.clear();
	gRuntime.package.reginck.clear();
	gRuntime.package.regincv.clear();
	gRuntime.package.regincvo.clear();
	gRuntime.package.regignk.clear();
	gRuntime.package.regignv.clear();
	gRuntime.package.regignvo.clear();
	gRuntime.package.tokexck.clear();
	gRuntime.package.tokexcv.clear();
	gRuntime.package.tokexcvo.clear();
	gRuntime.package.tokinck.clear();
	gRuntime.package.tokincv.clear();
	gRuntime.package.tokincvo.clear();
	gRuntime.package.prsexck.clear();
	gRuntime.package.prsexcv.clear();
	gRuntime.package.prsexcvo.clear();
	gRuntime.package.prsinck.clear();
	gRuntime.package.prsincv.clear();
	gRuntime.package.prsincvo.clear();
	gRuntime.package.wfsexck.clear();
	gRuntime.package.wfsexcv.clear();
	gRuntime.package.wfsexcvo.clear();
	gRuntime.package.wfsinck.clear();
	gRuntime.package.wfsincv.clear();
	gRuntime.package.wfsincvo.clear();
	gRuntime.package.wfsignk.clear();
	gRuntime.package.wfsignv.clear();
	gRuntime.package.wfsignvo.clear();
	gRuntime.package.wfspclk.clear();
	gRuntime.package.wfspclv.clear();
	gRuntime.package.wfspclvo.clear();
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
	hKey =  key;

//	switch( (DWORD)hKey )
//	{
//	case HKEY_CLASSES_ROOT:   hKeystr = _T("HKEY_CLASSES_ROOT");   break;
//	case HKEY_CURRENT_CONFIG: hKeystr = _T("HKEY_CURRENT_CONFIG"); break;
//	case HKEY_CURRENT_USER:   hKeystr = _T("HKEY_CURRENT_USER");   break;
//	case HKEY_LOCAL_MACHINE:  hKeystr = _T("HKEY_LOCAL_MACHINE");  break;
//	case HKEY_USERS:          hKeystr = _T("HKEY_USERS");          break;
//	}

	hKeystr = main::GetJPERegKeyName(hKey, false, false);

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
	tstring boxDir = gRuntime.dir + PATHSEP + _T("Toolbox");
	tstring cfgDir = boxDir       + PATHSEP + _T("Configs");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);
	tstring jpeDir = qwkDir       + JPESHPTH;

//	if( !path::Exists(boxDir) ) return false;
//	if( !path::Exists(cfgDir) ) return false;
	if( !path::Exists(boxDir) ) return exit;
	if( !path::Exists(cfgDir) ) return exit;

//	gContents.Lock();

	if( path::Exists(qwkDir) )
	{
		tstringIt it;
		tstring   msiDir = qwkDir + PATHSEP + _T("MSI");
		tstring   zipDir = qwkDir + PATHSEP + _T("Zip");

		tstrings                                   objs;
		main::FindFiles(qwkDir.c_str(), _T("*.*"), objs);

		if( (it = std::find(objs.begin(), objs.end(), msiDir)) != objs.end() )
		{
			main::CleanDir (hDlg, it->c_str(), _T("*.*"), false, true);
			RemoveDirectory(it->c_str());
			objs.erase(it);
		}

		if( (it = std::find(objs.begin(), objs.end(), zipDir)) != objs.end() )
		{
			main::CleanDir (hDlg, it->c_str(), _T("*.*"), false, true);
			RemoveDirectory(it->c_str());
			objs.erase(it);
		}

		if( objs.size() == 1 && objs[0] == jpeDir && !gRuntime.pkgchgd )
		{
			objs.clear();
			SetWFSCurr(qwkDir);
			SetRegCurr(0, _T(""));
			Sleep(100); // give the other threads a chance to catch up
			main::CleanDir (hDlg, qwkDir.c_str(), JPESHORT PATHSEP _T("*.*"), false, true);
		}

		if( objs.size() || gRuntime.pkgchgd )
		{
			if( save && !gRuntime.inplace )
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
			SetRegCurr(0, _T(""));
			Sleep(100); // give the other threads a chance to catch up
			main::CleanDir(hDlg, qwkDir.c_str(), _T("*.exe"),                 false, true);
			main::CleanDir(hDlg, qwkDir.c_str(), _T("*.ini"),                 false, true);
			main::CleanDir(hDlg, qwkDir.c_str(),  JPESHORT PATHSEP _T("*.*"), false, true);
		}
	}

	ClearWFSLists();

	gRuntime.dsynchd         =  false;
	gRuntime.inplace         =  false;
	gRuntime.package.pkgtype = -1;
	gRuntime.package.pkgdata = -1;

	bool   ret = NewWorkSetup(appDataIsoCmd, appDataIgnCmd, usrDataIsoCmd, usrDataIgnCmd);

	SetWFSCurr(jpeDir);
	SetRegCurr(0, _T(""));
	Sleep(100); // give the other threads a chance to catch up

//	gContents.Unlock();

	return ret;
}

// ----------------------------------------------------------------------------
bool ExtractMSI(HWND hDlg, ctstring& path, bool& quit)
{
	quit     = false;
	bool ret = msi::IsValid(path.c_str());

	if( ret )
	{
		main::SetCursor(true);
		main::SetStatusText(hDlg, main::LoadText(_T("Extracting...")));

		tstring msidir = gRuntime.wrkpath +  PATHSEP   + _T("MSI");
//		tstring pgfdir = gRuntime.wrkpath +  JPESHPTH2 +  main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES);
		tstring jpedir = gRuntime.wrkpath +  JPESHPTH;
//		tstring msifnm = string::split(path, false, false, true, false);

		CreateDirectory(msidir.c_str(),  NULL);
		main::CleanDir (hDlg, msidir.c_str(), _T("*.*"), false, true);

		msi::Init(gRuntime.hModule, hDlg, (void*)BasicDlgProc, gRuntime.hFont);

		if( (ret = msi::InstallToDirectory(hDlg, path.c_str(), msidir.c_str(), quit)) && !quit )
		{
//			CreateDirectory(pgfdir.c_str(),  NULL);

//			if( ret = main::MoveDir(msidir.c_str(), pgfdir.c_str(), false) )
			if( ret = main::MoveDir(hDlg, msidir.c_str(), jpedir.c_str(), false, true) )
			{
				GetPkgsSize(hDlg, false);
				SetAppsList(hDlg);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, true);
			}
		}

		main::CleanDir (hDlg, msidir.c_str(), _T("*.*"), false, true);
		RemoveDirectory(msidir.c_str());

		main::SetStatusText(hDlg);
		main::SetCursor();

		if( !ret )
		{
			ErrorMsg(hDlg, _T("Failed to extract the msi file's contents."), path);
		}
	}
	else
	{
		ErrorMsg(hDlg, _T("The file is not a valid msi."), path);
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool ExtractZip(HWND hDlg, ctstring& path, bool& quit)
{
	quit     = false;
	bool ret = zip::IsValid(path.c_str());

	if( ret )
	{
		main::SetCursor(true);
		main::SetStatusText(hDlg, main::LoadText(_T("Extracting...")));

		tstring zipdir = gRuntime.wrkpath +  PATHSEP   +  _T("Zip");
		tstring pgfdir = gRuntime.wrkpath +  JPESHPTH2 +   main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES);
		tstring zipfnm = string::split(path, false, false, true, false);

		CreateDirectory(zipdir.c_str(),  NULL);
		main::CleanDir (hDlg, zipdir.c_str(), _T("*.*"), false, true);

		if( ret = zip::UnZipToDirectory(hDlg, path.c_str(), zipdir.c_str(), true) )
		{
			tstrings folds, files;
			tstring  inpdir = pgfdir;
			bool     okay1  = main::FindFiles(zipdir.c_str(), _T("*.*"), folds, true,  false, false, false, true);
			bool     nook2  = main::FindFiles(zipdir.c_str(), _T("*.*"), files, false, true,  false, false, true);
			bool     okay3  = okay1 && !nook2 && folds.size() == 1 && files.size() == 0;

			if( !okay3 )
				inpdir += PATHSEP + zipfnm;

			CreateDirectory(pgfdir.c_str(), NULL);
			CreateDirectory(inpdir.c_str(), NULL);

			if( ret = main::MoveDir(hDlg, zipdir.c_str(), inpdir.c_str(), false, true) )
			{
				GetPkgsSize(hDlg, false);
				SetAppsList(hDlg);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, true);
			}
		}

		main::CleanDir (hDlg, zipdir.c_str(), _T("*.*"), false, true);
		RemoveDirectory(zipdir.c_str());

		main::SetStatusText(hDlg);
		main::SetCursor();

		if( !ret )
		{
			ErrorMsg(hDlg, _T("Failed to extract the zip file's contents."), path);
		}
	}
	else
	{
		ErrorMsg(hDlg, _T("The file is not a valid zip."), path);
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool GetAppInPkg(HWND hDlg, tstring& path)
{
	tstrings exes;
//	LPCTSTR  exts[] = { _T(".exe"), _T(".lnk"), _T(".scr") };
	LPCTSTR  exts[] = { _T(".bat"), _T(".cmd"), _T(".exe"), _T(".lnk"), _T(".scr") };
	tstring  dir    = gRuntime.wrkpath + JPESHPTH;
	bool     okay   = main::FindFiles(dir.c_str(), exts, SIZEOF(exts), true, exes);
	bool     ret    = false;

	if( okay ) // "remove" exes in JPE since they're not part of the portable file system
	{
		size_t bad = 0;

		for( size_t e = 0; e < exes.size(); e++ )
		{
			if( exes[e].find(PATHSEPC, dir.size()+1) == tstring::npos )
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
		pkgMake::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

		if( pkgMake::PopupSelApp(exes, false) )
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
bool GetAppInstall(HWND hDlg, tstring& path, bool& iszip, bool& ismsi)
{
	static LPCTSTR typs[] = { _T("Supported Files (*.exe, *.msi, *.zip)"), _T("Installers (*.exe)"), _T("Windows Installer Packages (*.msi)"), _T("Zip archives (*.zip)") };
	static LPCTSTR exts[] = { _T("*.exe;*.msi;*.zip"), _T("*.exe"), _T("*.msi"), _T("*.zip") };

	iszip = false;
	ismsi = false;

	bool    ret =  false;
	tstring ttl = _T("Browse to and select the installer, install package, or archive");
	tstring dir = _T("");
	tstring fnm = _T("");

	path =  main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true, false);

	if( path.size() )
	{
		tstring ext    =  string::split(path, false, false, false, true);
		bool    msiext = _tcsicmp(ext.c_str(), _T(".msi")) == 0;
		bool    zipext = _tcsicmp(ext.c_str(), _T(".zip")) == 0;

		if( msiext )
		{
			if( ret   = msi::IsValid(path.c_str()) )
			{
				ismsi = true;

				if( !gProps.noshowIMSI )
				{
					tstring msg = main::LoadText(_T("Installing from a .msi is new functionality, has not been fully tested, and may be buggy.\n\nDo you wish to continue ?"));

					if( msgDlg::Show(hDlg, msg, JPEAPPNM, MB_YESNO | MB_SETFOREGROUND | MB_ICONQUESTION, gRuntime.hFntMsgs, 0, &gProps.noshowIMSI) != IDYES )
						ret = false;
				}
			}
			else
			{
				ErrorMsg(hDlg, _T("The chosen .msi is not supported or is not valid."), path);
			}
		}
		else
		if( zipext )
		{
			if( ret   = zip::IsValid(path.c_str()) )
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
			if( ret   = path::IsApp(path) )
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
bool GetAppLauncher(HWND hDlg, tstring& path)
{
	bool ret = false;

//#ifdef _DEBUG
	if( gRuntime.launchs.size() )
	{
		tstrings exes;

		for( size_t l = 0; l < gRuntime.launchs.size(); l++ )
			exes.push_back(gRuntime.launchs[l]);

		// TODO: modify so a different dialog is used, or pass a flag
		//       indicating use of a launcher list rather than an app list

		pkgMake::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

		if( pkgMake::PopupSelApp(exes, true) )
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
		ErrorMsg(hDlg, _T("No in-package app launchers were found."), _T(""));
	}
//#else
//	ErrorMsg(hDlg, _T("This functionality has not yet been implemented."), _T(""));
//#endif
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
	settings.monitor   =  0;
	settings.priority  =  0;
	settings.wtype     =  0;
	settings.ltype     = -1;
	settings.vers      = -1;
	settings.exedir    =  true;

	{
		version  ver(lpth);
		settings.name  = string::totstr(ver.GetProductName());
	}

	if( ecfg && esiz )
	{
		settings.apath    =       main::GetIniSectVal(_T("Launch"), _T("Path"),        ecfg, esiz);
		settings.parms    =       main::GetIniSectVal(_T("Launch"), _T("Params"),      ecfg, esiz);
		settings.paths    =       main::GetIniSectVal(_T("Launch"), _T("Runtime"),     ecfg, esiz);
		settings.prepath  =       main::GetIniSectVal(_T("Launch"), _T("RunPrePath"),  ecfg, esiz);
		settings.postpath =       main::GetIniSectVal(_T("Launch"), _T("RunPostPath"), ecfg, esiz);
		settings.monitor  = _ttoi(main::GetIniSectVal(_T("Launch"), _T("RunMonitor"),  ecfg, esiz).c_str());
		settings.priority = _ttoi(main::GetIniSectVal(_T("Launch"), _T("RunPriority"), ecfg, esiz).c_str());
		settings.wtype    = _ttoi(main::GetIniSectVal(_T("Launch"), _T("RunType"),     ecfg, esiz).c_str());
		settings.ltype    = _ttoi(main::GetIniSectVal(_T("Launch"), _T("Type"),        ecfg, esiz).c_str());
		settings.vers     = _ttoi(main::GetIniSectVal(_T("Launch"), _T("Vers"),        ecfg, esiz).c_str());
		settings.exedir   =       main::GetIniSectVal(_T("Launch"), _T("ExeDir"),      ecfg, esiz) == _T("1");
	}
	else
	{
		GetPrivateProfileString(_T("Launch"), _T("Path"),        _T(""), text, SIZEOF(text), lcfg.c_str());
		settings.apath    = text;
		GetPrivateProfileString(_T("Launch"), _T("Params"),      _T(""), text, SIZEOF(text), lcfg.c_str());
		settings.parms    = text;
		GetPrivateProfileString(_T("Launch"), _T("Runtime"),     _T(""), text, SIZEOF(text), lcfg.c_str());
		settings.paths    = text;
		GetPrivateProfileString(_T("Launch"), _T("RunPrePath"),  _T(""), text, SIZEOF(text), lcfg.c_str());
		settings.prepath  = text;
		GetPrivateProfileString(_T("Launch"), _T("RunPostPath"), _T(""), text, SIZEOF(text), lcfg.c_str());
		settings.postpath = text;

		settings.monitor  = GetPrivateProfileInt(_T("Launch"), _T("RunMonitor"),  settings.monitor,  lcfg.c_str());
		settings.priority = GetPrivateProfileInt(_T("Launch"), _T("RunPriority"), settings.priority, lcfg.c_str());
		settings.wtype    = GetPrivateProfileInt(_T("Launch"), _T("RunType"),     settings.wtype,    lcfg.c_str());
		settings.ltype    = GetPrivateProfileInt(_T("Launch"), _T("Type"),        settings.ltype,    lcfg.c_str());
		settings.vers     = GetPrivateProfileInt(_T("Launch"), _T("Vers"),        settings.vers,     lcfg.c_str());
		settings.exedir   = GetPrivateProfileInt(_T("Launch"), _T("ExeDir"),      settings.exedir,   lcfg.c_str()) == 1;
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
//	tstring  jpepath = gRuntime.wrkpath + JPESHPTH;
	tstring  jpepath = gRuntime.wrkpath;
	gRuntime.pkgsz64 = main::SizeDir(jpepath.c_str());

	if( show )
		SendMessage(hDlg, WM_TIMER, 0, 0);

	return pkgsz64;
}

// ----------------------------------------------------------------------------
bool IsKeyIncluded(ctstring& path)
{
	if( !gRuntime.package.regredi ) return false;

	size_t plen     =   path.size(), vlen;
	bool   included = !(gRuntime.package.regexcv.size() == 1 && gRuntime.package.regexcv[0] == _T("*"));

	if( included )
	{
		for( size_t v = 0; v < gRuntime.package.regexcv.size(); v++ )
		{
			vlen = gRuntime.package.regexcv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.package.regexcv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != PATHSEPC ) continue;

			included = false;
			break;
		}
	}

	if( !included )
	{
		for( size_t v = 0; v < gRuntime.package.regincv.size(); v++ )
		{
			vlen = gRuntime.package.regincv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.package.regincv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != PATHSEPC ) continue;

			included = true;
			break;
		}
	}

	return included;
}

// ----------------------------------------------------------------------------
bool IsKeyMerged(ctstring& path)
{
	bool   merged = true;
	size_t plen   = path.size(), vlen;

	for( size_t v = 0; v < gRuntime.package.regignv.size(); v++ )
	{
		vlen = gRuntime.package.regignv[v].size();

		if( plen < vlen ) continue;
		if( _tcsnicmp(gRuntime.package.regignv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
		if( plen > vlen && path[vlen] != PATHSEPC ) continue;

		merged = false;
		break;
	}

	return merged;
}

// ----------------------------------------------------------------------------
bool IsKeyStored(ctstring& path)
{
	if( !gRuntime.package.regredi ) return false;

	size_t plen     =   path.size(), vlen;
	bool   included = !(gRuntime.package.prsexcv.size() == 1 && gRuntime.package.prsexcv[0] == _T("*"));

	if( included )
	{
		for( size_t v = 0; v < gRuntime.package.prsexcv.size(); v++ )
		{
			vlen = gRuntime.package.prsexcv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.package.prsexcv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != PATHSEPC ) continue;

			included = false;
			break;
		}
	}

	if( !included )
	{
		for( size_t v = 0; v < gRuntime.package.prsincv.size(); v++ )
		{
			vlen = gRuntime.package.prsincv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.package.prsincv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != PATHSEPC ) continue;

			included = true;
			break;
		}
	}

	return included;
}

// ----------------------------------------------------------------------------
bool IsRuntimeOkay(HWND hDlg)
{
	tstring path   = gRuntime.wrkpath + JPESHPTH2;
	tstring path32 = path + JPEDLLNM32;
	tstring path64 = path + JPEDLLNM64;
	bool    bits32 = path::Exists(path32);
	bool    bits64 = path::Exists(path64);
	bool    ret    = true;

	if( bits32 || bits64 )
	{
		version ver(bits64 ? path64 : path32);

		wstring bld    = ver.GetSpecialBuild();
		bool    ret    = bld >= L"20110404-001";

		if( !ret &&  hDlg )
		{
			ErrorMsg(hDlg, _T("The package must first be upgraded to use this feature.\n")
						   _T("Please see the readme.txt for the reason(s) why."), _T(""));
		}
	}

	return  ret;
}

// ----------------------------------------------------------------------------
void LoadCfgWFS()
{
	tchar    text[1024];
	tstrings keys, vals;
	tstring  cfgpath = gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");

	GetPrivateProfileString(_T("Registry"), _T("Data"), _T(""), text, SIZEOF(text), cfgpath.c_str());

	gRuntime.package.regtype   = GetPrivateProfileInt(_T("Registry"),    _T("Use"),          -1, cfgpath.c_str());
	gRuntime.package.regredi   = GetPrivateProfileInt(_T("Registry"),    _T("Use"),          -1, cfgpath.c_str()) == 1;
	gRuntime.package.regfill   = GetPrivateProfileInt(_T("Redirection"), _T("FillRegistry"), -1, cfgpath.c_str()) == 1;
	gRuntime.package.regmem    = GetPrivateProfileInt(_T("Redirection"), _T("MemRegistry"),  -1, cfgpath.c_str());
	gRuntime.package.regigndel = GetPrivateProfileInt(_T("Redirection"), _T("RegIgnDel"),    -1, cfgpath.c_str()) == 1;
	gRuntime.package.regmerge  = GetPrivateProfileInt(_T("Redirection"), _T("RegMerge"),     -1, cfgpath.c_str()) == 1;
	gRuntime.package.regtokens = GetPrivateProfileInt(_T("Redirection"), _T("RegTokens"),    -1, cfgpath.c_str()) == 1;
	gRuntime.package.regdbase  = GetPrivateProfileInt(_T("Redirection"), _T("RegDBase"),     -1, cfgpath.c_str()) == 1;
	gRuntime.package.regpath   = text;

	main::GetIniSectVals(_T("RegistryExclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.regexck = keys;
	gRuntime.package.regexcv = gRuntime.package.regexcvo = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("RegistryInclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.reginck = keys;
	gRuntime.package.regincv = gRuntime.package.regincvo = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("RegistryIgnore"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.regignk = keys;
	gRuntime.package.regignv = gRuntime.package.regignvo = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("RegistryTokenExclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.tokexck = keys;
	gRuntime.package.tokexcv = gRuntime.package.tokexcvo = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("RegistryTokenInclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.tokinck = keys;
	gRuntime.package.tokincv = gRuntime.package.tokincvo = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("PortableRegExclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.prsexck = keys;
	gRuntime.package.prsexcv = gRuntime.package.prsexcvo = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("PortableRegInclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.prsinck = keys;
	gRuntime.package.prsincv = gRuntime.package.prsincvo = vals;
	keys.clear();
	vals.clear();

	GetPrivateProfileString(_T("Filesystem"), _T("Data"), _T(""), text, SIZEOF(text), cfgpath.c_str());

	gRuntime.package.wfsredi   = GetPrivateProfileInt(_T("Filesystem"),  _T("Use"),           -1, cfgpath.c_str()) == 1;
	gRuntime.package.wfsexcapp = GetPrivateProfileInt(_T("Redirection"), _T("ExcludeAppDir"), -1, cfgpath.c_str()) == 1;
	gRuntime.package.wfsmerge  = GetPrivateProfileInt(_T("Redirection"), _T("WFSMerge"),      -1, cfgpath.c_str()) == 1;
	gRuntime.package.wfspath   = text;

	main::GetIniSectVals(_T("FilesystemExclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.wfsexck = keys;
	gRuntime.package.wfsexcv = gRuntime.package.wfsexcvo = vals;
	main::GetSpecialFolderPaths(gRuntime.package.wfsexcv);
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("FilesystemInclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.wfsinck = keys;
	gRuntime.package.wfsincv = gRuntime.package.wfsincvo = vals;
	main::GetSpecialFolderPaths(gRuntime.package.wfsincv);
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("FilesystemIgnore"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.wfsignk = keys;
	gRuntime.package.wfsignv = gRuntime.package.wfsignvo = vals;
	main::GetSpecialFolderPaths(gRuntime.package.wfsignv);
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("SpecialFolders"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.wfspclk = keys;
	gRuntime.package.wfspclv = gRuntime.package.wfspclvo = vals;
//	main::GetSpecialFolderPaths(gRuntime.package.wfspclv);
	keys.clear();
	vals.clear();

	gRuntime.package.prcredi = GetPrivateProfileInt(_T("Redirection"), _T("RedirMisc"), -1, cfgpath.c_str()) == 1;

	main::GetIniSectVals(_T("ChildExclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.prcexck = keys;
	gRuntime.package.prcexcv = gRuntime.package.prcexcvo = vals;
	keys.clear();
	vals.clear();

	main::GetIniSectVals(_T("ChildInclude"), 0, 0, cfgpath.c_str(), keys, vals);
	gRuntime.package.prcinck = keys;
	gRuntime.package.prcincv = gRuntime.package.prcincvo = vals;
	keys.clear();
	vals.clear();

	GetPrivateProfileString(_T("Redirection"), _T("LogPath"), _T(""), text, SIZEOF(text), cfgpath.c_str());

	gRuntime.package.logtype = GetPrivateProfileInt(_T("Redirection"), _T("Logging"), 0, cfgpath.c_str());
	gRuntime.package.logpath = text;

	if( gRuntime.package.regtype == 1 )
	{
/*		gRuntime.package.regtype =  pkgEdit::rtCustom; // default to custom

		bool regfill     =  GetPrivateProfileInt(_T("Redirection"), _T("FillRegistry"), -1, cfgpath.c_str()) == 1;
		int  regmem      =  GetPrivateProfileInt(_T("Redirection"), _T("MemRegistry"),  -1, cfgpath.c_str());
		bool regigndel   =  GetPrivateProfileInt(_T("Redirection"), _T("RegIgnDel"),    -1, cfgpath.c_str()) == 1;
		bool regmerge    =  GetPrivateProfileInt(_T("Redirection"), _T("RegMerge"),     -1, cfgpath.c_str()) == 1;
		bool regtokens   =  GetPrivateProfileInt(_T("Redirection"), _T("RegTokens"),    -1, cfgpath.c_str()) == 1;
		bool regdbase    =  GetPrivateProfileInt(_T("Redirection"), _T("RegDBase"),     -1, cfgpath.c_str()) == 1;

		if( regfill && regmem == 3 &&  regigndel &&  regmerge && regtokens && !regdbase )
			gRuntime.package.regtype  =  pkgEdit::rtBasic;        // basic - standalone
		else
		if( regfill && regmem == 3 &&  regigndel &&  regmerge && regtokens &&  regdbase )
			gRuntime.package.regtype  =  pkgEdit::rtBasicPlus;    // basic plus - concurrent
		else
		if( regfill && regmem == 3 && !regigndel && !regmerge && regtokens && !regdbase )
			gRuntime.package.regtype  =  pkgEdit::rtRestricted;   // restricted - standalone isolated
		else
		if( regfill && regmem == 3 && !regigndel && !regmerge && regtokens &&  regdbase )
			gRuntime.package.regtype  =  pkgEdit::rtSandbox;      // sandbox - concurrent isolated
		else
		if( regfill && regmem == 5 &&  regigndel &&  regmerge && regtokens && !regdbase )
			gRuntime.package.regtype  =  pkgEdit::rtReadonly;     // read-only - standalone
		else
		if( regfill && regmem == 5 &&  regigndel && !regmerge && regtokens && !regdbase )
			gRuntime.package.regtype  =  pkgEdit::rtReadonlyPlus; // read-only restricted - standalone isolated*/
		gRuntime.package.regtype = pkgEdit::GetRegType(gRuntime.package);
	}
	else
	if( gRuntime.package.regtype > 1 || gRuntime.package.regtype < 0 )
	{
		gRuntime.package.regtype = pkgEdit::rtCustom;
	}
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
				WritePrivateProfile(sects[s].c_str(), tkeys[k].c_str(), (LPCTSTR)NULL, toCfg);

			for( size_t k = 0; k < fkeys.size(); k++ )
			{
				if( std::find(tkeys.begin(), tkeys.end(), fkeys[k]) != tkeys.end() )
					WritePrivateProfile(sects[s].c_str(), fkeys[k].c_str(), fvals[k], toCfg);
			}
		}
		else
		{
			WritePrivateProfile(sects[s].c_str(), fkeys, fvals, toCfg);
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
	case IDC_NONE:     gRuntime.package.pkgtype =  0; break;
	case IDC_BASIC:    gRuntime.package.pkgtype =  1; break;
	case IDC_SANDBOX:  gRuntime.package.pkgtype =  3; break;
	case IDC_USERPROF: gRuntime.package.pkgtype =  5; break;
	case IDC_ALLUSERS: gRuntime.package.pkgtype =  6; break;
	case IDC_CDRIVE:   gRuntime.package.pkgtype =  7; break;
	default:           gRuntime.package.pkgtype = -1; break;
	}

	if( appDataIgnCmd == IDC_SANDBOX )
		gRuntime.package.pkgtype++;

	switch( usrDataIsoCmd )
	{
	case IDC_NONE:     gRuntime.package.pkgdata =  0; break;
	case IDC_BASIC:    gRuntime.package.pkgdata =  1; break;
	case IDC_SANDBOX:  gRuntime.package.pkgdata =  3; break;
	default:           gRuntime.package.pkgdata = -1; break;
	}

	if( usrDataIgnCmd == IDC_SANDBOX )
		gRuntime.package.pkgdata++;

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
	tstring boxDir = gRuntime.dir + PATHSEP + _T("Toolbox");
	tstring cfgDir = boxDir       + PATHSEP + _T("Configs");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);
	tstring jpeDir = qwkDir       + JPESHPTH;

	if( path::Exists(boxDir) == false ) return false;
	if( path::Exists(cfgDir) == false ) return false;

	CreateDirectory(qwkDir.c_str(), NULL);
	CreateDirectory(jpeDir.c_str(), NULL);

//	int      logtype    = gRuntime.package.logtype;
//	tstring  dlltype    = logtype == 2 ? _T("dbg") : (logtype == 1 ? _T("log") : _T("min"));
//	tstring  dllCurPath = gRuntime.dir +  PATHSEP  + _T("Runtime") + PATHSEP + _T("jauntePE") + PATHSEP + dlltype + PATHSEP + JPEDLLNM32;
//	tstring  dllNewPath = jpeDir       +  PATHSEP  +  JPEDLLNM32;

//	CopyFile(dllCurPath.c_str(), dllNewPath.c_str(), FALSE);

	if( appDataIsoCmd <= 0 )
	{
		switch( gRuntime.package.pkgtype )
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
		switch( gRuntime.package.pkgdata )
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

	tstring appCurPath = PATHSEP;
	tstring usrCurPath = PATHSEP;
	tstring cfgNewPath = jpeDir + PATHSEP + _T("JauntePE_jauntePE.ini");

	switch( appDataIsoCmd )
	{
	case IDC_NONE:     type = 0; appCurPath += _T("_1None_1None.ini");                break;
	case IDC_BASIC:    type = 1; appCurPath += _T("_2Basic_1None.ini");               break;
	case IDC_SANDBOX:  type = 3; appCurPath += _T("_4Restricted_1None.ini");          break;
	case IDC_USERPROF: type = 5; appCurPath += _T("_UserProf_JauntePE_jauntePE.ini"); break;
	case IDC_ALLUSERS: type = 6; appCurPath += _T("_AllUsers_JauntePE_jauntePE.ini"); break;
	case IDC_CDRIVE:   type = 7; appCurPath += _T("_CDrive_JauntePE_jauntePE.ini");   break;
	default:                     appCurPath += _T("_Default_JauntePE_jauntePE.ini");  break;
	}

	if( aign ) type++;

	switch( usrDataIsoCmd )
	{
	case IDC_NONE:    data =  0;            usrCurPath += _T("_1None_1None.ini");       break;
	case IDC_BASIC:   data = !uign ? 1 : 2; usrCurPath += _T("_1None_2Basic.ini");      break;
	case IDC_SANDBOX: data = !uign ? 3 : 4; usrCurPath += _T("_1None_4Restricted.ini"); break;
	default:                                usrCurPath  = _T("");                       break;
	}

	if( data == -1 )
	{
		tstring  cfgCurPath = cfgDir + appCurPath;
		CopyFile(cfgCurPath.c_str(),   cfgNewPath.c_str(), FALSE);
	}
	else
	{
		tstring  appNewPath = jpeDir + appCurPath;
		tstring  usrNewPath = jpeDir + usrCurPath;
		appCurPath          = cfgDir + appCurPath;
		usrCurPath          = cfgDir + usrCurPath;
		tstring  cfgCurPath = cfgDir + PATHSEP + _T("_0Base_0Base.ini");

		CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);
		CopyFile(appCurPath.c_str(), appNewPath.c_str(), FALSE);
		CopyFile(usrCurPath.c_str(), usrNewPath.c_str(), FALSE);

		if( !aign )
			WritePrivateProfile(_T("FilesystemIgnore"), (LPCTSTR)NULL, (LPCTSTR)NULL, appNewPath);

		if( !uign )
			WritePrivateProfile(_T("FilesystemIgnore"), (LPCTSTR)NULL, (LPCTSTR)NULL, usrNewPath);

		MergeCfg(appNewPath, cfgNewPath, _T(""));
		MergeCfg(usrNewPath, cfgNewPath, type == 0 ? _T("") : _T("FilesystemExclude"));

		DeleteFile(appNewPath.c_str());
		DeleteFile(usrNewPath.c_str());

		if( aign || uign )
		{
			tstrings keys, vals;
			main::GetIniSectVals(_T("FilesystemIgnore"), 0, 0, cfgNewPath.c_str(), keys, vals);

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

	WritePrivateProfile(_T("Package"), _T("Type"), stype, cfgNewPath);
	WritePrivateProfile(_T("Package"), _T("Data"), sdata, cfgNewPath);
	WritePrivateProfile(_T("Package"), _T("Vers"), svers, cfgNewPath);

	return true;
}

// ----------------------------------------------------------------------------
bool OpnPkg(HWND hDlg, ctstring& path, bool dsynchd, bool inplace)
{
	#if CURPACKAGVERS >=  5
	{
		tstring jpecfg =  path  + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
		int     vers   = (int)GetPrivateProfileInt(_T("Package"), _T("Vers"), -2, jpecfg.c_str());
		bool    okay   =  vers >= 5;

		if( !okay )
		{
			ErrorMsg(hDlg, _T("Due to a change in the portable file system layout, this version of ") JPEAPPNM _T(" only supports package folders created by version 0.6.7 or newer."), path);
			return false;
		}
	}
	#endif

	if( !ClearWork(hDlg, true, false) ) return false;

	bool okay = gRuntime.inplace = inplace;

	if( inplace )
	{
		gRuntime.wrkpath = path;
	}
	else
	{
		main::SetCursor(true);
		main::SetStatusText(hDlg, main::LoadText(_T("Loading...")));

		gRuntime.wrkpath = gRuntime.dir     + PATHSEP + _T("Toolbox") + PATHSEP + _T("Quickie");

		tstring  opnpath = path             + JPESHPTH;
		tstring  wrkpath = gRuntime.wrkpath + JPESHPTH;
		okay             = dsynchd ? SyncDirs(hDlg, opnpath, wrkpath) : main::CopyDir(hDlg, opnpath.c_str(), wrkpath.c_str(), false, true);

		if( !okay )
		{
			main::SetCursor();
			main::SetStatusText(hDlg);

			ErrorMsg (hDlg, _T("Failed to copy the package folder's contents into the work folder.\n\n")
							_T("The work folder will be reset so you may try again if you wish."), path);

			ClearWork(hDlg, false, false);
		}
	}

	if( okay )
	{
		AddRecent  (path, dsynchd, inplace);
		GetPkgsSize(hDlg, false);
		SetAppsList(hDlg, path.c_str());
		SetCfgsList(hDlg);
		SetTitle   (hDlg, false, false);
		SelApp     (hDlg, 0);
		LoadCfgWFS ();

		main::SetStatusText(hDlg);
		main::SetCursor();
	}

	return okay;
}

// ----------------------------------------------------------------------------
bool PkgCfgUpdate(ctstring& pkgname, const pkgcfg& package)
{
//#ifndef _DEBUG
//	return false;
//#endif

	tstring cfgpath = gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");

	if( package.regredi   != gRuntime.package.regredi )
		WritePrivateProfile(_T("Registry"),            _T("Use"),           package.regredi,   cfgpath);
	if( package.regpath   != gRuntime.package.regpath )
		WritePrivateProfile(_T("Registry"),            _T("Data"),          package.regpath,   cfgpath);
	if( package.regdbase  != gRuntime.package.regdbase )
		WritePrivateProfile(_T("Redirection"),         _T("RegDBase"),      package.regdbase,  cfgpath);
	if( package.regfill   != gRuntime.package.regfill )
		WritePrivateProfile(_T("Redirection"),         _T("FillRegistry"),  package.regfill,   cfgpath);
	if( package.regigndel != gRuntime.package.regigndel )
		WritePrivateProfile(_T("Redirection"),         _T("RegIgnDel"),     package.regigndel, cfgpath);
	if( package.regmem    != gRuntime.package.regmem )
		WritePrivateProfile(_T("Redirection"),         _T("MemRegistry"),   package.regmem,    cfgpath);
	if( package.regmerge  != gRuntime.package.regmerge )
		WritePrivateProfile(_T("Redirection"),         _T("RegMerge"),      package.regmerge,  cfgpath);
	if( package.regtokens != gRuntime.package.regtokens )
		WritePrivateProfile(_T("Redirection"),         _T("RegTokens"),     package.regtokens, cfgpath);
	if( package.regexck   != gRuntime.package.regexck ||
		package.regexcvo  != gRuntime.package.regexcvo )
		WritePrivateProfile(_T("RegistryExclude"),      package.regexck,    package.regexcvo,  cfgpath);
	if( package.reginck   != gRuntime.package.reginck ||
		package.regincvo  != gRuntime.package.regincvo )
		WritePrivateProfile(_T("RegistryInclude"),      package.reginck,    package.regincvo,  cfgpath);
	if( package.regignk   != gRuntime.package.regignk ||
		package.regignvo  != gRuntime.package.regignvo )
		WritePrivateProfile(_T("RegistryIgnore"),       package.regignk,    package.regignvo,  cfgpath);
	if( package.tokexck   != gRuntime.package.tokexck ||
		package.tokexcvo  != gRuntime.package.tokexcvo )
		WritePrivateProfile(_T("RegistryTokenExclude"), package.tokexck,    package.tokexcvo,  cfgpath);
	if( package.tokinck   != gRuntime.package.tokinck ||
		package.tokincvo  != gRuntime.package.tokincvo )
		WritePrivateProfile(_T("RegistryTokenInclude"), package.tokinck,    package.tokincvo,  cfgpath);
	if( package.prsexck   != gRuntime.package.prsexck ||
		package.prsexcvo  != gRuntime.package.prsexcv )
		WritePrivateProfile(_T("PortableRegExclude"),   package.prsexck,    package.prsexcvo,  cfgpath);
	if( package.prsinck   != gRuntime.package.prsinck ||
		package.prsincvo  != gRuntime.package.prsincvo )
		WritePrivateProfile(_T("PortableRegInclude"),   package.prsinck,    package.prsincvo,  cfgpath);

	if( package.wfsredi   != gRuntime.package.wfsredi )
		WritePrivateProfile(_T("Filesystem"),          _T("Use"),           package.wfsredi,   cfgpath);
	if( package.wfspath   != gRuntime.package.wfspath )
		WritePrivateProfile(_T("Filesystem"),          _T("Data"),          package.wfspath,   cfgpath);
	if( package.wfsexcapp != gRuntime.package.wfsexcapp )
		WritePrivateProfile(_T("Redirection"),         _T("ExcludeAppDir"), package.wfsexcapp, cfgpath);
	if( package.wfsmerge  != gRuntime.package.wfsmerge )
		WritePrivateProfile(_T("Redirection"),         _T("WFSMerge"),      package.wfsmerge,  cfgpath);
	if( package.wfsexck   != gRuntime.package.wfsexck ||
		package.wfsexcvo  != gRuntime.package.wfsexcvo )
		WritePrivateProfile(_T("FilesystemExclude"),    package.wfsexck,    package.wfsexcvo,  cfgpath);
	if( package.wfsinck   != gRuntime.package.wfsinck ||
		package.wfsincvo  != gRuntime.package.wfsincvo )
		WritePrivateProfile(_T("FilesystemInclude"),    package.wfsinck,    package.wfsincvo,  cfgpath);
	if( package.wfsignk   != gRuntime.package.wfsignk ||
		package.wfsignvo  != gRuntime.package.wfsignvo )
		WritePrivateProfile(_T("FilesystemIgnore"),     package.wfsignk,    package.wfsignvo,  cfgpath);
	if( package.wfspclk   != gRuntime.package.wfspclk ||
		package.wfspclvo  != gRuntime.package.wfspclvo )
		WritePrivateProfile(_T("SpecialFolders"),       package.wfspclk,    package.wfspclvo,  cfgpath);

	if( package.prcredi   != gRuntime.package.prcredi )
		WritePrivateProfile(_T("Redirection"),         _T("RedirMisc"),     package.prcredi,   cfgpath);
	if( package.prcexck   != gRuntime.package.prcexck ||
		package.prcexcvo  != gRuntime.package.prcexcvo )
		WritePrivateProfile(_T("ChildExclude"),         package.prcexck,    package.prcexcvo,  cfgpath);
	if( package.prcinck   != gRuntime.package.prcinck ||
		package.prcincvo  != gRuntime.package.prcincvo )
		WritePrivateProfile(_T("ChildInclude"),         package.prcinck,    package.prcincvo,  cfgpath);

	if( package.logtype   != gRuntime.package.logtype )
	{
		LPCTSTR  jrtdir = NULL;
		switch(  package.logtype )
		{
		case 1:  jrtdir = _T("log"); break;
		case 2:  jrtdir = _T("dbg"); break;
		default: jrtdir = _T("min"); break;
		}

		tstring  jrtfrp   = gRuntime.dir     + PATHSEP + _T("Runtime") + PATHSEP + _T("jauntePE") + PATHSEP + jrtdir + PATHSEP;
		tstring  jrtfrp32 = jrtfrp           + JPEDLLNM32;
		tstring  jrtfrp64 = jrtfrp           + JPEDLLNM64;
		tstring  jrttop   = gRuntime.wrkpath + JPESHPTH2;
		tstring  jrttop32 = jrttop           + JPEDLLNM32;
		tstring  jrttop64 = jrttop           + JPEDLLNM64;
		bool     jrthas32 = path::Exists(jrttop32);
		bool     jrthas64 = path::Exists(jrttop64);

		if( jrthas32 )
			CopyFile(jrtfrp32.c_str(), jrttop32.c_str(), FALSE);

		if( jrthas64 )
			CopyFile(jrtfrp64.c_str(), jrttop64.c_str(), FALSE);
	}

	if( package.logtype   != gRuntime.package.logtype )
		WritePrivateProfile(_T("Redirection"),         _T("Logging"),       package.logtype,   cfgpath);
	if( package.logpath   != gRuntime.package.logpath )
		WritePrivateProfile(_T("Redirection"),         _T("LogPath"),       package.logpath,   cfgpath);

	gRuntime.pkgname = pkgname;
	gRuntime.package = package;

	return true;
}

// ----------------------------------------------------------------------------
bool PkgRegInit(LPCTSTR path)
{
	tstring jpereg = path ? path : gRuntime.wrkpath + JPESHPTH2 + _T("jauntePE.reg");
	bool    share  = gRuntime.package.regtype == pkgEdit::rtBasicPlus || gRuntime.package.regtype == pkgEdit::rtSandbox;

	return  jpeRegKey::Init(jpereg.c_str(), share);
}

// ----------------------------------------------------------------------------
void PkgRegDeInit()
{
	jpeRegKey::DeInit();
}

// ----------------------------------------------------------------------------
void RemoveRecent(ctstring& path, bool dsynchd, bool inplace)
{
	tstring   rpath = dsynchd ? TAGDSYNCHD + path : (inplace ? TAGINPLACE + path : path);
	tstringIt it    = std::find(gProps.recents.begin(), gProps.recents.end(), rpath);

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
	int    launcher;
	HWND   hApps   =   GetDlgItem(hDlg, IDC_APPS);
	LVITEM lvi     = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0 };

	if( !ListView_GetItem(hApps, &lvi) )             return;
		launcher   =  (int)(lvi.lParam & ~LVFF_FANCY_MASK);
	if( launcher  >=  (int)gRuntime.launchs.size() ) return;
	if( launcher  <    0 )                           return;

	tstring pkgexe =   gRuntime.launchs[launcher];
	tstring exefnm =   string::split(pkgexe, false, false, true, true);
	tstring wrkexe =   gRuntime.wrkpath + PATHSEP + exefnm;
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
#ifdef _DEBUGRUN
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

		static runAppData rad;
#else
		runAppData rad;
#endif

		rad.hMain  = hDlg;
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
		tstring jpecfg  = gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
		tstring cfgsav  = gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE_save.ini");

		if( install )
		{
			tstring  runcfg = gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + _T("Configs") + PATHSEP + _T("_Install_JauntePE_jauntePE.ini");

			MoveFile(jpecfg.c_str(), cfgsav.c_str());
			CopyFile(runcfg.c_str(), jpecfg.c_str(), FALSE);

			if( gRuntime.package.regtype == pkgEdit::rtBasicPlus || gRuntime.package.regtype == pkgEdit::rtSandbox )
				WritePrivateProfile(_T("Redirection"), _T("RegDBase"), (int)1, jpecfg);

			WritePrivateProfile(_T("Redirection"), _T("RegTokens"), gRuntime.package.regtokens, jpecfg);
			WritePrivateProfile(_T("Redirection"), _T("Logging"),   gRuntime.package.logtype,   jpecfg);
			WritePrivateProfile(_T("Redirection"), _T("LogPath"),   gRuntime.package.logpath,   jpecfg);
		}

		if( !RunAppWatch(rad) )
			ErrorMsg(hDlg, _T("Failed to start the launcher to run the app."), launch);

		if( install )
		{
			DeleteFile(jpecfg.c_str());
			MoveFile  (cfgsav.c_str(), jpecfg.c_str());
		}

		GetPkgsSize(hDlg, true);
		SetCfgsList(hDlg);

		if( install && !rad.quit )
			AddApp(hDlg, IDC_LAUNCHPKG, NULL);
	}
	else
	{
		ErrorMsg(hDlg, _T("Failed to copy the launcher into the work folder."), launch);
	}
}

// ----------------------------------------------------------------------------
bool RunAppWatch(runAppData& rad)
{
#ifdef _DEBUGRUN
	CreateDialogParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_RUN_APP), rad.hFocus, RunAppDlgProc, (LPARAM)&rad);
	bool   okay = true;
#else
//	bool   okay = DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_MAIN_RUN_APP), rad.hFocus, RunAppDlgProc, (LPARAM)&rad) == IDOK;
	bool   okay = dlg::CreateModal(gRuntime.hModule, rad.hFocus, IDD_MAIN_RUN_APP, RunAppDlgProc, (LPARAM)&rad, gRuntime.hFont) == IDOK;
#endif
	return okay;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK RunAppDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			runAppData* pRAD = (runAppData*)lParam;

			SetWindowLong(hDlg, GWL_USERDATA, (LONG)pRAD);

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
				{
#ifdef _DEBUGRUN
					DestroyWindow(hDlg);
#else
					EndDialog(hDlg, IDCANCEL);
#endif
				}
			}

			dlg::Init(hDlg);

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
					{
#ifdef _DEBUGRUN
						DestroyWindow(hDlg);
#else
						EndDialog(hDlg, IDOK);
#endif
						runAppData* pRAD = (runAppData*)GetWindowLong(hDlg, GWL_USERDATA);

						if( pRAD )
							pRAD->quit = true;
					}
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
	CoInitialize(0);

	DWORD       rc   =  pParam != NULL ? 0 : 1;
	runAppData* pRAD = (runAppData*)pParam;

	if( pRAD )
	{
		dlg::SetIcon(pRAD->hMain, IDI_MAIN, 1);

		if( !RunAppWatchJob(pRAD->hMain, pRAD->hMsg, pRAD->launch, pRAD->parms, pRAD->unpkgd, pRAD->quit, pRAD->rc, pRAD->le) )
		{
			if( IsWindow (pRAD->hMsg) )
				EndDialog(pRAD->hMsg, IDOK);

			if( pRAD->rc == 1 )
			{
				LPVOID  buf = NULL;
				FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
							  NULL, pRAD->le, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&buf, 0, NULL);
				tstring msg = tstring(_T("The app launcher failed to start.\n\n")) + (LPCTSTR)buf;
				size_t  pos = msg.find(_T("%1"));
				if( pos != tstring::npos )
					msg.replace(pos, 2, main::LoadText(_T("this program")));
				ErrorMsg (pRAD->hMain, msg, _T(""), MB_OK | MB_ICONWARNING);
				LocalFree(buf);
			}

			rc = pRAD->rc;
		}
	}

	dlg::Quit(pRAD->hMain, 1);

	CoUninitialize();

	return rc;
}

//HANDLE ElevatedAccessOn (bool& aon);
//void   ElevatedAccessOff(bool  aon, HANDLE hToken);

// ----------------------------------------------------------------------------
bool RunAppWatchJob(HWND hMain, HWND hMsg, ctstring& launch, ctstring& parms, bool unpkgd, const bool& quit, int& rc, DWORD& le)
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
//	if( CreateProcess(launch.c_str(), (LPTSTR)cmdline.c_str(), NULL, NULL, FALSE, CREATE_SUSPENDED | NORMAL_PRIORITY_CLASS, NULL, NULL, &si, &pi) )
	if( CreateProcess(launch.c_str(), (LPTSTR)cmdline.c_str(), NULL, NULL, FALSE, CREATE_SUSPENDED | NORMAL_PRIORITY_CLASS | CREATE_BREAKAWAY_FROM_JOB, NULL, NULL, &si, &pi) )
#endif
	{
		HANDLE hJob = CreateJobObject(NULL, JPEAPPNM _T("_RunAppWatchJob"));

		if( hJob )
		{
			HANDLE hCompPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, 0, 0, 1);

			if( hCompPort )
			{
				JOBOBJECT_ASSOCIATE_COMPLETION_PORT jacp = { 0, hCompPort };

				if( SetInformationJobObject(hJob, JobObjectAssociateCompletionPortInformation, &jacp, sizeof(jacp)) )
				{
					if( AssignProcessToJobObject(hJob, pi.hProcess) )
					{
						DWORD       nbt = 0;
						ULONG_PTR   ck  = 0;
						OVERLAPPED* pO  = NULL;

						ResumeThread(pi.hThread);

						SetTitle(hMain, true);
						main::SetCursor(true);
						main::SetStatusText(hMain, main::LoadText(_T("Running...")));

						if( !unpkgd )
						{
							while( !DeleteFile(launch.c_str()) )
								Sleep(250);
						}

						while( !quit )
						{
							if( GetQueuedCompletionStatus(hCompPort, &nbt, &ck, &pO, 500) )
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

						main::SetStatusText(hMain);
						main::SetCursor();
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
	if( gRuntime.inplace )
		return true;

	tstring wrkjpe = wrkdir  +  JPESHPTH;
	tstring pkgjpe = pkgdir  +  JPESHPTH;

	if( saveJPE )
	{
		bool    useSync      =  gRuntime.dsynchd; // not thoroughly tested yet
		tchar   savjpe[1024] = _T("");
		bool    savokay      = !useSync && GetTempFileName(pkgdir.c_str(), JPESHORT, 0, savjpe) > 0;
		LPCTSTR errmsg       = _T("Failed to save the work folder's contents into the package folder.");
		tstring dstjpe       =  pkgjpe;
		pkgjpe               =  savokay ? savjpe : pkgjpe;

		if( savokay )
			DeleteFile (pkgjpe.c_str());

		CreateDirectory(pkgjpe.c_str(), NULL);

		if( useSync )
		{
			if( !SyncDirs(hDlg, wrkjpe, pkgjpe) )
			{
				ErrorMsg(hDlg, errmsg, pkgdir);
				return false;
			}
		}
		else
		if( main::CopyDir(hDlg, wrkjpe.c_str(), pkgjpe.c_str(), false, true) )
		{
			if( savokay )
			{
				main::CleanDir (hDlg, dstjpe.c_str(), _T("*.*"), false, true);
				main::MoveDir  (hDlg, pkgjpe.c_str(), dstjpe.c_str(), false, true);
				RemoveDirectory(pkgjpe.c_str());
				pkgjpe = dstjpe;
			}
		}
		else
		{
			if( savokay )
			{
				main::CleanDir (hDlg, pkgjpe.c_str(), _T("*.*"), false, true);
				RemoveDirectory(pkgjpe.c_str());
				pkgjpe = dstjpe;
			}

			ErrorMsg(hDlg, errmsg, pkgdir);
			return false;
		}
	}

	tstrings exes;

	if( main::FindFiles(wrkdir.c_str(), _T("*.exe"), exes) )
	{
		tstring pkgexe, pkgini;

		for( size_t e = 0; e < exes.size(); e++ )
		{
			pkgexe = pkgdir + PATHSEP + string::split(exes[e], false, false, true, true);
			pkgini = pkgdir + PATHSEP + string::split(exes[e], false, false, true, false) + _T("_jauntePE.ini");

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
			delexe = pkgdir + PATHSEP + string::split(gRuntime.deletes[d], false, false, true, true);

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
	tstring name     =  gRuntime.pkgname;
	tstring title    = _T("Browse into the folder to save the package folder into");
	tstring begpath  =  gRuntime.pkgpath + PATHSEP + _T("..");
	tstring pkgpath  =  main::GetSaveFile(hDlg, NULL, NULL, 0, title.c_str(), false, begpath, name, false);
	bool    ret      =  pkgpath.size() > 0;

	if( ret && !(ret = !path::Exists(pkgpath)) )
		ErrorMsg(hDlg, _T("A file system entry with the same name as the new package folder already exists."), pkgpath);

	if( ret && !(ret =  CreateDirectory(pkgpath.c_str(), NULL) == TRUE) )
		ErrorMsg(hDlg, _T("Failed to create the new package folder."), pkgpath);

	if( ret &&   gRuntime.pkgpath.size() > 0 )
		ret =    SavePkg(hDlg, gRuntime.pkgpath, pkgpath, false, true);

	if( ret )
	{
		bool dsynchd     = gRuntime.dsynchd;
		bool inplace     = gRuntime.inplace;
		gRuntime.dsynchd = false;
		gRuntime.inplace = false;
		ret              = SavePkg(hDlg, wrkdir, pkgpath, false, true);
		gRuntime.dsynchd = dsynchd;
		gRuntime.inplace = inplace;

		if( ret )
		{
			if( inplace )
				gRuntime.wrkpath = pkgpath;

			AddRecent(pkgpath, dsynchd, inplace);
			GetPkgsSize(hDlg,  false);
			SetAppsList(hDlg,  pkgpath.c_str());
			SetCfgsList(hDlg);
			SetTitle   (hDlg,  false, false);
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool SavePkgPrompted(HWND hDlg, ctstring& wrkdir)
{
	bool ret;

	if( ret = path::Exists(wrkdir) ) // defaults to "can continue" if exists, otherwise no
	{
		tstrings                                   pths;
		main::FindFiles(wrkdir.c_str(), _T("*.*"), pths);

		if( pths.size () == 1 && pths[0] == (wrkdir + JPESHPTH) )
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

		ListView_SetItemState (hLV, (WPARAM)-1, 0,     state);
		ListView_SetItemState (hLV,  item,      state, state);
		ListView_EnsureVisible(hLV,  item,      FALSE);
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
		tstring  wfscurr = gRuntime.wrkpath + JPESHPTH;

		SetWFSCurr(wfscurr);
		SetTitle(hDlg, gRuntime.pkgchgd, gRuntime.jpechgd);

		if( !newPkg )
		{
			tstring cfg              = tstring(path) + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
			gRuntime.package.pkgtype = GetPrivateProfileInt(_T("Package"), _T("Type"), -1, cfg.c_str());
			gRuntime.package.pkgdata = GetPrivateProfileInt(_T("Package"), _T("Data"), -1, cfg.c_str());
		}
	}

	tstring lcur   = gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + JPERUNNM32;
	version ver(lcur);
	tstring cbld   = string::totstr(ver.GetSpecialBuild());

	if( gRuntime.pkgpath.size() )
		AddAppsList(hDlg, gRuntime.pkgpath, 0, cbld);

	if( !gRuntime.inplace )
	{
		tstring boxDir = gRuntime.dir + PATHSEP + _T("Toolbox");
		tstring qwkDir = boxDir       + main::QuickDir(true, false);

//		AddAppsList(hDlg, qwkDir, 1);
		AddAppsList(hDlg, qwkDir, 0, cbld);
	}

	if( ListView_GetItemCount(hApps) == 0 )
	{
		// NOTE: do something here to get the group label shown plus
		//       to indicate to the user that no launchers were found
	}
}

// ----------------------------------------------------------------------------
void SetCfgsList(HWND hDlg, int tab, bool szonly, bool updonly, bool updpaths)
{
	HWND hApps  =  GetDlgItem(hDlg,  IDC_APPS);
	HWND hTabs  =  GetDlgItem(hDlg,  IDC_TABS);
	HWND hCfgs  =  GetDlgItem(hDlg,  IDC_SETTINGS);
	HWND hCPFS  =  GetDlgItem(hDlg,  IDC_CONTENTS);
	HWND hCReg  =  GetDlgItem(hDlg,  IDC_REGISTRY);
	HWND hLogC  =  GetDlgItem(hDlg,  IDC_LOGCONTS);
	int  cstab  =  TabCtrl_GetCurSel(hTabs);

	if(  cstab !=  tab && tab != -1 ) return;
	if(  tab   == -1 )                tab     = cstab;
	if(  tab   !=  TABREGISTRY )      updonly = false;

	if( szonly )
	{
		if( tab == TABPACKAGE )
		{
			tstring    lvtext;
			tstring    lvtab =  _T("  ");
			tstring    size  =   string::tosize(gRuntime.pkgsz64);
			lvtext           =   lvtab + main::LoadText(_T("Size:"));
			LVFINDINFO fi    = { LVFI_STRING, lvtext.c_str(), 0, 0, 0, 0 };
			int        item  =   ListView_FindItem(hCfgs, -1, &fi);

			if( item != -1 )
				ListView_SetItemText(hCfgs, item, 1, (LPTSTR)size.c_str());
		}

		return;
	}

	tchar curText[1024] =     _T("");
	HWND  hWnds []      =    { hCfgs, hCfgs, hCPFS, hCReg, hLogC };
	bool  select[]      =    { false, false, true,  true,  false };
	HWND  curList       =      tab >= 0 && tab < (int)SIZEOF(hWnds) ? hWnds[tab] : NULL;
	int   curItem       =      curList && select[tab] ? ListView_GetNextItem(curList, (WPARAM)-1, LVNI_SELECTED) : -1;
	if(   curItem      != -1 ) ListView_GetItemText(curList, curItem, 0, curText, SIZEOF(curText));

	SendMessage(curList, WM_SETREDRAW, FALSE, 0);

	if( !updonly )
		ListView_DeleteAllItems(curList);

	switch( tab )
	{
	case TABPACKAGE:  SetCfgsListPackage (hDlg, hCfgs);                    break;
	case TABLAUNCHER: SetCfgsListLauncher(hDlg, hCfgs, hApps);             break;
	case TABCONTENTS: SetCfgsListContents(hDlg, hCPFS, updpaths);          break;
	case TABREGISTRY: SetCfgsListRegistry(hDlg, hCReg, updpaths, updonly); break;
	case TABLOGGING:  SetCfgsListLogging (hDlg, hLogC);                    break;
	}

	if( curItem != -1 && !updonly )
	{
		tchar                                     text[1024] = _T("");
		ListView_GetItemText(curList, curItem, 0, text, SIZEOF(text));

		if( *text && *curText && _tcscmp(text, curText) == 0 )
		{
			SelItem(curList, curItem);
		}
		else
		{
			LVFINDINFO fi   = { LVFI_STRING, curText, 0, 0, 0, 0 };
			int        item =   ListView_FindItem(curList, -1, &fi);

			if( item != -1 )
				SelItem(curList, item);
		}
	}

	SendMessage(curList, WM_SETREDRAW, TRUE, 0);
}

// ----------------------------------------------------------------------------
void SetCfgsListPackage(HWND hDlg, HWND hCfgs)
{
	tstring lvtext;
	tchar   txtbuff[1024];

	tstring lvtab     = _T("  ");
	LVITEM  lvi       = { LVIF_TEXT | LVIF_PARAM, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	int     curcfg    = -1;
	bool    curdll32  =  false;
	bool    curdll64  =  false;
	bool    fnddll32  =  false;
	bool    fnddll64  =  false;
	int     rtptype   =  gRuntime.package.pkgtype;
	int     rtpdata   =  gRuntime.package.pkgdata;
	tstring notcurr   =  main::LoadText(_T("< not current >"));
	tstring notgivn   =  main::LoadText(_T("< not given >"));
	tstring notused   =  main::LoadText(_T("< not in use >"));
	tstring unknown   =  main::LoadText(_T("< unknown >"));
	tstring appmsg1   =  main::LoadText(_T("Almost all changes are stored portably."));
	tstring applvl0   =  main::LoadText(_T("Most changes are stored portably.")) + _T(" ");
	tstring applvl1   =  main::LoadText(_T("No changes are stored portably.")) + _T(" ");
	tstring applvl2   =  main::LoadText(_T("App Data, Program Files, and Windows changes are stored portably.")) + _T(" ");
	tstring applvl3   =  appmsg1 + _T(" ");
	tstring applvl5   =  appmsg1 + _T(" ");
	tstring applvl6   =  appmsg1 + _T(" ");
	tstring applvl7   =  appmsg1 + _T(" ");
	tstring appiso0   =  main::LoadText(_T("All system folder's contents are visible."));
	tstring appiso1   =  main::LoadText(_T("The Program Files system folder's contents are not visible."));
	tstring usrlvl0   =  main::LoadText(_T("Most changes are stored portably.")) + _T(" ");
	tstring usrlvl1   =  main::LoadText(_T("No changes are stored portably.")) + _T(" ");
	tstring usrlvl2   =  main::LoadText(_T("Documents changes are stored portably.")) + _T(" ");
	tstring usrlvl3   =  appmsg1 + _T(" ");
	tstring usrlvl5   =  appmsg1 + _T(" ");
	tstring usrlvl6   =  appmsg1 + _T(" ");
	tstring usrlvl7   =  appmsg1 + _T(" ");
	tstring usriso0   =  main::LoadText(_T("All system folder's contents are visible."));
	tstring usriso1   =  main::LoadText(_T("The Documents system folder's contents are not visible."));
	tstring pkgdir    =  string::split(gRuntime.pkgpath, true, true);
	tstring jpepath   =  gRuntime.wrkpath + JPESHPTH;
	tstring cfgpath   =  gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
	LPTSTR  pkgname   = (LPTSTR)(gRuntime.pkgname.size() ? gRuntime.pkgname.c_str() : notgivn.c_str());
	LPTSTR  pkgpath   = (LPTSTR)(gRuntime.pkgpath.size() ? pkgdir.c_str() : notgivn.c_str());
	tstring pkgtype   =  unknown;
	tstring pkgdata   =  unknown;
	tstring pkgvers   =  unknown;
	tstring pkgsize   =  string::tosize(gRuntime.pkgsz64);
	tstring applevl   =  unknown;
	tstring appisol   =  unknown;
	tstring usrlevl   =  unknown;
	tstring usrisol   =  unknown;
	tstring isoreg    =  unknown;
	tstring isowfs    =  unknown;
	tstring isoprc    =  unknown;
	tstring prttype32 =  unknown;
	tstring prtpver32 =  unknown;
	tstring prtsbld32 =  unknown;
	tstring prttype64 =  unknown;
	tstring prtpver64 =  unknown;
	tstring prtsbld64 =  unknown;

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
	pkgvers = string::totstr(curcfg);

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

	tstring dllpath32 = gRuntime.wrkpath + JPESHPTH2 + JPEDLLNM32;
	tstring dllpath64 = gRuntime.wrkpath + JPESHPTH2 + JPEDLLNM64;

	if( fnddll32 = path::Exists(dllpath32) )
	{
		version ver(dllpath32);

		wstring dlldesc = ver.GetFileDescription();
//		wstring dllpver = ver.GetProductVersion();
		wstring dllpver = ver.GetFileVersion();
		wstring dllsbld = ver.GetSpecialBuild();
#ifdef _UNICODE
		prttype32       = dlldesc;
		prtpver32       = dllpver;
		prtsbld32       = dllsbld;
#else
		prttype32       = string::totstr(dlldesc);
		prtpver32       = string::totstr(dllpver);
		prtsbld32       = string::totstr(dllsbld);
#endif
		int     logtype     = gRuntime.package.logtype;
		tstring dlltype     = logtype == 2 ? _T("dbg") : (logtype == 1 ? _T("log") : _T("min"));
		tstring     curpath = gRuntime.dir +  PATHSEP  + _T("Runtime") + PATHSEP + _T("jauntePE") + PATHSEP + dlltype + PATHSEP + JPEDLLNM32;

		if( path::Exists(curpath) )
		{
			version ver(curpath);
			wstring cursbld     = ver.GetSpecialBuild();
			curdll32            = dllsbld == cursbld;
		}
	}

	if( fnddll64 = path::Exists(dllpath64) )
	{
		version ver(dllpath64);

		wstring dlldesc = ver.GetFileDescription();
//		wstring dllpver = ver.GetProductVersion();
		wstring dllpver = ver.GetFileVersion();
		wstring dllsbld = ver.GetSpecialBuild();
#ifdef _UNICODE
		prttype64       = dlldesc;
		prtpver64       = dllpver;
		prtsbld64       = dllsbld;
#else
		prttype64       = string::totstr(dlldesc);
		prtpver64       = string::totstr(dllpver);
		prtsbld64       = string::totstr(dllsbld);
#endif
		int     logtype     = gRuntime.package.logtype;
		tstring dlltype     = logtype == 2 ? _T("dbg") : (logtype == 1 ? _T("log") : _T("min"));
		tstring     curpath = gRuntime.dir +  PATHSEP  + _T("Runtime") + PATHSEP + _T("jauntePE") + PATHSEP + dlltype + PATHSEP + JPEDLLNM64;

		if( path::Exists(curpath) )
		{
			version ver(curpath);
			wstring cursbld     = ver.GetSpecialBuild();
			curdll64            = dllsbld == cursbld;
		}
	}

	{
		static LPCTSTR typs[] = { _T("Debug"), _T("Default"), _T("Fake Drive"), _T("Logging"), _T("Large"), _T("Minimum"), _T("Registry"), _T("Shell"), _T("File System") };
		static LPCTSTR fnds[] = { _T("(dbg)"), _T("(def)"),   _T("(drv)"),      _T("(log)"),   _T("(lrg)"), _T("(min)"),   _T("(reg)"),    _T("(shl)"), _T("(wfs)") };

		bool fnd32 = false;
		bool fnd64 = false;

		for( size_t t = 0; t < SIZEOF(typs); t++ )
		{
			if( !fnd32 && prttype32.find(fnds[t]) != tstring::npos )
			{
				prttype32 = typs[t];
				fnd32 = true;
			}

			if( !fnd64 && prttype64.find(fnds[t]) != tstring::npos )
			{
				prttype64 = typs[t];
				fnd64 = true;
			}

			if( fnd32 && fnd64 )
				break;
		}

		if( !fnd32 )
			prttype32 = unknown;
		if( !fnd64 )
			prttype64 = unknown;
	}

	prttype32 = main::LoadText(prttype32);
	prttype64 = main::LoadText(prttype64);

	{
		tstring dllp32 = gRuntime.wrkpath + JPESHPTH2 + JPEDLLNM32;
		tstring dllp64 = gRuntime.wrkpath + JPESHPTH2 + JPEDLLNM64;
		DWORD   type32 = path::BinaryType(dllp32.c_str());
		DWORD   type64 = path::BinaryType(dllp64.c_str());

		prttype32 += _T(" (");
		prttype64 += _T(" (");

		switch( type32 )
		{
		case SCS_32BIT_BINARY:
		case SCS_32BIT_BINARY_DLL: prttype32 += _T("32 bit"); break;
		case SCS_64BIT_BINARY:
		case SCS_64BIT_BINARY_DLL: prttype32 += _T("64 bit"); break;
		default:                   prttype32 +=  unknown;     break;
		}

		switch( type64 )
		{
		case SCS_32BIT_BINARY:
		case SCS_32BIT_BINARY_DLL: prttype64 += _T("32 bit"); break;
		case SCS_64BIT_BINARY:
		case SCS_64BIT_BINARY_DLL: prttype64 += _T("64 bit"); break;
		default:                   prttype64 +=  unknown;     break;
		}

		prttype32 += _T(")");
		prttype64 += _T(")");
	}

	RECT                              cr;
	GetClientRect          (hCfgs,   &cr);
	ListView_SetColumnWidth(hCfgs, 0, 80);
	ListView_SetColumnWidth(hCfgs, 1, cr.right-80);

	SetCfgsListLine(hCfgs, lvi, _T("General"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);

	lvi.lParam = curcfg == CURPACKAGVERS ? 0 : LVFF_FANCY_ERROR;
	SetCfgsListLine(hCfgs, lvi, _T("Type:"), pkgtype.c_str(), lvi.lParam, true, true);

	lvi.lParam = curcfg == CURPACKAGVERS ? 0 : LVFF_FANCY_ERROR;
	SetCfgsListLine(hCfgs, lvi, _T("Data:"), pkgdata.c_str(), lvi.lParam, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Cfg Ver:"), pkgvers.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Name:"), pkgname, 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Location:"), pkgpath, 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Size:"), pkgsize.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Isolation"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);

	lvi.lParam = curcfg == CURPACKAGVERS && applevl != unknown ? 0 : LVFF_FANCY_ERROR;
	SetCfgsListLine(hCfgs, lvi, _T("Application:"), applevl.c_str(), lvi.lParam, true, true);

	if( applevl != unknown || appisol != unknown )
		SetCfgsListLine(hCfgs, lvi, _T(""), appisol.c_str(), lvi.lParam, false, false);

	lvi.lParam = curcfg == CURPACKAGVERS && usrlevl != unknown ? 0 : LVFF_FANCY_ERROR;
	SetCfgsListLine(hCfgs, lvi, _T("User Data:"), usrlevl.c_str(), lvi.lParam, true, true);

	if( usrlevl != unknown || usrisol != unknown )
	{
		lvi.lParam = usrisol != unknown ? 0 : LVFF_FANCY_ERROR;
		SetCfgsListLine(hCfgs,  lvi, _T(""), usrisol.c_str(), lvi.lParam, false, false);
	}

	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Portability"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_EDIT, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Registry:"), isoreg.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("File system:"), isowfs.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Child apps:"), isoprc.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

	lvtext     = main::LoadText(_T("32 Bit Runtime"));
	lvi.lParam = LVFF_FANCY_HEADER | LVFF_FANCY_BOLD;

	if( fnddll32 )
	{
		lvtext     +=  curdll32 ? _T("") : _T(" ")  + notcurr;
		lvi.lParam |=  curdll32 ? 0 : LVFF_FANCY_ERROR;
	}
	else
	{
		lvtext     += _T(" ") + notused;
	}

	SetCfgsListLine(hCfgs, lvi, lvtext.c_str(), NULL, lvi.lParam, false, false);

	if( fnddll32 )
	{
		SetCfgsListLine(hCfgs, lvi, _T("Type:"), prttype32.c_str(), 0, true, true);
		SetCfgsListLine(hCfgs, lvi, _T("Version:"), prtpver32.c_str(), 0, true, true);
		SetCfgsListLine(hCfgs, lvi, _T("Build date:"), prtsbld32.c_str(), 0, true, true);
	}

	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

	lvtext     = main::LoadText(_T("64 Bit Runtime"));
	lvi.lParam = LVFF_FANCY_HEADER | LVFF_FANCY_BOLD;


	if( fnddll64 )
	{
		lvtext     +=  curdll64 ? _T("") : _T(" ")  + notcurr;
		lvi.lParam |=  curdll64 ? 0 : LVFF_FANCY_ERROR;
	}
	else
	{
		lvtext     += _T(" ") + notused;
	}

	SetCfgsListLine(hCfgs, lvi, lvtext.c_str(), NULL, lvi.lParam, false, false);

	if( fnddll64 )
	{
		SetCfgsListLine(hCfgs, lvi, _T("Type:"), prttype64.c_str(), 0, true, true);
		SetCfgsListLine(hCfgs, lvi, _T("Version:"), prtpver64.c_str(), 0, true, true);
		SetCfgsListLine(hCfgs, lvi, _T("Build date:"), prtsbld64.c_str(), 0, true, true);
	}

	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);

	if( gProps.useadvs )
	{
		tchar   logpath[1024];
		int     logging =  GetPrivateProfileInt   (_T("Redirection"), _T("Logging"), -1,                               cfgpath.c_str());
		int     pthsize =  GetPrivateProfileString(_T("Redirection"), _T("LogPath"), _T(""), logpath, SIZEOF(logpath), cfgpath.c_str());
		tstring logtype =  unknown;

		switch( logging )
		{
		case 0: logtype = _T("Off");        break;
		case 1: logtype = _T("On (Basic)"); break;
		case 2: logtype = _T("On (Debug)"); break;
		}

//		SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);
		SetCfgsListLine(hCfgs, lvi, _T("Logging"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);
		SetCfgsListLine(hCfgs, lvi, _T("Enabled:"), logtype.c_str(), 0, true, true);
		SetCfgsListLine(hCfgs, lvi, _T("Path:"), logpath, 0, true, true);
	}

//	while( ListView_DeleteItem(hCfgs, ++lvi.iItem) );

	tchar text[1024];
	int   mw = 0, iw;
	int   ni = ListView_GetItemCount(hCfgs);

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

// ----------------------------------------------------------------------------
void SetCfgsListLauncher(HWND hDlg, HWND hCfgs, HWND hApps)
{
	tstring lvtext;
	tstring lvtab   =  _T("  ");
	LVITEM  lvi     = { LVIF_TEXT | LVIF_PARAM, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	tstring notcurr =   main::LoadText(_T("< not current >"));
	tstring unknown =   main::LoadText(_T("< unknown >"));
	tstring empty   =   main::LoadText(_T("< nothing specified >"));

	RECT                              cr;
	GetClientRect          (hCfgs,   &cr);
	ListView_SetColumnWidth(hCfgs, 0, 80);
	ListView_SetColumnWidth(hCfgs, 1, cr.right-80);

	int item  =  ListView_GetNextItem(hApps, (WPARAM)-1, LVNI_SELECTED);
	if( item == -1 )
	{
//		ListView_DeleteAllItems(hCfgs);
		lvi.iItem++;
		lvi.pszText = _T("");
		lvi.lParam  =  0;
		ListView_InsertItem (hCfgs, &lvi);
		lvi.iItem++;
		ListView_InsertItem (hCfgs, &lvi);
		lvtext      =  main::LoadText(_T("< no application launcher selected >"));
		ListView_SetItemText(hCfgs,  lvi.iItem, 1, (LPTSTR)lvtext.c_str());

		tchar                             text[1024] = _T("");
		ListView_GetItemText(hCfgs, 1, 1, text, SIZEOF(text));

		int sw =  ListView_GetStringWidth(hCfgs, lvtext.c_str());
		int cw = (cr.right - sw)/2;

		ListView_SetColumnWidth(hCfgs, 0, cw);
		ListView_SetColumnWidth(hCfgs, 1, LVSCW_AUTOSIZE);

		return;
	}

	vervals vi;
	tstring apth;
	tstring abtyp =   unknown;
	tstring lbtyp =   unknown;
	int     type  =  -1;
	int     vers  =  -1;
	tchar   name[64], path[MAX_PATH] = _T("");

	LVITEM  lvip = { LVIF_TEXT | LVIF_PARAM, item, 0, 0, 0, name, SIZEOF(name), 0, 0, 0, 0, 0, 0 };
	ListView_GetItem(hApps, &lvip);

	int     curcfg  = -1;
	bool    curlex  =  false;
	bool    appfnd  =  false;
	tstring lexpver =  unknown;
	tstring lexsbld =  unknown;
	tstring ltype   =  unknown;
	tstring lmoni   =  unknown;
	tstring lprio   =  unknown;
	tstring lwtyp   =  unknown;
	tstring lexedir =  unknown;
	tstring lpth    =  gRuntime.launchs[lvip.lParam];
	tstring ldir    =  string::split(lpth, true,  true,  false, false);
	tstring lexe    =  string::split(lpth, false, false, true,  true);
	bool    temp    =  ldir == gRuntime.wrkpath  +  PATHSEP;
	tstring lloc    =  temp ?  _T("Work folder") : _T("Package folder");
	tstring lparms  =  empty;
	tstring lpaths  =  empty;
	tstring lprep   =  empty;
	tstring lpostp  =  empty;

	pkgLauncher          lset;
	GetLauncherCfg(lpth, lset);

	type =  lset.ltype;
	vers =  lset.vers;
	apth =  lset.apath;

	_tcscpy(name, lset.name.c_str());

	tstring fpth = main::Detokenize(apth);
	fpth         = path::RelPathToAbs(gRuntime.wrkpath, fpth);
	appfnd       = path::Exists(fpth);

	if( appfnd )
		version::GetAllInfo(fpth, vi);

	switch( type )
	{
	case 0: ltype = main::LoadText(_T("Installer"));          break;
	case 1: ltype = main::LoadText(_T("In-package App"));     break;
	case 2: ltype = main::LoadText(_T("Out-of-package App")); break;
	}

	{
		DWORD type = 0;
		bool  okay = GetBinaryType(fpth.c_str(), &type) == TRUE;

		if( okay )
		{
			switch( type )
			{
			case SCS_DOS_BINARY:   abtyp = _T("16 bit DOS");     break;
			case SCS_WOW_BINARY:   abtyp = _T("16 bit Windows"); break;
			case SCS_32BIT_BINARY: abtyp = _T("32 bit Windows"); break;
			case SCS_64BIT_BINARY: abtyp = _T("64 bit Windows"); break;
			default:               abtyp = unknown;              break;
			}
		}
		else
		{
			tstring aext = string::split(fpth, false, false, false, true);

			if( aext == _T(".bat") )
				abtyp = _T("Batch script");
			else
			if( aext == _T(".cmd") )
				abtyp = _T("Command script (cmd)");
			else
				abtyp = unknown;
		}
	}
	{
		DWORD type = 0;
		bool  okay = GetBinaryType(lpth.c_str(), &type) == TRUE;

		if( okay )
		{
			switch( type )
			{
			case SCS_32BIT_BINARY: lbtyp = _T("32 bit"); break;
			case SCS_64BIT_BINARY: lbtyp = _T("64 bit"); break;
			default:               lbtyp = unknown;      break;
			}
		}
		else
		{
			lbtyp = unknown;
		}
	}

	curcfg = vers;

	if( curcfg == -1 )
		ltype   =  unknown;
	else
	{
		ltype  +=  _T(" (") + lbtyp + _T(")");

		if( curcfg !=  CURLAUNCHVERS )
			ltype  += _T(" ") + notcurr;
	}

	switch( lset.monitor )
	{
	case 0: lmoni = main::LoadText(_T("No Waiting"));        break;
	case 1: lmoni = main::LoadText(_T("Wait for App"));      break;
	case 2: lmoni = main::LoadText(_T("Wait for All Apps")); break;
	}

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

	ldir = main::LoadText(lset.exedir ? _T("App's Directory") : _T("Current Directory"));

	{
		version ver(lpth);

//		wstring exepver = ver.GetProductVersion();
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
			tstring     curpath = gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + JPERUNNM32;
			version ver(curpath);
			wstring cursbld     = ver.GetSpecialBuild();
			curlex              = exesbld == cursbld;
		}
	}

	lparms = lset.parms.empty()    ? lparms : lset.parms;
	lpaths = lset.paths.empty()    ? lpaths : lset.paths;
	lprep  = lset.prepath.empty()  ? lprep  : lset.prepath;
	lpostp = lset.postpath.empty() ? lpostp : lset.postpath;

	tstring adir = string::split(apth, true,  true,  false, false);
	tstring aexe = string::split(apth, false, false, true,  true);

	tstring ascp = gRuntime.wrkpath   +  JPESHPTH2 + string::split(apth, false, false, true,  false) + _T("_jauntePE.ini");
	tstring acfg = path::Exists(ascp) ? _T("Will use an app specific configuration") : _T("Will use the package's configuration (generic)");
	acfg         = main::LoadText(acfg);


	lvtext     = main::LoadText(_T("Launcher"));
	lvtext    += curcfg == CURLAUNCHVERS && curlex ? _T("") : _T(" ") + notcurr;
	lvi.lParam = curlex ? LVFF_FANCY_HEADER | LVFF_FANCY_BOLD : LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_ERROR;
	SetCfgsListLine(hCfgs, lvi, lvtext.c_str(), NULL, lvi.lParam, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Name:"), name, 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Executable:"), lexe.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Location:"), lloc.c_str(), 0, true, true);

	lvi.lParam = curcfg == CURLAUNCHVERS ? 0 : LVFF_FANCY_ERROR;
	SetCfgsListLine(hCfgs, lvi, _T("Type:"), ltype.c_str(), lvi.lParam, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Version:"), lexpver.c_str(), 0, true, true);

	lvi.lParam = curlex ? 0 : LVFF_FANCY_ERROR;
	SetCfgsListLine(hCfgs, lvi, _T("Build date:"), lexsbld.c_str(), lvi.lParam, true, true);
	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Application"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);

	lvi.lParam = appfnd ? 0 : LVFF_FANCY_ERROR;
	SetCfgsListLine(hCfgs, lvi, _T("Executable:"), aexe.c_str(), lvi.lParam, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Location:"), adir.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Type:"), abtyp.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);
//	SetCfgsListLine(hCfgs, lvi, _T("Application Launch Settings"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_EDIT, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Application Launch Startup"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_EDIT, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Run monitor:"), lmoni.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Run priority:"), lprio.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Run window:"), lwtyp.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Run folder:"), ldir.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Run params:"), lparms.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("PATH paths:"), lpaths.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Application Launch Actions"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD | LVFF_FANCY_EDIT, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Prior:"), lprep.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T("Post:"), lpostp.c_str(), 0, true, true);
	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);
	SetCfgsListLine(hCfgs, lvi, _T("Application JauntePE Runtime Configuration"), NULL, LVFF_FANCY_HEADER | LVFF_FANCY_BOLD, false, false);
	SetCfgsListLine(hCfgs, lvi,  acfg.c_str(), _T(""), LVFF_FANCY_HEADER, true, false);
	SetCfgsListLine(hCfgs, lvi, _T(""), NULL, 0, false, false);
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

//			if( lvi.iItem > ListView_GetItemCount(hCfgs) )
				ListView_InsertItem(hCfgs, &lvi);
//			else
//				ListView_SetItem   (hCfgs, &lvi);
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

//	while( ListView_DeleteItem(hCfgs, ++lvi.iItem) );

	tchar text[1024];
	int   mw = 0, iw;
	int   ni = ListView_GetItemCount(hCfgs);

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

// ----------------------------------------------------------------------------
void SetCfgsListLogging(HWND hDlg, HWND hLogC)
{
	tstring lvtext;
	tstring lvtab   =  _T("  ");
	LVITEM  lvi     = { LVIF_TEXT | LVIF_PARAM, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//	tstring notcurr =   main::LoadText(_T("< not current >"));
//	tstring unknown =   main::LoadText(_T("< unknown >"));

	RECT                              cr;
	GetClientRect          (hLogC,   &cr);
	ListView_SetColumnWidth(hLogC, 0, 80);
	ListView_SetColumnWidth(hLogC, 1, cr.right-80);

	tstring path = gRuntime.wrkpath + JPESHPTH2 + gRuntime.package.logpath;

	if( path::Exists(path) )
	{
		tchar line[1024];
		FILE* fp = _tfopen(path.c_str(), _T("rb"));

		lvi.pszText = line;
		lvi.lParam  = 0;

		if( fp )
		{
			while( _fgetts(line, SIZEOF(line), fp) )
			{
				lvi.iItem++;
				ListView_InsertItem(hLogC, &lvi);
			}

			ListView_SetColumnWidth(hLogC, 0, LVSCW_AUTOSIZE);
			ListView_SetColumnWidth(hLogC, 1, 0);

			fclose(fp);
		}
	}
	else
	{
		lvi.iItem++;
		lvi.pszText = _T("");
		lvi.lParam  =  0;
		ListView_InsertItem (hLogC, &lvi);
		lvi.iItem++;
		ListView_InsertItem (hLogC, &lvi);
		lvtext      =  main::LoadText(_T("< no package log file available >"));
		ListView_SetItemText(hLogC,  lvi.iItem, 1, (LPTSTR)lvtext.c_str());

		tchar                             text[1024] = _T("");
		ListView_GetItemText(hLogC, 1, 1, text, SIZEOF(text));

		int sw =  ListView_GetStringWidth(hLogC, lvtext.c_str());
		int cw = (cr.right - sw)/2;

		ListView_SetColumnWidth(hLogC, 0, cw);
		ListView_SetColumnWidth(hLogC, 1, LVSCW_AUTOSIZE);

		return;
	}
}

// ----------------------------------------------------------------------------
int SetCfgsListLine(HWND hCfgs, LVITEM& lvi, LPCTSTR col1, LPCTSTR col2, LPARAM lParam, bool tabbed, bool wrap1)
{
	tstring lvtext,  lvnext;
	tstring lvtab = _T("  ");
	int     ret   = -1;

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

//	if( lvi.iItem > ListView_GetItemCount(hCfgs) )
		ret = ListView_InsertItem(hCfgs, &lvi);
//	else
//	{
//		ListView_SetItem(hCfgs, &lvi);
//		ret = lvi.iItem;
//	}

	if( lvnext.size() )
	{
		lvi.iItem++;
		lvnext        =  lvtab + lvnext;
		lvi.pszText   = (LPTSTR)lvnext.c_str();

//		if( lvi.iItem >  ListView_GetItemCount(hCfgs) )
			ret       =  ListView_InsertItem(hCfgs, &lvi);
//		else
//		{
//			ListView_SetItem(hCfgs, &lvi);
//			ret       =  lvi.iItem;
//		}
	}

	if( ret != -1 && col2 )
		ListView_SetItemText(hCfgs, ret, 1, (LPTSTR)col2);

	return ret;
}

// ----------------------------------------------------------------------------
void SetCfgsView(HWND hDlg, bool init, bool pfs, uint viewType)
{
	static uint vtypes[] = { ID_VIEW_LVDETAILS, ID_VIEW_LVDETREE, ID_VIEW_LVLRGICO, ID_VIEW_LVSMLICO, ID_VIEW_LVLIST, /*ID_VIEW_LVTILE*/ };

	int  vt  = -1;
	HWND hLV =  GetDlgItem(hDlg, pfs ? IDC_CONTENTS : IDC_REGISTRY);

	for( size_t v = 0; v < SIZEOF(vtypes); v++ )
	{
		if( viewType == vtypes[v] )
		{
			vt = v;
			break;
		}
	}

	if( vt == -1 )
	{
		vt       = pfs ? gProps.pfsview : gProps.regview;
		viewType = vtypes[vt];
	}

	if( pfs )
		gProps.pfsview = vt;
	else
		gProps.regview = vt;

#ifdef LV_VIEW_DETAILS
	if( main::IsXPPlus() )
	{
		uint vt;

		switch( viewType )
		{
		case ID_VIEW_LVDETAILS: vt = LV_VIEW_DETAILS;   break;
		case ID_VIEW_LVDETREE:  vt = LV_VIEW_DETAILS;   break;
		case ID_VIEW_LVLIST:    vt = LV_VIEW_LIST;      break;
		case ID_VIEW_LVLRGICO:  vt = LV_VIEW_ICON;      break;
		case ID_VIEW_LVSMLICO:  vt = LV_VIEW_SMALLICON; break;
//		case ID_VIEW_LVTILE:    vt = LV_VIEW_TILE;      break;
		default:                vt = LV_VIEW_ICON;      break;
		}

		ListView_SetView(hLV, vt);
	}
	else
#endif
	{
		LONG style =   GetWindowLong(hLV, GWL_STYLE);
		style     &= ~(LVS_TYPEMASK);

		switch( viewType )
		{
		case ID_VIEW_LVDETAILS: style |= LVS_REPORT;    break;
		case ID_VIEW_LVDETREE:  style |= LVS_REPORT;    break;
		case ID_VIEW_LVLIST:    style |= LVS_LIST;      break;
		case ID_VIEW_LVLRGICO:  style |= LVS_ICON;      break;
		case ID_VIEW_LVSMLICO:  style |= LVS_SMALLICON; break;
		default:                style |= LVS_ICON;      break;
		}

		SetWindowLong(hLV, GWL_STYLE, style);
	}

	tstring  text;
	LVCOLUMN lvcol = { LVCF_FMT | LVCF_TEXT, 0, 0, 0, 0, 0,  0, 0 };
	LPCTSTR* pcols =   NULL;
	int*     pfmts =   NULL;
	int*     pwids =   NULL;
	int      ncols =   0;

	if( pfs )
	{
		static LPCTSTR cols[] = { _T("Name"),  _T("Type"),  _T("Size"),   _T("Date Modified"), _T("Attributes") };
		static int     fmts[] = { LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_RIGHT, LVCFMT_LEFT,         LVCFMT_LEFT };
		static int     wids[] = { 150,         100,         100,          100,                 100 };

		pcols = cols;
		pfmts = fmts;
		pwids = wids;
		ncols = SIZEOF(cols);
	}
	else
	{
		static LPCTSTR cols[] = { _T("Name"),  _T("Type"),  _T("Data") };
		static int     fmts[] = { LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_LEFT };
		static int     wids[] = { 150,         100,         100 };

		pcols = cols;
		pfmts = fmts;
		pwids = wids;
		ncols = SIZEOF(cols);
	}

	for( int c = 0; c < ncols; c++ )
	{
		text          =  main::LoadText(pcols[c]);
		lvcol.pszText = (LPTSTR)text.c_str();
		lvcol.fmt     =  pfmts[c];

		if( init )
			ListView_InsertColumn(hLV, c, &lvcol);
		else
			ListView_SetColumn   (hLV, c, &lvcol);

		if( init )
			ListView_SetColumnWidth(hLV, c, c == ncols-1 ? LVSCW_AUTOSIZE_USEHEADER : pwids[c]);
	}

//	{
//		HDITEM hi   = { HDI_FORMAT };
//		HWND   hHdr =   ListView_GetHeader(hLV);
//		int    n    =   Header_GetItemCount(hHdr);
//
//		for( int i = 0; i < n; i++ )
//		{
//			Header_GetItem(hHdr, i, &hi);
//			hi.fmt &= ~(HDF_JUSTIFYMASK);
//			hi.fmt |=   HDF_LEFT;
//			Header_SetItem(hHdr, i, &hi);
//		}
//	}
}

// ----------------------------------------------------------------------------
void SetContentPath(HWND hDlg, ctstring& text, bool updpaths)
{
	int ctab = TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS));

	if( ctab == TABCONTENTS )
	{
		tstring root   = main::LoadText(_T("<Root Folder>"));
		bool    atroot = text ==  root;
		int     sfn    = atroot     ? -1     : shell::GetSpecialFolderName(text);
		tstring rpath  = sfn  == -1 ? text   : main ::GetJPESpecialFolder (sfn);
		tstring fpath  = gRuntime.wrkpath +    JPESHPTH;
		fpath         += atroot     ? _T("") : PATHSEP + rpath;

		if( path::IsDir(fpath) )
		{
			SetWFSCurr (fpath);
			SetCfgsList(hDlg, TABCONTENTS, false, false, updpaths);
		}
	}
	else
	if( ctab == TABREGISTRY )
	{
		static HKEY    hKeys[] = {     HKEY_CLASSES_ROOT,       HKEY_CURRENT_CONFIG,       HKEY_CURRENT_USER,       HKEY_LOCAL_MACHINE,       HKEY_USERS   };
//		static LPCTSTR keyps[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_CONFIG"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS") };
//		static LPCTSTR names[] = { _T("Classes Root"),      _T("Current Config"),      _T("Current User"),      _T("Local Machine"),      _T("Users")      };
		tstrings       bases;

		int  key = -1;
//		for( size_t n =  0; n < SIZEOF(names); n++ )
		for( size_t k =  0; k < SIZEOF(hKeys); k++ )
		{
//			bases.push_back(main::LoadText(names[n]));
			bases.push_back(main::GetJPERegKeyName(hKeys[k]));

//			if( _tcsncmp(text.c_str(), bases[n].c_str(), bases[n].size()) == 0 )
			if( _tcsncmp(text.c_str(), bases[k].c_str(), bases[k].size()) == 0 )
			{
//				key = n;
				key = k;
				break;
			}
		}

		tstring root   =  main::LoadText(_T("<Root Key>"));
		bool    atroot =  text   == root || key == -1;
		bool    atbase = !atroot && text == bases[key];
		tstring bpath  =  atroot            ? _T("") :  bases[key];
		int     bsize  =  atroot            ?  0     :  bpath.size();
		tstring fpath  =  atroot || atbase  ? _T("") : &text[bsize+1];
		HKEY    fkey   =  atroot            ?  NULL  :  hKeys[key];

		SetRegCurr (fkey, fpath);
		SetCfgsList(hDlg, TABREGISTRY, false, false, updpaths);
	}
}

// ----------------------------------------------------------------------------
void SetContentPaths(HWND hDlg, HWND hTree, HWND hPick, bool pfs)
{
	int            ovi;
	tstring        sfp;
	bool           included, merged;
	int            sfp1,     sfp2, ret1;
	tstring        curr,     path, subf, tpath,  name;
	HTREEITEM      hTVI  =   NULL, hRoot = NULL, hItem = NULL;
	TVINSERTSTRUCT tvi   = { TVI_ROOT, TVI_SORT, TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE | TVIF_STATE | TVIF_TEXT, 0, TVIS_EXPANDED, TVIS_EXPANDED | TVIS_OVERLAYMASK, 0, 0, NUMOVLAYS, NUMOVLAYS, 0, -1, 0 };
//	uint           ctab  =   TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS));
	uint           ctab  =   pfs ? TABCONTENTS : TABREGISTRY;
	int            item  =  -1;

	if( hTree )
	{
		SendMessage(hTree, WM_SETREDRAW, FALSE, 0);
		hTVI = TreeView_GetSelection(hTree);
		TreeView_DeleteAllItems(hTree);

		HWND       hLV = GetDlgItem(hDlg, pfs ? IDC_CONTENTS : IDC_REGISTRY);
		HIMAGELIST hIL = ListView_GetImageList(hLV, LVSIL_SMALL);
		TreeView_SetImageList(hTree, hIL, TVSIL_NORMAL);
	}

	if( hPick )
		SendMessage(hPick, CB_RESETCONTENT, 0, 0);

	if( ctab == TABCONTENTS )
	{
		tstrings dirs;
		tstringi curdir = ContentsDirGet();
		tstringi jpedir = gRuntime.wrkpath + JPESHPTH;

		main::FindFiles(jpedir.c_str(), _T("*.*"), dirs, true, false, true);

		path = main::LoadText(_T("<Root Folder>"));

		if( hTree )
		{
			tvi.itemex.lParam   = -1;
			tvi.itemex.pszText  = (LPTSTR)path.c_str();
			hRoot = tvi.hParent =  TreeView_InsertItem(hTree, &tvi);
			item  = 1;
		}

		if( hPick )
		{
			item  = SendMessage(hPick, CB_ADDSTRING,   0,    (LPARAM)path.c_str());
			ret1  = SendMessage(hPick, CB_SETITEMDATA, item, -1);
		}

		if( item != CB_ERR && jpedir == curdir )
			curr  = path;

		for( size_t d = 0; d < dirs.size(); d++ )
		{
			path      = main::GetJPESpecialFolderSyst(dirs[d], false, false, &sfp1, &subf);
			if( sfp1 == -1 )
				path  = path.substr(jpedir.size()+1);
			else
			if( subf.size() )
				path += subf;

			if( hTree )
			{
				tpath = main::GetJPESpecialFolderSyst(dirs[d], true, true, &sfp2, NULL);
				tpath = sfp2 == -1 ?  dirs[d].substr(jpedir.size()+1) : tpath;
				tvi.itemex.lParam  =  sfp2;
				tvi.itemex.pszText = (LPTSTR)tpath.c_str();
				sfp                =  main::GetJPESpecialFolderSystSubf(dirs[d]);
				merged             =  pkgEdit::IsPathMerged  (sfp, gRuntime.package);
				included           =  pkgEdit::IsPathIncluded(sfp, gRuntime.package);
				ovi                =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);
				tvi.itemex.state   =  INDEXTOOVERLAYMASK(ovi);
				hItem              =  TreeView_InsertItem(hTree, &tvi);
				item               =  1;
			}

			if( hPick )
			{
				item  = SendMessage(hPick, CB_ADDSTRING,   0,   (LPARAM)path.c_str());
				ret1  = SendMessage(hPick, CB_SETITEMDATA, item, sfp1);
			}

			if( item != CB_ERR && tstringi(dirs[d]) == curdir )
				curr  = path;

			SetContentPathsPFS(hTree, hPick, hItem, jpedir, curdir, dirs[d], curr);
		}
	}
	else
	if( ctab == TABREGISTRY )
	{
		tstring hcursz;
		HKEY    hKey   = 0;
		tstring curkey = ContentsRegGet(hKey, hcursz);
		tstring jpereg = gRuntime.wrkpath + JPESHPTH2 + _T("jauntePE.reg");

		path = main::LoadText(_T("<Root Key>"));

		if( hTree )
		{
			tvi.itemex.lParam   = -1;
			tvi.itemex.pszText  = (LPTSTR)path.c_str();
			hRoot = tvi.hParent =  TreeView_InsertItem(hTree, &tvi);
			item  = 1;
		}

		if( hPick )
		{
			item  = SendMessage(hPick, CB_ADDSTRING,   0,    (LPARAM)path.c_str());
			ret1  = SendMessage(hPick, CB_SETITEMDATA, item, -1);
		}

		if( item != CB_ERR && !hKey && curkey.empty() )
			curr  = path;

		if( path::Exists(jpereg) )
		{
			jpeRegKey reg;

			if( PkgRegInit() )
			{
				static HKEY hKeys[] = { HKEY_CLASSES_ROOT, HKEY_CURRENT_CONFIG, HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE, HKEY_USERS };

				for( size_t k = 0; k < SIZEOF(hKeys); k++ )
				{
					if( reg.Open(hKeys[k], NULL) == ERROR_SUCCESS )
					{
						path = main::GetJPERegKeyName(hKeys[k]);

						if( hTree )
						{
							tvi.itemex.lParam  = (LPARAM)hKeys[k];
							tvi.itemex.pszText = (LPTSTR)path.c_str();
							merged             =  IsKeyMerged(path);
							included           =  IsKeyIncluded(path);
							ovi                =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);
							tvi.itemex.state   =  INDEXTOOVERLAYMASK(ovi);
							hItem              =  TreeView_InsertItem(hTree, &tvi);
							item               =  1;
						}

						if( hPick )
						{
							item  = SendMessage(hPick, CB_ADDSTRING,   0,    (LPARAM)path.c_str());
							ret1  = SendMessage(hPick, CB_SETITEMDATA, item, (LPARAM)hKeys[k]);
						}

						if( item != CB_ERR && hKey == hKeys[k] && curkey.empty() )
							curr  = path;

						reg.Close();
					}

//					SetContentPathsReg(hTree, hPick, hItem, hKeys[k], hKey, curkey, hKeys[k], NULL, main::LoadText(names[k]), _T(""), curr);
					SetContentPathsReg(hTree, hPick, hItem, hKeys[k], hKey, curkey, hKeys[k], NULL, main::GetJPERegKeyName(hKeys[k]), _T(""), curr);
				}

				PkgRegDeInit();
			}
		}
	}

	if( hTree )
	{
		if( hTVI )
		{
//			TVITEM tvi = { TVIF_STATE, hTVI, TVIS_SELECTED, TVIS_SELECTED };
			bool   cnttree = gProps.cnttree;
			gProps.cnttree = false;
			TreeView_SelectItem(hTree, hTVI);
//			TreeView_SetItem(hTree, &tvi);
			gProps.cnttree = cnttree;
		}

		SendMessage(hTree, WM_SETREDRAW, TRUE, 0);
	}

	if( hPick )
	{
		int     maxw   =  0;
		tchar*  text   =  NULL;
		HDC     hDC    =  GetDC(hPick);
		HFONT   hFont  = (HFONT)SendMessage(hPick, WM_GETFONT, 0, 0);
		HGDIOBJ hFontO =  SelectObject(hDC, hFont);
		int     cnt    =  SendMessage(hPick, CB_GETCOUNT, 0, 0);

		for( int i = 0; i < cnt; i++ )
		{
			text    =   new tchar[SendMessage(hPick, CB_GETLBTEXTLEN, i, 0)+2];
			text[0] =  _T('\0');
			SendMessage(hPick, CB_GETLBTEXT, i, (LPARAM)text);
			maxw    =   max(maxw, (int)(GetTabbedTextExtent(hDC, text, _tcslen(text), 0, NULL) & 0xFFFF));
			delete []   text;
		}

		if( curr.size() )
			SendMessage(hPick, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)curr.c_str());

		maxw += GetSystemMetrics(SM_CXEDGE)*4;
		SendMessage(hPick, CB_SETDROPPEDWIDTH, maxw, 0);
		SelectObject(hDC, hFontO);
		ReleaseDC(hPick, hDC);
	}
}

// ----------------------------------------------------------------------------
void SetContentPathsPFS(HWND hTree, HWND hPick, HTREEITEM hRoot, ctstring& jpedir, ctstring& curdir, ctstring& dir, tstring& curr)
{
	int            ovi;
	tstring        sfp;
	tstrings       sdirs;
	bool           included, merged;
	int            sfp1,     sfp2,  ret1;
	tstring        pathf,    path,  subf, tpath;
	HTREEITEM      hItem =   hRoot;
	TVINSERTSTRUCT tvi   = { hRoot, TVI_SORT, TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE | TVIF_STATE | TVIF_TEXT, 0, TVIS_EXPANDED, TVIS_EXPANDED | TVIS_OVERLAYMASK, 0, 0, NUMOVLAYS, NUMOVLAYS, 0, -1, 0 };
	int            item  =  -1;

	main::FindFiles(dir.c_str(), _T("*.*"), sdirs, true, false, true, false, true);

	for( size_t d = 0; d < sdirs.size(); d++ )
	{
		pathf     = dir + PATHSEP + sdirs[d];
		path      = main::GetJPESpecialFolderSyst(pathf, false, false, &sfp1, &subf);
		if( sfp1 == -1 )
			path  = pathf.substr(jpedir.size()+1);
		else
		if( subf.size() )
			path += subf;

		if( hTree )
		{
			tpath = main::GetJPESpecialFolderSyst(pathf, true, true, &sfp2, NULL);
			tpath = sfp2 == -1 ?  sdirs[d] : tpath;
			tvi.itemex.lParam  =  sfp2;
			tvi.itemex.pszText = (LPTSTR)tpath.c_str();
			sfp                =  main::GetJPESpecialFolderSystSubf(pathf);
			merged             =  pkgEdit::IsPathMerged  (sfp, gRuntime.package);
			included           =  pkgEdit::IsPathIncluded(sfp, gRuntime.package);
			ovi                =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);
			tvi.itemex.state   =  INDEXTOOVERLAYMASK(ovi);
			hItem              =  TreeView_InsertItem(hTree, &tvi);
			item               =  1;
		}

		if( hPick )
		{
			item  = SendMessage(hPick, CB_ADDSTRING,   0,   (LPARAM)path.c_str());
			ret1  = SendMessage(hPick, CB_SETITEMDATA, item, sfp1);
		}

		if( item != CB_ERR && tstringi(pathf) == tstringi(curdir) )
			curr  = path;

		SetContentPathsPFS(hTree, hPick, hItem, jpedir, curdir, pathf, curr);
	}
}

// ----------------------------------------------------------------------------
void SetContentPathsReg(HWND hTree, HWND hPick, HTREEITEM hRoot, HKEY hBase, HKEY hCur, ctstring& curkey, HKEY hKey, LPCTSTR subKey, ctstring& keyname, ctstring& keypath, tstring& curr)
{
	jpeRegKey      reg;
	int            ret1,      ovi;
	tstring        path,      keyp;
	bool           included,  merged;
	HTREEITEM      hItem      =   hRoot;
	TVINSERTSTRUCT tvi        = { hRoot, TVI_SORT, TVIF_IMAGE | TVIF_PARAM | TVIF_SELECTEDIMAGE | TVIF_STATE | TVIF_TEXT, 0, TVIS_EXPANDED, TVIS_EXPANDED | TVIS_OVERLAYMASK, 0, 0, NUMOVLAYS, NUMOVLAYS, 0, -1, 0 };
	tchar          name[1024] =  _T("");
	int            item       =  -1;
	DWORD          i          =   0;

	if( reg.Open(hKey, subKey) == ERROR_SUCCESS )
	{
		while( reg.Enum(i++, name, SIZEOF(name)) == ERROR_SUCCESS )
		{
			path = keyname + PATHSEP + name;
			keyp = keypath.size() ? keypath + PATHSEP + name : name;

			if( hTree )
			{
				tvi.itemex.lParam  = -1;
				tvi.itemex.pszText = (LPTSTR)name;
				merged             =  IsKeyMerged(keyp);
				included           =  IsKeyIncluded(keyp);
				ovi                =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);
				tvi.itemex.state   =  INDEXTOOVERLAYMASK(ovi);
				hItem              =  TreeView_InsertItem(hTree, &tvi);
				item               =  1;
			}

			if( hPick )
			{
				item  = SendMessage(hPick, CB_ADDSTRING,   0,    (LPARAM)path.c_str());
				ret1  = SendMessage(hPick, CB_SETITEMDATA, item, (LPARAM)hBase);
			}

			if( item != CB_ERR && hCur == hBase && curkey == keyp )
				curr  = path;

			SetContentPathsReg(hTree, hPick, hItem, hBase, hCur, curkey, reg.Key(), name, path, keyp, curr);
		}

		reg.Close();
	}
}

// ----------------------------------------------------------------------------
void SetHelpText(HWND hDlg, int id)
{
//	tstring labl   = _T("");
	tstring text   = _T("");
	HWND    hTabs  =  GetDlgItem(hDlg, IDC_TABS);
	bool    ispfs  =  TabCtrl_GetCurSel(hTabs) == TABCONTENTS;
	bool    isreg  =  TabCtrl_GetCurSel(hTabs) == TABREGISTRY;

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
			   _T("Left click the folder icons to browse around. ")
			   _T("Drag-n-drop files and folders from an external file manager ")
			   _T("to import into one of the package's folders. ")
			   _T("Right click for a context menu and to add special folders. ")
			   _T("You can't add normal folders or import into the root folder. ");
		break;

	case IDC_CONTLIST:
//		labl = _T("Portable Contents Folders");
		if( ispfs )
			text = _T("Displays the current portable file system folder's path. ")
				   _T("Use the dropdown arrow to get a list of portable file system folders ")
				   _T("that you can quickly switch to by selecting one.");
		else
		if( isreg )
			text = _T("Displays the current portable registry key's path. ")
				   _T("Use the dropdown arrow to get a list of portable registry keys ")
				   _T("that you can quickly switch to by selecting one.");
		break;

	case IDC_CONTTREE:
//		labl = _T("Portable Registry Keys");
		if( ispfs )
			text = _T("Displays the portable file system folder hierarchy. ")
				   _T("Select a folder to have its contents displayed in the Package Contents tab.");
		else
		if( isreg )
			text = _T("Displays the portable registry key hierarchy. ")
				   _T("Select a key to have its contents displayed in the Portable Registry tab.");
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
			   _T("data, and fonts to the package. ")
			   _T("Use the Add button's dropdown arrow for more specific actions to be performed ")
			   _T("without the aid of a wizard.");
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

	case ID_EDIT_NEW_BINARY:
//		labl = _T("Binary Value");
		text = _T("Creates a \"New Value\" binary value in the current portable registry key, ")
			   _T("which you can then rename and edit.");
		break;

	case ID_EDIT_NEW_CDRV:
//		labl = _T("Add C Drive Folder");
		text = _T("Creates the CDrive folder in the portable file system.");
		break;

	case ID_EDIT_NEW_COMMON:
//		labl = _T("Add Common Folder");
		text = _T("Creates the Common folder in the portable file system.");
		break;

	case ID_EDIT_NEW_DTOP:
//		labl = _T("Add Desktop Folder");
		text = _T("Creates the User Desktop folder in the portable file system.");
		break;

	case ID_EDIT_NEW_DWORD:
//		labl = _T("DWORD (32 bit) Value");
		text = _T("Creates a \"New Value\" DWORD value in the current portable registry key, ")
			   _T("which you can then rename and edit.");
		break;

	case ID_EDIT_NEW_ESTRING:
//		labl = _T("Expanded String Value");
		text = _T("Creates a \"New Value\" expanded string value in the current portable registry key, ")
			   _T("which you can then rename and edit.");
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
			   _T("which you can then rename and edit.");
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
			   _T("which you can then rename and edit.");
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

	case ID_EDIT_RELTOROOT:
//		labl = _T("Relocate to Package Base Folder");
		text = _T("Allows you to move the selected folders to the package's base ( root ) folder. ")
			   _T("Subsequent package openings then won't copy those folders to the ")
			   _T("temporary work folder, making package opens and saves quicker. ")
			   _T("But any app runs will directly affect the folders and their content, ")
			   _T("with possible unrecoverable damage.");
		break;

	case ID_EDIT_RELOUTREL:
//		labl = _T("Relocate to Out-of-Package Folder via Relative Path");
		text = _T("Similar to the \"In-Package Base Folder\" menu item, ")
			   _T("but allows you to move the selected folders outside of the package's folder. ")
			   _T("The same risks and rewards apply, as well as the extra care you must take ")
			   _T("when relocating and copying the package folder.");
		break;

	case ID_EDIT_RELOUTABS:
//		labl = _T("Relocate to Out-of-Package Folder via Absolute Path");
		text = _T("Similar to the \"Out-of-Package Relative Path\" menu item, ")
			   _T("but relates the portable folder to the physical storage folder using ")
			   _T("an absolute file path that is optionally tokenized.");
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

	case ID_EDIT_SELECT_ALL:
//		labl = _T("Select All");
		if( ispfs )
			text = _T("Selects all of the files and folders in the current portable file system folder.");
		else
		if( isreg )
			text = _T("Selects all of the values and keys in the current portable registry key.");
		break;

	case ID_EDIT_SET_DEF:
//		labl = _T("Choose Default In-Package App");
		text = _T("Allows you to choose the in-package app used to open the selected doc type.");
		break;

	case ID_EDIT_SET_DEF2:
//		labl = _T("Choose Default In-Package App Launcher");
		text = _T("Allows you to choose the in-package app launcher used to open the selected doc type.");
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
		text = _T("Creates a new work folder portable app launcher. ")
			   _T("Once created, use it to portably run the associated ")
			   _T("app. When satisfied, use Save to make it a ")
			   _T("permanent part of the package.");
		break;

	case  ID_FILE_NEW:
	case IDC_FILE_NEW:
//		labl = _T("New");
		text = _T("Opens a wizard that allows you to create a new portable ")
			   _T("package. Once created, the wizard allows you to add apps, ")
			   _T("app launchers, data, and fonts to the package. ")
			   _T("Use the New button's dropdown arrow to create a package of a predefined type.");
		break;

	case  ID_FILE_OPEN:
	case IDC_FILE_OPEN:
//		labl = _T("Open");
		text = _T("Opens an existing portable package folder for work folder-based editing ")
			   _T("and portably running apps using the app launchers ")
			   _T("and data contained within the package. ")
			   _T("Use the Open button's dropdown arrow to open a previously edited package.");
		break;

	case ID_FILE_OPEN_DIRECT:
//		labl = _T("Open In Place");
		text = _T("Opens an existing portable package folder for in-place editing ")
			   _T("and portably running apps using the app launchers ")
			   _T("and data contained within the package. ")
			   _T("Changes made to the package's settings and contents are applied ")
			   _T("directly to the package, so there is no way to undo the changes.");
		break;

	case  ID_FILE_OPEN_SYNCHD:
//		labl = _T("Open Synchronized");
		text = _T("Opens an existing portable package folder for work folder-based editing ")
			   _T("and portably running apps using the app launchers ")
			   _T("and data contained within the package. ")
			   _T("Changes made to the package's settings and contents are saved ")
			   _T("to the package using folder synchronization rather than folder copying.");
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

	case IDC_NEW:
//		labl = _T("New");
		if( ispfs )
			text = _T("Allows you to add a folder to the portable file system's contents. ")
				   _T("Select the button to get a dropdown menu of folder types.");
		else
		if( isreg )
			text = _T("Allows you to add a key to the portable registry's contents. ")
				   _T("Select the button to get a dropdown menu of key types.");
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

	case IDC_MAINTABS:
//		labl = _T("Package Tab");
		text = _T("Displays high-level information about the current package.");
		break;

	case IDC_MAINTABS+1:
//		labl = _T("Launcher Tab");
		text = _T("Displays high-level information about the currently selected app launcher.");
		break;

	case IDC_MAINTABS+2:
//		labl = _T("Launcher Tab");
		text = _T("Displays the current package's portable file system's contents.");
		break;

	case IDC_MAINTABS+3:
//		labl = _T("Portable Registry");
		text = _T("Displays the current package's portable registry's contents.");
		break;

	case IDC_MAINTABS+4:
//		labl = _T("Logging");
		text = _T("Displays the current package's current basic log file info.");
		break;

	case IDC_USERPROF:
//		labl = _T("User Profile");
		text = _T("Creates a new package using the User Profile package type. ")
			   _T("This package type portably stores most of the file system ")
			   _T("changes made within all of the special folders, including ")
			   _T("the high level user profile folder.");
		break;

	case IDC_VIEW:
//		labl = _T("View");
		if( ispfs )
			text = _T("Allows you to select how to display the portable file system's contents. ")
				   _T("Select the button to get a dropdown menu of display styles.");
		else
		if( isreg )
			text = _T("Allows you to select how to display the portable registry's contents. ")
				   _T("Select the button to get a dropdown menu of display styles.");
		break;

	case ID_VIEW_LVDETAILS:
//		labl = _T("Details");
		if( ispfs )
			text = _T("Displays the current package's portable file system's contents ")
				   _T("using a column based report style.");
		else
		if( isreg )
			text = _T("Displays the current package's portable registry's contents ")
				   _T("using a column based report style.");
		break;

	case ID_VIEW_LVDETREE:
		if( ispfs )
			text = _T("Displays the current package's portable file system's contents ")
				   _T("using an expandable folder tree and column based report style.");
		else
		if( isreg )
			text = _T("Displays the current package's portable registry's contents ")
				   _T("using an expandable key tree and column based report style.");
		break;

	case ID_VIEW_LVLRGICO:
		if( ispfs )
			text = _T("Displays the current package's portable file system's contents ")
				   _T("using a horizontally scrollable large icon based style.");
		else
		if( isreg )
			text = _T("Displays the current package's portable registry's contents ")
				   _T("using a horizontally scrollable large icon based style.");
		break;

	case ID_VIEW_LVSMLICO:
		if( ispfs )
			text = _T("Displays the current package's portable file system's contents ")
				   _T("using a horizontally scrollable small icon based style.");
		else
		if( isreg )
			text = _T("Displays the current package's portable registry's contents ")
				   _T("using a horizontally scrollable small icon based style.");
		break;

	case ID_VIEW_LVLIST:
		if( ispfs )
			text = _T("Displays the current package's portable file system's contents ")
				   _T("using a vertically scrollable small icon based style.");
		else
		if( isreg )
			text = _T("Displays the current package's portable registry's contents ")
				   _T("using a vertically scrollable small icon based style.");
		break;

	default:
		if( id >= IDC_PACKAGE_1 && (size_t)(id-IDC_PACKAGE_1) < gProps.recents.size() )
		{
			tstring path = gProps.recents[id-IDC_PACKAGE_1];
			tstring file = string::split(path, false, false, true, true);

//			labl = _T("Previously Opened Package");
			text = main::LoadText(_T("Opens the %s package for editing and use."));

			tchar      buff[1024];
			_sntprintf(buff, SIZEOF(buff), text.c_str(), file.c_str());
			text =     buff;
			break;
		}

//		labl = _T("");
		text = _T("");
		break;
	}

	if( text.size() )
		text = main::LoadText(text);

	tstring told = dlg::GetCtlTxt(hDlg, IDC_HELPTXT);

	if( text != told )
	{
//		dlg::SetCtlTxt(hDlg, IDC_HELPLBL, labl);
		dlg::SetCtlTxt(hDlg, IDC_HELPTXT, text);
	}
}

// ----------------------------------------------------------------------------
bool SetLauncherCfg(HWND hDlg, ctstring& lpth, const pkgLauncher& settings, tstring& jplRetPath)
{
	tstring boxDir = gRuntime.dir + PATHSEP + _T("Toolbox");
	tstring cfgDir = boxDir       + PATHSEP + _T("Configs");
	tstring qwkDir = boxDir       + main::QuickDir(true, false);

	if( !path::Exists(boxDir) ) return false;
	if( !path::Exists(cfgDir) ) return false;
	if( !path::Exists(qwkDir) ) return false;

	bool    app64      = path::BinaryType(lpth.c_str()) == SCS_64BIT_BINARY;
	tstring name       = string::split(lpth, false, false, true, false);

	tstring jplCurPath = boxDir + PATHSEP + (app64 ?  JPERUNNM64 : JPERUNNM32);
	tstring jplNewPath = qwkDir + PATHSEP +  name  + _T(".exe");
	tstring cfgCurPath = cfgDir + PATHSEP + _T("_AppLaunch_jauntePE.ini");
	tstring cfgNewPath = qwkDir + PATHSEP +  name  + _T("_jauntePE.ini");

	CopyFile(jplCurPath.c_str(), jplNewPath.c_str(), FALSE);
	CopyFile(cfgCurPath.c_str(), cfgNewPath.c_str(), FALSE);

	tstring fpath  = main::Detokenize(settings.apath);
	fpath          = path::RelPathToAbs(gRuntime.wrkpath, fpath);

	ChgLauncher(jplCurPath, jplNewPath, fpath, settings.name, settings.ltype == 0, true);

	tstring ppath  = settings.ltype == 1 ? path::AbsToRelFile(cfgNewPath, settings.apath) : settings.apath;

//	ppath          = main::Tokenize(ppath, settings.apath.c_str());
	ppath          = main::Tokenize(ppath, NULL);

	tstring parms  = settings.parms;
	tstring paths  = settings.paths;
	tstring prep   = settings.prepath;
	tstring postp  = settings.postpath;
	tstring moni   = string::totstr(settings.monitor);
	tstring prio   = string::totstr(settings.priority);
	tstring wtype  = string::totstr(settings.wtype);
	tstring ltype  = string::totstr(settings.ltype);
	tstring vers   = string::totstr(CURLAUNCHVERS);
	tstring exedir = settings.exedir ? _T("1") : _T("0");

	WritePrivateProfile(_T("Launch"), _T("Path"),        ppath,  cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("RunPrePath"),  prep,   cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("RunPostPath"), postp,  cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("RunMonitor"),  moni,   cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("RunPriority"), prio,   cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("RunType"),     wtype,  cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("Runtime"),     paths,  cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("Params"),      parms,  cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("ExeDir"),      exedir, cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("Type"),        ltype,  cfgNewPath);
	WritePrivateProfile(_T("Launch"), _T("Vers"),        vers,   cfgNewPath);

	// 2K and XP sometimes fail to get launcher icon when newres is still in scope, i.e.,
	// the handle it opens has not yet been released during SetAppsList processing

	bool discard = false;

	{
		eresource  newres;
		DWORD      sIni    = 0;
//		bool       discard = false;
		BYTE*      pIni    = main::ReadFile(cfgNewPath, sIni);
		bool       began   = pIni  ?  newres.Begin(jplNewPath, false) : false;
		discard            = began ? !newres.PackData(2, RT_RCDATA, pIni, sIni) : true;

		newres.End(discard);

		if(        pIni )    delete [] pIni;
		if(       !discard ) DeleteFile(cfgNewPath.c_str());
	}

	SetAppsList(hDlg);
	SetCfgsList(hDlg, TABLAUNCHER, false);
	SetTitle   (hDlg, true);

	jplRetPath = jplNewPath;

	return !discard;
}

// ----------------------------------------------------------------------------
void SetListViewStyles(HWND hDlg)
{
	HWND hApps    = GetDlgItem(hDlg, IDC_APPS);
	HWND hCfgs    = GetDlgItem(hDlg, IDC_SETTINGS);
	HWND hCPFS    = GetDlgItem(hDlg, IDC_CONTENTS);
	HWND hCReg    = GetDlgItem(hDlg, IDC_REGISTRY);
	HWND hLogC    = GetDlgItem(hDlg, IDC_LOGCONTS);

	uint exStyle1 = LVS_EX_FULLROWSELECT | LVS_EX_TRACKSELECT;
#ifdef LVS_EX_DOUBLEBUFFER
	exStyle1     |= main::IsXPPlus()     ? LVS_EX_DOUBLEBUFFER     : 0;
#endif

	uint exStyle2 = LVS_EX_FULLROWSELECT;
	exStyle2     |= gProps.oneclick      ? LVS_EX_ONECLICKACTIVATE : LVS_EX_TWOCLICKACTIVATE;
#ifdef LVS_EX_DOUBLEBUFFER
	exStyle2     |= main::IsXPPlus()     ? LVS_EX_DOUBLEBUFFER     : 0;
#endif
	exStyle2     |= main::IsXPPlus()     ? LVS_EX_LABELTIP         : 0;
//	exStyle2     |= main::IsVistaPlus()  ? LVS_EX_HEADERINALLVIEWS : 0;
	exStyle2     |= main::IsVistaPlus()  ? LVS_EX_AUTOAUTOARRANGE  : 0;

	ListView_SetExtendedListViewStyle(hCfgs, exStyle1);
	ListView_SetExtendedListViewStyle(hApps, exStyle2);
	ListView_SetExtendedListViewStyle(hCPFS, exStyle2);
	ListView_SetExtendedListViewStyle(hCReg, exStyle2);
	ListView_SetExtendedListViewStyle(hLogC, exStyle1);
}

// ----------------------------------------------------------------------------
void SetRecentsMenu(HMENU hPopup)
{
	if( !hPopup ) return;

	while( DeleteMenu(hPopup, 0, MF_BYPOSITION) );

	if( gProps.recents.empty() )
	{
		AppendMenu(hPopup, MF_STRING | MF_GRAYED, IDC_PACKAGE_1, _T("< empty >"));
	}
	else
	{
		int          r;
		tstrings     folds;
		HMENU        hSubMenu;
		tstring      rpath,   fold;
		bool         dsynchd, inplace, dssep, ipsep;
		MENUITEMINFO mii = {  sizeof(mii), MIIM_DATA, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

		if( gProps.recents.size() > 8 )
		{
			for( tstringIt it = gProps.recents.begin(); it != gProps.recents.end(); ++it )
			{
				dsynchd = it->find(TAGDSYNCHD) == 0;
				inplace = it->find(TAGINPLACE) == 0;
				rpath   = dsynchd ? it->substr(SIZEOF(TAGDSYNCHD)-1) : (inplace ? it->substr(SIZEOF(TAGINPLACE)-1) : *it);
				fold    = string::split(rpath, true, true);

				if( std::find(folds.begin(), folds.end(), fold) == folds.end() )
					folds.push_back(fold);
			}
		}
		else
		{
			folds.push_back(PATHSEP); // dummy folder to make the below loop work
		}

		std::sort(folds.begin(), folds.end());

		for( tstringIt fIt = folds.begin(); fIt != folds.end(); ++fIt )
		{
			r     = -1;
			dssep =  ipsep = true;
			fold  =  fIt->substr(0, fIt->size()-1);

			if( fold.size() )
				AppendMenu(hPopup, MF_STRING | MF_POPUP, (UINT)(hSubMenu = CreatePopupMenu()), fold.c_str());
			else
				hSubMenu = hPopup;

			for( tstringIt rIt = gProps.recents.begin(); rIt != gProps.recents.end(); ++rIt )
			{
				r++;
				dsynchd = rIt->find(TAGDSYNCHD) == 0;
				inplace = rIt->find(TAGINPLACE) == 0;
				rpath   = dsynchd ? rIt->substr(SIZEOF(TAGDSYNCHD)-1) : (inplace ? rIt->substr(SIZEOF(TAGINPLACE)-1) : *rIt);

				if( fold.empty() || string::split(rpath, true, true) == *fIt )
				{
					if( (!dsynchd && dssep) || (!inplace && ipsep) )
					{
						if( GetMenuItemCount(hSubMenu) )
							AppendMenu(hSubMenu, MF_SEPARATOR, 0, 0);
						if( dssep && !dsynchd )
							dssep =   false;
						if( ipsep && !inplace )
							ipsep =   false;
					}

					if( fold.size() )
						rpath  = string::split(rpath, false, false, true, true);

					if( dsynchd )
						rpath += main::LoadText(_T("\t<open synchrod>"));
					if( inplace )
						rpath += main::LoadText(_T("\t<open in place>"));

					mii.dwItemData = r;

					AppendMenu(hSubMenu, MF_STRING | MF_ENABLED, IDC_PACKAGE_1+r, rpath.c_str());
					SetMenuItemInfo(hSubMenu, IDC_PACKAGE_1+r, FALSE, &mii);
				}
			}
		}
	}
}

// ----------------------------------------------------------------------------
void SetRegCurr(HKEY hKey, ctstring& path)
{
	ContentsRegSet(hKey, path);
	SetEvent(ghRegDirChgs);
	Sleep(100);
}

// ----------------------------------------------------------------------------
void SetTitle(HWND hDlg, bool chgd, bool chgdjpe)
{
	gRuntime.pkgchgd = chgd;
	gRuntime.jpechgd = chgdjpe;
	tstring  pkgchgd = gRuntime.dsynchd ? (chgd ? _T(" * <Synchronized>") : _T(" <Synchronized>")) : (gRuntime.inplace ? _T(" <In Place>") : (chgd ? _T(" *") : _T("")));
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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool WritePrivateProfile(LPCTSTR sect, LPCTSTR name, bool value, ctstring& cfgpath)
{
	return WritePrivateProfileString(sect, name, value ? _T("1") : _T("0"), cfgpath.c_str()) == TRUE;
}

// ----------------------------------------------------------------------------
bool WritePrivateProfile(LPCTSTR sect, LPCTSTR name, int value, ctstring& cfgpath)
{
	tstring valstr = string::totstr(value);
	return  WritePrivateProfileString(sect, name, valstr.c_str(), cfgpath.c_str()) == TRUE;
}

// ----------------------------------------------------------------------------
bool WritePrivateProfile(LPCTSTR sect, LPCTSTR name, LPCTSTR value, ctstring& cfgpath)
{
	return WritePrivateProfileString(sect, name, value, cfgpath.c_str()) == TRUE;
}

// ----------------------------------------------------------------------------
bool WritePrivateProfile(LPCTSTR sect, LPCTSTR name, ctstring& value, ctstring& cfgpath)
{
	return WritePrivateProfileString(sect, name, value.c_str(), cfgpath.c_str()) == TRUE;
}

// ----------------------------------------------------------------------------
bool WritePrivateProfile(LPCTSTR sect, ctstrings& names, ctstrings& values, ctstring& cfgpath)
{
	// get rid of the old strings, but leave the section header in place ( yes I'm anal. :) )

	DWORD  size  =  512;
	tchar* buff  =  new tchar[size+1];
	DWORD  sizn  =  size-2;

	while( sizn ==  size-2 )
	{
		delete  []  buff;
		size    *=  2;
		buff     =  new tchar[size+1];
		sizn     =  GetPrivateProfileString(sect, NULL, _T(""), buff, size, cfgpath.c_str());
	}

	tchar* key   =  buff;

	while( size && *key )
	{
		WritePrivateProfile(sect, key, (LPCTSTR)NULL, cfgpath.c_str());
		key     += _tcslen(key) + 1;
	}

	delete [] buff;

	// write the new strings

	bool   ret   =  true;

	for( size_t i = 0; i < values.size(); i++ )
	{
		if( !WritePrivateProfile(sect, names[i].c_str(), values[i].c_str(), cfgpath.c_str()) )
			ret = false;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND gSortContentsList =   NULL;
bool gSortContentsUp[] = { false, false, false, false, false, false, false, false };
int  gSortContentsCol  =   SIZEOF(gSortContentsUp);

int  CALLBACK SortContentsCompare(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

// ----------------------------------------------------------------------------
void SortContents(HWND hList, int column, bool pfs)
{
	HWND   hHead =   ListView_GetHeader (hList);
	int    ncols =   Header_GetItemCount(hHead);
	HDITEM hdi   = { HDI_FORMAT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	if( column  >=   ncols )   return;

	gSortContentsList       =  hList;
	gSortContentsUp[column] = !gSortContentsUp[column] || column != gSortContentsCol;
	gSortContentsCol        =  column;

	ListView_SortItems(hList,  SortContentsCompare, pfs ? TRUE : FALSE);

	if( !main::IsXPPlus() )    return;

#ifdef HDF_SORTUP
	Header_GetItem(hHead, column, &hdi);
	hdi.fmt |=     gSortContentsUp[column] ? HDF_SORTUP   : HDF_SORTDOWN;
	hdi.fmt &=   ~(gSortContentsUp[column] ? HDF_SORTDOWN : HDF_SORTUP);
	Header_SetItem(hHead, column, &hdi);

	for( int i = 0; i < ncols; i++ )
	{
		if( i != column )
		{
			Header_GetItem(hHead, i, &hdi);
			hdi.fmt &= ~(HDF_SORTDOWN | HDF_SORTUP);
			Header_SetItem(hHead, i, &hdi);
		}
	}
#endif
}

// ----------------------------------------------------------------------------
int CALLBACK SortContentsCompare(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	tchar      text1[1024] =  _T("");
	tchar      text2[1024] =  _T("");
	LVFINDINFO lvfi        = { LVFI_PARAM, 0, 0, 0, 0, 0 };
	bool       pfs         =   lParamSort == TRUE;

	lvfi.lParam = lParam1;
	int  item1  = ListView_FindItem(gSortContentsList, -1, &lvfi);
	lvfi.lParam = lParam2;
	int  item2  = ListView_FindItem(gSortContentsList, -1, &lvfi);

	ListView_GetItemText(gSortContentsList, item1, gSortContentsCol, text1, SIZEOF(text1));
	ListView_GetItemText(gSortContentsList, item2, gSortContentsCol, text2, SIZEOF(text2));

	if( gSortContentsCol == 0 )
	{
		if( _tcscmp(text1, GOBACKLABEL) == 0 ) return -1;
		if( _tcscmp(text2, GOBACKLABEL) == 0 ) return  1;

		if( pfs )
		{
		}
		else
		{
		}
	}

	if( gSortContentsUp[gSortContentsCol] )
		return _tcsicmp(text1, text2);
	else
		return _tcsicmp(text2, text1);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void TabSwitch(HWND hDlg)
{
	bool tree    =   gProps.cnttree;
	HWND hApps   =   GetDlgItem(hDlg, IDC_APPS);
	HWND hCfgs   =   GetDlgItem(hDlg, IDC_SETTINGS);
	HWND hTabs   =   GetDlgItem(hDlg, IDC_TABS);
	HWND hTree   =   GetDlgItem(hDlg, IDC_CONTTREE);
	HWND hPick   =   GetDlgItem(hDlg, IDC_CONTLIST);
	HWND hBtns   =   GetDlgItem(hDlg, IDC_CONTBTNS);
	HWND hCPFS   =   GetDlgItem(hDlg, IDC_CONTENTS);
	HWND hCReg   =   GetDlgItem(hDlg, IDC_REGISTRY);
	HWND hLogC   =   GetDlgItem(hDlg, IDC_LOGCONTS);
	int  cstab   =   TabCtrl_GetCurSel(hTabs);
//	HWND hWnds[] = { hCfgs, hCfgs, hCPFS, hCReg };
	HWND hWnds[] = { hCfgs, hCfgs, hCPFS, hCReg, hLogC };
	HWND hShoT   =   hWnds[cstab];
	BOOL shoCnts =   cstab   == TABCONTENTS || cstab == TABREGISTRY;
	int  cmdCnts =   shoCnts ?  SW_SHOW : SW_HIDE;
	BOOL shoTree =   shoCnts && tree;
	HWND hShoC   =   shoTree ?  hTree   : hApps;
	HWND hHidC   =  !shoTree ?  hTree   : hApps;

	EnableWindow(hShoT, TRUE);    ShowWindow(hShoT, SW_SHOW);
	EnableWindow(hPick, shoCnts); ShowWindow(hPick, cmdCnts);
	EnableWindow(hBtns, shoCnts); ShowWindow(hBtns, cmdCnts);
	EnableWindow(hShoC, TRUE);    ShowWindow(hShoC, SW_SHOW);
	EnableWindow(hHidC, FALSE);   ShowWindow(hHidC, SW_HIDE);

	for( size_t w = 0; w <  SIZEOF(hWnds); w++ )
	{
		if( hWnds[w] !=  hShoT )
		{
			EnableWindow(hWnds[w], FALSE);
			ShowWindow  (hWnds[w], SW_HIDE);
		}
	}

	DragAcceptFiles(hCPFS, cstab == TABCONTENTS);

//	if( hShoT != hCfgs )
	if( hShoT != hCfgs && hShoT != hLogC )
		SetFocus(hShoT);

	SetCfgsList(hDlg, cstab);
//	SetCfgsList(hDlg, cstab, false, false, false);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma comment(lib, "mpr.lib")

// ----------------------------------------------------------------------------
DWORD WINAPI PFSDirChngsFunc(LPVOID pParam)
{
	DWORD   wait;
	tstring path;
	bool    init     =   true;
	HWND    hDlg     =  (HWND)pParam;
	HWND    hTabs    =   GetDlgItem(hDlg, IDC_TABS);
	DWORD   flags    =   FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE;
	HANDLE  hWaits[] = { NULL, ghPFSDirChgs };

	CoInitialize(0);
	WaitForInputIdle(GetCurrentProcess(), 5000);

	while( IsWindow(hDlg) || init )
	{
		while( true )
		{
			path = ContentsDirGet();

			if( !IsWindow(hDlg) )    break;
			if( path::Exists(path) ) break;

			Sleep(1000);
		}

		init      = false;
		hWaits[0] = FindFirstChangeNotification(path.c_str(), FALSE, flags);

		if( hWaits[0] == INVALID_HANDLE_VALUE ) break;
		if( !IsWindow(hDlg) )                   break;

		while( true )
		{
			wait = WaitForMultipleObjects(SIZEOF(hWaits), hWaits, FALSE, 1000);

			if( !IsWindow(hDlg) ) break;

			if( wait == WAIT_OBJECT_0 ) // change trigger
			{
				if( TabCtrl_GetCurSel(hTabs) == TABCONTENTS )
					PostMessage(hDlg, WM_COMMAND, ID_EDIT_REFRESH, 0);

				if( !FindNextChangeNotification(hWaits[0]) ) break;
				if( !path::Exists(path) )                    break;
			}
			else
			if( wait == WAIT_OBJECT_0+1 || wait == WAIT_TIMEOUT )
			{
				ResetEvent(ghPFSDirChgs);

//				if( ContentsDirGet() != path )
				if( wait == WAIT_OBJECT_0+1 || ContentsDirGet() != path )
					break; // user browsed to a different directory so restart
			}
			else
				break;
		}

		FindCloseChangeNotification(hWaits[0]);
	}

	CoUninitialize();
	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD WINAPI PorRegChngsFunc(LPVOID pParam)
{
	DWORD    wait;
	FILETIME date, newd;
	tstring  path, wrkpath, jpereg;

	bool     init     =   true;
	HWND     hDlg     =  (HWND)pParam;
	HWND     hTabs    =   GetDlgItem(hDlg, IDC_TABS);
	DWORD    flags    =   FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE;
	HANDLE   hWaits[] = { NULL, ghRegDirChgs };

	CoInitialize(0);
	WaitForInputIdle(GetCurrentProcess(), 5000);

	while( IsWindow(hDlg) || init )
	{
		while( true )
		{
			wrkpath = gRuntime.wrkpath;
			path    = wrkpath + JPESHPTH;
			jpereg  = path    + PATHSEP + _T("jauntePE.reg");

			if( !IsWindow(hDlg) )      break;
			if( path::Exists(jpereg) ) break;

			Sleep(1000);
		}

		init      = false;
		date      = path::Date(jpereg);
		hWaits[0] = FindFirstChangeNotification(path.c_str(), FALSE, flags);

		if( hWaits[0] == INVALID_HANDLE_VALUE ) break;
		if( !IsWindow(hDlg) )                   break;

		while( true )
		{
			wait = WaitForMultipleObjects(SIZEOF(hWaits), hWaits, FALSE, 1000);

			if( !IsWindow(hDlg) ) break;

			if( wait == WAIT_OBJECT_0 ) // change trigger
			{
				newd =  path::Date(jpereg);

				if( date.dwLowDateTime  != newd.dwLowDateTime ||
					date.dwHighDateTime != newd.dwHighDateTime )
				{
					if( TabCtrl_GetCurSel(hTabs) == TABREGISTRY )
						PostMessage(hDlg, WM_COMMAND, ID_EDIT_REFRESH, 0);

					if( newd.dwLowDateTime == 0 && newd.dwHighDateTime == 0 ) break;

					date = newd;
				}

				if( !FindNextChangeNotification(hWaits[0]) ) break;
				if( !path::Exists(path) )                    break;
			}
			else
			if( wait == WAIT_OBJECT_0+1 || wait == WAIT_TIMEOUT )
			{
				ResetEvent(ghRegDirChgs);

//				if( gRuntime.wrkpath != wrkpath )
				if( wait == WAIT_OBJECT_0+1 || gRuntime.wrkpath != wrkpath )
					break; // user opened/created a different package so restart
			}
			else
				break;
		}

		FindCloseChangeNotification(hWaits[0]);
	}

	CoUninitialize();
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
			return HelpTextWndProc(hWnd, uMsg, wParam, lParam);
		}
		break;

	case WM_DROPFILES:
		{
			LVHITTESTINFO  hti;
			HWND           hDlg  =  GetParent(hWnd);
			HDROP          hDrop = (HDROP)wParam;
			if(           !hDrop )  break;

			if( !IsWindowVisible(hWnd) ) break;

			DragQueryPoint(hDrop, &hti.pt);

			int item =   ListView_HitTest(hWnd, &hti);
			if( item == -1 )
			{
				tstring exep;
				tchar   path[1024];
				uint    nDrop = DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);

				for( uint p = 0; p < nDrop; p++ )
				{
					if( DragQueryFile(hDrop, p, path, SIZEOF(path)) )
					{
						if( path::IsApp(path) )
						{
							AddApp(hDlg, IDC_LAUNCHSYS, path);
						}
						else
						if( string::split(path, false, false, false, true) == _T(".lnk") )
						{
							shell::GetLinkInfo(path, &exep, 0, 0, 0, 0, 0);

							if( path::IsApp(exep) )
								AddApp(hDlg, IDC_LAUNCHSYS, exep.c_str());
						}
						else
						{
//							ErrorMsg(hDlg, _T("This functionality has not yet been implemented."), _T(""));
						}
					}
				}

				DragFinish(hDrop);
			}
			else
			{
				SelItem(hWnd, item);
				RunApp (hDlg, hDlg, item, hDrop);
			}
		}
		break;
	}

	return CallWindowProc(wndProc, hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK ContTreeWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	WNDPROC wndProc = (WNDPROC)GetProp(hWnd, JPEWNDPROC);

	switch( uMsg )
	{
	case WM_MOUSEMOVE:
		{
			return HelpTextWndProc(hWnd, uMsg, wParam, lParam);
		}
		break;

	case WM_DROPFILES:
		{
			TVHITTESTINFO  hti;
			HWND           hDlg  =  GetParent(hWnd);
			HDROP          hDrop = (HDROP)wParam;
			if(           !hDrop )  break;

			if( TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS )
			{
				DragQueryPoint(hDrop, &hti.pt);

				HTREEITEM   item  = TreeView_HitTest(hWnd, &hti);

				if( item && item != TreeView_GetRoot(hWnd) )
				{
					TreeView_SelectItem(hWnd, item);
					CopyDroppedFiles   (GetDlgItem(hDlg, IDC_CONTENTS), hDrop);
				}
				else
				{
					LPCTSTR badd = _T("Importing to the portable file system root is not allowed.\n\n")
								   _T("Left click on the appropriate folder icon to browse into it first.\n")
								   _T("If the appropriate folder does not yet exist, right click to add it.");

					ErrorMsg(hDlg, badd, _T(""));
				}
			}
			else
			{
				ErrorMsg(hDlg, _T("This functionality has not yet been implemented."), _T(""));
			}
		}
		break;

	case WM_SETCURSOR:
		{
			TVHITTESTINFO hti;
			GetCursorPos(&hti.pt);
			MapWindowPoints(NULL, hWnd, &hti.pt, 1);

			if( TreeView_HitTest(hWnd, &hti) && (hti.flags & TVHT_ONITEM) != 0 )
			{
				main::SetCursor(false, true);
				return TRUE;
			}
		}
		break;
	}

	return CallWindowProc(wndProc, hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK HelpTextWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	WNDPROC wndProc = (WNDPROC)GetProp(hWnd, JPEWNDPROC);

	switch( uMsg )
	{
	case WM_MOUSEMOVE:
		{
			SetHelpText(GetParent(hWnd), GetWindowLong(hWnd, GWL_ID));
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
			return HelpTextWndProc(hWnd, uMsg, wParam, lParam);
		}
		break;

	case WM_DROPFILES:
		{
		}
		break;
	}

	return CallWindowProc(wndProc, hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
void RenameLVItem(HWND hDlg, HWND hLV, int item)
{
	UINT     state =  LVIS_FOCUSED |   LVIS_SELECTED;
	ListView_SetItemState (hLV, (WPARAM)-1, 0,     state);
	ListView_SetItemState (hLV,  item,      state, state);
	SetTimer(hDlg, 1, 100, RenameTimerProc);
}

// ----------------------------------------------------------------------------
void CALLBACK RenameTimerProc(HWND hWnd, UINT uMsg, UINT event, DWORD time)
{
	KillTimer  (hWnd, event);
	SendMessage(hWnd, WM_COMMAND, ID_EDIT_RENAME, 0);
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

			width    += rc.right - rc.left;
			rb.bottom = rl.top   - 1;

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
	if( hDlg )
		dlg::Init(hDlg);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HDWP BegWindowPos(int   nw)   { return BeginDeferWindowPos(nw); }
bool EndWindowPos(HDWP& hDWP) { return EndDeferWindowPos  (hDWP) == TRUE; }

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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HFONT GetGUIFont()
{
	NONCLIENTMETRICS ncm;

	ncm.cbSize = sizeof(ncm);

	SystemParametersInfo(SPI_GETNONCLIENTMETRICS, ncm.cbSize, &ncm, 0);

	return CreateFontIndirect(&ncm.lfMessageFont);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HFONT GetMsgBoxFont()
{
	NONCLIENTMETRICS ncm;

	ncm.cbSize = sizeof(ncm);

	SystemParametersInfo(SPI_GETNONCLIENTMETRICS, ncm.cbSize, &ncm, 0);

	return CreateFontIndirect(&ncm.lfMessageFont);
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

	tstring localePath = gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + _T("Locales") + PATHSEP + locale + _T(".cfg");

	if( !path::Exists(localePath) )
	{
		localePath = gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + _T("Locales") + PATHSEP + _T("en-US") + _T(".cfg");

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
		EnumThreadWindows(GetCurrentThreadId(), SetTextModeProc, (LPARAM)NULL);
}

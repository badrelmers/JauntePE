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
//#include "resource.h"
//#include "dialog.h"
//#include "string.h"
//#include "shell.h"
//#include "help.h"
//#include "path.h"

//#include <commdlg.h>
//#include <shlwapi.h>
#include <shlobj.h>

#pragma  comment(lib, "comctl32")
//#pragma  comment(lib, "comdlg32")
//#pragma  comment(lib, "shell32")
//#pragma  comment(lib, "shlwapi")
//#pragma  comment(lib, "uxtheme")

#pragma  comment(lib, "delayimp")
#pragma  comment(linker, "/DELAYLOAD:comctl32.dll")
//#pragma  comment(linker, "/DELAYLOAD:comdlg32.dll")
//#pragma  comment(linker, "/DELAYLOAD:shell32.dll")
//#pragma  comment(linker, "/DELAYLOAD:shlwapi.dll")
//#pragma  comment(linker, "/DELAYLOAD:uxtheme.dll")
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadProps(props& _props, bool all);
void StorProps(props& _props);

void SetTextModeText(ctstring& textMode, bool apply);

props    gProps;
runtime  gRuntime;
tstrings gWndTxts;
tstrings gSects;
keyvals  gTxtMods;
keyvals  gStrings;
keyvals  gLocales;
keyvals  gHelpers;
*/
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK EnumDsksProc(LPTSTR name, LPARAM lParam)
{
	// get "Default", "Disconnect", and "Winlogon" desktops

	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK CloseExplorerBrowsersProc(HWND hWnd, LPARAM lParam)
{
	tchar wndClass[MAX_PATH];
	GetClassName(hWnd, wndClass, SIZEOF(wndClass));

	if( _tcsicmp(wndClass, _T("ExploreWClass")) == 0 )
		SendMessage(hWnd, WM_SYSCOMMAND, SC_CLOSE, 0);

	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK FindProgmanProc(HWND hWnd, LPARAM lParam)
{
	tchar wndClass[MAX_PATH];
	GetClassName(hWnd, wndClass, SIZEOF(wndClass));

	if( _tcsicmp(wndClass, _T("Progman")) == 0 )
	{
		HWND* phWnd = (HWND*)lParam;
		*phWnd      =  hWnd;
		return FALSE;
	}

	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK GetFirstWndProc(HWND hWnd, LPARAM lParam)
{
	HWND* phWnd = (HWND*)lParam;
	*phWnd      =  hWnd;
	return FALSE;
}

//int TestTheory();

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

/*	{
		TestTheory();
		return 0;
	}*/
	{
/*		{
			DWORD size;
			tchar name[MAX_PATH];
			GetUserObjectInformation(GetThreadDesktop(GetCurrentThreadId()), UOI_NAME, name, sizeof(name), &size);
//			EnumDesktops(GetProcessWindowStation(), EnumDsksProc, NULL);
//			LockWorkStation();
//			Sleep(4000);
		}*/

		HWND hWndDesktop = NULL;
		EnumWindows(FindProgmanProc, (LPARAM)&hWndDesktop);

		if( !hWndDesktop )
		{
			WinExec("explorer.exe", SW_SHOWNA);
			return 0;
		}

		HWND hTop = NULL;
		HWND hFor = NULL;

		EnumWindows(GetFirstWndProc, (LPARAM)&hTop);

		PostMessage(hWndDesktop, WM_CLOSE, 0, 0); // pops up "Turn off computer" dialog box

		{
			int    secns = 4;
			int    sleep = 100;
			int    tries = secns*1000/sleep;
			while( tries-- )
			{
				hFor = NULL;
				EnumWindows(GetFirstWndProc, (LPARAM)&hFor);
				if( !hFor || hFor == hTop ) Sleep(sleep);
			}
		}

		if( !hFor || hFor == hTop )
		{
			return 0;
		}

//		tchar wndClass[MAX_PATH], wndTitle[MAX_PATH];
//		GetClassName (hFor, wndClass, SIZEOF(wndClass));
//		GetWindowText(hFor, wndTitle, SIZEOF(wndTitle));

		EnumWindows(CloseExplorerBrowsersProc, NULL);

		DWORD wndPID;
		DWORD wndTID =   GetWindowThreadProcessId(hFor, &wndPID);
		BOOL  okaAtt =   AttachThreadInput(GetCurrentThreadId(), wndTID, TRUE);
		BYTE  keys[] = { VK_CONTROL, VK_MENU, VK_SHIFT, VK_ESCAPE };

		for( int kd = 0; kd < SIZEOF(keys); kd++ )
			keybd_event(keys[kd], MapVirtualKey(keys[kd], 0), 0, 0);

		for( int ku = SIZEOF(keys)-1; ku > -1; ku-- )
			keybd_event(keys[ku], MapVirtualKey(keys[ku], 0), KEYEVENTF_KEYUP, 0);

		AttachThreadInput(GetCurrentThreadId(), wndTID, FALSE);

		{
			int    secns = 4;
			int    sleep = 100;
			int    tries = secns*1000/sleep;
			while( tries-- )
			{
				hWndDesktop = NULL;
				EnumWindows(FindProgmanProc, (LPARAM)&hWndDesktop);
				if( hWndDesktop ) Sleep(sleep);
			}
		}

		if( !hWndDesktop )
		{
			WinExec("explorer.exe", SW_SHOWNA);
			return 0;
		}

//		tchar   nbr[16];
//		tstring msg = tstring(_T("Attach:\t")) + (okaAtt ? _T("Good\n") : _T("Not good\n")) + _T("PID:\t") + _itot(wndPID, nbr, 10) + _T("\nClass:\t") + wndClass + _T("\nTitle:\t") + wndTitle;
//		MessageBox(NULL, msg.c_str(), _T("JPE Desktop - Popup's class name/title"), MB_OK);

		return 0;
	}

/*	tchar modpth[MAX_PATH], moddrv[_MAX_DRIVE], moddir[_MAX_DIR], modfnm[_MAX_FNAME], modext[_MAX_EXT], modexe[MAX_PATH];
	GetModuleFileName(NULL, modpth, SIZEOF(modpth));

	string::split(modpth, moddrv, moddir, modfnm, modext);
	_tcscpy(modexe, modfnm);
	_tcscat(modexe, modext);

	gRuntime.appname = JPESHORT _T(" ") JPEAPPNM;
	gRuntime.apptitl = gRuntime.appname + _T(" v Alpha 0.3.0");
	gRuntime.profIni = _T("JauntePE.ini");

	{
		HWND hMine = FindWindow(_T("#32770"), gRuntime.apptitl.c_str());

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
	_tcscat(cdir, CHILDDIR);
	string::split(cdir, moddrv, moddir, NULL, NULL);
#endif

	moddir[_tcslen(moddir)-1] = _T('\0');
	gRuntime.dir     = tstring(moddrv) + moddir;
	gRuntime.profile = gRuntime.dir    + CHILDDIR + gRuntime.profIni;

	SetCurrentDirectory(gRuntime.dir.c_str());

	LoadProps(gProps, true);

//	if( IsNTBased() )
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
//	else
//		MessageBox(NULL, LoadText(IDS_NO9X).c_str(), modfnm,
//				   MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
*/
	return 0;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadProps(props& _props, bool all)
{
	if( path::Exists(gRuntime.profile) )
	{
		props loaded = _props;

		jpeKeyVal jkvgs[] =
		{
			jkvTStr, _T("TextMode"),        &loaded.textMode,
			jkvTStr, _T("HTMLPath"),        &loaded.htmPath.path,
			jkvBool, _T("HTMLRelPath"),     &loaded.htmPath.relPath,
			jkvBool, _T("HTMLUseTokens"),   &loaded.htmPath.useTokens,
			jkvTStr, _T("JPEDLLPath"),      &loaded.dllPath.path,
			jkvBool, _T("JPEDLLRelPath"),   &loaded.dllPath.relPath,
			jkvBool, _T("JPEDLLUseTokens"), &loaded.dllPath.useTokens,
			jkvTStr, _T("UPXPath"),         &loaded.upxPath.path,
			jkvBool, _T("UPXRelPath"),      &loaded.upxPath.relPath,
			jkvBool, _T("UPXUseTokens"),    &loaded.upxPath.useTokens,
			jkvTStr, _T("UPXDllPack"),      &loaded.upxDllPack,
			jkvTStr, _T("UPXExePack"),      &loaded.upxExePack,
			jkvTStr, _T("UPXUnpack"),       &loaded.upxUnpack
		};
		jpeKeyVal jkvps[] =
		{
			jkvByte,  _T("IdentMode"),      &loaded.identMode,
			jkvBool,  _T("UseIcon"),        &loaded.useIcon,
			jkvBool,  _T("ModFrame"),       &loaded.modFrame,
			jkvBool,  _T("FlashDisco"),     &loaded.flashDisco,
			jkvBool,  _T("IconDisco"),      &loaded.iconDisco,
			jkvDword, _T("InnerColor"),     &loaded.innerColor,
			jkvDword, _T("OuterColor"),     &loaded.outerColor,
			jkvByte,  _T("RegTokens"),      &loaded.regTokens
		};

		LPCTSTR profile = gRuntime.profile.c_str();

		if( all )
		{
		main::GetIniSects   (                        NULL, 0, profile, gSects);
		main::GetIniSectVals(_T("TextModes"),        NULL, 0, profile, gTxtMods);
		}

		main::GetIniSectVals(_T("GeneralSettings"),  NULL, 0, profile, jkvgs, SIZEOF(jkvgs));
		main::GetIniSectVals(_T("PersonalSettings"), NULL, 0, profile, jkvps, SIZEOF(jkvps));

//		main::Detokenize(loaded.htmPath,  profile);
//		main::Detokenize(loaded.dllPath,  profile);
//		main::Detokenize(loaded.upxPath,  profile);

		if( all )
		SetTextModeText (loaded.textMode, false);

		_props = loaded;
	}
}

// ----------------------------------------------------------------------------
void StorProps(props& _props)
{
	props     loaded;
	LoadProps(loaded, false);

	if( loaded != _props )
	{
		tstring strg, strp;
		tstring eqs = _T("="),  yes = _T("1"), no = _T("0"), mbe = _T("2");
		tchar   eol = _T('\n'), eos = _T('\0');

		strg += _T("TextMode")        + eqs +  _props.textMode                      + eol;
		strg += _T("HTMLPath")        + eqs +  _props.htmPath.path                  + eol;
		strg += _T("HTMLRelPath")     + eqs + (_props.htmPath.relPath   ? yes : no) + eol;
		strg += _T("HTMLUseTokens")   + eqs + (_props.htmPath.useTokens ? yes : no) + eol;
		strg += _T("JPEDLLPath")      + eqs +  _props.dllPath.path                  + eol;
		strg += _T("JPEDLLRelPath")   + eqs + (_props.dllPath.relPath   ? yes : no) + eol;
		strg += _T("JPEDLLUseTokens") + eqs + (_props.dllPath.useTokens ? yes : no) + eol;
		strg += _T("UPXPath")         + eqs +  _props.upxPath.path                  + eol;
		strg += _T("UPXRelPath")      + eqs + (_props.upxPath.relPath   ? yes : no) + eol;
		strg += _T("UPXUseTokens")    + eqs + (_props.upxPath.useTokens ? yes : no) + eol;
		strg += _T("UPXDllPack")      + eqs +  _props.upxDllPack                    + eol;
		strg += _T("UPXExePack")      + eqs +  _props.upxExePack                    + eol;
		strg += _T("UPXUnpack")       + eqs +  _props.upxUnpack                     + eol;
		strg += eol;

		tchar   nbr[16];
		tchar*  kvgs = new tchar[strg.size()+1];
		_tcscpy(kvgs,  strg.c_str());
		LPTSTR  chrg = kvgs - 1;
		while(  chrg = _tcschr(++chrg, eol) )
			   *chrg = eos;

		strp += _T("IdentMode")  + eqs + _itot ((int)_props.identMode,     nbr, 10) + eol;
		strp += _T("UseIcon")    + eqs + _itot (_props.useIcon    ? 1 : 0, nbr, 10) + eol;
		strp += _T("ModFrame")   + eqs + _itot (_props.modFrame   ? 1 : 0, nbr, 10) + eol;
		strp += _T("FlashDisco") + eqs + _itot (_props.flashDisco ? 1 : 0, nbr, 10) + eol;
		strp += _T("IconDisco")  + eqs + _itot (_props.iconDisco  ? 1 : 0, nbr, 10) + eol;
		strp += _T("InnerColor") + eqs + _ultot(_props.innerColor,         nbr, 10) + eol;
		strp += _T("OuterColor") + eqs + _ultot(_props.outerColor,         nbr, 10) + eol;
		strp += _T("RegTokens")  + eqs + _itot ((int)_props.regTokens,     nbr, 10) + eol;
		strp += eol;

		tchar*  kvps = new tchar[strp.size()+1];
		_tcscpy(kvps,  strp.c_str());
		LPTSTR  chrp = kvps - 1;
		while(  chrp = _tcschr(++chrp, eol) )
			   *chrp = eos;

		WritePrivateProfileSection(_T("GeneralSettings"),  kvgs, gRuntime.profile.c_str());
		WritePrivateProfileSection(_T("PersonalSettings"), kvps, gRuntime.profile.c_str());

		delete [] kvgs;
		delete [] kvps;
	}
}
*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma comment(lib, "advapi32")
#pragma comment(linker, "/DELAYLOAD:advapi32.dll")

LONG RegSaveKeyEx(HKEY hKey, LPCTSTR filePath, LPSECURITY_ATTRIBUTES pSecAttrs);

HANDLE ElevatedAccessOn (bool& aon, LPCTSTR name);
void   ElevatedAccessOff(bool  aon, HANDLE  hToken, LPCTSTR name);

// ----------------------------------------------------------------------------
int TestTheory()
{
	DWORD   disp;
	tstring path;
	bool    okay   =    true;
	HKEY    hKey   =    NULL;
	tstring main   =   _T("JauntePE Sandboxes");
	tstring regp   =   _T("C:/myPortables/Firefox 3.0/JPE/jauntePE.reg");
	tstring strs[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_CONFIG"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS"), _T("HKEY_CURRENT_USER") };
	HKEY    keys[] = {     HKEY_CLASSES_ROOT,       HKEY_CURRENT_CONFIG,       HKEY_LOCAL_MACHINE,       HKEY_USERS,       HKEY_CURRENT_USER   };

	for( int k1 = 0; k1 < SIZEOF(keys); k1++ )
	{
		path       = main + _T("\\") + regp + _T("\\") + strs[k1];
		LONG err1  = RegCreateKeyEx(HKEY_CURRENT_USER, path.c_str(), 0, _T("JauntePE"), 0, KEY_ALL_ACCESS, NULL, &hKey, &disp);
		LONG err2  = RegOverridePredefKey(keys[k1], hKey);
		LONG err3  = RegCloseKey(hKey);
		if(  err1 != ERROR_SUCCESS || err2 != ERROR_SUCCESS ||
			 err3 != ERROR_SUCCESS )
		{
			okay   = false;
			break;
		}
	}

	if( !okay ) return 0;

	{
		TCHAR   name[MAX_PATH];
		DWORD   indx = 0, sznm = SIZEOF(name);
		tstring mesg = _T("HKCU sub-keys:\n\n");

		while( RegEnumKeyEx(HKEY_CURRENT_USER, indx++, name, &sznm, NULL, NULL, NULL, NULL) == ERROR_SUCCESS )
		{
			mesg += tstring(name) + _T("\n");
			sznm  = SIZEOF (name);
		}

		MessageBox(NULL, mesg.c_str(), _T("TestTheory"), MB_OK);
	}

	{
		LONG err1  = RegCreateKeyEx(HKEY_CURRENT_USER, _T("Software\\JauntePE"), 0, NULL, 0, KEY_ALL_ACCESS, NULL, &hKey, &disp);
		LONG err2  = RegSetValueEx(hKey, _T("Value1"), 0, REG_DWORD, (CONST BYTE*)&err1,        sizeof(LONG));
		LONG err3  = RegSetValueEx(hKey, _T("Value2"), 0, REG_SZ,    (CONST BYTE*)regp.c_str(), regp.size()+1);
		LONG err4  = RegCloseKey(hKey);
		if(  err1 != ERROR_SUCCESS || err2 != ERROR_SUCCESS ||
			 err3 != ERROR_SUCCESS || err4 != ERROR_SUCCESS )
		{
			okay   = false;
		}
	}

	if( !okay ) return 0;

	{
		LONG err1  = RegCreateKeyEx(HKEY_CLASSES_ROOT, _T("JauntePE\\CLSID"), 0, NULL, 0, KEY_ALL_ACCESS, NULL, &hKey, &disp);
		LONG err2  = RegSetValueEx(hKey, _T("Value1"), 0, REG_DWORD, (CONST BYTE*)&err1,        sizeof(LONG));
		LONG err3  = RegSetValueEx(hKey, _T("Value2"), 0, REG_SZ,    (CONST BYTE*)regp.c_str(), regp.size()+1);
		LONG err4  = RegCloseKey(hKey);
		if(  err1 != ERROR_SUCCESS || err2 != ERROR_SUCCESS ||
			 err3 != ERROR_SUCCESS || err4 != ERROR_SUCCESS )
		{
			okay   = false;
		}
	}

	if( !okay ) return 0;

	for( int k2 = 0; k2 < SIZEOF(keys); k2++ )
	{
		LONG err1  = RegOverridePredefKey(keys[k2], NULL);
		if(  err1 != ERROR_SUCCESS )
		{
			okay   = false;
			break;
		}
	}

	if( !okay ) return 0;

	{
//		bool   aon;
		path          = main + _T("\\") + regp;
		LONG   err1   = RegOpenKey(HKEY_CURRENT_USER, path.c_str(), &hKey);
		path          = regp + _T(".hive");
//		HANDLE hToken = ElevatedAccessOn(aon, SE_BACKUP_NAME);

//		if( hToken )
//		{
//			LONG err2 = RegSaveKey(hKey, path.c_str(), NULL);
//			ElevatedAccessOff(aon, hToken, SE_BACKUP_NAME);
//		}
//		else
		{
			LONG err2 = RegSaveKeyEx(hKey, path.c_str(), NULL);
		}

		LONG err3 = RegCloseKey(hKey);
	}

	return 0;
}

// ----------------------------------------------------------------------------
void GetRegKeyLines(HKEY hKey, ctstring& sKey, HANDLE hFile);

// ----------------------------------------------------------------------------
LONG RegSaveKeyEx(HKEY hKey, LPCTSTR filePath, LPSECURITY_ATTRIBUTES pSecAttrs)
{
	LONG   ret   = ERROR_SUCCESS;
	HANDLE hFile = CreateFile(filePath, GENERIC_WRITE, 0, pSecAttrs, CREATE_ALWAYS, 0, NULL);
	DWORD  writ;

	if( hFile && hFile != INVALID_HANDLE_VALUE )
	{
		tstring hedr = _T("Windows Registry Editor Version 5.00\r\n\r\n");

		WriteFile(hFile, hedr.c_str(), hedr.size()*sizeof(TCHAR), &writ, NULL);

		GetRegKeyLines(hKey, _T(""), hFile);

		CloseHandle(hFile);
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring HexStr(const BYTE* data, DWORD size)
{
	tstring ret;

	if( data && size )
	{
		ret.resize(size*3-1);

		_stprintf(&ret[0], _T("%2.2X"), (int)data[0]);

		size_t c = 2;
		for( DWORD b = 1; b < size; b++ )
		{
			ret[c++] = _T(',');
			_stprintf(&ret[c], _T("%2.2X"), (int)data[b]);
			c += 2;
		}
	}

	return  ret;
}

// ----------------------------------------------------------------------------
astring UnToAs(LPCWSTR u)
{
	tstring a;
	size_t  c = 0;

	if( u )
	{
		a.resize(wcslen(u));

		while( *u )
			a[c++] = (CHAR)(*u++);
	}

	return a;
}

// ----------------------------------------------------------------------------
void GetRegKeyLines(HKEY hKey, ctstring& sKey, HANDLE hFile)
{
	FILETIME ft;
	HKEY     hSub;
	tstring  line;
	DWORD    writ, type;
	BYTE     data[MAX_PATH];
	WCHAR    namw[MAX_PATH];
	TCHAR    name[MAX_PATH],      clss[MAX_PATH],       styp[16];
	DWORD    kndx = 0,            vndx = 0;
	DWORD    sznm = SIZEOF(name), szcl = SIZEOF(clss),  szdt = SIZEOF(data);
	tstring  pref = _T("["),      post = _T("]"),       clnm = _T("!=");
	tstring  npre = _T("\""),     hpre = _T("\"=hex("), hpst = _T("):");
	tstring  eols = _T("\r\n");

	if( sKey.size() )
		pref += sKey + _T("\\");

	while( RegEnumKeyEx(hKey, kndx++, name, &sznm, NULL, clss, &szcl, &ft) == ERROR_SUCCESS )
	{
		line = pref + name + post + eols;
		WriteFile(hFile, line.c_str(), line.size()*sizeof(TCHAR), &writ, NULL);

		if( szcl )
		{
			line = clnm + clss + eols;
			WriteFile(hFile, line.c_str(), line.size()*sizeof(TCHAR), &writ, NULL);
		}

		if( RegOpenKey(hKey, name, &hSub) == ERROR_SUCCESS )
		{
			vndx = 0;
			sznm = SIZEOF(name);

			while( RegEnumValueW(hSub, vndx++, namw, &sznm, NULL, &type, data, &szdt) == ERROR_SUCCESS )
			{
				line = npre + UnToAs(namw) + hpre + _itot(type, styp, 16) + hpst + HexStr(data, szdt) + eols;
				WriteFile(hFile, line.c_str(), line.size()*sizeof(TCHAR), &writ, NULL);
				sznm = SIZEOF(name);
				szdt = SIZEOF(data);
			}

			RegCloseKey(hSub);
		}

		WriteFile(hFile, eols.c_str(), eols.size()*sizeof(TCHAR), &writ, NULL);

		sznm = SIZEOF(name);
		szcl = SIZEOF(clss);
	}

	kndx = 0;
	sznm = SIZEOF(name);

	while( RegEnumKeyEx(hKey, kndx++, name, &sznm, NULL, NULL, NULL, NULL) == ERROR_SUCCESS )
	{
		if( RegOpenKey(hKey, name, &hSub) == ERROR_SUCCESS )
		{
			pref.clear();
			if( sKey.size() ) pref = sKey + _T("\\");
			pref += name;
			GetRegKeyLines(hSub, pref, hFile);
			RegCloseKey(hSub);
		}

		sznm = SIZEOF(name);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef BOOL (__stdcall *tdOpenThreadToken)(HANDLE hThread, DWORD access, BOOL asSelf, PHANDLE hToken);
typedef BOOL (__stdcall *tdImpersonateSelf)(SECURITY_IMPERSONATION_LEVEL ImpersonationLevel);
typedef BOOL (__stdcall *tdGetTokenInformation)(HANDLE hToken, TOKEN_INFORMATION_CLASS tic, LPVOID pTI, DWORD tiLen, PDWORD retLen);
typedef BOOL (__stdcall *tdLookupPrivilegeValueA)(LPCSTR sysName, LPCSTR name, PLUID pLUID);
typedef BOOL (__stdcall *tdAdjustTokenPrivileges)(HANDLE hToken, BOOL disableAll, PTOKEN_PRIVILEGES pNew, DWORD bufLen, PTOKEN_PRIVILEGES pOld, PDWORD retLen);

bool SetPrivilege(tdLookupPrivilegeValueA& pLookupPrivilegeValueA, tdAdjustTokenPrivileges& pAdjustTokenPrivileges, HANDLE hToken, LPCSTR privilege, bool enable);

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
HANDLE ElevatedAccessOn(bool& aon, LPCTSTR name)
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

			if( pLookupPrivilegeValueA(NULL, name, &luid) )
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

	if( !aon && !SetPrivilege(pLookupPrivilegeValueA, pAdjustTokenPrivileges, hToken, name, TRUE) )
	{
		CloseHandle(hToken);
		FreeLibrary(hLib);
		return NULL;
	}

	FreeLibrary(hLib);

	return hToken;
}

// ----------------------------------------------------------------------------
void ElevatedAccessOff(bool aon, HANDLE hToken, LPCTSTR name)
{
	tdOpenThreadToken       pOpenThreadToken       = NULL;
	tdImpersonateSelf       pImpersonateSelf       = NULL;
	tdGetTokenInformation   pGetTokenInformation   = NULL;
	tdLookupPrivilegeValueA pLookupPrivilegeValueA = NULL;
	tdAdjustTokenPrivileges pAdjustTokenPrivileges = NULL;

	HMODULE hLib = GetAccessAddrs(pOpenThreadToken, pImpersonateSelf, pGetTokenInformation, pLookupPrivilegeValueA, pAdjustTokenPrivileges);

	if( !hLib ) return;
	if( !aon )  SetPrivilege(pLookupPrivilegeValueA, pAdjustTokenPrivileges, hToken, name, FALSE);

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
}
*/

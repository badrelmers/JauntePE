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
#include "mainDlg.h"
#include "resource.h"
#include "msgDlg.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
#include "help.h"
#include "path.h"

#include <commdlg.h>
#include <shlwapi.h>
#include <shlobj.h>
#include <regstr.h>
#include <stdio.h>

#pragma  comment(lib, "advapi32")
#pragma  comment(lib, "comctl32")
#pragma  comment(lib, "comdlg32")
#pragma  comment(lib, "shell32")
#pragma  comment(lib, "shlwapi")
#pragma  comment(lib, "uxtheme")

#pragma  comment(lib, "delayimp")
#pragma  comment(linker, "/DELAYLOAD:advapi32.dll")
#pragma  comment(linker, "/DELAYLOAD:comctl32.dll")
#pragma  comment(linker, "/DELAYLOAD:comdlg32.dll")
#pragma  comment(linker, "/DELAYLOAD:shell32.dll")
#pragma  comment(linker, "/DELAYLOAD:shlwapi.dll")
#pragma  comment(linker, "/DELAYLOAD:uxtheme.dll")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void StorProps(props& _props);

bool FindSysInstalls(lockStrs& dirs);
void SetTextModeText(ctstring& textMode, bool apply);

props    gProps;
runtime  gRuntime;
tstrings gWndTxts;
keyvals  gStrings;
keyvals  gLocales;
keyvals  gHelpers;
keyvals  gIsInsts;
tstrings gAppDirs;
tstrings gPkgDirs;
lockStrs gInstDirs;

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

	string::split(modpth, moddrv, moddir, modfnm, modext);
	_tcscpy(modexe, modfnm);
	_tcscat(modexe, modext);

	gRuntime.appname = JPESHORT _T(" ") JPEAPPNM;
	gRuntime.apptitl = gRuntime.appname + _T(" v Alpha 0.3.0");
	gRuntime.profIni = _T("JauntePE.ini");

	HWND hMine = FindWindow(_T("#32770"), gRuntime.apptitl.c_str());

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
	gRuntime.profile = gRuntime.dir    + CHILDDIR + gRuntime.profIni;

	SetCurrentDirectory(gRuntime.dir.c_str());

	FindSysInstalls(gInstDirs);

	LoadProps(gProps, true, false);

	{
		typedef BOOL (__stdcall *tdIsWow64Process)(HANDLE hProcess, PBOOL Wow64Process);
		tdIsWow64Process pIsWow64Process = (tdIsWow64Process)GetProcAddress(GetModuleHandle(_T("kernel32.dll")), "IsWow64Process");
		BOOL             isWow64 = FALSE;

		if( pIsWow64Process && pIsWow64Process(GetCurrentProcess(), &isWow64) && isWow64 )
		{
			MessageBox(NULL, _T("64-bit Windows versions are not supported."), gRuntime.apptitl.c_str(), MB_OK | MB_ICONINFORMATION);
			return 0;
		}
	}

//	if( IsNTBased() )
	{
		HMODULE hMod = GetModuleHandle(NULL);
//		HWND    hOwn = FindWindow(NULL, _T("JauntePE v Alpha 0.3.0"));
		HWND    hOwn = NULL;

		if( hOwn )
		{
			MSG  msg;
			HWND hDlg = CreateDialogParam(hMod, MAKEINTRESOURCE(IDD_MAIN), hOwn, MainDlgProc, 0);

			if( hDlg )
			{
				PostMessage(hOwn, WM_SWITCHTO, TRUE, (LPARAM)hDlg);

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
					PostMessage(hOwn, WM_SWITCHTO, FALSE, (LPARAM)hDlg);
			}
		}
		else
			DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_MAIN), NULL, MainDlgProc, 0);

		StorProps(gProps);
	}
//	else
//		main::ErrorMsg(NULL, NULL, IDS_NO9X);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadProps(props& _props, bool all, bool globalOnly)
{
	if( !path::Exists(gRuntime.profile) ) return;

	props   loaded  = _props;
	LPCTSTR profile = gRuntime.profile.c_str();

	if( all || globalOnly )
	{
		jpeKeyVal jkvgs[] =
		{
			jkvTStr, _T("TextMode"),   &loaded.textMode,
			jkvTStr, _T("HTMLPath"),   &loaded.htmPath,
			jkvTStr, _T("JPEDLLPath"), &loaded.dllPath,
			jkvTStr, _T("UPXPath"),    &loaded.upxPath,
			jkvTStr, _T("UPXDllPack"), &loaded.upxDllPack,
			jkvTStr, _T("UPXExePack"), &loaded.upxExePack,
			jkvTStr, _T("UPXUnpack"),  &loaded.upxUnpack
		};
		jpeKeyVal jkvps[] =
		{
			jkvTStr, _T("IdentMode"),  &loaded.identMode,
			jkvTStr, _T("UseIcon"),    &loaded.useIcon,
			jkvTStr, _T("ModFrame"),   &loaded.modFrame,
			jkvTStr, _T("FlashDisco"), &loaded.flashDisco,
			jkvTStr, _T("IconDisco"),  &loaded.iconDisco,
			jkvTStr, _T("InnerColor"), &loaded.innerColor,
			jkvTStr, _T("OuterColor"), &loaded.outerColor,
			jkvTStr, _T("RegTokens"),  &loaded.regTokens
		};

		main::GetIniSectVals(_T("GeneralSettings"),  NULL, 0, profile, jkvgs, SIZEOF(jkvgs));
		main::GetIniSectVals(_T("PersonalSettings"), NULL, 0, profile, jkvps, SIZEOF(jkvps));

		main::Detokenize(loaded.htmPath, profile);
		main::Detokenize(loaded.dllPath, profile);
		main::Detokenize(loaded.upxPath, profile);

		loaded.htmPath = path::RelPathToAbs(gRuntime.dir, loaded.htmPath);
		loaded.dllPath = path::RelPathToAbs(gRuntime.dir, loaded.dllPath);
		loaded.upxPath = path::RelPathToAbs(gRuntime.dir, loaded.upxPath);

		SetTextModeText(loaded.textMode, false);

		if( all )
		{
			tstrings keys;
			main::GetIniSectVals(_T("QuickieIsInstaller"), NULL, 0, profile,       gIsInsts);
			main::GetIniSectVals(_T("QuickieAppPaths"),    NULL, 0, profile, keys, gAppDirs);
			main::GetIniSectVals(_T("QuickiePkgPaths"),    NULL, 0, profile, keys, gPkgDirs);
		}
	}

	if( !globalOnly )
	{
		jpeKeyVal jkvqs[] =
		{
			jkvTStr, _T("Config"),      &loaded.config,
			jkvBool, _T("NoPrompts"),   &loaded.noPrompts,
			jkvBool, _T("DelInsts"),    &loaded.delInsts,
			jkvBool, _T("UPXApps"),     &loaded.upxApps,
			jkvBool, _T("OptStartup"),  &loaded.optStartup,
			jkvBool, _T("StoreCfg"),    &loaded.storeCfg,
			jkvBool, _T("BestFit"),     &loaded.bestFit,
			jkvBool, _T("ExcTemp"),     &loaded.excTemp,
			jkvBool, _T("ReuseApp"),    &loaded.reuseApp,
			jkvBool, _T("UseDefault"),  &loaded.useDefault,
			jkvTStr, _T("LastApp"),     &loaded.lastApp,
			jkvTStr, _T("LastQuickie"), &loaded.lastQwk
		};

		main::GetIniSectVals(_T("QuickieSettings"), NULL, 0, profile, jkvqs, SIZEOF(jkvqs));

		if( loaded.lastApp.size() )
		{
			main::Detokenize(loaded.lastApp, profile);
			loaded.lastApp = path::RelPathToAbs(gRuntime.dir, loaded.lastApp);
		}
	}

	_props = loaded;
}

// ----------------------------------------------------------------------------
void StorProps(props& _props)
{
	props     loaded;
	LoadProps(loaded, false, false);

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
			main::Tokenize(_props.lastApp, gRuntime.profile.c_str());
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

		WritePrivateProfileSection(_T("QuickieSettings"), kvs, gRuntime.profile.c_str());

		delete [] kvs;
	}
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
DWORD WINAPI FindSysInstallsProc(LPVOID lParam);

// ----------------------------------------------------------------------------
bool FindSysInstalls(lockStrs& dirs)
{
	DWORD  tid;
	HANDLE hThrd = CreateThread(NULL, 0, FindSysInstallsProc, (LPVOID)&dirs, CREATE_SUSPENDED, &tid);

	if( hThrd )
	{
		SetThreadPriority(hThrd, THREAD_PRIORITY_LOWEST);
		ResumeThread(hThrd);
		CloseHandle(hThrd);
	}

	return hThrd != NULL;
}

// ----------------------------------------------------------------------------
DWORD WINAPI FindSysInstallsProc(LPVOID lParam)
{
	if( !lParam )
		return FALSE;

	DWORD     size;
	LPTSTR    last;
	HKEY      hKey, hSub;
	tchar     subKey[MAX_PATH], path[MAX_PATH], pth[MAX_PATH], dir[_MAX_DIR];
	lockStrs* dirs = (lockStrs*)lParam;
	int       i    = -1;

	if( RegOpenKey(HKEY_LOCAL_MACHINE, REGSTR_PATH_UNINSTALL, &hKey) == ERROR_SUCCESS )
	{
		while( true )
		{
			subKey[0] = _T('\0');
			RegEnumKey(hKey, ++i, subKey, SIZEOF(subKey));
			if( !subKey[0] ) break;

			if( RegOpenKey(hKey, subKey, &hSub) == ERROR_SUCCESS )
			{
				path[0] = _T('\0');
				size    = sizeof(path);

				RegQueryValueEx(hSub, REGSTR_VAL_UNINSTALLER_COMMANDLINE, NULL, NULL, (LPBYTE)path, &size);
				RegCloseKey(hSub);

				if( path[0] )
				{
					// handle malformed paths with spaces in them that aren't quoted

					last = _tcsrchr(path, _T('\\'));

					if( last )
					{
						if( last = _tcschr(last, _T(' ')) )
							last[0] = _T('\0');

						PathUnquoteSpaces(path);

						if( path::Exists(path) && path::IsApp(path) )
						{
							// need code to handle possibility that uninstaller is in
							// a subdir of the install dir (or subdir of subdir of ...)
							// since, of course, MS didn't require an "install path"
							// value

							// also need to handle possibility that the path is a
							// 8.3 short path, not a long path

							string::split(path, pth, dir, NULL, NULL);
							_tcscat(pth, dir);
							pth[_tcslen(pth)-1] = _T('\0'); // get rid of last slash
							dirs->list.push_back(pth);
						}
					}
				}
			}
		}

		RegCloseKey(hKey);
	}

	dirs->done = true;

	return dirs->list.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring ListView_GetSubItem(HWND hList, LPARAM lParam, int subItem)
{
	LVITEM  lvi = { LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	int     num =   ListView_GetItemCount(hList);
	tchar   txt[1024];
	tstring ret;

	for( int i = 0; i < num; i++ )
	{
		lvi.iItem = i;
		ListView_GetItem(hList, &lvi);
		if( lvi.lParam == lParam )
		{
			ListView_GetItemText(hList, i, subItem, txt, SIZEOF(txt));
			ret = txt;
			break;
		}
	}

	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK SetTextModeProc(HWND hWnd, LPARAM lParam)
{
	EnumChildWindows(hWnd, SetTextModeProc, lParam);
	main::SetWindowText(hWnd);
	return TRUE;
}

// ----------------------------------------------------------------------------
void SetTextModeText(ctstring& textMode, bool apply)
{
	tstring stringSect = JPEAPPNM + textMode + _T("StringText");
	tstring localeSect = JPEAPPNM + textMode + _T("LocaleText");
	tstring helperSect = JPEAPPNM + textMode + _T("HelperText");

	main::GetIniSectVals(stringSect.c_str(), NULL, 0, gRuntime.profile.c_str(), gStrings);
	main::GetIniSectVals(localeSect.c_str(), NULL, 0, gRuntime.profile.c_str(), gLocales);
	main::GetIniSectVals(helperSect.c_str(), NULL, 0, gRuntime.profile.c_str(), gHelpers);

	if( apply )
		EnumThreadWindows(GetCurrentThreadId(), SetTextModeProc, 0);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int CALLBACK BrowseToFolderCB(HWND hWnd, UINT uMsg, LPARAM lParam, LPARAM pData)
{
	switch( uMsg )
	{
	case BFFM_INITIALIZED:
		{
			if( pData )
				SendMessage(hWnd, BFFM_SETSELECTION, *((LPCTSTR)pData) > _T(' ') ? TRUE : FALSE, pData);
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
		string::split(app, drv, dir, fnm, NULL);
		_sntprintf(adir, SIZEOF(adir), _T("%s%s"), drv, dir);
		adir[_tcslen(adir)-1] = _T('\0'); // get rid of trailing slash
	}

	SHGetSpecialFolderPath(NULL, prg, CSIDL_PROGRAM_FILES, FALSE);
	GetSystemDirectory (sys, SIZEOF(sys));
	GetWindowsDirectory(win, SIZEOF(win));

	LPCTSTR  tokens[] = { _T("%ProgramFiles%"), _T("%System%"), _T("%Windows%"), _T("%appdrive%"), _T("%appdir%"), _T("%appname%") };
	LPCTSTR  values[] = { prg,                  sys,            win,             drv,              adir,           fnm };
	int      numtok   =   SIZEOF(tokens) - (app ? 0 : 3);
	LPCTSTR* fnds     =   tokenize ? values : tokens;
	LPCTSTR* reps     =   tokenize ? tokens : values;

	for( size_t t = 0; t < SIZEOF(tokens); t++ )
		Tokenize(str, fnds[t], reps[t]);

	return str;
}

// ----------------------------------------------------------------------------
tstring Tokenize(tstring& str, LPCTSTR fnd, LPCTSTR rep)
{
	if( str.size() && fnd && *fnd && rep && *rep )
	{
		size_t  l = tstring::npos;
		size_t  n = _tcslen (fnd);
		while( (l = str.find(fnd)) != tstring::npos )
			str.replace(l, n, rep);
	}

	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int ErrorMsg(HWND hWnd, LPCTSTR app, int errID, bool error, UINT type)
{
	tstring errMsg = LoadText(errID);
	return  ErrorMsg(hWnd, app, errMsg.c_str(), error, type);
}

// ----------------------------------------------------------------------------
int ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR errMsg, bool error, UINT type)
{
	return ErrorMsg(hWnd, app, errMsg, error ? GetLastError() : 0, type);
}

// ----------------------------------------------------------------------------
int ErrorMsg(HWND hWnd, LPCTSTR app, LPCTSTR errMsg, DWORD error, UINT type)
{
	tstring msg;
	tstring ttl = app ? app : gRuntime.appname.c_str();

	if( error )
	{
		LPTSTR  buf;
		msg  =  LoadText(IDS_ERROR1) + (errMsg ? LoadText(IDS_ERROR2) + errMsg + _T("\"") : _T("")) + _T(":\n\n");
		ttl +=  LoadText(IDS_ERRTTL);

		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
					  NULL, error, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&buf, 0, NULL);

		msg +=  buf;

		LocalFree(buf);
	}
	else
		msg  =  errMsg;

	if( type == 0 )
		type =  MB_OK | (error ? MB_ICONERROR : MB_ICONINFORMATION);

//	if( error )
//		return MessageBox(hWnd, msg.c_str(), ttl.c_str(), type);

	tstring chk = LoadText(IDS_NOPROMPTS);
	return msgDlg::Show(hWnd, msg, ttl, type, &chk, &gProps.noPrompts);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring GetDlgCtlText(HWND hDlg, int ctlID)
{
	return GetWindowText(GetDlgItem(hDlg, ctlID));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetDlgCtlMode(HWND hDlg, UINT ctlID, bool enable)
{
	EnableWindow(GetDlgItem(hDlg, ctlID), enable ? TRUE : FALSE);
}

// ----------------------------------------------------------------------------
void SetDlgCtlPath(HWND hDlg, UINT ctlID, ctstring& path)
{
	SetDlgCtlPath(hDlg, ctlID, path.c_str());
}

// ----------------------------------------------------------------------------
void SetDlgCtlPath(HWND hDlg, UINT ctlID, LPCTSTR path)
{
	PathSetDlgItemPath(hDlg, ctlID, path);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GetIniSects(BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings& sects)
{
	tstrings dummy;
	GetIniSectVals(NULL, pIni, nIni, iniPath, sects, dummy);
}

// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, keyvals& kvs)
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
void GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, jpeKeyVal* jkvs, int njkvs)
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
	#ifndef _strspnp
	#define _strspnp(_cpc1, _cpc2) ((*((_cpc1)+strspn(_cpc1,_cpc2))) ? ((_cpc1)+strspn(_cpc1,_cpc2)) : NULL)
	#endif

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
void GetIniSects(BYTE* pIni, int nIni, tstrings& keys)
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
void GetIniSectsVals(BYTE* pIni, int nIni, iniData& data)
{
	if( !pIni || !nIni ) return;

	LPTSTR text = (LPTSTR)(new TCHAR[nIni]);
	memcpy(text, pIni, nIni*sizeof(TCHAR));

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
			{
				data.push_back(datum);
			}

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
tstring GetOpenFile(HWND hWnd, LPCTSTR* typs, LPCTSTR* exts, int numExt, LPCTSTR titleID, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly)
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
		_sntprintf(filter+_tcslen(filter), SIZEOF(filter)-_tcslen(filter), _T("%s%s%s%s%s"),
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
	ofn.lpstrTitle      = titleID;

//	ofn.Flags           = OFN_ENABLEHOOK    | OFN_ENABLESIZING     | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	ofn.Flags           = OFN_ENABLESIZING  | OFN_EXPLORER         | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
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
		::SetWindowText(hWnd, text.c_str());
	}
}

// ----------------------------------------------------------------------------
void UpdateWindowText(HWND hWnd, LPCTSTR newt)
{
	tstring sProp = gRuntime.appname + _T("WndTxt");
	int     index = (int)GetProp(hWnd, sProp.c_str());

	if( index )
		gWndTxts[index-1] = newt;

	tstring text = LoadText(newt);
	::SetWindowText(hWnd, text.c_str());
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsNTBased()
{
	OSVERSIONINFO vi = { sizeof(vi), 0, 0, 0, 0, 0 };
	GetVersionEx(&vi);
	return (vi.dwPlatformId == VER_PLATFORM_WIN32_NT) ||
		   (vi.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS && vi.dwMajorVersion >= 5);
}

// ----------------------------------------------------------------------------
bool Is2KPlus()
{
	OSVERSIONINFO vi = { sizeof(vi), 0, 0, 0, 0, 0 };
	GetVersionEx(&vi);
	return (vi.dwMajorVersion >= 5);
}

// ----------------------------------------------------------------------------
bool IsXPPlus()
{
	OSVERSIONINFO vi = { sizeof(vi), 0, 0, 0, 0, 0 };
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
		size_t  i = tstring::npos;
		while( (i = ret.find(sis[s])) != tstring::npos )
			ret.replace(i, sis[s].size(), sos[s]);
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring LoadText(UINT tid)
{
	tstring  ret;
	tstring  nbr = string::totstr((ulong)tid);
	keyvalIt it  = gStrings.find (nbr);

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
bool CleanDir(LPCTSTR path, LPCTSTR match)
{
	tchar   from[MAX_PATH+1];
	_tcscpy(from, path);
	_tcscat(from, CHILDDIR);
	_tcscat(from, match);
	from[_tcslen(from)+1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_DELETE, from, NULL, 0, 0, 0, 0 };
	return shell::FileOps(fo);
}

// ----------------------------------------------------------------------------
bool CopyDir(LPCTSTR _from, LPCTSTR _to)
{
	tchar   from[MAX_PATH+1], to[MAX_PATH+1];
	_tcscpy(from, _from);
	_tcscat(from, _T("\\*.*"));
	_tcscpy(to,   _to);
	from[_tcslen(from)+1] = _T('\0');
	to  [_tcslen(to)  +1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_COPY, from, to, 0, 0, 0, 0 };
	return shell::FileOps(fo);
}

// ----------------------------------------------------------------------------
bool MoveDir(LPCTSTR _from, LPCTSTR _to)
{
	tchar   from[MAX_PATH+1], to[MAX_PATH+1];
	_tcscpy(from, _from);
	_tcscat(from, _T("\\*.*"));
	_tcscpy(to,   _to);
	from[_tcslen(from)+1] = _T('\0');
	to  [_tcslen(to)  +1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_MOVE, from, to, 0, 0, 0, 0 };
	return shell::FileOps(fo);
}

// ----------------------------------------------------------------------------
int64 SizeDir(LPCTSTR path)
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
bool FindFiles(LPCTSTR dirpath, LPCTSTR filter, tstrings& fndpaths)
{
	WIN32_FIND_DATA wfd;
	tstring         fulpath;
	tstring         dirp  = dirpath;
	tstring         mask  = dirp + CHILDDIR + filter;
	HANDLE          hFind = FindFirstFile(mask.c_str(), &wfd);
	bool            okay  = hFind != INVALID_HANDLE_VALUE;

	while( okay )
	{
		if( wfd.cFileName[0] != _T('.') )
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
bool FindFiles(LPCTSTR dirpath, LPCTSTR exts[], int nexts, bool fndsubs, tstrings& fndpaths)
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
		if( wfd.cFileName[0] != _T('.') )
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
BYTE* ReadFile(ctstring& path, DWORD& size)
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
tstring JobResultsLine(LPCTSTR lines, int nLog, LPCTSTR find, LPCTSTR* start=NULL)
{
	LPCTSTR str;
	tstring line;
	bool    gotIt = false;

	if( find )
	{
		if( str = _tcsstr(lines, find) )
		{
			while( str > lines )
			{
				str--;
				if( *str == _T('\n') )
				{
					str++;
					break;
				}
			}

			lines     =  str;
			if( str   = _tcsstr(lines, _T("\r\n")) )
				gotIt =  true;
		}
	}
	else
	{
		while( nLog-- )
		{
			if( !(str = _tcsstr(lines, _T("\r\n"))) ) break;
			lines = str + 2;
		}

		if( nLog == -1 && (str = _tcsstr(lines, _T("\r\n"))) )
			gotIt =  true;
	}

	if( start ) *start = NULL;

	if( gotIt )
	{
		if( start ) *start = lines;
		int    len = str   - lines;
		tchar* buf = new tchar[len+1];
		if(    len ) _tcsncpy(buf, lines, len);
		buf[len]   = _T('\0');
		line       = buf;
		delete []    buf;
	}

	return line;
}

// ----------------------------------------------------------------------------
void JobResultsLog(run& arun)
{
	DWORD   sLog =   0;
	LPCTSTR pLog =  (LPCTSTR)main::ReadFile(arun.logini, sLog);
	if(    !pLog )   return;
	if(    !sLog ) { delete [] (BYTE*)pLog; return; }

	tstring appline = JobResultsLine(pLog, 3, _T("Executable:"));

	if( appline.size() )
	{
		tstring strb = _T("Executable:   ");
		tstring stre = _T("(JPE launched & injected)");
		size_t  begp = appline.find(strb);
		size_t  endp = appline.find(stre);

		if( begp != tstring::npos && endp != tstring::npos &&
			appline.size()-begp-strb.size()-stre.size() > 0 )
		{
			arun.apppth = appline.substr(begp+strb.size(), appline.size()-begp-strb.size()-stre.size());
			size_t bns  = arun.apppth.find_first_not_of(_T(' '));
			size_t ens  = arun.apppth.find_last_not_of (_T(' '));

			if( bns != tstring::npos && ens != tstring::npos && ens >= bns )
				arun.apppth = arun.apppth.substr(bns, ens-bns+1);
		}
	}

	LPCTSTR idlbegin = NULL;
	tstring idlline  = JobResultsLine(pLog, 0, _T("ms for idle input to occur"), &idlbegin);

	if( idlline.size() )
	{
		arun.idle = _ttol(idlline.c_str());

		if( idlbegin )
		{
			tstring func;
			bool    idle = true;
			int     plus = 5; // skip past "Hooked API" table's header lines

			while( true )
			{
				idlline = JobResultsLine(idlbegin, plus, NULL, &idlbegin);
				plus    = 1;

				if( idlline.size() == 0 ) break;
				if( idlline.find_first_not_of(_T('=')) == tstring::npos ) break;

				if( idle )
				{
					idle = idlline.find_first_not_of(_T('-')) != tstring::npos;
					if( !idle ) continue;
				}

				func = idlline.substr(0, idlline.find(_T(' ')));

				if( idle )
				arun.idlehks.push_back(func);
				arun.usedhks.push_back(func);
			}
		}
	}

	delete [] (BYTE*)pLog;
}

// ----------------------------------------------------------------------------
bool JobResults(ctstring& qwikdir, LPCTSTR appname, job& runs, bool getExtra)
{
	run       arun;
	tstrings  sects;
	DWORD     sIni    = 0;
	tstring   inidir  = gRuntime.dir + CHILDDIR + qwikdir +  JPESHPTH;
	tstring   inipath = inidir       + CHILDDIR + appname + _T("_job.ini");
	BYTE*     pIni    = ReadFile(inipath, sIni);
	jpeKeyVal jkvs[]  =
	{
		jkvDword, _T("Job"),       &arun.job,
		jkvByte,  _T("Stat"),      &arun.stat,
		jkvDword, _T("Load"),      &arun.load,
		jkvDword, _T("Init"),      &arun.init,
		jkvDword, _T("Start"),     &arun.start,
		jkvDword, _T("Stop"),      &arun.stop,
		jkvTStr,  _T("Discovery"), &arun.dscini,
		jkvTStr,  _T("Log"),       &arun.logini
	};

	runs.clear();

	if( pIni )
	{
		if( sIni )
			main::GetIniSects(pIni, sIni, NULL, sects);

		for( tstringIt sIt = sects.begin(); sIt != sects.end(); ++sIt )
		{
			if( sIt->size() > 4 && sIt->substr(0, 4) == _T("PID=") )
			{
				if( arun.pid = _tcstoul(sIt->c_str()+4, NULL, 10) )
				{
					arun.stat   = 0;
					arun.job    = arun.load   = arun.init   =  arun.start = arun.stop = arun.idle = 0;
					arun.apppth = arun.dscini = arun.logini = _T("");
					arun.idlehks.clear();
					arun.usedhks.clear();

					main::GetIniSectVals(sIt->c_str(), pIni, sIni, NULL, jkvs, SIZEOF(jkvs));

//					if( arun.job == 0 )
//						arun.job =  _tcstoul(sIt->c_str()+sIt->find('-')+1, NULL, 10);

					if( arun.dscini.size() )
						arun.dscini = path::RelPathToAbs(inidir, arun.dscini);

					if( arun.logini.size() )
						arun.logini = path::RelPathToAbs(inidir, arun.logini);

					if( getExtra )
						JobResultsLog(arun);

					runs.push_back(arun);
				}
			}
		}

		delete [] pIni;
	}

	return runs.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring QuickDir(bool predir, bool postdir)
{
	tstring       ret = gProps.lastQwk.size() ? tstring(QWIKSDNM)+CHILDDIR+gProps.lastQwk : QUICKDNM;
	if( predir  ) ret = CHILDDIR + ret;
	if( postdir ) ret = ret + CHILDDIR;
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool RunUPX(LPCTSTR exepath, bool pack)
{
	STARTUPINFO         si;
	PROCESS_INFORMATION pi;
	tstring             cmdLine;

	if( pack )
	{
		tstring ext = string::split(exepath, false, false, false, true);
		bool    dll = _tcsicmp(ext.c_str(), _T(".dll")) == 0;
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
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetCursor(bool wait)
{
	::SetCursor(LoadCursor(NULL, wait ? IDC_WAIT : IDC_ARROW));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct special
{
	bool operator <(const special& p) const
	{
		// want reverse ordered sorting
		int c =  _tcsicmp(wfsabsPath.c_str(), p.wfsabsPath.c_str());
		if( c == 0 ) c = number - p.number;
		return c > 0;
	};

	int     number;
	tstring wfsabsPath;
	tstring jperelPath;
};

typedef array<special>                  specials;
typedef array<special>::iterator        specialIt;
typedef array<special>::const_iterator cspecialIt;

class shellFolders : public specials
{
public:
	void sort()
	{
		std::sort(begin(), end());
	};
};

// ----------------------------------------------------------------------------
tstring PathToJPE(ctstring& path, ctstring& jpe)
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

	static shellFolders folders;

	if( !folders.size() )
	{
		special sf;
		tchar   folder[MAX_PATH];

		for( size_t f = 0; f < SIZEOF(relPaths); f++ )
		{
			*folder = _T('\0');

			SHGetSpecialFolderPath(NULL, folder, f, FALSE);

			if( *folder )
			{
				sf.number     = f;
				sf.wfsabsPath = folder;
				sf.jperelPath = relPaths[f];
				folders.push_back(sf);
			}
		}

		folders.sort();

//#ifdef _DEBUG
//		{
//		tstring msg;
//		for( f = 0; f < folders.size(); f++ )
//			msg += folders[f].wfsabsPath + _T("(") + string::totstr(folders[f].number) + _T(")-(") + folders[f].jperelPath + _T(")\n");
//		main::ErrorMsg(NULL, _T("Folders"), msg.c_str());
//		}
//#endif
	}

	size_t  len;
	bool    tok = jpe.size() == 0;
	tstring ret = path, pct  = _T("%");

	for( cspecialIt sIt = folders.begin(); sIt != folders.end(); ++sIt )
	{
		len = sIt->wfsabsPath.size();

		if( _tcsnicmp(path.c_str(), sIt->wfsabsPath.c_str(), len) == 0 )
		{
			if( tok )
				ret = pct + string::totstr(sIt->number) + pct + path.substr(len);
			else
				ret = jpe + sIt->jperelPath                   + path.substr(len);

			break;
		}
	}

	return ret;
}

}; // namespace main

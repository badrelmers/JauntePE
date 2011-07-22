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
#include "dialog.h"
#include "string.h"
//#include "shell.h"
#include "help.h"
#include "path.h"

//#include <commdlg.h>
#include <shlwapi.h>
#include <shlobj.h>
//#include <regstr.h>
//#include <stdio.h>

//#pragma  comment(lib, "advapi32")
#pragma  comment(lib, "comctl32")
#pragma  comment(lib, "comdlg32")
#pragma  comment(lib, "shell32")
#pragma  comment(lib, "shlwapi")
#pragma  comment(lib, "uxtheme")

#pragma  comment(lib, "delayimp")
//#pragma  comment(linker, "/DELAYLOAD:advapi32.dll")
#pragma  comment(linker, "/DELAYLOAD:comctl32.dll")
#pragma  comment(linker, "/DELAYLOAD:comdlg32.dll")
#pragma  comment(linker, "/DELAYLOAD:shell32.dll")
#pragma  comment(linker, "/DELAYLOAD:shlwapi.dll")
#pragma  comment(linker, "/DELAYLOAD:uxtheme.dll")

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

	return 0;
}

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
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool FindSysInstalls(tstrings& dirs)
{
	DWORD  size;
	LPTSTR last;
	HKEY   hKey, hSub;
	tchar  subKey[MAX_PATH], path[MAX_PATH], pth[MAX_PATH], dir[_MAX_DIR];
	int    i = -1;

	if( RegOpenKey(HKEY_LOCAL_MACHINE, REGSTR_PATH_UNINSTALL, &hKey) == ERROR_SUCCESS )
	{
		while( true )
		{
			i++;
			subKey[0] = _T('\0');
			RegEnumKey(hKey, i, subKey, SIZEOF(subKey));
			if( !subKey[0] ) break;

			if( RegOpenKey(hKey, subKey, &hSub) == ERROR_SUCCESS )
			{
				path[0] = _T('\0');
				size    = sizeof(path);

				RegQueryValueEx(hSub, REGSTR_VAL_UNINSTALLER_COMMANDLINE, NULL, NULL, (LPBYTE)path, &size);
				RegCloseKey(hSub);

				if( path[0] )
				{
					// handle malformed paths with spaces in them that aren't quoted -
					// more stupid dev crap that MS accepts and works around rather
					// than kicks out as bad (because, of course, MS has such poorly
					// written specs, if they can be called specs)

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
							dirs.push_back(pth);
						}
					}
				}
			}
		}

		RegCloseKey(hKey);
	}

	return dirs.size() > 0;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring ListView_GetSubItem(HWND hList, LPARAM lParam, int subItem)
{
	LVITEM  lvi = { LVIF_PARAM, 0, 0, 0, 0, NULL, 0, 0, NULL, 0 };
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
}*/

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
		EnumThreadWindows(GetCurrentThreadId(), SetTextModeProc, NULL);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{
/*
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
}*/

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

	for( int t = 0; t < SIZEOF(tokens); t++ )
		Tokenize(str, fnds[t], reps[t]);

	return str;
}

// ----------------------------------------------------------------------------
tstring Tokenize(tstring& str, LPCTSTR fnd, LPCTSTR rep)
{
	if( str.size() && fnd && *fnd && rep && *rep )
	{
		int l = tstring::npos;
		int n = _tcslen (fnd);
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
	tstring msg;
	tstring ttl = app ? app : gRuntime.appname.c_str();

	if( error )
	{
		LPTSTR buf;
		DWORD  err = GetLastError();
		msg        = LoadText(IDS_ERROR1) + (errMsg ? LoadText(IDS_ERROR2) + errMsg + _T("\"") : _T("")) + _T(":\n\n");
		ttl       += LoadText(IDS_ERRTTL);

		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
					  NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&buf, 0, NULL);

		msg +=  buf;

		LocalFree(buf);
	}
	else
		msg  =  errMsg;

	if( type == 0 )
		type =  MB_OK | (error ? MB_ICONERROR : MB_ICONINFORMATION);

	return MessageBox(hWnd, msg.c_str(), ttl.c_str(), type);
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
				int      n, s;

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

				n = lines.size();

				for( int l = 0; l < n; l++ )
				{
					s = lines[l].size();

					if( s                >   2      &&
						lines[l].at(0)   == _T('[') &&
						lines[l].at(s-1) == _T(']') )
					{
						keys.push_back(lines[l].substr(1, s-2));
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
	#define _strspnp(_cpc1, _cpc2) ((*((_cpc1)+strspn(_cpc1,_cpc2))) ? ((_cpc1)+strspn(_cpc1,_cpc2)) : NULL)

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

	b = 0;
	tstring  line;
	tstrings lines;
	int      n, s;

	while( b < nIni )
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

	n = lines.size();

	for( int l = 0; l < n; l++ )
	{
		s = lines[l].size();

		if( s                >   2      &&
			lines[l].at(0)   == _T('[') &&
			lines[l].at(s-1) == _T(']') )
		{
			keys.push_back(lines[l].substr(1, s-2));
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

	int  b;
	for( b = 0; b < nIni; b++ )
	{
		if( text[b] < _T(' ') )
			text[b] = _T('\0');
	}

	b = 0;
//	tstring  line;
//	tstrings lines;
	array<LPTSTR> lines;
	int           n, s;

	while( b < nIni )
	{
//		#ifdef _UNICODE
//		line = CharToWChar(text+b);
//		#else
//		line = text+b;
//		#endif
//		s    = line.size();
		s    = _tcslen(text+b);
		if( s )
		{
//			lines.push_back(line);
			lines.push_back(text+b);
		}
		b   += s + 1;
	}

	n = lines.size();

//	int      e;
	LPTSTR   e;
	sectData datum;
	sectVal  keyval;
	tstring  line;

	for( int l = 0; l < n; l++ )
	{
//		s = lines[l].size();
		s = _tcslen(lines[l]);

		if( s                >   2      &&
//			lines[l].at(0)   == _T('[') &&
			lines[l][0]      == _T('[') &&
//			lines[l].at(s-1) == _T(']') )
			lines[l][s-1]    == _T(']') )
		{
			if( datum.sect.size() )
				data.push_back(datum);

//			datum.sect = lines[l].substr(1, s-2);
//			line       = lines[l];
//			datum.sect = line.substr(1, s-2);
			lines[l][s-1] = _T('\0');
			datum.sect    = lines[l]+1;
			datum.data.clear();
		}
		else
		{
//			e = tstring::npos;
			e = NULL;

			if( (s                            >   2)      &&
//				(lines[l].at(0)               != _T(';')) &&
				(lines[l][0]                  != _T(';')) &&
//				((e = lines[l].find(_T('='))) != tstring::npos) )
				((e = _tcschr(lines[l], _T('='))) != NULL) )
			{
//				keyval.key = lines[l].substr(0,  e);
//				line       = lines[l];
//				keyval.key = line.substr(0, e-lines[l]);
//				keyval.val = lines[l].substr(e + 1);
//				keyval.val = line.substr(e-lines[l]+1);
				*e = _T('\0');
				keyval.key = lines[l];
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
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CleanDir(LPCTSTR path, LPCTSTR match)
{
	tchar   from[MAX_PATH+1];
	_tcscpy(from, path);
	_tcscat(from, CHILDDIR);
	_tcscat(from, match);
	from[_tcslen(from)+1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_DELETE, from, NULL };
	return shell::FileOps(fo);
}*/
/*
// ----------------------------------------------------------------------------
bool CopyDir(LPCTSTR _from, LPCTSTR _to)
{
	tchar   from[MAX_PATH+1], to[MAX_PATH+1];
	_tcscpy(from, _from);
	_tcscat(from, _T("\\*.*"));
	_tcscpy(to,   _to);
	from[_tcslen(from)+1] = _T('\0');
	to  [_tcslen(to)  +1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_COPY, from, to };
	return shell::FileOps(fo);
}*/
/*
// ----------------------------------------------------------------------------
bool MoveDir(LPCTSTR _from, LPCTSTR _to)
{
	tchar   from[MAX_PATH+1], to[MAX_PATH+1];
	_tcscpy(from, _from);
	_tcscat(from, _T("\\*.*"));
	_tcscpy(to,   _to);
	from[_tcslen(from)+1] = _T('\0');
	to  [_tcslen(to)  +1] = _T('\0');
	SHFILEOPSTRUCT fo = { NULL, FO_MOVE, from, to };
	return shell::FileOps(fo);
}*/
/*
// ----------------------------------------------------------------------------
int64 SizeDir(LPCTSTR path)
{
	WIN32_FILE_ATTRIBUTE_DATA wfad;
	tstrings                  files;
	int64                     tsize, fsize;

	tsize.QuadPart = 0;

	if( FindFiles(path, NULL, 0, true, files) )
	{
		for( int f = 0; f < files.size(); f++ )
		{
			wfad.nFileSizeLow = wfad.nFileSizeHigh = 0;
			GetFileAttributesEx(files[f].c_str(), GetFileExInfoStandard, &wfad);

			if( (wfad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY )
			{
//				if( (wfad.dwFileAttributes & FILE_ATTRIBUTE_COMPRESSED) == FILE_ATTRIBUTE_COMPRESSED )
//				{
//					wfad.nFileSizeLow = GetCompressedFileSize(files[f].c_str(), &wfad.nFileSizeHigh);
//				}

				fsize.LowPart   = wfad.nFileSizeLow;
				fsize.HighPart  = wfad.nFileSizeHigh;
				tsize.QuadPart += fsize.QuadPart;
			}
		}
	}

	return tsize;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool FindFiles(LPCTSTR dirpath, LPCTSTR exts[], int nexts, bool fndsubs, tstrings& fndpaths)
{
	WIN32_FIND_DATA wfd;
	tstring         fulpath;
	tchar           ext[_MAX_EXT];
	tstring         mask  = tstring(dirpath) + _T("\\*.*");
	HANDLE          hFind = FindFirstFile(mask.c_str(), &wfd);
	bool            okay  = hFind != INVALID_HANDLE_VALUE;

	while( okay )
	{
		if( wfd.cFileName[0] != _T('.') )
		{
			fulpath = tstring(dirpath) + CHILDDIR + wfd.cFileName;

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
}*/
/*
// ----------------------------------------------------------------------------
BYTE* ReadFile(ctstring& path, DWORD& size)
{
	size = 0;
	if( !path::Exists(path) ) return NULL;

	HANDLE hFile =  CreateFile(path.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	if(    hFile == INVALID_HANDLE_VALUE ) return NULL;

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
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool RunUPX(LPCTSTR exepath, bool pack)
{
	STARTUPINFO         si;
	PROCESS_INFORMATION pi;
	tstring             cmdLine;

//	all icons but 1st w/lzma
//	upx.exe --lzma  --force --compress-resources=1 --compress-icons=2 --best --crp-ms=999999 --strip-relocs=1

//	all icons but 1st w/nrvb
//	upx.exe --nrv2b --force --compress-resources=1 --compress-icons=2 --best --crp-ms=999999 --strip-relocs=1

//  all icons w/lzma
//  upx.exe --lzma  --force --compress-resources=1 --compress-icons=3 --best --crp-ms=999999 --strip-relocs=1

//	unpack
//	upx.exe -d

	if( pack )
	{
		tstring ext = string::split(exepath, false, false, false, true);
		bool    dll = stricmp(ext.c_str(), _T(".dll")) == 0;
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
}*/

}; // namespace main

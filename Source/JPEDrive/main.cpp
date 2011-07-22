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
#pragma  comment(lib,    "comctl32")
#pragma  comment(lib,    "comdlg32")
#pragma  comment(lib,    "shell32")
#pragma  comment(lib,    "shlwapi")
#pragma  comment(lib,    "uxtheme")
#pragma  comment(lib,    "delayimp")
#pragma  comment(linker, "/DELAYLOAD:comctl32.dll")
#pragma  comment(linker, "/DELAYLOAD:comdlg32.dll")
#pragma  comment(linker, "/DELAYLOAD:shell32.dll")
#pragma  comment(linker, "/DELAYLOAD:shlwapi.dll")
#pragma  comment(linker, "/DELAYLOAD:uxtheme.dll")

#include "main.h"
#include "crypt.h"
#include "mainDlg.h"
#include "contentDlg.h"
#include "resource.h"
#include "dialog.h"
#include "string.h"
#include "help.h"
#include "path.h"

#include <shlwapi.h>
#include <shlobj.h>

// ----------------------------------------------------------------------------
typedef std::list<wstring>                  wstrlst;
typedef std::list<wstring>::iterator        wstrlstIt;
typedef std::list<wstring>::const_iterator cwstrlstIt;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadProps(props& _props, bool all);
void StorProps(props& _props);
void SetTextModeText(ctstring& textMode, bool apply);

int  CALLBACK SHBrowseForFolderCB(HWND hWnd, UINT uMsg, LPARAM lParam, LPARAM lpData);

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
						DispatchMessage(&msg);
					}
				}

				if( IsWindow(hOwn) )
					PostMessage(hOwn, WM_APP, FALSE, (LPARAM)hDlg);
			}
		}
		else
			DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_MAIN), NULL, MainDlgProc, NULL);

//		StorProps(gProps);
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
			jkvTStr, _T("TextMode"), &loaded.textMode,
			jkvTStr, _T("HTMLPath"), &loaded.htmPath
		};

		LPCTSTR profile = gRuntime.profile.c_str();

		main::GetIniSectVals(_T("GeneralSettings"), NULL, 0, profile, jkvgs, SIZEOF(jkvgs));

		main::Detokenize(loaded.htmPath, profile);

		loaded.htmPath = path::RelPathToAbs(gRuntime.dir, loaded.htmPath);

		SetTextModeText(loaded.textMode, false);

		_props = loaded;
	}
}

// ----------------------------------------------------------------------------
void StorProps(props& _props)
{
/*	props     loaded;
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
	}*/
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
bool MakeFake(HWND hDlg, cwstring& pfake, fakeDirEx& fdir, cwstring& pdir, cwstring& wild)
{
	WCHAR        folder[MAX_PATH];
	BROWSEINFOW  bi   = { NULL, NULL, folder, L"Select the directory to copy the contents of into the fake drive:", BIF_RETURNONLYFSDIRS, SHBrowseForFolderCB, (LPARAM)pfake.c_str(), 0 };
	LPITEMIDLIST pIDL = SHBrowseForFolderW(&bi);

	if( !pIDL ) return false;

	SHGetPathFromIDListW(pIDL, folder);

	LPMALLOC     pMalloc;
	SHGetMalloc(&pMalloc);

	pMalloc->Free(pIDL);
	pMalloc->Release();

	if( !fdir.InitFromDir(folder, wild) ) return false;
	if( !fdir.Entries().size() )          return false;

	ShowFake(hDlg, L"Real Directory Entries", fdir);

	if( !fdir.MakeFake(pfake, folder) ) return false;

	return ChekFake(hDlg, pfake, fdir, pdir, wild);
}

// ----------------------------------------------------------------------------
bool ChekDir(HWND hDlg, fakeDirEx& fdir, cwstring& pdir, cwstring& wild, cwstring& sub)
{
	if( !fdir.InitFromDir(pdir, wild, sub) ) return false;
	if( !fdir.Entries().size() )             return false;

	ShowFake(hDlg, L"Fake Directory Entries", fdir);
	return true;
}

// ----------------------------------------------------------------------------
bool ChekFake(HWND hDlg, cwstring& pfake, fakeDirEx& fdir, cwstring& pdir, cwstring& wild)
{
	if( !fdir.InitFromFake(pfake, pdir, wild) ) return false;
	if( !fdir.Entries().size() )                return false;

	ShowFake(hDlg, L"Fake Directory Entries",  fdir);
	return true;
}

// ----------------------------------------------------------------------------
void ShowFake(HWND hDlg, cwstring& title, fakeDirEx& fdir)
{
	DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_CONTENTS), hDlg, ContentDlgProc, (LPARAM)&fdir);
}

// ----------------------------------------------------------------------------
int CALLBACK SHBrowseForFolderCB(HWND hWnd, UINT uMsg, LPARAM lParam, LPARAM lpData)
{
	if( uMsg == BFFM_INITIALIZED && lpData )
	{
		WCHAR folder[MAX_PATH], dir[MAX_PATH];
		_wsplitpath((LPCWSTR)lpData, folder, dir, NULL, NULL);
		wcscat     (folder, dir);
		SendMessage(hWnd, BFFM_SETSELECTIONW, TRUE, (LPARAM)folder);
	}

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool fakeDirEx::InitFromDir(cwstring& dir, cwstring& wild, cwstring& sub)
{
	WIN32_FIND_DATAW wfd;
	ZeroMemory(&wfd, sizeof(wfd));

	wstrlst subs;
	wstring path, subp;
	bool    first = sub.size() ==  0;
	wstring mask  = dir + sub + L"\\" + wild;
	HANDLE  hFind = ::FindFirstFileW(mask.c_str(), &wfd);
	bool    okay  = hFind != INVALID_HANDLE_VALUE;

	if( first )
	{
		ZeroMemory(&_root, sizeof(_root));
		_entries.clear();
		_dir = dir;
	}
	else
		subp = sub.substr(1);

	while( okay )
	{
		if( _wcsicmp(wfd.cFileName, L".")  == 0 ) // this directory's entry
		{
			if( first )
				_root = wfd;
		}
		else
		if( _wcsicmp(wfd.cFileName, L"..") != 0 ) // skip parent directory's entry
		{
			if( !first )
			{
				path = subp + L"\\" + wfd.cFileName;
				wcscpy(wfd.cFileName, path.c_str());
			}

			_entries.push_back(wfd);

			if( (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
				subs.push_back(wfd.cFileName);
		}

		ZeroMemory(&wfd, sizeof(wfd));
		okay = ::FindNextFileW(hFind, &wfd) == TRUE;
	}

	::FindClose(hFind);

	for( wstrlstIt sIt = subs.begin(); sIt != subs.end(); ++sIt )
	{
		path = L"\\" + *sIt;
		InitFromDir(dir, wild, path);
	}

	return true;
}

// ----------------------------------------------------------------------------
bool fakeDirEx::InitFromFake(cwstring& pfake, cwstring& dir, cwstring& wild, cwstring& sub)
{
	if( sub.size() == 0 && !fakeDir::Init(pfake, dir, false) ) return false;

	WIN32_FIND_DATAW wfd;
	ZeroMemory(&wfd, sizeof(wfd));

	wstrlst subs;
	wstring path, subp;
	bool    first = sub.size() ==  0;
	wstring mask  = dir + sub + L"\\" + wild;
	HANDLE  hFind = FindFirst(mask.c_str(), &wfd);
	bool    okay  = hFind != INVALID_HANDLE_VALUE;

	if( first )
	{
		ZeroMemory(&_root, sizeof(_root));
		_entries.clear();
		_dir = dir;
	}
	else
		subp = sub.substr(1);

	while( okay )
	{
		if( _wcsicmp(wfd.cFileName, L".")  == 0 ) // this directory's entry
		{
			if( first )
				_root = wfd;
		}
		else
		if( _wcsicmp(wfd.cFileName, L"..") != 0 ) // skip parent directory's entry
		{
			if( !first )
			{
				path = subp + L"\\" + wfd.cFileName;
				wcscpy(wfd.cFileName, path.c_str());
			}

			_entries.push_back(wfd);

			if( (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
				subs.push_back(wfd.cFileName);
		}

		ZeroMemory(&wfd, sizeof(wfd));
		okay = FindNext(hFind, &wfd) == TRUE;
	}

	FindClose(hFind);

	for( wstrlstIt sIt = subs.begin(); sIt != subs.end(); ++sIt )
	{
		path = L"\\" + *sIt;
		InitFromFake(pfake, dir, wild, path);
	}

	return true;
}

// ----------------------------------------------------------------------------
DWORD GetFilePointer(HANDLE hFile, LONG* posHigh)
{
	return SetFilePointer(hFile, 0, posHigh, FILE_CURRENT);
}

// ----------------------------------------------------------------------------
bool fakeDirEx::MakeFake(cwstring& pfake, cwstring& pdir) const
{
	if( _virt )
	return MakeVirt(pfake, pdir);

	return MakeFDir(pfake, pdir);
}

// ----------------------------------------------------------------------------
bool fakeDirEx::MakeFDir(cwstring& pfake, cwstring& pdir) const
{
	WCHAR  froms[MAX_PATH];
	wcscpy(froms, pfake.c_str());

	froms[pfake.size()]   = L'\0';
	froms[pfake.size()+1] = L'\0';

	SHFILEOPSTRUCTW   fo  = { NULL, FO_DELETE, froms, NULL, FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT };
	SHFileOperationW(&fo);

	CreateDirectoryW(pfake.c_str(), NULL);

#ifdef _UNICODE
	if( !path::Exists(pfake) ) return false;
#else
	if( !path::Exists(string::WCharToChar(pfake)) ) return false;
#endif

	DWORD       size;
	wstring     oldp, newp;
	HANDLE      hFile =  NULL;
	HANDLE      hMap  =  NULL;
	LPVOID      pMap  =  NULL;
	cdirEntryIt ebIt  = _entries.begin(), eeIt = _entries.end(), eIt;
	bool        ret   =  true;

	for( eIt = ebIt; eIt != eeIt; ++eIt )
	{
		newp = pfake + L"\\" + eIt->cFileName;

		if( (eIt->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
		{
			CreateDirectoryW(newp.c_str(), NULL);
		}
		else
		{
			oldp = pdir + L"\\" + eIt->cFileName;
			CopyFileW(oldp.c_str(), newp.c_str(), FALSE);

#ifdef _UNICODE
			if( _cryp && _pwrdlen && path::Exists(newp) )
#else
			if( _cryp && _pwrdlen && path::Exists(string::WCharToChar(newp)) )
#endif
			{
				hFile = CreateFileW(newp.c_str(), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
				size  = GetFileSize(hFile, NULL);
				hMap  = CreateFileMapping(hFile, NULL, PAGE_READWRITE, 0, 0, NULL);
				pMap  = MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

				if( pMap ) CryptBuf(pMap, size, 0, _pwrd, _pwrdlen, _cryp, true);

				if( pMap )                                   UnmapViewOfFile(pMap);
				if( hMap )                                   CloseHandle(hMap);
				if( hFile && hFile != INVALID_HANDLE_VALUE ) CloseHandle(hFile);
			}
		}

#ifdef _UNICODE
		if( !path::Exists(newp) )
#else
		if( !path::Exists(string::WCharToChar(newp)) )
#endif
		{
			ret = false;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool fakeDirEx::MakeVirt(cwstring& pfake, cwstring& pdir) const
{
	HANDLE hFake =  CreateFileW(pfake.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if(    hFake == INVALID_HANDLE_VALUE ) return false;

	dirhead    _head;
	direntry   _entry;
	wstring     path;
	DWORD       size, writ, coff, doff;
	HANDLE      hFile =  NULL;
	HANDLE      hMap  =  NULL;
	LPVOID      pMap  =  NULL;
	cdirEntryIt ebIt  = _entries.begin(), eeIt = _entries.end(), eIt;

	ZeroMemory(&_head, sizeof(_head));
	CopyMemory(&_head.magic, "JPEFAKE", 8);
	_head.version = 1;

	WriteFile(hFake, &_head, sizeof(_head), &writ, NULL);

	ZeroMemory(&_entry, sizeof(_entry));
	CopyMemory(&_entry.dataEntry, &_root, sizeof(WFDUC));

	_entry.dataEntry.cFileName[0]     = L'\0';
	_head.frstChild = _head.lastChild = GetFilePointer(hFake, NULL);

	WriteFile(hFake, &_entry, sizeof(_entry), &writ, NULL);

	for( eIt = ebIt; eIt != eeIt; ++eIt )
	{
		ZeroMemory(&_entry, sizeof(_entry));
		CopyMemory(&_entry.dataEntry, &*eIt, sizeof(WFDUC));

		_entry.prevEntry = _head.lastChild;
		_head.lastChild  =  GetFilePointer(hFake, NULL);

		WriteFile(hFake, &_entry, sizeof(_entry), &writ, NULL);

		if( _entry.prevEntry )
		{
			coff = GetFilePointer(hFake,  NULL);

			SetFilePointer(hFake, _entry.prevEntry+offsetof(direntry, nextEntry), NULL, FILE_BEGIN);
			WriteFile(hFake, &_head.lastChild, sizeof(_entry.nextEntry), &writ, NULL);

			SetFilePointer(hFake,  coff, NULL, FILE_BEGIN);
		}

		if( pMap )  { UnmapViewOfFile(pMap); pMap  = NULL; }
		if( hMap )  { CloseHandle(hMap);     hMap  = NULL; }
		if( hFile ) { CloseHandle(hFile);    hFile = NULL; }

		if( (eIt->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
			continue;

		path  = pdir + L"\\" + eIt->cFileName;
		hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

		if( ! hFile )  continue;
		if(   hFile == INVALID_HANDLE_VALUE ) continue;
		if( !(size  =  GetFileSize(hFile, NULL)) ) continue;
		if( !(hMap  =  CreateFileMapping(hFile, NULL, PAGE_READONLY, 0, 0, NULL)) ) continue;
		if( !(pMap  =  MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0)) ) continue;

		if( _cryp && _pwrdlen )
		{
			writ          =  0;
			BYTE*     buf =  new   BYTE  [size];
			memcpy   (buf,   pMap, size);
			CryptBuf (buf,   size, 0,    _pwrd, _pwrdlen, _cryp, true);
			WriteFile(hFake, buf,  size, &writ,  NULL);
			delete [] buf;
		}
		else
		{
			writ = 0;
			WriteFile(hFake, pMap, size, &writ,  NULL);
		}

		if( writ )
		{
			doff = _head.lastChild+sizeof(direntry);
			coff = GetFilePointer(hFake, NULL);

			SetFilePointer(hFake, _head.lastChild+offsetof(direntry, frstData), NULL, FILE_BEGIN);
			WriteFile(hFile, &doff, sizeof(doff), &writ, NULL);

			SetFilePointer(hFake, _head.lastChild+offsetof(direntry, lastData), NULL, FILE_BEGIN);
			WriteFile(hFile, &doff, sizeof(doff), &writ, NULL);

			SetFilePointer(hFake, coff, NULL, FILE_BEGIN);
		}
	}

	if( pMap ) UnmapViewOfFile(pMap);
	if( hMap ) CloseHandle(hMap);

	if( _entries.size() )
	{
		_head.fileSize = GetFileSize  (hFake, NULL);

		if( hMap = CreateFileMapping  (hFake, NULL, PAGE_READONLY, 0, 0, NULL) )
		{
			if( pMap   = MapViewOfFile(hMap,  FILE_MAP_READ, 0, 0, 0) )
			{
				md5::CalcMD5((BYTE*)pMap+sizeof(dirhead), _head.fileSize-sizeof(dirhead), _head.checksum);
				UnmapViewOfFile(pMap);
			}

			CloseHandle(hMap);
		}

		SetFilePointer(hFake, 0, NULL, FILE_BEGIN);
		WriteFile(hFake, &_head, sizeof(_head), &writ, NULL);
	}

	CloseHandle(hFake);

	return true;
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

}; // namespace main

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace pwd
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK PwdProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
astring GetDlgItemStr(HWND hDlg, int  item);

struct PwdProcParms
{
	astring* pwd;
	astring  vol;
	astring  drv;
};

// ----------------------------------------------------------------------------
bool GetPassword(astring* pwd, castring& vol, char drv)
{
	PwdProcParms parms;
	parms.pwd =  pwd;
	parms.vol =  vol;
	parms.drv =  drv;

	return DialogBoxParamA(GetModuleHandle(NULL), MAKEINTRESOURCEA(IDD_PASSWORD), NULL, PwdProc, (LPARAM)&parms) == IDOK;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK PwdProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool     pwdHide   = false;
	static astring* gPassword = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( lParam )
			{
				PwdProcParms* parms = (PwdProcParms*)lParam;
				gPassword =   parms->pwd;

				char    lbl[1024] = "", fmt[1024] = "&Pass phrase for drive %s (%s):";
				GetDlgItemTextA(hDlg, IDC_LABEL, fmt, SIZEOF(fmt));
				sprintf(lbl, fmt, parms->drv.c_str(), parms->vol.c_str());
				SetDlgItemTextA(hDlg, IDC_LABEL, lbl);
			}

			WPARAM pchar = pwdHide ? '*' : 0;
			CheckDlgButton(hDlg, IDC_HIDE, pwdHide ? BST_CHECKED : BST_UNCHECKED);
			SendDlgItemMessage (hDlg, IDC_PASSWORD, EM_SETPASSWORDCHAR, pchar, 0);

			if( gPassword )
				SetDlgItemTextA(hDlg, IDC_PASSWORD, gPassword->c_str());

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDC_HIDE:
				{
					switch( HIWORD(wParam) )
					{
					case BN_CLICKED:
						{
							pwdHide       = IsDlgButtonChecked(hDlg, IDC_HIDE) == BST_CHECKED;
							WPARAM  pchar = pwdHide ? '*' : 0;
							SendDlgItemMessage(hDlg, IDC_PASSWORD, EM_SETPASSWORDCHAR, pchar, 0);
							astring pwd   = GetDlgItemStr(hDlg, IDC_PASSWORD);
							SetDlgItemTextA(hDlg, IDC_PASSWORD, pwd.c_str());
						}
						break;
					}
				}
				break;

			case IDOK:
				{
					astring pwd = GetDlgItemStr(hDlg, IDC_PASSWORD);

					if( pwd.size() && gPassword )
						*gPassword = pwd;
					else
						wParam     = IDCANCEL;
				}
				// fall through to close down the dialog box

			case IDCANCEL:
				{
					EndDialog(hDlg, LOWORD(wParam));
				}
				break;
			}
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
astring GetDlgItemStr(HWND hDlg, int item)
{
	astring text;
	int     len = GetWindowTextLengthA(GetDlgItem(hDlg, item));

	if( len )
	{
		char* txt = new char[(++len)+1];
		GetDlgItemTextA(hDlg, item, txt, len);
		text      = txt;
		delete []   txt;
	}

	return text;
}

}; // namespace pwd

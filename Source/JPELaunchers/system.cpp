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
#pragma  comment(lib, "comdlg32")
#pragma  comment(lib, "shlwapi")

#include "frameWork.h"
#include <shlobj.h> // required for the newly required InitCommonControls call
#include <shlwapi.h>
#include "sstring.h"
#include "system.h"

// missing from some versions of mingw32
#ifndef _MSC_VER
#if    (_WIN32_WINNT >= 0x0500)

#ifndef OFN_DONTADDTORECENT
#define OFN_DONTADDTORECENT             0x02000000
#endif

#ifndef CDSIZEOF_STRUCT
#define CDSIZEOF_STRUCT(structname, member) (((int)((LPBYTE)(&((structname*)0)->member)-((LPBYTE)((structname*)0))))+sizeof(((structname*)0)->member))
#endif

#ifndef OPENFILENAME_SIZE_VERSION_400
#define OPENFILENAME_SIZE_VERSION_400A  CDSIZEOF_STRUCT(OPENFILENAMEA, lpTemplateName)
#define OPENFILENAME_SIZE_VERSION_400W  CDSIZEOF_STRUCT(OPENFILENAMEW, lpTemplateName)

#ifdef  UNICODE
#define OPENFILENAME_SIZE_VERSION_400   OPENFILENAME_SIZE_VERSION_400W
#else
#define OPENFILENAME_SIZE_VERSION_400   OPENFILENAME_SIZE_VERSION_400A
#endif
#endif

#endif // (_WIN32_WINNT >= 0x0500)
#endif // _MSC_VER

#ifndef MINBUILD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void system::ExeVerInfo(ctstring& path, tstring& version, tstrings& information)
{
	LPCTSTR sfi;
	UINT    sfilen, ffilen;
	DWORD   stupidMS;
	LPCTSTR typ[] = { _T("CompanyName"),    _T("FileDescription"),  _T("FileVersion"),  _T("InternalName"),
					  _T("LegalCopyright"), _T("OriginalFilename"), _T("ProductName"),  _T("ProductVersion"),
					  _T("Comments"),       _T("LegalTrademarks"),  _T("PrivateBuild"), _T("SpecialBuild") };
	DWORD  size  = GetFileVersionInfoSize((LPTSTR)path.c_str(), &stupidMS);
	BYTE*  info  = size ? new BYTE[size] : NULL;

	VS_FIXEDFILEINFO* ffi;

	if( size )
	{
		GetFileVersionInfo((LPTSTR)path.c_str(), 0, size, info);
		VerQueryValue(info, (LPTSTR)_T("\\"), (VOID**)&ffi, &ffilen);

		if( ffilen )
		{
			__int64 v64 = ((__int64)ffi->dwFileVersionMS << 32) + ffi->dwFileVersionLS;

			tstring ver = sstring::Number((int)(v64 >> 48 & 0x0000ffff)) + _T(".") +
						  sstring::Number((int)(v64 >> 32 & 0x0000ffff)) + _T(".") +
						  sstring::Number((int)(v64 >> 16 & 0x0000ffff)) + _T(".") +
						  sstring::Number((int)(v64 >>  0 & 0x0000ffff));

			version = ver;
		}

		for( size_t i = 0; i < SIZEOF(typ); i++ )
		{
			// need to build lang-codepage hex string from current user settings
			// if info is not found with them then try language neutral (000004b0)
			// if still not found then try usenglish (040904b0)
			// 04b0 == 1200 == Unicode

			tstring lcp[] = { _T("000004b0"), _T("040904b0") };
			bool    fnd   =    false;

			for( size_t icp = 0; icp < SIZEOF(lcp); icp++ )
			{
				tstring vis = _T("\\StringFileInfo\\") + lcp[icp] + _T("\\") + typ[i];

				VerQueryValue(info, (LPTSTR)vis.c_str(), (VOID**)&sfi, &sfilen);
				if( sfilen && *sfi ) information.push_back(sfi);
				if( sfilen && *sfi ) fnd = true;
				if( sfilen && *sfi ) break;
			}

			if( !fnd ) information.push_back(_T(""));
		}

		delete [] info;
	}
	else
	{
		for( size_t i = 0; i < SIZEOF(typ); i++ )
			information.push_back(_T(""));
	}
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool system::GetBinaryType(LPCTSTR path, DWORD& type)
{
	bool ret = true;
	type     = SCS_32BIT_BINARY;

	if( IsOSNTBased() )
	{
//		ret = ::GetBinaryType(path, &type) == TRUE;
		typedef BOOL (__stdcall *tdGetBinaryType)(LPCTSTR path, LPDWORD type);
		tdGetBinaryType pGetBinaryType =
			(tdGetBinaryType)GetProcAddress(GetModuleHandle(_T("kernel32.dll")), "GetBinaryType" GPASUFFIX);
		if( pGetBinaryType )
			ret = pGetBinaryType(path, &type) == TRUE;
	}

	return ret;
}

#ifndef MINBUILD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT_PTR CALLBACK system::GetFNHookProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_NOTIFY:
		{
			NMHDR* pNMH = (NMHDR*)lParam;

			switch( pNMH->code )
			{
			case CDN_INITDONE:
				{
					HWND hPar = GetParent(hDlg);
//					SetDlgLangText(hPar, _T("IDD_FILEDIALOGS"), true);
//					if( Locale::IsRTL() )
//						SetWindowLong(hPar, GWL_EXSTYLE, GetWindowLong(hPar, GWL_EXSTYLE) | WS_EX_LAYOUTRTL | WS_EX_RTLREADING);
//						InvalidateRect(hPar, NULL, TRUE);
				}
				break;
			}
		}
		break;
	}

	return 0;
}

// ----------------------------------------------------------------------------
tstring system::GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR titleID, bool multiple, tstring& initialDir, tstring& fileNameStr, bool* readOnly)
{
	OPENFILENAME ofn;
	#define      FSIZE          MAX_PATH*16
	TCHAR*       file         = new TCHAR[FSIZE];
	TCHAR*       fileName     = new TCHAR[FSIZE];
	LPCTSTR      filterToken  = _T("@");
	TCHAR        filter[1024] = _T("");
	tstring      path         = _T("");

	*file       = _T('\0');
	*fileName   = _T('\0');
	fileNameStr = _T("");

	for( int e = 0; e < numExt; e++ )
	{
		wsprintf(filter+lstrlen(filter), _T("%s (*.%s)%s*.%s%s%s"),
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

#ifdef _WIN2K
	ofn.lStructSize     = OSVersion() >= osWin2K ? sizeof(ofn) : OPENFILENAME_SIZE_VERSION_400;
#else
	ofn.lStructSize     = sizeof(ofn);
#endif

	ofn.hwndOwner       = hWnd;
	ofn.lpstrFilter     = filter;
	ofn.lpstrFile       = file;
	ofn.nMaxFile        = FSIZE;
	ofn.lpstrFileTitle  = fileName;
	ofn.nMaxFileTitle   = FSIZE;
	ofn.lpstrInitialDir = initialDir.size() ? initialDir.c_str()   : NULL;
	ofn.lpstrTitle      = titleID;

	ofn.Flags           = OFN_ENABLEHOOK    | OFN_ENABLESIZING     | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_NODEREFERENCELINKS | OFN_PATHMUSTEXIST;
	ofn.Flags          |= multiple          ? OFN_ALLOWMULTISELECT : 0;
#ifdef _WIN2K
	ofn.Flags          |= OFN_DONTADDTORECENT;
#endif

	ofn.lpfnHook        = GetFNHookProc;

	if( !readOnly ) ofn.Flags |= OFN_HIDEREADONLY;

	if( GetOpenFileName(&ofn) )
	{
		TCHAR curDir[MAX_PATH];
		GetCurrentDirectory(SIZEOF(curDir), curDir);

		if( multiple )
		{
			path     = _T("");
			TCHAR* p =  file + lstrlen(file) + 1;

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
					p    += lstrlen(p) + 1;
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
#endif

#ifndef MINBUILD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND system::GetPopup(HWND hParent)
{
	HWND   hPopup =  hParent;
	EnumThreadWindows(GetCurrentThreadId(), GetPopupProc, (LPARAM)&hPopup);
	return hPopup == hParent ? NULL : hPopup;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK system::GetPopupProc(HWND hWnd, LPARAM lParam)
{
	HWND* phWnd = (HWND*)lParam;	// parent window we want to find a popup for

	if( GetWindow(hWnd, GW_OWNER) == *phWnd )
	{
		DWORD style = GetWindowLong(hWnd, GWL_STYLE);

		if( (style & WS_CHILD) != WS_CHILD )
		{
			*phWnd = hWnd;
			return FALSE;			// found a popup owned by the parent window
		}
	}

	return TRUE;
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int system::MsgBox(bool error, ctstring& msg, LPCTSTR ttl, UINT type, HWND hWnd)
{
	typedef void (__stdcall *tdInitCommonControls)();
	typedef BOOL (__stdcall *tdIsWindow)(HWND hWnd);
	typedef int  (__stdcall *tdMessageBoxA)(HWND hWnd, LPCSTR  text, LPCSTR  caption, UINT uType);
	typedef int  (__stdcall *tdMessageBoxW)(HWND hWnd, LPCWSTR text, LPCWSTR caption, UINT uType);

	int                  ret                 = 0;
//	TCHAR                title[MAX_PATH]     = _T("Message");
	TCHAR                title[MAX_PATH]     = _T("JauntePE");
	HMODULE              hComctl             = LoadLibrary(_T("comctl32.dll"));
	HMODULE              hUser               = LoadLibrary(_T("user32.dll"));
	tdInitCommonControls pInitCommonControls = hComctl ? (tdInitCommonControls)GetProcAddress(hComctl, "InitCommonControls") : NULL;
	tdIsWindow           pIsWindow           = hUser   ? (tdIsWindow)          GetProcAddress(hUser,   "IsWindow")           : NULL;
	#ifdef _UNICODE
	tdMessageBoxW        pMessageBox         = hUser   ? (tdMessageBoxW)       GetProcAddress(hUser,   "MessageBoxW")        : NULL;
	#else
	tdMessageBoxA        pMessageBox         = hUser   ? (tdMessageBoxA)       GetProcAddress(hUser,   "MessageBoxA")        : NULL;
	#endif

	if( pInitCommonControls && pIsWindow && pMessageBox )
	{
		if( !pIsWindow(hWnd) ) type |= MB_TOPMOST;

		if( !ttl )
		{
//			TCHAR path[MAX_PATH];
			TCHAR path[MAX_PATH], file[MAX_PATH];
			GetModuleFileName(NULL, path, SIZEOF(path));
//			_tsplitpath(path, NULL, NULL, title, NULL);
			_tsplitpath(path, NULL, NULL, file, NULL);
			if( _tcsicmp(file, title) != 0 &&
				(lstrlen(file) <  3)  ||
				(lstrlen(file) >= 3   && _tcsnicmp(file, _T("JPE"), 3) != 0) )
			{
				lstrcat(title, _T("::"));
				lstrcat(title, file);
			}
		}

		pInitCommonControls(); // required now for XP

		ret = pMessageBox(hWnd, msg.c_str(), ttl ? ttl : title, type | (error ? MB_ICONERROR : MB_ICONINFORMATION) | MB_SETFOREGROUND);
	}

	if( hComctl ) FreeLibrary(hComctl);
	if( hUser )   FreeLibrary(hUser);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tOSVersion system::version = osNotInitd;

// ----------------------------------------------------------------------------
tOSVersion system::OSVersion()
{
	if( version != osNotInitd ) return version;

	bool            extd;
	OSVERSIONINFOEX osvi;

	if( !OSVersion(osvi, extd) ) return version = osUnknown;

	switch( osvi.dwPlatformId )
	{
	case VER_PLATFORM_WIN32_NT:

		if( osvi.dwMajorVersion <= 4 )                             return version = osWinNT;
		if( osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 0 ) return version = osWin2K;
		if( osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 1 ) return version = osWinXP;
		if( osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 2 ) return version = osWinS2K3;
		if( osvi.dwMajorVersion == 5 && osvi.dwMinorVersion >  2 ) return version = osWinFuture;
		if( osvi.dwMajorVersion == 6 && osvi.dwMinorVersion == 0 ) return version = osWinVista;
		if( osvi.dwMajorVersion == 6 && osvi.dwMinorVersion == 1 ) return version = osWinSeven;
		if( osvi.dwMajorVersion == 6 && osvi.dwMinorVersion >  1 ) return version = osWinFuture;
		if( osvi.dwMajorVersion >  6 )                             return version = osWinFuture;
		break;

	case VER_PLATFORM_WIN32_WINDOWS:

		if( osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 0  ) return version = osWin95;
		if( osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 10 ) return version = osWin98;
		if( osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 90 ) return version = osWinME;
		break;
   }

   return version = osUnknown;
}

// ----------------------------------------------------------------------------
bool system::OSVersion(OSVERSIONINFOEX& osvi, bool& extended)
{
	bool ret = true;
	extended = true;

	ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

	if( !GetVersionEx((OSVERSIONINFO*)&osvi) )
	{
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
		if( GetVersionEx((OSVERSIONINFO*)&osvi) ) extended = false;
		else                                      ret      = false;
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool system::IsOSNTBased()
{
	tOSVersion v  = OSVersion();
	return     v != osWin95 && v != osWin98 && v != osWinME;
}

// ----------------------------------------------------------------------------
bool system::IsOS2KPlus()
{
	return OSVersion() >= osWin2K;
}

// ----------------------------------------------------------------------------
bool system::IsOSXPPlus()
{
	return OSVersion() >= osWinXP;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifndef MINBUILD
// ----------------------------------------------------------------------------
tstring system::PathAbsToRel(ctstring& fromPath, bool fromIsDir, ctstring& toPath, bool toIsDir)
{
	TCHAR relpath[MAX_PATH];

	if( !PathRelativePathTo(relpath, fromPath.c_str(), fromIsDir ? FILE_ATTRIBUTE_DIRECTORY : 0,
									 toPath.c_str(),   toIsDir   ? FILE_ATTRIBUTE_DIRECTORY : 0) )
	{
		relpath[0] = _T('\0');
	}

	return relpath;
}
#endif

// ----------------------------------------------------------------------------
tstring system::PathDetokenize(ctstring& path)
{
	TCHAR* file;
	TCHAR  curdir[MAX_PATH], tmppath[MAX_PATH], outpath[MAX_PATH];
	int    offset  = 0;

	GetCurrentDirectory(SIZEOF(curdir), curdir);

	static LPCTSTR w1path = _T("%Windows%\\");
	static LPCTSTR w2path = _T("%System%\\");

	ExpandEnvironmentStrings(path.c_str(), outpath, SIZEOF(outpath));

	if( _tcsnicmp(outpath, w2path, lstrlen(w2path)) == 0 )
	{
		GetSystemDirectory (tmppath, SIZEOF(tmppath));
		SetCurrentDirectory(tmppath);
		offset = lstrlen(w2path);
	}
	else
	if( _tcsnicmp(outpath, w1path, lstrlen(w1path)) == 0 )
	{
		GetWindowsDirectory(tmppath, SIZEOF(tmppath));
		SetCurrentDirectory(tmppath);
		offset = lstrlen(w1path);
	}

//	NOTE: the following sets an invalid path when using Unicode strings (Ansi is fine)
//	GetFullPathName(outpath+offset, SIZEOF(outpath), outpath, &file);

	GetFullPathName(outpath+offset, SIZEOF(tmppath), tmppath, &file);

	SetCurrentDirectory(curdir);

//	return outpath;
	return tmppath;
}

// ----------------------------------------------------------------------------
tstring system::PathDir(ctstring& path, tstring* pfnm, tstring* pext)
{
	TCHAR drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];
	_tsplitpath(path.c_str(), drv, dir, fnm, ext);
	if( lstrlen(dir) > 1 ) dir[lstrlen(dir)-1] = _T('\0');
	if( pfnm ) *pfnm = fnm;
	if( pext ) *pext = ext;
	return tstring(drv) + dir;
}

// ----------------------------------------------------------------------------
bool system::PathExists(ctstring& path)
{
	return GetFileAttributes(path.c_str()) != 0xFFFFFFFF;
}

// ----------------------------------------------------------------------------
bool system::PathIsExecutable(ctstring& path)
{
	bool ret = true;

	if( IsOSNTBased() )
	{
		DWORD type;
		ret = GetBinaryType(path.c_str(), type);
#if   defined(_WIN64)
		ret = ret && ((type == SCS_32BIT_BINARY) || (type == SCS_64BIT_BINARY));
#elif defined(_WIN32)
		ret = ret && ((type == SCS_32BIT_BINARY) || (type == SCS_WOW_BINARY));
#else
		ret = false;
#endif
		if( !ret )
		{
			TCHAR  ext[_MAX_EXT] = _T("");
			_tsplitpath(path.c_str(), 0, 0, 0, ext);
			ret = _tcsicmp(ext, _T(".bat")) == 0 || _tcsicmp(ext, _T(".cmd")) == 0;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool system::PathIsToDir(ctstring& path)
{
	TCHAR   drv[_MAX_DRIVE] = _T("");
	TCHAR   dir[_MAX_DIR]   = _T("");
	TCHAR   fnm[_MAX_FNAME] = _T("");
	TCHAR   ext[_MAX_EXT]   = _T("");

	_tsplitpath(path.c_str(), drv, dir, fnm, ext);

	// bug fix for network paths of the form \\servername\\share folder\\....
	if( *drv == _T('\0') && lstrlen(dir) > 2 && _tcsnicmp(dir, _T("\\\\"), 2) == 0 )
		lstrcpy(drv, _T("\\\\"));

	return *drv && *dir && !(*fnm) && !(*ext);
}

// ----------------------------------------------------------------------------
bool system::PathIsToFile(ctstring& path)
{
	TCHAR   drv[_MAX_DRIVE] = _T("");
	TCHAR   dir[_MAX_DIR]   = _T("");
	TCHAR   fnm[_MAX_FNAME] = _T("");
	TCHAR   ext[_MAX_EXT]   = _T("");

	_tsplitpath(path.c_str(), drv, dir, fnm, ext);

	// bug fix for network paths of the form \\servername\\share folder\\....
	if( *drv == _T('\0') && lstrlen(dir) > 2 && _tcsnicmp(dir, _T("\\\\"), 2) == 0 )
		lstrcpy(drv, _T("\\\\"));

	return *drv && *dir && *fnm && *ext;
}

// ----------------------------------------------------------------------------
tstring system::PathRelFileToAbsDir(ctstring& absDir, ctstring& relFile)
{
	TCHAR* file;
	TCHAR  curdir[MAX_PATH], abspath[MAX_PATH] = _T("");

	GetCurrentDirectory(SIZEOF(curdir), curdir);
	SetCurrentDirectory(absDir.c_str());
	GetFullPathName(relFile.c_str(), SIZEOF(abspath), abspath, &file);
	SetCurrentDirectory(curdir);

	return abspath;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void system::ResetMemUsage()
{
	HMODULE hKernel32 = GetModuleHandle(_T("kernel32.dll"));

	if( hKernel32 )
	{
		typedef DWORD  (__stdcall *pGetProcessHeaps)         (DWORD,  PHANDLE);
		typedef HANDLE (__stdcall *pGetProcessHeap)          (VOID);
		typedef UINT   (__stdcall *pHeapCompact)             (HANDLE, DWORD);
		typedef BOOL   (__stdcall *pSetProcessWorkingSetSize)(HANDLE, DWORD, DWORD);

		#define MAXHEAPS 16

		pGetProcessHeaps pGPHs = (pGetProcessHeaps)GetProcAddress(hKernel32, "GetProcessHeaps");
		pGetProcessHeap  pGPH  = (pGetProcessHeap) GetProcAddress(hKernel32, "GetProcessHeap");
		pHeapCompact     pHC   = (pHeapCompact)    GetProcAddress(hKernel32, "HeapCompact");

		if( pGPHs && pGPH && pHC )
		{
			int numHeaps1 = pGPHs(0, NULL);

			if( numHeaps1 > MAXHEAPS )
				pHC(pGPH(), 0);
			else
			{
				HANDLE heaps[MAXHEAPS];
				int numHeaps2 = pGPHs(numHeaps1, heaps);

				for( int h = 0; h < numHeaps1; h++ )
					pHC(heaps[h], 0);
			}
		}

		pSetProcessWorkingSetSize pSPWSS = (pSetProcessWorkingSetSize)GetProcAddress(hKernel32, "SetProcessWorkingSetSize");

		if( pSPWSS )
			pSPWSS(GetCurrentProcess(), (DWORD)-1, (DWORD)-1);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring system::CharToWChar(castring& cstr)
{
	int    len  = cstr.size();
	WCHAR* wstr = new WCHAR[len+1];

	for( int c = 0; c < len; c++ )
		wstr[c] = (WCHAR)cstr[c];

	wstr[len] = L'\0';

	wstring ret = wstr;
	delete [] wstr;
	return ret;
}

// ----------------------------------------------------------------------------
astring system::WCharToChar(cwstring& wstr)
{
	int   len  = wstr.size();
	CHAR* astr = new CHAR[len+1];

	for( int c = 0; c < len; c++ )
		astr[c] = (CHAR)wstr[c];

	astr[len] = '\0';

	astring ret = astr;
	delete [] astr;
	return ret;
}

#ifndef MINBUILD
// ----------------------------------------------------------------------------
bool system::VolumeInfo(TCHAR dev, tstring& volume, tstring& serial)
{
	DWORD   sn            =  0;
	tstring drv           =  dev + tstring(_T(":\\"));
	UINT    typ           = GetDriveType(drv.c_str());
	TCHAR   vol[MAX_PATH] = _T("");
	TCHAR   ser[MAX_PATH] = _T("");
	UINT    errmode       = SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
	                        SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX | errmode);

	GetVolumeInformation(drv.c_str(), vol, SIZEOF(vol), &sn, NULL, NULL, NULL, 0);
	SetErrorMode(errmode);

	if( sn ) wsprintf(ser, _T("%x"), sn);
	if( sn ) wsprintf(ser, _T("%u"), sn);

	volume = vol;
	serial = ser;

	// Look for what the shell calls the volume, if anything, and use that if it exists

/*	HANDLE hVolume = FindFirstVolume(vol, SIZEOF(vol));
	bool   okay    = hVolume != INVALID_HANDLE_VALUE;

	while( okay )
	{
		TCHAR  uuid[MAX_PATH], skey[MAX_PATH];
		LPTSTR sbeg = _tcsstr(vol, _T("{")) + 1;
		LPTSTR send = _tcsstr(vol, _T("}")) - 1;
		DWORD  slen = send - sbeg + 1;
		DWORD  size = SIZEOF(vol);
		HKEY   hKey = NULL;

		_tcsncpy(uuid, sbeg, slen);
		uuid[slen] = _T('\0');
		*vol       = _T('\0');

		wsprintf(skey, _T("Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\MountPoints2\\{%s}"), uuid);

		RegOpenKey(HKEY_CURRENT_USER, skey, &hKey);

		if( hKey )
		{
			RegQueryValueEx(hKey, _T("_LabelFromReg"), NULL, NULL, (BYTE*)vol, &size);
			RegCloseKey(hKey);

			if( _tcsicmp(vol, volume.c_str()) == 0 )
			{
				volume = vol;
				break;
			}
		}

		okay = FindNextVolume(hVolume, vol, SIZEOF(vol)) == TRUE;
	}

	FindVolumeClose(hVolume);*/

	return typ == DRIVE_FIXED;
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
/*
HANDLE system::LoadInMemoryFile(LPCTSTR path, LPCTSTR name)
{
	HANDLE hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	HANDLE hMap  = NULL;

	if( hFile && hFile != INVALID_HANDLE_VALUE )
	{
		DWORD size = GetFileSize(hFile, NULL);

		if( size && size != 0xFFFFFFFF )
		{
			BYTE* data = new BYTE[size];
			DWORD read = 0;

			if( ReadFile(hFile, data, size, &read, NULL) )
			{
				hMap = CreateInMemoryFile(name, data, size);
			}

			delete [] data;
		}

		CloseHandle(hFile);
	}

	return hMap;
}*/

// ----------------------------------------------------------------------------
HANDLE system::LoadInMemoryFile(LPCTSTR path, LPCTSTR name)
{
	HANDLE hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	HANDLE hMap  = NULL;

	if( hFile && hFile != INVALID_HANDLE_VALUE )
	{
		DWORD fsize = GetFileSize(hFile, NULL);

		if( fsize && fsize != 0xFFFFFFFF )
		{
			hMap = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE | SEC_COMMIT, 0, fsize+sizeof(int), name);

			if( hMap )
			{
				BYTE* pData = (BYTE*)MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

				if( pData )
				{
					ReadFile(hFile, pData+sizeof(DWORD), fsize, (DWORD*)pData, NULL);
					UnmapViewOfFile(pData);
				}
			}
		}

		CloseHandle(hFile);
	}

	return hMap;
}

// ----------------------------------------------------------------------------
HANDLE system::CreateFileMap(LPCTSTR path, LPCTSTR name, DWORD& fsize)
{
	HANDLE hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	HANDLE hMap  = NULL;

	if( hFile && hFile != INVALID_HANDLE_VALUE )
	{
		fsize = GetFileSize(hFile, NULL);

		if( fsize && fsize != 0xFFFFFFFF )
			hMap  =  CreateFileMapping(hFile, NULL, PAGE_READONLY | SEC_COMMIT, 0, 0, name);

		CloseHandle(hFile);
	}

	return hMap;
}

// ----------------------------------------------------------------------------
HANDLE system::CreateInMemoryFile(LPCTSTR name, const BYTE* data, DWORD size)
{
	HANDLE hMap = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE | SEC_COMMIT, 0, size+sizeof(int), name);

	if( hMap )
	{
		BYTE* pData = (BYTE*)MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

		if( pData )
		{
			*(DWORD*)pData = size;
			memcpy(pData+sizeof(DWORD), data, size);
			UnmapViewOfFile(pData);
		}
	}

	return hMap;
}

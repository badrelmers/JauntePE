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

// Code for the file system portablization functionality of the dll

// Win32 Hook functions

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int __stdcall hookAddFontResourceA(LPCSTR path)
{
	if( gCallSyst || gByPassWFS )
		return apifAddFontResourceA(path);

	GetCaller();
	BEGSERIALIZE(szAddFontResourceA, hookAddFontResourceA);
	LOGWFS(szAddFontResourceA, path, false);
	LogCaller();

	INT    ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR font = path;
	CHAR   fpath[MAXPATH], rpath[MAXPATH];
	bool   ignoreIt;

	if( GetFileAttributesA(path) == 0xFFFFFFFF )
	{
		HMODULE   hShell = LoadLibraryA("shell32.dll");
		typedef   HRES (__stdcall *tdSHGSFPA)(HWND hWnd, LPSTR path, int folder, BOOL create);
		tdSHGSFPA pSHGetSpecialFolderPathA = hShell ? (tdSHGSFPA)GetProcAddress(hShell, "SHGetSpecialFolderPathA") : NULL;

		if( pSHGetSpecialFolderPathA )
		{
			pSHGetSpecialFolderPathA(NULL, fpath, CSIDL_FONTS, FALSE);
			if( hShell ) FreeLibrary(hShell);

			strcat(fpath, "\\");
			strcat(fpath, path);
			if( GetFileAttributesA(fpath) != 0xFFFFFFFF )
				font = fpath;
		}
	}

	if( RedirectPath(szAddFontResourceA, font, rpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", rpath, true);
		font = rpath;
	}

	if( !ignoreIt )
	{
		ByPassWFSBeg();

#ifdef _JPEANSI
		ret = SetFontResource(font, true, true, true);
#else
		wstring wfont = *font ? CharToWChar(font) : L"";
//		wstring wfont = *font ? CharToWChar(font, wfont) : L"";

		ret = SetFontResource(wfont.c_str(), true, true, true);
#endif
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGERR(ret,  err);
	ENDSERIALIZE(szAddFontResourceA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int __stdcall hookAddFontResourceW(LPCWSTR path)
{
	if( gCallSyst || gByPassWFS )
		return apifAddFontResourceW(path);

	GetCaller();
	BEGSERIALIZE(szAddFontResourceW, hookAddFontResourceW);
	LOGWFS(szAddFontResourceW, path, false);
	LogCaller();

	INT     ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR font = path;
	WCHAR   fpath[MAXPATH], rpath[MAXPATH];
	bool    ignoreIt;

	if( ntGetFileAttributesW(path) == 0xFFFFFFFF )
	{
		HMODULE   hShell = LoadLibraryA("shell32.dll");
		typedef   HRES (__stdcall *tdSHGSFPW)(HWND hWnd, LPWSTR path, int folder, BOOL create);
		tdSHGSFPW pSHGetSpecialFolderPathW = hShell ? (tdSHGSFPW)GetProcAddress(hShell, "SHGetSpecialFolderPathW") : NULL;

		if( pSHGetSpecialFolderPathW )
		{
			pSHGetSpecialFolderPathW(NULL, fpath, CSIDL_FONTS, FALSE);
			if( hShell ) FreeLibrary(hShell);

			wcscat(fpath, L"\\");
			wcscat(fpath, path);
			if( ntGetFileAttributesW(fpath) != 0xFFFFFFFF )
				font = fpath;
		}
	}

	if( RedirectPath(szAddFontResourceW, font, rpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", rpath, true);
		font = rpath;
	}

	if( !ignoreIt )
	{
		ByPassWFSBeg();

#ifdef _JPEANSI
		astring afont = *font ? WCharToChar(font) : "";
//		astring afont = *font ? WCharToChar(font, afont) : "";

		ret = SetFontResource(afont.c_str(), true, true, true);
#else
		ret = SetFontResource(font, true, true, true);
#endif
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGERR(ret,  err);
	ENDSERIALIZE(szAddFontResourceW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookShellExecuteA(HWND hWnd, LPCSTR op, LPCSTR fileName, LPCSTR parms, LPCSTR dir, int showCmd)
{
	if( gCallSyst || gByPassWFS )
		return apifShellExecuteA(hWnd, op, fileName, parms, dir, showCmd);

	GetCaller();
	BEGSERIALIZE(szShellExecuteA, hookShellExecuteA);
	LOGWFS(szShellExecuteA, fileName, false);
	LOGWFS(" ", op,    false);
	LOGWFS(" ", parms, false);
	LOGWFS(" ", dir,   false);
	LogCaller();

	LPCSTR    path = fileName,  wdir = dir;
	CHAR   newpath[MAXPATH],  newdir[MAXPATH];

#ifdef DISCOVER
	DWORD hashp, hashw;
	if( gPipeData.discovery )
	{
		hashp = DiscoverIt(0, path, szShellExecuteA, WFSACCESS);
		hashw = DiscoverIt(0, wdir, szShellExecuteA, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(fileName, newpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery > 1 )
				DiscoverIt(hashp, path, szShellExecuteA, WFSACCESS, true);
#endif
			path = newpath;
		}

		if( ValidatePath(dir, newdir, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing dir *****", newdir, true);
#ifdef DISCOVER
			if( gPipeData.discovery > 1 )
				DiscoverIt(hashw, wdir, szShellExecuteA, WFSACCESS, true);
#endif
			wdir = newdir;
		}
	}
#ifdef DISCOVER
	}
#endif

	ByPassWFSBeg();
	gByPassPrc = FALSE;
	HINSTANCE ret = apifShellExecuteA(hWnd, op, path, parms, wdir, showCmd);
	DWORD     err = GetLastError();
	gByPassPrc = TRUE;
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szShellExecuteA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookShellExecuteW(HWND hWnd, LPCWSTR op, LPCWSTR fileName, LPCWSTR parms, LPCWSTR dir, int showCmd)
{
	if( gCallSyst || gByPassWFS )
		return apifShellExecuteW(hWnd, op, fileName, parms, dir, showCmd);

	GetCaller();
	BEGSERIALIZE(szShellExecuteW, hookShellExecuteW);
	LOGWFS(szShellExecuteW, fileName, false);
	LOGWFS(" ", op,    false);
	LOGWFS(" ", parms, false);
	LOGWFS(" ", dir,   false);
	LogCaller();

	LPCWSTR    path = fileName,  wdir = dir;
	WCHAR   newpath[MAXPATH],  newdir[MAXPATH];

#ifdef DISCOVER
	DWORD hashp, hashw;
	if( gPipeData.discovery )
	{
		hashp = DiscoverIt(0, path, szShellExecuteW, WFSACCESS);
		hashw = DiscoverIt(0, wdir, szShellExecuteW, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(fileName, newpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashp, path, szShellExecuteW, WFSACCESS, true);
#endif
			path = newpath;
		}

		if( ValidatePath(dir, newdir, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newdir, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashw, wdir, szShellExecuteW, WFSACCESS, true);
#endif
			wdir = newdir;
		}
	}
#ifdef DISCOVER
	}
#endif

	ByPassWFSBeg();
	gByPassPrc = FALSE;
	HINSTANCE ret = apifShellExecuteW(hWnd, op, path, parms, wdir, showCmd);
	DWORD     err = GetLastError();
	gByPassPrc = TRUE;
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szShellExecuteW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookShellExecuteExA(SHELLEXECUTEINFOA* sei)
{
	if( gCallSyst || gByPassWFS )
		return apifShellExecuteExA(sei);

	GetCaller();
	BEGSERIALIZE(szShellExecuteExA, hookShellExecuteExA);
	LOGWFS(szShellExecuteExA, sei->lpFile, false);
	LOGWFS(" ", sei->lpVerb,       false);
	LOGWFS(" ", sei->lpParameters, false);
	LOGWFS(" ", sei->lpDirectory,  false);
	LogCaller();

	LPCSTR    path = sei->lpFile, wdir = sei->lpDirectory;
	CHAR   newpath[MAXPATH],    newdir[MAXPATH];

#ifdef DISCOVER
	DWORD hashp, hashw;
	if( gPipeData.discovery )
	{
		hashp = DiscoverIt(0, path, szShellExecuteExA, WFSACCESS);
		hashw = DiscoverIt(0, wdir, szShellExecuteExA, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(sei->lpFile, newpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashp, path, szShellExecuteExA, WFSACCESS, true);
#endif
			path = newpath;
		}

		if( ValidatePath(sei->lpDirectory, newdir, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing dir *****", newdir, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashw, wdir, szShellExecuteExA, WFSACCESS, true);
#endif
			wdir = newdir;
		}
	}
#ifdef DISCOVER
	}
#endif

	SHELLEXECUTEINFOA sein = *sei;
	sein.lpFile      = path;
	sein.lpDirectory = wdir;

	ByPassWFSBeg();
	gByPassPrc = FALSE;
	BOOL  ret = apifShellExecuteExA(&sein);
	DWORD err = GetLastError();
	gByPassPrc = TRUE;
	ByPassWFSEnd();

	sei->hInstApp = sein.hInstApp;
	sei->hProcess = sein.hProcess;

	LOGRET(ret);
	ENDSERIALIZE(szShellExecuteExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookShellExecuteExW(SHELLEXECUTEINFOW* sei)
{
	if( gCallSyst || gByPassWFS )
		return apifShellExecuteExW(sei);

	GetCaller();
	BEGSERIALIZE(szShellExecuteExW, hookShellExecuteExW);
	LOGWFS(szShellExecuteExW, sei->lpFile, false);
	LOGWFS(" ", sei->lpVerb,       false);
	LOGWFS(" ", sei->lpParameters, false);
	LOGWFS(" ", sei->lpDirectory,  false);
	LogCaller();

	LPCWSTR    path = sei->lpFile, wdir = sei->lpDirectory;
	WCHAR   newpath[MAXPATH],    newdir[MAXPATH];

#ifdef DISCOVER
	DWORD hashp, hashw;
	if( gPipeData.discovery )
	{
		hashp = DiscoverIt(0, path, szShellExecuteExW, WFSACCESS);
		hashw = DiscoverIt(0, wdir, szShellExecuteExW, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(sei->lpFile, newpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashp, path, szShellExecuteExW, WFSACCESS, true);
#endif
			path = newpath;
		}

		if( ValidatePath(sei->lpDirectory, newdir, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing dir *****", newdir, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashw, wdir, szShellExecuteExW, WFSACCESS, true);
#endif
			wdir = newdir;
		}
	}
#ifdef DISCOVER
	}
#endif

	SHELLEXECUTEINFOW sein = *sei;
	sein.lpFile      = path;
	sein.lpDirectory = wdir;

	ByPassWFSBeg();
	gByPassPrc = FALSE;
	BOOL  ret = apifShellExecuteExW(&sein);
	DWORD err = GetLastError();
	gByPassPrc = TRUE;
	ByPassWFSEnd();

	sei->hInstApp = sein.hInstApp;
	sei->hProcess = sein.hProcess;

	LOGRET(ret);
	ENDSERIALIZE(szShellExecuteExW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
/*#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int __stdcall hookSHFileOperationA(SHFILEOPSTRUCTA* fileOp)
{
	if( gCallSyst || gByPassWFS )
		return apifSHFileOperationA(fileOp);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szSHFileOperationA, hookSHFileOperationA);
	LOGWFS(szSHFileOperationA, (LPCSTR)NULL, false);
	LogCaller();

#ifdef _LOGWFS
	{
		LPCSTR  op = NULL;
		switch( fileOp->wFunc )
		{
		case FO_COPY:   op = "copy";      break;
		case FO_DELETE: op = "delete";    break;
		case FO_MOVE:   op = "move";      break;
		case FO_RENAME: op = "rename";    break;
		default:        op = "<unknown>"; break;
		}
		LOGWFS("           wFunc", op, false);
	}
#endif

	#ifdef DISCOVER
	BYTE   ft = fileOp->wFunc == FO_DELETE ? WFSDELETE : WFSMODIFY;
	LPCSTR pF = fileOp->pFrom;
	while( pF && *pF && *(pF+1) == ':' && *(pF+2) == '\\' )
	{
		if( strlen(pF) > MAXPATH ) break;
		LOGWFS("           pFrom", pF, false);
		if( gPipeData.discovery )
			DiscoverIt(0, pF, szSHFileOperationA, ft);
		pF += strlen(pF) + 1;
	}

	LPCSTR pT = fileOp->wFunc == FO_DELETE ? NULL : fileOp->pTo;
	while( pT && *pT && *(pT+1) == ':' && *(pT+2) == '\\' )
	{
		if( strlen(pT) > MAXPATH ) break;
		LOGWFS("             pTo", pT, false);
		if( gPipeData.discovery )
			DiscoverIt(0, pT, szSHFileOperationA, ft);
		pT += strlen(pT) + 1;
	}
	#endif

	int   ret = apifSHFileOperationA(fileOp);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szSHFileOperationA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int __stdcall hookSHFileOperationW(SHFILEOPSTRUCTW* fileOp)
{
	if( gCallSyst || gByPassWFS )
		return apifSHFileOperationW(fileOp);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szSHFileOperationW, hookSHFileOperationW);
	LOGWFS(szSHFileOperationW, (LPCSTR)NULL, false);
	LogCaller();

#ifdef _LOGWFS
	{
		LPCSTR  op = NULL;
		switch( fileOp->wFunc )
		{
		case FO_COPY:   op = "copy";      break;
		case FO_DELETE: op = "delete";    break;
		case FO_MOVE:   op = "move";      break;
		case FO_RENAME: op = "rename";    break;
		default:        op = "<unknown>"; break;
		}
		LOGWFS("           wFunc", op, false);
	}
#endif

	#ifdef DISCOVER
	BYTE    ft = fileOp->wFunc == FO_DELETE ? WFSDELETE : WFSMODIFY;
	LPCWSTR pF = fileOp->pFrom;
	while(  pF && *pF && *(pF+1) == ':' && *(pF+2) == '\\' )
	{
		if( wcslen(pF) > MAXPATH ) break;
		LOGWFS("           pFrom", pF, false);
		if( gPipeData.discovery )
			DiscoverIt(0, pF, szSHFileOperationW, ft);
		pF += wcslen(pF) + 1;
	}

	LPCWSTR pT = fileOp->wFunc == FO_DELETE ? NULL : fileOp->pTo;
	while(  pT && *pT && *(pT+1) == ':' && *(pT+2) == '\\' )
	{
		if( wcslen(pT) > MAXPATH ) break;
		LOGWFS("             pTo", pT, false);
		if( gPipeData.discovery )
			DiscoverIt(0, pT, szSHFileOperationW, ft);
		pT += wcslen(pT) + 1;
	}
	#endif

	int   ret = apifSHFileOperationW(fileOp);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szSHFileOperationW);
	SetLastError(err);
	return ret;
}*/
#endif // _USENTDLL2

#ifndef _USENTDLL2
/*#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD_PTR __stdcall hookSHGetFileInfoA(LPCSTR pathFolder, DWORD attrs, SHFILEINFOA* sfi, UINT sizefi, UINT flags)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFileInfoA(pathFolder, attrs, sfi, sizefi, flags);

	GetCaller();
	BEGSERIALIZE(szSHGetFileInfoA, hookSHGetFileInfoA);

#ifdef _LOGWFS
	LOGWFS(szSHGetFileInfoA, (flags & SHGFI_PIDL) == SHGFI_PIDL ? "<pIDL>" : pathFolder, false);
	static LPCSTR flgs[] = { "attributes",     "display name",    "exe type",    "icon",     "icon location",    "large icon",    "link overlay",    "open icon",    "selected icon", "shell-sized icon",  "small icon",    "sys icon index",   "type name",    "file attrs used" };
	static UINT   flgi[] = { SHGFI_ATTRIBUTES, SHGFI_DISPLAYNAME, SHGFI_EXETYPE, SHGFI_ICON, SHGFI_ICONLOCATION, SHGFI_LARGEICON, SHGFI_LINKOVERLAY, SHGFI_OPENICON, SHGFI_SELECTED,  SHGFI_SHELLICONSIZE, SHGFI_SMALLICON, SHGFI_SYSICONINDEX, SHGFI_TYPENAME, SHGFI_USEFILEATTRIBUTES };
	astring       spc    =   " ";
	astring       msg    =   "wants";
	for( int f = 0; f < SIZEOF(flgs); f++ )
	{
		if( (flags & flgi[f]) == flgi[f] )
		{
			if( msg.size() != 5 ) msg += ",";
			msg += spc + flgs[f];
		}
	}
	if( msg.size() == 5 ) msg += spc + "nothing";
	LOGWFS(" ", msg.c_str(), true);
#endif
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
	{
		CHAR path[MAXPATH] = "";

		if( (flags & SHGFI_PIDL) == SHGFI_PIDL )
		{
			ByPassWFSBeg();
			HMODULE hShell = GetModuleHandleA("shell32.dll");
			typedef HRES (__stdcall *tdSHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path);
			tdSHGetPathFromIDListA    pSHGetPathFromIDListA = hShell ? (tdSHGetPathFromIDListA)GetProcAddress(hShell, "SHGetPathFromIDListA") : NULL;
			ByPassWFSEnd();

			if( pSHGetPathFromIDListA )
			{
				ByPassWFSBeg();
				pSHGetPathFromIDListA((LPCITEMIDLIST)pathFolder, path);
				ByPassWFSEnd();
			}
		}
		else if( pathFolder && *pathFolder )
			strcpy(path, pathFolder);

		DiscoverIt(0, path, szSHGetFileInfoA, WFSACCESS);
	}
#endif

	bool      red =  ((flags & SHGFI_PIDL)          != SHGFI_PIDL)          &&
					(((flags & SHGFI_ICON)          == SHGFI_ICON)          ||
					 ((flags & SHGFI_ICONLOCATION)  == SHGFI_ICONLOCATION)  ||
					 ((flags & SHGFI_LARGEICON)     == SHGFI_LARGEICON)     ||
					 ((flags & SHGFI_OPENICON)      == SHGFI_OPENICON)      ||
					 ((flags & SHGFI_SELECTED)      == SHGFI_SELECTED)      ||
					 ((flags & SHGFI_SHELLICONSIZE) == SHGFI_SHELLICONSIZE) ||
					 ((flags & SHGFI_SMALLICON)     == SHGFI_SMALLICON)     ||
					 ((flags & SHGFI_SYSICONINDEX)  == SHGFI_SYSICONINDEX)
					);
	if( !red ) ByPassWFSBeg();
	DWORD_PTR ret = apifSHGetFileInfoA(pathFolder, attrs, sfi, sizefi, flags);
	DWORD     err = GetLastError();
	if( !red ) ByPassWFSEnd();

#ifdef _LOGWFS
	if( sfi && ((flags & SHGFI_DISPLAYNAME) == SHGFI_DISPLAYNAME) && sfi->szDisplayName[0] )
		LOGWFS("display name", sfi->szDisplayName, true);
	if( sfi && ((flags & SHGFI_TYPENAME)    == SHGFI_TYPENAME)    && sfi->szTypeName[0] )
		LOGWFS("type name",    sfi->szTypeName,    true);
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFileInfoA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD_PTR __stdcall hookSHGetFileInfoW(LPCWSTR pathFolder, DWORD attrs, SHFILEINFOW* sfi, UINT sizefi, UINT flags)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFileInfoW(pathFolder, attrs, sfi, sizefi, flags);

	GetCaller();
	BEGSERIALIZE(szSHGetFileInfoW, hookSHGetFileInfoW);

#ifdef _LOGWFS
	LOGWFS(szSHGetFileInfoW, (flags & SHGFI_PIDL) == SHGFI_PIDL ? L"<pIDL>" : pathFolder, false);
	static LPCSTR flgs[] = { "attributes",     "display name",    "exe type",    "icon",     "icon location",    "large icon",    "link overlay",    "open icon",    "selected icon", "shell-sized icon",  "small icon",    "sys icon index",   "type name",    "file attrs used" };
	static UINT   flgi[] = { SHGFI_ATTRIBUTES, SHGFI_DISPLAYNAME, SHGFI_EXETYPE, SHGFI_ICON, SHGFI_ICONLOCATION, SHGFI_LARGEICON, SHGFI_LINKOVERLAY, SHGFI_OPENICON, SHGFI_SELECTED,  SHGFI_SHELLICONSIZE, SHGFI_SMALLICON, SHGFI_SYSICONINDEX, SHGFI_TYPENAME, SHGFI_USEFILEATTRIBUTES };
	astring       spc    =   " ";
	astring       msg    =   "wants";
	for( int f = 0; f < SIZEOF(flgs); f++ )
	{
		if( (flags & flgi[f]) == flgi[f] )
		{
			if( msg.size() != 5 ) msg += ",";
			msg += spc + flgs[f];
		}
	}
	if( msg.size() == 5 ) msg += spc + "nothing";
	LOGWFS(" ", msg.c_str(), true);
#endif
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
	{
		WCHAR path[MAXPATH] = L"";

		if( (flags & SHGFI_PIDL) == SHGFI_PIDL )
		{
			ByPassWFSBeg();
			HMODULE hShell = GetModuleHandleA("shell32.dll");
			typedef HRES (__stdcall *tdSHGetPathFromIDListW)(const ITEMIDLIST* pIDL, LPWSTR path);
			tdSHGetPathFromIDListW    pSHGetPathFromIDListW = hShell ? (tdSHGetPathFromIDListW)GetProcAddress(hShell, "SHGetPathFromIDListW") : NULL;
			ByPassWFSEnd();

			if( pSHGetPathFromIDListW )
			{
				ByPassWFSBeg();
				pSHGetPathFromIDListW((LPCITEMIDLIST)pathFolder, path);
				ByPassWFSEnd();
			}
		}
		else if( pathFolder && *pathFolder )
			wcscpy(path, pathFolder);

		DiscoverIt(0, path, szSHGetFileInfoW, WFSACCESS);
	}
#endif

	bool      red =  ((flags & SHGFI_PIDL)          != SHGFI_PIDL)          &&
					(((flags & SHGFI_ICON)          == SHGFI_ICON)          ||
					 ((flags & SHGFI_ICONLOCATION)  == SHGFI_ICONLOCATION)  ||
					 ((flags & SHGFI_LARGEICON)     == SHGFI_LARGEICON)     ||
					 ((flags & SHGFI_OPENICON)      == SHGFI_OPENICON)      ||
					 ((flags & SHGFI_SELECTED)      == SHGFI_SELECTED)      ||
					 ((flags & SHGFI_SHELLICONSIZE) == SHGFI_SHELLICONSIZE) ||
					 ((flags & SHGFI_SMALLICON)     == SHGFI_SMALLICON)     ||
					 ((flags & SHGFI_SYSICONINDEX)  == SHGFI_SYSICONINDEX)
					);
	if( !red ) ByPassWFSBeg();
	DWORD_PTR ret = apifSHGetFileInfoW(pathFolder, attrs, sfi, sizefi, flags);
	DWORD     err = GetLastError();
	if( !red ) ByPassWFSEnd();

#ifdef _LOGWFS
	if( sfi && ((flags & SHGFI_DISPLAYNAME) == SHGFI_DISPLAYNAME) && sfi->szDisplayName[0] )
		LOGWFS("display name", sfi->szDisplayName, true);
	if( sfi && ((flags & SHGFI_TYPENAME)    == SHGFI_TYPENAME)    && sfi->szTypeName[0] )
		LOGWFS("type name",    sfi->szTypeName,    true);
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFileInfoW);
	SetLastError(err);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderLocation(HWND hWnd, int folder, HANDLE hToken, DWORD resv, LPITEMIDLIST* pPIDL)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderLocation(hWnd, folder, hToken, resv, pPIDL);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderLocation, hookSHGetFolderLocation);
	LOGWFS(szSHGetFolderLocation, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderLocation(hWnd, folder, hToken, resv, pPIDL);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) && pPIDL && *pPIDL )
	{
		CHAR path[MAXPATH] = "";

		ByPassWFSBeg();
		HMODULE hShell = GetModuleHandleA("shell32.dll");
		typedef HRES (__stdcall *tdSHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path);
		tdSHGetPathFromIDListA    pSHGetPathFromIDListA = hShell ? (tdSHGetPathFromIDListA)GetProcAddress(hShell, "SHGetPathFromIDListA") : NULL;
		ByPassWFSEnd();

		if( pSHGetPathFromIDListA )
		{
			ByPassWFSBeg();
			pSHGetPathFromIDListA(*pPIDL, path);
			ByPassWFSEnd();
		}

		DiscoverIt(0, path, szSHGetFolderLocation, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderLocation);
	SetLastError(err);
	return ret;
}*/
/*
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderPathA(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPSTR pathFolder)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderPathA(hWnd, folder, hToken, flags, pathFolder);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderPathA, hookSHGetFolderPathA);
	LOGWFS(szSHGetFolderPathA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderPathA(hWnd, folder, hToken, flags, pathFolder);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", pathFolder, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, pathFolder, szSHGetFolderPathA, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderPathA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderPathW(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPWSTR pathFolder)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderPathW(hWnd, folder, hToken, flags, pathFolder);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderPathW, hookSHGetFolderPathW);
	LOGWFS(szSHGetFolderPathW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderPathW(hWnd, folder, hToken, flags, pathFolder);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", pathFolder, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, pathFolder, szSHGetFolderPathW, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderPathW);
	SetLastError(err);
	return ret;
}*/
/*
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderPathAndSubDirA(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCSTR subDir, LPSTR path)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderPathAndSubDirA(hWnd, folder, hToken, flags, subDir, path);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderPathAndSubDirA, hookSHGetFolderPathAndSubDirA);
	LOGWFS(szSHGetFolderPathAndSubDirA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderPathAndSubDirA(hWnd, folder, hToken, flags, subDir, path);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", path, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, path, szSHGetFolderPathAndSubDirA, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderPathAndSubDirA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderPathAndSubDirW(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCWSTR subDir, LPWSTR path)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderPathAndSubDirW(hWnd, folder, hToken, flags, subDir, path);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderPathAndSubDirW, hookSHGetFolderPathAndSubDirW);
	LOGWFS(szSHGetFolderPathAndSubDirW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderPathAndSubDirW(hWnd, folder, hToken, flags, subDir, path);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", path, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, path, szSHGetFolderPathAndSubDirW, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderPathAndSubDirW);
	SetLastError(err);
	return ret;
}*/
/*
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetDataFromIDListA(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetDataFromIDListA(pSF, pIDL, format, buffer, size);

	GetCaller();
	BEGSERIALIZE(szSHGetDataFromIDListA, hookSHGetDataFromIDListA);
	LOGWFS(szSHGetDataFromIDListA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	BOOL  ret = apifSHGetDataFromIDListA(pSF, pIDL, format, buffer, size);
	DWORD err = GetLastError();
	ByPassWFSEnd();

#ifdef _LOGWFS
	if( (ret == S_OK) && (format == SHGDFIL_FINDDATA) )
	{
		WIN32_FIND_DATAA* pWFD = (WIN32_FIND_DATAA*)buffer;
		LOGWFS(" ", pWFD->cFileName, true);
	}
#endif

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) && (format == SHGDFIL_FINDDATA) )
	{
		WIN32_FIND_DATAA* pWFD = (WIN32_FIND_DATAA*)buffer;
		DiscoverIt(0, pWFD->cFileName, szSHGetDataFromIDListA, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetDataFromIDListA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetDataFromIDListW(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetDataFromIDListW(pSF, pIDL, format, buffer, size);

	GetCaller();
	BEGSERIALIZE(szSHGetDataFromIDListW, hookSHGetDataFromIDListW);
	LOGWFS(szSHGetDataFromIDListW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	BOOL  ret = apifSHGetDataFromIDListW(pSF, pIDL, format, buffer, size);
	DWORD err = GetLastError();
	ByPassWFSEnd();

#ifdef _LOGWFS
	if( (ret == S_OK) && (format == SHGDFIL_FINDDATA) )
	{
		WIN32_FIND_DATAW* pWFD = (WIN32_FIND_DATAW*)buffer;
		LOGWFS(" ", pWFD->cFileName, true);
	}
#endif

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) && (format == SHGDFIL_FINDDATA) )
	{
		WIN32_FIND_DATAW* pWFD = (WIN32_FIND_DATAW*)buffer;
		DiscoverIt(0, pWFD->cFileName, szSHGetDataFromIDListW, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetDataFromIDListW);
	SetLastError(err);
	return ret;
}*/
/*
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSHGetPathFromIDListA(const ITEMIDLIST* pIDL, LPSTR pathFolder)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetPathFromIDListA(pIDL, pathFolder);

	GetCaller();
	BEGSERIALIZE(szSHGetPathFromIDListA, hookSHGetPathFromIDListA);
	LOGWFS(szSHGetPathFromIDListA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	BOOL  ret = apifSHGetPathFromIDListA(pIDL, pathFolder);
	DWORD err = GetLastError();
	ByPassWFSEnd();

#ifdef _LOGWFS
	if( ret ) LOGWFS(" ", pathFolder, true);
#endif

#ifdef DISCOVER
	if( gPipeData.discovery && ret )
		DiscoverIt(0, pathFolder, szSHGetPathFromIDListA, WFSACCESS);
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetPathFromIDListA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSHGetPathFromIDListW(const ITEMIDLIST* pIDL, LPWSTR pathFolder)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetPathFromIDListW(pIDL, pathFolder);

	GetCaller();
	BEGSERIALIZE(szSHGetPathFromIDListW, hookSHGetPathFromIDListW);
	LOGWFS(szSHGetPathFromIDListW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	BOOL  ret = apifSHGetPathFromIDListW(pIDL, pathFolder);
	DWORD err = GetLastError();
	ByPassWFSEnd();

#ifdef _LOGWFS
	if( ret ) LOGWFS(" ", pathFolder, true);
#endif

#ifdef DISCOVER
	if( gPipeData.discovery && ret )
		DiscoverIt(0, pathFolder, szSHGetPathFromIDListW, WFSACCESS);
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetPathFromIDListW);
	SetLastError(err);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetSpecialFolderLocation(HWND hWnd, int folder, LPITEMIDLIST* pPIDL)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetSpecialFolderLocation(hWnd, folder, pPIDL);

	GetCaller();
	BEGSERIALIZE(szSHGetSpecialFolderLocation, hookSHGetSpecialFolderLocation);
#ifdef _LOGWFS
	CHAR   nbr[16];
	LOGWFS(szSHGetSpecialFolderLocation, itoa(folder & 0xff, nbr, 10), false);
#endif
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetSpecialFolderLocation(hWnd, folder, pPIDL);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) && pPIDL && *pPIDL )
	{
		CHAR path[MAXPATH] = "";

		ByPassWFSBeg();
		HMODULE hShell = GetModuleHandleA("shell32.dll");
		typedef HRES (__stdcall *tdSHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path);
		tdSHGetPathFromIDListA    pSHGetPathFromIDListA = hShell ? (tdSHGetPathFromIDListA)GetProcAddress(hShell, "SHGetPathFromIDListA") : NULL;
		ByPassWFSEnd();

		if( pSHGetPathFromIDListA )
		{
			ByPassWFSBeg();
			pSHGetPathFromIDListA(*pPIDL, path);
			ByPassWFSEnd();
		}

		DiscoverIt(0, path, szSHGetSpecialFolderLocation, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetSpecialFolderLocation);
	SetLastError(err);
	return ret;
}*/
/*
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetSpecialFolderPathA(HWND hWnd, LPSTR pathFolder, int folder, BOOL create)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetSpecialFolderPathA(hWnd, pathFolder, folder, create);

	GetCaller();
	BEGSERIALIZE(szSHGetSpecialFolderPathA, hookSHGetSpecialFolderPathA);
	LOGWFS(szSHGetSpecialFolderPathA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetSpecialFolderPathA(hWnd, pathFolder, folder, create);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", pathFolder, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, pathFolder, szSHGetSpecialFolderPathA, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetSpecialFolderPathA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetSpecialFolderPathW(HWND hWnd, LPWSTR pathFolder, int folder, BOOL create)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetSpecialFolderPathW(hWnd, pathFolder, folder, create);

	GetCaller();
	BEGSERIALIZE(szSHGetSpecialFolderPathW, hookSHGetSpecialFolderPathW);
	LOGWFS(szSHGetSpecialFolderPathW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetSpecialFolderPathW(hWnd, pathFolder, folder, create);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", pathFolder, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, pathFolder, szSHGetSpecialFolderPathW, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetSpecialFolderPathW);
	SetLastError(err);
	return ret;
}*/
#endif // _USENTDLL2

#ifndef _USENTDLL2
/*#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetOpenFileNameA(LPOPENFILENAMEA pOFN)
{
	if( gCallSyst || gByPassWFS )
		return apifGetOpenFileNameA(pOFN);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szGetOpenFileNameA, hookGetOpenFileNameA);
	LOGWFS(szGetOpenFileNameA, pOFN->lpstrInitialDir, false);
	LOGWFS(" ",                pOFN->lpstrFile,       true);
	LogCaller();

	BOOL  ret = apifGetOpenFileNameA(pOFN);
	DWORD err = GetLastError();

	LOGWFS(" ", pOFN->lpstrFile, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetOpenFileNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetOpenFileNameW(LPOPENFILENAMEW pOFN)
{
	if( gCallSyst || gByPassWFS )
		return apifGetOpenFileNameW(pOFN);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szGetOpenFileNameW, hookGetOpenFileNameW);
	LOGWFS(szGetOpenFileNameW, pOFN->lpstrInitialDir, false);
	LOGWFS(" ",                pOFN->lpstrFile,       true);
	LogCaller();

	BOOL  ret = apifGetOpenFileNameW(pOFN);
	DWORD err = GetLastError();

	LOGWFS(" ", pOFN->lpstrFile, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetOpenFileNameW);
	SetLastError(err);
	return ret;
}*/
/*
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetSaveFileNameA(LPOPENFILENAMEA pOFN)
{
	if( gCallSyst || gByPassWFS )
		return apifGetSaveFileNameA(pOFN);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szGetSaveFileNameA, hookGetSaveFileNameA);
	LOGWFS(szGetSaveFileNameA, pOFN->lpstrInitialDir, false);
	LOGWFS(" ",                pOFN->lpstrFile,       true);
	LogCaller();

	BOOL  ret = apifGetSaveFileNameA(pOFN);
	DWORD err = GetLastError();

	LOGWFS(" ", pOFN->lpstrFile, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetSaveFileNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetSaveFileNameW(LPOPENFILENAMEW pOFN)
{
	if( gCallSyst || gByPassWFS )
		return apifGetSaveFileNameW(pOFN);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szGetSaveFileNameW, hookGetSaveFileNameW);
	LOGWFS(szGetSaveFileNameW, pOFN->lpstrInitialDir, false);
	LOGWFS(" ",                pOFN->lpstrFile,       true);
	LogCaller();

	BOOL  ret = apifGetSaveFileNameW(pOFN);
	DWORD err = GetLastError();

	LOGWFS(" ", pOFN->lpstrFile, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetSaveFileNameW);
	SetLastError(err);
	return ret;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
INT __stdcall hookGetExpandedNameA(LPSTR source, LPSTR buffer)
{
	if( gCallSyst || gByPassWFS )
		return apifGetExpandedNameA(source, buffer);

	GetCaller();
	BEGSERIALIZE(szGetExpandedNameA, hookGetExpandedNameA);
	LOGWFS(szGetExpandedNameA, source, false);
	LogCaller();

	INT   ret  = LZERROR_BADVALUE;
	DWORD err  = ERROR_FILE_NOT_FOUND;
	LPSTR path = source;
	CHAR  newpath[MAXPATH];
	bool  ignoreIt;

	if( RedirectPath(szGetExpandedNameA, source, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetExpandedNameA(path, buffer);
#else
		ret = drv::hookGetExpandedNameA(path, buffer);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetExpandedNameA(path, buffer));

		if( ret == LZERROR_BADVALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetExpandedNameA);
	SetLastError(err); // according to MSDN docs, system function does not do this
	return ret;
}
#endif

// ----------------------------------------------------------------------------
INT __stdcall hookGetExpandedNameW(LPWSTR source, LPWSTR buffer)
{
	if( gCallSyst || gByPassWFS )
		return apifGetExpandedNameW(source, buffer);

	GetCaller();
	BEGSERIALIZE(szGetExpandedNameW, hookGetExpandedNameW);
	LOGWFS(szGetExpandedNameW, source, false);
	LogCaller();

	INT    ret  = LZERROR_BADVALUE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPWSTR path = source;
	WCHAR  newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetExpandedNameW, source, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetExpandedNameW(path, buffer);
#else
		ret = drv::hookGetExpandedNameW(path, buffer);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetExpandedNameW(path, buffer));

		if( ret == LZERROR_BADVALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetExpandedNameW);
	SetLastError(err); // according to MSDN docs, system function does not do this
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
INT __stdcall hookLZOpenFileA(LPSTR fileName, OFSTRUCT* OFStruct, WORD style)
{
	if( gCallSyst || gByPassWFS )
		return apifLZOpenFileA(fileName, OFStruct, style);

	GetCaller();
	BEGSERIALIZE(szLZOpenFileA, hookLZOpenFileA);
	LOGWFS(szLZOpenFileA, fileName, false);
	LogCaller();

	INT   ret  = LZERROR_BADINHANDLE;
	DWORD err  = ERROR_FILE_NOT_FOUND;
	LPSTR path = fileName;
	CHAR  newpath[MAXPATH];
	bool  ignoreIt;

	if( RedirectPath(szLZOpenFileA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLZOpenFileA(path, OFStruct, style);
#else
		ret = drv::hookLZOpenFileA(path, OFStruct, style);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LZOpenFileA(path, OFStruct, style));

		if( ret == LZERROR_BADINHANDLE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szLZOpenFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
INT __stdcall hookLZOpenFileW(LPWSTR fileName, OFSTRUCT* OFStruct, WORD style)
{
	if( gCallSyst || gByPassWFS )
		return apifLZOpenFileW(fileName, OFStruct, style);

	GetCaller();
	BEGSERIALIZE(szLZOpenFileW, hookLZOpenFileW);
	LOGWFS(szLZOpenFileW, fileName, false);
	LogCaller();

	INT    ret  = LZERROR_BADINHANDLE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPWSTR path = fileName;
	WCHAR  newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szLZOpenFileW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLZOpenFileW(path, OFStruct, style);
#else
		ret = drv::hookLZOpenFileW(path, OFStruct, style);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LZOpenFileW(path, OFStruct, style));

		if( ret == LZERROR_BADINHANDLE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szLZOpenFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileVersionInfoA(LPSTR fileName, DWORD handle, DWORD len, VOID* data)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileVersionInfoA(fileName, handle, len, data);

	GetCaller();
	BEGSERIALIZE(szGetFileVersionInfoA, hookGetFileVersionInfoA);
	LOGWFS(szGetFileVersionInfoA, fileName, false);
	LogCaller();

	BOOL  ret  = FALSE;
	DWORD err  = ERROR_FILE_NOT_FOUND;
	LPSTR path = fileName;
	CHAR  newpath[MAXPATH];
	bool  ignoreIt;

	if( RedirectPath(szGetFileVersionInfoA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileVersionInfoA(path, handle, len, data);
#else
		ret = drv::hookGetFileVersionInfoA(path, handle, len, data);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileVersionInfoA(path, handle, len, data));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileVersionInfoA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileVersionInfoW(LPWSTR fileName, DWORD handle, DWORD len, VOID* data)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileVersionInfoW(fileName, handle, len, data);

	GetCaller();
	BEGSERIALIZE(szGetFileVersionInfoW, hookGetFileVersionInfoW);
	LOGWFS(szGetFileVersionInfoW, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPWSTR path = fileName;
	WCHAR  newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetFileVersionInfoW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileVersionInfoW(path, handle, len, data);
#else
		ret = drv::hookGetFileVersionInfoW(path, handle, len, data);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileVersionInfoW(path, handle, len, data));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileVersionInfoW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookDecryptFileA(LPCSTR fileName, DWORD resv)
{
	if( gCallSyst || gByPassWFS )
		return apifDecryptFileA(fileName, resv);

	GetCaller();
	BEGSERIALIZE(szDecryptFileA, hookDecryptFileA);
	LOGWFS(szDecryptFileA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szDecryptFileA, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifDecryptFileA(path, resv);
#else
		ret = drv::hookDecryptFileA(path, resv);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, DecryptFileA(path, resv));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szDecryptFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookDecryptFileW(LPCWSTR fileName, DWORD resv)
{
	if( gCallSyst || gByPassWFS )
		return apifDecryptFileW(fileName, resv);

	GetCaller();
	BEGSERIALIZE(szDecryptFileW, hookDecryptFileW);
	LOGWFS(szDecryptFileW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szDecryptFileW, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifDecryptFileW(path, resv);
#else
		ret = drv::hookDecryptFileW(path, resv);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, DecryptFileW(path, resv));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szDecryptFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookEncryptFileA(LPCSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifEncryptFileA(fileName);

	GetCaller();
	BEGSERIALIZE(szEncryptFileA, hookEncryptFileA);
	LOGWFS(szEncryptFileA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szEncryptFileA, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifEncryptFileA(path);
#else
		ret = drv::hookEncryptFileA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, EncryptFileA(path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szEncryptFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookEncryptFileW(LPCWSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifEncryptFileW(fileName);

	GetCaller();
	BEGSERIALIZE(szEncryptFileW, hookEncryptFileW);
	LOGWFS(szEncryptFileW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szEncryptFileW, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifEncryptFileW(path);
#else
		ret = drv::hookEncryptFileW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, EncryptFileW(path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szEncryptFileW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetEnvironmentVariableA(LPCSTR name, LPCSTR value)
{
	if( gCallSyst || gByPassWFS )
		return apifSetEnvironmentVariableA(name, value);

	GetCaller();
	BEGSERIALIZE(szSetEnvironmentVariableA, hookSetEnvironmentVariableA);
	LOGWFS(szSetEnvironmentVariableA, name,  false);
	LOGWFS(" ",                       value, true);
	LogCaller();

	LPCSTR vval = value;
	CHAR   newval[8192];

	if( (_stricmp(name, "Path") == 0) && ValidateEnvP(value, newval) )
	{
		#ifdef DISCOVER
		if( gPipeData.discovery )
		{
			DiscoverIt(0, "Path", szSetEnvironmentVariableA, WFSACCESS, true);
		}
		#endif

		CALLREDIRD();
		LOGWFS("***** Changing path value *****", newval, true);
		vval = newval;
	}

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifSetEnvironmentVariableA(name, vval);
#else
	BOOL  ret = drv::hookSetEnvironmentVariableA(name, vval);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, SetEnvironmentVariableA(name, vval));

	LOGRET(ret);
	ENDSERIALIZE(szSetEnvironmentVariableA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetEnvironmentVariableW(LPCWSTR name, LPCWSTR value)
{
	if( gCallSyst || gByPassWFS )
		return apifSetEnvironmentVariableW(name, value);

	GetCaller();
	BEGSERIALIZE(szSetEnvironmentVariableW, hookSetEnvironmentVariableW);
	LOGWFS(szSetEnvironmentVariableW, name,  false);
	LOGWFS(" ",                       value, true);
	LogCaller();

	LPCWSTR vval = value;
	WCHAR   newval[8192];

	if( (_wcsicmp(name, L"Path") == 0) && ValidateEnvP(value, newval) )
	{
		#ifdef DISCOVER
		if( gPipeData.discovery )
		{
			DiscoverIt(0, "Path", szSetEnvironmentVariableW, WFSACCESS, true);
		}
		#endif

		CALLREDIRD();
		LOGWFS("***** Changing path value *****", newval, true);
		vval = newval;
	}

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifSetEnvironmentVariableW(name, vval);
#else
	BOOL  ret = drv::hookSetEnvironmentVariableW(name, vval);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, SetEnvironmentVariableW(name, vval));

	LOGRET(ret);
	ENDSERIALIZE(szSetEnvironmentVariableW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HFILE __stdcall hook_lcreat(LPCSTR fileName, int attr)
{
	if( gCallSyst || gByPassWFS )
		return apif_lcreat(fileName, attr);

	GetCaller();
	BEGSERIALIZE(sz_lcreat, hook_lcreat);
	LOGWFS(sz_lcreat, fileName, false);
	LogCaller();

	HFILE  ret  = HFILE_ERROR;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(sz_lcreat, fileName, newpath, ignoreIt, false, WFSCREATE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apif_lcreat(path, attr);
#else
		ret = drv::hook_lcreat(path, attr);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, _lcreat(path, attr));

		if( ret == HFILE_ERROR )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(sz_lcreat);
	SetLastError(err);
	return ret;
}
#endif

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HFILE __stdcall hook_lopen(LPCSTR fileName, int access)
{
	if( gCallSyst || gByPassWFS )
		return apif_lopen(fileName, access);

	GetCaller();
	BEGSERIALIZE(sz_lopen, hook_lopen);
	LOGWFS(sz_lopen, fileName, false);
	LogCaller();

	HFILE  ret    = HFILE_ERROR;
	DWORD  err    = ERROR_FILE_NOT_FOUND;
	LPCSTR path   = fileName;
	bool   modify = (access & OF_READWRITE) == OF_READWRITE ||
					(access & OF_WRITE)     == OF_WRITE;
	int    action = modify  ? WFSMODIFY : WFSACCESS;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(sz_lopen, fileName, newpath, ignoreIt, false, action) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( modify && !PathExists(path) )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( !oisdir ) // ignore directory access attempts
			{
				CreateDirHierarchy(path, NULL); // redirected directory doesn't exist - do its ancestors exist?

				if( oexists && !IgnorePath(fileName) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					CopyFileA(fileName, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apif_lopen(path, access);
#else
		ret = drv::hook_lopen(path, access);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, _lopen(path, access));

		if( ret == HFILE_ERROR )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(sz_lopen);
	SetLastError(err);
	return ret;
}
#endif
#endif // _USENTDLL2

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileA(LPCSTR oldFileName, LPCSTR newFileName, BOOL failIfExists)
{
	if( gCallSyst || gByPassWFS )
		return apifCopyFileA(oldFileName, newFileName, failIfExists);

	GetCaller();
	BEGSERIALIZE(szCopyFileA, hookCopyFileA);
	LOGWFS(szCopyFileA, oldFileName, false);
	LOGWFS(" ",         newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szCopyFileA, WFSACCESS);
		hashn = DiscoverIt(0, npath, szCopyFileA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szCopyFileA, WFSACCESS, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szCopyFileA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCopyFileA(opath, npath, failIfExists);
#else
		ret = drv::hookCopyFileA(opath, npath, failIfExists);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CopyFileA(opath, npath, failIfExists));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileW(LPCWSTR oldFileName, LPCWSTR newFileName, BOOL failIfExists)
{
	if( gCallSyst || gByPassWFS )
		return apifCopyFileW(oldFileName, newFileName, failIfExists);

	GetCaller();
	BEGSERIALIZE(szCopyFileW, hookCopyFileW);
	LOGWFS(szCopyFileW, oldFileName, false);
	LOGWFS(" ",         newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szCopyFileW, WFSACCESS);
		hashn = DiscoverIt(0, npath, szCopyFileW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szCopyFileW, WFSACCESS, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szCopyFileW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCopyFileW(opath, npath, failIfExists);
#else
		ret = drv::hookCopyFileW(opath, npath, failIfExists);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CopyFileW(opath, npath, failIfExists));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileExA(LPCSTR oldFileName, LPCSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifCopyFileExA(oldFileName, newFileName, progRoutine, data, cancel, flags);

	GetCaller();
	BEGSERIALIZE(szCopyFileExA, hookCopyFileExA);
	LOGWFS(szCopyFileExA, oldFileName, false);
	LOGWFS(" ",           newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szCopyFileExA, WFSACCESS);
		hashn = DiscoverIt(0, npath, szCopyFileExA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szCopyFileExA, WFSACCESS, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szCopyFileExA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCopyFileExA(opath, npath, progRoutine, data, cancel, flags);
#else
		ret = drv::hookCopyFileExA(opath, npath, progRoutine, data, cancel, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CopyFileExA(opath, npath, progRoutine, data, cancel, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileExW(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifCopyFileExW(oldFileName, newFileName, progRoutine, data, cancel, flags);

	GetCaller();
	BEGSERIALIZE(szCopyFileExW, hookCopyFileExW);
	LOGWFS(szCopyFileExW, oldFileName, false);
	LOGWFS(" ",           newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szCopyFileExW, WFSACCESS);
		hashn = DiscoverIt(0, npath, szCopyFileExW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szCopyFileExW, WFSACCESS, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szCopyFileExW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCopyFileExW(opath, npath, progRoutine, data, cancel, flags);
#else
		ret = drv::hookCopyFileExW(opath, npath, progRoutine, data, cancel, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CopyFileExW(opath, npath, progRoutine, data, cancel, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryA(LPCSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryA(pathName, sa);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryA, hookCreateDirectoryA);
	LOGWFS(szCreateDirectoryA, pathName, false);
	LogCaller();

	LPCSTR path             = pathName;
	CHAR   newpath[MAXPATH] = "";
	bool   ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryA, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryA(path, sa);
#else
	BOOL  ret = drv::hookCreateDirectoryA(path, sa);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryA(path, sa));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryW(LPCWSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryW(pathName, sa);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryW, hookCreateDirectoryW);
	LOGWFS(szCreateDirectoryW, pathName, false);
	LogCaller();

	LPCWSTR path             = pathName;
	WCHAR   newpath[MAXPATH] = L"";
	bool    ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryW, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryW(path, sa);
#else
	BOOL  ret = drv::hookCreateDirectoryW(path, sa);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryW(path, sa));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryExA(LPCSTR tmpltDir, LPCSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryExA(tmpltDir, pathName, sa);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryExA, hookCreateDirectoryExA);
	LOGWFS(szCreateDirectoryExA, pathName, false);
	LogCaller();

	LPCSTR path             = pathName;
	CHAR   newpath[MAXPATH] = "";
	bool   ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryExA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryExA, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryExA(tmpltDir, path, sa);
#else
	BOOL  ret = drv::hookCreateDirectoryExA(tmpltDir, path, sa);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryExA(tmpltDir, path, sa));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryExW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryExW(tmpltDir, pathName, sa);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryExW, hookCreateDirectoryExW);
	LOGWFS(szCreateDirectoryExW, pathName, false);
	LogCaller();

	LPCWSTR path             = pathName;
	WCHAR   newpath[MAXPATH] = L"";
	bool    ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryExW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryExW, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryExW(tmpltDir, path, sa);
#else
	BOOL  ret = drv::hookCreateDirectoryExW(tmpltDir, path, sa);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryExW(tmpltDir, path, sa));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileA(LPCSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateFileA(fileName, access, share, sa, disp, attrs, hTemplate);

	GetCaller();
	BEGSERIALIZE(szCreateFileA, hookCreateFileA);
	LOGWFS(szCreateFileA, fileName, false);
	LogCaller();

#ifdef _LOGWFS
	{
		CHAR   msg[2048];
		strcpy(msg, "access:");
		if( access == 0 )                         strcat(msg, " device_query");
		if( access &  GENERIC_READ )              strcat(msg, " gen_read");
		if( access &  GENERIC_WRITE )             strcat(msg, " gen_write");
		if( access &  GENERIC_EXECUTE )           strcat(msg, " gen_execute");
		if( access &  GENERIC_ALL )               strcat(msg, " gen_all");
		if( access &  FILE_ADD_FILE )             strcat(msg, " add_file");
		if( access &  FILE_ADD_SUBDIRECTORY )     strcat(msg, " add_subdir");
		if( access &  FILE_ALL_ACCESS )           strcat(msg, " all_access");
		if( access &  FILE_APPEND_DATA )          strcat(msg, " append_data");
		if( access &  FILE_CREATE_PIPE_INSTANCE ) strcat(msg, " create_pipe");
		if( access &  FILE_DELETE_CHILD )         strcat(msg, " write_data");
		if( access &  FILE_EXECUTE )              strcat(msg, " execute");
		if( access &  FILE_LIST_DIRECTORY )       strcat(msg, " list_dir");
		if( access &  FILE_READ_ATTRIBUTES )      strcat(msg, " read_attrs");
		if( access &  FILE_READ_DATA )            strcat(msg, " read_data");
		if( access &  FILE_READ_EA )              strcat(msg, " read_ea");
		if( access &  FILE_TRAVERSE )             strcat(msg, " traverse");
		if( access &  FILE_WRITE_ATTRIBUTES )     strcat(msg, " write_attrs");
		if( access &  FILE_WRITE_DATA )           strcat(msg, " write_data");
		if( access &  FILE_WRITE_EA )             strcat(msg, " write_ea");
		if( access &  STANDARD_RIGHTS_READ )      strcat(msg, " std_rights_read");
		if( access &  STANDARD_RIGHTS_WRITE )     strcat(msg, " std_rights_write");
		if( access &  SYNCHRONIZE )               strcat(msg, " synchronize");
		strcat(msg, ", share:");
		if( share  == 0 )                 strcat(msg, " none");
		if( share  &  FILE_SHARE_DELETE ) strcat(msg, " delete");
		if( share  &  FILE_SHARE_READ   ) strcat(msg, " read");
		if( share  &  FILE_SHARE_WRITE  ) strcat(msg, " write");
		strcat(msg, ", disposition:");
		if( disp   == CREATE_NEW        ) strcat(msg, " create new");
		if( disp   == CREATE_ALWAYS     ) strcat(msg, " create always");
		if( disp   == OPEN_EXISTING     ) strcat(msg, " open existing");
		if( disp   == OPEN_ALWAYS       ) strcat(msg, " open always");
		if( disp   == TRUNCATE_EXISTING ) strcat(msg, " truncate existing");
		LOGWFS("", msg, true);
	}
#endif

	CHAR   newpath[MAXPATH];
	HANDLE ret      = INVALID_HANDLE_VALUE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR path     = fileName;
	bool   ignoreIt = false;
	bool   create   = (disp                     == CREATE_NEW)            ||
					  (disp                     == CREATE_ALWAYS);
	bool   modify   = ((access & GENERIC_WRITE) == GENERIC_WRITE)         ||
					  ((access & GENERIC_ALL)   == GENERIC_ALL)           ||
					  (disp                     == TRUNCATE_EXISTING)     ||
					  create;
	int    action   = create   ? WFSCREATE : (modify ? WFSMODIFY : WFSACCESS);

	if( RedirectPath(szCreateFileA, fileName, newpath, ignoreIt, false, action) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( modify && !PathExists(path) )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( !oisdir ) // ignore directory access attempts
			{
				CreateDirHierarchy(path, sa); // redirected directory doesn't exist - do its ancestors exist?

				if( oexists && !IgnorePath(fileName) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					CopyFileA(fileName, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCreateFileA(path, access, share, sa, disp, attrs, hTemplate);
#else
		ret = drv::hookCreateFileA(path, access, share, sa, disp, attrs, hTemplate);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CreateFileA(path, access, share, sa, disp, attrs, hTemplate));

		if( ret == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileW(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateFileW(fileName, access, share, sa, disp, attrs, hTemplate);

	GetCaller();
	BEGSERIALIZE(szCreateFileW, hookCreateFileW);
	LOGWFS(szCreateFileW, fileName, false);
	LogCaller();

#ifdef _LOGWFS
	{
		CHAR   msg[2048];
		strcpy(msg, "access:");
		if( access == 0 )                         strcat(msg, " device_query");
		if( access &  GENERIC_READ )              strcat(msg, " gen_read");
		if( access &  GENERIC_WRITE )             strcat(msg, " gen_write");
		if( access &  GENERIC_EXECUTE )           strcat(msg, " gen_execute");
		if( access &  GENERIC_ALL )               strcat(msg, " gen_all");
		if( access &  FILE_ADD_FILE )             strcat(msg, " add_file");
		if( access &  FILE_ADD_SUBDIRECTORY )     strcat(msg, " add_subdir");
		if( access &  FILE_ALL_ACCESS )           strcat(msg, " all_access");
		if( access &  FILE_APPEND_DATA )          strcat(msg, " append_data");
		if( access &  FILE_CREATE_PIPE_INSTANCE ) strcat(msg, " create_pipe");
		if( access &  FILE_DELETE_CHILD )         strcat(msg, " write_data");
		if( access &  FILE_EXECUTE )              strcat(msg, " execute");
		if( access &  FILE_LIST_DIRECTORY )       strcat(msg, " list_dir");
		if( access &  FILE_READ_ATTRIBUTES )      strcat(msg, " read_attrs");
		if( access &  FILE_READ_DATA )            strcat(msg, " read_data");
		if( access &  FILE_READ_EA )              strcat(msg, " read_ea");
		if( access &  FILE_TRAVERSE )             strcat(msg, " traverse");
		if( access &  FILE_WRITE_ATTRIBUTES )     strcat(msg, " write_attrs");
		if( access &  FILE_WRITE_DATA )           strcat(msg, " write_data");
		if( access &  FILE_WRITE_EA )             strcat(msg, " write_ea");
		if( access &  STANDARD_RIGHTS_READ )      strcat(msg, " std_rights_read");
		if( access &  STANDARD_RIGHTS_WRITE )     strcat(msg, " std_rights_write");
		if( access &  SYNCHRONIZE )               strcat(msg, " synchronize");
		strcat(msg, ", share:");
		if( share  == 0 )                 strcat(msg, " none");
		if( share  &  FILE_SHARE_DELETE ) strcat(msg, " delete");
		if( share  &  FILE_SHARE_READ   ) strcat(msg, " read");
		if( share  &  FILE_SHARE_WRITE  ) strcat(msg, " write");
		strcat(msg, ", disposition:");
		if( disp   == CREATE_NEW        ) strcat(msg, " create new");
		if( disp   == CREATE_ALWAYS     ) strcat(msg, " create always");
		if( disp   == OPEN_EXISTING     ) strcat(msg, " open existing");
		if( disp   == OPEN_ALWAYS       ) strcat(msg, " open always");
		if( disp   == TRUNCATE_EXISTING ) strcat(msg, " truncate existing");
		LOGWFS("", msg, true);
	}
#endif

	WCHAR   newpath[MAXPATH];
	HANDLE  ret      = INVALID_HANDLE_VALUE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR path     = fileName;
	bool    ignoreIt = false;
	bool    create   = (disp                     == CREATE_NEW)            ||
					   (disp                     == CREATE_ALWAYS);
	bool    modify   = ((access & GENERIC_WRITE) == GENERIC_WRITE)         ||
					   ((access & GENERIC_ALL)   == GENERIC_ALL)           ||
					   (disp                     == TRUNCATE_EXISTING)     ||
					   create;
	int     action   = create   ? WFSCREATE : (modify ? WFSMODIFY : WFSACCESS);

	if( RedirectPath(szCreateFileW, fileName, newpath, ignoreIt, false, action) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( modify && !PathExists(path) )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( !oisdir ) // ignore directory access attempts
			{
				CreateDirHierarchy(path, sa); // redirected directory doesn't exist - do its ancestors exist?

				if( oexists && !IgnorePath(fileName) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					ntCopyFileW(fileName, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCreateFileW(path, access, share, sa, disp, attrs, hTemplate);
#else
		ret = drv::hookCreateFileW(path, access, share, sa, disp, attrs, hTemplate);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CreateFileW(path, access, share, sa, disp, attrs, hTemplate));

		if( ret == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);

#ifdef _USENTDLL
		if(	(path   == newpath) &&
			(disp   == OPEN_EXISTING) &&
			(ret    != INVALID_HANDLE_VALUE) && (ret != 0) &&
		   ((access &  FILE_LIST_DIRECTORY)  == FILE_LIST_DIRECTORY) &&
			 gPipeData.wfsMerge )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( oisdir )
			{
				ByPassWFSBeg();
				HANDLE hSysFile = apifCreateFileW(fileName, access, share, sa, disp, attrs, hTemplate);
				ByPassWFSEnd();

				if( hSysFile != 0 && hSysFile != INVALID_HANDLE_VALUE )
				{
					LOGWFS(szCreateFileW, "existing port & sys dirs opened for merged dir listing", true);
					gQueryDirs.Add(ret, hSysFile, fileName);
				}
			}
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateFileW);
	SetLastError(err);
	return ret;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateHardLinkA(LPCSTR linkName, LPCSTR fileName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateHardLinkA(linkName, fileName, sa);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szCreateHardLinkA, hookCreateHardLinkA);
	LOGWFS(szCreateHardLinkA, linkName, false);
	LOGWFS(" ", fileName, false);
	LogCaller();

	BOOL  ret = apifCreateHardLinkA(linkName, fileName, sa);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szCreateHardLinkA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateHardLinkW(LPCWSTR linkName, LPCWSTR fileName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateHardLinkW(linkName, fileName, sa);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szCreateHardLinkW, hookCreateHardLinkW);
	LOGWFS(szCreateHardLinkW, linkName, false);
	LOGWFS(" ", fileName, false);
	LogCaller();

	BOOL  ret = apifCreateHardLinkW(linkName, fileName, sa);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szCreateHardLinkW);
	SetLastError(err);
	return ret;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookDeleteFileA(LPCSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifDeleteFileA(fileName);

	GetCaller();
	BEGSERIALIZE(szDeleteFileA, hookDeleteFileA);
	LOGWFS(szDeleteFileA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szDeleteFileA, fileName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) )
		{
			ByPassWFSBeg();
			HANDLE hFile = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
			if( hFile && hFile != INVALID_HANDLE_VALUE ) CloseHandle(hFile);
			ByPassWFSEnd();
		}
	}

	if( !ignoreIt )
	{
		if( gSecureDelete )
			PathSecure(path);
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifDeleteFileA(path);
#else
		ret = drv::hookDeleteFileA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, DeleteFileA(path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szDeleteFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookDeleteFileW(LPCWSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifDeleteFileW(fileName);

	GetCaller();
	BEGSERIALIZE(szDeleteFileW, hookDeleteFileW);
	LOGWFS(szDeleteFileW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szDeleteFileW, fileName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) )
		{
			ByPassWFSBeg();
			HANDLE hFile = ntCreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
			if( hFile && hFile != INVALID_HANDLE_VALUE ) CloseHandle(hFile);
			ByPassWFSEnd();
		}
	}

	if( !ignoreIt )
	{
		if( gSecureDelete )
			PathSecure(path);
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifDeleteFileW(path);
#else
		ret = drv::hookDeleteFileW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, DeleteFileW(path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szDeleteFileW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifndef WFSNOTIFY
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationA(LPCSTR pathName, BOOL watchTree, DWORD filter)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstChangeNotificationA(pathName, watchTree, filter);

	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationA, hookFindFirstChangeNotificationA);
	LOGWFS(szFindFirstChangeNotificationA, pathName, false);
	LogCaller();

	HANDLE ret  = INVALID_HANDLE_VALUE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = pathName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szFindFirstChangeNotificationA, pathName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstChangeNotificationA(path, watchTree, filter);
#else
		ret = drv::hookFindFirstChangeNotificationA(path, watchTree, filter);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstChangeNotificationA(path, watchTree, filter));
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationW(LPCWSTR pathName, BOOL watchTree, DWORD filter)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstChangeNotificationW(pathName, watchTree, filter);

	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationW, hookFindFirstChangeNotificationW);
	LOGWFS(szFindFirstChangeNotificationW, pathName, false);
	LogCaller();

	HANDLE  ret  = INVALID_HANDLE_VALUE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = pathName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szFindFirstChangeNotificationW, pathName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstChangeNotificationW(path, watchTree, filter);
#else
		ret = drv::hookFindFirstChangeNotificationW(path, watchTree, filter);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstChangeNotificationW(path, watchTree, filter));
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationW);
	SetLastError(err);
	return ret;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookReadDirectoryChangesW(HANDLE hDir, LPVOID pBuffer, DWORD bufLen, BOOL watchTree, DWORD filter, LPDWORD pBytesRet, LPOVERLAPPED pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE pCompletionRoutine)
{
	if( gCallSyst || gByPassWFS )
		return apifReadDirectoryChangesW(hDir, pBuffer, bufLen, watchTree, filter, pBytesRet, pOverlapped, pCompletionRoutine);

	GetCaller();
	BEGSERIALIZE(szReadDirectoryChangesW, hookReadDirectoryChangesW);
	LOGWFS(szReadDirectoryChangesW, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifReadDirectoryChangesW(hDir, pBuffer, bufLen, watchTree, filter, pBytesRet, pOverlapped, pCompletionRoutine);
#else
	DWORD ret = drv::hookReadDirectoryChangesW(hDir, pBuffer, bufLen, watchTree, filter, pBytesRet, pOverlapped, pCompletionRoutine);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szReadDirectoryChangesW);
	SetLastError(err);
	return ret;
}*/
#endif // WFSNOTIFY
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class findFile
{
public:
	WIN32_FIND_DATAW wfd;

	bool operator==(const findFile& p) const
	{
		return _wcsicmp(wfd.cFileName, p.wfd.cFileName) == 0;
	}

	bool operator< (const findFile& p) const
	{
		return _wcsicmp(wfd.cFileName, p.wfd.cFileName) <  0;
	}
};

// ----------------------------------------------------------------------------
//class findFiles : public std::list<findFile>
class findFiles : public std::set<findFile>
{
public:

	void append(const WIN32_FIND_DATAA& wfda)
	{
		WIN32_FIND_DATAW wfdw;

		wfdw.dwFileAttributes = wfda.dwFileAttributes;
		wfdw.ftCreationTime   = wfda.ftCreationTime;
		wfdw.ftLastAccessTime = wfda.ftLastAccessTime;
		wfdw.ftLastWriteTime  = wfda.ftLastWriteTime;
		wfdw.nFileSizeHigh    = wfda.nFileSizeHigh;
		wfdw.nFileSizeLow     = wfda.nFileSizeLow;
		wfdw.dwReserved0      = wfda.dwReserved0;
		wfdw.dwReserved1      = wfda.dwReserved1;

		wcscpy(wfdw.cFileName,          CharToWChar(wfda.cFileName).c_str());
		wcscpy(wfdw.cAlternateFileName, CharToWChar(wfda.cAlternateFileName).c_str());
		append(wfdw);
	}

	void append(const WIN32_FIND_DATAW& wfdw)
	{
		findFile  ff;
		ff.wfd = wfdw;
//		push_back(ff);
		insert(ff);
	}

	wstring wildCard;
	wstring prevFile;
};

typedef findFiles::iterator        findFilesIt;
typedef findFiles::const_iterator cfindFilesIt;

class findFilesList : public std::list<findFiles>
{
public:
	iterator Find(HANDLE hFindFile)
	{
		for( iterator it = begin(); it != end(); ++it )
		{
			if( &*it == (findFiles*)hFindFile ) return it;
		}

		return end();
	}

#ifdef USELOCK
	inline void Lock  () { lock.Lock();   }
	inline void Unlock() { lock.Unlock(); }

private:
	CritSect lock;
#else
	inline void Lock  () {};
	inline void Unlock() {};
#endif
};

typedef findFilesList::iterator findFilesListIt;

findFilesList gFindFiles;

// ----------------------------------------------------------------------------
void FindFilePrepAppend(WIN32_FIND_DATAA* findFileData, findFiles& ffds, LPCSTR drv, LPCSTR dir)
{
	CHAR  fpath[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
	DWORD len = SIZEOF(findFileData->cFileName);
	DWORD req = len;

	sprintf     (fpath, "%s%s%s",   drv,  dir,    findFileData->cFileName);
	UnChangePath(fpath, false,      len,  req);
	_splitpath  (fpath, NULL, NULL, fnm,  ext);
	sprintf     (findFileData->cFileName, "%s%s", fnm, ext);
	LOGWFS("FindFilePrepList: added portable to list", findFileData->cFileName, true);
	ffds.append(*findFileData);
}

// ----------------------------------------------------------------------------
void FindFilePrepAppend(WIN32_FIND_DATAW* findFileData, findFiles& ffds, LPCWSTR drv, LPCWSTR dir)
{
	WCHAR fpath[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
	DWORD len = SIZEOF(findFileData->cFileName);
	DWORD req = len;

	swprintf    (fpath, L"%s%s%s",  drv,  dir,     findFileData->cFileName);
	UnChangePath(fpath, false,      len,  req);
	_wsplitpath (fpath, NULL, NULL, fnm,  ext);
	swprintf    (findFileData->cFileName, L"%s%s", fnm, ext);
	LOGWFS("FindFilePrepList: added portable to list", findFileData->cFileName, true);
	ffds.append(*findFileData);
}

// ----------------------------------------------------------------------------
void FindFileGet(cfindFilesIt& it, WIN32_FIND_DATAA& findFileData, findFiles& ffds)
{
	findFileData.dwFileAttributes = it->wfd.dwFileAttributes;
	findFileData.ftCreationTime   = it->wfd.ftCreationTime;
	findFileData.ftLastAccessTime = it->wfd.ftLastAccessTime;
	findFileData.ftLastWriteTime  = it->wfd.ftLastWriteTime;
	findFileData.nFileSizeHigh    = it->wfd.nFileSizeHigh;
	findFileData.nFileSizeLow     = it->wfd.nFileSizeLow;
	findFileData.dwReserved0      = it->wfd.dwReserved0;
	findFileData.dwReserved1      = it->wfd.dwReserved1;

	strcpy(findFileData.cFileName,          WCharToChar(it->wfd.cFileName).c_str());
	strcpy(findFileData.cAlternateFileName, WCharToChar(it->wfd.cAlternateFileName).c_str());
	ffds.prevFile = it->wfd.cFileName;
}

// ----------------------------------------------------------------------------
void FindFileGet(cfindFilesIt& it, WIN32_FIND_DATAW& findFileData, findFiles& ffds)
{
	findFileData.dwFileAttributes = it->wfd.dwFileAttributes;
	findFileData.ftCreationTime   = it->wfd.ftCreationTime;
	findFileData.ftLastAccessTime = it->wfd.ftLastAccessTime;
	findFileData.ftLastWriteTime  = it->wfd.ftLastWriteTime;
	findFileData.nFileSizeHigh    = it->wfd.nFileSizeHigh;
	findFileData.nFileSizeLow     = it->wfd.nFileSizeLow;
	findFileData.dwReserved0      = it->wfd.dwReserved0;
	findFileData.dwReserved1      = it->wfd.dwReserved1;

	wcscpy(findFileData.cFileName,          it->wfd.cFileName);
	wcscpy(findFileData.cAlternateFileName, it->wfd.cAlternateFileName);
	ffds.prevFile = it->wfd.cFileName;
}

// ----------------------------------------------------------------------------
HANDLE FindFilePrepList(LPCSTR fileName, LPCSTR pathRedir, WIN32_FIND_DATAA* findFileData, HANDLE ret, bool redirected)
{
	if( ret != INVALID_HANDLE_VALUE && findFileData && redirected )
	{
		// check if we need to unchange a sub-directory name back from its redirected
		// name to its special directory name, e.g., change "Documents" back to
		// "My Documents" for "H:\PortableFS\User\Documents", which is the redirected
		// subdir for "C:\Documents and Settings\User\My Documents"

		if( (findFileData->cFileName[0] != '.') &&
			(findFileData->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY &&
			(strchr(fileName, '*') == NULL) && (strchr(fileName, '?') == NULL) )
		{
			LOGWFS("***** Returned FileName for redirected subdirectory needs to be changed back", (LPCSTR)NULL, true);
			LOGWFS("***** old returning FileName", findFileData->cFileName, true);
			_splitpath(fileName, NULL, NULL,       findFileData->cFileName, NULL);
			LOGWFS("***** new returning FileName", findFileData->cFileName, true);
		}
		else
		{
			if( gPipeData.wfsMerge )
			{
				ByPassWFSBeg();

				findFiles ffds;

				// put all of portable file system's matches into the list

				CHAR       drv[MAXPATH], dir[MAXPATH];
				_splitpath(pathRedir, drv,  dir, NULL, NULL);

				FindFilePrepAppend(findFileData, ffds, drv, dir);

				while( FindNextFileA(ret, findFileData) )
					FindFilePrepAppend(findFileData, ffds, drv, dir);

				FindClose(ret);

				// put all of non-portable file system's matches into the list

				if( (ret = FindFirstFileA(fileName, findFileData)) != INVALID_HANDLE_VALUE )
				{
					LOGWFS("FindFilePrepList: added non-portable to list", findFileData->cFileName, true);
					ffds.append(*findFileData);

					while( FindNextFileA(ret, findFileData) )
					{
						LOGWFS("FindFilePrepList: added non-portable to list", findFileData->cFileName, true);
						ffds.append(*findFileData);
					}

					FindClose(ret);
				}

				ByPassWFSEnd();

//				ffds.sort  (); // order and remove the dups
//				ffds.unique();

				cfindFilesIt it = ffds.begin();
				ffds.wildCard   = CharToWChar(fileName);
//				ffds.wildCard   = CharToWChar(fileName, ffds.wildCard);

				if( it != ffds.end() )
					FindFileGet(it, *findFileData, ffds);

				gFindFiles.Lock();
				gFindFiles.push_front(ffds);
				findFilesListIt lit = gFindFiles.begin();
				gFindFiles.Unlock();

				ret = (HANDLE)&*lit;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
HANDLE FindFilePrepList(LPCWSTR fileName, LPCWSTR pathRedir, WIN32_FIND_DATAW* findFileData, HANDLE ret, bool redirected)
{
	if( ret != INVALID_HANDLE_VALUE && findFileData && redirected )
	{
		// check if we need to unchange a sub-directory name back from its redirected
		// name to its special directory name, e.g., change "Documents" back to
		// "My Documents" for "H:\PortableFS\User\Documents", which is the redirected
		// subdir for "C:\Documents and Settings\User\My Documents"

		if( (findFileData->cFileName[0] != L'.') &&
			(findFileData->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY &&
			(wcschr(fileName, L'*') == NULL) && (wcschr(fileName, L'?') == NULL) )
		{
			LOGWFS("***** Returned FileName for redirected subdirectory needs to be changed back", (LPCSTR)NULL, true);
			LOGWFS("***** old returning FileName", findFileData->cFileName, true);
			_wsplitpath(fileName, NULL, NULL,      findFileData->cFileName, NULL);
			LOGWFS("***** new returning FileName", findFileData->cFileName, true);
		}
		else
		{
			if( gPipeData.wfsMerge )
			{
				ByPassWFSBeg();

				findFiles ffds;

				// put all of portable file system's matches into the list

				WCHAR       drv[MAXPATH], dir[MAXPATH];
				_wsplitpath(pathRedir, drv,  dir, NULL, NULL);

				FindFilePrepAppend(findFileData, ffds, drv, dir);

				while( ntFindNextFileW(ret, findFileData) )
					FindFilePrepAppend(findFileData, ffds, drv, dir);

				FindClose(ret);

				// put all of non-portable file system's matches into the list

				if( (ret = ntFindFirstFileW(fileName, findFileData)) != INVALID_HANDLE_VALUE )
				{
					LOGWFS("FindFilePrepList: added non-portable to list", findFileData->cFileName, true);
					ffds.append(*findFileData);

					while( ntFindNextFileW(ret, findFileData) )
					{
						LOGWFS("FindFilePrepList: added non-portable to list", findFileData->cFileName, true);
						ffds.append(*findFileData);
					}

					FindClose(ret);
				}

				ByPassWFSEnd();

//				ffds.sort  (); // order and remove the dups
//				ffds.unique();

				cfindFilesIt it = ffds.begin();
				ffds.wildCard   = fileName;

				if( it != ffds.end() )
					FindFileGet(it, *findFileData, ffds);

				gFindFiles.Lock();
				gFindFiles.push_front(ffds);
				findFilesListIt lit = gFindFiles.begin();
				gFindFiles.Unlock();

				ret = (HANDLE)&*lit;
			}
		}
	}

	return ret;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileA(LPCSTR fileName, WIN32_FIND_DATAA* findFileData)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstFileA(fileName, findFileData);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileA, hookFindFirstFileA);
	LOGWFS(szFindFirstFileA, fileName, false);
	LogCaller();

	HANDLE ret  = INVALID_HANDLE_VALUE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szFindFirstFileA, fileName, newpath, ignoreIt, true, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstFileA(path, findFileData);
#else
		ret = drv::hookFindFirstFileA(path, findFileData);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstFileA(path, findFileData));

		ret = FindFilePrepList(fileName, path, findFileData, ret, path == newpath);

		if( ret == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileW(LPCWSTR fileName, WIN32_FIND_DATAW* findFileData)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstFileW(fileName, findFileData);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileW, hookFindFirstFileW);
	LOGWFS(szFindFirstFileW, fileName, false);
	LogCaller();

	HANDLE  ret  = INVALID_HANDLE_VALUE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szFindFirstFileW, fileName, newpath, ignoreIt, true, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstFileW(path, findFileData);
#else
		ret = drv::hookFindFirstFileW(path, findFileData);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstFileW(path, findFileData));

		ret = FindFilePrepList(fileName, path, findFileData, ret, path == newpath);

		if( ret == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileExA(LPCSTR fileName, FINDEX_INFO_LEVELS fiil, VOID* findFileData, FINDEX_SEARCH_OPS fiso, VOID* searchFilter, DWORD addFlags)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstFileExA(fileName, fiil, findFileData, fiso, searchFilter, addFlags);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileExA, hookFindFirstFileExA);
	LOGWFS(szFindFirstFileExA, fileName, false);
	LogCaller();

	HANDLE ret  = INVALID_HANDLE_VALUE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szFindFirstFileExA, fileName, newpath, ignoreIt, true, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstFileExA(path, fiil, findFileData, fiso, searchFilter, addFlags);
#else
		ret = drv::hookFindFirstFileExA(path, fiil, findFileData, fiso, searchFilter, addFlags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstFileExA(path, fiil, findFileData, fiso, searchFilter, addFlags));

		if( fiil == FindExInfoStandard )
			ret  =  FindFilePrepList(fileName, path, (WIN32_FIND_DATAA*)findFileData, ret, path == newpath);

		if( ret  == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileExW(LPCWSTR fileName, FINDEX_INFO_LEVELS fiil, VOID* findFileData, FINDEX_SEARCH_OPS fiso, VOID* searchFilter, DWORD addFlags)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstFileExW(fileName, fiil, findFileData, fiso, searchFilter, addFlags);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileExW, hookFindFirstFileExW);
	LOGWFS(szFindFirstFileExW, fileName, false);
	LogCaller();

	HANDLE  ret  = INVALID_HANDLE_VALUE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szFindFirstFileExW, fileName, newpath, ignoreIt, true, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstFileExW(path, fiil, findFileData, fiso, searchFilter, addFlags);
#else
		ret = drv::hookFindFirstFileExW(path, fiil, findFileData, fiso, searchFilter, addFlags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstFileExW(path, fiil, findFileData, fiso, searchFilter, addFlags));

		if( fiil == FindExInfoStandard )
			ret  =  FindFilePrepList(fileName, path, (WIN32_FIND_DATAW*)findFileData, ret, path == newpath);

		if( ret  == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookFindNextFileA(HANDLE hFindFile, WIN32_FIND_DATAA* findFileData)
{
	if( gCallSyst || gByPassWFS )
		return apifFindNextFileA(hFindFile, findFileData);

	GetCaller();
	BEGSERIALIZE(szFindNextFileA, hookFindNextFileA);
	LOGWFS(szFindNextFileA, findFileData ? findFileData->cFileName : (LPCSTR)NULL, false);
	LogCaller();

	bool  ign = false;
	BOOL  ret = FALSE;
	DWORD err = ERROR_NO_MORE_FILES;

	if( gPipeData.wfsMerge )
	{
		gFindFiles.Lock();

		findFilesListIt lIt = gFindFiles.Find(hFindFile);

		if( findFileData && lIt != gFindFiles.end() )
		{
			CALLREDIRD();
			ign = true;

#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(0, lIt->wildCard.c_str(), szFindNextFileA, WFSACCESS, true);
#endif
/*			for( cfindFilesIt it = lIt->begin(); it != lIt->end(); ++it )
			{
				if( it->wfd.cFileName == lIt->prevFile )
				{
					it++;

					if( it != lIt->end() )
					{
						FindFileGet(it, *findFileData, *lIt);
						ret = TRUE;
						err = 0;
					}

					break;
				}
			}*/
			findFile ff;
			wcscpy  (ff.wfd.cFileName, lIt->prevFile.c_str());
			cfindFilesIt it = lIt->find(ff), eIt = lIt->end();

			if( it != eIt && ++it != eIt )
			{
				FindFileGet(it, *findFileData, *lIt);
				ret = TRUE;
				err = 0;
			}
		}

		gFindFiles.Unlock();
	}

	if( !ign )
	{
#ifdef DISCOVER
		if( gPipeData.discovery )
			DiscoverIt(0, (LPCSTR)NULL, szFindNextFileA, WFSACCESS);
#endif
		ByPassWFSBeg();
		ret = apifFindNextFileA(hFindFile, findFileData);
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindNextFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookFindNextFileW(HANDLE hFindFile, WIN32_FIND_DATAW* findFileData)
{
	if( gCallSyst || gByPassWFS )
		return apifFindNextFileW(hFindFile, findFileData);

	GetCaller();
	BEGSERIALIZE(szFindNextFileW, hookFindNextFileW);
	LOGWFS(szFindNextFileW, findFileData ? findFileData->cFileName : (LPCWSTR)NULL, false);
	LogCaller();

	bool  ign = false;
	BOOL  ret = FALSE;
	DWORD err = ERROR_NO_MORE_FILES;

	if( gPipeData.wfsMerge )
	{
		gFindFiles.Lock();

		findFilesListIt lIt = gFindFiles.Find(hFindFile);

		if( findFileData && lIt != gFindFiles.end() )
		{
			CALLREDIRD();
			ign = true;

#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(0, lIt->wildCard.c_str(), szFindNextFileW, WFSACCESS, true);
#endif
/*			for( cfindFilesIt it = lIt->begin(); it != lIt->end(); ++it )
			{
				if( it->wfd.cFileName == lIt->prevFile )
				{
					it++;

					if( it != lIt->end() )
					{
						FindFileGet(it, *findFileData, *lIt);
						ret = TRUE;
						err = 0;
					}

					break;
				}
			}*/
			findFile ff;
			wcscpy  (ff.wfd.cFileName, lIt->prevFile.c_str());
			cfindFilesIt it = lIt->find(ff), eIt = lIt->end();

			if( it != eIt && ++it != eIt )
			{
				FindFileGet(it, *findFileData, *lIt);
				ret = TRUE;
				err = 0;
			}
		}

		gFindFiles.Unlock();
	}

	if( !ign )
	{
#ifdef DISCOVER
		if( gPipeData.discovery )
			DiscoverIt(0, (LPCSTR)NULL, szFindNextFileW, WFSACCESS);
#endif
		ByPassWFSBeg();
		ret = apifFindNextFileW(hFindFile, findFileData);
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindNextFileW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookFindClose(HANDLE hFindFile)
{
	if( gCallSyst || gByPassWFS )
		return apifFindClose(hFindFile);

	GetCaller();
	BEGSERIALIZE(szFindClose, hookFindClose);
	LOGWFS(szFindClose, (LPCSTR)NULL, false);
	LogCaller();

	bool  ign = false;
	BOOL  ret = TRUE;
	DWORD err = 0;

	if( gPipeData.wfsMerge )
	{
		gFindFiles.Lock();

		findFilesListIt lIt = gFindFiles.Find(hFindFile);

		if( lIt != gFindFiles.end() )
		{
			CALLREDIRD();
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(0, lIt->wildCard.c_str(), szFindClose, WFSACCESS, true);
#endif
			gFindFiles.erase(lIt);
			ign = true;
			ret = TRUE;
			err = 0;
		}

		gFindFiles.Unlock();
	}

	if( !ign )
	{
#ifdef DISCOVER
		if( gPipeData.discovery )
			DiscoverIt(0, (LPCSTR)NULL, szFindClose, WFSACCESS);
#endif
		ByPassWFSBeg();
		ret = apifFindClose(hFindFile);
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindClose);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetBinaryTypeA(LPCSTR fileName, DWORD* fileType)
{
	if( gCallSyst || gByPassWFS )
		return apifGetBinaryTypeA(fileName, fileType);

	GetCaller();
	BEGSERIALIZE(szGetBinaryTypeA, hookGetBinaryTypeA);
	LOGWFS(szGetBinaryTypeA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetBinaryTypeA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetBinaryTypeA(path, fileType);
#else
		ret = drv::hookGetBinaryTypeA(path, fileType);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetBinaryTypeA(path, fileType));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetBinaryTypeA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetBinaryTypeW(LPCWSTR fileName, DWORD* fileType)
{
	if( gCallSyst || gByPassWFS )
		return apifGetBinaryTypeW(fileName, fileType);

	GetCaller();
	BEGSERIALIZE(szGetBinaryTypeW, hookGetBinaryTypeW);
	LOGWFS(szGetBinaryTypeW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetBinaryTypeW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetBinaryTypeW(path, fileType);
#else
		ret = drv::hookGetBinaryTypeW(path, fileType);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetBinaryTypeW(path, fileType));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetBinaryTypeW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCompressedFileSizeA(LPCSTR fileName, DWORD* fileSizeHigh)
{
	if( gCallSyst || gByPassWFS )
		return apifGetCompressedFileSizeA(fileName, fileSizeHigh);

	GetCaller();
	BEGSERIALIZE(szGetCompressedFileSizeA, hookGetCompressedFileSizeA);
	LOGWFS(szGetCompressedFileSizeA, fileName, false);
	LogCaller();

	DWORD  ret  = 0xFFFFFFFF;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetCompressedFileSizeA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetCompressedFileSizeA(path, fileSizeHigh);
#else
		ret = drv::hookGetCompressedFileSizeA(path, fileSizeHigh);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetCompressedFileSizeA(path, fileSizeHigh));

		if( ret == 0xFFFFFFFF )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetCompressedFileSizeA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCompressedFileSizeW(LPCWSTR fileName, DWORD* fileSizeHigh)
{
	if( gCallSyst || gByPassWFS )
		return apifGetCompressedFileSizeW(fileName, fileSizeHigh);

	GetCaller();
	BEGSERIALIZE(szGetCompressedFileSizeW, hookGetCompressedFileSizeW);
	LOGWFS(szGetCompressedFileSizeW, fileName, false);
	LogCaller();

	DWORD   ret  = 0xFFFFFFFF;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetCompressedFileSizeW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetCompressedFileSizeW(path, fileSizeHigh);
#else
		ret = drv::hookGetCompressedFileSizeW(path, fileSizeHigh);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetCompressedFileSizeW(path, fileSizeHigh));

		if( ret == 0xFFFFFFFF )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetCompressedFileSizeW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCurrentDirectoryA(DWORD buflen, LPSTR buffer)
{
	if( gCallSyst || gByPassWFS )
		return apifGetCurrentDirectoryA(buflen, buffer);

	GetCaller();
	BEGSERIALIZE(szGetCurrentDirectoryA, hookGetCurrentDirectoryA);
	LOGWFS(szGetCurrentDirectoryA, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifGetCurrentDirectoryA(buflen, buffer);
#else
	DWORD ret = drv::hookGetCurrentDirectoryA(buflen, buffer);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, GetCurrentDirectoryA(buflen, buffer));

	LOGWFS("system ret", buffer, true);

#ifdef DISCOVER
	DWORD hash;
	CHAR  discopth[MAXPATH] = "";
	bool  ignoreIt          = false;

	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, buffer, szGetCurrentDirectoryA, WFSACCESS);
		if( buffer ) strcpy(discopth, buffer);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( ret && !ByPassModule() )
	{
		if( UnChangePath(buffer, false, buflen, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", buffer, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, discopth, szGetCurrentDirectoryA, WFSACCESS, true);
#endif
		}
	}
#ifdef DISCOVER
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szGetCurrentDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCurrentDirectoryW(DWORD buflen, LPWSTR buffer)
{
	if( gCallSyst || gByPassWFS )
		return apifGetCurrentDirectoryW(buflen, buffer);

	GetCaller();
	BEGSERIALIZE(szGetCurrentDirectoryW, hookGetCurrentDirectoryW);
	LOGWFS(szGetCurrentDirectoryW, (LPCWSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifGetCurrentDirectoryW(buflen, buffer);
#else
	DWORD ret = drv::hookGetCurrentDirectoryW(buflen, buffer);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, GetCurrentDirectoryW(buflen, buffer));

	LOGWFS("system ret", buffer, true);

#ifdef DISCOVER
	DWORD hash;
	WCHAR discopth[MAXPATH] = L"";
	bool  ignoreIt          = false;

	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, buffer, szGetCurrentDirectoryW, WFSACCESS);
		if( buffer ) wcscpy(discopth, buffer);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( ret && !ByPassModule() )
	{
		if( UnChangePath(buffer, false, buflen, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", buffer, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, discopth, szGetCurrentDirectoryW, WFSACCESS, true);
#endif
		}
	}
#ifdef DISCOVER
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szGetCurrentDirectoryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetDiskFreeSpaceExA(LPCSTR dirName, ULARGE_INTEGER* freeBytes, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFree)
{
	if( gCallSyst || gByPassWFS )
		return apifGetDiskFreeSpaceExA(dirName, freeBytes, totalBytes, totalFree);

	GetCaller();
	BEGSERIALIZE(szGetDiskFreeSpaceExA, hookGetDiskFreeSpaceExA);
	LOGWFS(szGetDiskFreeSpaceExA, dirName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = dirName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetDiskFreeSpaceExA, dirName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetDiskFreeSpaceExA(path, freeBytes, totalBytes, totalFree);
#else
		ret = drv::hookGetDiskFreeSpaceExA(path, freeBytes, totalBytes, totalFree);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetDiskFreeSpaceExA(path, freeBytes, totalBytes, totalFree));
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDiskFreeSpaceExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetDiskFreeSpaceExW(LPCWSTR dirName, ULARGE_INTEGER* freeBytes, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFree)
{
	if( gCallSyst || gByPassWFS )
		return apifGetDiskFreeSpaceExW(dirName, freeBytes, totalBytes, totalFree);

	GetCaller();
	BEGSERIALIZE(szGetDiskFreeSpaceExW, hookGetDiskFreeSpaceExW);
	LOGWFS(szGetDiskFreeSpaceExW, dirName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = dirName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetDiskFreeSpaceExW, dirName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetDiskFreeSpaceExW(path, freeBytes, totalBytes, totalFree);
#else
		ret = drv::hookGetDiskFreeSpaceExW(path, freeBytes, totalBytes, totalFree);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetDiskFreeSpaceExW(path, freeBytes, totalBytes, totalFree));
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDiskFreeSpaceExW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileAttributesA(LPCSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileAttributesA(fileName);

	GetCaller();
	BEGSERIALIZE(szGetFileAttributesA, hookGetFileAttributesA);
	LOGWFS(szGetFileAttributesA, fileName, false);
	LogCaller();

	DWORD  ret  = 0xFFFFFFFF;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetFileAttributesA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileAttributesA(path);
#else
		ret = drv::hookGetFileAttributesA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileAttributesA(path));

		if( ret == 0xFFFFFFFF )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileAttributesW(LPCWSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileAttributesW(fileName);

	GetCaller();
	BEGSERIALIZE(szGetFileAttributesW, hookGetFileAttributesW);
	LOGWFS(szGetFileAttributesW, fileName, false);
	LogCaller();

	DWORD   ret  = 0xFFFFFFFF;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetFileAttributesW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileAttributesW(path);
#else
		ret = drv::hookGetFileAttributesW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileAttributesW(path));

		if( ret == 0xFFFFFFFF )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileAttributesExA(LPCSTR fileName, GET_FILEEX_INFO_LEVELS gfil, VOID* fi)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileAttributesExA(fileName, gfil, fi);

	GetCaller();
	BEGSERIALIZE(szGetFileAttributesExA, hookGetFileAttributesExA);
	LOGWFS(szGetFileAttributesExA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetFileAttributesExA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileAttributesExA(path, gfil, fi);
#else
		ret = drv::hookGetFileAttributesExA(path, gfil, fi);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileAttributesExA(path, gfil, fi));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileAttributesExW(LPCWSTR fileName, GET_FILEEX_INFO_LEVELS gfil, VOID* fi)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileAttributesExW(fileName, gfil, fi);

	GetCaller();
	BEGSERIALIZE(szGetFileAttributesExW, hookGetFileAttributesExW);
	LOGWFS(szGetFileAttributesExW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetFileAttributesExW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileAttributesExW(path, gfil, fi);
#else
		ret = drv::hookGetFileAttributesExW(path, gfil, fi);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileAttributesExW(path, gfil, fi));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileSecurityA(LPCSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileSecurityA(fileName, si, sd, length, lenNeeded);

	GetCaller();
	BEGSERIALIZE(szGetFileSecurityA, hookGetFileSecurityA);
	LOGWFS(szGetFileSecurityA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetFileSecurityA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileSecurityA(path, si, sd, length, lenNeeded);
#else
		ret = drv::hookGetFileSecurityA(path, si, sd, length, lenNeeded);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileSecurityA(path, si, sd, length, lenNeeded));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileSecurityA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileSecurityW(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileSecurityW(fileName, si, sd, length, lenNeeded);

	GetCaller();
	BEGSERIALIZE(szGetFileSecurityW, hookGetFileSecurityW);
	LOGWFS(szGetFileSecurityW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetFileSecurityW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileSecurityW(path, si, sd, length, lenNeeded);
#else
		ret = drv::hookGetFileSecurityW(path, si, sd, length, lenNeeded);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileSecurityW(path, si, sd, length, lenNeeded));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileSecurityW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFullPathNameA(LPCSTR fileName, DWORD buflen, LPSTR fpath, LPSTR* filePart)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFullPathNameA(fileName, buflen, fpath, filePart);

	GetCaller();
	BEGSERIALIZE(szGetFullPathNameA, hookGetFullPathNameA);
	LOGWFS(szGetFullPathNameA, fileName, false);
	LogCaller();

	DWORD  ret              = 0;
	DWORD  err              = ERROR_FILE_NOT_FOUND;
	LPCSTR path             = fileName;
	CHAR   newpath[MAXPATH] = "";
	bool   ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szGetFullPathNameA, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( fileName && *fileName )
		{
			strcpy(newpath, fileName);

			if( UnChangePath(newpath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(hash, path, szGetFullPathNameA, WFSACCESS, true);
#endif
				path = newpath;
			}
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	ret = apifGetFullPathNameA(path, buflen, fpath, filePart);
#else
	ret = drv::hookGetFullPathNameA(path, buflen, fpath, filePart);
#endif
	err = GetLastError();
	ByPassWFSEnd();*/
	WFSAPICALL(ret, err, GetFullPathNameA(path, buflen, fpath, filePart));

	LOGWFS("system ret", fpath, true);

	if( ret )
	{
		if( UnChangePath(fpath, false, buflen, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", fpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szGetFullPathNameA, WFSACCESS, true);
#endif
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFullPathNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFullPathNameW(LPCWSTR fileName, DWORD buflen, LPWSTR fpath, LPWSTR* filePart)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFullPathNameW(fileName, buflen, fpath, filePart);

	GetCaller();
	BEGSERIALIZE(szGetFullPathNameW, hookGetFullPathNameW);
	LOGWFS(szGetFullPathNameW, fileName, false);
	LogCaller();

	DWORD   ret              = 0;
	DWORD   err              = ERROR_FILE_NOT_FOUND;
	LPCWSTR path             = fileName;
	WCHAR   newpath[MAXPATH] = L"";
	bool    ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szGetFullPathNameW, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( fileName && *fileName )
		{
			wcscpy(newpath, fileName);

			if( UnChangePath(newpath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(hash, path, szGetFullPathNameW, WFSACCESS, true);
#endif
				path = newpath;
			}
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	ret = apifGetFullPathNameW(path, buflen, fpath, filePart);
#else
	ret = drv::hookGetFullPathNameW(path, buflen, fpath, filePart);
#endif
	err = GetLastError();
	ByPassWFSEnd();*/
	WFSAPICALL(ret, err, GetFullPathNameW(path, buflen, fpath, filePart));

	LOGWFS("system ret", fpath, true);

	if( ret )
	{
		if( UnChangePath(fpath, false, buflen, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", fpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szGetFullPathNameA, WFSACCESS, true);
#endif
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFullPathNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetLongPathNameA(LPCSTR shortPath, LPSTR longPath, DWORD buflen)
{
	if( gCallSyst || gByPassWFS )
		return apifGetLongPathNameA(shortPath, longPath, buflen);

	GetCaller();
	BEGSERIALIZE(szGetLongPathNameA, hookGetLongPathNameA);
	LOGWFS(szGetLongPathNameA, shortPath, false);
	LogCaller();

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = shortPath;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetLongPathNameA, shortPath, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetLongPathNameA(path, longPath, buflen);
#else
		ret = drv::hookGetLongPathNameA(path, longPath, buflen);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetLongPathNameA(path, longPath, buflen));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);

		LOGWFS("system ret", longPath, true);

#ifdef DISCOVER
		if( gPipeData.discovery != 1 )
		{
#endif
		if( ret )
		{
			if( UnChangePath(longPath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", longPath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(0, shortPath, szGetLongPathNameA, WFSACCESS, true);
#endif
			}
		}
#ifdef DISCOVER
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetLongPathNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetLongPathNameW(LPCWSTR shortPath, LPWSTR longPath, DWORD buflen)
{
	if( gCallSyst || gByPassWFS )
		return apifGetLongPathNameW(shortPath, longPath, buflen);

	GetCaller();
	BEGSERIALIZE(szGetLongPathNameW, hookGetLongPathNameW);
	LOGWFS(szGetLongPathNameW, shortPath, false);
	LogCaller();

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = shortPath;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetLongPathNameW, shortPath, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetLongPathNameW(path, longPath, buflen);
#else
		ret = drv::hookGetLongPathNameW(path, longPath, buflen);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetLongPathNameW(path, longPath, buflen));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);

		LOGWFS("system ret", longPath, true);

#ifdef DISCOVER
		if( gPipeData.discovery != 1 )
		{
#endif
		if( ret )
		{
			if( UnChangePath(longPath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", longPath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(0, shortPath, szGetLongPathNameW, WFSACCESS, true);
#endif
			}
		}
#ifdef DISCOVER
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetLongPathNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetModuleFileNameA(HMODULE hModule, LPSTR fileName, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetModuleFileNameA(hModule, fileName, size);

	GetCaller();
	BEGSERIALIZE(szGetModuleFileNameA, hookGetModuleFileNameA);
	LOGWFS(szGetModuleFileNameA, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifGetModuleFileNameA(hModule, fileName, size);
#else
	DWORD ret = drv::hookGetModuleFileNameA(hModule, fileName, size);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, GetModuleFileNameA(hModule, fileName, size));

	LOGWFS("system ret", fileName, true);

#ifdef DISCOVER
	DWORD hash;
	CHAR  discopth[MAXPATH] = "";
	bool  ignoreIt          = false;

	if( ret && gPipeData.discovery )
	{
		hash = DiscoverIt(0, fileName, szGetModuleFileNameA, WFSACCESS);
		if( fileName ) strcpy(discopth, fileName);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( ret && !ByPassModule() )
	{
		if( UnChangePath(fileName, true, size, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", fileName, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, discopth, szGetModuleFileNameA, WFSACCESS, true);
#endif
		}
	}
#ifdef DISCOVER
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szGetModuleFileNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetModuleFileNameW(HMODULE hModule, LPWSTR fileName, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetModuleFileNameW(hModule, fileName, size);

	GetCaller();
	BEGSERIALIZE(szGetModuleFileNameW, hookGetModuleFileNameW);
	LOGWFS(szGetModuleFileNameW, (LPCWSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifGetModuleFileNameW(hModule, fileName, size);
#else
	DWORD ret = drv::hookGetModuleFileNameW(hModule, fileName, size);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, GetModuleFileNameW(hModule, fileName, size));

	LOGWFS("system ret", fileName, true);

#ifdef DISCOVER
	DWORD hash;
	WCHAR discopth[MAXPATH] = L"";
	bool  ignoreIt          = false;

	if( ret && gPipeData.discovery )
	{
		hash = DiscoverIt(0, fileName, szGetModuleFileNameW, WFSACCESS);
		if( fileName ) wcscpy(discopth, fileName);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( ret && !ByPassModule() )
	{
		if( UnChangePath(fileName, true, size, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", fileName, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, discopth, szGetModuleFileNameW, WFSACCESS, true);
#endif
		}
	}
#ifdef DISCOVER
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szGetModuleFileNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HMODULE __stdcall hookGetModuleHandleA(LPCSTR moduleName)
{
	if( gCallSyst || gByPassWFS )
		return apifGetModuleHandleA(moduleName);

	GetCaller();
	BEGSERIALIZE(szGetModuleHandleA, hookGetModuleHandleA);
	LOGWFS(szGetModuleHandleA, moduleName, false);
	LogCaller();

	HMODULE ret  = NULL;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCSTR  path = moduleName;
	CHAR    newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetModuleHandleA, moduleName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetModuleHandleA(path);
#else
		ret = drv::hookGetModuleHandleA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetModuleHandleA(path));
	}

	LOGERR(ret, err);
	ENDSERIALIZE(szGetModuleHandleA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HMODULE __stdcall hookGetModuleHandleW(LPCWSTR moduleName)
{
	if( gCallSyst || gByPassWFS )
		return apifGetModuleHandleW(moduleName);

	GetCaller();
	BEGSERIALIZE(szGetModuleHandleW, hookGetModuleHandleW);
	LOGWFS(szGetModuleHandleW, moduleName, false);
	LogCaller();

	HMODULE ret  = NULL;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = moduleName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetModuleHandleW, moduleName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetModuleHandleW(path);
#else
		ret = drv::hookGetModuleHandleW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetModuleHandleW(path));
	}

	LOGERR(ret, err);
	ENDSERIALIZE(szGetModuleHandleW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetShortPathNameA(LPCSTR longPath, LPSTR shortPath, DWORD buflen)
{
	if( gCallSyst || gByPassWFS )
		return apifGetShortPathNameA(longPath, shortPath, buflen);

	GetCaller();
	BEGSERIALIZE(szGetShortPathNameA, hookGetShortPathNameA);
	LOGWFS(szGetShortPathNameA, longPath, false);
	LogCaller();

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = longPath;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetShortPathNameA, longPath, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetShortPathNameA(path, shortPath, buflen);
#else
		ret = drv::hookGetShortPathNameA(path, shortPath, buflen);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetShortPathNameA(path, shortPath, buflen));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);

		LOGWFS("system ret", shortPath, true);

#ifdef DISCOVER
		if( gPipeData.discovery != 1 )
		{
#endif
		if( ret )
		{
			if( UnChangePath(shortPath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", shortPath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(0, longPath, szGetShortPathNameA, WFSACCESS, true);
#endif
			}
		}
#ifdef DISCOVER
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetShortPathNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetShortPathNameW(LPCWSTR longPath, LPWSTR shortPath, DWORD buflen)
{
	if( gCallSyst || gByPassWFS )
		return apifGetShortPathNameW(longPath, shortPath, buflen);

	GetCaller();
	BEGSERIALIZE(szGetShortPathNameW, hookGetShortPathNameW);
	LOGWFS(szGetShortPathNameW, longPath, false);
	LogCaller();

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = longPath;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetShortPathNameW, longPath, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetShortPathNameW(path, shortPath, buflen);
#else
		ret = drv::hookGetShortPathNameW(path, shortPath, buflen);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetShortPathNameW(path, shortPath, buflen));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);

		LOGWFS("system ret", shortPath, true);

#ifdef DISCOVER
		if( gPipeData.discovery != 1 )
		{
#endif
		if( ret )
		{
			if( UnChangePath(shortPath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", shortPath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(0, longPath, szGetShortPathNameW, WFSACCESS, true);
#endif
			}
		}
#ifdef DISCOVER
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetShortPathNameW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryA(LPCSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifLoadLibraryA(fileName);

	GetCaller();
	BEGSERIALIZE(szLoadLibraryA, hookLoadLibraryA);
	LOGWFS(szLoadLibraryA, fileName, false);
	LogCaller();

	HINSTANCE ret  = NULL;
	DWORD     err  = ERROR_FILE_NOT_FOUND;
	LPCSTR    path = fileName;
	CHAR      newpath[MAXPATH];
	bool      ignoreIt;

	if( RedirectPath(szLoadLibraryA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLoadLibraryA(path);
#else
		ret = drv::hookLoadLibraryA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LoadLibraryA(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szLoadLibraryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryW(LPCWSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifLoadLibraryW(fileName);

	GetCaller();
	BEGSERIALIZE(szLoadLibraryW, hookLoadLibraryW);
	LOGWFS(szLoadLibraryW, fileName, false);
	LogCaller();

	HINSTANCE ret  = NULL;
	DWORD     err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR   path = fileName;
	WCHAR     newpath[MAXPATH];
	bool      ignoreIt;

	if( RedirectPath(szLoadLibraryW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLoadLibraryW(path);
#else
		ret = drv::hookLoadLibraryW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LoadLibraryW(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szLoadLibraryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryExA(LPCSTR fileName, HANDLE hFile, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifLoadLibraryExA(fileName, hFile, flags);

	GetCaller();
	BEGSERIALIZE(szLoadLibraryExA, hookLoadLibraryExA);
	LOGWFS(szLoadLibraryExA, fileName, false);
	LogCaller();

	HINSTANCE ret  = NULL;
	DWORD     err  = ERROR_FILE_NOT_FOUND;
	LPCSTR    path = fileName;
	CHAR      newpath[MAXPATH];
	bool      ignoreIt;

	if( RedirectPath(szLoadLibraryExA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLoadLibraryExA(path, hFile, flags);
#else
		ret = drv::hookLoadLibraryExA(path, hFile, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LoadLibraryExA(path, hFile, flags));
	}

	LOGRET(ret);
	ENDSERIALIZE(szLoadLibraryExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryExW(LPCWSTR fileName, HANDLE hFile, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifLoadLibraryExW(fileName, hFile, flags);

	GetCaller();
	BEGSERIALIZE(szLoadLibraryExW, hookLoadLibraryExW);
	LOGWFS(szLoadLibraryExW, fileName, false);
	LogCaller();

	HINSTANCE ret  = NULL;
	DWORD     err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR   path = fileName;
	WCHAR     newpath[MAXPATH];
	bool      ignoreIt;

	if( RedirectPath(szLoadLibraryExW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLoadLibraryExW(path, hFile, flags);
#else
		ret = drv::hookLoadLibraryExW(path, hFile, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LoadLibraryExW(path, hFile, flags));
	}

	LOGRET(ret);
	ENDSERIALIZE(szLoadLibraryExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileA(LPCSTR oldFileName, LPCSTR newFileName)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileA(oldFileName, newFileName);

	GetCaller();
	BEGSERIALIZE(szMoveFileA, hookMoveFileA);
	LOGWFS(szMoveFileA, oldFileName, false);
	LOGWFS(" ",         newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileA, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileA, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileA(opath, npath);
#else
		ret = drv::hookMoveFileA(opath, npath);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileA(opath, npath));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileW(LPCWSTR oldFileName, LPCWSTR newFileName)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileW(oldFileName, newFileName);

	GetCaller();
	BEGSERIALIZE(szMoveFileW, hookMoveFileW);
	LOGWFS(szMoveFileW, oldFileName, false);
	LOGWFS(" ",         newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileW, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileW, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileW(opath, npath);
#else
		ret = drv::hookMoveFileW(opath, npath);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileW(opath, npath));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileExA(LPCSTR oldFileName, LPCSTR newFileName, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileExA(oldFileName, newFileName, flags);

	GetCaller();
	BEGSERIALIZE(szMoveFileExA, hookMoveFileExA);
	LOGWFS(szMoveFileExA, oldFileName, false);
	LOGWFS(" ",           newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileExA, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileExA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileExA, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileExA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileExA(opath, npath, flags);
#else
		ret = drv::hookMoveFileExA(opath, npath, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileExA(opath, npath, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileExW(LPCWSTR oldFileName, LPCWSTR newFileName, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileExW(oldFileName, newFileName, flags);

	GetCaller();
	BEGSERIALIZE(szMoveFileExW, hookMoveFileExW);
	LOGWFS(szMoveFileExW, oldFileName, false);
	LOGWFS(" ",           newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileExW, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileExW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileExW, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileExW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileExW(opath, npath, flags);
#else
		ret = drv::hookMoveFileExW(opath, npath, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileExW(opath, npath, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileWithProgressA(LPCSTR oldFileName, LPCSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileWithProgressA(oldFileName, newFileName, progRoutine, data, flags);

	GetCaller();
	BEGSERIALIZE(szMoveFileWithProgressA, hookMoveFileWithProgressA);
	LOGWFS(szMoveFileWithProgressA, oldFileName, false);
	LOGWFS(" ",                     newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileWithProgressA, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileWithProgressA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileWithProgressA, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileWithProgressA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileWithProgressA(opath, npath, progRoutine, data, flags);
#else
		ret = drv::hookMoveFileWithProgressA(opath, npath, progRoutine, data, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileWithProgressA(opath, npath, progRoutine, data, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileWithProgressA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileWithProgressW(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileWithProgressW(oldFileName, newFileName, progRoutine, data, flags);

	GetCaller();
	BEGSERIALIZE(szMoveFileWithProgressW, hookMoveFileWithProgressW);
	LOGWFS(szMoveFileWithProgressW, oldFileName, false);
	LOGWFS(" ",                     newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileWithProgressW, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileWithProgressW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileWithProgressW, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileWithProgressW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileWithProgressW(opath, npath, progRoutine, data, flags);
#else
		ret = drv::hookMoveFileWithProgressW(opath, npath, progRoutine, data, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileWithProgressW(opath, npath, progRoutine, data, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileWithProgressW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HFILE __stdcall hookOpenFile(LPCSTR fileName, OFSTRUCT* ofs, UINT style)
{
	if( gCallSyst || gByPassWFS )
		return apifOpenFile(fileName, ofs, style);

	GetCaller();
	BEGSERIALIZE(szOpenFile, hookOpenFile);
	LOGWFS(szOpenFile, fileName, false);
	LogCaller();

#ifdef _LOGWFS
	{
		CHAR msg[256] = "style:";
		if( (style &  OF_CREATE)    == OF_CREATE    ) strcat(msg, " create");
		if( (style &  OF_DELETE)    == OF_DELETE    ) strcat(msg, " delete");
		if( (style &  OF_PROMPT)    == OF_PROMPT    ) strcat(msg, " prompt");
		if( (style &  OF_READ)      == OF_READ      ) strcat(msg, " read");
		if( (style &  OF_READWRITE) == OF_READWRITE ) strcat(msg, " readwrite");
		if( (style &  OF_WRITE)     == OF_WRITE     ) strcat(msg, " write");
		LOGWFS("", msg, true);
	}
#endif

	HFILE  ret    = HFILE_ERROR;
	DWORD  err    = ERROR_FILE_NOT_FOUND;
	LPCSTR path   = fileName;
	bool   modify = ((style & OF_CREATE)    == OF_CREATE)    ||
					((style & OF_DELETE)    == OF_DELETE)    ||
					((style & OF_PROMPT)    == OF_PROMPT)    ||
					((style & OF_READWRITE) == OF_READWRITE) ||
					((style & OF_WRITE)     == OF_WRITE);
	int    action = modify  ? WFSMODIFY : WFSACCESS;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szOpenFile, fileName, newpath, ignoreIt, false, action) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( modify && !PathExists(path) )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( !oisdir ) // ignore directory access attempts
			{
				CreateDirHierarchy(path, NULL); // redirected directory doesn't exist - do its ancestors exist?

				if( oexists && !IgnorePath(fileName) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					CopyFileA(fileName, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifOpenFile(path, ofs, style);
#else
		ret = drv::hookOpenFile(path, ofs, style);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, OpenFile(path, ofs, style));

		if( ret == HFILE_ERROR )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szOpenFile);
	SetLastError(err);
	return ret;
}
#endif

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryA(LPCSTR pathName)
{
	if( gCallSyst || gByPassWFS )
		return apifRemoveDirectoryA(pathName);

	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryA, hookRemoveDirectoryA);
	LOGWFS(szRemoveDirectoryA, pathName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = pathName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szRemoveDirectoryA, pathName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifRemoveDirectoryA(path);
#else
		ret = drv::hookRemoveDirectoryA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, RemoveDirectoryA(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryW(LPCWSTR pathName)
{
	if( gCallSyst || gByPassWFS )
		return apifRemoveDirectoryW(pathName);

	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryW, hookRemoveDirectoryW);
	LOGWFS(szRemoveDirectoryW, pathName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = pathName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szRemoveDirectoryW, pathName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifRemoveDirectoryW(path);
#else
		ret = drv::hookRemoveDirectoryW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, RemoveDirectoryW(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryW);
	SetLastError(err);
	return ret;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookReplaceFileA(LPCSTR newFileName, LPCSTR oldFileName, LPCSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv)
{
	if( gCallSyst || gByPassWFS )
		return apifReplaceFileA(newFileName, oldFileName, bakFileName, flags, exclude, resv);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szReplaceFileA, hookReplaceFileA);
	LOGWFS(szReplaceFileA, newFileName, false);
	LOGWFS(" ",            oldFileName, false);
	LOGWFS(" ",            bakFileName, false);
	LogCaller();

#ifdef _LOGWFS
	CHAR exeName[MAXPATH];
	GetModuleFileNameA(NULL, exeName,  SIZEOF(exeName));
	astring msg = astring(exeName) + " is attempting a ReplaceFile call that " DLLNAMEA " is not yet equipped to properly redirect.";
	MessageBoxA(NULL, msg.c_str(), DLLNAMEA " Runtime Warning", MB_OK);
#endif

	BOOL  ret = apifReplaceFileA(newFileName, oldFileName, bakFileName, flags, exclude, resv);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szReplaceFileA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookReplaceFileW(LPCWSTR newFileName, LPCWSTR oldFileName, LPCWSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv)
{
	if( gCallSyst || gByPassWFS )
		return apifReplaceFileW(newFileName, oldFileName, bakFileName, flags, exclude, resv);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szReplaceFileW, hookReplaceFileW);
	LOGWFS(szReplaceFileW, newFileName, false);
	LOGWFS(" ",            oldFileName, false);
	LOGWFS(" ",            bakFileName, false);
	LogCaller();

#ifdef _LOGWFS
	CHAR exeName[MAXPATH];
	GetModuleFileNameA(NULL, exeName,  SIZEOF(exeName));
	astring msg = astring(exeName) + " is attempting a ReplaceFile call that " DLLNAMEA " is not yet equipped to properly redirect.";
	MessageBoxA(NULL, msg.c_str(), DLLNAMEA " Runtime Warning", MB_OK);
#endif

	BOOL  ret = apifReplaceFileW(newFileName, oldFileName, bakFileName, flags, exclude, resv);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szReplaceFileW);
	SetLastError(err);
	return ret;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookSearchPathA(LPCSTR path, LPCSTR fileName, LPCSTR ext, DWORD buflen, LPSTR buffer, LPSTR* filePart)
{
	if( gCallSyst || gByPassWFS )
		return apifSearchPathA(path, fileName, ext, buflen, buffer, filePart);

	GetCaller();
	BEGSERIALIZE(szSearchPathA, hookSearchPathA);
	LOGWFS(szSearchPathA, path, false);
	LOGWFS(" ", fileName, false);
	LOGWFS(" ", ext,      false);
	LogCaller();

	DWORD  ret  = 0;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR srch = path;
	LPCSTR file = fileName;
	CHAR   newpath[MAXPATH], newfile[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szSearchPathA, path, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		srch = newpath;
	}

	if( RedirectPath(szSearchPathA, fileName, newfile, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing file *****", newfile, true);
		file = newfile;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSearchPathA(srch, file, ext, buflen, buffer, filePart);
#else
		ret = drv::hookSearchPathA(srch, file, ext, buflen, buffer, filePart);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SearchPathA(srch, file, ext, buflen, buffer, filePart));

		if( ret && UnChangePath(buffer, false, buflen, ret) )
		{
			if( filePart )
			{
				CHAR drv[MAXPATH], dir[MAXPATH];
				_splitpath(buffer, drv, dir, NULL, NULL);
				*filePart = buffer + strlen(drv) + strlen(dir);
			}
		}
	}

	LOGERR(ret,  err);
	ENDSERIALIZE(szSearchPathA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookSearchPathW(LPCWSTR path, LPCWSTR fileName, LPCWSTR ext, DWORD buflen, LPWSTR buffer, LPWSTR* filePart)
{
	if( gCallSyst || gByPassWFS )
		return apifSearchPathW(path, fileName, ext, buflen, buffer, filePart);

	GetCaller();
	BEGSERIALIZE(szSearchPathW, hookSearchPathW);
	LOGWFS(szSearchPathW, path, false);
	LOGWFS(" ", fileName, false);
	LOGWFS(" ", ext,      false);
	LogCaller();

	DWORD   ret  = 0;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR srch = path;
	LPCWSTR file = fileName;
	WCHAR   newpath[MAXPATH], newfile[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szSearchPathW, path, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		srch = newpath;
	}

	if( RedirectPath(szSearchPathW, fileName, newfile, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing file *****", newfile, true);
		file = newfile;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSearchPathW(srch, file, ext, buflen, buffer, filePart);
#else
		ret = drv::hookSearchPathW(srch, file, ext, buflen, buffer, filePart);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SearchPathW(srch, file, ext, buflen, buffer, filePart));

		if( ret && UnChangePath(buffer, false, buflen, ret) )
		{
			if( filePart )
			{
				WCHAR drv[MAXPATH], dir[MAXPATH];
				_wsplitpath(buffer, drv, dir, NULL, NULL);
				*filePart = buffer + wcslen(drv) + wcslen(dir);
			}
		}
	}

	LOGERR(ret,  err);
	ENDSERIALIZE(szSearchPathW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetCurrentDirectoryA(LPCSTR pathName)
{
	if( gCallSyst || gByPassWFS )
		return apifSetCurrentDirectoryA(pathName);

	GetCaller();
	BEGSERIALIZE(szSetCurrentDirectoryA, hookSetCurrentDirectoryA);
	LOGWFS(szSetCurrentDirectoryA, pathName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = pathName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szSetCurrentDirectoryA, pathName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetCurrentDirectoryA(path);
#else
		ret = drv::hookSetCurrentDirectoryA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetCurrentDirectoryA(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetCurrentDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetCurrentDirectoryW(LPCWSTR pathName)
{
	if( gCallSyst || gByPassWFS )
		return apifSetCurrentDirectoryW(pathName);

	GetCaller();
	BEGSERIALIZE(szSetCurrentDirectoryW, hookSetCurrentDirectoryW);
	LOGWFS(szSetCurrentDirectoryW, pathName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = pathName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szSetCurrentDirectoryW, pathName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetCurrentDirectoryW(path);
#else
		ret = drv::hookSetCurrentDirectoryW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetCurrentDirectoryW(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetCurrentDirectoryW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileAttributesA(LPCSTR fileName, DWORD fileAttrs)
{
	if( gCallSyst || gByPassWFS )
		return apifSetFileAttributesA(fileName, fileAttrs);

	GetCaller();
	BEGSERIALIZE(szSetFileAttributesA, hookSetFileAttributesA);
	LOGWFS(szSetFileAttributesA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szSetFileAttributesA, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetFileAttributesA(path, fileAttrs);
#else
		ret = drv::hookSetFileAttributesA(path, fileAttrs);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetFileAttributesA(path, fileAttrs));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileAttributesA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileAttributesW(LPCWSTR fileName, DWORD fileAttrs)
{
	if( gCallSyst || gByPassWFS )
		return apifSetFileAttributesW(fileName, fileAttrs);

	GetCaller();
	BEGSERIALIZE(szSetFileAttributesW, hookSetFileAttributesW);
	LOGWFS(szSetFileAttributesW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szSetFileAttributesW, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetFileAttributesW(path, fileAttrs);
#else
		ret = drv::hookSetFileAttributesW(path, fileAttrs);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetFileAttributesW(path, fileAttrs));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileAttributesW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileSecurityA(LPCSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd)
{
	if( gCallSyst || gByPassWFS )
		return apifSetFileSecurityA(fileName, si, sd);

	GetCaller();
	BEGSERIALIZE(szSetFileSecurityA, hookSetFileSecurityA);
	LOGWFS(szSetFileSecurityA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szSetFileSecurityA, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetFileSecurityA(path, si, sd);
#else
		ret = drv::hookSetFileSecurityA(path, si, sd);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetFileSecurityA(path, si, sd));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileSecurityA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileSecurityW(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd)
{
	if( gCallSyst || gByPassWFS )
		return apifSetFileSecurityW(fileName, si, sd);

	GetCaller();
	BEGSERIALIZE(szSetFileSecurityW, hookSetFileSecurityW);
	LOGWFS(szSetFileSecurityW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szSetFileSecurityW, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetFileSecurityW(path, si, sd);
#else
		ret = drv::hookSetFileSecurityW(path, si, sd);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetFileSecurityW(path, si, sd));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileSecurityW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifndef _USENTDLL2
#ifdef REDIRPRF
/*#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPCSTR GetProfilePath(LPCSTR iniFile, LPSTR path)
{
	CHAR drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];

	if( iniFile )
		_splitpath(iniFile, drv, dir, fnm, ext);

//	if( !iniFile || !(*drv) || !(*dir) || !(*fnm) || !(*ext) )
	if( !iniFile || !(*drv) || !(*dir) || !(*fnm) )
	{
		ByPassWFSBeg();
		GetCurrentDirectoryA(MAXPATH, path);
		ByPassWFSEnd();

		if( iniFile )
		{
			strcat(path, "\\");
			strcat(path, iniFile);
		}
		else
			strcat(path, "\\win.ini");

		bool exists = PathExists(path);

		if( !exists )
		{
			ByPassWFSBeg();
			GetWindowsDirectoryA(path, MAXPATH);
			ByPassWFSEnd();

			if( iniFile )
			{
				strcat(path, "\\");
				strcat(path, iniFile);
			}
			else
				strcat(path, "\\win.ini");
		}

		return path;
	}
	else
		strcpy(path, iniFile);

	return iniFile;
}
#endif

// ----------------------------------------------------------------------------
LPCWSTR GetProfilePath(LPCWSTR iniFile, LPWSTR path)
{
	WCHAR drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];

	if( iniFile )
		_wsplitpath(iniFile, drv, dir, fnm, ext);

//	if( !iniFile || !(*drv) || !(*dir) || !(*fnm) || !(*ext) )
	if( !iniFile || !(*drv) || !(*dir) || !(*fnm) )
	{
		ByPassWFSBeg();
		ntGetCurrentDirectoryW(MAXPATH, path);
		ByPassWFSEnd();

		if( iniFile )
		{
			wcscat(path, L"\\");
			wcscat(path, iniFile);
		}
		else
			wcscat(path, L"\\win.ini");

		bool exists = PathExists(path);

		if( !exists )
		{
			ByPassWFSBeg();
			ntGetWindowsDirectoryW(path, MAXPATH);
			ByPassWFSEnd();

			if( iniFile )
			{
				wcscat(path, L"\\");
				wcscat(path, iniFile);
			}
			else
				wcscat(path, L"\\win.ini");
		}

		return path;
	}
	else
		wcscpy(path, iniFile);

	return iniFile;
}*/
/*
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool RedirectIniPath(LPCSTR func, LPCSTR sect, LPCSTR key, LPCSTR iniFile, bool write, LPSTR iniPath, LPSTR newpath, bool& ignore, LPCSTR& path)
{
	#ifdef _LOGWFS
	{
		CHAR    spac[64];
		strcpy (spac, func);
		_strset(spac, ' ' );
		LOGWFS (func, sect    ? sect    : "<null>", false);
		LOGWFS (spac, key     ? key     : "<null>", false);
		LOGWFS (spac, iniFile ? iniFile : "<null>", false);
		LogCaller();
	}
	#endif

	bool redir = false;
	ignore     = false;
	path       = iniFile;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
		hash = DiscoverIt(0, path, func, write ? WFSMODIFY : WFSACCESS);

	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		LPCSTR opath = path = GetProfilePath(iniFile, iniPath);
		redir = ValidatePath(path, newpath, false, write);

		if( redir )
		{
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, func, write ? WFSMODIFY : WFSACCESS, true);
#endif
			path = newpath;

			if( write && !PathExists(path) )
			{
				CreateDirHierarchy(path, NULL); // redirected directory doesn't exist - do its ancestors exist?

				if( PathExists(opath) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					CopyFileA(opath, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
		else
		{
			if( path   && IgnorePath(path) )
				ignore =  true;
		}
	}
#ifdef DISCOVER
	}
#endif

	return redir;
}
#endif

// ----------------------------------------------------------------------------
bool RedirectIniPath(LPCSTR func, LPCWSTR sect, LPCWSTR key, LPCWSTR iniFile, bool write, LPWSTR iniPath, LPWSTR newpath, bool& ignore, LPCWSTR& path)
{
	#ifdef _LOGWFS
	{
		WCHAR   spac[64];
		wcscpy (spac, CharToWChar(func).c_str());
		_wcsset(spac, ' ' );
		LOGWFS (func, sect    ? sect    : L"<null>", false);
		LOGWFS (spac, key     ? key     : L"<null>", false);
		LOGWFS (spac, iniFile ? iniFile : L"<null>", false);
		LogCaller();
	}
	#endif

	bool redir = false;
	ignore     = false;
	path       = iniFile;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
		hash = DiscoverIt(0, path, func, write ? WFSMODIFY : WFSACCESS);

	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		LPCWSTR opath = path = GetProfilePath(iniFile, iniPath);
		redir = ValidatePath(path, newpath, false, write);

		if( redir )
		{
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, func, write ? WFSMODIFY : WFSACCESS, true);
#endif
			path = newpath;

			if( write && !PathExists(path) )
			{
				CreateDirHierarchy(path, NULL); // redirected directory doesn't exist - do its ancestors exist?

				if( PathExists(opath) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					ntCopyFileW(opath, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
		else
		{
			if( path   && IgnorePath(path) )
				ignore =  true;
		}
	}
#ifdef DISCOVER
	}
#endif

	return redir;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT __stdcall hookGetPrivateProfileIntA(LPCSTR sect, LPCSTR key, INT def, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileIntA(sect, key, def, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileIntA, hookGetPrivateProfileIntA);

	UINT   ret  = def;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileIntA, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileIntA(sect, key, def, path);
#else
		ret = drv::hookGetPrivateProfileIntA(sect, key, def, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileIntA(sect, key, def, path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileIntA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookGetPrivateProfileIntW(LPCWSTR sect, LPCWSTR key, INT def, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileIntW(sect, key, def, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileIntW, hookGetPrivateProfileIntW);

	UINT    ret  = def;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileIntW, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileIntW(sect, key, def, path);
#else
		ret = drv::hookGetPrivateProfileIntW(sect, key, def, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileIntW(sect, key, def, path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileIntW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileSectionA(LPCSTR sect, LPSTR str, DWORD size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileSectionA(sect, str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionA, hookGetPrivateProfileSectionA);

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileSectionA, sect, NULL, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionA(sect, str, size, path);
#else
		ret = drv::hookGetPrivateProfileSectionA(sect, str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileSectionA(sect, str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileSectionA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileSectionW(LPCWSTR sect, LPWSTR str, DWORD size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileSectionW(sect, str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionW, hookGetPrivateProfileSectionW);

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileSectionW, sect, NULL, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionW(sect, str, size, path);
#else
		ret = drv::hookGetPrivateProfileSectionW(sect, str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileSectionW(sect, str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileSectionW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileSectionNamesA(LPSTR str, DWORD size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileSectionNamesA(str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionNamesA, hookGetPrivateProfileSectionNamesA);

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileSectionNamesA, NULL, NULL, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionNamesA(str, size, path);
#else
		ret = drv::hookGetPrivateProfileSectionNamesA(str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileSectionNamesA(str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileSectionNamesA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileSectionNamesW(LPWSTR str, DWORD size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileSectionNamesW(str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionNamesW, hookGetPrivateProfileSectionNamesW);

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileSectionNamesW, NULL, NULL, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionNamesW(str, size, path);
#else
		ret = drv::hookGetPrivateProfileSectionNamesW(str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileSectionNamesW(str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileSectionNamesW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileStringA(LPCSTR sect, LPCSTR key, LPCSTR def, LPSTR str, DWORD size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileStringA(sect, key, def, str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStringA, hookGetPrivateProfileStringA);

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileStringA, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileStringA(sect, key, def, str, size, path);
#else
		ret = drv::hookGetPrivateProfileStringA(sect, key, def, str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileStringA(sect, key, def, str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileStringA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileStringW(sect, key, def, str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStringW, hookGetPrivateProfileStringW);

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileStringW, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileStringW(sect, key, def, str, size, path);
#else
		ret = drv::hookGetPrivateProfileStringW(sect, key, def, str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileStringW(sect, key, def, str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileStringW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetPrivateProfileStructA(LPCSTR sect, LPCSTR key, VOID* pStruct, UINT size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileStructA(sect, key, pStruct, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStructA, hookGetPrivateProfileStructA);

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileStructA, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileStructA(sect, key, pStruct, size, path);
#else
		ret = drv::hookGetPrivateProfileStructA(sect, key, pStruct, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileStructA(sect, key, pStruct, size, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileStructA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetPrivateProfileStructW(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileStructW(sect, key, pStruct, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStructW, hookGetPrivateProfileStructW);

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileStructW, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileStructW(sect, key, pStruct, size, path);
#else
		ret = drv::hookGetPrivateProfileStructW(sect, key, pStruct, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileStructW(sect, key, pStruct, size, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileStructW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileSectionA(LPCSTR sect, LPCSTR str, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileSectionA(sect, str, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileSectionA, hookWritePrivateProfileSectionA);

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileSectionA, sect, NULL, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileSectionA(sect, str, path);
#else
		ret = drv::hookWritePrivateProfileSectionA(sect, str, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileSectionA(sect, str, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileSectionA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileSectionW(LPCWSTR sect, LPCWSTR str, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileSectionW(sect, str, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileSectionW, hookWritePrivateProfileSectionW);

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileSectionW, sect, NULL, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileSectionW(sect, str, path);
#else
		ret = drv::hookWritePrivateProfileSectionW(sect, str, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileSectionW(sect, str, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileSectionW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileStringA(LPCSTR sect, LPCSTR key, LPCSTR str, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileStringA(sect, key, str, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStringA, hookWritePrivateProfileStringA);

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileStringA, sect, key, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileStringA(sect, key, str, path);
#else
		ret = drv::hookWritePrivateProfileStringA(sect, key, str, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileStringA(sect, key, str, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStringA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR str, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileStringW(sect, key, str, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStringW, hookWritePrivateProfileStringW);

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileStringW, sect, key, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileStringW(sect, key, str, path);
#else
		ret = drv::hookWritePrivateProfileStringW(sect, key, str, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileStringW(sect, key, str, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStringW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileStructA(LPCSTR sect, LPCSTR key, VOID* pStruct, UINT size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileStructA(sect, key, pStruct, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStructA, hookWritePrivateProfileStructA);

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileStructA, sect, key, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileStructA(sect, key, pStruct, size, path);
#else
		ret = drv::hookWritePrivateProfileStructA(sect, key, pStruct, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileStructA(sect, key, pStruct, size, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStructA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileStructW(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileStructW(sect, key, pStruct, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStructW, hookWritePrivateProfileStructW);

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileStructW, sect, key, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileStructW(sect, key, pStruct, size, path);
#else
		ret = drv::hookWritePrivateProfileStructW(sect, key, pStruct, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileStructW(sect, key, pStruct, size, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStructW);
	SetLastError(err);
	return ret;
}
/*
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPSTR GetWinIniPath(LPSTR iniPath)
{
	ByPassWFSBeg();
	GetWindowsDirectoryA(iniPath, MAXPATH);
	ByPassWFSEnd();
	strcat(iniPath, "\\win.ini");
	return iniPath;
}
#endif

// ----------------------------------------------------------------------------
LPWSTR GetWinIniPath(LPWSTR iniPath)
{
	ByPassWFSBeg();
	ntGetWindowsDirectoryW(iniPath, MAXPATH);
	ByPassWFSEnd();
	wcscat(iniPath, L"\\win.ini");
	return iniPath;
}*/

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT __stdcall hookGetProfileIntA(LPCSTR sect, LPCSTR key, INT def)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileIntA(sect, key, def);

	GetCaller();
	BEGSERIALIZE(szGetProfileIntA, hookGetProfileIntA);
	LOGWFS(szGetProfileIntA, sect ? sect : "<null>", false);
	LOGWFS(" ",              key  ? key  : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	UINT  ret  = GetPrivateProfileIntA(sect, key, def, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileIntA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookGetProfileIntW(LPCWSTR sect, LPCWSTR key, INT def)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileIntW(sect, key, def);

	GetCaller();
	BEGSERIALIZE(szGetProfileIntW, hookGetProfileIntW);
	LOGWFS(szGetProfileIntW, sect ? sect : L"<null>", false);
	LOGWFS(" ",              key  ? key  : L"<null>", false);
	LogCaller();


	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	UINT  ret  = ntGetPrivateProfileIntW(sect, key, def, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileIntW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetProfileSectionA(LPCSTR sect, LPSTR str, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileSectionA(sect, str, size);

	GetCaller();
	BEGSERIALIZE(szGetProfileSectionA, hookGetProfileSectionA);
	LOGWFS(szGetProfileSectionA, sect ? sect : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	DWORD ret  = GetPrivateProfileSectionA(sect, str, size, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileSectionA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetProfileSectionW(LPCWSTR sect, LPWSTR str, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileSectionW(sect, str, size);

	GetCaller();
	BEGSERIALIZE(szGetProfileSectionW, hookGetProfileSectionW);
	LOGWFS(szGetProfileSectionW, sect ? sect : L"<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	DWORD ret  = ntGetPrivateProfileSectionW(sect, str, size, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileSectionW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetProfileStringA(LPCSTR sect, LPCSTR key, LPCSTR def, LPSTR str, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileStringA(sect, key, def, str, size);

	GetCaller();
	BEGSERIALIZE(szGetProfileStringA, hookGetProfileStringA);
	LOGWFS(szGetProfileStringA, sect ? sect : "<null>", false);
	LOGWFS(" ",                 key  ? key  : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	DWORD ret  = GetPrivateProfileStringA(sect, key, def, str, size, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileStringA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileStringW(sect, key, def, str, size);

	GetCaller();
	BEGSERIALIZE(szGetProfileStringW, hookGetProfileStringW);
	LOGWFS(szGetProfileStringW, sect ? sect : L"<null>", false);
	LOGWFS(" ",                 key  ? key  : L"<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	DWORD ret  = ntGetPrivateProfileStringW(sect, key, def, str, size, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileStringW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteProfileSectionA(LPCSTR sect, LPCSTR str)
{
	if( gCallSyst || gByPassWFS )
		return apifWriteProfileSectionA(sect, str);

	GetCaller();
	BEGSERIALIZE(szWriteProfileSectionA, hookWriteProfileSectionA);
	LOGWFS(szWriteProfileSectionA, sect ? sect : "<null>", false);
	LOGWFS(" ",                    str  ? str  : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	BOOL  ret  = WritePrivateProfileSectionA(sect, str, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szWriteProfileSectionA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteProfileSectionW(LPCWSTR sect, LPCWSTR str)
{
	if( gCallSyst || gByPassWFS )
		return apifWriteProfileSectionW(sect, str);

	GetCaller();
	BEGSERIALIZE(szWriteProfileSectionW, hookWriteProfileSectionW);
	LOGWFS(szWriteProfileSectionW, sect ? sect : L"<null>", false);
	LOGWFS(" ",                    str  ? str  : L"<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	BOOL  ret  = ntWritePrivateProfileSectionW(sect, str, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szWriteProfileSectionW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteProfileStringA(LPCSTR sect, LPCSTR key, LPCSTR str)
{
	if( gCallSyst || gByPassWFS )
		return apifWriteProfileStringA(sect, key, str);

	GetCaller();
	BEGSERIALIZE(szWriteProfileStringA, hookWriteProfileStringA);
	LOGWFS(szWriteProfileStringA, sect ? sect : "<null>", false);
	LOGWFS(" ",                   key  ? key  : "<null>", false);
	LOGWFS(" ",                   str  ? str  : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	BOOL  ret  = WritePrivateProfileStringA(sect, key, str, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szWriteProfileStringA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR str)
{
	if( gCallSyst || gByPassWFS )
		return apifWriteProfileStringW(sect, key, str);

	GetCaller();
	BEGSERIALIZE(szWriteProfileStringW, hookWriteProfileStringW);
	LOGWFS(szWriteProfileStringW, sect ? sect : L"<null>", false);
	LOGWFS(" ",                   key  ? key  : L"<null>", false);
	LOGWFS(" ",                   str  ? str  : L"<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	BOOL  ret  = ntWritePrivateProfileStringW(sect, key, str, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szWriteProfileStringW);
	SetLastError(err);
	return ret;
}
#endif // REDIRPRF
#endif // _USENTDLL2

#ifdef WFSNOTIFY
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationA(LPCSTR pathName, BOOL watchTree, DWORD filter)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstChangeNotificationA(pathName, watchTree, filter);

	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationA, hookFindFirstChangeNotificationA);
	LOGWFS(szFindFirstChangeNotificationA, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	HANDLE ret = apifFindFirstChangeNotificationA(pathName, watchTree, filter);
#else
	HANDLE ret = drv::hookFindFirstChangeNotificationA(pathName, watchTree, filter);
#endif
	DWORD  err = GetLastError();
	ByPassWFSEnd();*/
	HANDLE     ret;
	DWORD           err;
	WFSAPICALL(ret, err, FindFirstChangeNotificationA(pathName, watchTree, filter));

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationW(LPCWSTR pathName, BOOL watchTree, DWORD filter)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstChangeNotificationW(pathName, watchTree, filter);

	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationW, hookFindFirstChangeNotificationW);
	LOGWFS(szFindFirstChangeNotificationW, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	HANDLE ret = apifFindFirstChangeNotificationW(pathName, watchTree, filter);
#else
	HANDLE ret = drv::hookFindFirstChangeNotificationW(pathName, watchTree, filter);
#endif
	DWORD  err = GetLastError();
	ByPassWFSEnd();*/
	HANDLE     ret;
	DWORD           err;
	WFSAPICALL(ret, err, FindFirstChangeNotificationW(pathName, watchTree, filter));

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookFindNextChangeNotification(HANDLE hHandle)
{
	if( gCallSyst || gByPassWFS )
		return apifFindNextChangeNotification(hHandle);

	GetCaller();
	BEGSERIALIZE(szFindNextChangeNotification, hookFindNextChangeNotification);
	LOGWFS(szFindNextChangeNotification, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifFindNextChangeNotification(hHandle);
#else
	BOOL  ret = drv::hookFindNextChangeNotification(hHandle);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, FindNextChangeNotification(hHandle));

	LOGRET(ret);
	ENDSERIALIZE(szFindNextChangeNotification);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookFindCloseChangeNotification(HANDLE hHandle)
{
	if( gCallSyst || gByPassWFS )
		return apifFindCloseChangeNotification(hHandle);

	GetCaller();
	BEGSERIALIZE(szFindCloseChangeNotification, hookFindCloseChangeNotification);
	LOGWFS(szFindCloseChangeNotification, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifFindCloseChangeNotification(hHandle);
#else
	BOOL  ret = drv::hookFindCloseChangeNotification(hHandle);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, FindCloseChangeNotification(hHandle));

	LOGRET(ret);
	ENDSERIALIZE(szFindCloseChangeNotification);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookMsgWaitForMultipleObjects(DWORD count, LPHANDLE pHandles, BOOL waitAll, DWORD msecs, DWORD wakeMask)
{
	if( gCallSyst || gByPassWFS )
		return apifMsgWaitForMultipleObjects(count, pHandles, waitAll, msecs, wakeMask);

	GetCaller();
	BEGSERIALIZE(szMsgWaitForMultipleObjects, hookMsgWaitForMultipleObjects);
	LOGWFS(szMsgWaitForMultipleObjects, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifMsgWaitForMultipleObjects(count, pHandles, waitAll, msecs, wakeMask);
#else
	DWORD ret = drv::hookMsgWaitForMultipleObjects(count, pHandles, waitAll, msecs, wakeMask);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, MsgWaitForMultipleObjects(count, pHandles, waitAll, msecs, wakeMask));

	LOGRET(ret);
	ENDSERIALIZE(szMsgWaitForMultipleObjects);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookMsgWaitForMultipleObjectsEx(DWORD count, LPHANDLE pHandles, DWORD msecs, DWORD wakeMask, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMsgWaitForMultipleObjectsEx(count, pHandles, msecs, wakeMask, flags);

	GetCaller();
	BEGSERIALIZE(szMsgWaitForMultipleObjectsEx, hookMsgWaitForMultipleObjectsEx);
	LOGWFS(szMsgWaitForMultipleObjectsEx, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifMsgWaitForMultipleObjectsEx(count, pHandles, msecs, wakeMask, flags);
#else
	DWORD ret = drv::hookMsgWaitForMultipleObjectsEx(count, pHandles, msecs, wakeMask, flags);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, MsgWaitForMultipleObjectsEx(count, pHandles, msecs, wakeMask, flags));

	LOGRET(ret);
	ENDSERIALIZE(szMsgWaitForMultipleObjectsEx);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookSignalObjectAndWait(HANDLE hSignal, HANDLE hWaitOn, DWORD msecs, BOOL alert)
{
	if( gCallSyst || gByPassWFS )
		return apifSignalObjectAndWait(hSignal, hWaitOn, msecs, alert);

	GetCaller();
	BEGSERIALIZE(szSignalObjectAndWait, hookSignalObjectAndWait);
	LOGWFS(szSignalObjectAndWait, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifSignalObjectAndWait(hSignal, hWaitOn, msecs, alert);
#else
	DWORD ret = drv::hookSignalObjectAndWait(hSignal, hWaitOn, msecs, alert);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, SignalObjectAndWait(hSignal, hWaitOn, msecs, alert));

	LOGRET(ret);
	ENDSERIALIZE(szSignalObjectAndWait);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookWaitForMultipleObjects(DWORD count, CONST HANDLE *pHandles, BOOL waitAll, DWORD msecs)
{
	if( gCallSyst || gByPassWFS )
		return apifWaitForMultipleObjects(count, pHandles, waitAll, msecs);

	GetCaller();
	BEGSERIALIZE(szWaitForMultipleObjects, hookWaitForMultipleObjects);
	LOGWFS(szWaitForMultipleObjects, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifWaitForMultipleObjects(count, pHandles, waitAll, msecs);
#else
	DWORD ret = drv::hookWaitForMultipleObjects(count, pHandles, waitAll, msecs);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, WaitForMultipleObjects(count, pHandles, waitAll, msecs));

	LOGRET(ret);
	ENDSERIALIZE(szWaitForMultipleObjects);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookWaitForMultipleObjectsEx(DWORD count, CONST HANDLE *pHandles, BOOL waitAll, DWORD msecs, BOOL alert)
{
	if( gCallSyst || gByPassWFS )
		return apifWaitForMultipleObjectsEx(count, pHandles, waitAll, msecs, alert);

	GetCaller();
	BEGSERIALIZE(szWaitForMultipleObjectsEx, hookWaitForMultipleObjectsEx);
	LOGWFS(szWaitForMultipleObjectsEx, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifWaitForMultipleObjectsEx(count, pHandles, waitAll, msecs, alert);
#else
	DWORD ret = drv::hookWaitForMultipleObjectsEx(count, pHandles, waitAll, msecs, alert);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, WaitForMultipleObjectsEx(count, pHandles, waitAll, msecs, alert));

	LOGRET(ret);
	ENDSERIALIZE(szWaitForMultipleObjectsEx);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookWaitForSingleObject(HANDLE hHandle, DWORD msecs)
{
	if( gCallSyst || gByPassWFS )
		return apifWaitForSingleObject(hHandle, msecs);

	GetCaller();
	BEGSERIALIZE(szWaitForSingleObject, hookWaitForSingleObject);
	LOGWFS(szWaitForSingleObject, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifWaitForSingleObject(hHandle, msecs);
#else
	DWORD ret = drv::hookWaitForSingleObject(hHandle, msecs);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, WaitForSingleObject(hHandle, msecs));

	LOGRET(ret);
	ENDSERIALIZE(szWaitForSingleObject);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD __stdcall hookWaitForSingleObjectEx(HANDLE hHandle, DWORD msecs, BOOL alert)
{
	if( gCallSyst || gByPassWFS )
		return apifWaitForSingleObjectEx(hHandle, msecs, alert);

	GetCaller();
	BEGSERIALIZE(szWaitForSingleObjectEx, hookWaitForSingleObjectEx);
	LOGWFS(szWaitForSingleObjectEx, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifWaitForSingleObjectEx(hHandle, msecs, alert);
#else
	DWORD ret = drv::hookWaitForSingleObjectEx(hHandle, msecs, alert);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, WaitForSingleObjectEx(hHandle, msecs, alert));

	LOGRET(ret);
	ENDSERIALIZE(szWaitForSingleObjectEx);
	SetLastError(err);
	return ret;
}
#endif // WFSNOTIFY

#ifdef _TGTVista
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryTransactedA(LPCSTR tmpltDir, LPCSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryTransactedA(tmpltDir, pathName, sa, hTransaction);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryTransactedA, hookCreateDirectoryTransactedA);
	LOGWFS(szCreateDirectoryTransactedA, pathName, false);
	LogCaller();

	LPCSTR path             = pathName;
	CHAR   newpath[MAXPATH] = "";
	bool   ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryTransactedA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryTransactedA, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryTransactedA(tmpltDir, path, sa, hTransaction);
#else
	BOOL  ret = drv::hookCreateDirectoryTransactedA(tmpltDir, path, sa, hTransaction);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryTransactedA(tmpltDir, path, sa, hTransaction));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryTransactedA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryTransactedW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryTransactedW(tmpltDir, pathName, sa, hTransaction);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryTransactedW, hookCreateDirectoryTransactedW);
	LOGWFS(szCreateDirectoryTransactedW, pathName, false);
	LogCaller();

	LPCWSTR path             = pathName;
	WCHAR   newpath[MAXPATH] = L"";
	bool    ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryTransactedW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryTransactedW, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryTransactedW(tmpltDir, path, sa, hTransaction);
#else
	BOOL  ret = drv::hookCreateDirectoryTransactedW(tmpltDir, path, sa, hTransaction);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryTransactedW(tmpltDir, path, sa, hTransaction));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryTransactedW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryTransactedA(LPCSTR pathName, HANDLE hTransaction)
{
	if( gCallSyst || gByPassWFS )
		return apifRemoveDirectoryTransactedA(pathName, hTransaction);

	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryTransactedA, hookRemoveDirectoryTransactedA);
	LOGWFS(szRemoveDirectoryTransactedA, pathName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = pathName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szRemoveDirectoryTransactedA, pathName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifRemoveDirectoryTransactedA(path, hTransaction);
#else
		ret = drv::hookRemoveDirectoryTransactedA(path, hTransaction);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, RemoveDirectoryTransactedA(path, hTransaction));
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryTransactedA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryTransactedW(LPCWSTR pathName, HANDLE hTransaction)
{
	if( gCallSyst || gByPassWFS )
		return apifRemoveDirectoryTransactedW(pathName, hTransaction);

	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryTransactedW, hookRemoveDirectoryTransactedW);
	LOGWFS(szRemoveDirectoryTransactedW, pathName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = pathName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szRemoveDirectoryTransactedW, pathName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifRemoveDirectoryTransactedW(path, hTransaction);
#else
		ret = drv::hookRemoveDirectoryTransactedW(path, hTransaction);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, RemoveDirectoryTransactedW(path, hTransaction));
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryTransactedW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileNameW(LPCWSTR fileName, DWORD flags, DWORD* strLength, WCHAR* linkName)
{
//	if( gCallSyst || gByPassWFS )
//		return apifFindFirstFileNameW(fileName, flags, strLength, linkName);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileNameW, hookFindFirstFileNameW);
	LOGWFS(szFindFirstFileNameW, fileName, false);
	LogCaller();

	return apifFindFirstFileNameW(fileName, flags, strLength, linkName);
}

#endif // _TGTVista

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HHOOK __stdcall hookSetWindowsHookExA(int type, HOOKPROC hookProc, HINSTANCE hModule, DWORD tid)
{
	if( gCallSyst || gByPassWFS )
		return apifSetWindowsHookExA(type, hookProc, hModule, tid);

	// NOTE: not redirecting anything, just logging and bypassing lower-level redirection
	//       so that the passed in hModule is not "unredirected"

	GetCaller();
	BEGSERIALIZE(szSetWindowsHookExA, hookSetWindowsHookExA);
	LOGWFS(szSetWindowsHookExA, (LPCSTR)NULL, false);
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
		DiscoverIt(0, (LPCSTR)NULL, szSetWindowsHookExA, WFSACCESS);
#endif

	ByPassWFSBeg();
	HHOOK  ret = apifSetWindowsHookExA(type, hookProc, hModule, tid);
	DWORD  err = GetLastError();
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szSetWindowsHookExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HHOOK __stdcall hookSetWindowsHookExW(int type, HOOKPROC hookProc, HINSTANCE hModule, DWORD tid)
{
	if( gCallSyst || gByPassWFS )
		return apifSetWindowsHookExW(type, hookProc, hModule, tid);

	// NOTE: not redirecting anything, just logging and bypassing lower-level redirection
	//       so that the passed in hModule is not "unredirected"

	GetCaller();
	BEGSERIALIZE(szSetWindowsHookExW, hookSetWindowsHookExW);
	LOGWFS(szSetWindowsHookExW, (LPCSTR)NULL, false);
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
		DiscoverIt(0, (LPCSTR)NULL, szSetWindowsHookExW, WFSACCESS);
#endif

	ByPassWFSBeg();
	HHOOK  ret = apifSetWindowsHookExW(type, hookProc, hModule, tid);
	DWORD  err = GetLastError();
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szSetWindowsHookExW);
	SetLastError(err);
	return ret;
}

#ifdef _USENTDLL
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCloseHandle(HANDLE hObject)
{
	wstring path;

	if( !gCallSyst && !gByPassWFS && gQueryDirs.Delete(hObject, path) )
	{
		// NOTE: not redirecting anything, just logging and processing if in my list

		GetCaller();
		BEGSERIALIZE(szCloseHandle, hookCloseHandle);
		LOGWFS(szCloseHandle, path.c_str(), false);
		LogCaller();

#ifdef DISCOVER
		if( gPipeData.discovery )
			DiscoverIt(0, path.c_str(), szCloseHandle, WFSACCESS);
#endif

		ByPassWFSBeg();
		BOOL   ret = apifCloseHandle(hObject);
		DWORD  err = GetLastError();
		ByPassWFSEnd();

		LOGRET(ret);
		ENDSERIALIZE(szCloseHandle);
		SetLastError(err);
		return ret;
	}

	return apifCloseHandle(hObject);
}
#endif // _USENTDLL

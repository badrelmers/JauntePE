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

// Code for the "shell's recent files prevention" functionality of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace shl
{
#define shlnsp "shl"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HOOKAPI(BOOL HOOKFNC(GetOpenFileNameA)(LPOPENFILENAMEA pOFN), GetOpenFileNameA, shlnsp);
HOOKAPI(BOOL HOOKFNC(GetOpenFileNameW)(LPOPENFILENAMEW pOFN), GetOpenFileNameW, shlnsp);
HOOKAPI(BOOL HOOKFNC(GetSaveFileNameA)(LPOPENFILENAMEA pOFN), GetSaveFileNameA, shlnsp);
HOOKAPI(BOOL HOOKFNC(GetSaveFileNameW)(LPOPENFILENAMEW pOFN), GetSaveFileNameW, shlnsp);

HOOKAPI(void HOOKFNC(SHAddToRecentDocs)(UINT flags, LPCVOID pV), SHAddToRecentDocs, shlnsp);
HOOKAPI(int  HOOKFNC(SHFileOperationA)(SHFILEOPSTRUCTA* fileOp), SHFileOperationA, shlnsp);
HOOKAPI(int  HOOKFNC(SHFileOperationW)(SHFILEOPSTRUCTW* fileOp), SHFileOperationW, shlnsp);

HOOKAPI(HINS HOOKFNC(ShellExecuteA)(HWND hWnd, LPCSTR  op, LPCSTR  file, LPCSTR  parms, LPCSTR  dir, int showCmd), ShellExecuteA, shlnsp);
HOOKAPI(HINS HOOKFNC(ShellExecuteW)(HWND hWnd, LPCWSTR op, LPCWSTR file, LPCWSTR parms, LPCWSTR dir, int showCmd), ShellExecuteW, shlnsp);
HOOKAPI(BOOL HOOKFNC(ShellExecuteExA)(SHELLEXECUTEINFOA* sei), ShellExecuteExA, shlnsp);
HOOKAPI(BOOL HOOKFNC(ShellExecuteExW)(SHELLEXECUTEINFOW* sei), ShellExecuteExW, shlnsp);

#ifdef _SHELLEXTRAS
HOOKAPI(BOOL HOOKFNC(SystemParametersInfoA)(UINT action, UINT iParam, PVOID pParam, UINT winIni), SystemParametersInfoA, shlnsp);
HOOKAPI(BOOL HOOKFNC(SystemParametersInfoW)(UINT action, UINT iParam, PVOID pParam, UINT winIni), SystemParametersInfoW, shlnsp);
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetOpenFileNameA(LPOPENFILENAMEA pOFN);
BOOL __stdcall hookGetOpenFileNameW(LPOPENFILENAMEW pOFN);
BOOL __stdcall hookGetSaveFileNameA(LPOPENFILENAMEA pOFN);
BOOL __stdcall hookGetSaveFileNameW(LPOPENFILENAMEW pOFN);

void __stdcall hookSHAddToRecentDocs(UINT flags, LPCVOID pV);
int  __stdcall hookSHFileOperationA(SHFILEOPSTRUCTA* fileOp);
int  __stdcall hookSHFileOperationW(SHFILEOPSTRUCTW* fileOp);

HINS __stdcall hookShellExecuteA(HWND hWnd, LPCSTR  op, LPCSTR  fileName, LPCSTR  parms, LPCSTR  dir, int showCmd);
HINS __stdcall hookShellExecuteW(HWND hWnd, LPCWSTR op, LPCWSTR fileName, LPCWSTR parms, LPCWSTR dir, int showCmd);
BOOL __stdcall hookShellExecuteExA(SHELLEXECUTEINFOA* sei);
BOOL __stdcall hookShellExecuteExW(SHELLEXECUTEINFOW* sei);

#ifdef _SHELLEXTRAS
BOOL __stdcall hookSystemParametersInfoA(UINT action, UINT iParam, PVOID pParam, UINT winIni);
BOOL __stdcall hookSystemParametersInfoW(UINT action, UINT iParam, PVOID pParam, UINT winIni);
#endif

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
PVOID hookFunc[] =
{
	(PVOID)hookGetOpenFileNameA,  (PVOID)hookGetOpenFileNameW,
	(PVOID)hookGetSaveFileNameA,  (PVOID)hookGetSaveFileNameW,
	(PVOID)hookSHAddToRecentDocs,
	(PVOID)hookSHFileOperationA,  (PVOID)hookSHFileOperationW,
	(PVOID)hookShellExecuteA,     (PVOID)hookShellExecuteW,
	(PVOID)hookShellExecuteExA,   (PVOID)hookShellExecuteExW,
#ifdef _SHELLEXTRAS
	(PVOID)hookSystemParametersInfoA, (PVOID)hookSystemParametersInfoA,
#endif
};

PVOID* apifFunc[] =
{
	(PVOID*)&apifGetOpenFileNameA,  (PVOID*)&apifGetOpenFileNameW,
	(PVOID*)&apifGetSaveFileNameA,  (PVOID*)&apifGetSaveFileNameW,
	(PVOID*)&apifSHAddToRecentDocs,
	(PVOID*)&apifSHFileOperationA,  (PVOID*)&apifSHFileOperationW,
	(PVOID*)&apifShellExecuteA,     (PVOID*)&apifShellExecuteW,
	(PVOID*)&apifShellExecuteExA,   (PVOID*)&apifShellExecuteExW,
#ifdef _SHELLEXTRAS
	(PVOID*)&apifSystemParametersInfoA, (PVOID*)&apifSystemParametersInfoA,
#endif
};
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef std::map<astring, astring> appexts;

bool    gUse          = false;
bool    gRedirRecent  = false;
bool    gRedirBinUse  = false;
#ifdef _SHELLEXTRAS
bool    gPortableBin  = false;
bool    gRedirDesktop = false;
astring gPortableBinDir;
#endif
appexts gRedirLaunchs;

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, astring& name, astrings& log)
{
	CHAR msg[1024], *yes = "yes", *no = "no";

	name = "Shell usage";

	_snprintf(msg, SIZEOF(msg), "   Use:               %s", gUse                   ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Prevent MRUs:      %s", gRedirRecent           ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Prevent bin usage: %s", gRedirBinUse           ? yes : no);
	log.push_back(msg);
#ifdef _SHELLEXTRAS
	_snprintf(msg, SIZEOF(msg), "   Portable bin use:  %s", gPortableBin           ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Portable bin dir:  %s", gPortableBinDir.size() ? gPortableBinDir.c_str() : "<none given>");
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Capture dtop chgs: %s", gRedirDesktop          ? yes : no);
	log.push_back(msg);
#endif
	_snprintf(msg, SIZEOF(msg), "   Change docs usage: %s", gRedirLaunchs.size()   ? yes : no);
	log.push_back(msg);

	for( appexts::iterator it = gRedirLaunchs.begin(); it != gRedirLaunchs.end(); ++it )
	{
		_snprintf(msg, SIZEOF(msg), "                      %s ==> %s", it->first.c_str(), it->second.c_str());
		log.push_back(msg);
	}

	log.push_back("\r\n");
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, wstring& name, wstrings& log)
{
	WCHAR msg[1024], *yes = L"yes", *no = L"no";

	name = L"Shell usage";

	_snwprintf(msg, SIZEOF(msg), L"   Use:               %s", gUse                   ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Prevent MRUs:      %s", gRedirRecent           ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Prevent bin usage: %s", gRedirBinUse           ? yes : no);
	log.push_back(msg);
#ifdef _SHELLEXTRAS
	_snwprintf(msg, SIZEOF(msg), L"   Portable bin use:  %s", gPortableBin           ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Portable bin dir:  %s", gPortableBinDir.size() ? gPortableBinDir.c_str() : "<none given>");
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Capture dtop chgs: %s", gRedirDesktop          ? yes : no);
	log.push_back(msg);
#endif
	_snwprintf(msg, SIZEOF(msg), L"   Change docs usage: %s", gRedirLaunchs.size()   ? yes : no);
	log.push_back(msg);

	for( appexts::iterator it = gRedirLaunchs.begin(); it != gRedirLaunchs.end(); ++it )
	{
		_snwprintf(msg, SIZEOF(msg), L"                      %s ==> %s", it->first.c_str(), it->second.c_str());
		log.push_back(msg);
	}

	log.push_back(L"\r\n");
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
void HookAPIs(bool winNT)
{
	gUse            = gPipeData.stopMRU;
	gRedirRecent    = gPipeData.stopMRU;
	gRedirBinUse    = false;
#ifdef _SHELLEXTRAS
	gPortableBin    = false;
	gRedirDesktop   = false;
	gPortableBinDir = "";
#endif

	if( !gPipeData.justPipeDat )
	{
		static jpeKeyVal jkvsVals[] =
		{
			jkvBool, "Use",            &gUse,
			jkvBool, "PreventMRU",     &gRedirRecent,
			jkvBool, "PreventBinUse",  &gRedirBinUse,
#ifdef _SHELLEXTRAS
			jkvBool, "CaptureDesktop", &gRedirDesktop,
			jkvBool, "PortableBin",    &gPortableBin,
			jkvAStr, "PortableBinDir", &gPortableBinDir
#endif
		};

		CHAR      adir[MAXPATH], path[MAXPATH], text[MAXPATH];
		CHAR      edrv[MAXPATH], edir[MAXPATH], efnm[MAXPATH];
		astringsA keys, vals;
		astring   inif;

		GetIniSectVals("ShellUsage",  jkvsVals, SIZEOF(jkvsVals));
		GetIniSectVals("ShellDocApp", keys, vals);

		_splitpath(gaexePath, edrv, edir, efnm, NULL);
		_snprintf(adir, SIZEOF(adir), "%s%s", edrv, edir);
		adir[strlen(adir)-1] = '\0'; // get rid of trailing slash
		inif = gMemIni.PathA().size() ? gMemIni.PathA() : gwfsprf2A;

		for( size_t k = 0; k < keys.size(); k++ )
		{
			vals[k] = Detokenize(edrv, adir, efnm, NULL, NULL, NULL, vals[k]);
			GetFullPathA(inif.c_str(), vals[k].c_str(), path);
			vals[k] = path;

			strcpy   (text, keys[k].c_str());
			_strlwr  (text);
			keys[k] = text;

			strcpy   (text, vals[k].c_str());
			_strlwr  (text);
			vals[k] = text;

			gRedirLaunchs.insert(appexts::value_type(keys[k], vals[k]));
		}

#ifdef _SHELLEXTRAS
/*		if( gPortableBinDir.size() )
		{
			gPortableBinDir = Detokenize(edrv, adir, efnm, NULL, NULL, NULL, gPortableBinDir);
			GetFullPathA(inif.c_str(), gPortableBinDir.c_str(), path);
			gPortableBinDir = path;
		}*/
		if( gPortableBin && gPortableBinDir.size() == 0 )
			gPortableBin     = false;
		else
			gPortableBinDir += "\\";
#endif
	}

	if( gUse == false ) return;

	if( gRedirRecent )
	{
		#ifdef _USEJPEMCH
		JPEHookRecent(hookFunc, apifFunc);
		#else
		HOOKDLG(GetOpenFileNameA,  szGetOpenFileNameA);
		HOOKDLG(GetSaveFileNameA,  szGetSaveFileNameA);
		HOOKSHL(SHAddToRecentDocs, szSHAddToRecentDocs);

		if( winNT )
		{
		HOOKDLG(GetOpenFileNameW,  szGetOpenFileNameW);
		HOOKDLG(GetSaveFileNameW,  szGetSaveFileNameW);
		}
		#endif
	}

#ifdef _SHELLEXTRAS
	if( gRedirBinUse || gPortableBin )
#else
	if( gRedirBinUse )
#endif
	{
		#ifdef _USEJPEMCH
		JPEHookBinUse(hookFunc, apifFunc);
		#else
		HOOKSHL(SHFileOperationA,  szSHFileOperationA);

		if( winNT )
		{
		HOOKSHL(SHFileOperationW,  szSHFileOperationW);
		}
		#endif
	}

	if( gRedirLaunchs.size() )
	{
		#ifdef _USEJPEMCH
		#else
		HOOKSHL(ShellExecuteA,     szShellExecuteA);
		HOOKSHL(ShellExecuteExA,   szShellExecuteExA);

		if( winNT )
		{
		HOOKSHL(ShellExecuteW,     szShellExecuteW);
		HOOKSHL(ShellExecuteExW,   szShellExecuteExW);
		}
		#endif
	}

#ifdef _SHELLEXTRAS
	if( gRedirDesktop )
	{
		#ifdef _USEJPEMCH
		#else
		HOOKUSR(SystemParametersInfoA, szSystemParametersInfoA);

		if( winNT )
		{
		HOOKUSR(SystemParametersInfoW, szSystemParametersInfoW);
		}
		#endif
	}
#endif
}

// ----------------------------------------------------------------------------
void UnHookAPIs(bool winNT)
{
	if( gUse == false ) return;

	if( gRedirRecent )
	{
		#ifdef _USEJPEMCH
//		JPEUnhookRecent(apifFunc);
		#else
		HOOKEND(GetOpenFileNameA);
		HOOKEND(GetSaveFileNameA);
		HOOKEND(SHAddToRecentDocs);
		HOOKEND(ShellExecuteA);
		HOOKEND(ShellExecuteExA);

		if( winNT )
		{
		HOOKEND(GetOpenFileNameW);
		HOOKEND(GetSaveFileNameW);
		}
		#endif
	}

#ifdef _SHELLEXTRAS
	if( gRedirBinUse ||  gPortableBin )
#else
	if( gRedirBinUse )
#endif
	{
		#ifdef _USEJPEMCH
//		JPEUnhookBinUse(apifFunc);
		#else
		HOOKEND(SHFileOperationA);

		if( winNT )
		{
		HOOKEND(SHFileOperationW);
		}
		#endif
	}

	if( gRedirLaunchs.size() )
	{
		#ifdef _USEJPEMCH
		#else
		HOOKEND(ShellExecuteA);
		HOOKEND(ShellExecuteExA);

		if( winNT )
		{
		HOOKEND(ShellExecuteW);
		HOOKEND(ShellExecuteExW);
		}
		#endif
	}

#ifdef _SHELLEXTRAS
	if( gRedirDesktop )
	{
		#ifdef _USEJPEMCH
		#else
		HOOKEND(SystemParametersInfoA);

		if( winNT )
		{
		HOOKEND(SystemParametersInfoW);
		}
		#endif
	}
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetOpenFileNameA(LPOPENFILENAMEA pOFN)
{
#ifdef _WIN2K
	if( !gCallSyst )
	{
		LOGWFS("GetOpenFileNameA: Adding in \"don't add to recent\" flag", (LPCSTR)NULL, false);
		pOFN->Flags |= OFN_DONTADDTORECENT;
//		pOFN->Flags |= OFN_EXPLORER;
	}
#endif

	return apifGetOpenFileNameA(pOFN);
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetOpenFileNameW(LPOPENFILENAMEW pOFN)
{
#ifdef _WIN2K
	if( !gCallSyst )
	{
		LOGWFS("GetOpenFileNameW: Adding in \"don't add to recent\" flag", (LPCSTR)NULL, false);
		pOFN->Flags |= OFN_DONTADDTORECENT;
//		pOFN->Flags |= OFN_EXPLORER;
	}
#endif

	return apifGetOpenFileNameW(pOFN);
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetSaveFileNameA(LPOPENFILENAMEA pOFN)
{
#ifdef _WIN2K
	if( !gCallSyst )
	{
		LOGWFS("GetSaveFileNameA: Adding in \"don't add to recent\" flag", (LPCSTR)NULL, false);
		pOFN->Flags |= OFN_DONTADDTORECENT;
	}
#endif

	return apifGetSaveFileNameA(pOFN);
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetSaveFileNameW(LPOPENFILENAMEW pOFN)
{
#ifdef _WIN2K
	if( !gCallSyst )
	{
		LOGWFS("GetSaveFileNameW: Adding in \"don't add to recent\" flag", (LPCSTR)NULL, false);
		pOFN->Flags |= OFN_DONTADDTORECENT;
	}
#endif

	return apifGetSaveFileNameW(pOFN);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void __stdcall hookSHAddToRecentDocs(UINT flags, LPCVOID pV)
{
	if( gCallSyst || !pV )
		apifSHAddToRecentDocs(flags, pV);
	else
	{
		LOGWFS("SHAddToRecentDocs: Not allowing anything to be done to the recent docs list", (LPCSTR)NULL, false);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int __stdcall hookSHFileOperationA(SHFILEOPSTRUCTA* fileOp)
{
	if( gCallSyst || !fileOp || fileOp->wFunc != FO_DELETE )
		return apifSHFileOperationA(fileOp);

	if( gRedirBinUse )
	{
		LOGWFS("SHFileOperation: Not allowing the shell recycle bin deletions to be undone", (LPCSTR)NULL, false);
		fileOp->fFlags &= ~(FOF_ALLOWUNDO);
	}

	if( gSecureDelete )
	{
		LPCSTR from =  fileOp->pFrom;
		while( from && from[0] &&
			 ((from[0] >= 'a'  && from[0] <= 'z')  ||
			  (from[0] >= 'A'  && from[0] <= 'Z')) &&
			   from[1] == ':'  && from[2] == '\\' )
		{
			size_t len = strlen(from);
			if(    len > MAXPATH ) break;
			PathSecure(from);
			from   += len + 1;
		}
	}

#ifdef _SHELLEXTRAS
	if( gPortableBin && ((fileOp->fFlags & FOF_ALLOWUNDO) == FOF_ALLOWUNDO) )
	{
		bool   movd =  false;
		LPCSTR from =  fileOp->pFrom;
		while( from && from[0] &&
			 ((from[0] >= 'a'  && from[0] <= 'z')  ||
			  (from[0] >= 'A'  && from[0] <= 'Z')) &&
			   from[1] == ':'  && from[2] == '\\' )
		{
			int len = strlen(from);
			if( len > MAXPATH ) break;

			CHAR root[] = { *from, ':', '\\', '\0' };
			if( GetDriveTypeA(root) == DRIVE_REMOVABLE )
			{
				FILETIME ft;
				CHAR     date[64];
				GetSystemTimeAsFileTime(&ft);
				ULARGE_INTEGER dt = { ft.dwLowDateTime, ft.dwHighDateTime };
				_snprintf(date, SIZEOF(date), "%I64u_", dt.QuadPart);

				astring path = root + gPortableBinDir + date + (from+3);
				CreateDirHierarchy(path.c_str(), NULL);
				MoveFileA(from, path.c_str());
				movd = true;
			}

			from += len + 1;
		}

		if( movd )
			return 0;
	}
#endif

	return apifSHFileOperationA(fileOp);
}

// ----------------------------------------------------------------------------
int __stdcall hookSHFileOperationW(SHFILEOPSTRUCTW* fileOp)
{
	if( gCallSyst || !fileOp || fileOp->wFunc != FO_DELETE )
		return apifSHFileOperationW(fileOp);

	if( gRedirBinUse )
	{
		LOGWFS("SHFileOperation: Not allowing the shell recycle bin deletions to be undone", (LPCSTR)NULL, false);
		fileOp->fFlags &= ~(FOF_ALLOWUNDO);
	}

	if( gSecureDelete )
	{
		LPCWSTR from =  fileOp->pFrom;
		while(  from && from[0] &&
			  ((from[0] >= L'a' && from[0] <= L'z')  ||
			   (from[0] >= L'A' && from[0] <= L'Z')) &&
			    from[1] == L':' && from[2] == L'\\' )
		{
			size_t len = wcslen(from);
			if(    len > MAXPATH ) break;
			PathSecure(from);
			from   += len + 1;
		}
	}

#ifdef _SHELLEXTRAS
	if( gPortableBin && ((fileOp->fFlags & FOF_ALLOWUNDO) == FOF_ALLOWUNDO) )
	{
		bool    movd =  false;
		LPCWSTR from =  fileOp->pFrom;
		while(  from && from[0] &&
			  ((from[0] >= L'a' && from[0] <= L'z')  ||
			   (from[0] >= L'A' && from[0] <= L'Z')) &&
			    from[1] == L':' && from[2] == L'\\' )
		{
			int len = wcslen(from);
			if( len > MAXPATH ) break;

			WCHAR root[] = { *from, L':', L'\\', L'\0' };
//			if( ntGetDriveTypeW(root) == DRIVE_REMOVABLE )
			if( GetDriveTypeW(root) == DRIVE_REMOVABLE )
			{
				FILETIME ft;
				WCHAR    date[64];
				GetSystemTimeAsFileTime(&ft);
				ULARGE_INTEGER dt = { ft.dwLowDateTime, ft.dwHighDateTime };
				_snwprintf(date, SIZEOF(date), L"%I64u_", dt.QuadPart);

				wstring path = root + CharToWChar(gPortableBinDir) + date + (from+3);
				CreateDirHierarchy(path.c_str(), NULL);
				MoveFileW(from, path.c_str());
				movd = true;
			}

			from += len + 1;
		}

		if( movd )
			return 0;
	}
#endif

	return apifSHFileOperationW(fileOp);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookShellExecuteA(HWND hWnd, LPCSTR op, LPCSTR fileName, LPCSTR fileParms, LPCSTR dir, int showCmd)
{
	if( gCallSyst )
		return apifShellExecuteA(hWnd, op, fileName, fileParms, dir, showCmd);

	LOGWFS("shl::ShellExecuteA - op", op,          false);
	LOGWFS("fileName",                  fileName,  true);
	LOGWFS("parms",                     fileParms, true);
	LOGWFS("dir",                       dir,       true);

	CHAR   newpath[MAXPATH], newparms[MAXPATH], ext[MAXPATH];
	LPCSTR path  = fileName;
	LPCSTR parms = fileParms;

	if( path && !parms )
	{
		DWORD attrs  = GetFileAttributesA(path);

		if(  (attrs != 0xFFFFFFFF) &&
			((attrs &  FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY) )
		{
			_splitpath(path, NULL, NULL, NULL, ext);
			appexts::iterator it = gRedirLaunchs.find(ext);

			if( it  != gRedirLaunchs.end() )
			{
				#ifdef _LOGWFS
				CHAR    msg[1024];
				LPCSTR  opr = op ? op : "open";
				_snprintf(msg, SIZEOF(msg), "using %s to %s %s", it->second.c_str(), opr, path);
				LOGWFS (msg, (LPCSTR)NULL, true);
				#endif

				strcpy(newpath, it->second.c_str());
				_snprintf(newparms, SIZEOF(newparms), "\"%s\"", path);
				path  = newpath;
				parms = newparms;
			}
		}
	}

	HINSTANCE ret = apifShellExecuteA(hWnd, op, path, parms, dir, showCmd);

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookShellExecuteW(HWND hWnd, LPCWSTR op, LPCWSTR fileName, LPCWSTR fileParms, LPCWSTR dir, int showCmd)
{
	if( gCallSyst )
		return apifShellExecuteW(hWnd, op, fileName, fileParms, dir, showCmd);

	LOGWFS("shl::ShellExecuteW - op", op,          false);
	LOGWFS("fileName",                  fileName,  true);
	LOGWFS("parms",                     fileParms, true);
	LOGWFS("dir",                       dir,       true);

	WCHAR   newpath[MAXPATH], newparms[MAXPATH], ext[MAXPATH];
	LPCWSTR path  = fileName;
	LPCWSTR parms = fileParms;

	if( path && !parms )
	{
		DWORD attrs  = ntGetFileAttributesW(path);

		if(  (attrs != 0xFFFFFFFF) &&
			((attrs &  FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY) )
		{
			_wsplitpath(path, NULL, NULL, NULL, ext);
			appexts::iterator it = gRedirLaunchs.find(WCharToChar(ext));

			if( it  != gRedirLaunchs.end() )
			{
				#ifdef _LOGWFS
				WCHAR    msg[1024];
				LPCWSTR  opr = op ? op : L"open";
				_snwprintf(msg, SIZEOF(msg), L"using %s to %s %s", CharToWChar(it->second).c_str(), opr, path);
				LOGWFS  (msg, (LPCWSTR)NULL, true);
				#endif

				wcscpy(newpath, CharToWChar(it->second).c_str());
				_snwprintf(newparms, SIZEOF(newparms), L"\"%s\"", path);
				path  =  newpath;
				parms =  newparms;
			}
		}
	}

	HINSTANCE ret = apifShellExecuteW(hWnd, op, path, parms, dir, showCmd);

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookShellExecuteExA(SHELLEXECUTEINFOA* sei)
{
	if( gCallSyst )
		return apifShellExecuteExA(sei);

	LOGWFS("shl::ShellExecuteExA - op", sei->lpVerb,         false);
	LOGWFS("fileName",                    sei->lpFile,       true);
	LOGWFS("parms",                       sei->lpParameters, true);
	LOGWFS("dir",                         sei->lpDirectory,  true);

	CHAR   newpath[MAXPATH], newparms[MAXPATH], ext[MAXPATH];
	LPCSTR path  = sei->lpFile;
	LPCSTR parms = sei->lpParameters;
	ULONG  fmask = sei->fMask;

	if( path && !parms )
	{
		DWORD attrs  = GetFileAttributesA(path);

		if(  (attrs != 0xFFFFFFFF) &&
			((attrs &  FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY) )
		{
			_splitpath(path, NULL, NULL, NULL, ext);
			appexts::iterator it = gRedirLaunchs.find(ext);

			if( it != gRedirLaunchs.end() )
			{
				#ifdef _LOGWFS
				CHAR    msg[1024];
				LPCSTR  opr = sei->lpVerb ? sei->lpVerb : "open";
				_snprintf(msg, SIZEOF(msg), "using %s to %s %s", it->second.c_str(), opr, path);
				LOGWFS (msg, (LPCSTR)NULL, true);
				#endif

				strcpy(newpath, it->second.c_str());
				_snprintf(newparms, SIZEOF(newparms), "\"%s\"", path);
				sei->lpFile       = newpath;
				sei->lpParameters = newparms;
				sei->fMask       &= ~(SEE_MASK_CLASSKEY | SEE_MASK_CLASSNAME | SEE_MASK_IDLIST | SEE_MASK_INVOKEIDLIST);
			}
		}
	}

	BOOL ret  = apifShellExecuteExA(sei);

	if( path != sei->lpFile )
	{
		sei->lpFile       = path;
		sei->lpParameters = parms;
		sei->fMask        = fmask;
	}

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookShellExecuteExW(SHELLEXECUTEINFOW* sei)
{
	if( gCallSyst )
		return apifShellExecuteExW(sei);

	LOGWFS("shl::ShellExecuteExW - op", sei->lpVerb,         false);
	LOGWFS("fileName",                    sei->lpFile,       true);
	LOGWFS("parms",                       sei->lpParameters, true);
	LOGWFS("dir",                         sei->lpDirectory,  true);

	WCHAR   newpath[MAXPATH], newparms[MAXPATH], ext[MAXPATH];
	LPCWSTR path  = sei->lpFile;
	LPCWSTR parms = sei->lpParameters;
	ULONG   fmask = sei->fMask;

	if( path && !parms )
	{
		DWORD attrs  = ntGetFileAttributesW(path);

		if(  (attrs != 0xFFFFFFFF) &&
			((attrs &  FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY) )
		{
			_wsplitpath(path, NULL, NULL, NULL, ext);
			appexts::iterator it = gRedirLaunchs.find(WCharToChar(ext));

			if( it != gRedirLaunchs.end() )
			{
				#ifdef _LOGWFS
				WCHAR    msg[1024];
				LPCWSTR  opr = sei->lpVerb ? sei->lpVerb : L"open";
				_snwprintf(msg, SIZEOF(msg), L"using %s to %s %s", CharToWChar(it->second).c_str(), opr, path);
				LOGWFS  (msg, (LPCWSTR)NULL, true);
				#endif

				wcscpy(newpath, CharToWChar(it->second).c_str());
				_snwprintf(newparms, SIZEOF(newparms), L"\"%s\"", path);
				sei->lpFile       = newpath;
				sei->lpParameters = newparms;
				sei->fMask       &= ~(SEE_MASK_CLASSKEY | SEE_MASK_CLASSNAME | SEE_MASK_IDLIST | SEE_MASK_INVOKEIDLIST);
			}
		}
	}

	BOOL ret  = apifShellExecuteExW(sei);

	if( path != sei->lpFile )
	{
		sei->lpFile       = path;
		sei->lpParameters = parms;
		sei->fMask        = fmask;
	}

	LOGRET(ret);
	return ret;
}

#ifdef _SHELLEXTRAS
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSystemParametersInfoA(UINT action, UINT iParam, PVOID pParam, UINT winIni)
{
	if( gCallSyst )
		return apifSystemParametersInfoA(action, iParam, pParam, winIni);

#ifdef _LOGBUILD
	CHAR   nbr[16];
	LOGWFS("shl::SystemParametersInfoA - action", _itoa(action, nbr, 10), false);
#endif

	BOOL ret = FALSE;

	if( action == SPI_SETDESKWALLPAPER )
	{
		LOGWFS(" ", (LPCSTR)pParam, true);
		ret = TRUE;
	}
	else
		ret = apifSystemParametersInfoA(action, iParam, pParam, winIni);

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookSystemParametersInfoW(UINT action, UINT iParam, PVOID pParam, UINT winIni)
{
	if( gCallSyst )
		return apifSystemParametersInfoW(action, iParam, pParam, winIni);

#ifdef _LOGBUILD
	CHAR   nbr[16];
	LOGWFS("shl::SystemParametersInfoW - action", _itoa(action, nbr, 10), false);
#endif

	BOOL ret = FALSE;

	if( action == SPI_SETDESKWALLPAPER )
	{
		LOGWFS(" ", (LPCWSTR)pParam, true);
		ret = TRUE;
	}
	else
		ret = apifSystemParametersInfoW(action, iParam, pParam, winIni);

	LOGRET(ret);
	return ret;
}
#endif // _SHELLEXTRAS

} // namespace shl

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

// Code for the system registry portablization functionality of the dll

// Miscellaneous functions

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace KeyName
{
#ifdef _WIN2K
typedef NTSTATUS (__stdcall *NTQueryObject)(HANDLE, int, VOID*, ULONG, PULONG);

NTQueryObject pQueryObject = NULL;
#endif
/*
CHAR   crotA[MAXPATH] =  "";
WCHAR  crotW[MAXPATH] = L"";
size_t crln           = 0;
CHAR   userA[MAXPATH] =  "";
WCHAR  userW[MAXPATH] = L"";
size_t ulen           = 0;
CHAR   ccfgA[MAXPATH] =  "";
WCHAR  ccfgW[MAXPATH] = L"";
size_t ccln           = 0;
*/
CHAR   crotA[MAXPATH];
WCHAR  crotW[MAXPATH];
size_t crln = 0;
CHAR   userA[MAXPATH];
WCHAR  userW[MAXPATH];
size_t ulen = 0;
CHAR   ccfgA[MAXPATH];
WCHAR  ccfgW[MAXPATH];
size_t ccln = 0;

#ifdef _WIN2K
// ----------------------------------------------------------------------------
void Init()
{
	*crotA =  '\0';
	*crotW = L'\0';
	*userA =  '\0';
	*userW = L'\0';
	*ccfgA =  '\0';
	*ccfgW = L'\0';

	HMODULE hNTDLL =    GetModuleHandleA("ntdll.dll");
	pQueryObject   =    hNTDLL ? (NTQueryObject)GetProcAddress(hNTDLL, "NtQueryObject") : NULL;
	if( !pQueryObject ) return;

	WCHAR name[MAXPATH]; /* nnnn\REGISTRY\?\... nnnn=name length, ?=USER or MACHINE */
	HKEY  hCur;
	ULONG size;

	HMODULE hAdv = LoadLibraryA("advapi32.dll");
	typedef LONG (__stdcall *ROKE)(HKEY, LPCSTR, DWORD, REGSAM, PHKEY);
	typedef LONG (__stdcall *RCK) (HKEY);
	ROKE    pRegOpenKeyExA = hAdv ? (ROKE)GetProcAddress(hAdv, "RegOpenKeyExA") : NULL;
	RCK     pRegCloseKey   = hAdv ? (RCK) GetProcAddress(hAdv, "RegCloseKey")   : NULL;

	if( !pRegOpenKeyExA || !pRegCloseKey )
	{
		if( hAdv )
			FreeLibrary(hAdv);
		return;
	}

	ByPassRegBeg();

	name[0] = L'\0'; hCur = NULL; size = 0;
	pRegOpenKeyExA(HKEY_CLASSES_ROOT, "*", 0, KEY_QUERY_VALUE, &hCur);

	if( hCur )
	{
		pQueryObject(hCur, 1, crotW, sizeof(crotW), &size);
		pRegCloseKey(hCur);

		if( size >= 40 ) /* 40 = nnnn\REGISTRY\MACHINE\SOFTWARE\Classes\* */
		{
			wcscpy(name, crotW+14);       /* get rid of nnnn\REGISTRY\ */
			name[wcslen(name)-2] = L'\0'; /* get rid of \* at end      */
			wcscpy(crotW, name);
			strcpy(crotA, WCharToChar(crotW).c_str());
			crln = wcslen(crotW);
			dsc::KeyPath(crotW, 0);
		}
	}

	name[0] = L'\0'; hCur = NULL; size = 0;
	pRegOpenKeyExA(HKEY_CURRENT_USER, "Software", 0, KEY_QUERY_VALUE, &hCur);

	if( hCur )
	{
		pQueryObject(hCur, 1, userW, sizeof(userW), &size);
		pRegCloseKey(hCur);

		if( size > 28 ) /* 28 = nnnn\REGISTRY\USER\\Software */
		{
			wcscpy(name, userW+14);       /* get rid of nnnn\REGISTRY\ */
			name[wcslen(name)-9] = L'\0'; /* get rid of \Software      */
			wcscpy(userW, name);
			strcpy(userA, WCharToChar(userW).c_str());
			ulen = wcslen(userW);
			dsc::KeyPath(userW, 1);
		}
	}

	name[0] = L'\0'; hCur = NULL; size = 0;
	pRegOpenKeyExA(HKEY_CURRENT_CONFIG, "Software", 0, KEY_QUERY_VALUE, &hCur);

	if( hCur )
	{
		pQueryObject(hCur, 1, ccfgW, sizeof(ccfgW), &size);
		pRegCloseKey(hCur);

		if( size > 31 ) /* 31 = nnnn\REGISTRY\MACHINE\\Software */
		{
			wcscpy(name, ccfgW+14);       /* get rid of nnnn\REGISTRY\ */
			name[wcslen(name)-9] = L'\0'; /* get rid of \Software      */
			wcscpy(ccfgW, name);
			strcpy(ccfgA, WCharToChar(ccfgW).c_str());
			ccln = wcslen(ccfgW);
			dsc::KeyPath(ccfgW, 2);
		}
	}

	ByPassRegEnd();

	if( hAdv )
		FreeLibrary(hAdv);
}

// ----------------------------------------------------------------------------
wstring GetW(HKEY hKey)
{
	if( !pQueryObject ) return L"HKEY_UNKNOWN";

//	WCHAR name[MAXPATH] = L""; /* nnnn\REGISTRY\?\... nnnn=name length, ?=USER or MACHINE */
//	ULONG size          = 0;
	WCHAR name[MAXPATH]; /* nnnn\REGISTRY\?\... nnnn=name length, ?=USER or MACHINE */
	ULONG size = 0;

	pQueryObject(hKey, 1, name, sizeof(name), &size);
	if( size <= 14 )    return L"HKEY_UNKNOWN";

	wstring tname;
	wstring sname(name+14); /* get rid of nnnn\REGISTRY\ */
	LPCWSTR cname  = sname.c_str();
	size_t  slen   = sname.size ();

	if( slen >= 4 && _wcsnicmp(cname, L"USER", 4) == 0 ) // USER\SID
	{
		bool curr  = (slen >= ulen) && (_wcsnicmp(cname, userW, ulen) == 0);
		if(  curr )
		{
			tname  = L"HKEY_CURRENT_USER";
			tname += (cname+ulen);
			sname  = tname;

			if( _wcsicmp(sname.c_str(), L"HKEY_CURRENT_USER_CLASSES") == 0 ) // USER\SID_Classes
				sname = L"HKEY_CLASSES_ROOT";
		}
		else
		{
			tname  = L"HKEY_USERS";
			tname += (cname+4);
			sname  = tname;
		}
	}
	else
	if( slen >= 7 && _wcsnicmp(cname, L"MACHINE", 7) == 0 ) // MACHINE\Software\Classes
	{
		bool root  = (slen >= crln) && (_wcsnicmp(cname, crotW, crln) == 0);
		if(  root )
		{
			tname  = L"HKEY_CLASSES_ROOT";
			tname += (cname+crln);
			sname  = tname;
		}
		else
		{
			tname  = L"HKEY_LOCAL_MACHINE";
			tname += (cname+7);
			sname  = tname;
		}
	}

	return sname;
}

// ----------------------------------------------------------------------------
inline astring GetA(HKEY hKey)
{
	return WCharToChar(GetW(hKey));
}

#else // _WIN2K

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init()
{
	return;
}

// ----------------------------------------------------------------------------
inline wstring GetW(HKEY hKey)
{
	return L"HKEY_UNKNOWN";
}

// ----------------------------------------------------------------------------
inline astring GetA(HKEY hKey)
{
	return "HKEY_UNKNOWN";
}

#endif // _WIN2K

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CatKeySubEx(astring& sect, LPCSTR subKey)
{
	CatKeySub(sect, subKey);

	astring tect;
	LPCSTR  cstr = sect.c_str();
	size_t  slen = sect.size ();

	if( slen >= 25 && _strnicmp(cstr, "HKEY_CURRENT_USER_CLASSES", 25) == 0 )
	{
		tect  = "HKEY_CLASSES_ROOT";
		if( slen > 25 ) tect += sect.substr(25);
		sect  = tect;
	}
	else if( *userA )
	{
		size_t tlen = ulen - 4;

		if( slen >=  tlen+10                          &&
			_strnicmp(cstr,    "HKEY_USERS", 10) == 0 &&
			_strnicmp(cstr+10, userA+4, tlen)    == 0 )
		{
			tect  = "HKEY_CURRENT_USER";
			if( slen > tlen+10 ) tect += sect.substr(tlen+10);
			sect  = tect;
		}
	}
}

// ----------------------------------------------------------------------------
void CatKeySubEx(wstring& sect, LPCWSTR subKey)
{
	CatKeySub(sect, subKey);

	wstring tect;
	LPCWSTR cstr = sect.c_str();
	size_t  slen = sect.size ();

	if( slen >= 25 && _wcsnicmp(cstr, L"HKEY_CURRENT_USER_CLASSES", 25) == 0 )
	{
		tect  = L"HKEY_CLASSES_ROOT";
		if( slen > 25 ) tect += sect.substr(25);
		sect  = tect;
	}
	else if( *userW )
	{
		size_t tlen = ulen - 4;

		if( slen >=  tlen+10                           &&
			_wcsnicmp(cstr,    L"HKEY_USERS", 10) == 0 &&
			_wcsnicmp(cstr+10, userW+4, tlen)     == 0 )
		{
			tect  = L"HKEY_CURRENT_USER";
			if( slen > tlen+10 ) tect += sect.substr(tlen+10);
			sect  = tect;
		}
	}
}

}; // KeyName

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//void SethKey(HKEY hPar, LPCWSTR subKey, HKEY hKey, cwstring& path, LPCWSTR clss, regKey& rk, bool port)
void SethKey(HKEY hPar, LPCWSTR subKey, HKEY hKey, cwstring& path, LPCWSTR clss, regKey& rk, bool port)
{
	rk.hKey   = hKey ? hKey : INVALID_HKEY;
	rk.hPar   = hPar;
	rk.subKey = subKey;
//	rk.clss   = clss;
//	rk.magic  = MAGICNUM;
	rk.port   = port;

	if( path.size() )
		rk.pathW = CorrectPathReg(path);
	else
	{
		wstring name = KeyName::GetW(hKey);

		if( name.size() )
			rk.pathW = CorrectPathReg(name);
	}

//	CatKeySub(rk.pathW, rk.subKey);
	KeyName::CatKeySubEx(rk.pathW, subKey);
	rk.pathA = WCharToChar(rk.pathW);
//	rk.pathA = WCharToChar(rk.pathW, rk.pathA);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool hKeySect(HKEY hKey, LPCSTR subKey, astring& sect)
{
	sect = GetKeyA(hKey);
	size_t slen = sect.size();

	if( slen )
		KeyName::CatKeySubEx(sect, subKey);

	return slen > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool hKeySect(HKEY hKey, LPCWSTR subKey, wstring& sect)
{
	sect = GetKeyW(hKey);
	size_t slen = sect.size();

	if( slen )
		KeyName::CatKeySubEx(sect, subKey);

	return slen > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//bool BeginsWith(castring& str, castringAIt& it)
inline bool BeginsWith(LPCSTR str, size_t stlen, castringAIt& it)
{
//	size_t stlen = str.size(), itlen = it->size();
	size_t itlen = it->size();

//	if( stlen >= itlen && _strnicmp(str.c_str(), it->c_str(), itlen) == 0 )
	if( stlen >= itlen && _strnicmp(str, it->c_str(), itlen) == 0 )
	{
		if( (stlen == itlen) || (stlen > itlen && str[itlen] == '\\') )
			return true;
	}

	return false;
}

// ----------------------------------------------------------------------------
//bool BeginsWith(cwstring& str, cwstringAIt& it)
inline bool BeginsWith(LPCWSTR str, size_t stlen, cwstringAIt& it)
{
//	size_t stlen = str.size(), itlen = it->size();
	size_t itlen = it->size();

//	if( stlen >= itlen && _wcsnicmp(str.c_str(), it->c_str(), itlen) == 0 )
	if( stlen >= itlen && _wcsnicmp(str, it->c_str(), itlen) == 0 )
	{
		if( (stlen == itlen) || (stlen > itlen && str[itlen] == L'\\') )
			return true;
	}

	return false;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool InList(castring& sect, bool begwith, const astringsA& list)
{
	bool        ret   = false;
	castringAIt bIt   = list.begin(), eIt = list.end();
	LPCSTR      sects = sect.c_str();
	size_t      sectl = sect.size ();

	if( begwith )
	{
		for( castringAIt it = bIt; it != eIt; ++it )
		{
//			if( BeginsWith(sect, it) )
			if( BeginsWith(sects, sectl, it) )
			{
				ret = true;
				break;
			}
		}
	}
	else
	{
		ret = std::find(bIt, eIt, sect) != eIt;
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool InList(cwstring& sect, bool begwith, const wstringsA& list)
{
	bool        ret = false;
	cwstringAIt bIt = list.begin(), eIt = list.end();
	LPCWSTR     sects = sect.c_str();
	size_t      sectl = sect.size ();

	if( begwith )
	{
		for( cwstringAIt it = bIt; it != eIt; ++it )
		{
//			if( BeginsWith(sect, it) )
			if( BeginsWith(sects, sectl, it) )
			{
				ret = true;
				break;
			}
		}
	}
	else
	{
		ret = std::find(bIt, eIt, sect) != eIt;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool InList2(HKEY hKey, LPCSTR subKey, bool begwith, const astringsA& list, const astringsA* list2, astring& sect)
{
	bool ret = true;

	if( hKeySect(hKey, subKey, sect) )
	{
		if( ret = InList(sect, begwith, list) )
		{
			if( list2 )
				ret = !InList(sect, begwith, *list2);
		}
	}
#ifdef _LOGREG
	else
	{
		LOGREG("===== InList: couldn't get key's name", NULL, (LPCSTR)NULL, true);
	}
#endif

	return ret;
}

// ----------------------------------------------------------------------------
bool InList2(HKEY hKey, LPCWSTR subKey, bool begwith, const wstringsA& list, const wstringsA* list2, wstring& sect)
{
	bool ret = true;

	if( hKeySect(hKey, subKey, sect) )
	{
		if( ret = InList(sect, begwith, list) )
		{
			if( list2 )
				ret = !InList(sect, begwith, *list2);
		}
	}
#ifdef _LOGREG
	else
	{
		LOGREG("===== InList: couldn't get key's name", NULL, (LPCSTR)NULL, true);
	}
#endif

	return ret;
}

#ifdef DISCOVER
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD DiscoverIt(DWORD hash, HKEY hKey, LPCSTR subKey, LPCSTR func, BYTE action, bool redir, BYTE valtyp, LPCSTR valnam, CONST BYTE* valval, DWORD valsiz, bool read)
{
	if( gByPassDis ) return 0;

	astring sect;

	if( hKeySect(hKey, subKey, sect) )
	{
		BYTE* valdat = (BYTE*)valval;

		if( read )
		{
			DWORD type = 0;
			valdat     = NULL;
			valsiz     = 0;
			gByPassDis = TRUE;

			if( subKey && *subKey )
			{
				valtyp = REG_SZ;

				if( (RegQueryValueA(hKey, subKey, NULL, (LONG*)&valsiz) == ERROR_SUCCESS) && valsiz )
				{
					valdat = new BYTE[valsiz];

					if( RegQueryValueA(hKey, subKey, (LPSTR)valdat, (LONG*)&valsiz) != ERROR_SUCCESS )
					{
						delete [] valdat;
						valdat = NULL;
						valsiz = 0;
					}
				}
			}
			else
			{
				LPCSTR val = valnam == (LPCSTR)REG_DEFAULT ? NULL : valnam;

				if( (RegQueryValueExA(hKey, val, NULL, &type, NULL, &valsiz) == ERROR_SUCCESS) && valsiz )
				{
					valtyp = (BYTE)type;
					valdat = new BYTE[valsiz];

					if( RegQueryValueExA(hKey, val, NULL, NULL, valdat, &valsiz) != ERROR_SUCCESS )
					{
						delete [] valdat;
						valdat = NULL;
						valsiz = 0;
					}
				}
			}

			gByPassDis = FALSE;
		}

		if( valnam == (LPCSTR)REG_DEFAULT ) valnam = "@";

		hash = dsc::LogUse(hash, sect.c_str(), func, 0, action, redir, valtyp, valnam, valdat, valsiz, read);

		if( read && valdat ) delete [] valdat;
	}

	return hash;
}

// ----------------------------------------------------------------------------
DWORD DiscoverIt(DWORD hash, HKEY hKey, LPCWSTR subKey, LPCSTR func, BYTE action, bool redir, BYTE valtyp, LPCWSTR valnam, CONST BYTE* valval, DWORD valsiz, bool read)
{
	if( gByPassDis ) return 0;

	wstring sect;

	if( hKeySect(hKey, subKey, sect) )
	{
		BYTE* valdat = (BYTE*)valval;

		if( read )
		{
			DWORD type = 0;
			valdat     = NULL;
			valsiz     = 0;
			gByPassDis = TRUE;

			if( subKey && *subKey )
			{
				valtyp = REG_SZ;

				if( (RegQueryValueW(hKey, subKey, NULL, (LONG*)&valsiz) == ERROR_SUCCESS) && valsiz )
				{
					valdat = new BYTE[valsiz];

					if( RegQueryValueW(hKey, subKey, (LPWSTR)valdat, (LONG*)&valsiz) != ERROR_SUCCESS )
					{
						delete [] valdat;
						valdat = NULL;
						valsiz = 0;
					}
				}
			}
			else
			{
				LPCWSTR val = valnam == (LPCWSTR)REG_DEFAULT ? NULL : valnam;

				if( (RegQueryValueExW(hKey, val, NULL, &type, NULL, &valsiz) == ERROR_SUCCESS) && valsiz )
				{
					valtyp = (BYTE)type;
					valdat = new BYTE[valsiz];

					if( RegQueryValueExW(hKey, val, NULL, NULL, valdat, &valsiz) != ERROR_SUCCESS )
					{
						delete [] valdat;
						valdat = NULL;
						valsiz = 0;
					}
				}
			}

			gByPassDis = FALSE;
		}

		if( valnam == (LPCWSTR)REG_DEFAULT ) valnam = L"@";

		hash = dsc::LogUse(hash, sect.c_str(), func, 0, action, redir, valtyp, valnam, valdat, valsiz, read);

		if( read && valdat ) delete [] valdat;
	}

	return hash;
}

// ----------------------------------------------------------------------------
DWORD DiscoverIt(DWORD hash, HKEY hKey, LPCVOID subKey, LPCSTR func, BYTE action, bool redir, BYTE valtyp, LPCVOID valnam, CONST BYTE* valval, DWORD valsiz, bool read, bool ansi)
{
	return ansi ?
		DiscoverIt(hash, hKey, (LPCSTR) subKey, func, action, redir, valtyp, (LPCSTR) valnam, valval, valsiz, read) :
		DiscoverIt(hash, hKey, (LPCWSTR)subKey, func, action, redir, valtyp, (LPCWSTR)valnam, valval, valsiz, read);
}

// ----------------------------------------------------------------------------
#define REGDISCVNEW(h, k, s, f) gPipeData.discovery ? DiscoverIt(h, k, s, f, 0, false, 0, NULL, NULL, 0, false) : 0
#define REGDISCVOPN(h, k, s, f) gPipeData.discovery ? DiscoverIt(h, k, s, f, 1, false, 0, NULL, NULL, 0, false) : 0
#define REGDISCVMOD(h, k, s, f) gPipeData.discovery ? DiscoverIt(h, k, s, f, 2, false, 0, NULL, NULL, 0, false) : 0
#define REGDISCVDEL(h, k, s, f) gPipeData.discovery ? DiscoverIt(h, k, s, f, 3, false, 0, NULL, NULL, 0, false) : 0
#define REGREDIRNEW(h, k, s, f) gPipeData.discovery ? DiscoverIt(h, k, s, f, 0, true,  0, NULL, NULL, 0, false) : 0
#define REGREDIROPN(h, k, s, f) gPipeData.discovery ? DiscoverIt(h, k, s, f, 1, true,  0, NULL, NULL, 0, false) : 0
#define REGREDIRMOD(h, k, s, f) gPipeData.discovery ? DiscoverIt(h, k, s, f, 2, true,  0, NULL, NULL, 0, false) : 0
#define REGREDIRDEL(h, k, s, f) gPipeData.discovery ? DiscoverIt(h, k, s, f, 3, true,  0, NULL, NULL, 0, false) : 0

#define REGDISCVNVL(h, k, s, f, t, n, d, l, r) gPipeData.discovery ? DiscoverIt(h, k, s, f, 0, false, (BYTE)t, n, d,    l, r)     : 0
#define REGDISCVOVL(h, k, s, f, t, n, d, l, r) gPipeData.discovery ? DiscoverIt(h, k, s, f, 1, false, (BYTE)t, n, d,    l, r)     : 0
#define REGDISCVMVL(h, k, s, f, t, n, d, l, r) gPipeData.discovery ? DiscoverIt(h, k, s, f, 2, false, (BYTE)t, n, d,    l, r)     : 0
#define REGDISCVDVL(h, k, s, f, t, n, d, l, r) gPipeData.discovery ? DiscoverIt(h, k, s, f, 3, false, (BYTE)t, n, d,    l, r)     : 0
#define REGREDIRNVL(h, k, s, f, n)             gPipeData.discovery ? DiscoverIt(h, k, s, f, 0, true,  0,       n, NULL, 0, false) : 0
#define REGREDIROVL(h, k, s, f, n)             gPipeData.discovery ? DiscoverIt(h, k, s, f, 1, true,  0,       n, NULL, 0, false) : 0
#define REGREDIRMVL(h, k, s, f, n)             gPipeData.discovery ? DiscoverIt(h, k, s, f, 2, true,  0,       n, NULL, 0, false) : 0
#define REGREDIRDVL(h, k, s, f, n)             gPipeData.discovery ? DiscoverIt(h, k, s, f, 3, true,  0,       n, NULL, 0, false) : 0

#define CALLSYSREG(k, s) (gPipeData.discovery == 1 || ByPassModule() || ByPassRegKey(k, s))
#define CALLSYSRG2(k, s, p) (gPipeData.discovery == 1 || ByPassModule() || ByPassRegKey2(k, s, p))

#define REGDISCVNEWAW(h, k, s, f, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 0, false, 0, NULL, NULL, NULL, false, a) : 0
#define REGDISCVOPNAW(h, k, s, f, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 1, false, 0, NULL, NULL, NULL, false, a) : 0
#define REGDISCVMODAW(h, k, s, f, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 2, false, 0, NULL, NULL, NULL, false, a) : 0
#define REGDISCVDELAW(h, k, s, f, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 3, false, 0, NULL, NULL, NULL, false, a) : 0
#define REGREDIRNEWAW(h, k, s, f, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 0, true,  0, NULL, NULL, NULL, false, a) : 0
#define REGREDIROPNAW(h, k, s, f, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 1, true,  0, NULL, NULL, NULL, false, a) : 0
#define REGREDIRMODAW(h, k, s, f, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 2, true,  0, NULL, NULL, NULL, false, a) : 0
#define REGREDIRDELAW(h, k, s, f, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 3, true,  0, NULL, NULL, NULL, false, a) : 0
#define REGDISCVOVLAW(h, k, s, f, t, n, d, l, r, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 1, false, (BYTE)t, n, d,    l, r,     a) : 0
#define REGDISCVMVLAW(h, k, s, f, t, n, d, l, r, a) gPipeData.discovery ? DiscoverIt(h, k, s, f, 2, false, (BYTE)t, n, d,    l, r,     a) : 0
#define REGREDIROVLAW(h, k, s, f, n, a)             gPipeData.discovery ? DiscoverIt(h, k, s, f, 1, true,  0,       n, NULL, 0, false, a) : 0
#define REGREDIRMVLAW(h, k, s, f, n, a)             gPipeData.discovery ? DiscoverIt(h, k, s, f, 2, true,  0,       n, NULL, 0, false, a) : 0
#define CALLSYSREGAW(k, s, a) (gPipeData.discovery == 1 || ByPassModule() || ByPassRegKey(k, s, a))

#else // DISCOVER

// ----------------------------------------------------------------------------
#define REGDISCVNEW(h, k, s, f) 0
#define REGDISCVOPN(h, k, s, f) 0
#define REGDISCVMOD(h, k, s, f) 0
#define REGDISCVDEL(h, k, s, f) 0
#define REGREDIRNEW(h, k, s, f) 0
#define REGREDIROPN(h, k, s, f) 0
#define REGREDIRMOD(h, k, s, f) 0
#define REGREDIRDEL(h, k, s, f) 0

#define REGDISCVNVL(h, k, s, f, t, n, d, l, r) 0
#define REGDISCVOVL(h, k, s, f, t, n, d, l, r) 0
#define REGDISCVMVL(h, k, s, f, t, n, d, l, r) 0
#define REGDISCVDVL(h, k, s, f, t, n, d, l, r) 0
#define REGREDIRNVL(h, k, s, f, n)             0
#define REGREDIROVL(h, k, s, f, n)             0
#define REGREDIRMVL(h, k, s, f, n)             0
#define REGREDIRDVL(h, k, s, f, n)             0

#define CALLSYSREG(k, s) (ByPassModule() || ByPassRegKey(k, s))
#define CALLSYSRG2(k, s, p) (ByPassModule() || ByPassRegKey2(k, s, p))

#define REGDISCVNEWAW(h, k, s, f, a) 0
#define REGDISCVOPNAW(h, k, s, f, a) 0
#define REGDISCVMODAW(h, k, s, f, a) 0
#define REGDISCVDELAW(h, k, s, f, a) 0
#define REGREDIRNEWAW(h, k, s, f, a) 0
#define REGREDIROPNAW(h, k, s, f, a) 0
#define REGREDIRMODAW(h, k, s, f, a) 0
#define REGREDIRDELAW(h, k, s, f, a) 0
#define REGDISCVOVLAW(h, k, s, f, t, n, d, l, r, a) 0
#define REGDISCVMVLAW(h, k, s, f, t, n, d, l, r, a) 0
#define REGREDIROVLAW(h, k, s, f, n, a)             0
#define REGREDIRMVLAW(h, k, s, f, n, a)             0
#define CALLSYSREGAW(k, s, a) (ByPassModule() || ByPassRegKey(k, s, a))

#endif // DISCOVER

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ByPassRegKey(HKEY hKey, LPCSTR subKey)
{
	if( !gRegCheckSkip ) return false;

	astring sect;
//	bool    bypass = InList(hKey, subKey, true, gRegExcludesA, &gRegIncludesA, sect);
	bool    bypass = gRegExcludeAll;
	bool    okay   = hKeySect(hKey, subKey, sect);

	if( okay )
	{
		size_t pathlen = sect.size (), itlen;
		LPCSTR fulpath = sect.c_str();

		if( !bypass )
		{
			castringAIt bIt = gRegExcludesA.begin(), eIt = gRegExcludesA.end(), it;

			for( it = bIt; it != eIt; ++it )
			{
				itlen = it->size();

				if( pathlen >= itlen && _strnicmp(fulpath, it->c_str(), itlen) == 0 )
				{
					if( (pathlen == itlen) ||
						(pathlen >  itlen  && fulpath[itlen] == '\\') )
					{
						bypass = true;
						break;
					}
				}
			}
		}

		if( bypass )
		{
			castringAIt bIt = gRegIncludesA.begin(), eIt = gRegIncludesA.end(), it;

			for( it = bIt; it != eIt; ++it )
			{
				itlen = it->size();

				if( pathlen >= itlen && _strnicmp(fulpath, it->c_str(), itlen) == 0 )
				{
					if( (pathlen == itlen) ||
						(pathlen >  itlen  && fulpath[itlen] == '\\') )
					{
						bypass = false;
						break;
					}
				}
			}
		}
	}
#ifdef _LOGREG
	else
	{
		LOGREG("===== ByPassRegKey: couldn't get key's name", hKey, subKey, true);
	}
#endif

#ifdef _LOGREG
	if(  bypass ) LOGREG("ByPassRegKey: bypassing",     NULL, (LPCSTR)sect.c_str(), true);
//	if( !bypass ) LOGREG("ByPassRegKey: not bypassing", NULL, (LPCSTR)sect.c_str(), true);
#endif

	return bypass;
}

// ----------------------------------------------------------------------------
bool ByPassRegKey2(HKEY hKey, LPCSTR subKey, astring& sect)
{
//	if( !gRegCheckSkip ) return false;

//	astring sect;
//	bool    bypass = InList(hKey, subKey, true, gRegExcludesA, &gRegIncludesA, sect);
	bool    bypass = gRegExcludeAll;
	bool    okay   = hKeySect(hKey, subKey, sect);

	if( !gRegCheckSkip ) return false;

	if( okay )
	{
		size_t pathlen = sect.size (), itlen;
		LPCSTR fulpath = sect.c_str();

		if( !bypass )
		{
			castringAIt bIt = gRegExcludesA.begin(), eIt = gRegExcludesA.end(), it;

			for( it = bIt; it != eIt; ++it )
			{
				itlen = it->size();

				if( pathlen >= itlen && _strnicmp(fulpath, it->c_str(), itlen) == 0 )
				{
					if( (pathlen == itlen) ||
						(pathlen >  itlen  && fulpath[itlen] == '\\') )
					{
						bypass = true;
						break;
					}
				}
			}
		}

		if( bypass )
		{
			castringAIt bIt = gRegIncludesA.begin(), eIt = gRegIncludesA.end(), it;

			for( it = bIt; it != eIt; ++it )
			{
				itlen = it->size();

				if( pathlen >= itlen && _strnicmp(fulpath, it->c_str(), itlen) == 0 )
				{
					if( (pathlen == itlen) ||
						(pathlen >  itlen  && fulpath[itlen] == '\\') )
					{
						bypass = false;
						break;
					}
				}
			}
		}
	}
#ifdef _LOGREG
	else
	{
		LOGREG("===== ByPassRegKey: couldn't get key's name", hKey, subKey, true);
	}
#endif

#ifdef _LOGREG
	if(  bypass ) LOGREG("ByPassRegKey: bypassing",     NULL, (LPCSTR)sect.c_str(), true);
//	if( !bypass ) LOGREG("ByPassRegKey: not bypassing", NULL, (LPCSTR)sect.c_str(), true);
#endif

	return bypass;
}

// ----------------------------------------------------------------------------
bool ByPassRegKey(HKEY hKey, LPCWSTR subKey)
{
	if( !gRegCheckSkip ) return false;

	wstring sect;
//	bool    bypass = InList(hKey, subKey, true, gRegExcludesW, &gRegIncludesW, sect);
	bool    bypass = gRegExcludeAll;
	bool    okay   = hKeySect(hKey, subKey, sect);

	if( okay )
	{
		size_t  pathlen = sect.size (), itlen;
		LPCWSTR fulpath = sect.c_str();

		if( !bypass )
		{
			cwstringAIt bIt = gRegExcludesW.begin(), eIt = gRegExcludesW.end(), it;

			for( it = bIt; it != eIt; ++it )
			{
				itlen = it->size();

				if( pathlen >= itlen && _wcsnicmp(fulpath, it->c_str(), itlen) == 0 )
				{
					if( (pathlen == itlen) ||
						(pathlen >  itlen  && fulpath[itlen] == L'\\') )
					{
						bypass = true;
						break;
					}
				}
			}
		}

		if( bypass )
		{
			cwstringAIt bIt = gRegIncludesW.begin(), eIt = gRegIncludesW.end(), it;

			for( it = bIt; it != eIt; ++it )
			{
				itlen = it->size();

				if( pathlen >= itlen && _wcsnicmp(fulpath, it->c_str(), itlen) == 0 )
				{
					if( (pathlen == itlen) ||
						(pathlen >  itlen  && fulpath[itlen] == L'\\') )
					{
						bypass = false;
						break;
					}
				}
			}
		}
	}
#ifdef _LOGREG
	else
	{
		LOGREG("===== ByPassRegKey: couldn't get key's name", hKey, subKey, true);
	}
#endif

#ifdef _LOGREG
	if(  bypass ) LOGREG("ByPassRegKey: bypassing",     NULL, (LPCWSTR)sect.c_str(), true);
//	if( !bypass ) LOGREG("ByPassRegKey: not bypassing", NULL, (LPCWSTR)sect.c_str(), true);
#endif

	return bypass;
}

// ----------------------------------------------------------------------------
bool ByPassRegKey2(HKEY hKey, LPCWSTR subKey, wstring& sect)
{
//	if( !gRegCheckSkip ) return false;

//	wstring sect;
//	bool    bypass = InList(hKey, subKey, true, gRegExcludesW, &gRegIncludesW, sect);
	bool    bypass = gRegExcludeAll;
	bool    okay   = hKeySect(hKey, subKey, sect);

	if( !gRegCheckSkip ) return false;

	if( okay )
	{
		size_t  pathlen = sect.size (), itlen;
		LPCWSTR fulpath = sect.c_str();

		if( !bypass )
		{
			cwstringAIt bIt = gRegExcludesW.begin(), eIt = gRegExcludesW.end(), it;

			for( it = bIt; it != eIt; ++it )
			{
				itlen = it->size();

				if( pathlen >= itlen && _wcsnicmp(fulpath, it->c_str(), itlen) == 0 )
				{
					if( (pathlen == itlen) ||
						(pathlen >  itlen  && fulpath[itlen] == L'\\') )
					{
						bypass = true;
						break;
					}
				}
			}
		}

		if( bypass )
		{
			cwstringAIt bIt = gRegIncludesW.begin(), eIt = gRegIncludesW.end(), it;

			for( it = bIt; it != eIt; ++it )
			{
				itlen = it->size();

				if( pathlen >= itlen && _wcsnicmp(fulpath, it->c_str(), itlen) == 0 )
				{
					if( (pathlen == itlen) ||
						(pathlen >  itlen  && fulpath[itlen] == L'\\') )
					{
						bypass = false;
						break;
					}
				}
			}
		}
	}
#ifdef _LOGREG
	else
	{
		LOGREG("===== ByPassRegKey: couldn't get key's name", hKey, subKey, true);
	}
#endif

#ifdef _LOGREG
	if(  bypass ) LOGREG("ByPassRegKey: bypassing",     NULL, (LPCWSTR)sect.c_str(), true);
//	if( !bypass ) LOGREG("ByPassRegKey: not bypassing", NULL, (LPCWSTR)sect.c_str(), true);
#endif

	return bypass;
}

// ----------------------------------------------------------------------------
bool ByPassRegKey(HKEY hKey, LPCVOID subKey, bool ansi)
{
	if( !gRegCheckSkip ) return false;

	return ansi ? ByPassRegKey(hKey, (LPCSTR) subKey) :
				  ByPassRegKey(hKey, (LPCWSTR)subKey);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IgnoreRegKey(castring& sect)
{
	bool gRegCheckIgnDel =   gRegIgnDelsA.size() > 0;
	if( !gRegCheckIgnore && !gRegCheckIgnDel ) return false;

	bool ignore =  InList(sect, true, gRegIgnoresA);
	if( !ignore && gRegCheckIgnDel )
	{
		LockMemReg();
		ignore  =  InList(sect, true, gRegIgnDelsA);
		UnlockMemReg();
	}

	return ignore;
}

// ----------------------------------------------------------------------------
bool IgnoreRegKey(cwstring& sect)
{
	bool gRegCheckIgnDel =   gRegIgnDelsW.size() > 0;
	if( !gRegCheckIgnore && !gRegCheckIgnDel ) return false;

	bool ignore =  InList(sect, true, gRegIgnoresW);
	if( !ignore && gRegCheckIgnDel )
	{
		LockMemReg();
		ignore  =  InList(sect, true, gRegIgnDelsW);
		UnlockMemReg();
	}

	return ignore;
}

// ----------------------------------------------------------------------------
inline bool IgnoreRegKey(HKEY hKey, LPCSTR subKey)
{
	bool gRegCheckIgnDel =   gRegIgnDelsA.size() > 0;
	if( !gRegCheckIgnore && !gRegCheckIgnDel ) return false;

	astring sect;
	bool    okay = hKeySect(hKey, subKey, sect), ignore = false;
	if(     okay ) ignore = IgnoreRegKey(sect);

#ifdef _LOGREG
	if( ignore ) LOGREG("IgnoreRegKey: ignoring", NULL, (LPCSTR)NULL, true);
#endif

	return ignore;
}

// ----------------------------------------------------------------------------
inline bool IgnoreRegKey(HKEY hKey, LPCWSTR subKey)
{
	bool gRegCheckIgnDel =   gRegIgnDelsW.size() > 0;
	if( !gRegCheckIgnore && !gRegCheckIgnDel ) return false;

	wstring sect;
	bool    okay = hKeySect(hKey, subKey, sect), ignore = false;
	if(     okay ) ignore = IgnoreRegKey(sect);

#ifdef _LOGREG
	if( ignore ) LOGREG("IgnoreRegKey: ignoring", NULL, (LPCSTR)NULL, true);
#endif

	return ignore;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool TmpDotRegKey(castring& sect)
{
	if( !gRegCheckTemp ) return false;

	bool temp =  gDotRegExcludesA.size() == 1 && gDotRegExcludesA[0] == "*";
	if(  temp == false ) temp = InList(sect, true, gDotRegExcludesA);
	if(  temp )          temp = InList(sect, true, gDotRegIncludesA) == false;

#ifdef _LOGREG
	if(  temp )  LOGREG("TmpDotRegKey: tempifying", NULL, (LPCSTR)NULL, true);
#endif

	return temp;
}

// ----------------------------------------------------------------------------
bool TmpDotRegKey(cwstring& sect)
{
	if( !gRegCheckTemp ) return false;

	bool temp =  gDotRegExcludesA.size() == 1 && gDotRegExcludesA[0] == "*";
	if(  temp == false ) temp = InList(sect, true, gDotRegExcludesW);
	if(  temp )          temp = InList(sect, true, gDotRegIncludesW) == false;

#ifdef _LOGREG
	if(  temp )  LOGREG("TmpDotRegKey: tempifying", NULL, (LPCSTR)NULL, true);
#endif

	return temp;
}

#ifdef WFSPLUGIN
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace tokensMap // for cross OS version consistency
{

static int foldbads[] = {  0, 41, 42, 44 };
static int foldokas[] = { 16, 37, 38, 43 };

int get(int fold)
{
	for( int o = 0; o < SIZEOF(foldokas); o++ )
	{
		if( fold == foldbads[o] )
		{
			fold =  foldokas[o];
			break;
		}
	}

	return wfs::gsysFoldersMap.getMapFolder(fold);
}

}; // namespace tokensMap

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool TokensRegKey(castring& key, castring& val)
{
#ifdef _LOGREG
	astring path = key + "\\" + val;
#endif

	if( !gRegCheckToken )
	{
		LOGREG("TokensRegKey: tokenizable", NULL, path.c_str(), true);
		return true;
	}

	bool token  = true;
	bool exclud = gRegTokExcludesA.size() == 1 && gRegTokExcludesA[0] == "*";
	if( !exclud ) exclud = InList(key, true, gRegTokExcludesA);
	if(  exclud )
	{
		token      = false;
		castringAIt  begIt = gRegTokIncludesA.begin(), endIt = gRegTokIncludesA.end();
		if( begIt != endIt )
		{
			CHAR   itlst;
			size_t keylen = key.size(),  toklen = keylen+val.size()+1, itlen;
			LPCSTR keystr = key.c_str(), valstr = val.c_str(), itstr,  itkey;

			for( castringAIt it = begIt; it != endIt; ++it )
			{
				itlen =   it->size();
				itstr =   it->c_str();
				itlst = *(itstr+itlen-1);
				itkey =   itstr+keylen;

				if( itlst == '"' || itlst == '@' ) // treat as key\val path
				{
					if( (itlen  == toklen) && (_strnicmp(itstr,   keystr, keylen) == 0) &&
						(*itkey == '\\')   && (_stricmp (itkey+1, valstr)         == 0) )
					{
						token = true;
						break;
					}
				}
//				else if( BeginsWith(key, it) )     // treat as just a key path
				else if( BeginsWith(key.c_str(), key.size(), it) ) // treat as just a key path
				{
					token = true;
					break;
				}
			}
		}
	}

#ifdef _LOGREG
	if(  token ) LOGREG("TokensRegKey: tokenizable",     NULL, path.c_str(), true);
	if( !token ) LOGREG("TokensRegKey: not tokenizable", NULL, path.c_str(), true);
#endif

	return token;
}

// ----------------------------------------------------------------------------
bool TokensRegKey(cwstring& key, cwstring& val)
{
#ifdef _LOGREG
	wstring path = key + L"\\" + val;
#endif

	if( !gRegCheckToken )
	{
		LOGREG("TokensRegKey: tokenizable", NULL, path.c_str(), true);
		return true;
	}

	bool token  = true;
	bool exclud = gRegTokExcludesW.size() == 1 && gRegTokExcludesW[0] == L"*";
	if( !exclud ) exclud = InList(key, true, gRegTokExcludesW);
	if(  exclud )
	{
		token              = false;
		cwstringAIt  begIt = gRegTokIncludesW.begin(), endIt = gRegTokIncludesW.end();
		if( begIt != endIt )
		{
			WCHAR   itlst;
			size_t  keylen = key.size(),  toklen = keylen+val.size()+1, itlen;
			LPCWSTR keystr = key.c_str(), valstr = val.c_str(), itstr,  itkey;

			for( cwstringAIt it = begIt; it != endIt; ++it )
			{
				itlen =   it->size();
				itstr =   it->c_str();
				itlst = *(itstr+itlen-1);
				itkey =   itstr+keylen;

				if( itlst == L'"' || itlst == L'@' ) // treat as key\val path
				{
					if( (itlen  == toklen) && (_wcsnicmp(itstr, keystr, keylen) == 0) &&
						(*itkey == L'\\')  && (_wcsicmp (itkey+1, valstr)       == 0) )
					{
						token = true;
						break;
					}
				}
//				else if( BeginsWith(key, it) )       // treat as just a key path
				else if( BeginsWith(key.c_str(), key.size(), it) ) // treat as just a key path
				{
					token = true;
					break;
				}
			}
		}
	}

#ifdef _LOGREG
	if(  token ) LOGREG("TokensRegKey: tokenizable",     NULL, path.c_str(), true);
	if( !token ) LOGREG("TokensRegKey: not tokenizable", NULL, path.c_str(), true);
#endif

	return token;
}

#ifdef USENEWSFSEARCH2
// ----------------------------------------------------------------------------
BYTE* TokenizeRegVal(castring& key, castring& val, CONST BYTE* data, DWORD& size)
{
	if( !key.size() || !val.size() || !TokensRegKey(key, val) ) return NULL;

	int               fold;
	CHAR              pth[MAXPATH], tok[16];
	astring           str = (LPCSTR)data, lwr;
	wfs::csysFolderIt bIt = wfs::gsysFolders.begin(), eIt = wfs::gsysFolders.end(), it;
	size_t            pos = 0;
	bool              chg = false;

	CHAR*     tmp = new CHAR[str.size()+1];
	strcpy   (tmp,  str.c_str());
	_strlwr  (tmp);
	lwr =     tmp;
	delete [] tmp;

	for( it = bIt; it != eIt; ++it )
	{
//		fold = it->second.fold;
		fold = tokensMap::get(it->first.fold);

		 strcpy(pth, WCharToChar(it->second.path).c_str());
		_strlwr(pth);
//		_snprintf(tok, SIZEOF(tok), "%%JPE%02d%c%%", it->second.fold, it->second.flgs & wfs::sysFolderD::LongForm ? 'L' : 'S');
//		_snprintf(tok, SIZEOF(tok), "%%JPE%02d%c%%", it->first.fold, it->second.flgs & wfs::sysFolderD::LongForm ? 'L' : 'S');
		_snprintf(tok, SIZEOF(tok), "%%JPE%02d%c%%", fold, it->second.flgs & wfs::sysFolderD::LongForm ? 'L' : 'S');

		pos = 0;
		while( (pos = lwr.find(pth, pos)) != astring::npos )
		{
			#ifdef _LOGREG
			if( !chg )
			LOGREG("TokenizeRegVal: detokenized string",         NULL, (LPCSTR)data, true);
			LOGREG("TokenizeRegVal: special folder number path", NULL, pth,          true);
			#endif
			lwr.replace(pos, it->second.plen, tok);
			str.replace(pos, it->second.plen, tok);
			chg = true;
		}
	}

	BYTE* ret = NULL;

	if( chg )
	{
		size = (str.size()+1)*sizeof(CHAR);
		ret  =  new BYTE[size];
		memcpy (ret, str.c_str(), size);
		LOGREG ("TokenizeRegVal: tokenized string", NULL, (LPCSTR)ret, true);
	}

	return ret;
}

// ----------------------------------------------------------------------------
BYTE* TokenizeRegVal(cwstring& key, cwstring& val, CONST BYTE* data, DWORD& size)
{
	if( !key.size() || !val.size() || !TokensRegKey(key, val) ) return NULL;

	int               fold;
	WCHAR             pth[MAXPATH],  tok[16];
	wstring           str = (LPCWSTR)data, lwr;
	wfs::csysFolderIt bIt = wfs::gsysFolders.begin(), eIt = wfs::gsysFolders.end(), it;
	size_t            pos = 0;
	bool              chg = false;

	WCHAR*    tmp = new WCHAR[str.size()+1];
	wcscpy   (tmp, str.c_str());
	_wcslwr  (tmp);
	lwr =     tmp;
	delete [] tmp;

	for( it = bIt; it != eIt; ++it )
	{
//		fold = it->second.fold;
		fold = tokensMap::get(it->first.fold);

		 wcscpy(pth, it->second.path.c_str());
		_wcslwr(pth);
//		_snwprintf(tok, SIZEOF(tok), L"%%JPE%02d%c%%", it->second.fold, it->second.flgs & wfs::sysFolderD::LongForm ? L'L' : L'S');
//		_snwprintf(tok, SIZEOF(tok), L"%%JPE%02d%c%%", it->first.fold, it->second.flgs & wfs::sysFolderD::LongForm ? L'L' : L'S');
		_snwprintf(tok, SIZEOF(tok), L"%%JPE%02d%c%%", fold, it->second.flgs & wfs::sysFolderD::LongForm ? L'L' : L'S');

		pos = 0;
		while( (pos = lwr.find(pth, pos)) != wstring::npos )
		{
			#ifdef _LOGREG
			if( !chg )
			LOGREG("TokenizeRegVal: detokenized string",         NULL, (LPCWSTR)data, true);
			LOGREG("TokenizeRegVal: special folder number path", NULL, pth,           true);
			#endif
			lwr.replace(pos, it->second.plen, tok);
			str.replace(pos, it->second.plen, tok);
			chg = true;
		}
	}

	BYTE* ret = NULL;

	if( chg )
	{
		size = (str.size()+1)*sizeof(WCHAR);
		ret  =  new BYTE[size];
		memcpy (ret, str.c_str(), size);
		LOGREG ("TokenizeRegVal: tokenized string", NULL, (LPCWSTR)ret, true);
	}

	return ret;
}

// ----------------------------------------------------------------------------
astring DeTokenizeRegVal(castring& key, castring& val, LPSTR data, DWORD bsiz, DWORD osiz, DWORD& size)
{
	astring ret;
	if( !key.size() || !val.size() || !data || size <= 9 ) return ret;

	bool              lng;
	size_t            fld;
	size_t            pos = 0;
	astring           str = data;
	astring           itp;
	castring*         pth;
	wfs::csysFolderIt bIt = wfs::gsysFolders.begin(), eIt = wfs::gsysFolders.end(), it;

	while( (pos = str.find("%JPE", pos)) != astring::npos )
	{
		if( str[pos+4] <  '0' || str[pos+4] >  '9'  ||
			str[pos+5] <  '0' || str[pos+5] >  '9'  ||
		   (str[pos+6] != 'L' && str[pos+6] != 'S') || str[pos+7] != '%' ) break;

		fld = atoi(&str[pos+4]);
		lng = str[pos+6] == 'L';
		fld = wfs::gsysFoldersMap.getSysFolder(fld);

		for( it = bIt; it != eIt; ++it )
		{
//			if(  it->second.fold != fld ) continue;
			if(  it->first.fold != fld ) continue;
			if(  lng && !(it->second.flgs && wfs::sysFolderD::LongForm)  ) continue;
			if( !lng && !(it->second.flgs && wfs::sysFolderD::ShortForm) ) continue;

			itp = WCharToChar(it->second.path);
			pth = &itp;

			#ifdef _LOGREG
			if( !ret.size() )
			LOGREG("DeTokenizeRegVal: tokenized string",           NULL, data,         true);
			LOGREG("DeTokenizeRegVal: special folder number path", NULL, pth->c_str(), true);
			#endif

			str.replace(pos,  8, *pth);
//			size = max(bsiz,  str.size());
			size = str.size() + 1;
			ret  = str;
		}

		pos += 8;
	}

	if( ret.size() && osiz > size )
	{
		strcpy(data, str.c_str());
		LOGREG("DeTokenizeRegVal: detokenized string", NULL, data, true);
	}

	return ret;
}

// ----------------------------------------------------------------------------
wstring DeTokenizeRegVal(cwstring& key, cwstring& val, LPWSTR data, DWORD bsiz, DWORD osiz, DWORD& size)
{
	wstring ret;
	if( !key.size() || !val.size() || !data || size <= 9*sizeof(WCHAR) ) return ret;

	bool              lng;
	size_t            fld;
	size_t            pos = 0;
	wstring           str = data;
	cwstring*         pth;
	wfs::csysFolderIt bIt = wfs::gsysFolders.begin(), eIt = wfs::gsysFolders.end(), it;

	while( (pos = str.find(L"%JPE", pos)) != wstring::npos )
	{
		if( str[pos+4] <  L'0' || str[pos+4] >  L'9'  ||
			str[pos+5] <  L'0' || str[pos+5] >  L'9'  ||
		   (str[pos+6] != L'L' && str[pos+6] != L'S') || str[pos+7] != L'%' ) break;

		fld = _wtoi(&str[pos+4]);
		lng =  str[pos+6] == L'L';
		fld =  wfs::gsysFoldersMap.getSysFolder(fld);

		for( it = bIt; it != eIt; ++it )
		{
//			if(  it->second.fold != fld ) continue;
			if(  it->first.fold != fld ) continue;
			if(  lng && !(it->second.flgs && wfs::sysFolderD::LongForm)  ) continue;
			if( !lng && !(it->second.flgs && wfs::sysFolderD::ShortForm) ) continue;

			pth = &it->second.path;

			#ifdef _LOGREG
			if( !ret.size() )
			LOGREG("DeTokenizeRegVal: tokenized string",           NULL, data,         true);
			LOGREG("DeTokenizeRegVal: special folder number path", NULL, pth->c_str(), true);
			#endif

			str.replace(pos,   8, *pth);
//			size =  max(bsiz,  str.size());
			size = (str.size() + 1)*sizeof(WCHAR);
			ret  =  str;
		}

		pos += 8;
	}

	if( ret.size() && osiz > size )
	{
		wcscpy(data, str.c_str());
		LOGREG("DeTokenizeRegVal: detokenized string", NULL, data, true);
	}

	return ret;
}

#else // USENEWSFSEARCH2

// ----------------------------------------------------------------------------
BYTE* TokenizeRegVal(castring& key, castring& val, CONST BYTE* data, DWORD& size)
{
	if( !key.size() || !val.size() || !TokensRegKey(key, val) ) return NULL;

	int               fold;
	CHAR              pth[MAXPATH], tok[16];
	astring           str = (LPCSTR)data, lwr;
	wfs::csysFolderIt bIt = wfs::gsysFolders.begin(), eIt = wfs::gsysFolders.end(), it;
	size_t            pos = 0;
	bool              chg = false;

	CHAR*     tmp = new CHAR[str.size()+1];
	strcpy   (tmp, str.c_str());
	_strlwr  (tmp);
	lwr =     tmp;
	delete [] tmp;

	for( it = bIt; it != eIt; ++it )
	{
		fold = (int)tokensMap::get((int)it->number);

		 strcpy(pth, it->longPathA.c_str());
		_strlwr(pth);
//		_snprintf(tok, SIZEOF(tok), "%%JPE%02d%c%%", it->number, 'L');
		_snprintf(tok, SIZEOF(tok), "%%JPE%02d%c%%", fold, 'L');

		pos = 0;
		while( (pos = lwr.find(pth, pos)) != astring::npos )
		{
			#ifdef _LOGREG
			if( !chg )
			LOGREG("TokenizeRegVal: detokenized string",         NULL, (LPCSTR)data, true);
			LOGREG("TokenizeRegVal: special folder number path", NULL, pth,          true);
			#endif
			lwr.replace(pos, it->longLen, tok);
			str.replace(pos, it->longLen, tok);
			chg = true;
		}

		 strcpy(pth, it->shrtPathA.c_str());
		_strlwr(pth);
//		_snprintf(tok, SIZEOF(tok), "%%JPE%02d%c%%", it->number, 'S');
		_snprintf(tok, SIZEOF(tok), "%%JPE%02d%c%%", fold, 'S');

		pos = 0;
		while( (pos = lwr.find(pth, pos)) != astring::npos )
		{
			#ifdef _LOGREG
			if( !chg )
			LOGREG("TokenizeRegVal: detokenized string",         NULL, (LPCSTR)data, true);
			LOGREG("TokenizeRegVal: special folder number path", NULL, pth,          true);
			#endif
			lwr.replace(pos, it->shrtLen, tok);
			str.replace(pos, it->shrtLen, tok);
			chg = true;
		}
	}

	BYTE* ret = NULL;

	if( chg )
	{
		size = (DWORD)((str.size()+1)*sizeof(CHAR));
		ret  =  new BYTE[size];
		memcpy (ret, str.c_str(), size);
		LOGREG ("TokenizeRegVal: tokenized string", NULL, (LPCSTR)ret, true);
	}

	return ret;
}

// ----------------------------------------------------------------------------
BYTE* TokenizeRegVal(cwstring& key, cwstring& val, CONST BYTE* data, DWORD& size)
{
	if( !key.size() || !val.size() || !TokensRegKey(key, val) ) return NULL;

	int               fold;
	WCHAR             pth[MAXPATH],  tok[16];
	wstring           str = (LPCWSTR)data, lwr;
	wfs::csysFolderIt bIt = wfs::gsysFolders.begin(), eIt = wfs::gsysFolders.end(), it;
	size_t            pos = 0;
	bool              chg = false;

	WCHAR*    tmp = new WCHAR[str.size()+1];
	wcscpy   (tmp, str.c_str());
	_wcslwr  (tmp);
	lwr =     tmp;
	delete [] tmp;

	for( it = bIt; it != eIt; ++it )
	{
		fold = (int)tokensMap::get((int)it->number);

		 wcscpy(pth, it->longPathW.c_str());
		_wcslwr(pth);
//		_snwprintf(tok, SIZEOF(tok), L"%%JPE%02d%c%%", it->number, L'L');
		_snwprintf(tok, SIZEOF(tok), L"%%JPE%02d%c%%", fold, L'L');

		pos = 0;
		while( (pos = lwr.find(pth, pos)) != wstring::npos )
		{
			#ifdef _LOGREG
			if( !chg )
			LOGREG("TokenizeRegVal: detokenized string",         NULL, (LPCWSTR)data, true);
			LOGREG("TokenizeRegVal: special folder number path", NULL, pth,           true);
			#endif
			lwr.replace(pos, it->longLen, tok);
			str.replace(pos, it->longLen, tok);
			chg = true;
		}

		 wcscpy(pth, it->shrtPathW.c_str());
		_wcslwr(pth);
//		_snwprintf(tok, SIZEOF(tok), L"%%JPE%02d%c%%", it->number, L'S');
		_snwprintf(tok, SIZEOF(tok), L"%%JPE%02d%c%%", fold, L'S');

		pos = 0;
		while( (pos = lwr.find(pth, pos)) != wstring::npos )
		{
			#ifdef _LOGREG
			if( !chg )
			LOGREG("TokenizeRegVal: detokenized string",         NULL, (LPCWSTR)data, true);
			LOGREG("TokenizeRegVal: special folder number path", NULL, pth,           true);
			#endif
			lwr.replace(pos, it->shrtLen, tok);
			str.replace(pos, it->shrtLen, tok);
			chg = true;
		}
	}

	BYTE* ret = NULL;

	if( chg )
	{
		size = (DWORD)((str.size()+1)*sizeof(WCHAR));
		ret  =  new BYTE[size];
		memcpy (ret, str.c_str(), size);
		LOGREG ("TokenizeRegVal: tokenized string", NULL, (LPCWSTR)ret, true);
	}

	return ret;
}

// ----------------------------------------------------------------------------
astring DeTokenizeRegVal(castring& key, castring& val, LPSTR data, DWORD bsiz, DWORD osiz, DWORD& size)
{
	astring ret;
	if( !key.size() || !val.size() || !data || size <= 9 ) return ret;

	size_t            fld;
	size_t            pos = 0;
	astring           str = data;
	castring*         pth;
	wfs::csysFolderIt bIt = wfs::gsysFolders.begin(), eIt = wfs::gsysFolders.end(), it;

	while( (pos = str.find("%JPE", pos)) != astring::npos )
	{
		if( str[pos+4] <  '0' || str[pos+4] >  '9'  ||
			str[pos+5] <  '0' || str[pos+5] >  '9'  ||
		   (str[pos+6] != 'L' && str[pos+6] != 'S') || str[pos+7] != '%' ) break;

		fld = atoi(&str[pos+4]);
		fld = wfs::gsysFoldersMap.getSysFolder((int)fld);

		for( it = bIt; it != eIt; ++it )
		{
			if( it->number != fld ) continue;

			pth = str[pos+6] == 'L' ? &it->longPathA : &it->shrtPathA;

			#ifdef _LOGREG
			if( !ret.size() )
			LOGREG("DeTokenizeRegVal: tokenized string",           NULL, data,         true);
			LOGREG("DeTokenizeRegVal: special folder number path", NULL, pth->c_str(), true);
			#endif

			str.replace(pos, 8, *pth);
//			size = (DWORD)max(bsiz, str.size());
			size = (DWORD)(str.size() + 1);
			ret  = str;
		}

		pos += 8;
	}

	if( ret.size() && osiz > size )
	{
		strcpy(data, str.c_str());
		LOGREG("DeTokenizeRegVal: detokenized string", NULL, data, true);
	}

	return ret;
}

// ----------------------------------------------------------------------------
wstring DeTokenizeRegVal(cwstring& key, cwstring& val, LPWSTR data, DWORD bsiz, DWORD osiz, DWORD& size)
{
	wstring ret;
	if( !key.size() || !val.size() || !data || size <= 9*sizeof(WCHAR) ) return ret;

	size_t            fld;
	size_t            pos = 0;
	wstring           str = data;
	cwstring*         pth;
	wfs::csysFolderIt bIt = wfs::gsysFolders.begin(), eIt = wfs::gsysFolders.end(), it;

	while( (pos = str.find(L"%JPE", pos)) != wstring::npos )
	{
		if( str[pos+4] <  L'0' || str[pos+4] >  L'9'  ||
			str[pos+5] <  L'0' || str[pos+5] >  L'9'  ||
		   (str[pos+6] != L'L' && str[pos+6] != L'S') || str[pos+7] != L'%' ) break;

		fld = _wtoi(&str[pos+4]);
		fld = wfs::gsysFoldersMap.getSysFolder((int)fld);

		for( it = bIt; it != eIt; ++it )
		{
			if( it->number != fld ) continue;

			pth = str[pos+6] == L'L' ? &it->longPathW : &it->shrtPathW;

			#ifdef _LOGREG
			if( !ret.size() )
			LOGREG("DeTokenizeRegVal: tokenized string",           NULL, data,         true);
			LOGREG("DeTokenizeRegVal: special folder number path", NULL, pth->c_str(), true);
			#endif

			str.replace(pos, 8, *pth);
//			size = (DWORD)max(bsiz, str.size());
			size = (DWORD)((str.size() + 1)*sizeof(WCHAR));
			ret  = str;
		}

		pos += 8;
	}

	if( ret.size() && osiz > size )
	{
		wcscpy(data, str.c_str());
		LOGREG("DeTokenizeRegVal: detokenized string", NULL, data, true);
	}

	return ret;
}

#endif // USENEWSFSEARCH2
#endif // WFSPLUGIN

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline LPCSTR GetPrfA()
{
	return gportregA;
}

// ----------------------------------------------------------------------------
inline LPCWSTR GetPrfW()
{
	return gportregW;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool RegProfileSet(bool& userMemReg)
{
	FILE*   file    = NULL;
	bool    binary  = false;
#ifdef _JPEANSI
	LPCSTR  profile = GetPrfA();
#else
	LPCWSTR profile = GetPrfW();
#endif
	userMemReg      = true;

//#ifdef REGDBASE
	gMemKeys.Init(profile);
//#endif

	LockMemRegFile();

#ifdef _JPEANSI
	if( (file =   fopen(profile,  "rb")) == NULL )
#else
	if( (file = _wfopen(profile, L"rb")) == NULL )
#endif
	{
		LOGTOINI("RegProfileSet: ***** FAILED TO OPEN .REG FILE *****", true);
		LOGTOINI(profile, true);
		LOGTOINI("RegProfileSet: ************************************", true);

		if( gPipeData.memReg < 4 )
			CreateDirHierarchy(profile, NULL);

		if( gPipeData.memReg < 2 )
		{
#ifdef _JPEANSI
			if( file =   fopen(profile,  "wb") )
#else
			if( file = _wfopen(profile, L"wb") )
#endif
			{
				LPCSTR hdr  = "Windows Registry Editor Version 5.00\x0d\x0a\x0d\x0a";
				fwrite(hdr, 1, strlen(hdr), file);

				LOGTOINI("RegProfileSet: ***** CREATED NEW .REG FILE *****", true);
				LOGTOINI(profile, true);
				LOGTOINI("RegProfileSet: *********************************", true);
			}
		}
		else
			binary = gPipeData.memReg == 3 || gPipeData.memReg == 5;
	}
	else
	{
		BYTE   buf[4];
		LPCSTR filhdr = "JPE";

		binary = true;
		fread(buf, sizeof(buf), 1, file);

//		for( int b = 0; b < (int)sizeof(buf); b++ )
		for( int b = 0; b < (int)sizeof(buf)-1; b++ ) // ignore version # for now
		{
			if( buf[b] != filhdr[b] )
			{
				binary  = false;
				break;
			}
		}

		if( binary )
		{
			if( gPipeData.memReg == 4 )
			{
				gPipeData.memReg =  5;
				LOGTOINI("RegProfileSet: ***** FOUND BINARY .REG FILE WHEN TEXT (NO WRITE) SPECIFIED *****", true);
				LOGTOINI("RegProfileSet: ***** SWITCHING TO IN-MEMORY BINARY *****", true);
				LOGTOINI(profile, true);
				userMemReg = false;
			}
			else
			if( gPipeData.memReg <  3 )
			{
				gPipeData.memReg =  2;
				LOGTOINI("RegProfileSet: ***** FOUND BINARY .REG FILE WHEN TEXT (WRITE) SPECIFIED *****", true);
				LOGTOINI("RegProfileSet: ***** SWITCHING TO IN-MEMORY TEXT SO THAT IT WILL GET CONVERTED BACK AT APP END *****", true);
				LOGTOINI(profile, true);
				userMemReg = false;
			}
		}
	}

	if( file )
		fclose(file);

	UnlockMemRegFile();

	return binary;
}

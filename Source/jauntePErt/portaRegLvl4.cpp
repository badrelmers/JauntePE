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

// 4th-level support functions (ini file functions)

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD GetIniString(castring& sect, LPCSTR key, LPCSTR def, LPSTR ret, DWORD retsize)
{
	int     ssz = sect.size();
	astring app = ssz ? GetIniSect(sect) : "";

#ifdef _LOGGETS
	{
		int       len = app.size() + (key ? strlen(key) : 0) + (def ? strlen(def) : 0) + 1024;
		CHAR*     msg = new CHAR[len+1];
		sprintf  (msg,  "GetIniString: app=\"%s\", key=\"%s\", def=\"%s\", ret=%s, retsize=%lu",
				  app.c_str(), key ? key : "<null>", def ? def : "<null>", ret ? "<passed>" : "<null>", retsize);
		LOGGET   (msg, true);
		delete [] msg;
	}
#endif

	if( ret && retsize )
	{
		ZeroMemory(ret, retsize);

		ByPassWFSBeg();
		DWORD siz = GetPrivateProfileStringA(ssz ? app.c_str() : NULL, key, def, ret, retsize, GetPrfA());
		ByPassWFSEnd();
		return siz;
	}

	return ssz && key ? retsize - 1 : retsize - 2;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
DWORD GetIniString(cwstring& sect, LPCWSTR key, LPCWSTR def, LPWSTR ret, DWORD retsize)
{
	int     ssz = sect.size();
	wstring app = ssz ? GetIniSect(sect) : L"";

#ifdef _LOGGETS
	{
		int       len = app.size() + (key ? wcslen(key) : 0) + (def ? wcslen(def) : 0) + 1024;
		WCHAR*    msg = new WCHAR[len+1];
		swprintf (msg,  L"GetIniString: app=\"%s\", key=\"%s\", def=\"%s\", ret=%s, retsize=%lu",
				  app.c_str(), key ? key : L"<null>", def ? def : L"<null>", ret ? L"<passed>" : L"<null>", retsize);
		LOGGET   (msg, true);
		delete [] msg;
	}
#endif

	if( ret && retsize )
	{
		ZeroMemory(ret, retsize);

		ByPassWFSBeg();
		DWORD siz = ntGetPrivateProfileStringW(ssz ? app.c_str() : NULL, key, def, ret, retsize, GetPrfW());
		ByPassWFSEnd();
		return siz;
	}

	return ssz && key ? retsize - 1 : retsize - 2;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL SetIniString(castring& sect, LPCSTR key, LPCSTR val)
{
	BOOL ret = TRUE;

#ifdef WFSPLUGIN
	if( !gByPassWFS )
#endif
	{
		astring app = GetIniSect(sect);

		// see if it's possible to bypass the write by comparing the to-be-written
		// string against what's in the ini, if anything

		if( app.size() && key && *key && val && *val )
		{
			int   lenstr = strlen(val) + 1;
			CHAR* inistr = new CHAR[lenstr + 1];

			ByPassWFSBeg();
			GetPrivateProfileStringA(app.c_str(), key, "", inistr, lenstr, GetPrfA());
			ByPassWFSEnd();

			if( strcmp(val, inistr) ) ret = FALSE;

			LOGGET("***** SETINISTRING: comparing to-be-written against ini *****", true);
			LOGGET(app.c_str(), true);
			LOGGET(key,         true);
			LOGGET(val,         true);
			LOGGET(inistr,      true);
			LOGGET(ret ? "SAME - NOT WRITTEN" : "DIFF - WRITTEN", true);
			LOGGET("*************************************************************", true);

			delete [] inistr;

			if( ret )
				return TRUE;
		}

		ByPassWFSBeg();
		ret = WritePrivateProfileStringA(app.c_str(), key, val, GetPrfA());
		ByPassWFSEnd();
	}

	return ret;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
BOOL SetIniString(cwstring& sect, LPCWSTR key, LPCWSTR val)
{
	BOOL ret = TRUE;

#ifdef WFSPLUGIN
	if( !gByPassWFS )
#endif
	{
		wstring app = GetIniSect(sect);

		// see if it's possible to bypass the write by comparing the to-be-written
		// string against what's in the ini, if anything

		if( app.size() && key && *key && val && *val )
		{
			int    lenstr = wcslen(val) + 1;
			WCHAR* inistr = new WCHAR[lenstr+1];

			ByPassWFSBeg();
			ntGetPrivateProfileStringW(app.c_str(), key, L"", inistr, lenstr, GetPrfW());
			ByPassWFSEnd();

			if( wcscmp(val, inistr) ) ret = FALSE;

			LOGGET("***** SETINISTRING: comparing to-be-written against ini *****", true);
			LOGGET(app.c_str(), true);
			LOGGET(key,         true);
			LOGGET(val,         true);
			LOGGET(inistr,      true);
			LOGGET(ret ? "SAME - NOT WRITTEN" : "DIFF - WRITTEN", true);
			LOGGET("*************************************************************", true);

			delete [] inistr;

			if( ret )
				return TRUE;
		}

		ByPassWFSBeg();
		ret = ntWritePrivateProfileStringW(app.c_str(), key, val, GetPrfW());
		ByPassWFSEnd();
	}

	return ret;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL SetIniSection(castring& sect, LPCSTR val)
{
	BOOL ret = TRUE;

#ifdef WFSPLUGIN
	if( !gByPassWFS )
#endif
	{
		astring app = GetIniSect(sect);

		ByPassWFSBeg();
		ret = WritePrivateProfileSectionA(app.c_str(), val, GetPrfA());
		ByPassWFSEnd();
	}

	return ret;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
BOOL SetIniSection(cwstring& sect, LPCWSTR val)
{
	BOOL ret = TRUE;

#ifdef WFSPLUGIN
	if( !gByPassWFS )
#endif
	{
		wstring app = GetIniSect(sect);

		ByPassWFSBeg();
		ret = ntWritePrivateProfileSectionW(app.c_str(), val, GetPrfW());
		ByPassWFSEnd();
	}

	return ret;
}
#endif

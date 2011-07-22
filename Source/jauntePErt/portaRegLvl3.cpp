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

// 3rd-level support functions

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring GetKeyA(HKEY hKey);
wstring GetKeyW(HKEY hKey);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline void CatKeySub(LPSTR key, LPCSTR subKey)
{
	if( key && subKey && *subKey )
	{
		strcat(key, "\\");
		strcat(key, subKey);
		if( subKey[strlen(subKey)-1] == '\\' )
			key   [strlen(key)   -1] =  '\0';
	}
}

// ----------------------------------------------------------------------------
inline void CatKeySub(LPWSTR key, LPCWSTR subKey)
{
	if( key && subKey && *subKey )
	{
		wcscat(key, L"\\");
		wcscat(key, subKey);
		if( subKey[wcslen(subKey)-1] == L'\\' )
			key   [wcslen(key)   -1] =  L'\0';
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline void CatKeySub(astring& key, LPCSTR subKey)
{
	if( key.size() && subKey && *subKey )
	{
		key += "\\";
		key += subKey;
		if( subKey[strlen(subKey)-1] == '\\' )
			key = key.substr(0, key.size()-1);
	}
}

// ----------------------------------------------------------------------------
inline void CatKeySub(wstring& key, LPCWSTR subKey)
{
	if( key.size() && subKey && *subKey )
	{
		key += L"\\";
		key += subKey;
		if( subKey[wcslen(subKey)-1] == L'\\' )
			key = key.substr(0, key.size()-1);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline void CatKeySub(astring& key, const astring& subKey)
{
	if( key.size() )
	{
		size_t sklen = subKey.size();

		if( sklen )
		{
			key += "\\";
			key += subKey;
			if( subKey[sklen-1] == '\\' )
				key = key.substr(0, key.size()-1);
		}
	}
}

// ----------------------------------------------------------------------------
inline void CatKeySub(wstring& key, const wstring& subKey)
{
	if( key.size() )
	{
		size_t sklen = subKey.size();

		if( sklen )
		{
			key += L"\\";
			key += subKey;
			if( subKey[sklen-1] == L'\\' )
				key = key.substr(0, key.size()-1);
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define LKEY_CLASSES_ROOT                0x80000000
#define LKEY_CURRENT_USER                0x80000001
#define LKEY_LOCAL_MACHINE               0x80000002
#define LKEY_USERS                       0x80000003
#define LKEY_PERFORMANCE_DATA            0x80000004
#define LKEY_CURRENT_CONFIG              0x80000005
#define LKEY_DYN_DATA                    0x80000006
#define LKEY_CURRENT_USER_LOCAL_SETTINGS 0x80000007
#define LKEY_PERFORMANCE_TEXT            0x80000050
#define LKEY_PERFORMANCE_NLSTEXT         0x80000060

// ----------------------------------------------------------------------------
inline LPCSTR GetKeyBaseA(HKEY hKey)
{
	LPCSTR skey = NULL;

/*	switch( (ULONG)hKey )
	{
	case LKEY_CLASSES_ROOT:     skey =  "HKEY_CLASSES_ROOT";     break;
	case LKEY_CURRENT_USER:     skey =  "HKEY_CURRENT_USER";     break;
	case LKEY_LOCAL_MACHINE:    skey =  "HKEY_LOCAL_MACHINE";    break;
	case LKEY_USERS:            skey =  "HKEY_USERS";            break;
	case LKEY_PERFORMANCE_DATA: skey =  "HKEY_PERFORMANCE_DATA"; break;
	case LKEY_CURRENT_CONFIG:   skey =  "HKEY_CURRENT_CONFIG";   break;
	case LKEY_DYN_DATA:         skey =  "HKEY_DYN_DATA";         break;
	}*/

	static const LPCSTR skeys[] =
	{
		"HKEY_CLASSES_ROOT",
		"HKEY_CURRENT_USER",
		"HKEY_LOCAL_MACHINE",
		"HKEY_USERS",
		"HKEY_PERFORMANCE_DATA",
		"HKEY_CURRENT_CONFIG",
		"HKEY_DYN_DATA",
		"HKEY_CURRENT_USER_LOCAL_SETTINGS"
	};

	const ULONG uKey = (ULONG)PtrToUlong(hKey);

//	if( uKey >= LKEY_CLASSES_ROOT && uKey <= LKEY_DYN_DATA )
	if( uKey >= LKEY_CLASSES_ROOT && uKey <= LKEY_CURRENT_USER_LOCAL_SETTINGS )
		skey  = skeys[uKey-LKEY_CLASSES_ROOT];

	return skey;
}

// ----------------------------------------------------------------------------
inline LPCWSTR GetKeyBaseW(HKEY hKey)
{
	LPCWSTR skey = NULL;

/*	switch( (ULONG)hKey )
	{
	case LKEY_CLASSES_ROOT:     skey = L"HKEY_CLASSES_ROOT";     break;
	case LKEY_CURRENT_USER:     skey = L"HKEY_CURRENT_USER";     break;
	case LKEY_LOCAL_MACHINE:    skey = L"HKEY_LOCAL_MACHINE";    break;
	case LKEY_USERS:            skey = L"HKEY_USERS";            break;
	case LKEY_PERFORMANCE_DATA: skey = L"HKEY_PERFORMANCE_DATA"; break;
	case LKEY_CURRENT_CONFIG:   skey = L"HKEY_CURRENT_CONFIG";   break;
	case LKEY_DYN_DATA:         skey = L"HKEY_DYN_DATA";         break;
	}*/

	static const LPCWSTR skeys[] =
	{
		L"HKEY_CLASSES_ROOT",
		L"HKEY_CURRENT_USER",
		L"HKEY_LOCAL_MACHINE",
		L"HKEY_USERS",
		L"HKEY_PERFORMANCE_DATA",
		L"HKEY_CURRENT_CONFIG",
		L"HKEY_DYN_DATA",
		L"HKEY_CURRENT_USER_LOCAL_SETTINGS"
	};

	const ULONG uKey = (ULONG)PtrToUlong(hKey);

//	if( uKey >= LKEY_CLASSES_ROOT && uKey <= LKEY_DYN_DATA )
	if( uKey >= LKEY_CLASSES_ROOT && uKey <= LKEY_CURRENT_USER_LOCAL_SETTINGS )
		skey  = skeys[uKey-LKEY_CLASSES_ROOT];

	return skey;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//regKeyIt GetKeyIt(HKEY hKey, regKeyIt& eIt)
inline regKey* GetKeyIt(HKEY hKey)
{
/*	gRegKeys.Lock();

//	regKeyIt kIt = eIt = gRegKeys.end();
	regKeyIt eIt = gRegKeys.end();
	regKeyIt kIt = eIt;

	if( hKey && hKey  != INVALID_HKEY )
	{
		DWORD dKey = (DWORD)hKey;
		WORD  wKey = HIWORD(dKey);

		if( wKey > 0x00ff && wKey != 0x8000 ) // assume it's probably a JPE "handle"
		{
			regKey* pKey = (regKey*)dKey;

//			if( pKey->handle == hKey && pKey->magic == MAGICNUM )
			if( dKey != 0xfffffffe ) // why is this func sometimes called with a key set to this?
			{
				gRegKeys.Unlock();
#ifdef _LOGREG
				CHAR    msg[1024];
				sprintf(msg, "key=0x%lx", hKey);
				LOGREG("GetKeyIt: key handle is for an open key in my list", NULL, msg, true);
#endif
				return pKey;
			}
		}

		for( regKeyIt oIt = gRegKeys.begin(); oIt != eIt; ++oIt )
		{
//			if( (oIt->magic  == MAGICNUM) &&
//				(oIt->handle == hKey      || oIt->hKey == hKey) )
			if( &*oIt == (regKey*)hKey || oIt->hKey == hKey )
			{
				kIt = oIt;
				break;
			}
		}
	}

	gRegKeys.Unlock();

//	return kIt;
	return kIt == eIt ? NULL : &*kIt;*/
	return gRegKeys.Find(hKey);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//inline astring GetKeyA(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey)
inline astring GetKeyA(regKey* kIt, HKEY hKey)
{
//	return kIt != eIt ? kIt->pathA : KeyName::GetA(hKey);
	return kIt != NULL ? kIt->pathA : KeyName::GetA(hKey);
}

// ----------------------------------------------------------------------------
//inline wstring GetKeyW(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey)
inline wstring GetKeyW(regKey* kIt, HKEY hKey)
{
//	return kIt != eIt ? kIt->pathW : KeyName::GetW(hKey);
	return kIt != NULL ? kIt->pathW : KeyName::GetW(hKey);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline astring GetKeyA(HKEY hKey)
{
	LPCSTR   pkey = GetKeyBaseA(hKey);
	if(      pkey ) return pkey;
//	regKeyIt eIt;
//	return   GetKeyA(GetKeyIt(hKey, eIt), eIt, hKey);
	return   GetKeyA(GetKeyIt(hKey), hKey);
}

// ----------------------------------------------------------------------------
inline wstring GetKeyW(HKEY hKey)
{
	LPCWSTR  pkey = GetKeyBaseW(hKey);
	if(      pkey ) return pkey;
//	regKeyIt eIt;
//	return   GetKeyW(GetKeyIt(hKey, eIt), eIt, hKey);
	return   GetKeyW(GetKeyIt(hKey), hKey);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring QKey(LPCSTR key)
{
	astring sqky;

	if( key )
	{
		if( key == (LPCSTR)REG_CLASSNM )     sqky = REG_CLASSNMSZA;
		else if( key == (LPCSTR)REG_DEFAULT) sqky = REG_DEFAULTSZA;
		else                                 sqky = '\"' + astring(key) + '\"';
	}

	return sqky;
}

// ----------------------------------------------------------------------------
wstring QKey(LPCWSTR key)
{
	wstring sqky;

	if( key )
	{
		if( key == (LPCWSTR)REG_CLASSNM )     sqky = REG_CLASSNMSZW;
		else if( key == (LPCWSTR)REG_DEFAULT) sqky = REG_DEFAULTSZW;
		else                                  sqky = L'\"' + wstring(key) + L'\"';
	}

	return sqky;
}

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool GetSZ(castring& sect, LPCSTR key, BYTE* data, DWORD* size)
{
	astring sky = key ? QKey(key)   : "";
	LPCSTR  qky = key ? sky.c_str() : key;

	#ifdef _LOGGETS
	{
		CHAR    msg[MAXPATH*2];
		sprintf(msg, "GetSZ: sect=%s, skey=%s, data=%s, size=%lu",
							 sect.size() ? sect.c_str() : "<null>",
							 key         ? qky          : "<null>",
							 data        ? "<passed>"   : "<null>",
							 size        ? *size        : 0);
		LOGGET (msg, true);
	}
	#endif

	bool  ret = true;
	DWORD sz  = size ? *size : 0;
	DWORD nc  = GetIniString(sect, qky, "", (LPSTR)data, sz);

	#ifdef _LOGGETS
	{
		CHAR    msg[256];
		sprintf(msg, "GetSZ: After GetIniString call, nc=%lu, sz=%lu", nc, sz);
		LOGGET (msg, true);
	}
	#endif

	bool ts = (sect.size() && qky && (nc == sz-1)) || ((sect.size() == 0 || qky == NULL) && (nc == sz-2)); // buffer is too small

	if( ts ) // buffer is too small
	{
		ret = false;
		nc  = sz == 0 ? 512 : sz;

		bool  loop = true;
		CHAR* temp;
		DWORD nct;

		while( loop )
		{
			nc  *= 2;
			temp = new CHAR[nc];
			nct  = GetIniString(sect, qky, "", temp, nc);

			#ifdef _LOGGETS
			{
				CHAR    msg[256];
				sprintf(msg, "GetSZsizingLoop: %lu, %lu", nc, nct);
				LOGGET (msg, true);
			}
			#endif

			ts = (sect.size() && qky && (nct == nc-1)) || ((sect.size() == 0 || qky == NULL) && (nct == nc-2)); // buffer is too small

			if( !ts )
			{
				nc   = nct;
				loop = false;
			}

			delete [] temp;
		}
	}

	if( size ) *size = nc + 1; // nc does not count the null but we need to
	if( size ) *size = nc + 3; // WHY IS THIS NOW NECESSARY?

	#ifdef _LOGGETS
	if( ret && data )
	{
		CHAR*     msg = new CHAR[strlen((LPCSTR)data)+MAXPATH*2];
		sprintf  (msg, "GetSZ: %s, %s, %lu, %lu, *****%s*****", sect.c_str(), qky, sz, size ? *size : 0, (LPCSTR)data);
		LOGGET   (msg, true);
		delete [] msg;
	}
	#endif

	return ret;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
bool GetSZ(cwstring& sect, LPCWSTR key, BYTE* data, DWORD* size)
{
	wstring sky = key ? QKey(key)   : L"";
	LPCWSTR qky = key ? sky.c_str() : key;

	#ifdef _LOGGETS
	{
		WCHAR    msg[MAXPATH*2];
		swprintf(msg, L"GetSZ: sect=%s, skey=%s, data=%s, size=%lu",
							   sect.size() ? sect.c_str() : L"<null>",
							   key         ? qky          : L"<null>",
							   data        ? L"<passed>"  : L"<null>",
							   size        ? *size        : 0);
		LOGGET (msg, true);
	}
	#endif

	bool  ret = true;
	DWORD sz  = size ? *size : 0;
	DWORD nc  = GetIniString(sect,  qky, L"", (LPWSTR)data, sz);

	#ifdef _LOGGETS
	{
		CHAR    msg[256];
		sprintf(msg, "GetSZ: After GetIniString call, nc=%lu, sz=%lu", nc, sz);
		LOGGET (msg, true);
	}
	#endif

	bool ts = (sect.size() && qky && (nc == sz-1)) || ((sect.size() == 0 || qky == NULL) && (nc == sz-2)); // buffer is too small

	if( ts ) // buffer is too small
	{
		ret = false;
		nc  = sz == 0 ? 512 : sz;

		bool   loop = true;
		WCHAR* temp;
		DWORD  nct;

		while( loop )
		{
			nc  *= 2;
			temp = new WCHAR[nc];
			nct  = GetIniString(sect, qky, L"", temp, nc);

			#ifdef _LOGGETS
			{
				CHAR    msg[256];
				sprintf(msg, "GetSZsizingLoop: %lu, %lu", nc, nct);
				LOGGET (msg, true);
			}
			#endif

			ts = (sect.size() && qky && (nct == nc-1)) || ((sect.size() == 0 || qky == NULL) && (nct == nc-2)); // buffer is too small

			if( !ts )
			{
				nc   = nct;
				loop = false;
			}

			delete [] temp;
		}
	}

	if( size ) *size = nc + 2; // nc does not count the null but we need to
	if( size ) *size = nc + 4; // WHY IS THIS NOW NECESSARY?

	#ifdef _LOGGETS
	if( ret && data )
	{
		WCHAR*    msg = new WCHAR[wcslen((LPCWSTR)data)+MAXPATH*2];
		swprintf (msg, L"GetSZ: %s, %s, %lu, %lu, *****%s*****", sect.c_str(), qky, sz, size ? *size : 0, (LPCWSTR)data);
		LOGGET   (msg, true);
		delete [] msg;
	}
	#endif

	return ret;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool GetBINARY(castring& sect, LPCSTR key, BYTE* data, DWORD* size, DWORD* type, LONG& sret)
{
	bool  ret = true;
	DWORD osz = size ? *size : 0;
	DWORD sz  = data ? (size ? (*size > 10922 ? 65535 : (*size)*6+8) : 8) : 8;
	CHAR* str = new CHAR[sz+1];

	#ifdef _LOGGETS
	{
		CHAR   msg[1024];
		if( size )
			sprintf(msg, "GetBINARYentry: data=%s, sz=%lu, size=%lu",    data ? "<passed>" : "<null>", sz, *size);
		else
			sprintf(msg, "GetBINARYentry: data=%s, sz=%lu, size=<null>", data ? "<passed>" : "<null>", sz);
		LOGGET(msg, true);
	}
	#endif

	astring sky = key ? QKey(key)   : "";
	LPCSTR  qky = key ? sky.c_str() : key;
	DWORD   nc  = GetIniString(sect, qky, ".", str, sz);
	bool    ts  = (sect.size() && qky && (nc == sz-1)) || ((sect.size() == 0 || qky == NULL) && (nc == sz-2)); // buffer is too small
	ret         = *str  != '.' && *(str+1) != '\0'; // true if found data
	sret        =  ret  ?  ERROR_SUCCESS : sret;
	DWORD   typ = !ret  ?  BAD_TYPE      : (nc > 5 ? HtoNA(str+4) : BAD_TYPE);

	if( type ) *type = typ;

	bool nullIt = typ == REG_SZ || typ == REG_EXPAND_SZ || typ == REG_MULTI_SZ;
	int  hsz    = nullIt ? 6 : 3;

	if( ts && ret ) // buffer is too small
	{
		sret = data ? ERROR_MORE_DATA : sret;
		nc   = 512;

		bool  loop = true;
		CHAR* temp;
		DWORD nct;

		while( loop )
		{
			nc  *= 2;
			temp = new CHAR[nc];
			nct  = GetIniString(sect, qky, "", temp, nc);

			#ifdef _LOGGETS
			{
				CHAR    msg[256];
				sprintf(msg, "GetBINARYsizingLoop: %lu, %lu, (%lu)", nc, nct, nct/hsz+1);
				LOGGET(msg, true);
			}
			#endif

			ts = (sect.size() && qky && (nct == nc-1)) || ((sect.size() == 0 || qky == NULL) && (nct == nc-2)); // buffer is too small

			if( !ts )
			{
				nct -= 7;           // account for type chars at front of string
				nc   = nct/hsz + 1; // +1 to account for last hex value w/o trailing space
				loop = false;
			}

			delete [] temp;
		}
	}
	else if( ret )
	{
		nc -= 7;          // account for type chars at front of string
		nc  = nc/hsz + 1; // +1 to account for last hex value w/o trailing space

		if( size && *size && data )
		{
			CHAR* s = str + 7;

			for( DWORD b = 0; b < nc; b++ )
			{
				data[b] = HtoBA(s);
				s += hsz;
			}
		}
	}

	if( size && ret )
	{
		*size = nc;

		#ifdef _LOGGETS
		{
			CHAR    msg[128];
			sprintf(msg, "GetBINARY: returning needed buffer size of %lu", *size);
			LOGGET (msg, true);
		}
		#endif
	}

#ifdef WFSPLUGIN
	if( size && ret )
	{
		bool strt = typ  == REG_SZ ||  typ == REG_EXPAND_SZ;
		bool tokn = strt && gRegTokens &&  gPipeData.redirWFS && TokensRegKey(sect, sky);

		if( tokn )
		{
			BYTE* ipth = new BYTE[nc+MAXPATH];
			CHAR* s    = str + 7;

			for( DWORD b = 0; b < nc; b++ )
			{
				ipth[b] = HtoBA(s);
				s += hsz;
			}

			astring opth = DeTokenizeRegVal(sect, sky, (LPSTR)ipth, osz, nc+MAXPATH, nc);

			if( data )
			{
				if( osz )
					memcpy(data, opth.c_str(), min(osz, nc));

				if( osz  < nc )
					sret = ERROR_MORE_DATA;
			}

			delete [] ipth;
			*size = nc;
		}
	}
#endif

	#ifdef _LOGGETS
	if( ret && data )
	{
		CHAR*     msg = new CHAR[strlen(str)+MAXPATH*2];
		sprintf  (msg, "GetBINARY: %lu, %lu, %lu, %lu, *****%s*****", sz, size ? *size : 0, nc, strlen(str), str);
		LOGGET   (msg, true);
		delete [] msg;
	}
	#endif

	delete [] str;

	return ret;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
bool GetBINARY(cwstring& sect, LPCWSTR key, BYTE* data, DWORD* size, DWORD* type, LONG& sret)
{
	bool   ret = true;
	DWORD  osz = size ? *size : 0;
	DWORD  sz  = data ? (size ? (*size > 21845 ? 65535 : (*size)*3+8) : 8) : 8;
	WCHAR* str = new WCHAR[sz+1];

	#ifdef _LOGGETS
	{
		WCHAR  msg[1024];
		if( size )
			swprintf(msg, L"GetBINARYentry: data=%s, sz=%lu, size=%lu",    data ? L"<passed>" : L"<null>", sz, *size);
		else
			swprintf(msg, L"GetBINARYentry: data=%s, sz=%lu, size=<null>", data ? L"<passed>" : L"<null>", sz);
		LOGGET(msg, true);
	}
	#endif

	wstring sky = key ? QKey(key)   : L"";
	LPCWSTR qky = key ? sky.c_str() : key;
	DWORD   nc  = GetIniString(sect, qky, L".", str, sz);
	bool    ts  = (sect.size() && qky && (nc == sz-1)) || ((sect.size() == 0 || qky == NULL) && (nc == sz-2)); // buffer is too small
	ret         = *str  != '.' && *(str+1) != '\0'; // true if found data
	sret        =  ret  ?  ERROR_SUCCESS : sret;
	DWORD   typ = !ret  ?  BAD_TYPE      : (nc > 5 ? HtoNW(str+4) : BAD_TYPE);

	if( type ) *type = typ;

//	bool nullIt = typ == REG_SZ || typ == REG_EXPAND_SZ || typ == REG_MULTI_SZ;
//	int  hsz    = nullIt ? 6 : 3;
	int  hsz    = 3;

	if( ts && ret ) // buffer is too small
	{
		sret = data ? ERROR_MORE_DATA : sret;
		nc   = 512;

		bool   loop = true;
		WCHAR* temp;
		DWORD  nct;

		while( loop )
		{
			nc  *= 2;
			temp = new WCHAR[nc];
			nct  = GetIniString(sect, qky, L"", temp, nc);

			#ifdef _LOGGETS
			{
				WCHAR    msg[256];
				swprintf(msg, L"GetBINARYsizingLoop: %lu, %lu, (%lu)", nc, nct, nct/3+1);
				LOGGET  (msg, true);
			}
			#endif

			ts = (sect.size() && qky && (nct == nc-1)) || ((sect.size() == 0 || qky == NULL) && (nct == nc-2)); // buffer is too small

			if( !ts )
			{
				nct -= 7;           // account for type chars at front of string
				nc   = nct/hsz + 1; // +1 to account for last hex value w/o trailing space
				loop = false;
			}

			delete [] temp;
		}
	}
	else if( ret )
	{
		nc -= 7;          // account for type chars at front of string
		nc  = nc/hsz + 1; // +1 to account for last hex value w/o trailing space

		if( size && *size && data )
		{
			WCHAR* s = str + 7;

			for( DWORD b = 0; b < nc; b++ )
			{
				data[b] = HtoBW(s);
				s += hsz;
			}
		}
	}

	if( size && ret )
	{
		*size = nc;

		#ifdef _LOGGETS
		{
			WCHAR    msg[128];
			swprintf(msg, L"GetBINARY: returning needed buffer size of %lu", *size);
			LOGGET  (msg, true);
		}
		#endif
	}

#ifdef WFSPLUGIN
	if( size && ret )
	{
		bool strt = typ  == REG_SZ ||  typ == REG_EXPAND_SZ;
		bool tokn = strt && gRegTokens &&  gPipeData.redirWFS && TokensRegKey(sect, sky);

		if( tokn )
		{
			BYTE*  ipth = new BYTE[nc+MAXPATH*2];
			WCHAR* s    = str + 7;

			for( DWORD b = 0; b < nc; b++ )
			{
				ipth[b] = HtoBW(s);
				s += hsz;
			}

			wstring opth = DeTokenizeRegVal(sect, sky, (LPWSTR)ipth, osz, nc+MAXPATH*2, nc);

			if( data )
			{
				if( osz )
					memcpy(data, opth.c_str(), min(osz, nc));

				if( osz  < nc )
					sret = ERROR_MORE_DATA;
			}

			delete [] ipth;
			*size = nc;
		}
	}
#endif

	#ifdef _LOGGETS
	if( ret && data )
	{
		WCHAR*    msg = new WCHAR[wcslen(str)+MAXPATH*2];
		swprintf (msg, L"GetBINARY: %lu, %lu, %lu, %lu, *****%s*****", sz, size ? *size : 0, nc, wcslen(str), str);
		LOGGET   (msg, true);
		delete [] msg;
	}
	#endif

	delete [] str;

	return ret;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SetBINARY(castring& sect, LPCSTR key, DWORD type, CONST BYTE* data, DWORD size, bool nullIt)
{
	astring sky = key ? QKey(key)   : "";
	LPCSTR  qky = key ? sky.c_str() : key;

	#ifdef _LOGREG
	if( nullIt )
	{
		CHAR*     msg = new CHAR[strlen((LPCSTR)data)+MAXPATH*2];
		sprintf  (msg, "SetBINARY: %s, %s, *****%s*****", sect.c_str(), qky, (LPCSTR)data);
		LogToIni (msg);
		delete [] msg;
	}
	#endif

	int   hsz = nullIt ? 6 : 3;
	DWORD len = size*hsz+8+(nullIt ? 16 : 0);
	CHAR* str = new CHAR[len];
	CHAR* s   = str+7;

	sprintf(str, "hex(%1.1x):", type);

	for( DWORD b = 0; b < size; b++ )
	{
		if( b )
		{
			s[0] = ',';
			s++;
		}

		BtoHA(data[b], s);
		s += 2;

		if( nullIt )
		{
			s[0] = ',';
			s[1] = s[2] = '0';
			s   += 3;
		}

		*s = '\0';
	}

	*s = '\0';

	if( nullIt && (!size || (size && data[size-1])) )
	{
		if( size )
		{
			s[0] = ',';
			s[1] = '\0';
			s++;
		}

		if( nullIt )
		{
			s[0] = s[1] = s[3] = s[4] = '0';
			s[2] = ',';
			s[5] = '\0';
			s   += 5;
		}
		else
		{
			s[0] = s[1] = '0';
			s[2] = '\0';
			s   += 2;
		}
	}

	bool ret = SetIniString(sect, qky, str) == TRUE;

	#ifdef _LOGREG
	if( ret )
	{
		CHAR*     msg = new CHAR[strlen(str)+MAXPATH*2];
		sprintf  (msg, "SetBINARY: %s, %s, *****%s*****", sect.c_str(), qky, str);
		LogToIni (msg);
		delete [] msg;
	}
	#endif

	delete [] str;

	return ret;
}
#endif

#ifdef CONFIGREG
// ----------------------------------------------------------------------------
bool SetBINARY(cwstring& sect, LPCWSTR key, DWORD type, CONST BYTE* data, DWORD size, bool nullIt)
{
	wstring sky = key ? QKey(key)   : L"";
	LPCWSTR qky = key ? sky.c_str() : key;

	#ifdef _LOGREG
	if( nullIt )
	{
		WCHAR*    msg = new WCHAR[wcslen((LPCWSTR)data)+MAXPATH*2];
		swprintf (msg, L"SetBINARY: %s, %s, *****%s*****", sect.c_str(), qky, (LPCWSTR)data);
		LogToIni (msg);
		delete [] msg;
	}
	#endif

	int    hsz = 3;
	DWORD  len = size*hsz+8+(nullIt ? 16 : 0);
	WCHAR* str = new WCHAR[len];
	WCHAR* s   = str+7;

	swprintf(str, L"hex(%1.1x):", type);

	for( DWORD b = 0; b < size; b++ )
	{
		if( b )
		{
			s[0] = L',';
			s++;
		}

		BtoHW(data[b], s);
		s += 2;
	}

	*s = L'\0';

	if( nullIt && (!size || (size && data[size-1])) )
	{
		if( size )
		{
			s[0] = L',';
			s[1] = L'\0';
			s++;
		}

		s[0] = s[1] = s[3] = s[4] = L'0';
		s[2] = L',';
		s[5] = L'\0';
		s   += 5;
	}

	bool ret = SetIniString(sect, qky, str) == TRUE;

	#ifdef _LOGREG
	if( ret )
	{
		WCHAR*    msg = new WCHAR[wcslen(str)+MAXPATH*2];
		swprintf (msg, L"SetBINARY: %s, %s, *****%s*****", sect.c_str(), qky, str);
		LogToIni (msg);
		delete [] msg;
	}
	#endif

	delete [] str;

	return ret;
}
#endif

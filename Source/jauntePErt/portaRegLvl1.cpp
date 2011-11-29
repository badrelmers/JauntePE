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

// 1st-level support functions

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SetRegVal(HKEY hKey, LPCSTR  subKey, LPCSTR  value, DWORD type, CONST BYTE* data, DWORD size);
bool SetRegVal(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD type, CONST BYTE* data, DWORD size);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//inline bool GetRegKeyIt(HKEY hKey, regKeyIt& kIt, regKeyIt& eIt)
inline bool GetRegKeyIt(HKEY hKey, regKey** kIt)
{
//	return (kIt = GetKeyIt(hKey, eIt)) != eIt;
	return (*kIt = GetKeyIt(hKey)) != NULL;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline HKEY GetSysKey(HKEY hKey)
{
//	regKeyIt kIt, eIt;
	regKey*  kIt;

//	if( GetRegKeyIt(hKey, kIt, eIt) && kIt->hKey && kIt->hKey != INVALID_HKEY )
	if( GetRegKeyIt(hKey, &kIt) && kIt->hKey && kIt->hKey != INVALID_HKEY )
	{
		hKey = kIt->hKey;
	}

	return hKey;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool GetSect(HKEY hKey, LPCSTR subKey, astring& sect)
{
	sect       = GetKeyA(hKey);
	bool   ret = sect.size() > 0;
	if(    ret ) CatKeySub(sect, subKey);
	return ret;
}

// ----------------------------------------------------------------------------
bool GetSect(HKEY hKey, LPCWSTR subKey, wstring& sect)
{
	sect       = GetKeyW(hKey);
	bool   ret = sect.size() > 0;
	if(    ret ) CatKeySub(sect, subKey);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsPortable(castring& sect)
{
	bool fnd;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		fnd = MemRegHasKey(sect);
		UnlockMemReg();
	}
#ifdef CONFIGREG
	else
#endif
#endif
#ifdef CONFIGREG
	{
		CHAR  str[32];
		GetIniString(sect, REG_DEFAULTSZA, "hex(" BAD_TYPE_STRA  "):", str, SIZEOF(str));
		fnd = atoi(&str[4]) != BAD_TYPE;
	}
#endif

#ifdef _LOGREG
	if(  fnd ) LOGREG("IsPortable: is portable",    NULL, (LPCSTR)NULL, true);
	if( !fnd ) LOGREG("IsPortable: isn't portable", NULL, (LPCSTR)NULL, true);
#endif

	return fnd;
}

// ----------------------------------------------------------------------------
bool IsPortable(cwstring& sect)
{
	bool fnd;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		fnd = MemRegHasKey(sect);
		UnlockMemReg();
	}
#ifdef CONFIGREG
	else
#endif
#endif
#ifdef CONFIGREG
	{
		WCHAR str[32];
		GetIniString(sect, REG_DEFAULTSZW, L"hex(" BAD_TYPE_STRW L"):", str, SIZEOF(str));
		fnd = _wtoi(&str[4]) != BAD_TYPE;
	}
#endif

#ifdef _LOGREG
	if(  fnd ) LOGREG("IsPortable: is portable",    NULL, (LPCSTR)NULL, true);
	if( !fnd ) LOGREG("IsPortable: isn't portable", NULL, (LPCSTR)NULL, true);
#endif

	return fnd;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsPortable(HKEY hKey, LPCSTR subKey)
{
	astring sect;
	bool    fnd = GetSect(hKey, subKey, sect);
	if(     fnd ) fnd = IsPortable(sect);
	return  fnd;
}

// ----------------------------------------------------------------------------
bool IsPortable(HKEY hKey, LPCWSTR subKey)
{
	wstring sect;
	bool    fnd = GetSect(hKey, subKey, sect);
	if(     fnd ) fnd = IsPortable(sect);
	return  fnd;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//HKEY AddRegKey(HKEY hKey, LPCWSTR subKey, LPCWSTR clss, bool create, DWORD opts, DWORD* disp, regKeyIt& it, HKEY hOpn, bool opn, bool port)
HKEY AddRegKey(HKEY hKey, LPCWSTR subKey, LPCWSTR clss, bool create, DWORD opts, DWORD* disp, regKey* it, HKEY hOpn, bool opn, bool port)
{
//	BEGINTFS();

//	SethKey(hKey, subKey, hOpn, GetKeyW(hKey), clss, *it, port);
//	SethKey(hKey, subKey, hOpn, GetKeyW(hKey), clss, *it, port || (create && !opn));
	SethKey(hKey, subKey, hOpn, GetKeyW(hKey), clss, *it, port ||  create);

	if( create )
	{
		if(  disp )
			*disp = opn ? REG_OPENED_EXISTING_KEY : REG_CREATED_NEW_KEY;

		if( !opn )
		{
			bool    updini = true;
			wstring sclss  =  clss;
			LPCWSTR wclss  = sclss.c_str();
			size_t  lclss  = sclss.size () + 1;
#ifdef INMEMREG
#ifdef CONFIGREG
			if( gPipeData.memReg )
#endif
			{
				bool temp = TmpDotRegKey(it->pathW) || ((opts & REG_OPTION_VOLATILE) == REG_OPTION_VOLATILE);
				updini    = gPipeData.memReg == 1 && !temp;

				LockMemReg();
				memRegKeyIt mkIt = MemRegAddKey(it->pathW, temp, true);

				if( sclss.size() )
				MemRegAddVal(mkIt, REG_CLASSNMSZW, REG_SZ, (BYTE*)wclss, (int)(lclss*sizeof(WCHAR)), true);
				MemRegAddVal(mkIt, REG_DEFAULTSZW, REG_SZ, (BYTE*)L"",   (int)      (sizeof(WCHAR)), true);

				if( gPipeData.filReg )
					MemRegCreateHierarchy(mkIt, true);

				UnlockMemReg();

				LOGREG("AddRegKey: created key section & default in in-memory ini", NULL, (LPCSTR)NULL, true);
			}
#endif
#ifdef CONFIGREG
			if( updini )
			{
				if( sclss.size() )
				SetBINARY(it->pathW, (LPCWSTR)REG_CLASSNM, REG_SZ, (BYTE*)wclss, lclss*sizeof(WCHAR),  true);
				SetBINARY(it->pathW, (LPCWSTR)REG_DEFAULT, REG_SZ, (BYTE*)L"",         sizeof(WCHAR),  true);
				LOGREG("AddRegKey: created key section & default in ini", NULL, (LPCSTR)NULL, true);
			}
#endif
			if( gPipeData.regIgnDel )
			{
				CHAR    akey[MAXPATH*2];
				WCHAR   wkey[MAXPATH*2];
				strcpy (akey, it->pathA.c_str());
				_strlwr(akey);
				wcscpy (wkey, it->pathW.c_str());
				_wcslwr(wkey);
				LockMemReg();
				astringAIt ait = std::find(gRegIgnDelsA.begin(), gRegIgnDelsA.end(), akey);
				if( ait != gRegIgnDelsA.end() ) gRegIgnDelsA.erase(ait);
				wstringAIt wit = std::find(gRegIgnDelsW.begin(), gRegIgnDelsW.end(), wkey);
				if( wit != gRegIgnDelsW.end() ) gRegIgnDelsW.erase(wit);
				UnlockMemReg();
			}
		}
	}

//	ENDINTFS("*AddRegKey");

//	return it->handle;
//	return it->hKey != INVALID_HKEY ? it->hKey : it->handle;
//	return it->hKey != INVALID_HKEY ? it->hKey : (HKEY)&*it;
	return gRegKeys.Handle(it);
}

#ifdef _FUNCSAW
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HKEY OpnRegKey(HKEY hKey, LPCSTR subKey, LPCSTR clss, DWORD opts, REGSAM rsam, bool create, DWORD* disp, bool* inIni=NULL)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	HKEY hRet = NULL;
	HKEY hOpn = NULL;
	bool port = IsPortable(hKey, subKey); // see if not tracking yet but exists in ini registry
	bool opn  = port;

	if(  inIni )
		*inIni = port || create;

	LOGREG(create ? "OpnRegKey: want to create key if it doesn't exist"
				  : "OpnRegKey: just want to open the key",
		   NULL, (LPCSTR)NULL, true);

	#ifdef _LOGREG
	if( opn ) LOGREG("OpnRegKey: found key in portable registry", NULL, (LPCSTR)NULL, true);
	#endif

	HKEY hSys = GetSysKey(hKey);

	if( !IgnoreRegKey(hSys, subKey) )
	{
//		BEGINTFS();
		ByPassRegBeg();
		LONG ret = RegOpenKeyExA(hSys, subKey, 0, KEY_READ, &hOpn);
		bool sys = ret == ERROR_SUCCESS && hOpn;
		opn      = opn || sys;
		ByPassRegEnd();
//		ENDINTFS("*OpnRegKey::RegOpenKeyExA");

		#ifdef _LOGREG
		if( sys ) LOGREG("OpnRegKey: found key in system registry", hOpn, (LPCSTR)NULL, true);
		#endif
	}
	else if( !create && !opn )
		return NULL; // not in ini, don't want created, and ignoring if in system

	if( create || opn )
	{
//		BEGINTFS();
		regKey   newkey;
//		gRegKeys.Lock();
//		gRegKeys.push_front(newkey);
//		regKeyIt rit = gRegKeys.begin();
//		rit->handle  = (HKEY)&gRegKeys.front();
//		if( gMaxOpenKeys < gRegKeys.size() )
//			gMaxOpenKeys = gRegKeys.size();
//		gRegKeys.Unlock();
//		regKeyIt rit = gRegKeys.Open(newkey, hOpn);
		regKey* rit = gRegKeys.Open(newkey, hOpn);
//		ENDINTFS("*OpnRegKey2::gRegKeysPush");

//		if( rit != gRegKeys.end() )
		if( rit )
		{
			LOGREG("OpnRegKey: added key to open key list", NULL, (LPCSTR)NULL, true);

			hRet = AddRegKey(hKey,   subKey ? CharToWChar(subKey).c_str() : L"",
									 clss   ? CharToWChar(clss).c_str()   : L"",
							 create, opts,  disp, rit, hOpn, opn, port);
		}
		else
		{
			LOGREG("OpnRegKey: failed to add key to open key list", NULL, (LPCSTR)NULL, true);
			hRet = NULL;
		}
	}

	return hRet;
}

// ----------------------------------------------------------------------------
HKEY OpnRegKey2(castring& kpath, HKEY hKey, LPCSTR subKey, LPCSTR clss, DWORD opts, REGSAM rsam, bool create, DWORD* disp, bool* inIni=NULL)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	HKEY hRet = NULL;
	HKEY hOpn = NULL;
	bool port = IsPortable(kpath); // see if not tracking yet but exists in ini registry
	bool opn  = port;

	if(  inIni )
		*inIni = port || create;

	LOGREG(create ? "OpnRegKey: want to create key if it doesn't exist"
				  : "OpnRegKey: just want to open the key",
		   NULL, (LPCSTR)NULL, true);

	#ifdef _LOGREG
	if( opn ) LOGREG("OpnRegKey: found key in portable registry", NULL, (LPCSTR)NULL, true);
	#endif

	if( !IgnoreRegKey(kpath) )
	{
		HKEY hSys =  GetSysKey(hKey);
		if(  hSys && hSys  != INVALID_HKEY )
		{
//			BEGINTFS();
			ByPassRegBeg();
			LONG ret = RegOpenKeyExA(hSys, subKey, 0, KEY_READ, &hOpn);
			bool sys = ret == ERROR_SUCCESS && hOpn;
			opn      = opn || sys;
			ByPassRegEnd();
//			ENDINTFS("*OpnRegKey2::RegOpenKeyExA");

			#ifdef _LOGREG
			if( sys ) LOGREG("OpnRegKey: found key in system registry", hOpn, (LPCSTR)NULL, true);
			#endif
		}
	}
	else if( !create && !opn )
		return NULL; // not in ini, don't want created, and ignoring if in system

	if( create || opn )
	{
//		BEGINTFS();
		regKey   newkey;
//		gRegKeys.Lock();
//		gRegKeys.push_front(newkey);
//		regKeyIt rit = gRegKeys.begin();
//		rit->handle  = (HKEY)&gRegKeys.front();
//		if( gMaxOpenKeys < gRegKeys.size() )
//			gMaxOpenKeys = gRegKeys.size();
//		gRegKeys.Unlock();
//		regKeyIt rit = gRegKeys.Open(newkey, hOpn);
		regKey* rit = gRegKeys.Open(newkey, hOpn);
//		ENDINTFS("*OpnRegKey2::gRegKeysPush");

//		if( rit != gRegKeys.end() )
		if( rit )
		{
			LOGREG("OpnRegKey: added key to open key list", NULL, (LPCSTR)NULL, true);

			hRet = AddRegKey(hKey,   subKey ? CharToWChar(subKey).c_str() : L"",
									 clss   ? CharToWChar(clss).c_str()   : L"",
							 create, opts,  disp, rit, hOpn, opn, port);
		}
		else
		{
			LOGREG("OpnRegKey: failed to add key to open key list", NULL, (LPCSTR)NULL, true);
			hRet = NULL;
		}
	}

	return hRet;
}

// ----------------------------------------------------------------------------
HKEY OpnRegKey(HKEY hKey, LPCWSTR subKey, LPCWSTR clss, DWORD opts, REGSAM rsam, bool create, DWORD* disp, bool* inIni=NULL)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	HKEY hRet = NULL;
	HKEY hOpn = NULL;
	bool port = IsPortable(hKey, subKey); // see if not tracking yet but exists in ini registry
	bool opn  = port;

	if(  inIni )
		*inIni = port || create;

	LOGREG(create ? "OpnRegKey: want to create key if it doesn't exist"
				  : "OpnRegKey: just want to open the key",
		   NULL, (LPCSTR)NULL, true);

	#ifdef _LOGREG
	if( opn ) LOGREG("OpnRegKey: found key in portable registry", NULL, (LPCSTR)NULL, true);
	#endif

	HKEY hSys = GetSysKey(hKey);

	if( !IgnoreRegKey(hSys, subKey) )
	{
//		BEGINTFS();
		ByPassRegBeg();
		LONG ret = RegOpenKeyExW(hSys, subKey, 0, KEY_READ, &hOpn);
		bool sys = ret == ERROR_SUCCESS && hOpn;
		opn      = opn || sys;
		ByPassRegEnd();
//		ENDINTFS("*OpnRegKey::RegOpenKeyExW");

		#ifdef _LOGREG
		if( sys ) LOGREG("OpnRegKey: found key in system registry", hOpn, (LPCSTR)NULL, true);
		#endif
	}
	else if( !create && !opn )
		return NULL; // not in ini, don't want created, and ignoring if in system

	if( create || opn )
	{
//		BEGINTFS();
		regKey   newkey;
//		gRegKeys.Lock();
//		gRegKeys.push_front(newkey);
//		regKeyIt rit = gRegKeys.begin();
//		rit->handle  = (HKEY)&gRegKeys.front();
//		if( gMaxOpenKeys < gRegKeys.size() )
//			gMaxOpenKeys = gRegKeys.size();
//		gRegKeys.Unlock();
//		regKeyIt rit = gRegKeys.Open(newkey, hOpn);
		regKey* rit = gRegKeys.Open(newkey, hOpn);
//		ENDINTFS("*OpnRegKey2::gRegKeysPush");

//		if( rit != gRegKeys.end() )
		if( rit )
		{
			LOGREG("OpnRegKey: added key to open key list", NULL, (LPCSTR)NULL, true);

			hRet = AddRegKey(hKey,   subKey ? subKey : L"", clss ? clss : L"",
							 create, opts,  disp, rit, hOpn, opn, port);
		}
		else
		{
			LOGREG("OpnRegKey: failed to add key to open key list", NULL, (LPCSTR)NULL, true);
			hRet = NULL;
		}
	}

	return hRet;
}

// ----------------------------------------------------------------------------
HKEY OpnRegKey2(cwstring& kpath, HKEY hKey, LPCWSTR subKey, LPCWSTR clss, DWORD opts, REGSAM rsam, bool create, DWORD* disp, bool* inIni=NULL)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
//	BEGINTFS();
	HKEY hRet = NULL;
	HKEY hOpn = NULL;
	bool port = IsPortable(kpath); // see if not tracking yet but exists in ini registry
	bool opn  = port;

	if(  inIni )
		*inIni = port || create;

	LOGREG(create ? "OpnRegKey: want to create key if it doesn't exist"
				  : "OpnRegKey: just want to open the key",
		   NULL, (LPCSTR)NULL, true);

	#ifdef _LOGREG
	if( opn ) LOGREG("OpnRegKey: found key in portable registry", NULL, (LPCSTR)NULL, true);
	#endif

	HKEY hSys = NULL;

	if( !IgnoreRegKey(kpath) )
	{
		HKEY hSys =  GetSysKey(hKey);
		if(  hSys && hSys  != INVALID_HKEY )
		{
//			BEGINTFS();
			ByPassRegBeg();
			LONG ret = RegOpenKeyExW(hSys, subKey, 0, KEY_READ, &hOpn);
			bool sys = ret == ERROR_SUCCESS && hOpn;
			opn      = opn || sys;
			ByPassRegEnd();
//			ENDINTFS("*OpnRegKey2::RegOpenKeyExW");

			#ifdef _LOGREG
			if( sys ) LOGREG("OpnRegKey: found key in system registry", hOpn, (LPCSTR)NULL, true);
			#endif
		}
	}
	else if( !create && !opn )
		return NULL; // not in ini, don't want created, and ignoring if in system

	if( create || opn )
	{
//		BEGINTFS();
		regKey   newkey;
//		gRegKeys.Lock();
//		gRegKeys.push_front(newkey);
//		regKeyIt rit = gRegKeys.begin();
//		rit->handle  = (HKEY)&gRegKeys.front();
//		if( gMaxOpenKeys < gRegKeys.size() )
//			gMaxOpenKeys = gRegKeys.size();
//		gRegKeys.Unlock();
//		regKeyIt rit = gRegKeys.Open(newkey, hOpn);
		regKey* rit = gRegKeys.Open(newkey, hOpn);
//		ENDINTFS("*OpnRegKey2::gRegKeysPush");

//		if( rit != gRegKeys.end() )
		if( rit )
		{
			LOGREG("OpnRegKey: added key to open key list", NULL, (LPCSTR)NULL, true);

			hRet = AddRegKey(hKey,   subKey ? subKey : L"", clss ? clss : L"",
							 create, opts,  disp, rit, hOpn, opn, port);
		}
		else
		{
			LOGREG("OpnRegKey: failed to add key to open key list", NULL, (LPCSTR)NULL, true);
			hRet = NULL;
		}
	}

//	ENDINTFS("*OpnRegKey2");

	return hRet;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HKEY OpnRegKey(HKEY hKey, LPCVOID subKey, LPCVOID clss, DWORD opts, REGSAM rsam, bool create, DWORD* disp, bool* inIni, bool ansi)
{
//	return ansi ?
//		OpnRegKey(hKey, (LPCSTR) subKey, (LPCSTR) clss, opts, rsam, create, disp, inIni) :
//		OpnRegKey(hKey, (LPCWSTR)subKey, (LPCWSTR)clss, opts, rsam, create, disp, inIni);
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	wstring skw     = L"";
	wstring clw     = L"";
	LPCWSTR subKeyW = (LPCWSTR)subKey;
	LPCWSTR clssW   = (LPCWSTR)clss;

	if( ansi )
	{
		if( subKey )
		{
//			skw     = CharToWChar((LPCSTR)subKey);
			skw     = CharToWChar((LPCSTR)subKey, skw);
			subKeyW = skw.c_str();
		}
		if( clss )
		{
//			clw     = CharToWChar((LPCSTR)clss);
			clw     = CharToWChar((LPCSTR)clss, clw);
			clssW   = clw.c_str();
		}
	}
	else
	{
		if( subKeyW ) skw = subKeyW;
		if( clssW   ) clw = clssW;
	}

	HKEY hRet = NULL;
	HKEY hOpn = NULL;
	bool port = IsPortable(hKey, subKeyW); // see if not tracking yet but exists in ini registry
	bool opn  = port;

	if( inIni ) *inIni = port || create;

	LOGREG(create ? "OpnRegKey: want to create the key if it doesn't exist"
				  : "OpnRegKey: want to just open the key",
			NULL, (LPCSTR)NULL, true);

	#ifdef _LOGREG
	if( opn )   LOGREG("OpnRegKey: found key in portable registry", NULL, (LPCSTR)NULL, true);
	#endif

	HKEY hSys   = GetSysKey(hKey);
	bool ignore = IgnoreRegKey(hSys, subKeyW);

	if( !ignore )
	{
		ByPassRegBeg();
		LONG ret = RegOpenKeyExW(hSys, subKeyW, 0, KEY_READ, &hOpn);
		bool sys = ret == ERROR_SUCCESS && hOpn;
		opn      = opn || sys;
		ByPassRegEnd();

		#ifdef _LOGREG
		if( sys ) LOGREG("OpnRegKey: found key in system registry", hOpn, (LPCSTR)NULL, true);
		#endif
	}
	else if( !create && !opn )
		return NULL; // not in ini, don't want created, and ignoring if in system

	if( create || opn )
	{
		regKey   newkey;
//		gRegKeys.Lock();
//		gRegKeys.push_front(newkey);
//		regKeyIt rit = gRegKeys.begin();
//		rit->handle  = (HKEY)&gRegKeys.front();
//		if( gMaxOpenKeys < gRegKeys.size() )
//			gMaxOpenKeys = gRegKeys.size();
//		gRegKeys.Unlock();
//		regKeyIt rit = gRegKeys.Open(newkey, hOpn);
		regKey* rit = gRegKeys.Open(newkey, hOpn);

//		if( rit != gRegKeys.end() )
		if( rit )
		{
			LOGREG("OpnRegKey: added key to open key list", NULL, (LPCSTR)NULL, true);
			hRet = AddRegKey(hKey, skw.c_str(), clw.c_str(), create, opts, disp, rit, hOpn, opn, port);
		}
		else
		{
			LOGREG("OpnRegKey: failed to add key to open key list", NULL, (LPCSTR)NULL, true);
			hRet = NULL;
		}
	}

	return hRet;
}

#endif // _FUNCSAW

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool GetRegVal(HKEY hKey, LPCSTR subKey, LPCSTR value, DWORD* type, BYTE* data, DWORD* size, LONG& ret)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	astring sect;
	bool    okay = false;
	bool    fnd  = GetSect(hKey, subKey, sect);
#ifdef _LOGREG
	if(    !fnd )  LOGGET("GetRegVal: hKey's skey not found - returning false", true);
#endif
	if(    !fnd )  return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		astring sval = QKey(value);
		okay         = MemRegGetVal(sect, sval, data, size, type, ret);
		UnlockMemReg();
	}
#ifdef CONFIGREG
	else
#endif
#endif
#ifdef CONFIGREG
	{
		okay = GetBINARY(sect, value, data, size, type, ret);
	}
#endif
	return okay;
}

// ----------------------------------------------------------------------------
bool GetRegVal2(castring& sect, LPCSTR value, DWORD* type, BYTE* data, DWORD* size, LONG& ret)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	bool okay = false;
	bool fnd  = sect.size() > 0;
#ifdef _LOGREG
	if( !fnd )  LOGGET("GetRegVal: hKey's skey not found - returning false", true);
#endif
	if( !fnd )  return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		astring sval = QKey(value);
		okay         = MemRegGetVal(sect, sval, data, size, type, ret);
		UnlockMemReg();
	}
#ifdef CONFIGREG
	else
#endif
#endif
#ifdef CONFIGREG
	{
		okay = GetBINARY(sect, value, data, size, type, ret);
	}
#endif
	return okay;
}

// ----------------------------------------------------------------------------
bool GetRegVal(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD* type, BYTE* data, DWORD* size, LONG& ret)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	wstring sect;
	bool    okay = false;
	bool    fnd  = GetSect(hKey, subKey, sect);
#ifdef _LOGREG
	if(    !fnd )  LOGGET("GetRegVal: hKey's skey not found - returning false", true);
#endif
	if(    !fnd )  return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		wstring sval = QKey(value);
		okay         = MemRegGetVal(sect, sval, data, size, type, ret);
		UnlockMemReg();
	}
#ifdef CONFIGREG
	else
#endif
#endif
#ifdef CONFIGREG
	{
		okay = GetBINARY(sect, value, data, size, type, ret);
	}
#endif
	return okay;
}

// ----------------------------------------------------------------------------
bool GetRegVal2(cwstring& sect, LPCWSTR value, DWORD* type, BYTE* data, DWORD* size, LONG& ret)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	bool okay = false;
	bool fnd  = sect.size() > 0;
#ifdef _LOGREG
	if( !fnd )  LOGGET("GetRegVal: hKey's skey not found - returning false", true);
#endif
	if( !fnd )  return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		wstring sval = QKey(value);
		okay         = MemRegGetVal(sect, sval, data, size, type, ret);
		UnlockMemReg();
	}
#ifdef CONFIGREG
	else
#endif
#endif
#ifdef CONFIGREG
	{
		okay = GetBINARY(sect, value, data, size, type, ret);
	}
#endif
	return okay;
}

#ifndef _FUNCSAW
// ----------------------------------------------------------------------------
bool GetRegVal(HKEY hKey, LPCVOID subKey, LPCVOID value, DWORD* type, BYTE* data, DWORD* size, LONG& ret, bool ansi)
{
	return ansi ?
		GetRegVal(hKey, (LPCSTR) subKey, (LPCSTR) value, type, data, size, ret) :
		GetRegVal(hKey, (LPCWSTR)subKey, (LPCWSTR)value, type, data, size, ret);
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SetRegVal(HKEY hKey, LPCSTR subKey, LPCSTR value, DWORD type, CONST BYTE* data, DWORD size)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	astring sect;
	bool    fnd = GetSect(hKey, subKey, sect);
#ifdef _LOGREG
	if(    !fnd ) LOGGET("SetRegVal: hKey's skey not found - returning false", true);
#endif
	if(    !fnd ) return false;

	astring     sval  = QKey(value);
	bool        str1l = type == REG_SZ  || type == REG_EXPAND_SZ;
	CONST BYTE* bytes = data;
	BYTE*       token = NULL;
#ifdef WFSPLUGIN
	bool        tokz1 = gRegTokens == 1 && gPipeData.memReg < 2;
	bool        tokz2 = gRegTokens == 2;
	bool        tokiz = str1l && gPipeData.redirWFS && (tokz1 || tokz2);
	if( tokiz ) token = TokenizeRegVal(sect, sval, data, size);
	if( token ) bytes = token;
#endif
#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		bool    okay  = MemRegHasKey(sect);
		if(    !okay )  MemRegAddKey(sect, TmpDotRegKey(sect), true);
		bool    upd   = MemRegSetVal(sect, sval, bytes, size,  type);
		UnlockMemReg();

#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
		{
			if( token ) delete [] token;
			return true;
		}
	}
#endif
#ifdef CONFIGREG
	bool nullIt = str1l  || type  == REG_MULTI_SZ;
	bool ret    = SetBINARY(sect, value, type, bytes, size, nullIt);
	if(  token )  delete [] token;

	return ret;
#endif
}

// ----------------------------------------------------------------------------
bool SetRegVal2(castring& sect, LPCSTR value, DWORD type, CONST BYTE* data, DWORD size)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	bool fnd = sect.size() > 0;
#ifdef _LOGREG
	if( !fnd ) LOGGET("SetRegVal: hKey's skey not found - returning false", true);
#endif
	if( !fnd ) return false;

	astring     sval  = QKey(value);
	bool        str1l = type == REG_SZ  || type == REG_EXPAND_SZ;
	CONST BYTE* bytes = data;
	BYTE*       token = NULL;
#ifdef WFSPLUGIN
	bool        tokz1 = gRegTokens == 1 && gPipeData.memReg < 2;
	bool        tokz2 = gRegTokens == 2;
	bool        tokiz = str1l && gPipeData.redirWFS && (tokz1 || tokz2);
	if( tokiz ) token = TokenizeRegVal(sect, sval, data, size);
	if( token ) bytes = token;
#endif
#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		bool    okay  = MemRegHasKey(sect);
		if(    !okay )  MemRegAddKey(sect, TmpDotRegKey(sect), true);
		bool    upd   = MemRegSetVal(sect, sval, bytes, size,  type);
		UnlockMemReg();

#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
		{
			if( token ) delete [] token;
			return true;
		}
	}
#endif
#ifdef CONFIGREG
	bool nullIt = str1l  || type  == REG_MULTI_SZ;
	bool ret    = SetBINARY(sect, value, type, bytes, size, nullIt);
	if(  token )  delete [] token;

	return ret;
#endif
}

// ----------------------------------------------------------------------------
bool SetRegVal(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD type, CONST BYTE* data, DWORD size)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	wstring sect;
	bool    fnd = GetSect(hKey, subKey, sect);
#ifdef _LOGREG
	if(    !fnd ) LOGGET("SetRegVal: hKey's skey not found - returning false", true);
#endif
	if(    !fnd ) return false;

	wstring     sval  = QKey(value);
	bool        str1l = type == REG_SZ  || type == REG_EXPAND_SZ;
	CONST BYTE* bytes = data;
	BYTE*       token = NULL;
#ifdef WFSPLUGIN
	bool        tokz1 = gRegTokens == 1 && gPipeData.memReg < 2;
	bool        tokz2 = gRegTokens == 2;
	bool        tokiz = str1l && gPipeData.redirWFS && (tokz1 || tokz2);
	if( tokiz ) token = TokenizeRegVal(sect, sval, data, size);
	if( token ) bytes = token;
#endif
#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		bool    okay  = MemRegHasKey(sect);
		if(    !okay )  MemRegAddKey(sect, TmpDotRegKey(sect), true);
		bool    upd   = MemRegSetVal(sect, sval, bytes, size,  type);
		UnlockMemReg();

#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
		{
			if( token ) delete [] token;
			return true;
		}
	}
#endif
#ifdef CONFIGREG
	bool nullIt = str1l  || type  == REG_MULTI_SZ;
	bool ret    = SetBINARY(sect, value, type, bytes, size, nullIt);
	if(  token )  delete [] token;

	return ret;
#endif
}

// ----------------------------------------------------------------------------
bool SetRegVal2(cwstring& sect, LPCWSTR value, DWORD type, CONST BYTE* data, DWORD size)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	bool fnd = sect.size() > 0;
#ifdef _LOGREG
	if( !fnd ) LOGGET("SetRegVal: hKey's skey not found - returning false", true);
#endif
	if( !fnd ) return false;

	wstring     sval  = QKey(value);
	bool        str1l = type == REG_SZ  || type == REG_EXPAND_SZ;
	CONST BYTE* bytes = data;
	BYTE*       token = NULL;
#ifdef WFSPLUGIN
	bool        tokz1 = gRegTokens == 1 && gPipeData.memReg < 2;
	bool        tokz2 = gRegTokens == 2;
	bool        tokiz = str1l && gPipeData.redirWFS && (tokz1 || tokz2);
	if( tokiz ) token = TokenizeRegVal(sect, sval, data, size);
	if( token ) bytes = token;
#endif
#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		bool    okay  = MemRegHasKey(sect);
		if(    !okay )  MemRegAddKey(sect, TmpDotRegKey(sect), true);
		bool    upd   = MemRegSetVal(sect, sval, bytes, size,  type);
		UnlockMemReg();

#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
		{
			if( token ) delete [] token;
			return true;
		}
	}
#endif
#ifdef CONFIGREG
	bool nullIt = str1l  || type  == REG_MULTI_SZ;
	bool ret    = SetBINARY(sect, value, type, bytes, size, nullIt);
	if(  token )  delete [] token;

	return ret;
#endif
}

#ifndef _FUNCSAW
// ----------------------------------------------------------------------------
bool SetRegVal(HKEY hKey, LPCVOID subKey, LPCVOID value, DWORD type, CONST BYTE* data, DWORD size, bool ansi)
{
	return ansi ?
		SetRegVal(hKey, (LPCSTR) subKey, (LPCSTR) value, type, data, size) :
		SetRegVal(hKey, (LPCWSTR)subKey, (LPCWSTR)value, type, data, size);
}
#endif

#ifdef _FUNCSAW
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool DelRegKey(HKEY hKey, LPCSTR subKey)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	astring sect;
	bool    fnd = GetSect(hKey, subKey, sect);
#ifdef _LOGREG
	if(    !fnd ) LOGGET("DelRegKey: hKey's skey not found - returning false", true);
#endif
	if(    !fnd ) return false;

	if( gPipeData.regIgnDel )
	{
		CHAR    akey[MAXPATH*2];
		strcpy (akey, sect.c_str());
		_strlwr(akey);
		LockMemReg();
		astringAIt ait = std::find(gRegIgnDelsA.begin(), gRegIgnDelsA.end(), akey);
		if( ait == gRegIgnDelsA.end() )
		{
			gRegIgnDelsA.push_back(akey);
			gRegIgnDelsW.push_back(CharToWChar(akey));
			std::sort(gRegIgnDelsA.begin(), gRegIgnDelsA.end(), str::astringLess);
			std::sort(gRegIgnDelsW.begin(), gRegIgnDelsW.end(), str::wstringLess);
		}
		UnlockMemReg();
	}

	if( !IsPortable(sect) ) return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		bool upd = MemRegDelKey(sect);
		UnlockMemReg();
#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
			return true;
	}
#endif
#ifdef CONFIGREG
	return SetIniSection(sect.c_str(), NULL) == TRUE;
#endif
}

// ----------------------------------------------------------------------------
bool DelRegKey(HKEY hKey, LPCWSTR subKey)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	wstring sect;
	bool    fnd = GetSect(hKey, subKey, sect);
#ifdef _LOGREG
	if(    !fnd ) LOGGET("DelRegKey: hKey's skey not found - returning false", true);
#endif
	if(    !fnd ) return false;

	if( gPipeData.regIgnDel )
	{
		WCHAR   wkey[MAXPATH*2];
		wcscpy (wkey, sect.c_str());
		_wcslwr(wkey);
		LockMemReg();
		wstringAIt it = std::find(gRegIgnDelsW.begin(), gRegIgnDelsW.end(), wkey);
		if( it == gRegIgnDelsW.end() )
		{
			gRegIgnDelsA.push_back(WCharToChar(wkey));
			gRegIgnDelsW.push_back(wkey);
			std::sort(gRegIgnDelsA.begin(), gRegIgnDelsA.end(), str::astringLess);
			std::sort(gRegIgnDelsW.begin(), gRegIgnDelsW.end(), str::wstringLess);
		}
		UnlockMemReg();
	}

	if( !IsPortable(sect) ) return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		bool upd = MemRegDelKey(sect);
		UnlockMemReg();
#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
			return true;
	}
#endif
#ifdef CONFIGREG
	return SetIniSection(sect.c_str(), NULL) == TRUE;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
bool DelRegKey(HKEY hKey, LPCVOID subKey, bool ansi)
{
//	return ansi ?
//		DelRegKey(hKey, (LPCSTR) subKey) :
//		DelRegKey(hKey, (LPCWSTR)subKey);
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	wstring skw     = L"";
	LPCWSTR subKeyW = (LPCWSTR)subKey;

	if( ansi )
	{
		if( subKey )
		{
//			skw     = CharToWChar((LPCSTR)subKey);
			skw     = CharToWChar((LPCSTR)subKey, skw);
			subKeyW = skw.c_str();
		}
	}
	else
	{
		if( subKeyW ) skw = subKeyW;
	}

	wstring sect;
	bool    fnd = GetSect(hKey, subKeyW, sect);
#ifdef _LOGREG
	if(    !fnd ) LOGGET("DelRegKey: hKey's skey not found - returning false", true);
#endif
	if(    !fnd ) return false;

	if( gPipeData.regIgnDel )
	{
		WCHAR   wkey[MAXPATH*2];
		wcscpy (wkey, sect.c_str());
		_wcslwr(wkey);
		LockMemReg();
		wstringAIt it = std::find(gRegIgnDelsW.begin(), gRegIgnDelsW.end(), wkey);
		if( it == gRegIgnDelsW.end() )
		{
			gRegIgnDelsA.push_back(WCharToChar(wkey));
			gRegIgnDelsW.push_back(wkey);
			std::sort(gRegIgnDelsA.begin(), gRegIgnDelsA.end(), str::astringLess);
			std::sort(gRegIgnDelsW.begin(), gRegIgnDelsW.end(), str::wstringLess);
		}
		UnlockMemReg();
	}

	if( !IsPortable(sect) ) return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		bool upd = MemRegDelKey(sect);
		UnlockMemReg();
#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
			return true;
	}
#endif
#ifdef CONFIGREG
	return SetIniSection(sect.c_str(), NULL) == TRUE;
#endif
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool DelRegVal(HKEY hKey, LPCSTR value)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	astring skey = GetKeyA(hKey);
	if( !skey.size() ) return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		astring sval = QKey(value);
		bool    upd  = MemRegDelVal(skey, sval);
		UnlockMemReg();
#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
			return true;
	}
#endif
#ifdef CONFIGREG
	astring sky = value ? QKey(value) : "";
	LPCSTR  qky = value ? sky.c_str() : value;
	return  SetIniString(skey.c_str(), qky, NULL) == TRUE;
#endif
}

// ----------------------------------------------------------------------------
bool DelRegVal(HKEY hKey, LPCWSTR value)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	wstring skey = GetKeyW(hKey);
	if( !skey.size() ) return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		wstring sval = QKey(value);
		bool    upd  = MemRegDelVal(skey, sval);
		UnlockMemReg();
#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
			return true;
	}
#endif
#ifdef CONFIGREG
	wstring sky = value ? QKey(value) : L"";
	LPCWSTR qky = value ? sky.c_str() : value;
	return  SetIniString(skey.c_str(), qky, NULL) == TRUE;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
bool DelRegVal(HKEY hKey, LPCVOID value, bool ansi)
{
//	return ansi ? DelRegVal(hKey, (LPCSTR)value) : DelRegVal(hKey, (LPCWSTR)value);
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	wstring svl    = L"";
	LPCWSTR valueW = (LPCWSTR)value;

	if( ansi )
	{
		if( value )
		{
//			svl    = CharToWChar((LPCSTR)value);
			svl    = CharToWChar((LPCSTR)value, svl);
			valueW = svl.c_str();
		}
	}
	else
	{
		if( valueW ) svl = valueW;
	}

	wstring skey = GetKeyW(hKey);
	if( !skey.size() ) return false;

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		wstring sval = QKey(valueW);
		bool    upd  = MemRegDelVal(skey, sval);
		UnlockMemReg();
#ifdef CONFIGREG
		if( gPipeData.memReg > 1 || !upd )
#endif
			return true;
	}
#endif
#ifdef CONFIGREG
	wstring sky = valueW ? QKey(valueW) : L"";
	LPCWSTR qky = valueW ? sky.c_str()  : valueW;
	return  SetIniString (skey.c_str(), qky, NULL) == TRUE;
#endif
}

#endif // _FUNCSAW

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//bool EnmRegKey(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey, DWORD* sznm, LONG& ret, bool ansi)
bool EnmRegKey(regKey* kIt, HKEY hKey, LONG& ret, bool getClass, bool ansi)
{
	wstring skey = GetKeyW(kIt, hKey);
	LPCWSTR skys = skey.c_str();

	if( kIt->ekeys == NULL )
	{
		kIt->ekeys =  new wstringsA;
//		kIt->ekeys =  new subKeysA;
	}
	else
		kIt->ekeys->clear();

#ifdef INMEMREG
#ifdef CONFIGREG
	if( gPipeData.memReg )
#endif
	{
		LockMemReg();
		MemRegGetKeys(*kIt->ekeys);
		UnlockMemReg();
	}
#ifdef CONFIGREG
	else
#endif
#endif
#ifdef CONFIGREG
	{
		DWORD szbuff = 0;
		GetSZ(astring(""), (LPCSTR)NULL, NULL, &szbuff); // get the buffer size required for all section names

		#ifdef _LOGREG
		WCHAR    msg[MAXPATH*2];
		_snwprintf(msg, SIZEOF(msg), L"EnmRegKey: creating storage of %lu bytes for file's section names", szbuff);
		LogToIni(msg, true);
		#endif

		if( szbuff )
		{
			WCHAR* buffer = new WCHAR[szbuff];
			GetSZ(wstring(L""), (LPCWSTR)NULL, (BYTE*)buffer, &szbuff); // get the list of section names

			while( *buffer )
			{
				kIt->ekeys->push_back(buffer);
				buffer += wcslen(buffer) + 1;
			}

			delete [] buffer;
		}
	}
#endif

	#ifdef _LOGREG
	WCHAR    msg[MAXPATH*2];
	_snwprintf(msg, SIZEOF(msg), L"EnmRegKey: found %lu key section names in the storage", kIt->ekeys->size());
	LogToIni(msg, true);
	#endif

	wstring     subk;
	wstringsSI  tnames;
	cwstringAIt neIt = kIt->ekeys->end();
	size_t      lkey = skey.size(), slsh;

	for( cwstringAIt sIt = kIt->ekeys->begin(); sIt != neIt; ++sIt )
	{
		// remove the ones that don't start with the key's full path
		if( sIt->size() <  lkey )                 continue;
		if( _wcsnicmp(sIt->c_str(), skys, lkey) ) continue;

		// remove the ones that equal the key's full path's length
		if( sIt->size() == lkey )                 continue;

		// remove the ones that aren't subkeys of the given key path
		if( sIt->at(lkey) != L'\\' )              continue;

		// keep only the substrings after the key's full path length
		subk = sIt->substr(lkey+1);

		// keep only the substrings to the end-of-string or first '\'
		slsh = subk.find(L'\\');
		if( slsh != wstring::npos )
			subk  = subk.substr(0, slsh);

		tnames.insert(subk);
	}

	// add in any system registry subkeys (if not "to be ignored")

	if( gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
	{
		LONG  ret;
		CHAR  anam[MAXPATH*2];
		WCHAR wnam[MAXPATH*2], sect[MAXPATH*2];
		DWORD osiz = SIZEOF(anam), size = osiz, i = 0;

		ByPassRegBeg();

		while( true )
		{
			if( ansi )
			{
				if( apifRegEnumKeyA )
					ret = apifRegEnumKeyA(kIt->hKey, i, anam, size);
				else
					ret =     RegEnumKeyA(kIt->hKey, i, anam, size);
			}
			else
			{
				if( apifRegEnumKeyW )
					ret = apifRegEnumKeyW(kIt->hKey, i, wnam, size);
				else
					ret =     RegEnumKeyW(kIt->hKey, i, wnam, size);
			}

			if( ret == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
			{
				if( ansi ) wcscpy(wnam, CharToWChar(anam).c_str());
				_snwprintf(sect, SIZEOF(sect), L"%s\\%s", kIt->pathW.c_str(), wnam);
				if( !IgnoreRegKey(sect) ) tnames.insert(wnam);
				size = osiz;
				i++;
			}
			else
				break;
		}

		ByPassRegEnd();
	}

	kIt->ekeys->clear();
	kIt->ekeys->reserve(tnames.size());

//	for( cwstringSIt it = tnames.begin(); it != tnames.end(); ++it )
	for( cwstringSIIt it = tnames.begin(); it != tnames.end(); ++it )
		kIt->ekeys->push_back(*it);

	#ifdef _LOGREG
	_snwprintf(msg, SIZEOF(msg), L"EnmRegKey: have %lu subkeys in the storage", kIt->ekeys->size());
	LogToIni(msg, true);
	#endif

	if( !kIt->ekeys->size() && !gPipeData.regMerge && !gPipeData.filReg ) return false;

	return true;
}

#ifdef _FUNCSAW
// ----------------------------------------------------------------------------
//bool EnmRegKey(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey, DWORD index, LPSTR name, DWORD* sznm, LPSTR clss, DWORD* szcl, LONG& ret)
bool EnmRegKey(regKey* kIt, HKEY hKey, DWORD index, LPSTR name, DWORD* sznm, LPSTR clss, DWORD* szcl, LONG& ret)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	CHAR     msg[MAXPATH*2];
	_snprintf(msg, SIZEOF(msg), "EnmRegKey: index=%lu, name=%s, sznm=%lu, clss=%s, szcl=%lu",
			 index, name ? "<passed>" : "<null>", sznm ? *sznm : 0, clss ? "<passed>" : "<null>", szcl ? *szcl : 0);
	LogToIni(msg, true);
	#endif

	// can't do this here - there might be subkeys of kIt/hKey that are in the .reg
//	if( !IsPortable(kIt->pathA) ) return false;

	bool got = kIt->ekeys != NULL ? true : EnmRegKey(kIt, hKey, ret, clss != NULL, true);

//	gKeysGet++;

	if( got )
	{
		if( index < kIt->ekeys->size() )
		{
			astring s     = WCharToChar(kIt->ekeys->at(index));
			LPCSTR  b     = s.c_str();
			size_t  slen  = s.size();
			bool    gotIt = false;

			if( sznm )
			{
				if( *sznm < slen+1 ) ret = ERROR_MORE_DATA;
				str::tcsmaxcpy(name, b, (DWORD)slen, *sznm);
				*sznm = (DWORD)min(slen, *sznm);
			}

			if( clss || szcl )
			{
//				gClassGet++;
				LONG    ret;
				DWORD   type;
				astring bsect = kIt->pathA + "\\" + s;
				gotIt = GetRegVal2(bsect, (LPCSTR)REG_CLASSNM, &type, (BYTE*)clss, szcl, ret);

				if( !gotIt && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
				{
					ByPassRegBeg();
					HKEY hSys = NULL;
					RegOpenKeyA (kIt->hKey, b, &hSys);
					gotIt     = hSys && RegQueryInfoKeyA(hSys, clss, szcl, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS;
					RegCloseKey(hSys);
					ByPassRegEnd();
				}
			}

			if( !gotIt && clss ) *clss = '\0';
			if( !gotIt && szcl ) *szcl =   0;

			#ifdef _LOGREG
			CHAR     msg[MAXPATH*2];
			_snprintf(msg, SIZEOF(msg), "EnmRegKey: returning info for *****%s***** subkey", b ? b : "<null>");
			LogToIni(msg, true);
			#endif
		}
		else // didn't find "index"th subkey
		{
			ret = ERROR_NO_MORE_ITEMS;
			LOGREG("EnmRegKey: done with storage - returning no more items", NULL, (LPCSTR)NULL, true);
			delete kIt->ekeys;
			kIt->ekeys = NULL;
		}
	}

	return got;
}

// ----------------------------------------------------------------------------
//bool EnmRegKey(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, LPWSTR clss, DWORD* szcl, LONG& ret)
bool EnmRegKey(regKey* kIt, HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, LPWSTR clss, DWORD* szcl, LONG& ret)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	WCHAR    msg[MAXPATH*2];
	_snwprintf(msg, SIZEOF(msg), L"EnmRegKey: index=%lu, name=%s, sznm=%lu, clss=%s, szcl=%lu",
			 index, name ? L"<passed>" : L"<null>", sznm ? *sznm : 0, clss ? L"<passed>" : L"<null>", szcl ? *szcl : 0);
	LogToIni(msg, true);
	#endif

	// can't do this here - there might be subkeys of kIt/hKey that are in the .reg
//	if( !IsPortable(kIt->pathW) ) return false;

	bool got = kIt->ekeys != NULL ? true : EnmRegKey(kIt, hKey, ret, clss != NULL, false);

//	gKeysGet++;

	if( got )
	{
		if( index < kIt->ekeys->size() )
		{
			wstring s     = kIt->ekeys->at(index);
			LPCWSTR b     = s.c_str();
			size_t  slen  = s.size();
			bool    gotIt = false;

			if( sznm )
			{
				if( *sznm < slen+1 ) ret = ERROR_MORE_DATA;
				str::tcsmaxcpy(name, b, (DWORD)slen, *sznm);
				*sznm = (DWORD)min(slen, *sznm);
			}

			if( clss || szcl )
			{
//				gClassGet++;
				LONG    ret;
				DWORD   type;
				wstring bsect = kIt->pathW + L"\\" + s;
				gotIt = GetRegVal2(bsect, (LPCWSTR)REG_CLASSNM, &type, (BYTE*)clss, szcl, ret);

				if( !gotIt && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
				{
					ByPassRegBeg();
					HKEY hSys = NULL;
					RegOpenKeyW(kIt->hKey, b, &hSys);
					gotIt     = hSys && RegQueryInfoKeyW(hSys, clss, szcl, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS;
					RegCloseKey(hSys);
					ByPassRegEnd();
				}
			}

			if( !gotIt && clss ) *clss = L'\0';
			if( !gotIt && szcl ) *szcl =    0;

			#ifdef _LOGREG
			WCHAR    msg[MAXPATH*2];
			_snwprintf(msg, SIZEOF(msg), L"EnmRegKey: returning info for *****%s***** subkey", b ? b : L"<null>");
			LogToIni(msg, true);
			#endif
		}
		else // didn't find "index"th subkey
		{
			ret = ERROR_NO_MORE_ITEMS;
			LOGREG("EnmRegKey: done with storage - returning no more items", NULL, (LPCSTR)NULL, true);
			delete kIt->ekeys;
			kIt->ekeys = NULL;
		}
	}

	return got;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
bool EnmRegKey(regKeyIt& kIt, HKEY hKey, DWORD index, LPVOID name, DWORD* sznm, LPVOID clss, DWORD* szcl, LONG& ret, bool ansi)
{
//	return ansi ?
//		EnmRegKey(kIt, hKey, index, (LPSTR) name, sznm, (LPSTR) clss, szcl, ret) :
//		EnmRegKey(kIt, hKey, index, (LPWSTR)name, sznm, (LPWSTR)clss, szcl, ret);
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	{
	WCHAR    msg[MAXPATH*2];
	_snwprintf(msg, SIZEOF(msg), L"EnmRegKey: index=%lu, name=%s, sznm=%lu, clss=%s, szcl=%lu",
			 index, name ? L"<passed>" : L"<null>", sznm ? *sznm : 0, clss ? L"<passed>" : L"<null>", szcl ? *szcl : 0);
	LogToIni(msg, true);
	}
	#endif

	// can't do this here - there might be subkeys of kIt/hKey that are in the .reg
//	if( !IsPortable(kIt->pathW) ) return false;

	bool got = kIt->ekeys != NULL ? true : EnmRegKey(kIt, hKey, sznm, ret, clss != NULL, ansi);
	if( !got ) return false;

	if( index >= kIt->ekeys->size() ) // didn't find "index"th subkey
	{
		ret = ERROR_NO_MORE_ITEMS;
		LOGREG("EnmRegKey: done with storage - returning no more items", NULL, (LPCSTR)NULL, true);
		delete kIt->ekeys;
		kIt->ekeys = NULL;
		return true;
	}

	DWORD      i   = 0;
	cwstringIt bIt = kIt->ekeys->begin(), eIt = kIt->ekeys->end(), sIt;

	for( sIt = bIt; sIt != eIt; ++sIt, i++ )
	{
		if( i == index ) break;
	}

	LPSTR   nameA = (LPSTR) name;
	LPWSTR  nameW = (LPWSTR)name;
	LPSTR   clssA = (LPSTR) clss;
	LPWSTR  clssW = (LPWSTR)clss;

	astring sa    = WCharToChar(*sIt);
//	astring sa    = WCharToChar(*sIt, sa);
	wstring sw    = *sIt;
	LPCSTR  ba    = sa.c_str();
	LPCWSTR bw    = sw.c_str();
	size_t  slen  = sw.size();
	bool    gotIt = false;

	if( sznm )
	{
		if( *sznm < slen+1 )
			ret   = ERROR_MORE_DATA;
		if( ansi )
			str::tcsmaxcpy(nameA, ba, slen, *sznm);
		else
			str::tcsmaxcpy(nameW, bw, slen, *sznm);
		*sznm = min(slen, *sznm);
	}

	if( clssW || szcl )
	{
		LONG  ret;
		DWORD type;

		gotIt = GetRegVal(hKey, sIt->c_str(), (LPCVOID)REG_CLASSNM, &type, (BYTE*)clss, szcl, ret, ansi);

		if( gotIt == false && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		{
			HKEY hSys = NULL;
			ByPassRegBeg();
			RegOpenKeyW(kIt->hKey, bw, &hSys);

			if( ansi )
				gotIt = hSys && RegQueryInfoKeyA(hSys, clssA, szcl, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS;
			else
				gotIt = hSys && RegQueryInfoKeyW(hSys, clssW, szcl, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS;

			RegCloseKey(hSys);
			ByPassRegEnd();
		}
	}

	if( !gotIt )
	{
		if( clss )
		{
			if( ansi ) *clssA =  '\0';
			else       *clssW = L'\0';
		}

		if( szcl ) *szcl = 0;
	}

	#ifdef _LOGREG
	{
	WCHAR    msg[MAXPATH*2];
	_snwprintf(msg, SIZEOF(msg), L"EnmRegKey: returning info for *****%s***** subkey", bw ? bw : L"<null>");
	LogToIni(msg, true);
	}
	#endif

	return true;
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//bool EnmRegVal(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey, DWORD index, LPSTR name, DWORD* sznm, DWORD* type, BYTE* data, DWORD* szdata, LONG& ret)
bool EnmRegVal(regKey* kIt, HKEY hKey, DWORD index, LPSTR name, DWORD* sznm, DWORD* type, BYTE* data, DWORD* szdata, LONG& ret)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	CHAR     msg[MAXPATH*2];
	_snprintf(msg, SIZEOF(msg), "EnmRegVal: index=%lu, name=%s, sznm=%lu, type=%s, data=%s, szdata=%lu",
			 index, name ? "<passed>" : "<null>", sznm ? *sznm : 0, type ? "<passed>" : "<null>", data ? "<passed>" : "<null>", szdata ? *szdata : 0);
	LogToIni(msg, true);
	LogToIni(kIt->pathA.c_str(), true);
	#endif

	// if the key isn't in the .reg, the mode in use is irrelevant when val browsing
//	if( !IsPortable(kIt->pathA) && !gPipeData.regMerge ) return false;
	if( !IsPortable(kIt->pathA) ) return false;

//	gValsGet++;

//	if( index == 0 )
	if( kIt->evals == NULL )
	{
//		wstrings snames;
//		wstringsS snames;
//		wstringsA snames;
//		wstring  skey  =  GetKeyW(kIt, eIt, hKey);

		if( kIt->evals == NULL )
		{
//			kIt->evals =  new wstrings;
//			kIt->evals =  new wstringsS;
			kIt->evals =  new wstringsA;
		}
		else
			kIt->evals->clear();

#ifdef INMEMREG
#ifdef CONFIGREG
		if( gPipeData.memReg )
#endif
		{
			LockMemReg();
//			snames = MemRegGetKeyVals(skey, REG_CLASSNMSZW);
//			MemRegGetKeyVals(skey, REG_CLASSNMSZW, snames);
			MemRegGetKeyVals(kIt->pathW, *kIt->evals);
//			snames.remove(REG_CLASSNMSZW);
//			snames.erase(REG_CLASSNMSZW);
			UnlockMemReg();

//			if( snames.size() == 1 && snames[0] == L"@" )
//			{
//				LONG  ret;
//				DWORD type;
//				WCHAR data[16] = L"";
//				DWORD size     = SIZEOF(data);
//				MemRegGetVal(skey, snames[0], (BYTE*)data, &size, &type, ret);
//				if( ret != ERROR_SUCCESS || *data || !size )
//					snames.remove(L"@");
//			}
		}
#ifdef CONFIGREG
		else
#endif
#endif
#ifdef CONFIGREG
		{
			DWORD szbuff = 0;
//			GetSZ(skey, NULL, NULL, &szbuff); // get the buffer size required for all value names
			GetSZ(kIt->pathW, NULL, NULL, &szbuff); // get the buffer size required for all value names

			#ifdef _LOGREG
			_snprintf(msg, SIZEOF(msg), "EnmRegVal: creating storage of %lu bytes for key's value names", szbuff);
			LogToIni(msg, true);
			#endif

			if( szbuff < 2 )
			{
				LOGREG("EnmRegVal: no value names for that key in ini - returning false", NULL, (LPCSTR)NULL, true);
				return false;
			}

			WCHAR* buffer = new WCHAR[szbuff];
//			GetSZ(skey, NULL, (BYTE*)buffer, &szbuff); // get the list of value names
			GetSZ(kIt->pathW, NULL, (BYTE*)buffer, &szbuff); // get the list of value names

			while( *buffer )
			{
				if( _wcsicmp(buffer, REG_CLASSNMSZW) == 0 )
				{
					buffer += wcslen(buffer) + 1; // skip the key class value
					if( !(*buffer) ) break;
				}

				if( _wcsicmp(buffer, REG_DEFAULTSZW) == 0 )
				{
					WCHAR   str[16];
					DWORD   size = SIZEOF(str);
					LPCWSTR mpty = L"hex(1):00,00";
//					GetSZ(skey, (LPCWSTR)REG_DEFAULT, (BYTE*)str, &size);
					GetSZ(kIt->pathW, (LPCWSTR)REG_DEFAULT, (BYTE*)str, &size);

					if( wcsncmp(str, mpty, wcslen(mpty)) == 0 )
					{
						buffer += wcslen(buffer) + 1; // skip empty default key values
						if( !(*buffer) ) break;
					}
				}

//				snames.push_back(buffer);
//				snames.insert(buffer);
				kIt->evals->push_back(buffer);
				buffer += wcslen(buffer) + 1;
			}

			delete [] buffer;
		}
#endif
		// add in any system registry subvals

//		if( gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		if( gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY && !IgnoreRegKey(kIt->pathA) )
		{
//			WCHAR   name[MAXPATH*2] = L"";
			WCHAR   name[MAXPATH*2];
			DWORD   size = SIZEOF(name), i = 0;
			wstring quot = L"\"", snmw;
			ByPassRegBeg();

			while( true )
			{
				LONG ret  = RegEnumValueW(kIt->hKey, i, name, &size, NULL, NULL, NULL, NULL);

				if( ret  == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
				{
//					snmw  = size ? quot + name + quot : name;
					snmw  = size && *name ? quot + name + quot : REG_DEFAULTSZW;
//					snames.push_back(snmw);
//					snames.insert(snmw);
					LOGREG("EnmRegVal: adding system value to return array", NULL, snmw.c_str(), true);
					kIt->evals->push_back(snmw);
					size  = SIZEOF(name);
					*name = L'\0';
					i++;
				}
				else
					break;
			}

			ByPassRegEnd();
		}

//		snames.sort  (str::wstringLess); // order and remove the dups
//		snames.unique(str::wstringEqual);
		std::sort  (kIt->evals->begin(), kIt->evals->end(), str::wstringLess); // order and remove the dups
		std::unique(kIt->evals->begin(), kIt->evals->end(), str::wstringEqual);

		#ifdef _LOGREG
//		_snprintf(msg, SIZEOF(msg), "EnmRegVal: found %lu key value names in the storage", snames.size());
		_snprintf(msg, SIZEOF(msg), "EnmRegVal: found %lu key value names in the storage", kIt->evals->size());
		LogToIni(msg, true);
		#endif

//		*kIt->evals = snames;
	}

	if( index >= kIt->evals->size() )
	{
		ret = ERROR_NO_MORE_ITEMS;
		LOGREG("EnmRegVal: done with storage - returning no more items", NULL, (LPCSTR)NULL, true);
//		kIt->evals->clear();
		delete kIt->evals;
		kIt->evals = NULL;
		return true;
	}

	DWORD     sd = szdata ? *szdata : 0; // need to do this here to counteract regedit bug
//	DWORD     i  = 0;
//	wstringIt sIt;
//	wstringSIt sIt;
//	wstringAIt sIt;

//	for( wstringIt it = kIt->evals->begin(); it != kIt->evals->end(); ++it, i++ )
//	for( wstringSIt it = kIt->evals->begin(); it != kIt->evals->end(); ++it, i++ )
//	for( wstringAIt it = kIt->evals->begin(); it != kIt->evals->end(); ++it, i++ )
//	{
//		if( i == index )
//		{
//			sIt = it;
//			break;
//		}
//	}

//	astring snm = WCharToChar(*sIt);
	astring snm = WCharToChar(kIt->evals->at(index));
//	astring snm = WCharToChar(kIt->evals->at(index), snm);
	LPCSTR  str = snm.c_str();

	if( snm == REG_DEFAULTSZA )
	{
		if( name && sznm ) *name = '\0';
		if( sznm )         *sznm =   0;
		str      = (LPCSTR)REG_DEFAULT;
	}
	else
	{
		size_t slen = snm.size() - 2;      // account for quotes
		snm         = snm.substr(1, slen); // get rid of them
		str         = snm.c_str();         // in case the buffer changed

		if( sznm )
		{
			if( *sznm < slen+1 ) ret = ERROR_MORE_DATA;
			str::tcsmaxcpy(name, str, (DWORD)slen, *sznm);
			*sznm = (DWORD)min(slen, *sznm);
		}
	}

	if( szdata || type )
	{
		LONG ret;
//		bool gotIt =  GetRegVal(hKey, NULL, str, type, data, &sd, ret);
		bool gotIt =  GetRegVal2(kIt->pathA, str, type, data, &sd, ret);
		if( !gotIt && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret    =  RegQueryValueExA(kIt->hKey, str, NULL, type, data, &sd);
			ByPassRegEnd();
		}
		if( szdata ) *szdata = sd;
	}

	#ifdef _LOGREG
	{
	CHAR     typ[16], siz[16];
	_snprintf(msg, SIZEOF(msg), "EnmRegVal: found value #%d, name=%s, type=%s, size=%s", index,
			 snm.size() ?  snm.c_str()            : "<null>",
			 type       ? _itoa(*type,   typ, 10) : "<n/a>",
			 szdata     ? _itoa(*szdata, siz, 10) : "<n/a>");
	LogToIni(msg, true);
	}
	#endif

	return true;
}

// ----------------------------------------------------------------------------
//bool EnmRegVal(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, DWORD* type, BYTE* data, DWORD* szdata, LONG& ret)
bool EnmRegVal(regKey* kIt, HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, DWORD* type, BYTE* data, DWORD* szdata, LONG& ret)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	WCHAR    msg[MAXPATH*2];
	_snwprintf(msg, SIZEOF(msg), L"EnmRegVal: index=%lu, name=%s, sznm=%lu, type=%s, data=%s, szdata=%lu",
			 index, name ? L"<passed>" : L"<null>", sznm ? *sznm : 0, type ? L"<passed>" : L"<null>", data ? L"<passed>" : L"<null>", szdata ? *szdata : 0);
	LogToIni(msg, true);
	LogToIni(kIt->pathW.c_str(), true);
	#endif

	// if the key isn't in the .reg, the mode in use is irrelevant when val browsing
//	if( !IsPortable(kIt->pathW) && !gPipeData.regMerge ) return false;
	if( !IsPortable(kIt->pathW) ) return false;

//	gValsGet++;

//	if( index == 0 )
	if( kIt->evals == NULL )
	{
//		wstrings snames;
//		wstringsS snames;
//		wstringsA snames;
//		wstring  skey  =  GetKeyW(kIt, eIt, hKey);

		if( kIt->evals == NULL )
		{
//			kIt->evals =  new wstrings;
//			kIt->evals =  new wstringsS;
			kIt->evals =  new wstringsA;
		}
		else
			kIt->evals->clear();

#ifdef INMEMREG
#ifdef CONFIGREG
		if( gPipeData.memReg )
#endif
		{
			LockMemReg();
//			snames = MemRegGetKeyVals(skey, REG_CLASSNMSZW);
//			MemRegGetKeyVals(skey, REG_CLASSNMSZW, snames);
			MemRegGetKeyVals(kIt->pathW, *kIt->evals);
//			snames.remove(REG_CLASSNMSZW);
//			snames.erase(REG_CLASSNMSZW);
			UnlockMemReg();

//			if( snames.size() == 1 && snames[0] == L"@" )
//			{
//				LONG    ret;
//				DWORD   type;
//				WCHAR   data[16] = L"";
//				DWORD   size     = SIZEOF(data);
//				MemRegGetVal(skey, snames[0], (BYTE*)data, &size, &type, ret);
//				if( ret != ERROR_SUCCESS || *data || !size )
//					snames.remove(L"@");
//			}
		}
#ifdef CONFIGREG
		else
#endif
#endif
#ifdef CONFIGREG
		{
			DWORD szbuff = 0;
//			GetSZ(skey, NULL, NULL, &szbuff); // get the buffer size required for all value names
			GetSZ(kIt->pathW, NULL, NULL, &szbuff); // get the buffer size required for all value names

			#ifdef _LOGREG
			_snwprintf(msg, SIZEOF(msg), L"EnmRegVal: creating storage of %lu bytes for key's value names", szbuff);
			LogToIni(msg, true);
			#endif

			if( szbuff < 2 )
			{
				LOGREG("EnmRegVal: no value names for that key in ini - returning false", NULL, (LPCSTR)NULL, true);
				return false;
			}

			WCHAR* buffer = new WCHAR[szbuff];
//			GetSZ(skey, NULL, (BYTE*)buffer, &szbuff); // get the list of value names
			GetSZ(kIt->pathW, NULL, (BYTE*)buffer, &szbuff); // get the list of value names

			while( *buffer )
			{
				if( _wcsicmp(buffer, REG_CLASSNMSZW) == 0 )
				{
					buffer += wcslen(buffer) + 1; // skip the key class value
					if( !(*buffer) ) break;
				}

				if( _wcsicmp(buffer, REG_DEFAULTSZW) == 0 )
				{
					WCHAR   str[16];
					DWORD   size = SIZEOF(str);
					LPCWSTR mpty = L"hex(1):00,00";
//					GetSZ(skey, (LPCWSTR)REG_DEFAULT, (BYTE*)str, &size);
					GetSZ(kIt->pathW, (LPCWSTR)REG_DEFAULT, (BYTE*)str, &size);

					if(	wcsncmp(str, mpty, wcslen(mpty)) == 0 )
					{
						buffer += wcslen(buffer) + 1; // skip empty default key values;
						if( !(*buffer) ) break;
					}
				}

//				snames.push_back(buffer);
//				snames.insert(buffer);
				kIt->evals->push_back(buffer);
				buffer += wcslen(buffer) + 1;
			}

			delete [] buffer;
		}
#endif
		// add in any system registry subvals

//		if( gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		if( gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY && !IgnoreRegKey(kIt->pathA) )
		{
//			WCHAR   name[MAXPATH*2] = L"";
			WCHAR   name[MAXPATH*2];
			DWORD   size = SIZEOF(name), i = 0;
			wstring quot = L"\"", snmw;
			ByPassRegBeg();

			while( true )
			{
				LONG ret  = RegEnumValueW(kIt->hKey, i, name, &size, NULL, NULL, NULL, NULL);

				if( ret  == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
				{
//					snmw  = size ? quot + name + quot : name;
					snmw  = size && *name ? quot + name + quot : REG_DEFAULTSZW;
//					snames.push_back(snmw);
//					snames.insert(snmw);
					LOGREG("EnmRegVal: adding system value to return array", NULL, snmw.c_str(), true);
					kIt->evals->push_back(snmw);
					size  = SIZEOF(name);
					*name = L'\0';
					i++;
				}
				else
					break;
			}

			ByPassRegEnd();
		}

//		snames.sort  (str::wstringLess); // order and remove the dups
//		snames.unique(str::wstringEqual);
		std::sort  (kIt->evals->begin(), kIt->evals->end(), str::wstringLess); // order and remove the dups
		std::unique(kIt->evals->begin(), kIt->evals->end(), str::wstringEqual);

		#ifdef _LOGREG
//		_snwprintf(msg, SIZEOF(msg), L"EnmRegVal: found %lu key value names in the storage", snames.size());
		_snwprintf(msg, SIZEOF(msg), L"EnmRegVal: found %lu key value names in the storage", kIt->evals->size());
		LogToIni(msg, true);
		#endif

//		*kIt->evals = snames;
	}

	if( index >= kIt->evals->size() )
	{
		ret = ERROR_NO_MORE_ITEMS;
		LOGREG("EnmRegVal: done with storage - returning no more items", NULL, (LPCSTR)NULL, true);
//		kIt->evals->clear();
		delete kIt->evals;
		kIt->evals = NULL;
		return true;
	}

	DWORD     sd = szdata ? *szdata : 0; // need to do this here to counteract regedit bug
	DWORD     i  = 0;
//	wstringIt sIt;
//	wstringSIt sIt;
//	wstringAIt sIt;

//	for( wstringIt it = kIt->evals->begin(); it != kIt->evals->end(); ++it, i++ )
//	for( wstringSIt it = kIt->evals->begin(); it != kIt->evals->end(); ++it, i++ )
//	for( wstringAIt it = kIt->evals->begin(); it != kIt->evals->end(); ++it, i++ )
//	{
//		if( i == index )
//		{
//			sIt = it;
//			break;
//		}
//	}

//	wstring snm = *sIt;
	wstring snm = kIt->evals->at(index);
	LPCWSTR str = snm.c_str();

	if( snm == REG_DEFAULTSZW )
	{
		if( name && sznm ) *name = L'\0';
		if( sznm )         *sznm =    0;
		str      = (LPCWSTR)REG_DEFAULT;
	}
	else
	{
		size_t slen = snm.size() - 2;      // account for quotes
		snm         = snm.substr(1, slen); // get rid of them
		str         = snm.c_str();         // in case the buffer changed

		if( sznm )
		{
			if( *sznm < slen+1 ) ret = ERROR_MORE_DATA;
			str::tcsmaxcpy(name, str, (DWORD)slen, *sznm);
			*sznm = (DWORD)min(slen, *sznm);
		}
	}

	if( szdata || type )
	{
		LONG ret;
//		bool gotIt =  GetRegVal(hKey, NULL, str, type, data, &sd, ret);
		bool gotIt =  GetRegVal2(kIt->pathW, str, type, data, &sd, ret);
		if( !gotIt && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret    =  RegQueryValueExW(kIt->hKey, str, NULL, type, data, &sd);
			ByPassRegEnd();
		}
		if( szdata ) *szdata = sd;
	}

	#ifdef _LOGREG
	{
	WCHAR    typ[16], siz[16];
	_snwprintf(msg, SIZEOF(msg), L"EnmRegVal: found value #%d, name=%s, type=%s, size=%s", index,
			 snm.size() ? snm.c_str()             : L"<null>",
			 type       ? _itow(*type,   typ, 10) : L"<n/a>",
			 szdata     ? _itow(*szdata, siz, 10) : L"<n/a>");
	LogToIni(msg, true);
	}
	#endif

	return true;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
//bool EnmRegVal(regKeyIt& kIt, HKEY hKey, DWORD index, LPVOID name, DWORD* sznm, DWORD* type, BYTE* data, DWORD* szdata, LONG& ret, bool ansi)
bool EnmRegVal(regKey* kIt, HKEY hKey, DWORD index, LPVOID name, DWORD* sznm, DWORD* type, BYTE* data, DWORD* szdata, LONG& ret, bool ansi)
{
//	return ansi ?
//		EnmRegVal(kIt, hKey, index, (LPSTR) name, sznm, type, data, szdata, ret) :
//		EnmRegVal(kIt, hKey, index, (LPWSTR)name, sznm, type, data, szdata, ret);
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	{
	LPCSTR   psd = "<passed>";
	LPCSTR   nul = "<null>";
	CHAR     msg[MAXPATH*2];
	_snprintf(msg, SIZEOF(msg), "EnmRegVal: index=%lu, name=%s, sznm=%lu, type=%s, data=%s, szdata=%lu",
			 index, name ? psd : nul, sznm ? *sznm : 0, type ? psd : nul, data ? psd : nul, szdata ? *szdata : 0);
	LogToIni(msg, true);
	}
	#endif

	// if the key isn't in the .reg, the mode in use is irrelevant when val browsing
//	if( !IsPortable(kIt->pathW) && !gPipeData.regMerge ) return false;
	if( !IsPortable(kIt->pathW) ) return false;

//	if( index == 0 )
	if( kIt->evals == NULL )
	{
		wstrings snames;
//		wstring  skey  =  GetKeyW(kIt, hKey);

		if( kIt->evals == NULL )
			kIt->evals =  new wstrings;
		else
			kIt->evals->clear();

#ifdef INMEMREG
#ifdef CONFIGREG
		if( gPipeData.memReg )
#endif
		{
			LockMemReg();
			snames = MemRegGetKeyVals(skey, REG_CLASSNMSZW);
			snames.remove(REG_CLASSNMSZW);
			UnlockMemReg();

//			if( snames.size() == 1 && snames[0] == L"@" )
//			{
//				LONG    ret;
//				DWORD   type;
//				WCHAR   data[16] = L"";
//				DWORD   size     = SIZEOF(data);
//				MemRegGetVal(skey, snames[0], (BYTE*)data, &size, &type, ret);
//				if( ret != ERROR_SUCCESS || *data || !size )
//					snames.remove(L"@");
//			}
		}
#ifdef CONFIGREG
		else
#endif
#endif
#ifdef CONFIGREG
		{
			DWORD szbuff = 0;
			GetSZ(skey, NULL, NULL, &szbuff); // get the buffer size required for all value names

			#ifdef _LOGREG
			{
			WCHAR    msg[MAXPATH*2];
			_snwprintf(msg, SIZEOF(msg), L"EnmRegVal: creating storage of %lu bytes for key's value names", szbuff);
			LogToIni(msg, true);
			}
			#endif

			if( szbuff < 2 )
			{
				LOGREG("EnmRegVal: no value names for that key in ini - returning false", NULL, (LPCSTR)NULL, true);
				return false;
			}

			WCHAR* buffer = new WCHAR[szbuff];
			GetSZ(skey, NULL, (BYTE*)buffer, &szbuff); // get the list of value names

			while( *buffer )
			{
				if( _wcsicmp(buffer, REG_CLASSNMSZW) == 0 )
				{
					buffer += wcslen(buffer) + 1; // skip the key class value
					if( !(*buffer) ) break;
				}

				if( _wcsicmp(buffer, REG_DEFAULTSZW) == 0 )
				{
					WCHAR   str[16];
					DWORD   size = SIZEOF(str);
					LPCWSTR mpty = L"hex(1):00,00";
					GetSZ(skey, (LPCWSTR)REG_DEFAULT, (BYTE*)str, &size);

					if(	wcsncmp(str, mpty, wcslen(mpty)) == 0 )
					{
						buffer += wcslen(buffer) + 1; // skip empty default key values;
						if( !(*buffer) ) break;
					}
				}

				snames.push_back(buffer);
				buffer += wcslen(buffer) + 1;
			}

			delete [] buffer;
		}
#endif
		// add in any system registry subvals

		if( gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		{
			LONG    ret;
			CHAR    anam[MAXPATH*2];
			WCHAR   wnam[MAXPATH*2];
			DWORD   osiz = SIZEOF(anam), size = osiz, i = 0;
			wstring quot = L"\"", snmw;

			ByPassRegBeg();
			while( true )
			{
				if( ansi ) ret = RegEnumValueA(kIt->hKey, i, anam, &size, NULL, NULL, NULL, NULL);
				else       ret = RegEnumValueW(kIt->hKey, i, wnam, &size, NULL, NULL, NULL, NULL);

				if( ret == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
				{
					if( ansi ) wcscpy(wnam, CharToWChar(anam).c_str());
					snmw = size ? quot + wnam + quot : wnam;
					snames.push_back(snmw);
					size = osiz;
					i++;
				}
				else
					break;
			}
			ByPassRegEnd();
		}

		snames.sort  (str::wstringLess); // order and remove the dups
		snames.unique(str::wstringEqual);

		#ifdef _LOGREG
		{
		CHAR     msg[MAXPATH*2];
		_snprintf(msg, SIZEOF(msg), "EnmRegVal: found %lu key value names in the storage", snames.size());
		LogToIni(msg, true);
		}
		#endif

		*kIt->evals = snames;
	}

	if( index >= kIt->evals->size() ) // didn't find "index"th value
	{
		ret = ERROR_NO_MORE_ITEMS;
		LOGREG("EnmRegVal: done with storage - returning no more items", NULL, (LPCSTR)NULL, true);
//		kIt->evals->clear();
		delete kIt->evals;
		kIt->evals = NULL;
		return true;
	}

	DWORD      sd  = szdata ? *szdata : 0; // need to do this here to counteract regedit bug
	DWORD      i   = 0;
	cwstringIt bIt = kIt->evals->begin(), eIt = kIt->evals->end(), sIt;

	for( sIt = bIt; sIt != eIt; ++sIt, i++ )
	{
		if( i == index ) break;
	}

	LPSTR   nameA = (LPSTR) name;
	LPWSTR  nameW = (LPWSTR)name;
//	astring snmA  = WCharToChar(*sIt);
	astring snmA  = WCharToChar(*sIt, snmA);
	wstring snmW  = *sIt;
	LPCSTR  strA  = snmA.c_str();
	LPCWSTR strW  = snmW.c_str();

	if( snmW == REG_DEFAULTSZW )
	{
		if( sznm )
		{
			if( nameA &&  ansi ) *nameA =  '\0';
			if( nameW && !ansi ) *nameW = L'\0';
			*sznm = 0;
		}
		if( ansi )
			strA = (LPCSTR) REG_DEFAULT;
		else
			strW = (LPCWSTR)REG_DEFAULT;
	}
	else
	{
		size_t slen = snmW.size() - 2;      // account for quotes
		snmW        = snmW.substr(1, slen); // get rid of them
		strW        = snmW.c_str();         // in case the buffer changed

		if( sznm )
		{
			if( *sznm < slen+1 )
				ret   = ERROR_MORE_DATA;
			if( ansi )
				tcsmaxcpy(nameA, strA, slen, *sznm);
			else
				tcsmaxcpy(nameW, strW, slen, *sznm);
			*sznm = min(slen, *sznm);
		}
	}

	if( szdata || type )
	{
		LONG ret;
		bool gotIt = GetRegVal(hKey, NULL, sIt->c_str(), type, data, &sd, ret, ansi);

		if( gotIt == false && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		{
			ByPassRegBeg();
			if( ansi )
				ret = RegQueryValueExA(kIt->hKey, strA, NULL, type, data, &sd);
			else
				ret = RegQueryValueExW(kIt->hKey, strW, NULL, type, data, &sd);
			ByPassRegEnd();
		}

		if( szdata ) *szdata = sd;
	}

	#ifdef _LOGREG
	{
	WCHAR    msg[MAXPATH*2], typ[16], siz[16];
	_snwprintf(msg, SIZEOF(msg), L"EnmRegVal: found value #%d, name=%s, type=%s, size=%s", index,
			 snmW.size() ? snmW.c_str()            : L"<null>",
			 type        ? _itow(*type,   typ, 10) : L"<n/a>",
			 szdata      ? _itow(*szdata, siz, 10) : L"<n/a>");
	LogToIni(msg, true);
	}
	#endif

	return true;
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//bool QryRegKey(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey, LPSTR clss, DWORD* szcl, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen)
bool QryRegKey(regKey* kIt, HKEY hKey, LPSTR clss, DWORD* szcl, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	CHAR     msg[MAXPATH*2];
	LPCSTR   pas = "<passed>";
	LPCSTR   nul = "<null>";
//	astring skey = GetKeyA(kIt, eIt, hKey);
	astring skey = GetKeyA(kIt, hKey);
	_snprintf(msg, SIZEOF(msg), "QryRegKey: clss=%s, szclass=%lu, subkeys=%s, maxsubkeylen=%s, maxclasslen=%s, values=%s, maxvalnamelen=%s, maxvaluelen=%s",
			 clss ? pas : nul, szcl        ? *szcl : 0,   subKeys ? pas : nul,
			 maxSubKeyLen      ? pas : nul, maxClassLen ? pas   : nul, values  ? pas : nul,
			 maxValNameLen     ? pas : nul, maxValueLen ? pas   : nul);
	LogToIni(msg, true);
	#endif

	// can't do this here - there might be subkeys of kIt/hKey that are in the .reg
//	if( !IsPortable(kIt->pathA) ) return false;

	if( clss )          *clss          = '\0';
	if( subKeys )       *subKeys       = 0;
	if( maxSubKeyLen )  *maxSubKeyLen  = 0;
	if( maxClassLen )   *maxClassLen   = 0;
	if( values )        *values        = 0;
	if( maxValNameLen ) *maxValNameLen = 0;
	if( maxValueLen )   *maxValueLen   = 0;

	bool gotIt = false;

	if( clss || szcl )
	{
		LONG  ret;
		DWORD type;
//		gotIt = GetRegVal(hKey, "", (LPCSTR)REG_CLASSNM, &type, (BYTE*)clss, szcl, ret);
		gotIt = GetRegVal2(kIt->pathA, (LPCSTR)REG_CLASSNM, &type, (BYTE*)clss, szcl, ret);

		if( !gotIt && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		{
			HKEY hSys = NULL;
			ByPassRegBeg();
			RegOpenKeyA(kIt->hKey, "", &hSys);
			gotIt     = hSys && RegQueryInfoKeyA(hSys, clss, szcl, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS;
			RegCloseKey(hSys);
			ByPassRegEnd();
		}
	}

	if( !gotIt && clss ) *clss = '\0';
	if( !gotIt && szcl ) *szcl =   0;

	if( subKeys || maxSubKeyLen || maxClassLen )
	{
		CHAR  nam[MAXPATH*2], cls[MAXPATH*2];
		DWORD szn = SIZEOF(nam);
		DWORD szc = SIZEOF(cls);
		DWORD idx = 0;

		while( true )
		{
//			LONG ret = RegEnumKeyExA(kIt->handle, idx, nam, &szn, NULL, cls, &szc, NULL);
			LONG ret = RegEnumKeyExA(hKey, idx, nam, &szn, NULL, cls, &szc, NULL);

			if( ret == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
			{
				if( maxSubKeyLen && szn > *maxSubKeyLen ) *maxSubKeyLen = szn;
				if( maxClassLen  && szc > *maxClassLen )  *maxClassLen  = szc;
				if( subKeys ) (*subKeys)++;
				szn = SIZEOF(nam);
				szc = SIZEOF(cls);
				idx++;
			}
			else
				break;
		}

		#ifdef _LOGREG
		if( subKeys )
		{
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found %lu subKeys in the storage", *subKeys);
			LogToIni(msg, true);
		}
		if( maxSubKeyLen )
		{
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found max subKey name of %lu chars in the storage", *maxSubKeyLen);
			LogToIni(msg, true);
		}
		#endif

		if( subKeys   && *subKeys  == 0     &&
			gPipeData.regMerge     == false &&
			IsPortable(kIt->pathA) == false &&
			kIt->hKey && kIt->hKey != INVALID_HKEY )
			return false;
	}

	if( values || maxValNameLen || maxValueLen )
	{
		CHAR  nam[MAXPATH*2];
		DWORD szn = SIZEOF(nam);
		DWORD szd = 0;
		DWORD idx = 0;

		while( true )
		{
//			LONG ret = RegEnumValueA(kIt->handle, idx, nam, &szn, NULL, NULL, NULL, &szd);
			LONG ret = RegEnumValueA(hKey, idx, nam, &szn, NULL, NULL, NULL, &szd);

			if( ret == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
			{
				if( maxValNameLen && szn > *maxValNameLen ) *maxValNameLen = szn;
				if( maxValueLen   && szd > *maxValueLen )   *maxValueLen   = szd;
				if( values ) (*values)++;
				szn = SIZEOF(nam);
				szd = 0;
				idx++;
			}
			else
				break;
		}

		#ifdef _LOGREG
		if( values )
		{
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found %lu values in the storage", *values);
			LogToIni(msg, true);
		}
		if( maxValNameLen )
		{
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found max value name of %lu chars in the storage", *maxValNameLen);
			LogToIni(msg, true);
		}
		if( maxValueLen )
		{
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found max value length of %lu chars in the storage", *maxValueLen);
			LogToIni(msg, true);
		}
		#endif
	}

	return true;
}

// ----------------------------------------------------------------------------
//bool QryRegKey(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey, LPWSTR clss, DWORD* szcl, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen)
bool QryRegKey(regKey* kIt, HKEY hKey, LPWSTR clss, DWORD* szcl, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen)
{
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	WCHAR    msg[MAXPATH*2];
	LPCWSTR  pas = L"<passed>";
	LPCWSTR  nul = L"<null>";
//	wstring skey = GetKeyW(kIt, eIt, hKey);
	wstring skey = GetKeyW(kIt, hKey);
	_snwprintf(msg, SIZEOF(msg), L"QryRegKey: clss=%s, szclass=%lu, subkeys=%s, maxsubkeylen=%s, maxclasslen=%s, values=%s, maxvalnamelen=%s, maxvaluelen=%s",
			 clss ? pas : nul, szcl        ? *szcl : 0,   subKeys ? pas : nul,
			 maxSubKeyLen      ? pas : nul, maxClassLen ? pas   : nul, values  ? pas : nul,
			 maxValNameLen     ? pas : nul, maxValueLen ? pas   : nul);
	LogToIni(msg, true);
	#endif

	// can't do this here - there might be subkeys of kIt/hKey that are in the .reg
//	if( !IsPortable(kIt->pathW) ) return false;

	if( clss )          *clss          = L'\0';
	if( subKeys )       *subKeys       = 0;
	if( maxSubKeyLen )  *maxSubKeyLen  = 0;
	if( maxClassLen )   *maxClassLen   = 0;
	if( values )        *values        = 0;
	if( maxValNameLen ) *maxValNameLen = 0;
	if( maxValueLen )   *maxValueLen   = 0;

	bool gotIt = false;

	if( clss || szcl )
	{
		LONG  ret;
		DWORD type;
//		gotIt = GetRegVal(hKey, L"", (LPCWSTR)REG_CLASSNM, &type, (BYTE*)clss, szcl, ret);
		gotIt = GetRegVal2(kIt->pathW, (LPCWSTR)REG_CLASSNM, &type, (BYTE*)clss, szcl, ret);

		if( !gotIt && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		{
			HKEY hSys = NULL;
			ByPassRegBeg();
			RegOpenKeyW(kIt->hKey, L"", &hSys);
			gotIt     = hSys && RegQueryInfoKeyW(hSys, clss, szcl, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS;
			RegCloseKey(hSys);
			ByPassRegEnd();
		}
	}

	if( !gotIt && clss ) *clss = L'\0';
	if( !gotIt && szcl ) *szcl =    0;

	if( subKeys || maxSubKeyLen || maxClassLen )
	{
		WCHAR nam[MAXPATH*2], cls[MAXPATH*2];
		DWORD szn = SIZEOF(nam);
		DWORD szc = SIZEOF(cls);
		DWORD idx = 0;

		while( true )
		{
//			LONG ret = RegEnumKeyExW(kIt->handle, idx, nam, &szn, NULL, cls, &szc, NULL);
			LONG ret = RegEnumKeyExW(hKey, idx, nam, &szn, NULL, cls, &szc, NULL);

			if( ret == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
			{
				if( maxSubKeyLen && szn > *maxSubKeyLen ) *maxSubKeyLen = szn;
				if( maxClassLen  && szc > *maxClassLen )  *maxClassLen  = szc;
				if( subKeys ) (*subKeys)++;
				szn = SIZEOF(nam);
				szc = SIZEOF(cls);
				idx++;
			}
			else
				break;
		}

		#ifdef _LOGREG
		if( subKeys )
		{
			_snwprintf(msg, SIZEOF(msg), L"QryRegKey: found %lu subKeys in the storage", *subKeys);
			LogToIni(msg, true);
		}
		if( maxSubKeyLen )
		{
			_snwprintf(msg, SIZEOF(msg), L"QryRegKey: found max subKey name of %lu chars in the storage", *maxSubKeyLen);
			LogToIni(msg, true);
		}
		#endif

		if( subKeys   && *subKeys  == 0     &&
			gPipeData.regMerge     == false &&
			IsPortable(kIt->pathW) == false &&
			kIt->hKey && kIt->hKey != INVALID_HKEY )
			return false;
	}

	if( values || maxValNameLen || maxValueLen )
	{
		WCHAR nam[MAXPATH*2];
		DWORD szn = SIZEOF(nam);
		DWORD szd = 0;
		DWORD idx = 0;

		while( true )
		{
//			LONG ret = RegEnumValueW(kIt->handle, idx, nam, &szn, NULL, NULL, NULL, &szd);
			LONG ret = RegEnumValueW(hKey, idx, nam, &szn, NULL, NULL, NULL, &szd);

			if( ret == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
			{
				if( maxValNameLen && szn > *maxValNameLen ) *maxValNameLen = szn;
				if( maxValueLen   && szd > *maxValueLen )   *maxValueLen   = szd;
				if( values ) (*values)++;
				szn = SIZEOF(nam);
				szd = 0;
				idx++;
			}
			else
				break;
		}

		#ifdef _LOGREG
		if( values )
		{
			_snwprintf(msg, SIZEOF(msg), L"QryRegKey: found %lu values in the storage", *values);
			LogToIni(msg, true);
		}
		if( maxValNameLen )
		{
			_snwprintf(msg, SIZEOF(msg), L"QryRegKey: found max value name of %lu chars in the storage", *maxValNameLen);
			LogToIni(msg, true);
		}
		if( maxValueLen )
		{
			_snwprintf(msg, SIZEOF(msg), L"QryRegKey: found max value length of %lu chars in the storage", *maxValueLen);
			LogToIni(msg, true);
		}
		#endif
	}

	return true;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
bool QryRegKey(regKeyIt& kIt, regKeyIt& eIt, HKEY hKey, LPVOID clss, DWORD* szcl, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, bool ansi)
{
//	return ansi ?
//		QryRegKey(kIt, eIt, hKey, (LPSTR) clss, szcl, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen) :
//		QryRegKey(kIt, eIt, hKey, (LPWSTR)clss, szcl, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen);
#ifdef REGDBASE
	MemRegSyncUp();
#endif
	#ifdef _LOGREG
	{
	CHAR     msg[MAXPATH*2];
	LPCSTR   pas = "<passed>";
	LPCSTR   nul = "<null>";
	_snprintf(msg,  SIZEOF(msg), "QryRegKey: clss=%s, szclass=%lu, subkeys=%s, maxsubkeylen=%s, maxclasslen=%s, values=%s, maxvalnamelen=%s, maxvaluelen=%s",
			 clss          ? pas : nul, szcl        ? *szcl : 0,   subKeys ? pas : nul,
			 maxSubKeyLen  ? pas : nul, maxClassLen ? pas   : nul, values  ? pas : nul,
			 maxValNameLen ? pas : nul, maxValueLen ? pas   : nul);
	LogToIni(msg, true);
	}
	#endif

	// can't do this here - there might be subkeys of kIt/hKey that are in the .reg
//	if( !IsPortable(kIt->pathW) ) return false;

	LPSTR  clssA = (LPSTR) clss;
	LPWSTR clssW = (LPWSTR)clss;

	if( clss &&  ansi ) *clssA         =  '\0';
	if( clss && !ansi ) *clssW         = L'\0';
	if( subKeys )       *subKeys       = 0;
	if( maxSubKeyLen )  *maxSubKeyLen  = 0;
	if( maxClassLen )   *maxClassLen   = 0;
	if( values )        *values        = 0;
	if( maxValNameLen ) *maxValNameLen = 0;
	if( maxValueLen )   *maxValueLen   = 0;

	bool gotIt = false;

	if( clss || szcl )
	{
		LONG  ret;
		DWORD type;
		gotIt = GetRegVal(hKey, NULL, (LPCVOID)REG_CLASSNM, &type, (BYTE*)clss, szcl, ret, ansi);

		if( !gotIt && gPipeData.regMerge && kIt->hKey && kIt->hKey != INVALID_HKEY )
		{
			HKEY hSys = NULL;
			ByPassRegBeg();
			RegOpenKeyA(kIt->hKey, NULL, &hSys);
			if( ansi )
				gotIt = hSys && RegQueryInfoKeyA(hSys, clssA, szcl, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS;
			else
				gotIt = hSys && RegQueryInfoKeyW(hSys, clssW, szcl, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL) == ERROR_SUCCESS;
			RegCloseKey(hSys);
			ByPassRegEnd();
		}
	}

	if( !gotIt && clss &&  ansi ) *clssA =  '\0';
	if( !gotIt && clss && !ansi ) *clssW = L'\0';
	if( !gotIt && szcl )          *szcl  =    0;

	if( subKeys || maxSubKeyLen || maxClassLen )
	{
		CHAR  nam[MAXPATH*2], cls[MAXPATH*2];
		DWORD idx = 0, szn = SIZEOF(nam), szc = SIZEOF(cls);

		while( true )
		{
//			LONG ret = RegEnumKeyExA(kIt->handle, idx, nam, &szn, NULL, cls, &szc, NULL);
			LONG ret = RegEnumKeyExA(hKey, idx, nam, &szn, NULL, cls, &szc, NULL);

			if( ret == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
			{
				if( maxSubKeyLen && szn > *maxSubKeyLen ) *maxSubKeyLen = szn;
				if( maxClassLen  && szc > *maxClassLen )  *maxClassLen  = szc;
				if( subKeys ) (*subKeys)++;
				szn = SIZEOF(nam);
				szc = SIZEOF(cls);
				idx++;
			}
			else
				break;
		}

		#ifdef _LOGREG
		if( subKeys )
		{
			CHAR     msg[MAXPATH*2];
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found %lu subKeys in the storage", *subKeys);
			LogToIni(msg, true);
		}
		if( maxSubKeyLen )
		{
			CHAR     msg[MAXPATH*2];
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found max subKey name of %lu chars in the storage", *maxSubKeyLen);
			LogToIni(msg, true);
		}
		#endif

		if( subKeys && *subKeys == 0 && gPipeData.regMerge == false &&
			IsPortable(kIt->pathW) == false && kIt->hKey && kIt->hKey != INVALID_HKEY )
			return false;
	}

	if( values || maxValNameLen || maxValueLen )
	{
		CHAR  nam[MAXPATH*2];
		DWORD idx = 0, szn = SIZEOF(nam), szd = 0;

		while( true )
		{
//			LONG ret = RegEnumValueA(kIt->handle, idx, nam, &szn, NULL, NULL, NULL, &szd);
			LONG ret = RegEnumValueA(hKey, idx, nam, &szn, NULL, NULL, NULL, &szd);

			if( ret == ERROR_SUCCESS || ret == ERROR_MORE_DATA )
			{
				if( maxValNameLen && szn > *maxValNameLen ) *maxValNameLen = szn;
				if( maxValueLen   && szd > *maxValueLen )   *maxValueLen   = szd;
				if( values ) (*values)++;
				szn = SIZEOF(nam);
				szd = 0;
				idx++;
			}
			else
				break;
		}

		#ifdef _LOGREG
		if( values )
		{
			CHAR     msg[MAXPATH*2];
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found %lu values in the storage", *values);
			LogToIni(msg, true);
		}
		if( maxValNameLen )
		{
			CHAR     msg[MAXPATH*2];
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found max value name of %lu chars in the storage", *maxValNameLen);
			LogToIni(msg, true);
		}
		if( maxValueLen )
		{
			CHAR     msg[MAXPATH*2];
			_snprintf(msg, SIZEOF(msg), "QryRegKey: found max value length of %lu chars in the storage", *maxValueLen);
			LogToIni(msg, true);
		}
		#endif
	}

	return true;
}

#endif // _FUNCSAW

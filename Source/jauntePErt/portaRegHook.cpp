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

// Hook functions

#ifdef REGCLIENT
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE hShared    = NULL;
PVOID  pShared    = NULL;
LPCSTR sharedName = APPNAMEA "RegCSData";

// ----------------------------------------------------------------------------
bool RegClientInit()
{
	CHAR   name[MAXPATH];
	strcpy(name, sharedName);
	strcat(name, GetPrfA());

	hShared = ext::CreateFileMappingA((HANDLE)0xFFFFFFFF, NULL, PAGE_READWRITE, 0, 1024*1024, name);
	if( !hShared ) return false;
	pShared = ext::MapViewOfFile(hShared, FILE_MAP_ALL_ACCESS, 0, 0, 0);
	if( !pShared ) return false;
	return true;
}

// ----------------------------------------------------------------------------
LONG RegClientCall(HKEY hKey, LPCVOID subKey)
{
	return ERROR_FILE_NOT_FOUND;
}

#endif // REGCLIENT

#ifdef REGSERVER
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
/*fnline void RegHookBeg(LPCSTR name, void* hook, HKEY hKey, LPCSTR subKey)
{
	GetCaller();
	BEGSERIALIZE(name, hook);
	LOGREG(name, hKey, subKey, false);
	LogCaller();
}

// ----------------------------------------------------------------------------
fnline void RegHookBeg(LPCSTR name, void* hook, HKEY hKey, LPCWSTR subKey)
{
	GetCaller();
	BEGSERIALIZE(name, hook);
	LOGREG(name, hKey, subKey, false);
	LogCaller();
}*/

#define RegHookBeg(name, hook, hKey, subKey) \
	GetCaller(); \
	BEGSERIALIZE(name, hook); \
	LOGREG(name, hKey, subKey, false); \
	LogCaller()

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LONG __stdcall hookRegCloseKey(HKEY hKey)
{
	if( gCallSyst || gByPassReg )
		return apifRegCloseKey(hKey);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegCloseKey, hookRegCloseKey);
//	LOGREG(szRegCloseKey, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegCloseKey, hookRegCloseKey, hKey, (LPCSTR)NULL);

	HKEY  hSys = INVALID_HKEY;
	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegCloseKey);

	if( CALLSYSREG(hKey, "") )
	{
		hSys = GetSysKey(hKey);
	}
	else
	{
//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )   // close the key if it's an ini key
		if( GetRegKeyIt(hKey, &kIt) )   // close the key if it's an ini key
		{
			if( kIt->port )
			{
				CALLREDIRD();
				REGREDIROPN(hash, hKey, "", szRegCloseKey);
			}

			if( kIt->hPar )                 // make sure the ini key is open
			{
				hSys = kIt->hKey;           // save off the stored key to check

//				gRegKeys.Lock();
//				gRegKeys.erase(kIt);        // remove the key from the ini key list
//				for( regKeyIt it = gRegKeys.begin(); it != gRegKeys.end(); ++it )
//				{
//					if( &*it == kIt )
//					{
//						gRegKeys.erase(it);
//						break;
//					}
//				}
//				gRegKeys.Unlock();
				gRegKeys.Close(kIt);

				if( hSys == INVALID_HKEY )  // we're done if the key was only an ini key
					ret  =  ERROR_SUCCESS;
			}
		}
		else
		{
			LOGREG("===== Didn't find key in ini - passing on to system for processing", NULL, (LPCSTR)NULL, true);
			hSys = hKey;
		}

#ifdef REGNOTIFY
		gRegWatchs.Close(hKey, !hSys || hSys == INVALID_HKEY);
#endif
	}

	if( hSys != INVALID_HKEY )
	{
		ByPassRegBeg();
		ret   = apifRegCloseKey(hSys);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegCloseKey);
	return ret;
#endif
}

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegConnectRegistryA(LPSTR machine, HKEY hKey, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegConnectRegistryA(machine, hKey, key);

//	GetCaller();
//	BEGSERIALIZE(szRegConnectRegistryA, hookRegConnectRegistryA);
//	LOGREG(szRegConnectRegistryA, hKey, machine, false);
//	LogCaller();
	RegHookBeg(szRegConnectRegistryA, hookRegConnectRegistryA, hKey, machine);

	ByPassRegBeg();
	LONG ret = apifRegConnectRegistryA(machine, hKey, key);
	ByPassRegEnd();

//	CALLREDIRD();

	LOGRET(ret);
	ENDSERIALIZE(szRegConnectRegistryA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegConnectRegistryW(LPWSTR machine, HKEY hKey, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegConnectRegistryW(machine, hKey, key);

//	GetCaller();
//	BEGSERIALIZE(szRegConnectRegistryW, hookRegConnectRegistryW);
//	LOGREG(szRegConnectRegistryW, hKey, machine, false);
//	LogCaller();
	RegHookBeg(szRegConnectRegistryW, hookRegConnectRegistryW, hKey, machine);

	ByPassRegBeg();
	LONG ret = apifRegConnectRegistryW(machine, hKey, key);
	ByPassRegEnd();

//	CALLREDIRD();

	LOGRET(ret);
	ENDSERIALIZE(szRegConnectRegistryW);
	return ret;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegConnectRegistry)(LPVOID machine, HKEY hKey, HKEY* key);
// ----------------------------------------------------------------------------
LONG iRegConnectRegistry(LPVOID machine, HKEY hKey, HKEY* key, LPCSTR fname, LPVOID fhook, tRegConnectRegistry apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(machine, hKey, key);

	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, machine, false, ansi);
	LogCaller();

	LONG   ret = apif(machine, hKey, key);

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegConnectRegistryA(LPSTR machine, HKEY hKey, HKEY* key)
{
	return iRegConnectRegistry(machine, hKey, key,
		  szRegConnectRegistryA, hookRegConnectRegistryA, (tRegConnectRegistry)*apifRegConnectRegistryA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegConnectRegistryW(LPWSTR machine, HKEY hKey, HKEY* key)
{
	return iRegConnectRegistry(machine, hKey, key,
		  szRegConnectRegistryW, hookRegConnectRegistryW, (tRegConnectRegistry)*apifRegConnectRegistryW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyA(HKEY hKey, LPCSTR subKey, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegCreateKeyA(hKey, subKey, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegCreateKeyA, hookRegCreateKeyA);
//	LOGREG(szRegCreateKeyA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegCreateKeyA, hookRegCreateKeyA, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVNEW(0, hKey, subKey, szRegCreateKeyA);

//	if( CALLSYSREG(hKey, subKey) )
	astring kpath;
	if( CALLSYSRG2(hKey, subKey, kpath) )
	{
		ByPassRegBeg();
		ret = apifRegCreateKeyA(GetSysKey(hKey), subKey, key);
		ByPassRegEnd();
	}
	else
	{
		DWORD dispt;
		bool  inIni;

//		if( *key = OpnRegKey(hKey, subKey, NULL, 0, KEY_ALL_ACCESS, true, &dispt, &inIni) )
		if( *key = OpnRegKey2(kpath, hKey, subKey, NULL, 0, KEY_ALL_ACCESS, true, &dispt, &inIni) )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIRNEW(hash, hKey, subKey, szRegCreateKeyA);
			}

			LOGREG(dispt == REG_CREATED_NEW_KEY ? "Created" : "Opened", *key, (LPCSTR)NULL, true);
			if( dispt == REG_CREATED_NEW_KEY )
				REGNOTIFYCHGKEY(hKey);
			ret  = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegCreateKeyA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyW(HKEY hKey, LPCWSTR subKey, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegCreateKeyW(hKey, subKey, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegCreateKeyW, hookRegCreateKeyW);
//	LOGREG(szRegCreateKeyW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegCreateKeyW, hookRegCreateKeyW, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVNEW(0, hKey, subKey, szRegCreateKeyW);

//	if( CALLSYSREG(hKey, subKey) )
	wstring kpath;
	if( CALLSYSRG2(hKey, subKey, kpath) )
	{
		ByPassRegBeg();
		ret = apifRegCreateKeyW(GetSysKey(hKey), subKey, key);
		ByPassRegEnd();
	}
	else
	{
		DWORD dispt;
		bool  inIni;

//		if( *key = OpnRegKey(hKey, subKey, NULL, 0, KEY_ALL_ACCESS, true, &dispt, &inIni) )
		if( *key = OpnRegKey2(kpath, hKey, subKey, NULL, 0, KEY_ALL_ACCESS, true, &dispt, &inIni) )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIRNEW(hash, hKey, subKey, szRegCreateKeyW);
			}

			LOGREG(dispt == REG_CREATED_NEW_KEY ? "Created" : "Opened", *key, (LPCSTR)NULL, true);
			if( dispt == REG_CREATED_NEW_KEY )
				REGNOTIFYCHGKEY(hKey);
			ret  = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegCreateKeyW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegCreateKey)(HKEY hKey, LPCVOID subKey, HKEY* key);
// ----------------------------------------------------------------------------
LONG iRegCreateKey(HKEY hKey, LPCVOID subKey, HKEY* key, LPCSTR fname, LPVOID fhook, tRegCreateKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVNEWAW(0, hKey, subKey, fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), subKey, key);
	}
	else
	{
		DWORD  dispt;
		bool   inIni;
		*key = OpnRegKey(hKey, subKey, NULL, 0, KEY_ALL_ACCESS, true, &dispt, &inIni, ansi);

		if( *key )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIRNEWAW(hash, hKey, subKey, fname, ansi);
			}

			LOGREG(dispt == REG_CREATED_NEW_KEY ? "Created" : "Opened", *key, (LPCSTR)NULL, true);
			if( dispt == REG_CREATED_NEW_KEY )
				REGNOTIFYCHGKEY(hKey);
			ret =  ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyA(HKEY hKey, LPCSTR subKey, HKEY* key)
{
	return iRegCreateKey(hKey, subKey, key,
		  szRegCreateKeyA, hookRegCreateKeyA, (tRegCreateKey)*apifRegCreateKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyW(HKEY hKey, LPCWSTR subKey, HKEY* key)
{
	return iRegCreateKey(hKey, subKey, key,
		  szRegCreateKeyW, hookRegCreateKeyW, (tRegCreateKey)*apifRegCreateKeyW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyExA(HKEY hKey, LPCSTR subKey, DWORD resv, LPSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp)
{
	if( gCallSyst || gByPassReg )
		return apifRegCreateKeyExA(hKey, subKey, resv, clss, opts, rsam, sa, key, disp);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegCreateKeyExA, hookRegCreateKeyExA);
//	LOGREG(szRegCreateKeyExA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegCreateKeyExA, hookRegCreateKeyExA, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVNEW(0, hKey, subKey, szRegCreateKeyExA);

//	if( CALLSYSREG(hKey, subKey) )
	astring kpath;
	if( CALLSYSRG2(hKey, subKey, kpath) )
	{
		ByPassRegBeg();
		ret = apifRegCreateKeyExA(GetSysKey(hKey), subKey, resv, clss, opts, rsam, sa, key, disp);
		ByPassRegEnd();
	}
	else
	{
		DWORD dispt;
		bool  inIni;

//		if( *key = OpnRegKey(hKey, subKey, clss, opts, rsam, true, &dispt, &inIni) )
		if( *key = OpnRegKey2(kpath, hKey, subKey, clss, opts, rsam, true, &dispt, &inIni) )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIRNEW(hash, hKey, subKey, szRegCreateKeyExA);
			}

			LOGREG(dispt == REG_CREATED_NEW_KEY ? "Created" : "Opened", *key, (LPCSTR)NULL, true);
			if( disp ) *disp = dispt;
			ret  = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegCreateKeyExA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyExW(HKEY hKey, LPCWSTR subKey, DWORD resv, LPWSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp)
{
	if( gCallSyst || gByPassReg )
		return apifRegCreateKeyExW(hKey, subKey, resv, clss, opts, rsam, sa, key, disp);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegCreateKeyExW, hookRegCreateKeyExW);
//	LOGREG(szRegCreateKeyExW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegCreateKeyExW, hookRegCreateKeyExW, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVNEW(0, hKey, subKey, szRegCreateKeyExW);

//	if( CALLSYSREG(hKey, subKey) )
	wstring kpath;
	if( CALLSYSRG2(hKey, subKey, kpath) )
	{
		ByPassRegBeg();
		ret = apifRegCreateKeyExW(GetSysKey(hKey), subKey, resv, clss, opts, rsam, sa, key, disp);
		ByPassRegEnd();
	}
	else
	{
		DWORD dispt;
		bool  inIni;

//		if( *key = OpnRegKey(hKey, subKey, clss, opts, rsam, true, &dispt, &inIni) )
		if( *key = OpnRegKey2(kpath, hKey, subKey, clss, opts, rsam, true, &dispt, &inIni) )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIRNEW(hash, hKey, subKey, szRegCreateKeyExW);
			}

			LOGREG(dispt == REG_CREATED_NEW_KEY ? "Created" : "Opened", *key, (LPCSTR)NULL, true);
			if( disp ) *disp = dispt;
			ret  = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegCreateKeyExW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegCreateKeyEx)(HKEY hKey, LPCVOID subKey, DWORD resv, LPVOID clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp);
// ----------------------------------------------------------------------------
LONG iRegCreateKeyEx(HKEY hKey, LPCVOID subKey, DWORD resv, LPVOID clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp, LPCSTR fname, LPVOID fhook, tRegCreateKeyEx apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey, resv, clss, opts, rsam, sa, key, disp);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVNEWAW(0, hKey, subKey, fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), subKey, resv, clss, opts, rsam, sa, key, disp);
	}
	else
	{
		DWORD  dispt;
		bool   inIni;
		*key = OpnRegKey(hKey, subKey, clss, opts, rsam, true, &dispt, &inIni, ansi);

		if( *key )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIRNEWAW(hash, hKey, subKey, fname, ansi);
			}

			LOGREG(dispt == REG_CREATED_NEW_KEY ? "Created" : "Opened", *key, (LPCSTR)NULL, true);
			if( disp )  *disp = dispt;
			ret =  ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyExA(HKEY hKey, LPCSTR subKey, DWORD resv, LPSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp)
{
	return iRegCreateKeyEx(hKey, subKey, resv, clss, opts, rsam, sa, key, disp,
		  szRegCreateKeyExA, hookRegCreateKeyExA, (tRegCreateKeyEx)*apifRegCreateKeyExA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyExW(HKEY hKey, LPCWSTR subKey, DWORD resv, LPWSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp)
{
	return iRegCreateKeyEx(hKey, subKey, resv, clss, opts, rsam, sa, key, disp,
		  szRegCreateKeyExW, hookRegCreateKeyExW, (tRegCreateKeyEx)*apifRegCreateKeyExW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyA(HKEY hKey, LPCSTR subKey)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteKeyA(hKey, subKey);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegDeleteKeyA, hookRegDeleteKeyA);
//	LOGREG(szRegDeleteKeyA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteKeyA, hookRegDeleteKeyA, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVDEL(0, hKey, subKey, szRegDeleteKeyA);

	if( CALLSYSREG(hKey, subKey) )
	{
		ByPassRegBeg();
		ret = apifRegDeleteKeyA(GetSysKey(hKey), subKey);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIRDEL(hash, hKey, subKey, szRegDeleteKeyA);

		bool  okay = DelRegKey(hKey, subKey); // delete from the ini if it exists
		ret = okay ? ERROR_SUCCESS : ERROR_KEY_DELETED;
		if(   okay ) REGNOTIFYCHGKEY(hKey);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyW(HKEY hKey, LPCWSTR subKey)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteKeyW(hKey, subKey);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegDeleteKeyW, hookRegDeleteKeyW);
//	LOGREG(szRegDeleteKeyW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteKeyW, hookRegDeleteKeyW, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVDEL(0, hKey, subKey, szRegDeleteKeyW);

	if( CALLSYSREG(hKey, subKey) )
	{
		ByPassRegBeg();
		ret = apifRegDeleteKeyW(GetSysKey(hKey), subKey);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIRDEL(hash, hKey, subKey, szRegDeleteKeyW);

		bool  okay = DelRegKey(hKey, subKey); // delete from the ini if it exists
		ret = okay ? ERROR_SUCCESS : ERROR_KEY_DELETED;
		if(   okay ) REGNOTIFYCHGKEY(hKey);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegDeleteKey)(HKEY hKey, LPCVOID subKey);
// ----------------------------------------------------------------------------
LONG __stdcall iRegDeleteKey(HKEY hKey, LPCVOID subKey, LPCSTR fname, LPVOID fhook, tRegDeleteKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVDELAW(0, hKey, subKey, fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), subKey);
	}
	else
	{
		CALLREDIRD();
		REGREDIRDELAW(hash, hKey, subKey, fname, ansi);

		bool  okay = DelRegKey(hKey, subKey, ansi); // delete from the ini if it exists
		ret = okay ? ERROR_SUCCESS : ERROR_KEY_DELETED;
		if(   okay ) REGNOTIFYCHGKEY(hKey);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyA);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyA(HKEY hKey, LPCSTR subKey)
{
	return iRegDeleteKey(hKey, subKey,
		  szRegDeleteKeyA, hookRegDeleteKeyA, (tRegDeleteKey)*apifRegDeleteKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyW(HKEY hKey, LPCWSTR subKey)
{
	return iRegDeleteKey(hKey, subKey,
		  szRegDeleteKeyW, hookRegDeleteKeyW, (tRegDeleteKey)*apifRegDeleteKeyW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteValueA(HKEY hKey, LPCSTR value)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteValueA(hKey, value);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegDeleteValueA, hookRegDeleteValueA);
//	LOGREG(szRegDeleteValueA, hKey, value, false);
//	LogCaller();
	RegHookBeg(szRegDeleteValueA, hookRegDeleteValueA, hKey, value);

	LONG   ret  = ERROR_FILE_NOT_FOUND;
	LPCSTR val  = value && *value ? value : (LPCSTR)REG_DEFAULT;
	DWORD  hash = REGDISCVMVL(0, hKey, "", szRegDeleteValueA, 0, val, NULL, 0, true);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegDeleteValueA(GetSysKey(hKey), value);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIRMVL(hash, hKey, "", szRegDeleteValueA, val);

		if( DelRegVal(hKey, val) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteValueA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteValueW(HKEY hKey, LPCWSTR value)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteValueW(hKey, value);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegDeleteValueW, hookRegDeleteValueW);
//	LOGREG(szRegDeleteValueW, hKey, value, false);
//	LogCaller();
	RegHookBeg(szRegDeleteValueW, hookRegDeleteValueW, hKey, value);

	LONG    ret  = ERROR_FILE_NOT_FOUND;
//	LPCWSTR val  = value && *value ? value : L"@";
	LPCWSTR val  = value && *value ? value : (LPCWSTR)REG_DEFAULT;
	DWORD   hash = REGDISCVMVL(0, hKey, L"", szRegDeleteValueW, 0, val, NULL, 0, true);

	if( CALLSYSREG(hKey, L"") )
	{
		ByPassRegBeg();
		ret = apifRegDeleteValueW(GetSysKey(hKey), value);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIRMVL(hash, hKey, L"", szRegDeleteValueW, val);

		if( DelRegVal(hKey, val) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteValueW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegDeleteValue)(HKEY hKey, LPCVOID value);
// ----------------------------------------------------------------------------
LONG iRegDeleteValue(HKEY hKey, LPCVOID value, LPCSTR fname, LPVOID fhook, tRegDeleteValue apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, value);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, value, false, ansi);
	LogCaller();

	LONG    ret  = ERROR_FILE_NOT_FOUND;
	LPCVOID val  = value && ((ansi && *((LPCSTR)value)) || (!ansi && *((LPCWSTR)value))) ? value : (LPCVOID)REG_DEFAULT;
	DWORD   hash = REGDISCVMVLAW(0, hKey, "", fname, 0, val, NULL, 0, true, ansi);
	bool    syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), value);
	}
	else
	{
		CALLREDIRD();
		REGREDIRMVLAW(hash, hKey, "", fname, val, ansi);

		if( DelRegVal(hKey, val, ansi) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteValueA(HKEY hKey, LPCSTR value)
{
	return iRegDeleteValue(hKey, value,
		  szRegDeleteValueA, hookRegDeleteValueA, (tRegDeleteValue)*apifRegDeleteValueA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteValueW(HKEY hKey, LPCWSTR value)
{
	return iRegDeleteValue(hKey, value,
		  szRegDeleteValueW, hookRegDeleteValueW, (tRegDeleteValue)*apifRegDeleteValueW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumKeyA(HKEY hKey, DWORD index, LPSTR name, DWORD sznm)
{
	if( gCallSyst || gByPassReg )
		return apifRegEnumKeyA(hKey, index, name, sznm);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegEnumKeyA, hookRegEnumKeyA);
//	LOGREG(szRegEnumKeyA, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegEnumKeyA, hookRegEnumKeyA, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegEnumKeyA);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegEnumKeyA(GetSysKey(hKey), index, name, sznm);
		ByPassRegEnd();
	}
	else
	{
		DWORD size = sznm;
		HKEY  hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, "", szRegEnumKeyA);

//			if( EnmRegKey(kIt, eIt, hKey, index, name, &size, NULL, NULL, ret) )
			if( EnmRegKey(kIt, hKey, index, name, &size, NULL, NULL, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegEnumKeyA(hSys, index, name, sznm);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegEnumKeyA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumKeyW(HKEY hKey, DWORD index, LPWSTR name, DWORD sznm)
{
	if( gCallSyst || gByPassReg )
		return apifRegEnumKeyW(hKey, index, name, sznm);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegEnumKeyW, hookRegEnumKeyW);
//	LOGREG(szRegEnumKeyW, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegEnumKeyW, hookRegEnumKeyW, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, L"", szRegEnumKeyW);

	if( CALLSYSREG(hKey, L"") )
	{
		ByPassRegBeg();
		ret = apifRegEnumKeyW(GetSysKey(hKey), index, name, sznm);
		ByPassRegEnd();
	}
	else
	{
		DWORD size = sznm;
		HKEY  hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, L"", szRegEnumKeyW);

//			if( EnmRegKey(kIt, eIt, hKey, index, name, &size, NULL, NULL, ret) )
			if( EnmRegKey(kIt, hKey, index, name, &size, NULL, NULL, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegEnumKeyW(hSys, index, name, sznm);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegEnumKeyW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegEnumKey)(HKEY hKey, DWORD index, LPVOID name, DWORD sznm);
// ----------------------------------------------------------------------------
LONG iRegEnumKey(HKEY hKey, DWORD index, LPVOID name, DWORD sznm, LPCSTR fname, LPVOID fhook, tRegEnumKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, index, name, sznm);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, NULL, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPNAW(0, hKey, "", fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), index, name, sznm);
	}
	else
	{
		DWORD size = sznm;
		HKEY  hSys = INVALID_HKEY;

		regKeyIt              kIt, eIt;
		if( GetRegKeyIt(hKey, kIt, eIt) )
		{
			CALLREDIRD();
			REGREDIROPNAW(hash, hKey, "", fname, ansi);

			if( EnmRegKey(kIt, eIt, hKey, index, name, &size, NULL, NULL, ret, ansi) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
			ret   = apif(hSys, index, name, sznm);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumKeyA(HKEY hKey, DWORD index, LPSTR name, DWORD sznm)
{
	return iRegEnumKey(hKey, index, name, sznm,
		  szRegEnumKeyA, hookRegEnumKeyA, (tRegEnumKey)*apifRegEnumKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumKeyW(HKEY hKey, DWORD index, LPWSTR name, DWORD sznm)
{
	return iRegEnumKey(hKey, index, name, sznm,
		  szRegEnumKeyW, hookRegEnumKeyW, (tRegEnumKey)*apifRegEnumKeyW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumKeyExA(HKEY hKey, DWORD index, LPSTR name, DWORD* sznm, DWORD* resv, LPSTR clss, DWORD* szcl, FILETIME* lastwrite)
{
	if( gCallSyst || gByPassReg )
		return apifRegEnumKeyExA(hKey, index, name, sznm, resv, clss, szcl, lastwrite);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegEnumKeyExA, hookRegEnumKeyExA);
//	LOGREG(szRegEnumKeyExA, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegEnumKeyExA, hookRegEnumKeyExA, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegEnumKeyExA);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegEnumKeyExA(GetSysKey(hKey), index, name, sznm, resv, clss, szcl, lastwrite);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, "", szRegEnumKeyExA);

			if( lastwrite )
			{
				SYSTEMTIME st = { 1900, 1, 0, 1, 0, 0, 0, 0 };
				SystemTimeToFileTime(&st, lastwrite);
			}

//			if( EnmRegKey(kIt, eIt, hKey, index, name, sznm, clss, szcl, ret) )
			if( EnmRegKey(kIt, hKey, index, name, sznm, clss, szcl, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegEnumKeyExA(hSys, index, name, sznm, resv, clss, szcl, lastwrite);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegEnumKeyExA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumKeyExW(HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, DWORD* resv, LPWSTR clss, DWORD* szcl, FILETIME* lastwrite)
{
	if( gCallSyst || gByPassReg )
		return apifRegEnumKeyExW(hKey, index, name, sznm, resv, clss, szcl, lastwrite);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegEnumKeyExW, hookRegEnumKeyExW);
//	LOGREG(szRegEnumKeyExW, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegEnumKeyExW, hookRegEnumKeyExW, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, L"", szRegEnumKeyExW);

	if( CALLSYSREG(hKey, L"") )
	{
		ByPassRegBeg();
		ret = apifRegEnumKeyExW(GetSysKey(hKey), index, name, sznm, resv, clss, szcl, lastwrite);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, L"", szRegEnumKeyExW);

			if( lastwrite )
			{
				SYSTEMTIME st = { 1900, 1, 0, 1, 0, 0, 0, 0 };
				SystemTimeToFileTime(&st, lastwrite);
			}

//			if( EnmRegKey(kIt, eIt, hKey, index, name, sznm, clss, szcl, ret) )
			if( EnmRegKey(kIt, hKey, index, name, sznm, clss, szcl, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegEnumKeyExW(hSys, index, name, sznm, resv, clss, szcl, lastwrite);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegEnumKeyExW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegEnumKeyEx)(HKEY hKey, DWORD index, LPVOID name, DWORD* sznm, DWORD* resv, LPVOID clss, DWORD* szcl, FILETIME* lastwrite);
// ----------------------------------------------------------------------------
LONG iRegEnumKeyEx(HKEY hKey, DWORD index, LPVOID name, DWORD* sznm, DWORD* resv, LPVOID clss, DWORD* szcl, FILETIME* lastwrite, LPCSTR fname, LPVOID fhook, tRegEnumKeyEx apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, index, name, sznm, resv, clss, szcl, lastwrite);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, NULL, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPNAW(0, hKey, "", fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), index, name, sznm, resv, clss, szcl, lastwrite);
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

		regKeyIt              kIt, eIt;
		if( GetRegKeyIt(hKey, kIt, eIt) )
		{
			CALLREDIRD();
			REGREDIROPNAW(hash, hKey, "", fname, ansi);

			if( lastwrite )
			{
				SYSTEMTIME st = { 1900, 1, 0, 1, 0, 0, 0, 0 };
				SystemTimeToFileTime(&st, lastwrite);
			}

			if( EnmRegKey(kIt, eIt, hKey, index, name, sznm, clss, szcl, ret, ansi) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
			ret   = apif(hSys, index, name, sznm, resv, clss, szcl, lastwrite);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumKeyExA(HKEY hKey, DWORD index, LPSTR name, DWORD* sznm, DWORD* resv, LPSTR clss, DWORD* szcl, FILETIME* lastwrite)
{
	return iRegEnumKeyEx(hKey, index, name, sznm, resv, clss, szcl, lastwrite,
		  szRegEnumKeyExA, hookRegEnumKeyExA, (tRegEnumKeyEx)*apifRegEnumKeyExA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumKeyExW(HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, DWORD* resv, LPWSTR clss, DWORD* szcl, FILETIME* lastwrite)
{
	return iRegEnumKeyEx(hKey, index, name, sznm, resv, clss, szcl, lastwrite,
		  szRegEnumKeyExW, hookRegEnumKeyExW, (tRegEnumKeyEx)*apifRegEnumKeyExW, false);
}
#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumValueA(HKEY hKey, DWORD index, LPSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegEnumValueA(hKey, index, name, sznm, resv, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegEnumValueA, hookRegEnumValueA);
//	LOGREG(szRegEnumValueA, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegEnumValueA, hookRegEnumValueA, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegEnumValueA);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegEnumValueA(GetSysKey(hKey), index, name, sznm, resv, type, data, szdata);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, "", szRegEnumValueA);

//			if( EnmRegVal(kIt, eIt, hKey, index, name, sznm, type, data, szdata, ret) )
			if( EnmRegVal(kIt, hKey, index, name, sznm, type, data, szdata, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegEnumValueA(hSys, index, name, sznm, resv, type, data, szdata);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegEnumValueA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumValueW(HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegEnumValueW(hKey, index, name, sznm, resv, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegEnumValueW, hookRegEnumValueW);
//	LOGREG(szRegEnumValueW, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegEnumValueW, hookRegEnumValueW, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, L"", szRegEnumValueW);

	if( CALLSYSREG(hKey, L"") )
	{
		ByPassRegBeg();
		ret = apifRegEnumValueW(GetSysKey(hKey), index, name, sznm, resv, type, data, szdata);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, L"", szRegEnumValueW);

//			if( EnmRegVal(kIt, eIt, hKey, index, name, sznm, type, data, szdata, ret) )
			if( EnmRegVal(kIt, hKey, index, name, sznm, type, data, szdata, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegEnumValueW(hSys, index, name, sznm, resv, type, data, szdata);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegEnumValueW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegEnumValue)(HKEY hKey, DWORD index, LPVOID name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata);
// ----------------------------------------------------------------------------
LONG iRegEnumValue(HKEY hKey, DWORD index, LPVOID name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata, LPCSTR fname, LPVOID fhook, tRegEnumValue apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, index, name, sznm, resv, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, NULL, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPNAW(0, hKey, "", fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), index, name, sznm, resv, type, data, szdata);
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

		regKeyIt              kIt, eIt;
		if( GetRegKeyIt(hKey, kIt, eIt) )
		{
			CALLREDIRD();
			REGREDIROPNAW(hash, hKey, "", fname, ansi);

			if( EnmRegVal(kIt, eIt, hKey, index, name, sznm, type, data, szdata, ret, ansi) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
			ret   = apif(hSys, index, name, sznm, resv, type, data, szdata);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumValueA(HKEY hKey, DWORD index, LPSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata)
{
	return iRegEnumValue(hKey, index, name, sznm, resv, type, data, szdata,
		  szRegEnumValueA, hookRegEnumValueA, (tRegEnumValue)*apifRegEnumValueA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegEnumValueW(HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata)
{
	return iRegEnumValue(hKey, index, name, sznm, resv, type, data, szdata,
		  szRegEnumValueW, hookRegEnumValueW, (tRegEnumValue)*apifRegEnumValueW, false);
}

#endif // _FUNCSAW

// ----------------------------------------------------------------------------
LONG __stdcall hookRegFlushKey(HKEY hKey)
{
	if( gCallSyst || gByPassReg )
		return apifRegFlushKey(hKey);

//	GetCaller();
//	BEGSERIALIZE(szRegFlushKey, hookRegFlushKey);
//	LOGREG(szRegFlushKey, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegFlushKey, hookRegFlushKey, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegFlushKey);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegFlushKey(GetSysKey(hKey));
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIROPN(hash, hKey, "", szRegFlushKey);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegFlushKey);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegGetKeySecurity(HKEY hKey, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD* szsd)
{
	if( gCallSyst || gByPassReg )
		return apifRegGetKeySecurity(hKey, si, sd, szsd);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegGetKeySecurity, hookRegGetKeySecurity);
//	LOGREG(szRegGetKeySecurity, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegGetKeySecurity, hookRegGetKeySecurity, hKey, (LPCSTR)NULL);

	LONG  ret;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegGetKeySecurity);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegGetKeySecurity(GetSysKey(hKey), si, sd, szsd);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, "", szRegGetKeySecurity);

			if( kIt->hKey )
				hSys = kIt->hKey;
			else
			{
				// NEED TO DO SOMETHING BETTER HERE!

				ret = ERROR_SUCCESS;
				if( szsd ) *szsd = 0;

//				switch( si )
//				{
//				case OWNER_SECURITY_INFORMATION: break;
//				case GROUP_SECURITY_INFORMATION: break;
//				case DACL_SECURITY_INFORMATION:  break;
//				case SACL_SECURITY_INFORMATION:  break;
//				}
			}
		}
		else
		{
			hSys  = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegGetKeySecurity(hSys, si, sd, szsd);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegGetKeySecurity);
	return ret;
#endif
}

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegLoadKeyA(HKEY hKey, LPCSTR subKey, LPCSTR file)
{
	if( gCallSyst || gByPassReg )
		return apifRegLoadKeyA(hKey, subKey, file);

//	GetCaller();
//	BEGSERIALIZE(szRegLoadKeyA, hookRegLoadKeyA);
//	LOGREG(szRegLoadKeyA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegLoadKeyA, hookRegLoadKeyA, hKey, subKey);

	HKEY  hSys = INVALID_HKEY;
	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegLoadKeyA);

	if( CALLSYSREG(hKey, "") )
		hSys   = GetSysKey(hKey);
	else
	{
		CALLREDIRD();
		REGREDIROPN(hash, hKey, "", szRegLoadKeyA);
	}

	if( hSys  != INVALID_HKEY )
	{
		ByPassRegBeg();
		ret    = apifRegLoadKeyA(hSys, subKey, file);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegLoadKeyA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegLoadKeyW(HKEY hKey, LPCWSTR subKey, LPCWSTR file)
{
	if( gCallSyst || gByPassReg )
		return apifRegLoadKeyW(hKey, subKey, file);

//	GetCaller();
//	BEGSERIALIZE(szRegLoadKeyW, hookRegLoadKeyW);
//	LOGREG(szRegLoadKeyW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegLoadKeyW, hookRegLoadKeyW, hKey, subKey);

	HKEY  hSys = INVALID_HKEY;
	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, L"", szRegLoadKeyW);

	if( CALLSYSREG(hKey, L"") )
		hSys   = GetSysKey(hKey);
	else
	{
		CALLREDIRD();
		REGREDIROPN(hash, hKey, L"", szRegLoadKeyW);
	}

	if( hSys  != INVALID_HKEY )
	{
		ByPassRegBeg();
		ret    = apifRegLoadKeyW(hSys, subKey, file);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegLoadKeyW);
	return ret;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegLoadKey)(HKEY hKey, LPCVOID subKey, LPCVOID file);
// ----------------------------------------------------------------------------
LONG iRegLoadKey(HKEY hKey, LPCVOID subKey, LPCVOID file, LPCSTR fname, LPVOID fhook, tRegLoadKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey, file);

	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	HKEY  hSys = INVALID_HKEY;
	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPNAW(0, hKey, "", fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
		hSys   = GetSysKey(hKey);
	else
	{
		CALLREDIRD();
		REGREDIROPNAW(hash, hKey, "", fname, ansi);
	}

	if( hSys  != INVALID_HKEY )
		ret    = apif(hSys, subKey, file);

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegLoadKeyA(HKEY hKey, LPCSTR subKey, LPCSTR file)
{
	return iRegLoadKey(hKey, subKey, file,
		  szRegLoadKeyA, hookRegLoadKeyA, (tRegLoadKey)*apifRegLoadKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegLoadKeyW(HKEY hKey, LPCWSTR subKey, LPCWSTR file)
{
	return iRegLoadKey(hKey, subKey, file,
		  szRegLoadKeyW, hookRegLoadKeyW, (tRegLoadKey)*apifRegLoadKeyW, false);
}

#endif // _FUNCSAW

// ----------------------------------------------------------------------------
LONG __stdcall hookRegNotifyChangeKeyValue(HKEY hKey, BOOL watchTree, DWORD filter, HANDLE hEvent, BOOL async)
{
	if( gCallSyst || gByPassReg )
		return apifRegNotifyChangeKeyValue(hKey, watchTree, filter, hEvent, async);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegNotifyChangeKeyValue, hookRegNotifyChangeKeyValue);
//	LOGREG(szRegNotifyChangeKeyValue, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegNotifyChangeKeyValue, hookRegNotifyChangeKeyValue, hKey, (LPCSTR)NULL);

	#ifdef _LOGBUILD
	{
		astring filters;
		if( (filter & REG_NOTIFY_CHANGE_NAME)       == REG_NOTIFY_CHANGE_NAME )       filters += "<name>";
		if( (filter & REG_NOTIFY_CHANGE_ATTRIBUTES) == REG_NOTIFY_CHANGE_ATTRIBUTES ) filters += "<attrs>";
		if( (filter & REG_NOTIFY_CHANGE_LAST_SET)   == REG_NOTIFY_CHANGE_LAST_SET )   filters += "<last set>";
		if( (filter & REG_NOTIFY_CHANGE_SECURITY)   == REG_NOTIFY_CHANGE_SECURITY )   filters += "<security>";
		if( !filters.size() ) filters = "<none>";

		CHAR    msg[1024];
		sprintf(msg, "watchTree=%s, filter=%s, hEvent=%s, Async=%s",
					  watchTree ? "yes"    : "no",
					  filters.c_str(),
					  hEvent    ? "passed" : "not passed",
					  async     ? "yes"    : "no");
		LOGREG (msg, NULL, (LPCSTR)NULL, true);
	}
	#endif

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegNotifyChangeKeyValue);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegNotifyChangeKeyValue(GetSysKey(hKey), watchTree, filter, hEvent, async);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			if( kIt->port )
			{
				CALLREDIRD();
				REGREDIROPN(hash, hKey, "", szRegNotifyChangeKeyValue);
			}

			if( kIt->hKey )
				hSys = kIt->hKey;
		}
		else
		{
			hSys = hKey;
		}

#ifdef REGNOTIFY
		if( gRegWatchs.Create(hKey, filter, hEvent, async == TRUE, watchTree == TRUE, ret) )
		{
			if( !async )
			{
				if( hSys != INVALID_HKEY )
				{
					// set up asynchronous system registry change event signaling
					// using our own event - that way the event is triggered by
					// either the system registry or the portable registry

					ByPassRegBeg();
					LOGREG("System RegNotifyChangeKeyValue called", hSys, (LPCSTR)NULL, true);
					apifRegNotifyChangeKeyValue(hSys, watchTree, filter, hEvent, TRUE);
					LOGREG("System RegNotifyChangeKeyValue return", NULL, (LPCSTR)NULL, true);
					hSys = INVALID_HKEY;
					ByPassRegEnd();
				}

				gRegWatchs.Wait(hKey);
			}
		}
#endif
		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegNotifyChangeKeyValue(hSys, watchTree, filter, hEvent, async);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegNotifyChangeKeyValue);
	return ret;
#endif
}

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyA(HKEY hKey, LPCSTR subKey, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegOpenKeyA(hKey, subKey, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegOpenKeyA, hookRegOpenKeyA);
//	LOGREG(szRegOpenKeyA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegOpenKeyA, hookRegOpenKeyA, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, subKey, szRegOpenKeyA);

//	if( CALLSYSREG(hKey, subKey) )
	astring kpath;
	if( CALLSYSRG2(hKey, subKey, kpath) )
	{
		ByPassRegBeg();
		ret = apifRegOpenKeyA(GetSysKey(hKey), subKey, key);
		ByPassRegEnd();
	}
	else
	{
		bool inIni;
//		if( *key = OpnRegKey(hKey, subKey, NULL, 0, 0, false, NULL, &inIni) )
		if( *key = OpnRegKey2(kpath, hKey, subKey, NULL, 0, 0, false, NULL, &inIni) )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIROPN(hash, hKey, subKey, szRegOpenKeyA);
			}

			LOGREG("Opened", *key, (LPCSTR)NULL, true);
			ret  = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegOpenKeyA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyW(HKEY hKey, LPCWSTR subKey, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegOpenKeyW(hKey, subKey, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegOpenKeyW, hookRegOpenKeyW);
//	LOGREG(szRegOpenKeyW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegOpenKeyW, hookRegOpenKeyW, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, subKey, szRegOpenKeyW);

//	if( CALLSYSREG(hKey, subKey) )
	wstring kpath;
	if( CALLSYSRG2(hKey, subKey, kpath) )
	{
		ByPassRegBeg();
		ret = apifRegOpenKeyW(GetSysKey(hKey), subKey, key);
		ByPassRegEnd();
	}
	else
	{
		bool inIni;
//		if( *key = OpnRegKey(hKey, subKey, NULL, 0, 0, false, NULL, &inIni) )
		if( *key = OpnRegKey2(kpath, hKey, subKey, NULL, 0, 0, false, NULL, &inIni) )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIROPN(hash, hKey, subKey, szRegOpenKeyW);
			}

			LOGREG("Opened", *key, (LPCSTR)NULL, true);
			ret  = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegOpenKeyW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegOpenKey)(HKEY hKey, LPCVOID subKey, HKEY* key);
// ----------------------------------------------------------------------------
LONG iRegOpenKey(HKEY hKey, LPCVOID subKey, HKEY* key, LPCSTR fname, LPVOID fhook, tRegOpenKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPNAW(0, hKey, subKey, fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), subKey, key);
	}
	else
	{
		bool   inIni;
		*key = OpnRegKey(hKey, subKey, NULL, 0, 0, false, NULL, &inIni, ansi);

		if( *key )
		{
			if( inIni )
				CALLREDIRD();
			#ifdef DISCOVER
			if( inIni )
				REGREDIROPNAW(hash, hKey, subKey, fname, ansi);
			#endif
			LOGREG("Opened", *key, (LPCSTR)NULL, true);
			ret =  ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyA(HKEY hKey, LPCSTR subKey, HKEY* key)
{
	return iRegOpenKey(hKey, subKey, key,
					   szRegOpenKeyA, hookRegOpenKeyA, (tRegOpenKey)*apifRegOpenKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyW(HKEY hKey, LPCWSTR subKey, HKEY* key)
{
	return iRegOpenKey(hKey, subKey, key,
					   szRegOpenKeyW, hookRegOpenKeyW, (tRegOpenKey)*apifRegOpenKeyW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyExA(HKEY hKey, LPCSTR subKey, DWORD opts, REGSAM rsam, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegOpenKeyExA(hKey, subKey, opts, rsam, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegOpenKeyExA, hookRegOpenKeyExA);
//	LOGREG(szRegOpenKeyExA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegOpenKeyExA, hookRegOpenKeyExA, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, subKey, szRegOpenKeyExA);

//	if( CALLSYSREG(hKey, subKey) )
	astring kpath;
	if( CALLSYSRG2(hKey, subKey, kpath) )
	{
		ByPassRegBeg();
		ret = apifRegOpenKeyExA(GetSysKey(hKey), subKey, opts, rsam, key);
		ByPassRegEnd();
	}
	else
	{
		bool inIni;
//		if( *key = OpnRegKey(hKey, subKey, NULL, opts, rsam, false, NULL, &inIni) )
		if( *key = OpnRegKey2(kpath, hKey, subKey, NULL, opts, rsam, false, NULL, &inIni) )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIROPN(hash, hKey, subKey, szRegOpenKeyExA);
			}

			LOGREG("Opened", *key, (LPCSTR)NULL, true);
			ret  = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegOpenKeyExA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyExW(HKEY hKey, LPCWSTR subKey, DWORD opts, REGSAM rsam, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegOpenKeyExW(hKey, subKey, opts, rsam, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegOpenKeyExW, hookRegOpenKeyExW);
//	LOGREG(szRegOpenKeyExW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegOpenKeyExW, hookRegOpenKeyExW, hKey, subKey);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, subKey, szRegOpenKeyExW);

//	if( CALLSYSREG(hKey, subKey) )
	wstring kpath;
	if( CALLSYSRG2(hKey, subKey, kpath) )
	{
		ByPassRegBeg();
		ret = apifRegOpenKeyExW(GetSysKey(hKey), subKey, opts, rsam, key);
		ByPassRegEnd();
	}
	else
	{
		bool inIni;
//		if( *key = OpnRegKey(hKey, subKey, NULL, opts, rsam, false, NULL, &inIni) )
		if( *key = OpnRegKey2(kpath, hKey, subKey, NULL, opts, rsam, false, NULL, &inIni) )
		{
			if( inIni )
			{
				CALLREDIRD();
				REGREDIROPN(hash, hKey, subKey, szRegOpenKeyExW);
			}

			LOGREG("Opened", *key, (LPCSTR)NULL, true);
			ret  = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegOpenKeyExW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegOpenKeyEx)(HKEY hKey, LPCVOID subKey, DWORD opts, REGSAM rsam, HKEY* key);
// ----------------------------------------------------------------------------
LONG iRegOpenKeyEx(HKEY hKey, LPCVOID subKey, DWORD opts, REGSAM rsam, HKEY* key, LPCSTR fname, LPVOID fhook, tRegOpenKeyEx apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey, opts, rsam, key);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPNAW(0, hKey, subKey, fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), subKey, opts, rsam, key);
	}
	else
	{
		bool   inIni;
		*key = OpnRegKey(hKey, subKey, NULL, opts, rsam, false, NULL, &inIni, ansi);

		if( *key )
		{
			if( inIni )
				CALLREDIRD();
			#ifdef DISCOVER
			if( inIni )
				REGREDIROPNAW(hash, hKey, subKey, fname, ansi);
			#endif
			LOGREG("Opened", *key, (LPCSTR)NULL, true);
			ret =  ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyExA(HKEY hKey, LPCSTR subKey, DWORD opts, REGSAM rsam, HKEY* key)
{
	return iRegOpenKeyEx(hKey, subKey, opts, rsam, key,
						 szRegOpenKeyExA, hookRegOpenKeyExA, (tRegOpenKeyEx)*apifRegOpenKeyExA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyExW(HKEY hKey, LPCWSTR subKey, DWORD opts, REGSAM rsam, HKEY* key)
{
	return iRegOpenKeyEx(hKey, subKey, opts, rsam, key,
						 szRegOpenKeyExW, hookRegOpenKeyExW, (tRegOpenKeyEx)*apifRegOpenKeyExW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryInfoKeyA(HKEY hKey, LPSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite)
{
	if( gCallSyst || gByPassReg )
		return apifRegQueryInfoKeyA(hKey, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegQueryInfoKeyA, hookRegQueryInfoKeyA);
//	LOGREG(szRegQueryInfoKeyA, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegQueryInfoKeyA, hookRegQueryInfoKeyA, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegQueryInfoKeyA);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegQueryInfoKeyA(GetSysKey(hKey), clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, "", szRegQueryInfoKeyA);

//			if( QryRegKey(kIt, eIt, hKey, clss, szclass, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen) )
			if( QryRegKey(kIt, hKey, clss, szclass, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen) )
				ret  = ERROR_SUCCESS;

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
			hSys  = hKey;

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegQueryInfoKeyA(hSys, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegQueryInfoKeyA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryInfoKeyW(HKEY hKey, LPWSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite)
{
	if( gCallSyst || gByPassReg )
		return apifRegQueryInfoKeyW(hKey, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegQueryInfoKeyW, hookRegQueryInfoKeyW);
//	LOGREG(szRegQueryInfoKeyW, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegQueryInfoKeyW, hookRegQueryInfoKeyW, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, L"", szRegQueryInfoKeyW);

	if( CALLSYSREG(hKey, L"") )
	{
		ByPassRegBeg();
		ret = apifRegQueryInfoKeyW(GetSysKey(hKey), clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, L"", szRegQueryInfoKeyW);

//			if( QryRegKey(kIt, eIt, hKey, clss, szclass, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen) )
			if( QryRegKey(kIt, hKey, clss, szclass, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen) )
				ret  = ERROR_SUCCESS;

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
			hSys  = hKey;

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegQueryInfoKeyW(hSys, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegQueryInfoKeyW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegQueryInfoKey)(HKEY hKey, LPVOID clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite);
// ----------------------------------------------------------------------------
LONG iRegQueryInfoKey(HKEY hKey, LPVOID clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite, LPCSTR fname, LPVOID fhook, tRegQueryInfoKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, NULL, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPNAW(0, hKey, "", fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

		regKeyIt              kIt, eIt;
		if( GetRegKeyIt(hKey, kIt, eIt) )
		{
			CALLREDIRD();
			REGREDIROPNAW(hash, hKey, "", fname, ansi);

			if( QryRegKey(kIt, eIt, hKey, clss, szclass, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, ansi) )
				ret  = ERROR_SUCCESS;

			if( ret == ERROR_FILE_NOT_FOUND && kIt->hKey )
				hSys = kIt->hKey;
		}
		else
			hSys  = hKey;

		if( hSys != INVALID_HKEY )
			ret   = apif(hSys, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryInfoKeyA(HKEY hKey, LPSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite)
{
	return iRegQueryInfoKey(hKey, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite,
		  szRegQueryInfoKeyA, hookRegQueryInfoKeyA, (tRegQueryInfoKey)*apifRegQueryInfoKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryInfoKeyW(HKEY hKey, LPWSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite)
{
	return iRegQueryInfoKey(hKey, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite,
		  szRegQueryInfoKeyW, hookRegQueryInfoKeyW, (tRegQueryInfoKey)*apifRegQueryInfoKeyW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryMultipleValuesA(HKEY hKey, VALENT* valList, DWORD numVals, LPSTR valBuf, DWORD* szval)
{
	if( gCallSyst || gByPassReg )
		return apifRegQueryMultipleValuesA(hKey, valList, numVals, valBuf, szval);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegQueryMultipleValuesA, hookRegQueryMultipleValuesA);
//	LOGREG(szRegQueryMultipleValuesA, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegQueryMultipleValuesA, hookRegQueryMultipleValuesA, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegQueryMultipleValuesA);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegQueryMultipleValuesA(GetSysKey(hKey), valList, numVals, valBuf, szval);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, "", szRegQueryMultipleValuesA);

/*			// TODO: NEED TO DO SOME INI STUFF HERE

			CHAR exeName[MAXPATH];
			GetModuleFileNameA(NULL, exeName,  SIZEOF(exeName));
			astring msg = astring(exeName) + " is attempting a RegQueryMultipleValues call that " DLLNAMEA " is not yet equipped to properly redirect.";
			MessageBoxA(NULL, msg.c_str(), DLLNAMEA " Runtime Warning", MB_OK);*/

			if( kIt->hKey )
				hSys = kIt->hKey;
		}
		else
			hSys  = hKey;

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegQueryMultipleValuesA(hSys, valList, numVals, valBuf, szval);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegQueryMultipleValuesA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryMultipleValuesW(HKEY hKey, VALENT* valList, DWORD numVals, LPWSTR valBuf, DWORD* szval)
{
	if( gCallSyst || gByPassReg )
		return apifRegQueryMultipleValuesW(hKey, valList, numVals, valBuf, szval);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegQueryMultipleValuesW, hookRegQueryMultipleValuesW);
//	LOGREG(szRegQueryMultipleValuesW, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegQueryMultipleValuesW, hookRegQueryMultipleValuesW, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPN(0, hKey, L"", szRegQueryMultipleValuesW);

	if( CALLSYSREG(hKey, L"") )
	{
		ByPassRegBeg();
		ret = apifRegQueryMultipleValuesW(GetSysKey(hKey), valList, numVals, valBuf, szval);
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIROPN(hash, hKey, L"", szRegQueryMultipleValuesW);

/*			// TODO: NEED TO DO SOME INI STUFF HERE

			CHAR exeName[MAXPATH];
			GetModuleFileNameA(NULL, exeName,  SIZEOF(exeName));
			astring msg = astring(exeName) + " is attempting a RegQueryMultipleValues call that " DLLNAMEA " is not yet equipped to properly redirect.";
			MessageBoxA(NULL, msg.c_str(), DLLNAMEA " Runtime Warning", MB_OK);*/

			if( kIt->hKey )
				hSys = kIt->hKey;
		}
		else
			hSys  = hKey;

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegQueryMultipleValuesW(hSys, valList, numVals, valBuf, szval);
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegQueryMultipleValuesW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegQueryMultipleValues)(HKEY hKey, VALENT* valList, DWORD numVals, LPVOID valBuf, DWORD* szval);
// ----------------------------------------------------------------------------
LONG iRegQueryMultipleValues(HKEY hKey, VALENT* valList, DWORD numVals, LPVOID valBuf, DWORD* szval, LPCSTR fname, LPVOID fhook, tRegQueryMultipleValues apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, valList, numVals, valBuf, szval);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, NULL, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_FILE_NOT_FOUND;
	DWORD hash = REGDISCVOPNAW(0, hKey, "", fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), valList, numVals, valBuf, szval);
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

		regKeyIt              kIt, eIt;
		if( GetRegKeyIt(hKey, kIt, eIt) )
		{
			CALLREDIRD();
			REGREDIROPNAW(hash, hKey, "", fname, ansi);

			// TODO: NEED TO DO SOME INI STUFF HERE

			CHAR exeName[MAXPATH];
			GetModuleFileNameA(NULL, exeName,  SIZEOF(exeName));
			astring msg = astring(exeName) + " is attempting a RegQueryMultipleValues call that " DLLNAMEA " is not yet equipped to properly redirect.";
//			MessageBoxA(NULL, msg.c_str(), DLLNAMEA " Runtime Warning", MB_OK);

			if( kIt->hKey )
				hSys = kIt->hKey;
		}
		else
			hSys  = hKey;

		if( hSys != INVALID_HKEY )
			ret   = apif(hSys, valList, numVals, valBuf, szval);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryMultipleValuesA(HKEY hKey, VALENT* valList, DWORD numVals, LPSTR valBuf, DWORD* szval)
{
	return iRegQueryMultipleValues(hKey, valList, numVals, valBuf, szval,
		  szRegQueryMultipleValuesA, hookRegQueryMultipleValuesA, (tRegQueryMultipleValues)*apifRegQueryMultipleValuesA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryMultipleValuesW(HKEY hKey, VALENT* valList, DWORD numVals, LPWSTR valBuf, DWORD* szval)
{
	return iRegQueryMultipleValues(hKey, valList, numVals, valBuf, szval,
		  szRegQueryMultipleValuesW, hookRegQueryMultipleValuesW, (tRegQueryMultipleValues)*apifRegQueryMultipleValuesW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryValueA(HKEY hKey, LPCSTR subKey, LPSTR data, LONG* szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegQueryValueA(hKey, subKey, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegQueryValueA, hookRegQueryValueA);
//	LOGREG(szRegQueryValueA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegQueryValueA, hookRegQueryValueA, hKey, subKey);

	LONG   ret  = ERROR_FILE_NOT_FOUND;
	LPCSTR val  = (LPCSTR)REG_DEFAULT;
	DWORD  hash = REGDISCVOVL(0, hKey, subKey, szRegQueryValueA, 0, val, NULL, 0, true);

//	if( CALLSYSREG(hKey, subKey) )
	astring kpath;
	if( !CALLSYSRG2(hKey, subKey, kpath) )
	{
		DWORD szb4 = szdata ? *szdata : 0;
		DWORD size = szdata ? *szdata : 0;
		DWORD type;

		// see if it's in the ini and was successfully retrieved

		HKEY hSys = INVALID_HKEY;

//		if( GetRegVal(hKey, subKey, val, &type, (BYTE*)data, &size, ret) )
		if( GetRegVal2(kpath, val, &type, (BYTE*)data, &size, ret) )
		{
			CALLREDIRD();
			REGREDIROVL(hash, hKey, subKey, szRegQueryValueA, val);
			if( szdata ) *szdata = size;
		}
		else
		{
//			regKeyIt              kIt, eIt;
			regKey*               kIt;
//			if( GetRegKeyIt(hKey, kIt, eIt) )
			if( GetRegKeyIt(hKey, &kIt) )
			{
				if( kIt->hKey )
					hSys = kIt->hKey;
			}
			else
				hSys = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegQueryValueA(hSys, subKey, data, szdata);
			ByPassRegEnd();
		}
	}
	else
	{
		ByPassRegBeg();
		ret = apifRegQueryValueA(GetSysKey(hKey), subKey, data, szdata);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegQueryValueA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryValueW(HKEY hKey, LPCWSTR subKey, LPWSTR data, LONG* szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegQueryValueW(hKey, subKey, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegQueryValueW, hookRegQueryValueW);
//	LOGREG(szRegQueryValueW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegQueryValueW, hookRegQueryValueW, hKey, subKey);

	LONG    ret  = ERROR_FILE_NOT_FOUND;
	LPCWSTR val  = (LPCWSTR)REG_DEFAULT;
	DWORD   hash = REGDISCVOVL(0, hKey, subKey, szRegQueryValueW, 0, val, NULL, 0, true);

//	if( CALLSYSREG(hKey, subKey) )
	wstring kpath;
	if( !CALLSYSRG2(hKey, subKey, kpath) )
	{
		DWORD szb4 = szdata ? *szdata : 0;
		DWORD size = szdata ? *szdata : 0;
		DWORD type;

		// see if it's in the ini and was successfully retrieved

		HKEY hSys = INVALID_HKEY;

//		if( GetRegVal(hKey, subKey, val, &type, (BYTE*)data, &size, ret) )
		if( GetRegVal2(kpath, val, &type, (BYTE*)data, &size, ret) )
		{
			CALLREDIRD();
			REGREDIROVL(hash, hKey, subKey, szRegQueryValueW, val);
			if( szdata ) *szdata = size;
		}
		else
		{
//			regKeyIt              kIt, eIt;
			regKey*               kIt;
//			if( GetRegKeyIt(hKey, kIt, eIt) )
			if( GetRegKeyIt(hKey, &kIt) )
			{
				if( kIt->hKey )
					hSys = kIt->hKey;
			}
			else
				hSys = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegQueryValueW(hSys, subKey, data, szdata);
			ByPassRegEnd();
		}
	}
	else
	{
		ByPassRegBeg();
		ret = apifRegQueryValueW(GetSysKey(hKey), subKey, data, szdata);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegQueryValueW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegQueryValue)(HKEY hKey, LPCVOID subKey, LPVOID data, LONG* szdata);
// ----------------------------------------------------------------------------
LONG iRegQueryValue(HKEY hKey, LPCVOID subKey, LPVOID data, LONG* szdata, LPCSTR fname, LPVOID fhook, tRegQueryValue apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG    ret  = ERROR_FILE_NOT_FOUND;
	LPCVOID val  = (LPCVOID)REG_DEFAULT;
	DWORD   hash = REGDISCVOVLAW(0, hKey, subKey, fname, 0, val, NULL, 0, true, ansi);
	bool    syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( ansi )
	{
		ret = apif(GetSysKey(hKey), subKey, data, szdata);
	}
	else
	{
		DWORD szb4 = szdata ? *szdata : 0;
		DWORD size = szdata ? *szdata : 0;
		DWORD type;

		// see if it's in the ini and was successfully retrieved

		HKEY hSys = INVALID_HKEY;

		if( GetRegVal(hKey, subKey, val, &type, (BYTE*)data, &size, ret, ansi) )
		{
			CALLREDIRD();
			REGREDIROVLAW(hash, hKey, subKey, fname, val, ansi);
			if( szdata ) *szdata = size;
		}
		else
		{
			regKeyIt              kIt, eIt;
			if( GetRegKeyIt(hKey, kIt, eIt) )
			{
				if( kIt->hKey )
					hSys = kIt->hKey;
			}
			else
				hSys = hKey;
		}

		if( hSys != INVALID_HKEY )
			ret   = apif(hSys, subKey, data, szdata);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryValueA(HKEY hKey, LPCSTR subKey, LPSTR data, LONG* szdata)
{
	return iRegQueryValue(hKey, subKey, data, szdata,
		  szRegQueryValueA, hookRegQueryValueA, (tRegQueryValue)*apifRegQueryValueA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryValueW(HKEY hKey, LPCWSTR subKey, LPWSTR data, LONG* szdata)
{
	return iRegQueryValue(hKey, subKey, data, szdata,
		  szRegQueryValueW, hookRegQueryValueW, (tRegQueryValue)*apifRegQueryValueW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryValueExA(HKEY hKey, LPCSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegQueryValueExA(hKey, value, resv, type, data, szdata);
//	if( gCallSyst || gByPassReg )
//		return apifRegQueryValueExA ? apifRegQueryValueExA(hKey, value, resv, type, data, szdata) : ERROR_FILE_NOT_FOUND;

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegQueryValueExA, hookRegQueryValueExA);
//	LOGREG(szRegQueryValueExA, hKey, value, false);
//	LogCaller();
	RegHookBeg(szRegQueryValueExA, hookRegQueryValueExA, hKey, value);

	LONG   ret  = ERROR_FILE_NOT_FOUND;
	LPCSTR val  = value && *value ? value : (LPCSTR)REG_DEFAULT;
	DWORD  hash = REGDISCVOVL(0, hKey, "", szRegQueryValueExA, 0, val, NULL, 0, true);

//	if( CALLSYSREG(hKey, "") )
	astring kpath;
	if( !CALLSYSRG2(hKey, "", kpath) )
	{
		DWORD szb4 = szdata ? *szdata : 0;

		// see if it's in the ini and was successfully retrieved

		HKEY hSys = INVALID_HKEY;

//		if( GetRegVal(hKey, "", val, type, data, szdata, ret) )
		if( GetRegVal2(kpath, val, type, data, szdata, ret) )
		{
			CALLREDIRD();
			REGREDIROVL(hash, hKey, "", szRegQueryValueExA, val);
		}
		else
		{
//			regKeyIt              kIt, eIt;
			regKey*               kIt;
//			if( GetRegKeyIt(hKey, kIt, eIt) )
			if( GetRegKeyIt(hKey, &kIt) )
			{
				if( kIt->hKey )
					hSys = kIt->hKey;
			}
			else
				hSys = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegQueryValueExA(hSys, value, resv, type, data, szdata);
			ByPassRegEnd();
		}
	}
	else
	{
		ByPassRegBeg();
		ret = apifRegQueryValueExA(GetSysKey(hKey), value, resv, type, data, szdata);
//		ret = apifRegQueryValueExA ? apifRegQueryValueExA(GetSysKey(hKey), value, resv, type, data, szdata) : ERROR_FILE_NOT_FOUND;
//		ret = ERROR_FILE_NOT_FOUND;
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegQueryValueExA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryValueExW(HKEY hKey, LPCWSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegQueryValueExW(hKey, value, resv, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegQueryValueExW, hookRegQueryValueExW);
//	LOGREG(szRegQueryValueExW, hKey, value, false);
//	LogCaller();
	RegHookBeg(szRegQueryValueExW, hookRegQueryValueExW, hKey, value);

	LONG    ret  = ERROR_FILE_NOT_FOUND;
	LPCWSTR val  = value && *value ? value : (LPCWSTR)REG_DEFAULT;
	DWORD   hash = REGDISCVOVL(0, hKey, L"", szRegQueryValueExW, 0, val, NULL, 0, true);

//	if( CALLSYSREG(hKey, L"") )
	wstring kpath;
	if( !CALLSYSRG2(hKey, L"", kpath) )
	{
		DWORD szb4 = szdata ? *szdata : 0;

		// see if it's in the ini and was successfully retrieved

		HKEY hSys = INVALID_HKEY;

//		if( GetRegVal(hKey, L"", val, type, data, szdata, ret) )
		if( GetRegVal2(kpath, val, type, data, szdata, ret) )
		{
			CALLREDIRD();
			REGREDIROVL(hash, hKey, L"", szRegQueryValueExW, val);
		}
		else
		{
//			regKeyIt              kIt, eIt;
			regKey*               kIt;
//			if( GetRegKeyIt(hKey, kIt, eIt) )
			if( GetRegKeyIt(hKey, &kIt) )
			{
				if( kIt->hKey )
					hSys = kIt->hKey;
			}
			else
				hSys = hKey;
		}

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifRegQueryValueExW(hSys, value, resv, type, data, szdata);
			ByPassRegEnd();
		}
	}
	else
	{
		ByPassRegBeg();
		ret = apifRegQueryValueExW(GetSysKey(hKey), value, resv, type, data, szdata);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegQueryValueExW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegQueryValueEx)(HKEY hKey, LPCVOID value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata);
// ----------------------------------------------------------------------------
LONG iRegQueryValueEx(HKEY hKey, LPCVOID value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata, LPCSTR fname, LPVOID fhook, tRegQueryValueEx apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, value, resv, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, value, false, ansi);
	LogCaller();

	LONG    ret  = ERROR_FILE_NOT_FOUND;
	LPCVOID val  = value && ((ansi && *((LPCSTR)value)) || (!ansi && *((LPCWSTR)value))) ? value : (LPCVOID)REG_DEFAULT;
	DWORD   hash = REGDISCVOVLAW(0, hKey, "", fname, 0, val, NULL, 0, true, ansi);
	bool    syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), value, resv, type, data, szdata);
	}
	else
	{
		DWORD szb4 = szdata ? *szdata : 0;

		// see if it's in the ini and was successfully retrieved

		HKEY hSys = INVALID_HKEY;

		if( GetRegVal(hKey, "", val, type, data, szdata, ret, ansi) )
		{
			CALLREDIRD();
			REGREDIROVLAW(hash, hKey, "", fname, val, ansi);
		}
		else
		{
			regKeyIt              kIt, eIt;
			if( GetRegKeyIt(hKey, kIt, eIt) )
			{
				if( kIt->hKey )
					hSys = kIt->hKey;
			}
			else
				hSys = hKey;
		}

		if( hSys != INVALID_HKEY )
			ret   = apif(hSys, value, resv, type, data, szdata);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryValueExA(HKEY hKey, LPCSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata)
{
	return iRegQueryValueEx(hKey, value, resv, type, data, szdata,
		  szRegQueryValueExA, hookRegQueryValueExA, (tRegQueryValueEx)*apifRegQueryValueExA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegQueryValueExW(HKEY hKey, LPCWSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata)
{
	return iRegQueryValueEx(hKey, value, resv, type, data, szdata,
		  szRegQueryValueExW, hookRegQueryValueExW, (tRegQueryValueEx)*apifRegQueryValueExW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegReplaceKeyA(HKEY hKey, LPCSTR subKey, LPCSTR newFile, LPCSTR oldFile)
{
	if( gCallSyst || gByPassReg )
		return apifRegReplaceKeyA(hKey, subKey, newFile, oldFile);

//	GetCaller();
//	BEGSERIALIZE(szRegReplaceKeyA, hookRegReplaceKeyA);
//	LOGREG(szRegReplaceKeyA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegReplaceKeyA, hookRegReplaceKeyA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, subKey, szRegReplaceKeyA);

	if( CALLSYSREG(hKey, subKey) )
	{
		ByPassRegBeg();
		ret = apifRegReplaceKeyA(GetSysKey(hKey), subKey, newFile, oldFile);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIROPN(hash, hKey, subKey, szRegReplaceKeyA);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegReplaceKeyA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegReplaceKeyW(HKEY hKey, LPCWSTR subKey, LPCWSTR newFile, LPCWSTR oldFile)
{
	if( gCallSyst || gByPassReg )
		return apifRegReplaceKeyW(hKey, subKey, newFile, oldFile);

//	GetCaller();
//	BEGSERIALIZE(szRegReplaceKeyW, hookRegReplaceKeyW);
//	LOGREG(szRegReplaceKeyW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegReplaceKeyW, hookRegReplaceKeyW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, subKey, szRegReplaceKeyW);

	if( CALLSYSREG(hKey, subKey) )
	{
		ByPassRegBeg();
		ret = apifRegReplaceKeyW(GetSysKey(hKey), subKey, newFile, oldFile);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIROPN(hash, hKey, subKey, szRegReplaceKeyW);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegReplaceKeyW);
	return ret;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegReplaceKey)(HKEY hKey, LPCVOID subKey, LPCVOID newFile, LPCVOID oldFile);
// ----------------------------------------------------------------------------
LONG iRegReplaceKey(HKEY hKey, LPCVOID subKey, LPCVOID newFile, LPCVOID oldFile, LPCSTR fname, LPVOID fhook, tRegReplaceKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey, newFile, oldFile);

	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPNAW(0, hKey, subKey, fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), subKey, newFile, oldFile);
	}
	else
	{
		CALLREDIRD();
		REGREDIROPNAW(hash, hKey, subKey, fname, ansi);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegReplaceKeyA(HKEY hKey, LPCSTR subKey, LPCSTR newFile, LPCSTR oldFile)
{
	return iRegReplaceKey(hKey, subKey, newFile, oldFile,
		  szRegReplaceKeyA, hookRegReplaceKeyA, (tRegReplaceKey)*apifRegReplaceKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegReplaceKeyW(HKEY hKey, LPCWSTR subKey, LPCWSTR newFile, LPCWSTR oldFile)
{
	return iRegReplaceKey(hKey, subKey, newFile, oldFile,
		  szRegReplaceKeyW, hookRegReplaceKeyW, (tRegReplaceKey)*apifRegReplaceKeyW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegRestoreKeyA(HKEY hKey, LPCSTR file, DWORD flags)
{
	if( gCallSyst || gByPassReg )
		return apifRegRestoreKeyA(hKey, file, flags);

//	GetCaller();
//	BEGSERIALIZE(szRegRestoreKeyA, hookRegRestoreKeyA);
//	LOGREG(szRegRestoreKeyA, hKey, file, false);
//	LogCaller();
	RegHookBeg(szRegRestoreKeyA, hookRegRestoreKeyA, hKey, file);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegRestoreKeyA);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegRestoreKeyA(GetSysKey(hKey), file, flags);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIROPN(hash, hKey, "", szRegRestoreKeyA);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegRestoreKeyA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegRestoreKeyW(HKEY hKey, LPCWSTR file, DWORD flags)
{
	if( gCallSyst || gByPassReg )
		return apifRegRestoreKeyW(hKey, file, flags);

//	GetCaller();
//	BEGSERIALIZE(szRegRestoreKeyW, hookRegRestoreKeyW);
//	LOGREG(szRegRestoreKeyW, hKey, file, false);
//	LogCaller();
	RegHookBeg(szRegRestoreKeyW, hookRegRestoreKeyW, hKey, file);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, L"", szRegRestoreKeyW);

	if( CALLSYSREG(hKey, L"") )
	{
		ByPassRegBeg();
		ret = apifRegRestoreKeyW(GetSysKey(hKey), file, flags);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIROPN(hash, hKey, L"", szRegRestoreKeyW);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegRestoreKeyW);
	return ret;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegRestoreKey)(HKEY hKey, LPCVOID file, DWORD flags);
// ----------------------------------------------------------------------------
LONG iRegRestoreKey(HKEY hKey, LPCVOID file, DWORD flags, LPCSTR fname, LPVOID fhook, tRegRestoreKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, file, flags);

	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, file, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPNAW(0, hKey, "", fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), file, flags);
	}
	else
	{
		CALLREDIRD();
		REGREDIROPNAW(hash, hKey, "", fname, ansi);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegRestoreKeyA(HKEY hKey, LPCSTR file, DWORD flags)
{
	return iRegRestoreKey(hKey, file, flags,
		  szRegRestoreKeyA, hookRegRestoreKeyA, (tRegRestoreKey)*apifRegRestoreKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegRestoreKeyW(HKEY hKey, LPCWSTR file, DWORD flags)
{
	return iRegRestoreKey(hKey, file, flags,
		  szRegRestoreKeyW, hookRegRestoreKeyW, (tRegRestoreKey)*apifRegRestoreKeyW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegSaveKeyA(HKEY hKey, LPCSTR file, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassReg )
		return apifRegSaveKeyA(hKey, file, sa);

//	GetCaller();
//	BEGSERIALIZE(szRegSaveKeyA, hookRegSaveKeyA);
//	LOGREG(szRegSaveKeyA, hKey, file, false);
//	LogCaller();
	RegHookBeg(szRegSaveKeyA, hookRegSaveKeyA, hKey, file);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, "", szRegSaveKeyA);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegSaveKeyA(GetSysKey(hKey), file, sa);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGDISCVOPN(hash, hKey, "", szRegSaveKeyA);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegSaveKeyA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSaveKeyW(HKEY hKey, LPCWSTR file, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassReg )
		return apifRegSaveKeyW(hKey, file, sa);

//	GetCaller();
//	BEGSERIALIZE(szRegSaveKeyW, hookRegSaveKeyW);
//	LOGREG(szRegSaveKeyW, hKey, file, false);
//	LogCaller();
	RegHookBeg(szRegSaveKeyW, hookRegSaveKeyW, hKey, file);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVOPN(0, hKey, L"", szRegSaveKeyW);

	if( CALLSYSREG(hKey, L"") )
	{
		ByPassRegBeg();
		ret = apifRegSaveKeyW(GetSysKey(hKey), file, sa);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGDISCVOPN(hash, hKey, L"", szRegSaveKeyW);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegSaveKeyW);
	return ret;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegSaveKey)(HKEY hKey, LPCVOID file, SECURITY_ATTRIBUTES* sa);
// ----------------------------------------------------------------------------
LONG iRegSaveKey(HKEY hKey, LPCVOID file, SECURITY_ATTRIBUTES* sa, LPCSTR fname, LPVOID fhook, tRegSaveKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, file, sa);

	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, file, false, ansi);
	LogCaller();

	REGDISCVOPNAW(0, hKey, "", fname, ansi);

	LONG   ret = apif(GetSysKey(hKey), file, sa);

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegSaveKeyA(HKEY hKey, LPCSTR file, SECURITY_ATTRIBUTES* sa)
{
	return iRegSaveKey(hKey, file, sa,
		  szRegSaveKeyA, hookRegSaveKeyA, (tRegSaveKey)*apifRegSaveKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSaveKeyW(HKEY hKey, LPCWSTR file, SECURITY_ATTRIBUTES* sa)
{
	return iRegSaveKey(hKey, file, sa,
		  szRegSaveKeyW, hookRegSaveKeyW, (tRegSaveKey)*apifRegSaveKeyW, false);
}

#endif // _FUNCSAW

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetKeySecurity(HKEY hKey, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd)
{
	if( gCallSyst || gByPassReg )
		return apifRegSetKeySecurity(hKey, si, sd);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegSetKeySecurity, hookRegSetKeySecurity);
//	LOGREG(szRegSetKeySecurity, hKey, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegSetKeySecurity, hookRegSetKeySecurity, hKey, (LPCSTR)NULL);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, "", szRegSetKeySecurity);

	if( CALLSYSREG(hKey, "") )
	{
		ByPassRegBeg();
		ret = apifRegSetKeySecurity(GetSysKey(hKey), si, sd);
		ByPassRegEnd();
	}
	else
	{
//		regKeyIt              kIt, eIt;
		regKey*               kIt;
//		if( GetRegKeyIt(hKey, kIt, eIt) )
		if( GetRegKeyIt(hKey, &kIt) )
		{
			CALLREDIRD();
			REGREDIRMOD(hash, hKey, "", szRegSetKeySecurity);
			REGNOTIFYCHGATT(hKey);
			REGNOTIFYCHGSEC(hKey);
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegSetKeySecurity);
	return ret;
#endif
}

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetValueA(HKEY hKey, LPCSTR subKey, DWORD type, LPCSTR data, DWORD szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegSetValueA(hKey, subKey, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegSetValueA, hookRegSetValueA);
//	LOGREG(szRegSetValueA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegSetValueA, hookRegSetValueA, hKey, subKey);

	LONG   ret  =  ERROR_CANTWRITE;
	LPCSTR val  = (LPCSTR)REG_DEFAULT;
	DWORD  hash =
	REGDISCVMVL(0,    hKey, subKey, szRegSetValueA, type, val, NULL, 0, true);
	REGDISCVMVL(hash, hKey, subKey, szRegSetValueA, type, val, (CONST BYTE*)data, szdata, false);

//	if( CALLSYSREG(hKey, subKey) )
	astring kpath;
	if( !CALLSYSRG2(hKey, subKey, kpath) )
	{
		CALLREDIRD();
		REGREDIRMVL(hash, hKey, subKey, szRegSetValueA, val);

		if( szdata )
			szdata += 1;

//		if( SetRegVal(hKey, subKey, val, type, (CONST BYTE*)data, szdata) )
		if( SetRegVal2(kpath, val, type, (CONST BYTE*)data, szdata) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}
	else
	{
		ByPassRegBeg();
		ret = apifRegSetValueA(GetSysKey(hKey), subKey, type, data, szdata);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegSetValueA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetValueW(HKEY hKey, LPCWSTR subKey, DWORD type, LPCWSTR data, DWORD szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegSetValueW(hKey, subKey, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegSetValueW, hookRegSetValueW);
//	LOGREG(szRegSetValueW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegSetValueW, hookRegSetValueW, hKey, subKey);

	LONG    ret  =  ERROR_CANTWRITE;
	LPCWSTR val  = (LPCWSTR)REG_DEFAULT;
	DWORD   hash =
	REGDISCVMVL(0,    hKey, subKey, szRegSetValueW, type, val, NULL, 0, true);
	REGDISCVMVL(hash, hKey, subKey, szRegSetValueW, type, val, (CONST BYTE*)data, szdata, false);

//	if( CALLSYSREG(hKey, subKey) )
	wstring kpath;
	if( !CALLSYSRG2(hKey, subKey, kpath) )
	{
		CALLREDIRD();
		REGREDIRMVL(hash, hKey, subKey, szRegSetValueW, val);

		if( szdata )
			szdata += 2;

//		if( SetRegVal(hKey, subKey, val, type, (CONST BYTE*)data, szdata) )
		if( SetRegVal2(kpath, val, type, (CONST BYTE*)data, szdata) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}
	else
	{
		ByPassRegBeg();
		ret = apifRegSetValueW(GetSysKey(hKey), subKey, type, data, szdata);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegSetValueW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegSetValue)(HKEY hKey, LPCVOID subKey, DWORD type, LPCVOID data, DWORD szdata);
// ----------------------------------------------------------------------------
LONG iRegSetValue(HKEY hKey, LPCVOID subKey, DWORD type, LPCVOID data, DWORD szdata, LPCSTR fname, LPVOID fhook, tRegSetValue apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, subKey);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG    ret  =  ERROR_CANTWRITE;
	LPCVOID val  = (LPCVOID)REG_DEFAULT;
	DWORD   hash =
	REGDISCVMVLAW(0,    hKey, subKey, fname,  type, val, NULL,              0,      true,  ansi);
	REGDISCVMVLAW(hash, hKey, subKey, fname,  type, val, (CONST BYTE*)data, szdata, false, ansi);
	bool    syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), subKey, type, data, szdata);
	}
	else
	{
		CALLREDIRD();
		REGREDIRMVLAW(hash, hKey, subKey, fname, val, ansi);

		if( szdata )
			szdata += ansi ? 1 : 2;

		if( SetRegVal(hKey, subKey, val, type, (CONST BYTE*)data, szdata, ansi) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetValueA(HKEY hKey, LPCSTR subKey, DWORD type, LPCSTR data, DWORD szdata)
{
	return iRegSetValue(hKey, subKey, type, data, szdata,
		  szRegSetValueA, hookRegSetValueA, (tRegSetValue)*apifRegSetValueA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetValueW(HKEY hKey, LPCWSTR subKey, DWORD type, LPCWSTR data, DWORD szdata)
{
	return iRegSetValue(hKey, subKey, type, data, szdata,
		  szRegSetValueW, hookRegSetValueW, (tRegSetValue)*apifRegSetValueW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetValueExA(HKEY hKey, LPCSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegSetValueExA(hKey, value, resv, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegSetValueExA, hookRegSetValueExA);
//	LOGREG(szRegSetValueExA, hKey, value, false);
//	LogCaller();
	RegHookBeg(szRegSetValueExA, hookRegSetValueExA, hKey, value);

	LONG   ret  = ERROR_CANTWRITE;
	LPCSTR val  = value && *value ? value : (LPCSTR)REG_DEFAULT;
	DWORD  hash =
	REGDISCVMVL(0,    hKey, "", szRegSetValueExA, type, val, NULL, 0, true);
	REGDISCVMVL(hash, hKey, "", szRegSetValueExA, type, val, data, szdata, false);

//	if( CALLSYSREG(hKey, "") )
	astring kpath;
	if( !CALLSYSRG2(hKey, "", kpath) )
	{
		CALLREDIRD();
		REGREDIRMVL(hash, hKey, "", szRegSetValueExA, val);

//		if( SetRegVal(hKey, "", val, type, data, szdata) )
		if( SetRegVal2(kpath, val, type, data, szdata) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}
	else
	{
		ByPassRegBeg();
		ret = apifRegSetValueExA(GetSysKey(hKey), value, resv, type, data, szdata);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegSetValueExA);
	return ret;
#endif
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetValueExW(HKEY hKey, LPCWSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegSetValueExW(hKey, value, resv, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
//	GetCaller();
//	BEGSERIALIZE(szRegSetValueExW, hookRegSetValueExW);
//	LOGREG(szRegSetValueExW, hKey, value, false);
//	LogCaller();
	RegHookBeg(szRegSetValueExW, hookRegSetValueExW, hKey, value);

	LONG    ret  = ERROR_CANTWRITE;
	LPCWSTR val  = value && *value ? value : (LPCWSTR)REG_DEFAULT;
	DWORD   hash =
	REGDISCVMVL(0,    hKey, L"", szRegSetValueExW, type, val, NULL, 0, true);
	REGDISCVMVL(hash, hKey, L"", szRegSetValueExW, type, val, data, szdata, false);

//	if( CALLSYSREG(hKey, L"") )
	wstring kpath;
	if( !CALLSYSRG2(hKey, L"", kpath) )
	{
		CALLREDIRD();
		REGREDIRMVL(hash, hKey, L"", szRegSetValueExW, val);

//		if( SetRegVal(hKey, L"", val, type, data, szdata) )
		if( SetRegVal2(kpath, val, type, data, szdata) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}
	else
	{
		ByPassRegBeg();
		ret = apifRegSetValueExW(GetSysKey(hKey), value, resv, type, data, szdata);
		ByPassRegEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegSetValueExW);
	return ret;
#endif
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegSetValueEx)(HKEY hKey, LPCVOID value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata);
// ----------------------------------------------------------------------------
LONG iRegSetValueEx(HKEY hKey, LPCVOID value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata, LPCSTR fname, LPVOID fhook, tRegSetValueEx apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, value, resv, type, data, szdata);

#ifdef REGCLIENT
	return RegClientCall(hKey, NULL);
#else
	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, value, false, ansi);
	LogCaller();

	LONG    ret  = ERROR_CANTWRITE;
	LPCVOID val  = value && ((ansi && *((LPCSTR)value)) || (!ansi && *((LPCWSTR)value))) ? value : (LPCVOID)REG_DEFAULT;
	DWORD   hash =
	REGDISCVMVLAW(0,    hKey, "", fname, type, val, NULL, 0,      true,  ansi);
	REGDISCVMVLAW(hash, hKey, "", fname, type, val, data, szdata, false, ansi);
	bool    syst = CALLSYSREGAW(hKey, "", ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), value, resv, type, data, szdata);
	}
	else
	{
		CALLREDIRD();
		REGREDIRMVLAW(hash, hKey, "", fname, val, ansi);

		if( SetRegVal(hKey, "", val, type, data, szdata, ansi) )
		{
			REGNOTIFYCHGVAL(hKey);
			ret = ERROR_SUCCESS;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
#endif
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetValueExA(HKEY hKey, LPCSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata)
{
	return iRegSetValueEx(hKey, value, resv, type, data, szdata,
		  szRegSetValueExA, hookRegSetValueExA, (tRegSetValueEx)*apifRegSetValueExA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetValueExW(HKEY hKey, LPCWSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata)
{
	return iRegSetValueEx(hKey, value, resv, type, data, szdata,
		  szRegSetValueExW, hookRegSetValueExW, (tRegSetValueEx)*apifRegSetValueExW, false);
}

#endif // _FUNCSAW

#ifdef _FUNCSAW
#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegUnLoadKeyA(HKEY hKey, LPCSTR subKey)
{
	if( gCallSyst || gByPassReg )
		return apifRegUnLoadKeyA(hKey, subKey);

//	GetCaller();
//	BEGSERIALIZE(szRegUnLoadKeyA, hookRegUnLoadKeyA);
//	LOGREG(szRegUnLoadKeyA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegUnLoadKeyA, hookRegUnLoadKeyA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegUnLoadKeyA);

	if( CALLSYSREG(hKey, subKey) )
	{
		ByPassRegBeg();
		ret = apifRegUnLoadKeyA(GetSysKey(hKey), subKey);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIRMOD(hash, hKey, subKey, szRegUnLoadKeyA);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegUnLoadKeyA);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegUnLoadKeyW(HKEY hKey, LPCWSTR subKey)
{
	if( gCallSyst || gByPassReg )
		return apifRegUnLoadKeyW(hKey, subKey);

//	GetCaller();
//	BEGSERIALIZE(szRegUnLoadKeyW, hookRegUnLoadKeyW);
//	LOGREG(szRegUnLoadKeyW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegUnLoadKeyW, hookRegUnLoadKeyW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegUnLoadKeyW);

	if( CALLSYSREG(hKey, subKey) )
	{
		ByPassRegBeg();
		ret = apifRegUnLoadKeyW(GetSysKey(hKey), subKey);
		ByPassRegEnd();
	}
	else
	{
		CALLREDIRD();
		REGREDIRMOD(hash, hKey, subKey, szRegUnLoadKeyW);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegUnLoadKeyW);
	return ret;
}

#else // _FUNCSAW

// ----------------------------------------------------------------------------
typedef LONG (__stdcall *tRegUnLoadKey)(HKEY hKey, LPCVOID subKey);
// ----------------------------------------------------------------------------
LONG iRegUnLoadKey(HKEY hKey, LPCVOID subKey, LPCSTR fname, LPVOID fhook, tRegUnLoadKey apif, bool ansi)
{
	if( gCallSyst || gByPassReg )
		return apif(hKey, subKey);

	GetCaller();
	BEGSERIALIZE(fname, fhook);
	LOGREGAW(fname, hKey, subKey, false, ansi);
	LogCaller();

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMODAW(0, hKey, subKey, fname, ansi);
	bool  syst = CALLSYSREGAW(hKey, subKey, ansi);

	if( syst )
	{
		ret = apif(GetSysKey(hKey), subKey);
	}
	else
	{
		CALLREDIRD();
		REGREDIRMODAW(hash, hKey, subKey, fname, ansi);
	}

	LOGRET(ret);
	ENDSERIALIZE(fname);
	return ret;
}

#ifdef _HOOKREG9x
// ----------------------------------------------------------------------------
LONG __stdcall hookRegUnLoadKeyA(HKEY hKey, LPCSTR subKey)
{
	return iRegUnLoadKey(hKey, subKey,
		  szRegUnLoadKeyA, hookRegUnLoadKeyA, (tRegUnLoadKey)*apifRegUnLoadKeyA, true);
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookRegUnLoadKeyW(HKEY hKey, LPCWSTR subKey)
{
	return iRegUnLoadKey(hKey, subKey,
		  szRegUnLoadKeyW, hookRegUnLoadKeyW, (tRegUnLoadKey)*apifRegUnLoadKeyW, false);
}

#endif // _FUNCSAW

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookDuplicateHandle(HANDLE hSrcProc, HANDLE hSource, HANDLE hDupProc, LPHANDLE phDup, DWORD access, BOOL inherit, DWORD opts)
{
	if( gCallSyst || gByPassReg )
		return apifDuplicateHandle(hSrcProc, hSource, hDupProc, phDup, access, inherit, opts);

#ifdef REGCLIENT
	return RegClientCall((HKEY)hSource);
#else
//	GetCaller();
//	BEGSERIALIZE(szDuplicateHandle, hookDuplicateHandle);
//	LOGREG(szDuplicateHandle, (HKEY)hSource, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szDuplicateHandle, hookDuplicateHandle, (HKEY)hSource, (LPCSTR)NULL);

	BOOL  ret  = FALSE;
	DWORD err  = ERROR_INVALID_HANDLE;
	DWORD hash = REGDISCVOPN(0, (HKEY)hSource, "", szDuplicateHandle);

	if( CALLSYSREG((HKEY)hSource, L"") )
	{
		ByPassRegBeg();
		ret = apifDuplicateHandle(hSrcProc, GetSysKey((HKEY)hSource), hDupProc, phDup, access, inherit, opts);
		err = GetLastError();
		ByPassRegEnd();
	}
	else
	{
		HKEY hSys = INVALID_HKEY;

//		regKeyIt                       kIt, eIt;
		regKey*                        kIt;
//		if( GetRegKeyIt((HKEY)hSource, kIt, eIt) )
		if( GetRegKeyIt((HKEY)hSource, &kIt) )
		{
			regKey newkey = *kIt;
			bool   sys    =  kIt->hKey && kIt->hKey != INVALID_HKEY;

			if( sys )
			{
				ByPassRegBeg();
				ret = apifDuplicateHandle(hSrcProc, (HANDLE)kIt->hKey, hDupProc, phDup, access, inherit, opts);
				err = GetLastError();
				ByPassRegEnd();

				if( ret && phDup )
					newkey.hKey = (HKEY)*phDup;
			}
			else
			{
				ret = TRUE;
				err = 0;
			}

//			gRegKeys.Lock();
//			gRegKeys.push_front(newkey);
//			regKeyIt rIt = gRegKeys.begin();
//			if( gMaxOpenKeys < gRegKeys.size() )
//				gMaxOpenKeys = gRegKeys.size();
//			gRegKeys.Unlock();
//			regKeyIt rIt = gRegKeys.Open(newkey, newkey.hKey);
			regKey* rIt = gRegKeys.Open(newkey, newkey.hKey);

//			if( rIt != gRegKeys.end() )
			if( rIt )
			{
				CALLREDIRD();
				REGREDIROPN(hash, (HKEY)hSource, "", szDuplicateHandle);

				LOGREG("Added dup'd key to open key list", NULL, (LPCSTR)NULL, true);
//				LOGREG("Duplicated", (HKEY)&*rIt, (LPCSTR)NULL, true);
				LOGREG("Duplicated", (HKEY)rIt, (LPCSTR)NULL, true);

				if(  phDup )
				{
//					*phDup = (HKEY)&*rIt;
//					*phDup = rIt->hKey != INVALID_HKEY ? rIt->hKey : rIt->handle;
//					*phDup = rIt->hKey != INVALID_HKEY ? rIt->hKey : (HKEY)&*rIt;
					*phDup = gRegKeys.Handle(rIt);
				}
			}
			else
			{
				LOGREG("Failed to add dup'd key to open key list", NULL, (LPCSTR)NULL, true);
				if(  phDup )
					*phDup = (HKEY)NULL;
			}
		}
		else
			hSys  = (HKEY)hSource;

		if( hSys != INVALID_HKEY )
		{
			ByPassRegBeg();
			ret   = apifDuplicateHandle(hSrcProc, (HANDLE)hSys, hDupProc, phDup, access, inherit, opts);
			err   = GetLastError();
			ByPassRegEnd();
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szDuplicateHandle);
	SetLastError(err);
	return ret;
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenCurrentUser(REGSAM rsam, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegOpenCurrentUser(rsam, key);

//	GetCaller();
//	BEGSERIALIZE(szRegOpenCurrentUser, hookRegOpenCurrentUser);
//	LOGREG(szRegOpenCurrentUser, NULL, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegOpenCurrentUser, hookRegOpenCurrentUser, NULL, (LPCSTR)NULL);

	ByPassRegBeg();
	LONG ret = apifRegOpenCurrentUser(rsam, key);
	ByPassRegEnd();

	if( ret == ERROR_SUCCESS )
	{
		REGDISCVOPN(0,   *key, (LPCSTR)NULL, szRegOpenCurrentUser);
		LOGREG("Opened", *key, (LPCSTR)NULL, true);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegOpenCurrentUser);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenUserClassesRoot(HANDLE hToken, DWORD opts, REGSAM rsam, HKEY* key)
{
	if( gCallSyst || gByPassReg )
		return apifRegOpenUserClassesRoot(hToken, opts, rsam, key);

//	GetCaller();
//	BEGSERIALIZE(szRegOpenUserClassesRoot, hookRegOpenUserClassesRoot);
//	LOGREG(szRegOpenUserClassesRoot, NULL, (LPCSTR)NULL, false);
//	LogCaller();
	RegHookBeg(szRegOpenUserClassesRoot, hookRegOpenUserClassesRoot, NULL, (LPCSTR)NULL);

	ByPassRegBeg();
	LONG ret = apifRegOpenUserClassesRoot(hToken, opts, rsam, key);
	ByPassRegEnd();

	if( ret == ERROR_SUCCESS )
	{
		REGDISCVOPN(0,   *key, (LPCSTR)NULL, szRegOpenUserClassesRoot);
		LOGREG("Opened", *key, (LPCSTR)NULL, true);
	}

	LOGRET(ret);
	ENDSERIALIZE(szRegOpenUserClassesRoot);
	return ret;
}

#ifdef _USENTDLL
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtClose(IN HANDLE handle)
{
	if( JUSTCALLNTDLL )
		return apifNtClose(handle);

	GetCaller();
	BEGSERIALIZE(szNtClose, hookNtClose);

	NTSTATUS ret  = STATUS_SUCCESS;
	regKey*  pKey = NULL;

	if( (pKey = GetKeyIt((HKEY)handle)) != NULL )
	{
		CALLREDIRD();

		LogCaller();

		HKEY hKey = pKey->hKey;

		gRegKeys.Close(pKey);

		if( hKey != INVALID_HKEY && hKey )
		{
			ByPassNTDBeg();
			ret   = apifNtClose(hKey);
			ByPassNTDEnd();
		}

		LOGRET(ret);
	}
	else
	{
		ByPassNTDBeg();
		ret = apifNtClose(handle);
		ByPassNTDEnd();
	}

	ENDSERIALIZE(szNtClose);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtCreateKey(PHANDLE phKey, ACCESS_MASK access, POBJECT_ATTRIBUTES objAttrs, ULONG ttlIndx, PUNICODE_STRING clss, ULONG opts, PULONG disp)
{
	if( JUSTCALLNTDLL )
		return apifNtCreateKey(phKey, access, objAttrs, ttlIndx, clss, opts, disp);

	GetCaller();
	BEGSERIALIZE(szNtCreateKey, hookNtCreateKey);

	OBJECT_ATTRIBUTES lclAttrs;
	OBJECT_ATTRIBUTES*  pAttrs = objAttrs;

	if( objAttrs && objAttrs->RootDirectory )
	{
		regKey* pKey;

		if( (pKey = GetKeyIt((HKEY)objAttrs->RootDirectory)) != NULL )
		{
			CALLREDIRD();

			if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			{
				pAttrs = &lclAttrs;
				memcpy  (&lclAttrs, objAttrs, sizeof(lclAttrs));
				lclAttrs.RootDirectory = pKey->hKey;
			}
		}
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtCreateKey(phKey, access, pAttrs, ttlIndx, clss, opts, disp);
	ByPassNTDEnd();

	if( phKey )
	{
//	LOGREG(szNtCreateKey, (HKEY)objAttrs->RootDirectory, objAttrs->ObjectName->Buffer, false);
	LOGREG(szNtCreateKey, (HKEY)*phKey, (LPCSTR)NULL, false);
	}
	else
	{
//	LOGREG(szNtCreateKey, (HKEY)objAttrs->RootDirectory, objAttrs->ObjectName->Buffer, false);
	LOGREG(szNtCreateKey, (HKEY)NULL, (LPCSTR)NULL, false);
	}

	LogCaller();

	LOGRET(ret);
	ENDSERIALIZE(szNtCreateKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtEnumerateKey(IN HANDLE hKey, IN ULONG index, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength)
{
	if( JUSTCALLNTDLL )
		return apifNtEnumerateKey(hKey, index, keyInfoClass, keyInfo, length, resLength);

	GetCaller();
	BEGSERIALIZE(szNtEnumerateKey, hookNtEnumerateKey);

	LOGREG(szNtEnumerateKey, (HKEY)hKey, (LPCSTR)NULL, false);
	LogCaller();

	regKey* pKey;

	if( (pKey = GetKeyIt((HKEY)hKey)) != NULL )
	{
		CALLREDIRD();

		if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			hKey = pKey->hKey;
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtEnumerateKey(hKey, index, keyInfoClass, keyInfo, length, resLength);
	ByPassNTDEnd();

	LOGRET(ret);
	ENDSERIALIZE(szNtEnumerateKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtNotifyChangeKey(IN HANDLE hKey, IN HANDLE Event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG compFilter, IN BOOLEAN watchTree, OUT PVOID buffer OPTIONAL, IN ULONG buffSize, IN BOOLEAN asynch)
{
	if( JUSTCALLNTDLL )
		return apifNtNotifyChangeKey(hKey, Event, apcRoutine, apcContext, ioStatusBlock, compFilter, watchTree, buffer, buffSize, asynch);

	GetCaller();
	BEGSERIALIZE(szNtNotifyChangeKey, hookNtNotifyChangeKey);

	LOGREG(szNtNotifyChangeKey, (HKEY)hKey, (LPCSTR)NULL, false);
	LogCaller();

	regKey* pKey;

	if( (pKey = GetKeyIt((HKEY)hKey)) != NULL )
	{
		CALLREDIRD();

		if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			hKey = pKey->hKey;
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtNotifyChangeKey(hKey, Event, apcRoutine, apcContext, ioStatusBlock, compFilter, watchTree, buffer, buffSize, asynch);
	ByPassNTDEnd();

	LOGRET(ret);
	ENDSERIALIZE(szNtNotifyChangeKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtOpenKey(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs)
{
	if( JUSTCALLNTDLL )
		return apifNtOpenKey(phKey, access, objAttrs);

	GetCaller();
	BEGSERIALIZE(szNtOpenKey, hookNtOpenKey);

	OBJECT_ATTRIBUTES lclAttrs;
	OBJECT_ATTRIBUTES*  pAttrs = objAttrs;

	if( objAttrs && objAttrs->RootDirectory )
	{
		regKey* pKey;

		if( (pKey = GetKeyIt((HKEY)objAttrs->RootDirectory)) != NULL )
		{
			CALLREDIRD();

			if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			{
				pAttrs = &lclAttrs;
				memcpy  (&lclAttrs, objAttrs, sizeof(lclAttrs));
				lclAttrs.RootDirectory = pKey->hKey;
			}
		}
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtOpenKey(phKey, access, pAttrs);
	ByPassNTDEnd();

	if( phKey )
	{
//	LOGREG(szNtOpenKey, (HKEY)objAttrs->RootDirectory, objAttrs->ObjectName->Buffer, false);
	LOGREG(szNtOpenKey, (HKEY)*phKey, (LPCSTR)NULL, false);
	}
	else
	{
//	LOGREG(szNtOpenKey, (HKEY)objAttrs->RootDirectory, objAttrs->ObjectName->Buffer, false);
	LOGREG(szNtOpenKey, (HKEY)NULL, (LPCSTR)NULL, false);
	}

	LogCaller();

	LOGRET(ret);
	ENDSERIALIZE(szNtOpenKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtQueryKey(IN HANDLE hKey, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength)
{
	if( JUSTCALLNTDLL )
		return apifNtQueryKey(hKey, keyInfoClass, keyInfo, length, resLength);

	GetCaller();
	BEGSERIALIZE(szNtQueryKey, hookNtQueryKey);

	LOGREG(szNtQueryKey, (HKEY)hKey, (LPCSTR)NULL, false);
	LogCaller();

	regKey* pKey;

	if( (pKey = GetKeyIt((HKEY)hKey)) != NULL )
	{
		CALLREDIRD();

		if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			hKey = pKey->hKey;
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtQueryKey(hKey, keyInfoClass, keyInfo, length, resLength);
	ByPassNTDEnd();

	LOGRET(ret);
	ENDSERIALIZE(szNtQueryKey);
	return ret;
}
/*
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtSetValueKey(IN HANDLE KeyHandle, IN PUNICODE_STRING ValueName, IN ULONG TitleIndex OPTIONAL, IN ULONG Type, IN PVOID Data, IN ULONG DataSize)
{
	if( gCallSyst )
		return apifNtSetValueKey(KeyHandle, ValueName, TitleIndex, Type, Data, DataSize);

	GetCaller();
	BEGSERIALIZE(szNtSetValueKey);
	LOGREG(szNtSetValueKey, (HKEY)KeyHandle, ValueName ? ValueName->Buffer : L"<default>", false);
	LogCaller();

	REGDISCVOPN((HKEY)KeyHandle, (LPCSTR)NULL, szNtSetValueKey);

	NTSTATUS ret = apifNtSetValueKey(KeyHandle, ValueName, TitleIndex, Type, Data, DataSize);

	LOGRET(ret);
	ENDSERIALIZE(szNtSetValueKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookZwSetValueKey(IN HANDLE KeyHandle, IN PUNICODE_STRING ValueName, IN ULONG TitleIndex OPTIONAL, IN ULONG Type, IN PVOID Data, IN ULONG DataSize)
{
	if( gCallSyst )
		return apifZwSetValueKey(KeyHandle, ValueName, TitleIndex, Type, Data, DataSize);

	GetCaller();
	BEGSERIALIZE(szZwSetValueKey);
	LOGREG(szZwSetValueKey, (HKEY)KeyHandle, ValueName ? ValueName->Buffer : L"<default>", false);
	LogCaller();

	REGDISCVOPN((HKEY)KeyHandle, (LPCSTR)NULL, szZwSetValueKey);

	NTSTATUS ret = apifZwSetValueKey(KeyHandle, ValueName, TitleIndex, Type, Data, DataSize);

	LOGRET(ret);
	ENDSERIALIZE(szZwSetValueKey);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookZwCreateKey(PHANDLE hKey, ACCESS_MASK access, POBJECT_ATTRIBUTES attrs, ULONG ttlndx, PUNICODE_STRING Class, ULONG opts, PULONG disp)
{
	if( gCallSyst || gByPassReg )
		return apifZwCreateKey(hKey, access, attrs, ttlndx, Class, opts, disp);

	LOGREG(szZwCreateKey, (HKEY)attrs->RootDirectory, attrs->ObjectName->Buffer, false);

	NTSTATUS ret = apifZwCreateKey(hKey, access, attrs, ttlndx, Class, opts, disp);

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookZwOpenKey(PHANDLE hKey, ACCESS_MASK access, POBJECT_ATTRIBUTES attrs)
{
	if( gCallSyst || gByPassReg )
		return apifZwOpenKey(hKey, access, attrs);

	LOGREG(szZwOpenKey, (HKEY)attrs->RootDirectory, attrs->ObjectName->Buffer, false);

	NTSTATUS ret = apifZwOpenKey(hKey, access, attrs);

	LOGRET(ret);
	return ret;
}*/
#endif
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT hookDllRegisterServer()
{
	if( gCallSyst || gByPassReg )
		return apifDllRegisterServer();

	GetCaller();
	BEGSERIALIZE(szDllRegisterServer);
	LOGREG(szDllRegisterServer, NULL, NULL, false);
	LogCaller();

	HRESULT ret = apifDllRegisterServer();

	LOGRET(ret);
	ENDSERIALIZE(szDllRegisterServer);
	return ret;
}*/

#ifdef _TGTVista
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LONG __stdcall hookRegCopyTreeA(HKEY hKeySrc, LPCSTR subKey, HKEY hKeyDest)
{
	if( gCallSyst || gByPassReg )
		return apifRegCopyTreeA(hKeySrc, subKey, hKeyDest);

//	GetCaller();
//	BEGSERIALIZE(szRegCopyTreeA, hookRegCopyTreeA);
//	LOGREG(szRegCopyTreeA, hKeySrc, subKey, false);
//	LogCaller();
	RegHookBeg(szRegCopyTreeA, hookRegCopyTreeA, hKeySrc, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKeySrc, subKey, szRegCopyTreeA);

	hKeySrc  = GetSysKey(hKeySrc);
	hKeyDest = GetSysKey(hKeyDest);
	ret      = apifRegCopyTreeA(hKeySrc, subKey, hKeyDest);

	LOGRET(ret);
	ENDSERIALIZE(szRegCopyTreeA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegCopyTreeW(HKEY hKeySrc, LPCWSTR subKey, HKEY hKeyDest)
{
	if( gCallSyst || gByPassReg )
		return apifRegCopyTreeW(hKeySrc, subKey, hKeyDest);

//	GetCaller();
//	BEGSERIALIZE(szRegCopyTreeW, hookRegCopyTreeW);
//	LOGREG(szRegCopyTreeW, hKeySrc, subKey, false);
//	LogCaller();
	RegHookBeg(szRegCopyTreeW, hookRegCopyTreeW, hKeySrc, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKeySrc, subKey, szRegCopyTreeW);

	hKeySrc  = GetSysKey(hKeySrc);
	hKeyDest = GetSysKey(hKeyDest);
	ret      = apifRegCopyTreeW(hKeySrc, subKey, hKeyDest);

	LOGRET(ret);
	ENDSERIALIZE(szRegCopyTreeW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyTransactedA(HKEY hKey, LPCSTR subKey, DWORD resv, LPSTR clss, DWORD opts, REGSAM rsam, const SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp, HANDLE hTransaction, PVOID pParam)
{
	if( gCallSyst || gByPassReg )
		return apifRegCreateKeyTransactedA(hKey, subKey, resv, clss, opts, rsam, sa, key, disp, hTransaction, pParam);

//	GetCaller();
//	BEGSERIALIZE(szRegCreateKeyTransactedA, hookRegCreateKeyTransactedA);
//	LOGREG(szRegCreateKeyTransactedA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegCreateKeyTransactedA, hookRegCreateKeyTransactedA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegCreateKeyTransactedA);

	ret = apifRegCreateKeyTransactedA(GetSysKey(hKey), subKey, resv, clss, opts, rsam, sa, key, disp, hTransaction, pParam);

	LOGRET(ret);
	ENDSERIALIZE(szRegCreateKeyTransactedA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegCreateKeyTransactedW(HKEY hKey, LPCWSTR subKey, DWORD resv, LPWSTR clss, DWORD opts, REGSAM rsam, const SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp, HANDLE hTransaction, PVOID pParam)
{
	if( gCallSyst || gByPassReg )
		return apifRegCreateKeyTransactedW(hKey, subKey, resv, clss, opts, rsam, sa, key, disp, hTransaction, pParam);

//	GetCaller();
//	BEGSERIALIZE(szRegCreateKeyTransactedW, hookRegCreateKeyTransactedW);
//	LOGREG(szRegCreateKeyTransactedW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegCreateKeyTransactedW, hookRegCreateKeyTransactedW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegCreateKeyTransactedW);

	ret = apifRegCreateKeyTransactedW(GetSysKey(hKey), subKey, resv, clss, opts, rsam, sa, key, disp, hTransaction, pParam);

	LOGRET(ret);
	ENDSERIALIZE(szRegCreateKeyTransactedW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyExA(HKEY hKey, LPCSTR subKey, REGSAM rsam, DWORD resv)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteKeyExA(hKey, subKey, rsam, resv);

//	GetCaller();
//	BEGSERIALIZE(szRegDeleteKeyExA, hookRegDeleteKeyExA);
//	LOGREG(szRegDeleteKeyExA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteKeyExA, hookRegDeleteKeyExA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegDeleteKeyExA);

	ret = apifRegDeleteKeyExA(GetSysKey(hKey), subKey, rsam, resv);

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyExA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyExW(HKEY hKey, LPCWSTR subKey, REGSAM rsam, DWORD resv)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteKeyExW(hKey, subKey, rsam, resv);

//	GetCaller();
//	BEGSERIALIZE(szRegDeleteKeyExW, hookRegDeleteKeyExW);
//	LOGREG(szRegDeleteKeyExW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteKeyExW, hookRegDeleteKeyExW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegDeleteKeyExW);

	ret = apifRegDeleteKeyExW(GetSysKey(hKey), subKey, rsam, resv);

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyExW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyTransactedA(HKEY hKey, LPCSTR subKey, REGSAM rsam, DWORD resv, HANDLE hTransaction, PVOID pParam)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteKeyTransactedA(hKey, subKey, rsam, resv, hTransaction, pParam);

//	GetCaller();
//	BEGSERIALIZE(szRegDeleteKeyTransactedA, hookRegDeleteKeyTransactedA);
//	LOGREG(szRegDeleteKeyTransactedA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteKeyTransactedA, hookRegDeleteKeyTransactedA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegDeleteKeyTransactedA);

	ret = apifRegDeleteKeyTransactedA(GetSysKey(hKey), subKey, rsam, resv, hTransaction, pParam);

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyTransactedA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyTransactedW(HKEY hKey, LPCWSTR subKey, REGSAM rsam, DWORD resv, HANDLE hTransaction, PVOID pParam)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteKeyTransactedW(hKey, subKey, rsam, resv, hTransaction, pParam);

//	GetCaller();
//	BEGSERIALIZE(szRegDeleteKeyTransactedW, hookRegDeleteKeyTransactedW);
//	LOGREG(szRegDeleteKeyTransactedA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteKeyTransactedW, hookRegDeleteKeyTransactedW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegDeleteKeyTransactedW);

	ret = apifRegDeleteKeyTransactedW(GetSysKey(hKey), subKey, rsam, resv, hTransaction, pParam);

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyTransactedW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyValueA(HKEY hKey, LPCSTR subKey, LPCSTR valueName)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteKeyValueA(hKey, subKey, valueName);

//	GetCaller();
//	BEGSERIALIZE(szRegDeleteKeyValueA, hookRegDeleteKeyValueA);
//	LOGREG(szRegDeleteKeyValueA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteKeyValueA, hookRegDeleteKeyValueA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegDeleteKeyValueA);

	ret = apifRegDeleteKeyValueA(GetSysKey(hKey), subKey, valueName);

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyValueA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteKeyValueW(HKEY hKey, LPCWSTR subKey, LPCWSTR valueName)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteKeyValueW(hKey, subKey, valueName);

//	GetCaller();
//	BEGSERIALIZE(szRegDeleteKeyValueW, hookRegDeleteKeyValueW);
//	LOGREG(szRegDeleteKeyValueW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteKeyValueW, hookRegDeleteKeyValueW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegDeleteKeyValueW);

	ret = apifRegDeleteKeyValueW(GetSysKey(hKey), subKey, valueName);

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteKeyValueW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteTreeA(HKEY hKey, LPCSTR subKey)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteTreeA(hKey, subKey);

//	GetCaller();
//	BEGSERIALIZE(szRegDeleteTreeA, hookRegDeleteTreeA);
//	LOGREG(szRegDeleteTreeA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteTreeA, hookRegDeleteTreeA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegDeleteTreeA);

	ret = apifRegDeleteTreeA(GetSysKey(hKey), subKey);

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteTreeA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegDeleteTreeW(HKEY hKey, LPCWSTR subKey)
{
	if( gCallSyst || gByPassReg )
		return apifRegDeleteTreeW(hKey, subKey);

//	GetCaller();
//	BEGSERIALIZE(szRegDeleteTreeW, hookRegDeleteTreeW);
//	LOGREG(szRegDeleteTreeW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegDeleteTreeW, hookRegDeleteTreeW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegDeleteTreeW);

	ret = apifRegDeleteTreeW(GetSysKey(hKey), subKey);

	LOGRET(ret);
	ENDSERIALIZE(szRegDeleteTreeW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegGetValueA(HKEY hKey, LPCSTR subKey, LPCSTR value, DWORD flags, DWORD* type, PVOID data, DWORD* szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegGetValueA(hKey, subKey, value, flags, type, data, szdata);

//	GetCaller();
//	BEGSERIALIZE(szRegGetValueA, hookRegGetValueA);
//	LOGREG(szRegGetValueA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegGetValueA, hookRegGetValueA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegGetValueA);

	ret = apifRegGetValueA(GetSysKey(hKey), subKey, value, flags, type, data, szdata);

	LOGRET(ret);
	ENDSERIALIZE(szRegGetValueA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegGetValueW(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD flags, DWORD* type, PVOID data, DWORD* szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegGetValueW(hKey, subKey, value, flags, type, data, szdata);

//	GetCaller();
//	BEGSERIALIZE(szRegGetValueW, hookRegGetValueW);
//	LOGREG(szRegGetValueW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegGetValueW, hookRegGetValueW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegGetValueW);

	ret = apifRegGetValueW(GetSysKey(hKey), subKey, value, flags, type, data, szdata);

	LOGRET(ret);
	ENDSERIALIZE(szRegGetValueW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegLoadMUIStringA(HKEY hKey, LPCSTR value, LPSTR outBuf, DWORD szOutBuf, DWORD* szdata, DWORD flags, LPCSTR dir)
{
	if( gCallSyst || gByPassReg )
		return apifRegLoadMUIStringA(hKey, value, outBuf, szOutBuf, szdata, flags, dir);

//	GetCaller();
//	BEGSERIALIZE(szRegLoadMUIStringA, hookRegLoadMUIStringA);
//	LOGREG(szRegLoadMUIStringA, hKey, value, false);
//	LogCaller();
	RegHookBeg(szRegLoadMUIStringA, hookRegLoadMUIStringA, hKey, value);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, "", szRegLoadMUIStringA);

	ret = apifRegLoadMUIStringA(GetSysKey(hKey), value, outBuf, szOutBuf, szdata, flags, dir);

	LOGRET(ret);
	ENDSERIALIZE(szRegLoadMUIStringA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegLoadMUIStringW(HKEY hKey, LPCWSTR value, LPWSTR outBuf, DWORD szOutBuf, DWORD* szdata, DWORD flags, LPCWSTR dir)
{
	if( gCallSyst || gByPassReg )
		return apifRegLoadMUIStringW(hKey, value, outBuf, szOutBuf, szdata, flags, dir);

//	GetCaller();
//	BEGSERIALIZE(szRegLoadMUIStringW, hookRegLoadMUIStringW);
//	LOGREG(szRegLoadMUIStringW, hKey, value, false);
//	LogCaller();
	RegHookBeg(szRegLoadMUIStringW, hookRegLoadMUIStringW, hKey, value);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, "", szRegLoadMUIStringW);

	ret = apifRegLoadMUIStringW(GetSysKey(hKey), value, outBuf, szOutBuf, szdata, flags, dir);

	LOGRET(ret);
	ENDSERIALIZE(szRegLoadMUIStringW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyTransactedA(HKEY hKey, LPCSTR subKey, DWORD opts, REGSAM rsam, HKEY* key, HANDLE hTransaction, PVOID pParam)
{
	if( gCallSyst || gByPassReg )
		return apifRegOpenKeyTransactedA(hKey, subKey, opts, rsam, key, hTransaction, pParam);

//	GetCaller();
//	BEGSERIALIZE(szRegOpenKeyTransactedA, hookRegOpenKeyTransactedA);
//	LOGREG(szRegOpenKeyTransactedA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegOpenKeyTransactedA, hookRegOpenKeyTransactedA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegOpenKeyTransactedA);

	ret = apifRegOpenKeyTransactedA(GetSysKey(hKey), subKey, opts, rsam, key, hTransaction, pParam);

	LOGRET(ret);
	ENDSERIALIZE(szRegOpenKeyTransactedA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegOpenKeyTransactedW(HKEY hKey, LPCWSTR subKey, DWORD opts, REGSAM rsam, HKEY* key, HANDLE hTransaction, PVOID pParam)
{
	if( gCallSyst || gByPassReg )
		return apifRegOpenKeyTransactedW(hKey, subKey, opts, rsam, key, hTransaction, pParam);

//	GetCaller();
//	BEGSERIALIZE(szRegOpenKeyTransactedW, hookRegOpenKeyTransactedW);
//	LOGREG(szRegOpenKeyTransactedW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegOpenKeyTransactedW, hookRegOpenKeyTransactedW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegOpenKeyTransactedW);

	ret = apifRegOpenKeyTransactedW(GetSysKey(hKey), subKey, opts, rsam, key, hTransaction, pParam);

	LOGRET(ret);
	ENDSERIALIZE(szRegOpenKeyTransactedW);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetKeyValueA(HKEY hKey, LPCSTR subKey, LPCSTR value, DWORD type, const LPVOID data, DWORD szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegSetKeyValueA(hKey, subKey, value, type, data, szdata);

//	GetCaller();
//	BEGSERIALIZE(szRegSetKeyValueA, hookRegSetKeyValueA);
//	LOGREG(szRegSetKeyValueA, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegSetKeyValueA, hookRegSetKeyValueA, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegSetKeyValueA);

	ret = apifRegSetKeyValueA(GetSysKey(hKey), subKey, value, type, data, szdata);

	LOGRET(ret);
	ENDSERIALIZE(szRegSetKeyValueA);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookRegSetKeyValueW(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD type, const LPVOID data, DWORD szdata)
{
	if( gCallSyst || gByPassReg )
		return apifRegSetKeyValueW(hKey, subKey, value, type, data, szdata);

//	GetCaller();
//	BEGSERIALIZE(szRegSetKeyValueW, hookRegSetKeyValueW);
//	LOGREG(szRegSetKeyValueW, hKey, subKey, false);
//	LogCaller();
	RegHookBeg(szRegSetKeyValueW, hookRegSetKeyValueW, hKey, subKey);

	LONG  ret  = ERROR_SUCCESS;
	DWORD hash = REGDISCVMOD(0, hKey, subKey, szRegSetKeyValueW);

	ret = apifRegSetKeyValueW(GetSysKey(hKey), subKey, value, type, data, szdata);

	LOGRET(ret);
	ENDSERIALIZE(szRegSetKeyValueW);
	return ret;
}

#endif // _TGTVista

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

// Code for the system registry and file system usage discovery functionality
// of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dsc
{

#ifdef DISCOVER
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------

#ifdef USELOCK
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
CritSect gDiscovery;
bool     gHasChild = false;

// ----------------------------------------------------------------------------
inline void Lock()
{
	gDiscovery.Lock();
}

// ----------------------------------------------------------------------------
inline void Unlock()
{
	gDiscovery.Unlock();
}
#else

#define Lock()
#define Unlock()

#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class captkey
{
public:
	DWORD   hash;   // hashed key

	BYTE    type;   // 0=registry, 1=file system, 2=create process
	BYTE    action; // 0=create,   1=access,      2=modify, 3=delete
	astring path;   // the object's path as passed (could be relative, wildcard, ...)
	astring func;   // the api function called
	astring call;   // the module that called the api function
	astring valnam; // value name, if any - empty if key (registry only)

	size_t  hasher()
	{
		return ((size_t)type << 24) + ((size_t)action << 16) +
			str::tcshash(call.c_str()) + str::tcshash(func.c_str()) +
			str::tcshash(path.c_str()) + str::tcshash(valnam.c_str());
	}

	bool operator ==(const captkey& p) const
	{
		if( hash != p.hash ) return false;

		return  type   == p.type   &&
				action == p.action &&
			   (_stricmp(call.c_str(),   p.call.c_str())   == 0) &&
			   (_stricmp(func.c_str(),   p.func.c_str())   == 0) &&
			   (_stricmp(path.c_str(),   p.path.c_str())   == 0) &&
			   (_stricmp(valnam.c_str(), p.valnam.c_str()) == 0);
	}

	bool operator < (const captkey& p) const
	{
		if( hash  != p.hash )   return hash < p.hash;
		if( type   < p.type )   return true;
		if( type   > p.type )   return false;
		if( action < p.action ) return true;
		if( action > p.action ) return false;
		int ret;
		if( ret = _stricmp(call.c_str(),   p.call.c_str()) )   return ret < 0;
		if( ret = _stricmp(func.c_str(),   p.func.c_str()) )   return ret < 0;
		if( ret = _stricmp(path.c_str(),   p.path.c_str()) )   return ret < 0;
		if( ret = _stricmp(valnam.c_str(), p.valnam.c_str()) ) return ret < 0;
		return false;
	}
};

class capture
{
public:
	DWORD   number; // time-of-insert sequence indicator
	bool    redir;  // true if was subsequently redirected
	astring full;   // the full path of object's path as passed (filesystem only)
	BYTE    valtyp; // value type (registry only)
	astring valbef; // value before modify was made, if any (registry only)
	astring valaft; // value before modify was made, if any (registry only)
};

typedef std::map<captkey, capture>                  captures;
typedef std::map<captkey, capture>::iterator        captureIt;
typedef std::map<captkey, capture>::const_iterator ccaptureIt;
typedef std::map<captkey, capture>::value_type      captureVT;
typedef std::pair<captureIt, bool>                  captureIns;

captures gCaptures;
astring  gHKCR, gHKCU, gHKCC;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init()
{
	if( gPipeData.discovery == 1 )
	{
		gPipeData.redirMisc  = true;
		gPipeData.redirMSI   = false;
		gPipeData.redirReg   = true;
		gPipeData.redirWFS   = true;
		gPipeData.memReg     = 0;
		gPipeData.filReg     = false;
		gPipeData.drawIcon   = true;
		gPipeData.drawFrame  = true;
		gPipeData.flashDisc  = true;
		gPipeData.iconDisc   = true;
//		gPipeData.suspended  = false;
		gPipeData.frameInner = RGB( 32, 32, 32);
		gPipeData.frameOuter = RGB(255, 32, 32);
	}

	if( gPipeData.discovery && gPipeData.jobIni[0] )
	{
		CreateDirHierarchy(gPipeData.jobIni, NULL);

#ifdef _JPEANSI
		if( gLogRunInfo && gLogRunPathA.size() )
			Stat(1, 0, gDiscoveryPathA.c_str(), gLogRunPathA.c_str());
		else
			Stat(1, 0, gDiscoveryPathA.c_str());
#else
		if( gLogRunInfo && gLogRunPathW.size() )
			Stat(1, 0, gDiscoveryPathW.c_str(), gLogRunPathW.c_str());
		else
			Stat(1, 0, gDiscoveryPathW.c_str());
#endif
	}
}

// ----------------------------------------------------------------------------
inline void Load(DWORD pid)
{
	Stat(0, pid);
}

// ----------------------------------------------------------------------------
inline void Exec()
{
	Stat(2);
}

// ----------------------------------------------------------------------------
inline void Exit()
{
	Stat(3);
}

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void Stat(LPCSTR sect, LPCSTR key, LPCSTR str)
{
	const int   ntrys = 4;
	const DWORD sleep = 500;
	int         itry  = ntrys;

	if( *gPipeData.jobIni && sect && *sect && key && *key && str && *str )
	{
		while( itry-- )
		{
			if( WritePrivateProfileStringA(sect, key, str, gPipeData.jobIni) ) break;
			Sleep(sleep);
		}
	}
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void Stat(LPCWSTR sect, LPCWSTR key, LPCWSTR str)
{
	const int   ntrys = 4;
	const DWORD sleep = 500;
	int         itry  = ntrys;

	if( *gPipeData.jobIni && sect && *sect && key && *key && str && *str )
	{
		while( itry-- )
		{
			if( WritePrivateProfileStringW(sect, key, str, gPipeData.jobIni) ) break;
			Sleep(sleep);
		}
	}
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void AbsPathToRelPath(LPCSTR fpath, LPCSTR ipath, LPSTR rpath)
{
	CHAR   dpath[MAXPATH], dir[_MAX_DIR];
	_splitpath(ipath, dpath, dir, NULL, NULL);

	strcat(dpath, dir);
	size_t lpath = strlen(dpath);

	if( strlen(fpath) > lpath && _strnicmp(fpath, dpath, lpath) == 0 )
	{
		strcpy(rpath, ".\\");
		strcat(rpath, fpath+lpath);
	}
	else
		strcpy(rpath, fpath);
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void AbsPathToRelPath(LPCWSTR fpath, LPCWSTR ipath, LPWSTR rpath)
{
	WCHAR  dpath[MAXPATH], dir[_MAX_DIR];
	_wsplitpath(ipath, dpath, dir, NULL, NULL);

	wcscat(dpath, dir);
	size_t lpath = wcslen(dpath);

	if( wcslen(fpath) > lpath && _wcsnicmp(fpath, dpath, lpath) == 0 )
	{
		wcscpy(rpath, L".\\");
		wcscat(rpath, fpath+lpath);
	}
	else
		wcscpy(rpath, fpath);
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void Stat(int stat, DWORD pid, LPCSTR dpath, LPCSTR lpath)
{
	if( !gPipeData.discovery || !gPipeData.jobIni[0] ) return;

	LPCSTR tckn;
	CHAR   sect[1024], stts[16], tcks[16];

	DWORD  spid = pid ? pid : GetCurrentProcessId();
	DWORD  tick = GetTickCount();

	switch( stat )
	{
	case 0:  tckn = "Load";  break;
	case 1:  tckn = "Init";  break;
	case 2:  tckn = "Start"; break;
	case 3:  tckn = "Stop";  break;
	default: tckn = "?";     break;
	}

	ULARGE_INTEGER dt = { gDiscovTim.dwLowDateTime, gDiscovTim.dwHighDateTime };

	_itoa  (stat, stts,  10);
	sprintf(sect, "PID=%lu-%I64u", spid, dt.QuadPart);
	sprintf(tcks, "%lu", tick);

	ByPassDrvBeg();
	ByPassWFSBeg();

	if( stat < 2 )
	{
		CHAR nbr[16];
		Stat(sect, "Job", _ultoa(gPipeData.jobPID, nbr, 10));
	}

	Stat(sect, "Stat", stts);
	Stat(sect,  tckn,  tcks);

	if( dpath && *dpath )
	{
		CHAR rpath[MAXPATH];
		AbsPathToRelPath(dpath, gPipeData.jobIni, rpath);
		Stat(sect, "Discovery", rpath);
	}
	else
		Stat(sect, "Discovery", dpath);

	if( lpath && *lpath )
	{
		CHAR rpath[MAXPATH];
		AbsPathToRelPath(lpath, gPipeData.jobIni, rpath);
		Stat(sect, "Log", rpath);
	}
	else
		Stat(sect, "Log", lpath);

	ByPassWFSEnd();
	ByPassDrvEnd();
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void Stat(int stat, DWORD pid, LPCWSTR dpath, LPCWSTR lpath)
{
	if( !gPipeData.discovery || !gPipeData.jobIni[0] ) return;

	LPCWSTR tckn;
	WCHAR   sect[1024], stts[16], tcks[16];

	DWORD  spid = pid ? pid : GetCurrentProcessId();
	DWORD  tick = GetTickCount();

	switch( stat )
	{
	case 0:  tckn = L"Load";  break;
	case 1:  tckn = L"Init";  break;
	case 2:  tckn = L"Start"; break;
	case 3:  tckn = L"Stop";  break;
	default: tckn = L"?";     break;
	}

	ULARGE_INTEGER dt = { gDiscovTim.dwLowDateTime, gDiscovTim.dwHighDateTime };

	_itow   (stat, stts,   10);
	swprintf(sect, L"PID=%lu-%I64u", spid, dt.QuadPart);
	swprintf(tcks, L"%lu", tick);

	ByPassDrvBeg();
	ByPassWFSBeg();

	if( stat < 2 )
	{
		WCHAR nbr[16];
		Stat (sect, L"Job", _ultow(gPipeData.jobPID, nbr, 10));
	}

	Stat(sect, L"Stat", stts);
	Stat(sect,   tckn,  tcks);

	if( dpath && *dpath )
	{
		WCHAR rpath[MAXPATH];
		AbsPathToRelPath(dpath, gPipeData.jobIni, rpath);
		Stat(sect, L"Discovery", rpath);
	}
	else
		Stat(sect, L"Discovery", dpath);

	if( lpath && *lpath )
	{
		WCHAR rpath[MAXPATH];
		AbsPathToRelPath(lpath, gPipeData.jobIni, rpath);
		Stat(sect, L"Log", rpath);
	}
	else
		Stat(sect, L"Log", lpath);

	ByPassWFSEnd();
	ByPassDrvEnd();
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD LogUse(DWORD hash, LPCSTR _path, LPCSTR _func, BYTE type, BYTE action, bool redir, BYTE valtyp, LPCSTR valnam, CONST BYTE* valval, DWORD valsiz, bool before, bool ansi)
{
	DWORD   ret  = 0;
	bool    good = _path && *_path;
	LPCSTR  path = good  ?   _path : "<null>";
	captkey key;
	capture cap;

	key.type   = type;
	key.action = action;
	key.path   = path;
	key.func   = _func && *_func ? _func : "<unknown>";
#ifdef _MODBUILD
	key.call   = (char*)gsCaller;
#else
	key.call   = (char*)0;
#endif
	key.hash   = hash ? hash : key.hasher();

	ret        = key.hash;

	if( key.call.empty() )
		key.call = "<unknown>";

	cap.redir  = false;
	cap.valtyp = valtyp;

	if( type )
	{
		CHAR full[MAXPATH];

		if( !good || ((path[0] == '\\' && path[1] == '\\') || path[1] == ':') )
			strcpy(full, path);
		else
		{
			LPSTR file;
			ByPassDrvBeg();
			ByPassWFSBeg();
			GetFullPathNameA(path, SIZEOF(full), full, &file);
			ByPassWFSEnd();
			ByPassDrvEnd();
		}

		ByPassDrvBeg();
		ByPassWFSBeg();
		GetLongPathNameA(full, full, SIZEOF(full));
		ByPassWFSEnd();
		ByPassDrvEnd();

		cap.full = full;
	}

	if( valnam )
		key.valnam = valnam;

	if( valval && valsiz )
	{
		CHAR hex[] = "00";
		bool a     = ansi && (valtyp == REG_SZ || valtyp == REG_EXPAND_SZ || valtyp == REG_MULTI_SZ);

		if( before )
		{
			for( DWORD c = 0; c < valsiz; c++ )
			{
				if( c ) cap.valbef += ",";
				cap.valbef += BtoHA(valval[c], hex);
				if( a ) cap.valbef += ",00";
			}
		}
		else
		{
			for( DWORD c = 0; c < valsiz; c++ )
			{
				if( c ) cap.valaft += ",";
				cap.valaft += BtoHA(valval[c], hex);
				if( a ) cap.valaft += ",00";
			}
		}
	}

	Lock();

	captureIns p   = gCaptures.insert(captureVT(key, cap));
	captureIt  fit = p.first;

	if( p.second )
	{
		fit->second.number = gCaptures.size();
	}
	else
	{
		if( redir )             fit->second.redir  = redir;
		if( cap.valaft.size() ) fit->second.valaft = cap.valaft;
	}

	Unlock();

	return ret;
}

// ----------------------------------------------------------------------------
DWORD LogUse(DWORD hash, LPCWSTR _path, LPCSTR _func, BYTE type, BYTE action, bool redir, BYTE valtyp, LPCWSTR valnam, CONST BYTE* valval, DWORD valsiz, bool before)
{
	DWORD ret = 0;

	if( _path && *_path )
	{
		astring apath =          WCharToChar(_path);
//		astring apath =          WCharToChar(_path, apath);
		astring avaln = valnam ? WCharToChar(valnam) : "";
//		astring avaln = valnam ? WCharToChar(valnam, avaln) : "";

		ret = LogUse(hash, apath.c_str(), _func, type, action, redir, valtyp,
					 avaln.size() ? avaln.c_str() : NULL,
					 valval, valsiz, before, false);
	}

	return ret;
}

// ----------------------------------------------------------------------------
void SetHasChild()
{
	gHasChild = true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void KeyPath(LPCSTR path, BYTE type)
{
	switch( type )
	{
	case 0: gHKCR = path; break;
	case 1: gHKCU = path; break;
	case 2: gHKCC = path; break;
	}
}

// ----------------------------------------------------------------------------
void KeyPath(LPCWSTR path, BYTE type)
{
	if( path )
	{
		astring apath = WCharToChar(path);
//		astring apath = WCharToChar(path, apath);
		KeyPath(apath.c_str(), type);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void DumpLog()
{
	while( gUseHooks && gPipeData.discovery ) // while loop so we can easily break out when needed
	{
		CHAR nbr[16], profile[MAX_PATH];

		LOGMIS("*************************" DLLNAMEA "::ProcessDetach - before discovery output      *************************", (LPCSTR)NULL, false);

		strcpy(profile, gDiscoveryPathA.c_str());

		ByPassDrvBeg();
		ByPassWFSBeg();

		FILE* file = NULL;

		while( (file = fopen(profile, "w")) == NULL )
		{
			CHAR    msg[1024];
			sprintf(msg, "Cannot access discovery mode output file:\n\n%s.\n\n"
						 "If you have corrected the problem, select OK, otherwise Cancel.",
						 profile);
			UINT    cmd = MessageBoxA(NULL, msg, DLLNAMEA " Runtime Message",
									  MB_OKCANCEL | MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
			if( cmd == IDCANCEL )
				break;
		}

		ByPassWFSEnd();
		ByPassDrvEnd();

		if( !file ) break;

		LPCSTR    jpedll = DLLNAMEA ".dll";
		astring   line;
		astringsA lines;

		ByPassDrvBeg();
		ByPassWFSBeg();

		Lock(); // need this since we're no longer unhooking

		lines.push_back("[RegKey]");

		line = "HKEY_CLASSES_ROOT="   + gHKCR; lines.push_back(line);
		line = "HKEY_CURRENT_USER="   + gHKCU; lines.push_back(line);
		line = "HKEY_CURRENT_CONFIG=" + gHKCC; lines.push_back(line);
		lines.push_back("");

		wfs::csysFolderIt sbIt = wfs::gsysFolders.begin(), seIt = wfs::gsysFolders.end(), sIt;

		lines.push_back("[SpecialFoldersLong]");

		for( sIt = sbIt; sIt != seIt; ++sIt )
		{
			line = astring(_itoa(sIt->number, nbr, 10)) + "=" + sIt->longPathA;
			lines.push_back(line);
		}

		lines.push_back("");
		lines.push_back("[SpecialFoldersShort]");

		for( sIt = sbIt; sIt != seIt; ++sIt )
		{
			line = astring(_itoa(sIt->number, nbr, 10)) + "=" + sIt->shrtPathA;
			lines.push_back(line);
		}

		lines.push_back("");

		CHAR fnm[MAX_PATH], ext[_MAX_EXT];
		_splitpath(gaexePath, NULL, NULL, fnm, ext);
		strcat(fnm, ext);

		astring    path;
		int        c, i, l, t;
		ccaptureIt cbIt    =    gCaptures.begin(),    ceIt = gCaptures.end(), cIt;
		astringsA               flist[3],  llist[3],  rlist[3], wlist[3],  clist[3],  olist[3],  mlist[3],  dlist[3],  plist[3];
		astringsA* lists[] = {  flist,     llist,     rlist,    wlist,     clist,     olist,     mlist,     dlist,     plist  };
		LPCSTR     lsecs[] = { "Funcs",   "Modules", "Redirs", "Warns",   "Create",  "Open",    "Modify",  "Delete",  "Paths" };
		LPCTSTR    tsecs[] = { "Reg",     "WFS",     "Prc" };

		c = 0;
		for( cIt = cbIt; cIt != ceIt; ++cIt )
		{
			c++;
			t    = cIt->first.type;
			path = cIt->first.path;

			flist[t].push_back(cIt->first.func);
			llist[t].push_back(cIt->first.call);

			if( cIt->first.action != 1 ) // only changes logged for redirs & warns
			{
				if( cIt->second.redir )  // redirs - changes for possible optimizations
					rlist[t].push_back(path);
				else                     // warns  - changes let through to the system
					wlist[t].push_back(_itoa(c, nbr, 10));
			}

			if( cIt->first.action == 0 ) clist[t].push_back(path); // create
			if( cIt->first.action == 1 ) olist[t].push_back(path); // open
			if( cIt->first.action == 2 ) mlist[t].push_back(path); // modify
			if( cIt->first.action == 3 ) dlist[t].push_back(path); // delete

			plist[t].push_back(path);
		}

		for( l = 0; l < SIZEOF(lsecs); l++ )
		{
			for( t = 0; t < SIZEOF(tsecs); t++ )
			{
				std::sort  (lists[l][t].begin(), lists[l][t].end(), str::astringLess);
				astringAIt  end = 
				std::unique(lists[l][t].begin(), lists[l][t].end(), str::astringEqual);

				line = astring("[") + tsecs[t] + lsecs[l] + "]";
				lines.push_back(line);

				if( &lists[l][t] == &llist[t] )
				{
					line = astring("*=") + fnm;
					lines.push_back(line);
				}

				i = 0;
				for( astringAIt iIt = lists[l][t].begin(); iIt != end; ++iIt )
				{
					line = astring(_itoa(i, nbr, 10)) + "=" + *iIt;
					lines.push_back(line);
					i++;
				}

				lines.push_back("");
			}
		}

		c = 0;
		for( cIt = cbIt; cIt != ceIt; ++cIt )
		{
			line = astring ("[")       + _itoa(++c, nbr, 10) + "]";
			lines.push_back(line);

			line = astring ("seq#=")   + _itoa((int)cIt->second.number, nbr, 10);
			lines.push_back(line);

			line = astring ("path=")   + cIt->first.path;
			lines.push_back(line);

			if( cIt->second.full.size() )
			{
			line = astring ("full=")   + cIt->second.full;
			lines.push_back(line);
			}

			line = astring ("func=")   + cIt->first.func;
			lines.push_back(line);

			line = astring ("call=")   + cIt->first.call;
			lines.push_back(line);

			line = astring ("type=")   + _itoa((int)cIt->first.type,   nbr, 10);
			lines.push_back(line);

			line = astring ("action=") + _itoa((int)cIt->first.action, nbr, 10);
			lines.push_back(line);

			line = astring ("redir=")  + (cIt->second.redir ? "1" : "0");
			lines.push_back(line);

			if( cIt->second.valtyp )
			{
			line = astring ("valtyp=") + _itoa((int)cIt->second.valtyp, nbr, 10);
			lines.push_back(line);
			}

			if( cIt->first.valnam.size() )
			{
			line = astring ("valnam=") + cIt->first.valnam;
			lines.push_back(line);
			}

			if( cIt->second.valbef.size() )
			{
			line = astring ("valbef=") + cIt->second.valbef;
			lines.push_back(line);
			}

			if( cIt->second.valaft.size() )
			{
			line = astring ("valaft=") + cIt->second.valaft;
			lines.push_back(line);
			}

			lines.push_back("");
		}

		Unlock(); // need this since we're no longer unhooking

		for( astringAIt it = lines.begin(); it != lines.end(); ++it )
		{
			line = *it + "\n";
			fputs(line.c_str(), file);
		}

		fclose(file);

		ByPassWFSEnd();
		ByPassDrvEnd();

		if( !gHasChild )
		{
			HANDLE hDone = OpenEventA(EVENT_MODIFY_STATE, FALSE, DLLNAMEA "Disc");

			if( hDone )
			{
				LOGMIS("***** Setting \"Discovery Done\" event to signaled", (LPCSTR)NULL, false);

				SetEvent(hDone);
				ext::CloseHandle(hDone);
			}
		}

		LOGMIS("*************************" DLLNAMEA "::ProcessDetach - after  discovery output      *************************", (LPCSTR)NULL, false);
		break;
	}
}

#endif // DISCOVER

} // namespace dsc

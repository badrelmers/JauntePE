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

// 5th-level support functions (in-memory functions)

#ifdef INMEMREG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class memRegID
{
public:
	bool operator==(const memRegID& p) const
	{
/*#ifdef _LOGBUILD
		astring amsg;
		wstring wmsg;
		CHAR    nbr1[16], nbr2[16];
		amsg =  astring("MemRegID::operator==: hash=") + _ultoa(hash, nbr1, 10) + ", p.hash=" + _ultoa(p.hash, nbr2, 10);
		LOGREG (amsg.c_str(), NULL, (LPCSTR) NULL, true);
		amsg =  "  aname=" + aname +  ", p.aname=" + p.aname;
		LOGREG (amsg.c_str(), NULL, (LPCSTR) NULL, true);
		wmsg = L"  wname=" + wname + L", p.wname=" + p.wname;
		LOGREG (wmsg.c_str(), NULL, (LPCWSTR)NULL, true);
#endif*/
		if( hash != p.hash ) return false;
		if( aname.size() && p.aname.size() )
		{
			if( aname.size() != p.aname.size() ) return false;
			return _stricmp(aname.c_str(), p.aname.c_str()) == 0;
		}
		if( wname.size() != p.wname.size() ) return false;
		return _wcsicmp(wname.c_str(), p.wname.c_str()) == 0;
	}

	bool operator< (const memRegID& p) const
	{
/*#ifdef _LOGBUILD
		astring amsg;
		wstring wmsg;
		CHAR    nbr1[16], nbr2[16];
		amsg =  astring("MemRegID::operator< : hash=") + _ultoa(hash, nbr1, 10) + ", p.hash=" + _ultoa(p.hash, nbr2, 10);
		LOGREG (amsg.c_str(), NULL, (LPCSTR) NULL, true);
		amsg =  "  aname=" + aname +  ", p.aname=" + p.aname;
		LOGREG (amsg.c_str(), NULL, (LPCSTR) NULL, true);
		wmsg = L"  wname=" + wname + L", p.wname=" + p.wname;
		LOGREG (wmsg.c_str(), NULL, (LPCWSTR)NULL, true);
#endif*/
		if( hash != p.hash ) return hash < p.hash;
		if( aname.size() && p.aname.size() ) return _stricmp(aname.c_str(), p.aname.c_str()) <  0;
		return _wcsicmp(wname.c_str(), p.wname.c_str()) <  0;
	}

	DWORD   hash; // hashed key
	astring aname;
	wstring wname;
};

typedef const memRegID cmemRegID;

class memRegVal
{
public:
	 memRegVal()
	 {
		 type = REG_NONE;
#ifdef REGDBASE
		 offs = 0;
#endif
		 clear();
	 }

	~memRegVal()
	{
		clear();
	}

	size_t size () const { return val.size(); }
	void   clear()       { val.clear(); }

	void set(const BYTE* data, size_t size)
	{
//		clear();
		val.resize(size);

		if( data && size )
		{
//			val.resize(size);

			for( size_t c = 0; c < size; c++ )
				val[c] = data[c];
		}
	}

	void str(const char* astr, size_t size)
	{
//		clear();
		val.resize(size*2);

		if( astr && size )
		{
//			val.resize(size*2);

			const BYTE* data = (const BYTE*)astr;

			for( size_t c = 0, v = 0; c < size; c++ )
			{
				val[v++] = data[c];
				val[v++] = 0;
			}
		}
	}

	void get(BYTE* data, size_t size, int mult) const
	{
		if( size > val.size() )
			size = val.size();

		for( size_t c = 0; c < size; c++ )
			data[c] = val[c*mult];
	}

	const std::vector<BYTE>& get() const { return val; }

	bool dif(const BYTE* data, size_t size, int mult) const
	{
		bool   dif  = false;
		size_t v    = 0;

		while( size > 0 )
		{
			if( data[v] != val[v*mult] )
			{
				dif = true;
				break;
			}

			size--;
			v++;
		}

		return dif;
	}

	BYTE  type;
#ifdef REGDBASE
	DWORD offs; // val's file store byte offset location (offset to val's size store)
#endif

private:
	std::vector<BYTE> val;
};

typedef const memRegVal                                cmemRegVal;
typedef std::map <memRegID, memRegVal>                  memRegVals;
typedef std::map <memRegID, memRegVal>::iterator        memRegValIt;
typedef std::map <memRegID, memRegVal>::const_iterator cmemRegValIt;
typedef std::map <memRegID, memRegVal>::value_type      memRegValVT;
typedef std::pair<memRegValIt, bool>                    memRegValP;

class memRegKey
{
public:
	 memRegKey()
	 {
		 temp = chgd = false;
#ifdef REGDBASE
		 offs = 0;
#endif
	 }

	bool       temp;
	bool       chgd;
#ifdef REGDBASE
	DWORD      offs; // key's file store byte offset location (offset to key name's size store)
#endif
	memRegVals vals;
};

typedef const memRegKey                               cmemRegKey;
typedef std::map<memRegID, memRegKey>                  memRegKeys;
typedef std::map<memRegID, memRegKey>::iterator        memRegKeyIt;
typedef std::map<memRegID, memRegKey>::const_iterator cmemRegKeyIt;
typedef std::map<memRegID, memRegKey>::value_type      memRegKeyVT;

class memRegistry : public memRegKeys
{
public:
#ifdef REGDBASE
	memRegistry()
	{
		file   = NULL;
		dbase  = false; // default to end-of-process updating only
		dbsize = 0;
	}

	void  DBase (bool  share) { dbase  = share; }
	bool  DBase () const      { return dbase;   }

	void  DBSize(DWORD size)  { dbsize = size;  }
	DWORD DBSize() const      { return dbsize;  }
#endif

	void Reserve(size_t n)
	{
		memRegID  id;
		memRegKey mk;
		iterator  itb, ite, it;

		for( size_t i = 0; i < n; i++ )
		{
			it = insert(memRegKeyVT(id, mk)).first;

			if( i == 0 )   itb = it;
			if( i == n-1 ) ite = it;
		}

		erase(itb, ite);
	}

//#ifdef REGDBASE
	void Init(LPCWSTR path)
	{
		wstring muxName = L"JPEPortaReg.<" + str::wcsb2f(path) + L">.lock";
		lockFile.Create(muxName.c_str());
	}

	void DeInit()
	{
		lockFile.Destroy();
	}

#ifdef REGDBASE
	bool Open(LPCWSTR path)
	{
		Lock();
		LockFile();

		bool ret = (file = CreateFileW(path, GENERIC_READ | GENERIC_WRITE,
									   FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING,
									   FILE_ATTRIBUTE_NORMAL | FILE_FLAG_RANDOM_ACCESS,
									   0)) != INVALID_HANDLE_VALUE;
		if( ret )
			dbsize = GetFileSize(file, NULL);

		UnlockFile();
		Unlock();

		return ret;
	}

	void Close()
	{
		Lock();
		LockFile();

		CloseHandle(file);
		file   = NULL;
		dbsize = 0;

		UnlockFile();
		Unlock();
	}

	HANDLE File() const { return file; }

private:
	HANDLE file;
	bool   dbase; // true if wanting updates immediately read from and written to disk
	DWORD  dbsize;
#endif

#ifdef USELOCK
public:
	inline void Lock  ()     { lock.Lock();   }
	inline void Unlock()     { lock.Unlock(); }
	inline void LockFile  () { lockFile.Lock();   }
	inline void UnlockFile() { lockFile.Unlock(); }

private:
	utl::CritSect lock;
	utl::Mutex    lockFile;
#else
public:
	inline void Lock  ()     {}
	inline void Unlock()     {}
	inline void LockFile  () {}
	inline void UnlockFile() {}
#endif
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef REGDBASE
bool MemRegSyncUp();
bool MemRegCheckBinaryVal(memRegValIt& vit, bool update);
void MemRegWriteBinaryHdr(bool open1st);
void MemRegWriteBinaryKey(memRegKeyIt& kit, bool remove);
void MemRegWriteBinaryVal(cmemRegID&   kid, memRegValIt& vit, DWORD prevSize, bool remove);
#endif

memRegistry gMemKeys;
bool        gMemKeysMapd = false;
bool        gMemKeysChgd = false;
bool        gMemKeysSave = false;

inline void LockMemReg  () { gMemKeys.Lock();   }
inline void UnlockMemReg() { gMemKeys.Unlock(); }

inline void LockMemRegFile  () { gMemKeys.LockFile();   }
inline void UnlockMemRegFile() { gMemKeys.UnlockFile(); }

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
memRegKeyIt MemRegGetKeyIt(castring& key)
{
	memRegID   id;
	id.hash  = str::tcshash(key.c_str());
	id.aname = key;
#ifdef _LOGBUILD
	CHAR    nbr[16];
	astring msg = astring("MemRegGetKeyIt: hash=") + _ultoa(id.hash, nbr, 10) + " ";
	LOGREG (msg.c_str(), NULL, key.c_str(), true);
#endif
	return     gMemKeys.find(id);
}

// ----------------------------------------------------------------------------
memRegKeyIt MemRegGetKeyIt(cwstring& key)
{
	memRegID   id;
	id.hash  = str::tcshash(key.c_str());
	id.wname = key;
#ifdef _LOGBUILD
	WCHAR   nbr[16];
	wstring msg = wstring(L"MemRegGetKeyIt: hash=") + _ultow(id.hash, nbr, 10) + L" ";
	LOGREG (msg.c_str(), NULL, key.c_str(), true);
#endif
	return     gMemKeys.find(id);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
memRegValIt MemRegGetValIt(memRegKeyIt& sit, castring& key)
{
	memRegID   id;
	id.hash  = str::tcshash(key.c_str());
	id.aname = key;
	return     sit->second.vals.find(id);
}

// ----------------------------------------------------------------------------
memRegValIt MemRegGetValIt(memRegKeyIt& sit, cwstring& key)
{
	memRegID   id;
	id.hash  = str::tcshash(key.c_str());
	id.wname = key;
	return     sit->second.vals.find(id);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline bool MemRegHasKey(castring& key)
{
	bool    ret = MemRegGetKeyIt(key) != gMemKeys.end();
#ifdef _LOGBUILD
	CHAR    nbr[16];
	astring msg = astring("MemRegHasKey: hash=") + _ultoa(str::tcshash(key.c_str()), nbr, 10) + (ret ? ", found" : ", not found");
	LOGREG (msg.c_str(), NULL, key.c_str(), true);
#endif
	return  ret;
}

// ----------------------------------------------------------------------------
inline bool MemRegHasKey(cwstring& key)
{
	bool    ret = MemRegGetKeyIt(key) != gMemKeys.end();
#ifdef _LOGBUILD
	WCHAR   nbr[16];
	wstring msg = wstring(L"MemRegHasKey: hash=") + _ultow(str::tcshash(key.c_str()), nbr, 10) + (ret ? L", found" : L", not found");
	LOGREG (msg.c_str(), NULL, key.c_str(), true);
#endif
	return  ret;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegHasVal(castring& key, castring& val)
{
	memRegKeyIt sit = MemRegGetKeyIt(key);
	bool        ret = sit != gMemKeys.end();

	if( ret )
	{
		cmemRegValIt vit = MemRegGetValIt(sit, val);
		ret              = vit != sit->second.vals.end();
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool MemRegHasVal(cwstring& key, cwstring& val)
{
	memRegKeyIt sit = MemRegGetKeyIt(key);
	bool        ret = sit != gMemKeys.end();

	if( ret )
	{
		cmemRegValIt vit = MemRegGetValIt(sit, val);
		ret              = vit != sit->second.vals.end();
	}

	return ret;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegHasKeyVals(castring& key)
{
	memRegKeyIt sit = MemRegGetKeyIt(key);
	bool        ret = sit != gMemKeys.end() && sit->second.vals.size() > 0;
	return      ret;
}

// ----------------------------------------------------------------------------
bool MemRegHasKeyVals(cwstring& key)
{
	memRegKeyIt sit = MemRegGetKeyIt(key);
	bool        ret = sit != gMemKeys.end() && sit->second.vals.size() > 0;
	return      ret;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
memRegKeyIt MemRegAddKey(castring& key, bool temp, bool chgd)
{
	memRegID  id;
	memRegKey mk;

	id.hash  = str::tcshash(key.c_str());
	id.aname = key;
	id.wname = CharToWChar(key);
//	id.wname = CharToWChar(key, id.wname);
	mk.temp  = temp;
	mk.chgd  = chgd && !mk.temp;
	mk.vals.clear();

	gMemKeysChgd |= mk.chgd;

#ifdef _LOGBUILD
	CHAR    nbr[16];
	astring msg = astring("MemRegAddKey: hash=") + _ultoa(id.hash, nbr, 10) + " ";
	LOGREG (msg.c_str(), NULL, key.c_str(), true);
#endif

	memRegKeyIt ret = gMemKeys.insert(memRegKeyVT(id, mk)).first;

#ifdef REGDBASE
	if( mk.chgd && gMemKeys.DBase() && ret != gMemKeys.end() )
		MemRegWriteBinaryKey(ret, false);
#endif

	return ret;
}

// ----------------------------------------------------------------------------
memRegKeyIt MemRegAddKey(cwstring& key, bool temp, bool chgd)
{
	memRegID  id;
	memRegKey mk;

	id.hash  = str::tcshash(key.c_str());
	id.aname = WCharToChar(key);
//	id.aname = WCharToChar(key, id.aname);
	id.wname = key;
	mk.temp  = temp;
	mk.chgd  = chgd && !mk.temp;
	mk.vals.clear();

	gMemKeysChgd |= mk.chgd;

#ifdef _LOGBUILD
	WCHAR   nbr[16];
	wstring msg = wstring(L"MemRegAddKey: hash=") + _ultow(id.hash, nbr, 10) + L" ";
	LOGREG (msg.c_str(), NULL, key.c_str(), true);
#endif

	memRegKeyIt ret = gMemKeys.insert(memRegKeyVT(id, mk)).first;

#ifdef REGDBASE
	if( mk.chgd && gMemKeys.DBase() && ret != gMemKeys.end() )
		MemRegWriteBinaryKey(ret, false);
#endif

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
memRegValIt MemRegAddVal(memRegKeyIt& sit, castring& name, BYTE type, BYTE* val, int size, bool store)
{
	memRegID  id;
	memRegVal mv;

//	id.hash  =  str::tcshash(name.c_str());
	id.aname =  name;
	id.wname =  CharToWChar(name);
//	id.wname =  CharToWChar(name, id.wname);
	id.hash  =  str::tcshash(id.wname.c_str());
	mv.type  =  type;
	mv.set(val, size);

	sit->second.chgd |= !sit->second.temp;
	gMemKeysChgd     |=  sit->second.chgd;

	memRegValIt ret   =  sit->second.vals.insert(memRegValVT(id, mv)).first;

#ifdef REGDBASE
	if( store && gMemKeys.DBase() && ret != sit->second.vals.end() )
		MemRegWriteBinaryVal(sit->first, ret, size, false);
#endif

	return ret;
}

// ----------------------------------------------------------------------------
memRegValIt MemRegAddVal(memRegKeyIt& sit, cwstring& name, BYTE type, BYTE* val, int size, bool store)
{
	memRegID  id;
	memRegVal mv;

	id.hash  =  str::tcshash(name.c_str());
	id.aname =  WCharToChar(name);
//	id.aname =  WCharToChar(name, id.aname);
	id.wname =  name;
	mv.type  =  type;
	mv.set(val, size);

	sit->second.chgd |= !sit->second.temp;
	gMemKeysChgd     |=  sit->second.chgd;

	memRegValIt ret   =  sit->second.vals.insert(memRegValVT(id, mv)).first;

#ifdef REGDBASE
	if( store && gMemKeys.DBase() && ret != sit->second.vals.end() )
		MemRegWriteBinaryVal(sit->first, ret, size, false);
#endif

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegDelKey(castring& key)
{
	bool        upd = false;
	memRegKeyIt sit = MemRegGetKeyIt(key);

	if( sit != gMemKeys.end() )
	{
		upd               = !sit->second.temp;
		sit->second.chgd |=  upd;
		gMemKeysChgd     |=  sit->second.chgd;
		gMemKeys.erase(sit);

#ifdef REGDBASE
		if( upd && gMemKeys.DBase() )
			MemRegWriteBinaryKey(sit, true);
#endif
	}

	return upd;
}

// ----------------------------------------------------------------------------
bool MemRegDelKey(cwstring& key)
{
	bool        upd = false;
	memRegKeyIt sit = MemRegGetKeyIt(key);

	if( sit != gMemKeys.end() )
	{
		upd               = !sit->second.temp;
		sit->second.chgd |=  upd;
		gMemKeysChgd     |=  sit->second.chgd;
		gMemKeys.erase(sit);

#ifdef REGDBASE
		if( upd && gMemKeys.DBase() )
			MemRegWriteBinaryKey(sit, true);
#endif
	}

	return upd;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegDelVal(castring& key, castring& val)
{
	bool        upd = false;
	memRegKeyIt sit = MemRegGetKeyIt(key);

	if( sit != gMemKeys.end() )
	{
		memRegValIt vit = MemRegGetValIt(sit, val);

		if( vit != sit->second.vals.end() )
		{
			upd               = !sit->second.temp;
			sit->second.chgd |=  upd;
			gMemKeysChgd     |=  sit->second.chgd;
			sit->second.vals.erase(vit);

#ifdef REGDBASE
			if( upd && gMemKeys.DBase() )
				MemRegWriteBinaryVal(sit->first, vit, 0, true);
#endif
		}
	}

	return upd;
}

// ----------------------------------------------------------------------------
bool MemRegDelVal(cwstring& key, cwstring& val)
{
	bool        upd = false;
	memRegKeyIt sit = MemRegGetKeyIt(key);

	if( sit != gMemKeys.end() )
	{
		memRegValIt vit = MemRegGetValIt(sit, val);

		if( vit != sit->second.vals.end() )
		{
			upd               = !sit->second.temp;
			sit->second.chgd |=  upd;
			gMemKeysChgd     |=  sit->second.chgd;
			sit->second.vals.erase(vit);

#ifdef REGDBASE
			if( upd && gMemKeys.DBase() )
				MemRegWriteBinaryVal(sit->first, vit, 0, true);
#endif
		}
	}

	return upd;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//wstrings MemRegGetKeys()
//bool MemRegGetKeys(wstringsS& ret)
bool MemRegGetKeys(wstringsA& ret)
{
//	wstrings    ret;
	ret.clear();
//	ret.resize(gMemKeys.size());
	ret.reserve(gMemKeys.size());
	memRegKeyIt beg = gMemKeys.begin();
	memRegKeyIt end = gMemKeys.end();

	for( memRegKeyIt sit = beg; sit != end; ++sit )
	{
		ret.push_back(sit->first.wname);
//		ret.insert(sit->first.wname);
	}

//	return ret;
	return ret.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//wstrings MemRegGetKeyVals(cwstring& key, cwstring& def)
//bool MemRegGetKeyVals(cwstring& key, cwstring& def, wstringsS& ret)
bool MemRegGetKeyVals(cwstring& key, wstringsA& ret)
{
//	wstrings ret;
	ret.clear();

	memRegKeyIt sit = MemRegGetKeyIt(key);

	if( sit != gMemKeys.end() )
	{
		memRegValIt beg = sit->second.vals.begin();
		memRegValIt end = sit->second.vals.end();

//		ret.resize(sit->second.vals.size());
		ret.reserve(sit->second.vals.size());

		for( memRegValIt vit = beg; vit != end; ++vit )
		{
//			if( vit->first.name == L"@" )
//			{
//				bool str =  vit->second.type   == REG_SZ || vit->second.type == REG_EXPAND_SZ || vit->second.type == MULTI_SZ;
//				if(  str && vit->second.size() <  3 ) continue;
//				if( !str && vit->second.size() == 0 ) continue;
//			}

			if( vit->first.wname != REG_CLASSNMSZW )
			{
#ifdef REGDBASE
				if( !gMemKeys.DBase() ||
					(gMemKeys.DBase() && vit->second.offs && MemRegCheckBinaryVal(vit, false)) )
				{
#endif
				LOGREG("MemRegGetKeyVals: adding to return array", NULL, vit->first.wname.c_str(), true);
				ret.push_back(vit->first.wname);
#ifdef REGDBASE
				}
#endif
			}

//			ret.insert(vit->first.wname);
		}
	}

/*	if( !ret.size() )
	{
		ret.push_back(def);
//		ret.insert(def);
	}*/

	return ret.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegGetVal(castring& key, castring& val, BYTE* data, DWORD* size, DWORD* type, LONG& ret)
{
	memRegKeyIt sit = MemRegGetKeyIt(key);
	if( sit == gMemKeys.end() )         return false;

	memRegValIt vit = MemRegGetValIt(sit, val);
	if( vit == sit->second.vals.end() ) return false;

#ifdef REGDBASE
	if( gMemKeys.DBase() && (!vit->second.offs || !MemRegCheckBinaryVal(vit, true)) )
		return false;
#endif

	ret = ERROR_SUCCESS;

	if(   type )
		 *type = vit->second.type;

	DWORD vsiz = (DWORD)vit->second.size();
	bool  strt =  vit->second.type == REG_SZ       || vit->second.type == REG_EXPAND_SZ;
	bool  str  =  vit->second.type == REG_MULTI_SZ || strt;
	DWORD mult =  str  ?  2 : 1;
	if(   str )   vsiz /= 2;

#ifdef WFSPLUGIN
	bool    tokn = strt && gRegTokens == 2 && gPipeData.redirWFS && TokensRegKey(key, val);
	BYTE*   ipth = NULL;
	astring opth;

	if( tokn && size )
	{
		ipth = new BYTE[vsiz+MAXPATH];
		vit->second.get(ipth, vsiz, mult);
		opth = DeTokenizeRegVal(key, val, (LPSTR)ipth, *size, vsiz+MAXPATH, vsiz);
	}
#endif

	if( size )
	{
		if( data )
		{
			if( *size )
			{
				DWORD loop = min(*size, vsiz);
#ifdef WFSPLUGIN
//				if( tokn )
				if( tokn && opth.size() )
					memcpy(data, opth.c_str(), loop);
				else
#endif
				vit->second.get(data, loop, mult);
			}

			if( *size < vsiz )
				ret   = ERROR_MORE_DATA;
		}

		*size = vsiz;
	}

#ifdef WFSPLUGIN
	if( ipth ) delete [] ipth;
#endif

	return true;
}

// ----------------------------------------------------------------------------
bool MemRegGetVal(cwstring& key, cwstring& val, BYTE* data, DWORD* size, DWORD* type, LONG& ret)
{
	memRegKeyIt sit = MemRegGetKeyIt(key);
	if( sit == gMemKeys.end() )         return false;

	memRegValIt vit = MemRegGetValIt(sit, val);
	if( vit == sit->second.vals.end() ) return false;

#ifdef REGDBASE
	if( gMemKeys.DBase() && (!vit->second.offs || !MemRegCheckBinaryVal(vit, true)) )
		return false;
#endif

	ret = ERROR_SUCCESS;

	if(   type )
		 *type =  vit->second.type;

	DWORD vsiz = (DWORD)vit->second.size();
	bool  strt =  vit->second.type == REG_SZ || vit->second.type == REG_EXPAND_SZ;

#ifdef WFSPLUGIN
	bool    tokn = strt && gRegTokens == 2 && gPipeData.redirWFS && TokensRegKey(key, val);
	BYTE*   ipth = NULL;
	wstring opth;

	if( tokn && size )
	{
		ipth = new BYTE[vsiz+MAXPATH*2];
		vit->second.get(ipth, vsiz, 1);
		opth = DeTokenizeRegVal(key, val, (LPWSTR)ipth, *size, vsiz+MAXPATH*2, vsiz);
	}
#endif

	if( size )
	{
		if( data )
		{
			if( *size )
			{
				DWORD loop = min(*size, vsiz);
#ifdef WFSPLUGIN
//				if( tokn )
				if( tokn && opth.size() )
					memcpy(data, opth.c_str(), loop);
				else
#endif
					vit->second.get(data, loop, 1);
			}

			if( *size < vsiz )
				ret   = ERROR_MORE_DATA;
		}

		*size = vsiz;
	}

#ifdef WFSPLUGIN
	if( ipth ) delete [] ipth;
#endif

	return true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegSetVal(castring& key, castring& val, const BYTE* data, DWORD size, DWORD type)
{
	bool        upd = true;
	memRegKeyIt sit = MemRegGetKeyIt(key);

	if( sit != gMemKeys.end() )
	{
		memRegKey&  sdat = sit->second;
		memRegValIt vit  = MemRegGetValIt(sit, val);

		if( vit == sdat.vals.end() )
			vit  = MemRegAddVal(sit, val, REG_NONE, NULL, 0, false);

		if( vit != sdat.vals.end() )
		{
			memRegVal& vdat  =  vit->second;
			DWORD      vsiz  = (DWORD)vdat.size();
			bool       str   =  vdat.type == REG_SZ || vdat.type == REG_EXPAND_SZ || vdat.type == REG_MULTI_SZ;
			if( str )  vsiz /=  2;

			if( (type == vdat.type) && (size == vsiz) )
			{
				upd = vdat.dif(data, size, str ? 2 : 1);
			}

			if( upd )
			{
				str       = type == REG_SZ || type == REG_EXPAND_SZ || type == REG_MULTI_SZ;
				vdat.type = (BYTE)type;

				if( str ) vdat.str((LPCSTR)data, size);
				else      vdat.set(data, size);
#ifdef REGDBASE
				if( gMemKeys.DBase() )
					MemRegWriteBinaryVal(sit->first, vit, vsiz, false);
#endif
			}
		}

		upd           = upd && !sdat.temp;
		sdat.chgd    |= upd;
		gMemKeysChgd |= sdat.chgd;
	}

	return upd;
}

// ----------------------------------------------------------------------------
bool MemRegSetVal(cwstring& key, cwstring& val, const BYTE* data, DWORD size, DWORD type)
{
	bool        upd = true;
	memRegKeyIt sit = MemRegGetKeyIt(key);

	if( sit != gMemKeys.end() )
	{
		memRegKey&  sdat = sit->second;
		memRegValIt vit  = MemRegGetValIt(sit, val);

		if( vit == sdat.vals.end() )
			vit  = MemRegAddVal(sit, val, REG_NONE, NULL, 0, false);

		if( vit != sdat.vals.end() )
		{
			memRegVal& vdat =  vit->second;
#ifdef REGDBASE
			DWORD      vsiz = (DWORD)vdat.size();
#endif
			if( (type == vdat.type) && (size == vdat.size()) )
			{
				upd = vdat.dif(data, size, 1);
			}

			if( upd )
			{
				vdat.type = (BYTE)type;
				vdat.set(data, size);
#ifdef REGDBASE
				if( gMemKeys.DBase() )
					MemRegWriteBinaryVal(sit->first, vit, vsiz, false);
#endif
			}
		}

		upd           = upd && !sdat.temp;
		sdat.chgd    |= upd;
		gMemKeysChgd |= sdat.chgd;
	}

	return upd;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef WFSPLUGIN
wstring MemRegGetStr(cmemRegKeyIt& sit, cmemRegValIt& vit, bool name, bool token)
#else
wstring MemRegGetStr(cmemRegKeyIt& sit, cmemRegValIt& vit, bool name)
#endif
{
	WCHAR   typ[] = L"hex(0):";
	WCHAR   hex[] = L"00";
	wstring ret;

	if( name )
		ret = vit->first.wname + L"=";

	_snwprintf(typ, SIZEOF(typ), L"hex(%1.1x):", (int)vit->second.type);
	ret += typ;

	BYTE*  tokd = NULL;
	size_t s    = vit->second.size();

#ifdef WFSPLUGIN
	if( token )
	{
		DWORD size = (DWORD)s;
		BYTE* data =  new BYTE[s];
		vit->second.get(data, s, 1);
		tokd       =  TokenizeRegVal(sit->first.wname, vit->first.wname, data, size);
		s          =  size;
		delete []  data;
	}

	if( tokd )
	{
		for( size_t c = 0; c < s; c++ )
		{
			if( c )
			ret += L",";
			ret += BtoHW(tokd[c], hex);
		}

		delete [] tokd;
	}
	else
#endif
	{
		const std::vector<BYTE>& bytes = vit->second.get();

		for( size_t c = 0; c < s; c++ )
		{
			if( c )
			ret += L",";
			ret += BtoHW(bytes.at(c), hex);
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
utl::bfile* MemRegOpen(LPCSTR mapname, bool regmap, bool write)
{
	LOGTOINI("***** MemRegOpen: entry", true);

	utl::bfile* prf = NULL;

	if( regmap )
	{
		prf = (utl::bfile*)new utl::mfile;

		if( !prf->open(mapname, true, write) )
		{
			LOGTOINI("MemRegLoad: ***** FAILED TO OPEN .REG MEMORY FILE *****", true);
			LOGTOINI(mapname, true);
			LOGTOINI("MemRegLoad: *******************************************", true);
			prf->close();
			delete prf;
			prf = NULL;
		}
	}
	else
	{
		prf = (utl::bfile*)new utl::ffile;

		if( !prf->open(GetPrfW(), true, write) )
		{
			LOGTOINI("MemRegLoad: ***** FAILED TO OPEN .REG DRIVE FILE *****", true);
			LOGTOINI(GetPrfW(), true);
			LOGTOINI("MemRegLoad: ******************************************", true);
			prf->close();
			delete prf;
			prf = NULL;
		}
	}

	LOGTOINI("***** MemRegOpen: exit", true);

	return prf;
}

// ----------------------------------------------------------------------------
void MemRegLoadKeys(const astringsA& lines);
void MemRegLoadTokens(memRegKeyIt& mkIt, memRegID& id, memRegVal& mv, size_t len);

#ifndef REGMAPWRT
// ----------------------------------------------------------------------------
bool MemRegLoadText(LPCSTR mapname, bool regmap)
{
	LOGTOINI("***** MemRegLoadText: entry", true);

	LockMemRegFile();

	utl::bfile* prf = MemRegOpen(mapname, regmap, false);
	if(        !prf )
	{
		UnlockMemRegFile();
		return false;
	}

	const int max = 65535;
	BYTE*     buf = new BYTE[max];
	CHAR*     d   = (CHAR*)buf;
	const int l   = max/sizeof(CHAR);
	size_t    bn;
	astringsA lines;

	while( prf->gets(d, l) )
	{
		bn = strlen(d);

		while( bn )
		{
			if( d[bn-1] > ' ' ) break;
			bn--;
		}

		d[bn] = '\0';

		lines.push_back(d);
	}

	delete [] buf;
	prf->close();
	delete prf;

	MemRegLoadKeys(lines);
	UnlockMemRegFile();

	LOGTOINI("***** MemRegLoadText: exit", true);

	return true;
}
#endif

// ----------------------------------------------------------------------------
bool MemRegLoadBinary(LPCSTR mapname, bool regmap)
{
	LOGTOINI("***** MemRegLoadBinary: entry", true);

	LockMemRegFile();

	utl::bfile* prf = MemRegOpen(mapname, regmap, false);
	if(        !prf )
	{
		UnlockMemRegFile();
		return false;
	}

	const int   max    = 65535;
	BYTE        sechdr = 0xFF;
	BYTE*       buf    = new BYTE[max];
#ifdef REGDBASE
	bool        ignore;
	DWORD       offset;
#endif
	int         len;
	bool        temp;
	BYTE        filhdr[4];
	BYTE        md5sum[16];
	BYTE        type;
	memRegKeyIt mkIt;
	memRegValP  mvp;
	memRegVal   mv;
	memRegID    id;
	wstring     s;

	LockMemReg();
	gMemKeys.clear();
	gMemKeys.Reserve(32);

	prf->read(filhdr, sizeof(filhdr));
	prf->read(md5sum, sizeof(md5sum));

	bool jpever0 = filhdr[3] == 0;

	while( prf->read(&type, 1) )
	{
#ifdef REGDBASE
		offset = prf->curpos() -  1;
		ignore = (type & 0xF0) == 0xE0;

		if( ignore )
		{
			type = type &  0x0F;
			type = type == 0x0F ? 0xFF : type;
		}
#endif
		prf->read(&len, 4);   // length of name (in bytes)
		prf->read(buf,  len); // name

		buf[len]   = 0;
		buf[len+1] = 0; // in case it's a unicode string

		if( jpever0 )
			s    =  CharToWChar((LPCSTR)buf); // ver 0 binary names are ansi
		else
			s    = (LPCWSTR)buf;              // ver 1 binary names are unicode

		if( type == sechdr )
		{
#ifdef REGDBASE
			if( !ignore )
			{
#endif
			if( jpever0 )
				s=  s.substr(1,  s.size()-2);
			temp =  TmpDotRegKey(s);
			mkIt =  MemRegAddKey(s, temp, false);

#ifdef REGDBASE
			if( mkIt != gMemKeys.end() )
				mkIt->second.offs = offset; // save file offset to the section's type

			}
#endif
		}
		else
		{
			prf->read(&len, 4);   // length of data
			prf->read(buf,  len); // data

#ifdef REGDBASE
			if( !ignore )
			{
#endif
			id.wname = s;
			id.aname = WCharToChar(s);
			id.hash  = str::tcshash(id.wname.c_str());
			mv.type  = type;

			mv.set(buf, len);

			MemRegLoadTokens(mkIt, id, mv, len);

			mvp      = mkIt->second.vals.insert(memRegValVT(id, mv));

#ifdef REGDBASE
			if( mvp.first != mkIt->second.vals.end() )
				mvp.first->second.offs = offset; // save file offset to the value's type

			}
#endif
		}
	}

	UnlockMemReg();

	delete [] buf;
	prf->close();
	delete prf;

	UnlockMemRegFile();

#ifdef REGDBASE
	if( gMemKeys.DBase() )
		return gMemKeys.Open(GetPrfW());
#endif

	LOGTOINI("***** MemRegLoadBinary: exit", true);

	return true;
}

#ifndef REGMAPWRT
// ----------------------------------------------------------------------------
void MemRegLoadKeys(const astringsA& lines)
{
	LOGTOINI("***** MemRegLoadKeys: entry", true);

	LPCSTR      c;
	memRegID    id;
	memRegVal   mv;
	memRegKeyIt mkIt;
	astring     sect = "";
	BYTE*       data = (BYTE*)malloc(1);
	size_t      size,  eqsn, n, dtsz = 1;
	bool        temp;

	LockMemReg();
	gMemKeys.clear();
	gMemKeys.Reserve(32);

	castringAIt begl = lines.begin();
	castringAIt endl = lines.end();

	for( castringAIt it = begl; it != endl; ++it )
	{
		size = it->size();

		if( size )
		{
			if( size > 2 && it->at(0) == '[' && it->at(size-1) == ']' )
			{
				sect = it->substr(1, size-2);
				temp = TmpDotRegKey(sect);
				mkIt = MemRegAddKey(sect, temp, false);
			}
			else
			{
				eqsn = it->rfind("=");

				if( eqsn > 0 && eqsn != astring::npos )
				{
					id.aname = it->substr(0, eqsn);
					id.wname = CharToWChar(id.aname);
//					id.wname = CharToWChar(id.aname, id.wname);
					id.hash  = str::tcshash(id.aname.c_str());
					mv.type  = HtoNA(it->c_str() + eqsn + 5);
					c        =       it->c_str() + eqsn + 8;
					n        =       it->size()  - eqsn - 8;
					n        = (n+1)/3;

					if( n > 0 )
					{
						if( n > dtsz )
						{
							data = (BYTE*)realloc(data, n);
							dtsz =  n;
						}

						HtoBA (c, data, (int)n);
						mv.set(data, n);
					}
					else
						mv.set(data, 0);

					MemRegLoadTokens(mkIt, id, mv, n);
					mkIt->second.vals.insert(memRegValVT(id, mv));
				}
			}
		}
	}

	UnlockMemReg();
	free(data);

	LOGTOINI("***** MemRegLoadKeys: exit", true);
}
#endif

// ----------------------------------------------------------------------------
bool MemRegLoadMap(LPCSTR name, bool& binary)
{
	LOGTOINI("MemRegLoadMap: ***** LOOKING FOR MEMORY-MAPPED .REG FILE *****", true);
	LOGTOINI(name, true);
	LOGTOINI("MemRegLoadMap: ***********************************************", true);

	binary         = false;
	bool   ret     = false;
	HANDLE hRegMap = name && *name ? OpenFileMappingA(FILE_MAP_READ, FALSE, name) : NULL;

	if( hRegMap )
	{
		LOGTOINI("MemRegLoadMap: ***** OPENED MAPPING OF MEMORY-MAPPED .REG FILE *****", true);

		LPCSTR pData = (LPCSTR)ext::MapViewOfFile(hRegMap, FILE_MAP_READ, 0, 0, 0);

		if( pData )
		{
			LOGTOINI("MemRegLoadMap: ***** MAPPED VIEW OF MEMORY-MAPPED .REG FILE *****", true);

			gMemKeysMapd = true;

//			if( *(pData+4) == 'J' && *(pData+5) == 'P' && *(pData+6) == 'E' && *(pData+7) == '\0' )
			if( *(pData+4) == 'J' && *(pData+5) == 'P' && *(pData+6) == 'E' &&
				*(pData+7) >=  0  && *(pData+7) <=  9 )
			{
				LOGTOINI("MemRegLoadMap: ***** BINARY MEMORY-MAPPED .REG FILE *****", true);
				binary = true;
				ret    = true;
			}

			LPCSTR hdr = "Windows Registry Editor Version 5.00\x0d\x0a\x0d\x0a";

			if( _strnicmp(pData+4, hdr, SIZEOF(hdr)) == 0 )
			{
				LOGTOINI("MemRegLoadMap: ***** TEXT MEMORY-MAPPED .REG FILE *****", true);
				binary = false;
				ret    = true;
			}

			#ifdef _MSC_VER
			ext::UnmapViewOfFile(pData);
			#else
			ext::UnmapViewOfFile((LPVOID)pData);
			#endif
		}
		#ifdef _LOGBUILD
		else
		{
			LOGTOINI("MemRegLoadMap: ***** FAILED TO MAP VIEW OF MEMORY-MAPPED .REG FILE *****", true);
		}
		#endif

		ext::CloseHandle(hRegMap);
	}
	#ifdef _LOGBUILD
	else
	{
		LOGTOINI("MemRegLoadMap: ***** FAILED TO OPEN MAPPING OF MEMORY-MAPPED .REG FILE *****", true);
	}
	#endif

	return ret;
}

// ----------------------------------------------------------------------------
void MemRegLoadTokens(memRegKeyIt& mkIt, memRegID& id, memRegVal& mv, size_t len)
{
	LOGTOINI("***** MemRegLoadTokens: entry", true);
#ifdef WFSPLUGIN
	LOGTOINI("***** MemRegLoadTokens: before tokenization check", true);

	bool strt = mv.type == REG_SZ || mv.type == REG_EXPAND_SZ;
	bool tokn = strt && gRegTokens == 1 && gPipeData.redirWFS && TokensRegKey(mkIt->first.aname, id.aname);

	LOGTOINI("***** MemRegLoadTokens: after  tokenization check", true);

	if( tokn )
	{
		LOGTOINI("***** MemRegLoadTokens: before detokenizing", true);

		len           /=  2;
		DWORD     size = (DWORD)len;
		BYTE*     ipth =  new BYTE[len+MAXPATH];
		mv.get   (ipth,   len, 2);
		astring   opth =  DeTokenizeRegVal(mkIt->first.aname, id.aname, (LPSTR)ipth, (DWORD)(len*2), (DWORD)(len+MAXPATH), size);
//		mv.str   (opth.c_str(), size);
		if( opth.size() )
		mv.str   (opth.c_str(), size);
		delete [] ipth;

		LOGTOINI("***** MemRegLoadTokens: after  detokenizing", true);
	}
#endif
	LOGTOINI("***** MemRegLoadTokens: exit", true);
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegUnloadBinary(FILE* file, const wstrings& lines);
void MemRegUnloadBinaryWrite(FILE* file, BYTE& type, const wstring& wname, const wstring& whexval);

// ----------------------------------------------------------------------------
bool MemRegUnload()
{
	if( !gMemKeysChgd && !gMemKeysSave ) return true;

	FILE* file = NULL;

//	if( (file =   fopen(GetPrfA(),  "wb")) == NULL )
	if( (file = _wfopen(GetPrfW(), L"wb")) == NULL )
	{
		LOGTOINI("MemRegUnload: ***** FAILED TO OPEN .REG FILE *****", true);
		LOGTOINI(GetPrfA(), true);
		LOGTOINI("MemRegUnload: ************************************", true);
		return false;
	}

	wstring  line;
	wstrings lines;

	lines.push_back(L"Windows Registry Editor Version 5.00");
	lines.push_back(L"");

	LockMemReg();

	cmemRegKeyIt begs = gMemKeys.begin();
	cmemRegKeyIt ends = gMemKeys.end();
#ifdef WFSPLUGIN
	bool         toks = gRegTokens == 1 && gPipeData.redirWFS, tokn;
#endif

	for( cmemRegKeyIt sit = begs; sit != ends; ++sit )
	{
		if( sit->first.wname.empty() ) continue; // temp fix for [] output - will mask bug

		line = L"[" + sit->first.wname + L"]";
		lines.push_back(line);

		cmemRegValIt begv = sit->second.vals.begin();
		cmemRegValIt endv = sit->second.vals.end();

		for( cmemRegValIt vit = begv; vit != endv; ++vit )
		{
#ifdef WFSPLUGIN
			tokn = toks && (vit->second.type == REG_SZ || vit->second.type == REG_EXPAND_SZ) && TokensRegKey(sit->first.aname, vit->first.aname);
			line = MemRegGetStr(sit, vit, true, tokn);
#else
			line = MemRegGetStr(sit, vit, true);
#endif
			lines.push_back(line);
		}
	}

	UnlockMemReg();

	if( gPipeData.memReg == 3 || gPipeData.memReg == 5 )
		MemRegUnloadBinary(file, lines);
	else
	{
		cwstringIt begl = lines.begin();
		cwstringIt endl = lines.end();

		for( cwstringIt lit = begl; lit != endl; ++lit )
		{
			astring line = WCharToChar(*lit);
//			astring line = WCharToChar(*lit, line);
			fwrite (line.c_str(), line.size(), 1, file);
			fwrite ("\x0d\x0a", 2, 1, file);
		}
	}

	fflush(file);
	fclose(file);

	return true;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//bool MemRegUnloadBinary(HANDLE file, const wstrings& lines);
void MemRegUnloadBinaryWrite(HANDLE file, BYTE& type, const wstring& wname, const wstring& whexval);

// ----------------------------------------------------------------------------
bool MemRegUnload()
{
	if( !gMemKeysChgd && !gMemKeysSave ) return true;

	wchar_t pid[64];
//	FILE*   file = NULL;
	HANDLE  file = NULL;
	wstring prfp = GetPrfW();
	wstring tmp1 = prfp + L"." + _ultow(GetCurrentProcessId(), pid, 10);
	wstring tmp2 = prfp + L".bak";
//	bool    bino = gPipeData.memReg == 3 || gPipeData.memReg == 5;

//	if( (file = _wfopen(tmpp.c_str(), L"wb")) == NULL )
//	if( (file = _wfopen(prfp.c_str(), L"wb")) == NULL )
	if( (file = CreateFileW(tmp1.c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, 0)) == INVALID_HANDLE_VALUE )
	{
		LOGTOINI("MemRegUnload: ***** FAILED TO OPEN .REG FILE *****", true);
		LOGTOINI(GetPrfA(), true);
		LOGTOINI("MemRegUnload: ************************************", true);
		return false;
	}

	DWORD    writ;
	astring  aline;
	wstring  wline;
//	wstrings wlines;
	astring  eol = "\x0d\x0a";

	BYTE     md5sum[16];
	LPCSTR   filhdr = "JPE";
	BYTE     sechdr = 0xFF;
	BYTE     keyhdr = REG_NONE;
	wstring  nul    = L"";

	if( bino )
	{
//		lines.push_back(L"Windows Registry Editor Version 5.00");
//		lines.push_back(L"");

		ZeroMemory(md5sum, sizeof(md5sum));

//		fwrite(filhdr, strlen(filhdr)+1, 1, file);
//		fwrite(md5sum, sizeof(md5sum),   1, file);
		WriteFile(file, filhdr, strlen(filhdr)+1, &writ, 0);
		WriteFile(file, md5sum, sizeof(md5sum),   &writ, 0);
	}
	else
	{
		aline = "Windows Registry Editor Version 5.00\x0d\x0a\x0d\x0a";
//		fwrite(aline.c_str(), aline.size(), 1, file);
		WriteFile(file, aline.c_str(), aline.size(), &writ, 0);
	}

	LockMemReg();

	cmemRegKeyIt begs = gMemKeys.begin();
	cmemRegKeyIt ends = gMemKeys.end();
#ifdef WFSPLUGIN
	bool         toks = gRegTokens == 1 && gPipeData.redirWFS, tokn;
#endif

	for( cmemRegKeyIt sit = begs; sit != ends; ++sit )
	{
		if( sit->first.wname.empty() ) continue; // temp fix for [] output - will mask bug

		wline = L"[" + sit->first.wname + L"]";

		if( bino )
		{
//			wlines.push_back(wline);
			MemRegUnloadBinaryWrite(file, sechdr, wline, nul);
		}
		else
		{
			aline = WCharToChar(wline);
//			fwrite(aline.c_str(), aline.size(), 1, file);
//			fwrite("\x0d\x0a", 2, 1, file);
			WriteFile(file, aline.c_str(), aline.size(), &writ, 0);
			WriteFile(file, eol.c_str(),   eol.size(),   &writ, 0);
		}

		cmemRegValIt begv = sit->second.vals.begin();
		cmemRegValIt endv = sit->second.vals.end();

		for( cmemRegValIt vit = begv; vit != endv; ++vit )
		{
#ifdef WFSPLUGIN
			tokn  = toks && (vit->second.type == REG_SZ || vit->second.type == REG_EXPAND_SZ) && TokensRegKey(sit->first.aname, vit->first.aname);
			wline = MemRegGetStr(sit, vit, true, tokn);
#else
			wline = MemRegGetStr(sit, vit, true);
#endif
			if( bino )
			{
//				wlines.push_back(wline);

				int     eqsn = wline.rfind(L"=");
				wstring key  = wline.substr(0, eqsn);
				wstring typ  = wline.substr(eqsn+5, 1);
				wstring val  = wline.substr(eqsn+8);

				if( key.size() && typ.size() && val.size() )
				{
					keyhdr = _wtoi(typ.c_str());
					MemRegUnloadBinaryWrite(file, keyhdr, key, val);
				}
			}
			else
			{
				aline = WCharToChar(wline);
//				fwrite(aline.c_str(), aline.size(), 1, file);
//				fwrite("\x0d\x0a", 2, 1, file);
				WriteFile(file, aline.c_str(), aline.size(), &writ, 0);
				WriteFile(file, eol.c_str(),   eol.size(),   &writ, 0);
			}
		}
	}

	UnlockMemReg();

//	if( bino )
//		MemRegUnloadBinary(file, wlines);

//	fflush(file);
//	fclose(file);

	CloseHandle(file);
	MoveFileW  (prfp.c_str(), tmp2.c_str());
	MoveFileW  (tmp1.c_str(), prfp.c_str());
	DeleteFileW(tmp2.c_str());

//	ReplaceFileW(prfp.c_str(), tmpp.c_str(), NULL, REPLACEFILE_WRITE_THROUGH, 0, 0);

	return true;
}*/
/*
// ----------------------------------------------------------------------------
//bool MemRegUnloadBinary(FILE* file, const wstrings& lines)
bool MemRegUnloadBinary(HANDLE file, const wstrings& lines)
{
	DWORD   writ;
	BYTE    md5sum[16];
	LPCSTR  filhdr = "JPE";
	BYTE    sechdr = 0xFF;
	BYTE    keyhdr = REG_NONE;
	wstring nul    = L"";

	ZeroMemory(md5sum, sizeof(md5sum));

//	fwrite(filhdr, strlen(filhdr)+1, 1, file);
//	fwrite(md5sum, sizeof(md5sum),   1, file);
	WriteFile(file, filhdr, strlen(filhdr)+1, &writ, 0);
	WriteFile(file, md5sum, sizeof(md5sum),   &writ, 0);

	cwstringIt begl = lines.begin();
	cwstringIt endl = lines.end();

	for( cwstringIt it = begl; it != endl; ++it )
	{
		int size = it->size();
		int eqsn = it->rfind(L"=");

		if( size )
		{
			if( size > 2 && it->at(0) == L'[' && it->at(size-1) == L']' )
			{
				MemRegUnloadBinaryWrite(file, sechdr, *it, nul);
			}
			else if( eqsn > 0 && eqsn != astring::npos )
			{
				wstring key = it->substr(0, eqsn);
				wstring typ = it->substr(eqsn+5, 1);
				wstring val = it->substr(eqsn+8);

				if( key.size() && typ.size() && val.size() )
				{
					keyhdr = _wtoi(typ.c_str());
					MemRegUnloadBinaryWrite(file, keyhdr, key, val);
				}
			}
		}
	}

	return true;
}*/
/*
// ----------------------------------------------------------------------------
//void MemRegUnloadBinaryWrite(FILE* file, BYTE& type, const wstring& wname, const wstring& whexval)
void MemRegUnloadBinaryWrite(HANDLE file, BYTE& type, const wstring& wname, const wstring& whexval)
{
	DWORD   writ;
	astring aname   = WCharToChar(wname);
//	astring aname   = WCharToChar(wname, aname);
	LPCSTR  namep   = aname.c_str();
	int     namelen = aname.size();

	if( namelen )
	{
//		fwrite(&type,    1,       1, file);
//		fwrite(&namelen, 4,       1, file);
//		fwrite(namep,    namelen, 1, file);
		WriteFile(file, &type,    1,       &writ, 0);
		WriteFile(file, &namelen, 4,       &writ, 0);
		WriteFile(file, namep,    namelen, &writ, 0);
	}

	astring ahexval   = WCharToChar(whexval);
//	astring ahexval   = WCharToChar(whexval, ahexval);
	LPCSTR  hexvalp   = ahexval.c_str();
	int     hexvallen = ahexval.size();

	if( hexvallen )
	{
		BYTE* val = new BYTE[hexvallen/3+1];
		int   num = 0;
		int   hex = 0;

		while( hex < hexvallen )
		{
			val[num] = HtoBA(hexvalp+hex);
			hex += 3;
			num++;
		}

//		fwrite(&num, 4,   1, file);
//		fwrite(val,  num, 1, file);
		WriteFile(file, &num, 4,   &writ, 0);
		WriteFile(file, val,  num, &writ, 0);

		delete [] val;
	}
}*/

#ifndef REGMAPWRT
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MemRegUnloadBinaryWrite(HANDLE file, const BYTE& type, const wstring& wname, const wstring& whexval);
void MemRegUnloadBinaryWrite(HANDLE file, const BYTE& type, const wstring& wname, cmemRegValIt* regvalIt);

// ----------------------------------------------------------------------------
bool MemRegUnload(bool closeOnly)
{
#ifdef REGDBASE
	if( gMemKeys.DBase() )
	{
		gMemKeys.Close();

		if( closeOnly )
			return true;
	}
	else
#endif
	if( !gMemKeysChgd && !gMemKeysSave )
		return true;

	wchar_t pid[64];
	HANDLE  hprf = NULL;
	HANDLE  file = NULL;
	wstring prfp = GetPrfW();
	wstring tmp1 = prfp + L"." + _ultow(GetCurrentProcessId(), pid, 10);
	wstring tmp2 = prfp + L".bak";
	DWORD   attr = GetFileAttributesW(prfp.c_str());
	DWORD   atro = FILE_ATTRIBUTE_READONLY;

	if( attr != 0xFFFFFFFF && ((attr & atro) == atro) ) return true;

	LockMemRegFile();

	if( (hprf = CreateFileW(prfp.c_str(), GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0)) == INVALID_HANDLE_VALUE )
	{
		UnlockMemRegFile();
		return true; // something else is also using the reg file so leave it alone
	}

	MemRegSyncUp();

	if( (file = CreateFileW(tmp1.c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, 0)) == INVALID_HANDLE_VALUE )
	{
		LOGTOINI("MemRegUnload: ***** FAILED TO OPEN .REG FILE *****", true);
		LOGTOINI(GetPrfA(), true);
		LOGTOINI("MemRegUnload: ************************************", true);
		CloseHandle(hprf);
		UnlockMemRegFile();
		return false;
	}

	DWORD   writ;
	wstring wline;
//	astring eol = "\x0d\x0a";

	BYTE    md5sum[16];
	BYTE    filhdr[] = { 'J', 'P', 'E', 1 }; // ver 1 names are unicode
	BYTE    sechdr   = 0xFF;
	BYTE    keyhdr   = REG_NONE;
	wstring nul      = L"";

	ZeroMemory(md5sum,       sizeof(md5sum));
	WriteFile (file, filhdr, sizeof(filhdr), &writ, 0);
	WriteFile (file, md5sum, sizeof(md5sum), &writ, 0);

	LockMemReg();

	cmemRegValIt begv,  endv, vit;
	cmemRegKeyIt begs = gMemKeys.begin();
	cmemRegKeyIt ends = gMemKeys.end();
#ifdef WFSPLUGIN
	size_t       eqsn;
	wstring      key,   typ,  val;
	bool         toks = gRegTokens == 1 && gPipeData.redirWFS, tokn;
#endif

	for( cmemRegKeyIt sit = begs; sit != ends; ++sit )
	{
		if( sit->first.wname.empty() ) continue; // temp fix for [] output - will mask bug
		if( sit->second.temp )         continue; // don't dump temporary keys or its values

		MemRegUnloadBinaryWrite(file, sechdr, sit->first.wname, nul);

		begv  = sit->second.vals.begin();
		endv  = sit->second.vals.end();

		for( vit = begv; vit != endv; ++vit )
		{
#ifdef WFSPLUGIN
			tokn = toks && (vit->second.type == REG_SZ || vit->second.type == REG_EXPAND_SZ) && TokensRegKey(sit->first.wname, vit->first.wname);

			if( tokn )
			{
				wline = MemRegGetStr(sit, vit, true, tokn);
				eqsn  = wline.rfind(L"=");
				key   = wline.substr(0, eqsn);
				typ   = wline.substr(eqsn+5, 1);
				val   = wline.substr(eqsn+8);

				if( key.size() && typ.size() && val.size() )
				{
					keyhdr = _wtoi(typ.c_str());
					MemRegUnloadBinaryWrite(file, keyhdr, key, val);
				}
			}
			else
#endif
			{
				MemRegUnloadBinaryWrite(file, vit->second.type, vit->first.wname, &vit);
			}
		}
	}

	UnlockMemReg();

	CloseHandle(file);
	CloseHandle(hprf);

	MoveFileW  (prfp.c_str(), tmp2.c_str());
	MoveFileW  (tmp1.c_str(), prfp.c_str());
	DeleteFileW(tmp2.c_str());

	UnlockMemRegFile();

#ifdef REGDBASE
	MemRegWriteBinaryHdr(true);
#endif

	return true;
}

// ----------------------------------------------------------------------------
void MemRegUnloadBinaryWrite(HANDLE file, const BYTE& type, const wstring& wname, const wstring& whexval)
{
	DWORD writ;
	DWORD namelen = (DWORD)(wname.size()*sizeof(wchar_t));

	if( namelen )
	{
		WriteFile(file, &type,         1,       &writ, 0);
		WriteFile(file, &namelen,      4,       &writ, 0);
		WriteFile(file, wname.c_str(), namelen, &writ, 0);
	}

	astring ahexval   =  WCharToChar(whexval);
	LPCSTR  hexvalp   =  ahexval.c_str();
	DWORD   hexvallen = (DWORD)ahexval.size();

	if( hexvallen )
	{
		BYTE* val = new BYTE[hexvallen/3+1];
		DWORD num = 0;
		DWORD hex = 0;

		while( hex < hexvallen )
		{
			val[num] = HtoBA(hexvalp+hex);
			hex += 3;
			num++;
		}

		WriteFile(file, &num, 4,   &writ, 0);
		WriteFile(file, val,  num, &writ, 0);

		delete [] val;
	}
}

// ----------------------------------------------------------------------------
void MemRegUnloadBinaryWrite(HANDLE file, const BYTE& type, const wstring& wname, cmemRegValIt* regvalIt)
{
	DWORD writ;
	DWORD namelen = (DWORD)(wname.size()*sizeof(wchar_t));

	if( namelen )
	{
		WriteFile(file, &type,         1,       &writ, 0);
		WriteFile(file, &namelen,      4,       &writ, 0);
		WriteFile(file, wname.c_str(), namelen, &writ, 0);
	}

	if( regvalIt )
	{
		int         num = (int)((*regvalIt)->second.size());
		const BYTE* val = &(*regvalIt)->second.get().front();

//		if( num )
		{
			WriteFile(file, &num, 4,   &writ, 0);
			WriteFile(file, val,  num, &writ, 0);
		}
	}
}
#endif

#ifdef REGMAPWRT
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MemRegUnloadBinaryWrite(utl::bfile* prf, const BYTE& type, const wstring& wname, const wstring& whexval);
void MemRegUnloadBinaryWrite(utl::bfile* prf, const BYTE& type, const wstring& wname, cmemRegValIt* regvalIt);

// ----------------------------------------------------------------------------
bool MemRegUnLoad(LPCSTR mapname, bool regmap, bool binary, bool closeOnly)
{
	LOGTOINI("***** MemRegUnLoad: entry", true);

#ifdef REGDBASE
	if( gMemKeys.DBase() )
	{
		gMemKeys.Close();

		if( closeOnly )
		{
			LOGTOINI("***** MemRegUnLoad: exit - using regdbase so nothing to do", true);
			return true;
		}
	}
	else
#endif
	if( !gMemKeysChgd && !gMemKeysSave )
	{
		LOGTOINI("***** MemRegUnLoad: exit - no changes & no forced save so nothing to do", true);
		return true;
	}

	if( regmap && !binary )
	{
		LOGTOINI("***** MemRegUnLoad: exit - no text shared memory reg unload support", true);
		return false;
	}

	wstring prfp, tmp1, tmp2;

	if( !regmap )
	{
		wchar_t pid[64];
		HANDLE  hprf = NULL;
		HANDLE  file = NULL;
		prfp         = GetPrfW();
		tmp1         = prfp + L"." + _ultow(GetCurrentProcessId(), pid, 10);
		tmp2         = prfp + L".bak";
		DWORD   attr = GetFileAttributesW(prfp.c_str());
		DWORD   atro = FILE_ATTRIBUTE_READONLY;

		if( attr != 0xFFFFFFFF && ((attr & atro) == atro) ) return true;

		LockMemRegFile();

		if( (hprf = CreateFileW(prfp.c_str(), GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0)) == INVALID_HANDLE_VALUE )
		{
			UnlockMemRegFile();
			return true; // something else is also using the reg file so leave it alone
		}
	}

	MemRegSyncUp();

	utl::bfile* prf = MemRegOpen(mapname, regmap, true);
	if(        !prf )
	{
		LOGTOINI("***** MemRegUnLoad: exit - no shared memory or file reg opened", true);
		UnlockMemRegFile();
		return false;
	}

	wstring wline;
//	astring eol = "\x0d\x0a";

	BYTE    md5sum[16];
	BYTE    filhdr[] = { 'J', 'P', 'E', 1 }; // ver 1 names are unicode
	BYTE    sechdr   = 0xFF;
	BYTE    keyhdr   = REG_NONE;
	wstring nul      = L"";

	ZeroMemory(md5sum, sizeof(md5sum));
	prf->write(filhdr, sizeof(filhdr));
	prf->write(md5sum, sizeof(md5sum));

	LockMemReg();

	cmemRegValIt begv,  endv, vit;
	cmemRegKeyIt begs = gMemKeys.begin();
	cmemRegKeyIt ends = gMemKeys.end();
#ifdef WFSPLUGIN
	size_t       eqsn;
	wstring      key,   typ,  val;
	bool         toks = gRegTokens == 1 && gPipeData.redirWFS, tokn;
#endif

	for( cmemRegKeyIt sit = begs; sit != ends; ++sit )
	{
		if( sit->first.wname.empty() ) continue; // temp fix for [] output - will mask bug
		if( sit->second.temp )         continue; // don't dump temporary keys or its values

		MemRegUnloadBinaryWrite(prf, sechdr, sit->first.wname, nul);

		begv = sit->second.vals.begin();
		endv = sit->second.vals.end();

		for( vit = begv; vit != endv; ++vit )
		{
#ifdef WFSPLUGIN
			tokn = toks && (vit->second.type == REG_SZ || vit->second.type == REG_EXPAND_SZ) && TokensRegKey(sit->first.wname, vit->first.wname);

			if( tokn )
			{
				wline = MemRegGetStr(sit, vit, true, tokn);
				eqsn  = wline.rfind(L"=");
				key   = wline.substr(0, eqsn);
				typ   = wline.substr(eqsn+5, 1);
				val   = wline.substr(eqsn+8);

				if( key.size() && typ.size() && val.size() )
				{
					keyhdr = _wtoi(typ.c_str());
					MemRegUnloadBinaryWrite(prf, keyhdr, key, val);
				}
			}
			else
#endif
			{
				MemRegUnloadBinaryWrite(prf, vit->second.type, vit->first.wname, &vit);
			}
		}
	}

	UnlockMemReg();

	if( regmap )
		((utl::mfile*)prf)->updateSize();

	prf->close();
	delete prf;

	if( !regmap )
	{
		MoveFileW  (prfp.c_str(), tmp2.c_str());
		MoveFileW  (tmp1.c_str(), prfp.c_str());
		DeleteFileW(tmp2.c_str());
	}

	UnlockMemRegFile();

#ifdef REGDBASE
	if( !regmap )
		MemRegWriteBinaryHdr(true);
#endif

	LOGTOINI("***** MemRegUnLoad: exit", true);

	return true;
}

// ----------------------------------------------------------------------------
void MemRegUnloadBinaryWrite(utl::bfile* prf, const BYTE& type, const wstring& wname, const wstring& whexval)
{
	DWORD namelen = (DWORD)(wname.size()*sizeof(wchar_t));

	if( namelen )
	{
		prf->write(&type,         1);
		prf->write(&namelen,      4);
		prf->write(wname.c_str(), namelen);
	}

	astring ahexval   =  WCharToChar(whexval);
	LPCSTR  hexvalp   =  ahexval.c_str();
	DWORD   hexvallen = (DWORD)ahexval.size();

	if( hexvallen )
	{
		BYTE* val = new BYTE[hexvallen/3+1];
		DWORD num = 0;
		DWORD hex = 0;

		while( hex < hexvallen )
		{
			val[num] = HtoBA(hexvalp+hex);
			hex += 3;
			num++;
		}

		prf->write(&num, 4);
		prf->write(val,  num);

		delete [] val;
	}
}

// ----------------------------------------------------------------------------
void MemRegUnloadBinaryWrite(utl::bfile* prf, const BYTE& type, const wstring& wname, cmemRegValIt* regvalIt)
{
	DWORD namelen = (DWORD)(wname.size()*sizeof(wchar_t));

	if( namelen )
	{
		prf->write(&type,         1);
		prf->write(&namelen,      4);
		prf->write(wname.c_str(), namelen);
	}

	if( regvalIt )
	{
		int         num = (int)((*regvalIt)->second.size());
		const BYTE* val = &(*regvalIt)->second.get().front();

//		if( num )
		{
			prf->write(&num, 4);
			prf->write(val,  num);
		}
	}
}
#endif

#ifdef REGDBASE
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegSyncUp()
{
	HANDLE file;
	bool   chgd = false;

	LockMemReg();
//	LockMemRegFile();

	do
	{
		DWORD      ppos,  size, read;
		OVERLAPPED ov = { 0, 0, 4, 0, 0 };

		if( (file = gMemKeys.File())                          == NULL )       break;
		if( (ppos = SetFilePointer(file, 0, 0, FILE_CURRENT)) == 0xFFFFFFFF ) break;
		if(         SetFilePointer(file, 4, 0, FILE_BEGIN)    == 0xFFFFFFFF ) break;
		if( !LockFileEx(file, 0, 0, 4, 0, &ov) )                              break;
		if( !ReadFile(file, &size,  4, &read, 0) )                            break;
		if( !UnlockFileEx(file, 0,  4, 0, &ov) )                              break;

		DWORD szb4 = gMemKeys.DBSize();
		DWORD nusz = size -  szb4;
		chgd       = read == 4 && szb4 < size;
		ov.Offset  = szb4;

		if( !chgd )                                                           break;
		if(  SetFilePointer(file, szb4, 0, FILE_BEGIN) == 0xFFFFFFFF )        break;
		if( !LockFileEx(file, 0, 0, nusz, 0, &ov) )                           break;

		wstring     s;
		memRegID    id;
		memRegVal   mv;
		memRegValP  mvp;
		memRegKeyIt mkIt;
		BYTE        type;
		DWORD       offset,  len;
		bool        temp,    ignore;
		BYTE        sechdr = 0xFF;
//		BYTE*       buf    = new BYTE[size-szb4];
		BYTE*       buf    = new BYTE[nusz];

		while( ReadFile(file, &type, 1, &read, 0) && read )
		{
			offset =  SetFilePointer(file, 0, 0, FILE_CURRENT) - 1;
			ignore = (type & 0xF0) == 0xE0;

			if( ignore )
			{
				type = type &  0x0F;
				type = type == 0x0F ? 0xFF : type;
			}

			ReadFile(file, &len, 4,   &read, 0); // length of name (in bytes)
			ReadFile(file, buf,  len, &read, 0); // name

			buf[len]   = 0;
			buf[len+1] = 0;   // in case it's a unicode string

			s = (LPCWSTR)buf; // ver 1 binary names are unicode

			if( type == sechdr )
			{
				if( !ignore )
				{
					temp = TmpDotRegKey(s);
					mkIt = MemRegAddKey(s, temp, false);

					if( mkIt != gMemKeys.end() )
						mkIt->second.offs = offset; // save file offset to the section's type
				}
			}
			else
			{
				ReadFile(file, &len, 4,   &read, 0); // length of data
				ReadFile(file, buf,  len, &read, 0); // data

				if( !ignore )
				{
					id.wname = s;
					id.aname = WCharToChar(s);
					id.hash  = str::tcshash(id.wname.c_str());
					mv.type  = type;

					mv.set(buf, len);
					MemRegLoadTokens(mkIt, id, mv, len);

					mvp = mkIt->second.vals.insert(memRegValVT(id, mv));

					if( mvp.first != mkIt->second.vals.end() )
						mvp.first->second.offs = offset; // save file offset to the value's type
				}
			}
		}

		UnlockFileEx  (file, 0, nusz, 0, &ov);
		SetFilePointer(file, ppos, 0, FILE_BEGIN);

		gMemKeys.DBSize(size);

		delete [] buf;
	}
	while( false );

//	UnlockMemRegFile();
	UnlockMemReg();

	return chgd;
}
#endif

#ifdef REGDBASE
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MemRegCheckBinaryVal(memRegValIt& vit, bool update)
{
	HANDLE file;
	bool   okay = true;

	LockMemReg();
//	LockMemRegFile();

	if( file = gMemKeys.File() )
	{
		BYTE       type;
		DWORD      read =   0;
		OVERLAPPED ov   = { 0, 0, vit->second.offs, 0, 0 };

		SetFilePointer(file, vit->second.offs, 0, FILE_BEGIN);
		LockFileEx(file, 0, 0, 1, 0, &ov);
		ReadFile(file, &type,  1, &read, 0);
		UnlockFileEx(file, 0,  1, 0, &ov);

		if( read == 1 && (type & 0xF0) == 0xE0 )
		{
			vit->second.offs = 0; // mark as deleted
			okay             = false;
		}
		else
		if( update )
		{
			DWORD size = 0;
			DWORD offs = (DWORD)(4 + vit->first.wname.size()*sizeof(wchar_t));
			ov.Offset += 1 + offs; // point lock to data size

			SetFilePointer(file, offs, 0, FILE_CURRENT); // skip name size & name

			LockFileEx(file, 0, 0, 4, 0, &ov);
			ReadFile(file, &size,  4, &read, 0);
			UnlockFileEx(file, 0,  4, 0, &ov);

			if( read == 4 && size )
			{
				BYTE* data = new BYTE[size];
				ov.Offset += 4; // point lock to data

				LockFileEx(file, 0, 0, size, 0, &ov);
				ReadFile(file, data,   size, &read, 0);
				UnlockFileEx(file, 0,  size, 0, &ov);

				if( read == size )
					vit->second.set(data, size);
				delete [] data;
			}
		}
	}

//	UnlockMemRegFile();
	UnlockMemReg();

	return okay;
}
#endif

#ifdef REGDBASE
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MemRegWriteBinaryHdr(bool open1st)
{
	HANDLE file;

	LockMemReg();
//	LockMemRegFile();

	if( open1st )
		gMemKeys.Open(GetPrfW());

	if( file = gMemKeys.File() )
	{
		OVERLAPPED ov = { 0, 0, 4, 0, 0 };
		DWORD      writ,  size = GetFileSize(file, NULL);

		LockFileEx(file, LOCKFILE_EXCLUSIVE_LOCK, 0, 4, 0, &ov);
		SetFilePointer(file,   4, 0, FILE_BEGIN); // point to where file size gets stored
		WriteFile(file, &size, 4, &writ, 0);      // store it
		UnlockFileEx(file, 0,  4, 0, &ov);

		gMemKeys.DBSize(size);
	}

	if( open1st )
		gMemKeys.Close();

//	UnlockMemRegFile();
	UnlockMemReg();
}
#endif

#ifdef REGDBASE
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MemRegWriteBinaryKey(memRegKeyIt& kit, bool remove)
{
	HANDLE file;

	LockMemReg();
//	LockMemRegFile();

	if( file = gMemKeys.File() )
	{
		DWORD writ, offs = kit->second.offs;

		if( offs )
		{
			SetFilePointer(file, offs, 0, FILE_BEGIN);   // point to key's type

			if( remove )
			{
				BYTE        type =   0xEF;               // deleted key type
				OVERLAPPED  ov   = { 0, 0, offs, 0, 0 };
				LockFileEx  (file,   LOCKFILE_EXCLUSIVE_LOCK, 0, 1, 0, &ov);
				WriteFile   (file,  &type, 1, &writ, 0); // make it ignored
				UnlockFileEx(file,   0, 1, 0, &ov);
				kit->second.offs =   0;                  // mark as deleted
			}
		}

		if( !remove )
		{
			if( !offs )
			{
				BYTE        sechdr =   0xFF;
				DWORD       nlen   =  (DWORD)(kit->first.wname.size()*sizeof(wchar_t));
				kit->second.offs   =   SetFilePointer(file, 0, 0,  FILE_END);
				OVERLAPPED  ov     = { 0, 0, kit->second.offs, 0, 0 };

				LockFileEx  (file, LOCKFILE_EXCLUSIVE_LOCK,  0,    1+4+nlen, 0, &ov);
				WriteFile   (file, &sechdr,                  1,    &writ, 0);
				WriteFile   (file, &nlen,                    4,    &writ, 0);
				WriteFile   (file, kit->first.wname.c_str(), nlen, &writ, 0);
				UnlockFileEx(file, 0, 1+4+nlen, 0, &ov);

				MemRegWriteBinaryHdr(false);
			}
		}
	}

//	UnlockMemRegFile();
	UnlockMemReg();
}
#endif

#ifdef REGDBASE
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MemRegWriteBinaryVal(cmemRegID& kid, memRegValIt& vit, DWORD prevSize, bool remove)
{
	HANDLE file;

	LockMemReg();
//	LockMemRegFile();

	if( file = gMemKeys.File() )
	{
		DWORD       nlen,    writ;
		cmemRegID&  vid  =   vit->first;
		memRegVal&  vdat =   vit->second;
		DWORD       size =  (DWORD)vdat.size();
		DWORD       offs =   vdat.offs;
		OVERLAPPED  ov   = { 0, 0, 0, 0, 0 };
		const BYTE* data =  &vdat.get().front();

		if( offs )
		{
			SetFilePointer(file, offs, 0, FILE_BEGIN);     // point to value's type

			if( remove || size > prevSize )
			{
				BYTE         type =   vdat.type  |  0xE0;  // deleted value type
				ov.Offset         =   offs;
				LockFileEx  (file,    LOCKFILE_EXCLUSIVE_LOCK, 0, 1, 0, &ov);
				WriteFile   (file,   &type, 1, &writ, 0);  // make it ignored
				UnlockFileEx(file,    0, 1, 0, &ov);
				vdat.offs         =   0;                   // mark as deleted
				SetFilePointer(file, -1, 0, FILE_CURRENT); // point to value's type
			}
		}

		if( !remove )
		{
			bool append = size > prevSize || !offs;

			if( append )
			{
				BYTE  sechdr = 0xFF;
				nlen         = (DWORD)(kid.wname.size()*sizeof(wchar_t));
				DWORD koffs  = SetFilePointer(file, 0, 0, FILE_END);
				ov.Offset    = koffs;

				LockFileEx  (file,  LOCKFILE_EXCLUSIVE_LOCK, 0, 1+4+nlen, 0, &ov);
				WriteFile   (file, &sechdr,            1,    &writ, 0);
				WriteFile   (file, &nlen,              4,    &writ, 0);
				WriteFile   (file,  kid.wname.c_str(), nlen, &writ, 0);
				UnlockFileEx(file,  0, 1+4+nlen, 0, &ov);

				nlen         = (DWORD)(vid.wname.size()*sizeof(wchar_t));
				vdat.offs    =  SetFilePointer(file, 0, 0, FILE_END);
				ov.Offset    =  vdat.offs;

				LockFileEx  (file,  LOCKFILE_EXCLUSIVE_LOCK, 0, 1+4+nlen, 0, &ov);
				WriteFile   (file, &vdat.type,         1,    &writ, 0);
				WriteFile   (file, &nlen,              4,    &writ, 0);
				WriteFile   (file,  vid.wname.c_str(), nlen, &writ, 0);
				UnlockFileEx(file,  0, 1+4+nlen, 0, &ov);
				ov.Offset    = SetFilePointer(file,  0,   0, FILE_CURRENT); // point to value's size
			}
			else
			{
				nlen         = (DWORD)(5 + vid.wname.size()*sizeof(wchar_t));
				ov.Offset    =  SetFilePointer(file, nlen, 0, FILE_CURRENT); // point to value's size
			}

			LockFileEx  (file,  LOCKFILE_EXCLUSIVE_LOCK, 0, 4, 0, &ov);
			WriteFile   (file, &size, 4, &writ, 0);
			UnlockFileEx(file,  0,    4,  0,   &ov);

			if( data && size )
			{
				ov.Offset   += 4;
				LockFileEx  (file, LOCKFILE_EXCLUSIVE_LOCK, 0, size, 0, &ov);
				WriteFile   (file, data, size, &writ, 0);
				UnlockFileEx(file, 0,    size,  0,   &ov);
			}

			if( append )
				MemRegWriteBinaryHdr(false);
		}
	}

//	UnlockMemRegFile();
	UnlockMemReg();
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MemRegDump()
{
#ifdef _LOGBUILD
	LockMemReg();

	LOGTOINI("***** BEGIN In memory profile contents BEGIN *****", true);
	LOGTOINI("      BEGIN ***** gMemKeys *********** BEGIN", true);

	wstring msg;
	WCHAR   nbr[16];
	WCHAR   typ[] = L"0";

	cmemRegKeyIt begs = gMemKeys.begin();
	cmemRegKeyIt ends = gMemKeys.end();

	for( cmemRegKeyIt sit = begs; sit != ends; ++sit )
	{
		cmemRegKey& dat = sit->second;

		msg = L"[" + sit->first.wname + L"](" + _itow(sit->first.hash, nbr, 10) + L")";

		if( dat.temp ) msg += L" <filled in temp>";
		LOGTOINI(msg.c_str(), true);

		cmemRegValIt begv = dat.vals.begin();
		cmemRegValIt endv = dat.vals.end();

		for( cmemRegValIt vit = begv; vit != endv; ++vit )
		{
			cmemRegVal& vat = vit->second;
			_snwprintf(typ, SIZEOF(typ), L"%1.1x", (int)vat.type);
			msg  = vit->first.wname + L"(" + typ;
			msg += wstring(L",")    + _itow(vat.size(), nbr, 10);
			msg += wstring(L",")    + _itow(vit->first.hash, nbr, 10) + L")";
			LOGTOINI(msg.c_str(), true);
		}
	}

	LOGTOINI("      ENDIN ***** gMemKeys *********** ENDIN", true);
	LOGTOINI("***** ENDIN In memory profile contents ENDIN *****", true);

	UnlockMemReg();
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static HKEY hbase[] =
{
	HKEY_CLASSES_ROOT,
	HKEY_CURRENT_CONFIG,
	HKEY_CURRENT_USER,
	HKEY_CURRENT_USER_LOCAL_SETTINGS,
	HKEY_LOCAL_MACHINE,
	HKEY_USERS,
	HKEY_PERFORMANCE_DATA,
	HKEY_DYN_DATA,
};

// ----------------------------------------------------------------------------
void MemRegCreateHierarchy(memRegKeyIt& it, bool store)
{
	LOGTOINI("***** MemRegCreateHierarchy(path): entry", true);

	wstring     s;
	size_t      b    = 0, e;
	cmemRegID&  keys = it->first;
	memRegKeyIt nIt;

	while( (e = keys.wname.find(L'\\', b)) != wstring::npos )
	{
		s = keys.wname.substr(0, e);

		if( MemRegHasKey(s.c_str()) == false )
		{
//			nIt = MemRegAddKey(s.c_str(), true,  false);
			nIt = MemRegAddKey(s.c_str(), false, false);
			MemRegAddVal(nIt, REG_DEFAULTSZW, REG_SZ, (BYTE*)L"", sizeof(WCHAR), store);
		}

		b = e + 1;
	}

	LOGTOINI("***** MemRegCreateHierarchy(path): exit", true);
}

// ----------------------------------------------------------------------------
void MemRegCreateHierarchy(bool store)
{
	LOGTOINI("***** MemRegCreateHierarchy: entry", true);

	LockMemReg();

	for( size_t k = 0; k < SIZEOF(hbase); k++ )
	{
		LPCWSTR s = GetKeyBaseW(hbase[k]);

		if( MemRegHasKey(s) == false )
		{
			MemRegAddKey(s, true, false); // missing high level keys get added as temps

			regKey  newkey;
			SethKey(NULL, L"", hbase[k], s, L"", newkey, false);
			gRegKeys.Open(newkey, 0);
		}
	}

	for( memRegKeyIt it = gMemKeys.begin(); it != gMemKeys.end(); ++it )
	{
		MemRegCreateHierarchy(it, store);
	}

	UnlockMemReg();

	LOGTOINI("***** MemRegCreateHierarchy: exit", true);
}
/*
// ----------------------------------------------------------------------------
void MemRegClearOutTemps()
{
	LOGTOINI("***** ClearOutTemps: entry", true);

	LockMemReg();

	std::vector<memRegKeyIt> its;

	memRegKeyIt begs = gMemKeys.begin();
	memRegKeyIt ends = gMemKeys.end();

	for( memRegKeyIt it = begs; it != ends; ++it )
	{
		if( it->second.temp )
			its.push_back(it);
	}

	size_t ks = its.size();

	for( size_t k = 0; k < ks; k++ )
	{
		MemRegDelKey(its[k]->first.wname);
	}

	UnlockMemReg();

	LOGTOINI("***** ClearOutTemps: exit", true);
}*/

#endif // INMEMREG

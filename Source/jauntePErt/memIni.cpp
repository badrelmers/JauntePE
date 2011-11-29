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

// Code for the in-memory ini functionality of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class memIniID
{
public:
	memIniID()                { hash = 0; }
	memIniID(castring& _name) { set(_name.c_str()); }
	memIniID(cwstring& _name) { set(_name.c_str()); }
	memIniID(LPCSTR    _name) { set(_name); }
	memIniID(LPCWSTR   _name) { set(_name); }

	void set(castring& _name) { set(_name.c_str()); }
	void set(LPCSTR    _name)
	{
		hash  = str::tcshash(_name);
		nameA = _name;
		nameW = CharToWChar(_name);
//		nameW = CharToWChar(_name, nameW);
	}

	void set(cwstring& _name) { set(_name.c_str()); }
	void set(LPCWSTR   _name)
	{
		hash  = str::tcshash(_name);
		nameA = WCharToChar(_name);
//		nameA = WCharToChar(_name, nameA);
		nameW = _name;
	}

	astring getA() const { return nameA; }
	wstring getW() const { return nameW; }

	bool operator==(const memIniID& p) const
	{
		if( hash != p.hash ) return  false;
		if( p.nameA.size() ) return _stricmp(nameA.c_str(), p.nameA.c_str()) == 0;
		return _wcsicmp(nameW.c_str(), p.nameW.c_str()) == 0;
	}

	bool operator< (const memIniID& p) const
	{
		if( hash != p.hash ) return  hash < p.hash;
		if( p.nameA.size() ) return _stricmp(nameA.c_str(), p.nameA.c_str()) <  0;
		return _wcsicmp(nameW.c_str(), p.nameW.c_str()) <  0;
	}

private:
	DWORD   hash; // hashed key
	astring nameA;
	wstring nameW;
};

class memIniValu
{
public:
	astring valuA;
	wstring valuW;
};

typedef std::map<memIniID, memIniValu>                  memIniValus;
typedef std::map<memIniID, memIniValu>::iterator        memIniValuIt;
typedef std::map<memIniID, memIniValu>::const_iterator cmemIniValuIt;
typedef std::map<memIniID, memIniValu>::value_type      memIniValuVT;

class memIniSect
{
public:
	void Get(astringsA& _keys, astringsA& _vals) const
	{
		astring       name;
		cmemIniValuIt begv = vals.begin();
		cmemIniValuIt endv = vals.end();

		for( cmemIniValuIt it = begv; it != endv; ++it )
		{
			name = it->first.getA();

			if( name.size() && name.at(0) != L';' )
			{
				_keys.push_back(name);
				_vals.push_back(it->second.valuA);
			}
		}
	}

	void Get(wstringsA& _keys, wstringsA& _vals) const
	{
		wstring       name;
		cmemIniValuIt begv = vals.begin();
		cmemIniValuIt endv = vals.end();

		for( cmemIniValuIt it = begv; it != endv; ++it )
		{
			name = it->first.getW();

			if( name.size() && name.at(0) != L';' )
			{
				_keys.push_back(name);
				_vals.push_back(it->second.valuW);
			}
		}
	}

	astring Get(LPCSTR valu, LPCSTR def) const
	{
		memIniID      mik(valu);
		cmemIniValuIt it  = vals.find(mik);
		return        it != vals.end() ? it->second.valuA : def;
	}

	wstring Get(LPCWSTR valu, LPCWSTR def) const
	{
		memIniID      mik(valu);
		cmemIniValuIt it  = vals.find(mik);
		return        it != vals.end() ? it->second.valuW : def;
	}

	memIniValus vals;
};

typedef std::map<memIniID, memIniSect>                  memIniSects;
typedef std::map<memIniID, memIniSect>::iterator        memIniSectIt;
typedef std::map<memIniID, memIniSect>::const_iterator cmemIniSectIt;
typedef std::map<memIniID, memIniSect>::value_type      memIniSectVT;

class memIni : public memIniSects
{
public:
	astring PathA() const { return m_pathA.size() ? m_pathA :  ""; };
	wstring PathW() const { return m_pathW.size() ? m_pathW : L""; };

	bool Get(LPCSTR  memName, LPCSTR  wfsPath);
	bool Get(LPCWSTR memName, LPCWSTR wfsPath);

	void Get(LPCSTR sect, astringsA& keys, astringsA& vals) const
	{
		keys.clear();
		vals.clear();

		memIniID       mik(sect);
		const_iterator it = find(mik);

		if( it != end() )
			it->second.Get(keys, vals);
	}

	void Get(LPCWSTR sect, wstringsA& keys, wstringsA& vals) const
	{
		keys.clear();
		vals.clear();

		memIniID       mik(sect);
		const_iterator it = find(mik);

		if( it != end() )
			it->second.Get(keys, vals);
	}

	astring Get(LPCSTR sect, LPCSTR valu, LPCSTR def) const
	{
		memIniID       mik(sect);
		const_iterator it  = find(mik);
		return         it != end() ? it->second.Get(valu, def) : def;
	}

	wstring Get(LPCWSTR sect, LPCWSTR valu, LPCWSTR def) const
	{
		memIniID       mik(sect);
		const_iterator it  = find(mik);
		return         it != end() ? it->second.Get(valu, def) : def;
	}

private:
	void Get(castringsA& lines);
	void Get(cwstringsA& lines);

	astring m_pathA;
	wstring m_pathW;
};

// ----------------------------------------------------------------------------
bool memIni::Get(LPCSTR memName, LPCSTR wfsPath)
{
	#ifdef _LOGBUILD
	{
	astring msg  = "***** memIni::Get - memName=" + (memName ? astring(memName) : "<null>");
	msg         += ", wfsPath=" + (wfsPath ? astring(wfsPath) : "<null>");
	msg         += "\n";
	LogToIni(msg.c_str(), false);
	}
	#endif

	if( wfsPath )
	{
		m_pathA = wfsPath;
		m_pathW = CharToWChar(wfsPath);
//		m_pathW = CharToWChar(wfsPath, m_pathW);
	}

	utl::bfile* prf = (utl::bfile*)new utl::mfile;

	if( !memName || !prf->open(memName, true, false) )
	{
		LOGTOINI("***** memIni::Get - no mfile ini found so trying ffile\n", false);

		delete prf;
		prf = (utl::bfile*)new utl::ffile;

		if( !wfsPath || !prf->open(wfsPath, true, false) )
		{
			delete prf;
			LOGTOINI("***** memIni::Get - no ffile ini found so returning false\n", false);
			return false;
		}
		else
		{
			LOGTOINI("***** memIni::Get - ffile ini found\n", false);
		}
	}
	else
	{
		LOGTOINI("***** memIni::Get - mfile ini found\n", false);
	}

	const int max = 65535;
	CHAR*     dat = (CHAR*)(new BYTE[max]);
	const int siz = max/sizeof(CHAR);
	astringsA lines;
	size_t    len;

//	OutputDebugStringA("***** memIni::Get - lines begin\n");

	while( prf->gets(dat, siz) )
	{
		len = strlen(dat);

		while( len > 0 )
		{
			if( dat[len-1] > ' ' ) break;
			len--;
		}

		if( len > 0 )
		{
			dat[len] = '\0';

			lines.push_back(dat);
//			OutputDebugStringA(dat);
//			OutputDebugStringA("\n");
		}
	}

//	OutputDebugStringA("***** memIni::Get - lines end\n");

	delete [] dat;
	prf->close();
	delete prf;

	Get(lines);

	return true;
}

// ----------------------------------------------------------------------------
bool memIni::Get(LPCWSTR memName, LPCWSTR wfsPath)
{
	#ifdef _LOGBUILD
	{
	wstring msg  = L"***** memIni::Get - memName=" + (memName ? wstring(memName) : L"<null>");
	msg         += L", wfsPath=" + (wfsPath ? wstring(wfsPath) : L"<null>");
	msg         += L"\n";
	LogToIni(msg.c_str(), false);
	}
	#endif

	if( wfsPath )
	{
		m_pathA = WCharToChar(wfsPath);
//		m_pathA = WCharToChar(wfsPath, m_pathA);
		m_pathW = wfsPath;
	}

	utl::bfile* prf = (utl::bfile*)new utl::mfile;

	if( !memName || !prf->open(WCharToChar(memName).c_str(), true, false) )
	{
		LOGTOINI("***** memIni::Get - no mfile ini found so trying ffile\n", false);

		delete prf;
		prf = (utl::bfile*)new utl::ffile;

		if( !wfsPath || !prf->open(WCharToChar(wfsPath).c_str(), true, false) )
		{
			delete prf;
			LOGTOINI("***** memIni::Get - no ffile ini found so returning false\n", false);
			return false;
		}
		else
		{
			LOGTOINI("***** memIni::Get - ffile ini found\n", false);
		}
	}
	else
	{
		LOGTOINI("***** memIni::Get - mfile ini found\n", false);
	}

	const int max = 65535;
	CHAR*     dat = (CHAR*)(new BYTE[max]);
	const int siz = max/sizeof(CHAR);
	wstringsA lines;
	size_t    len;

//	OutputDebugStringA("***** memIni::Get - lines begin\n");

	while( prf->gets(dat, siz) )
	{
		len = strlen(dat);

		while( len > 0 )
		{
			if( dat[len-1] > ' ' ) break;
			len--;
		}

		if( len > 0 )
		{
			dat[len] = '\0';

			lines.push_back(CharToWChar(dat));
//			OutputDebugStringA(dat);
//			OutputDebugStringA("\n");
		}
	}

//	OutputDebugStringA("***** memIni::Get - lines end\n");

	delete [] dat;
	prf->close();
	delete prf;

	Get(lines);

	return true;
}

// ----------------------------------------------------------------------------
void memIni::Get(castringsA& lines)
{
	memIniID     mik;
	memIniSect   mis;
	memIniValu   miv;
	memIniSectIt misIt = end();
	size_t       size, eqsn;
	char         chrb, chre;

	clear();

	castringAIt begl = lines.begin();
	castringAIt endl = lines.end();

	for( castringAIt it = begl; it != endl; ++it )
	{
		if( (size = it->size()) > 2 )
		{
			chrb = it->at(0);
			chre = it->at(size-1);

			if( chrb == '[' && chre == ']' )
			{
				mis.vals.clear();
				mik.set(it->substr(1, size-2));
				misIt = insert(value_type(mik, mis)).first;
			}
			else if( chrb != ';' && chre != '=' && misIt != end() )
			{
				eqsn  = it->rfind('=');

				if( eqsn > 0 && eqsn != astring::npos )
				{
					mik.set(it->substr(0, eqsn));
					miv.valuA = it->substr(eqsn+1);
					miv.valuW = CharToWChar(miv.valuA);
//					miv.valuW = CharToWChar(miv.valuA, miv.valuW);
					if( mik.getA().size() && miv.valuA.size() &&
						mik.getW().size() && miv.valuW.size() )
						misIt->second.vals.insert(memIniValuVT(mik, miv));
				}
			}
		}
	}
}

// ----------------------------------------------------------------------------
void memIni::Get(cwstringsA& lines)
{
	memIniID     mik;
	memIniSect   mis;
	memIniValu   miv;
	memIniSectIt misIt = end();
	size_t       size, eqsn;
	wchar_t      chrb, chre;

	clear();

	cwstringAIt begl = lines.begin();
	cwstringAIt endl = lines.end();

	for( cwstringAIt it = begl; it != endl; ++it )
	{
		if( (size = it->size()) > 2 )
		{
			chrb = it->at(0);
			chre = it->at(size-1);

			if( chrb == L'[' && chre == L']' )
			{
				mis.vals.clear();
				mik.set(it->substr(1, size-2));
				misIt = insert(value_type(mik, mis)).first;
			}
			else if( chrb != L';' && chre != L'=' && misIt != end() )
			{
				eqsn  = it->rfind(L'=');

				if( eqsn > 0 && eqsn != wstring::npos )
				{
					mik.set(it->substr(0, eqsn));
					miv.valuW = it->substr(eqsn+1);
					miv.valuA = WCharToChar(miv.valuW);
//					miv.valuA = WCharToChar(miv.valuW, miv.valuA);
					if( mik.getA().size() && miv.valuA.size() &&
						mik.getW().size() && miv.valuW.size() )
						misIt->second.vals.insert(memIniValuVT(mik, miv));
				}
			}
		}
	}
}

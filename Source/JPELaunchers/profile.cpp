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

// Code for ?

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "profile.h"
#include "sstring.h"
#include "system.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void profile::Init(ctstring& path, bool bufIt)
{
	profpath = path;
	buffered = bufIt;

	if( buffered ) BufRead();
}

// ----------------------------------------------------------------------------
void profile::Exit()
{
	if( buffered && changed ) BufWrite();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int profile::Get(ctstring& sect, ctstring& key, int def)
{
	tstring nbr = sstring::Number(def);
	return _ttoi(Get(sect, key, nbr).c_str());
}

// ----------------------------------------------------------------------------
UINT profile::Get(ctstring& sect, ctstring& key, UINT def)
{
	tstring nbr = sstring::Number(def);
	return _ttol(Get(sect, key, nbr).c_str());
}

// ----------------------------------------------------------------------------
bool profile::Get(ctstring& sect, ctstring& key, bool def)
{
	return Get(sect, key, def ? 1 : 0) == 1;
}

// ----------------------------------------------------------------------------
tstring profile::Get(ctstring& sect, ctstring& key, ctstring& def)
{
	return Get(sect.c_str(), key.c_str(), def.c_str());
}

// ----------------------------------------------------------------------------
tstring profile::Get(ctstring& sect)
{
	return Get(sect.c_str(), NULL, _T(""));
}

// ----------------------------------------------------------------------------
tstring profile::Get()
{
	return Get(NULL, NULL, _T(""));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring profile::Get(LPCTSTR sect, LPCTSTR key, LPCTSTR def)
{
	tstring ret = def;

	if( !buffered )
	{
		int    siz  = 1024;
		TCHAR* val  = NULL;
		bool   more = true;
		int    nbr  = 0;

		while( more )
		{
			val  = new TCHAR[siz+1];
			nbr  = GetPrivateProfileString(sect, key, def, val, siz, profpath.c_str());
			more = (sect && key && nbr == siz-1) || ((!sect || !key) && nbr == siz-2);

			if( more )
			{
				delete [] val;
				siz *= 2;
			}
		}

		if( !sect || !key )
		{
			for( int i = 0; i < nbr; i++ )
			{
				if( val[i] == _T('\0') ) val[i] = _T(';');
			}
		}

		ret = val;
		delete [] val;

		return ret;
	}

	if( sect && key )
	{
		bool      noS, noK;
		tstringIt lIt = BufLine(sect, key, noS, noK);

		if( !noK )
		{
			size_t eql = lIt->find(_T("="));

			if( eql == tstring::npos )
				ret =  def;
			else
			{
				if( eql+1 < lIt->size() )
				{
					ret   = lIt->substr(eql+1);
				}
			}
		}

		return ret;
	}

	if( !sect )
	{
		for( tstringIt lIt = lines.begin(); lIt != lines.end(); ++lIt )
		{
			int len =  lIt->size();

			if( len && lIt->at(0) == _T('[') && lIt->at(len-1) == _T(']') )
			{
				ret += lIt->substr(1, len-2) + _T(';');
			}
		}

		return ret;
	}

	if( !key )
	{
		bool      noS, noK;
		tstringIt lIt = BufLine(sect, key, noS, noK);

		if( !noS )
		{
			for( ; lIt != lines.end(); ++lIt )
			{
				int len = lIt->size();

				if( len < 1 )               break;
				if( lIt->at(0) == _T('[') ) break;

				if( lIt->at(0) == _T(';') ) continue;

				size_t eql = lIt->find(_T("="));

				if( eql == tstring::npos )  continue;

				if( eql )
					ret += lIt->substr(0, eql) + _T(';');
			}
		}

		return ret;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void profile::Set(ctstring& sect, ctstring& key, int val)
{
	Set(sect, key, sstring::Number(val));
}

// ----------------------------------------------------------------------------
void profile::Set(ctstring& sect, ctstring& key, UINT val)
{
	Set(sect, key, sstring::Number(val));
}

// ----------------------------------------------------------------------------
void profile::Set(ctstring& sect, ctstring& key, bool val)
{
	Set(sect, key, val ? 1 : 0);
}

// ----------------------------------------------------------------------------
void profile::Set(ctstring& sect, ctstring& key, ctstring& val)
{
	Set(sect.c_str(), key.c_str(), val.c_str());
}

// ----------------------------------------------------------------------------
void profile::Set(ctstring& sect, ctstring& key)
{
	Set(sect.c_str(), key.c_str(), (LPCTSTR)NULL);
}

// ----------------------------------------------------------------------------
void profile::Set(ctstring& sect)
{
	Set(sect.c_str(), (LPCTSTR)NULL, (LPCTSTR)NULL);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void profile::Set(LPCTSTR sect, LPCTSTR key, LPCTSTR val)
{
	if( !buffered )
	{
		WritePrivateProfileString(sect, key, val, profpath.c_str());
		return;
	}

	if( !sect ) return;

	bool      noS, noK, upd = val != NULL;
	tstring   line = key ? (tstring(key) + _T("=") + (upd ? val : _T(""))) : _T("");
	tstringIt lIt  = BufLine(sect, key, noS, noK);

	if( noK ) // didn't find the key
	{
		if( upd )
		{
			if( noS || lIt == lines.end() ) // new sect or at end of list
			{
				if( noS )
				{
					tstring hdr = tstring(_T("[")) + sect + _T("]");
					lines.push_back(hdr);
				}

				lines.push_back(line);
				changed = true;
			}
			else // new key
			{
				lIt++; // adjust pointer since insert inserts before the pointed at line
				lines.insert(lIt, line);
				changed = true;
			}
		}
		else if( !noS ) // section found but not the key
		{
			if( !key )  // wants to get rid of the whole section
			{
				stdlist<tstringIt> lineIts;
				tstring hdr = tstring(_T("[")) + sect + _T("]");

				if( *lIt != hdr ) lIt--; // back up one to point at section header
				lineIts.push_front(lIt); // put it on the list of lines to be erased
				if( *lIt != hdr ) lIt++; // back to the line following the section header
				if( *lIt == hdr ) lIt++; // to the line following the section header

				for( ; lIt != lines.end(); ++lIt )
				{
//					int len = lIt->size();
//
//					if( len < 1 )               break;
					if( lIt->at(0) == _T('[') ) break;
					lineIts.push_front(lIt);
				}

				for( stdlist<tstringIt>::iterator lItIt = lineIts.begin(); lItIt != lineIts.end(); ++lItIt )
				{
					lines.erase(*lItIt);
					changed = true;
				}
			}
		}
	}
	else // found the key
	{
		if( upd ) // key value change
		{
			if( *lIt != line )
			{
				*lIt  = line;
				changed = true;
			}
		}
		else // key erase
		{
			lines.erase(lIt);
			changed = true;
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void profile::BufRead()
{
	changed      = false;
	const int l  = 32768;
	BYTE*     b  = new BYTE[l];
	bool      ok = false;
	FILE*     f  = NULL;
	int       bn;
	tstring   s;

	lines.clear();

//	OutputDebugString(_T("profile::BufRead - "));
//	OutputDebugString(profpath.c_str());

	if( (f = _tfopen(profpath.c_str(), _T("rb"))) )
	{
		CHAR* d = (CHAR*)b;

		while( fgets(d, l, f) )
		{
			s  = _T("");
			bn = lstrlenA(d);

			while(  bn )
			{
				if( d[bn-1] > ' ' ) break;
				bn--;
			}

			d[bn] = '\0';

			#ifdef _UNICODE
			s = system::CharToWChar(d);
			#else
			s = astring(d);
			#endif

//			OutputDebugString(s.c_str());
			lines.push_back(s);
		}

		fclose(f);
	}

	delete [] b;
}

// ----------------------------------------------------------------------------
void profile::BufWrite()
{
	changed = false;
	FILE* f = NULL;

	if( (f = _tfopen(profpath.c_str(), _T("wb"))) )
	{
		for( tstringIt lIt = lines.begin(); lIt != lines.end(); ++lIt )
		{
			*lIt += _T("\x0d\x0a");
			#ifdef _UNICODE
			fputs(system::WCharToChar(*lIt).c_str(), f);
			#else
			fputs(lIt->c_str(), f);
			#endif
		}

		fclose(f);
	}
}

// ----------------------------------------------------------------------------
tstringIt profile::BufLine(LPCTSTR sect, LPCTSTR key, bool& noSect, bool& noKey)
{
	tstring hdr    = tstring(_T("[")) + sect + _T("]");
	size_t  keylen = key ? lstrlen(key) : 0;
	noSect         = true;
	noKey          = true;

	tstringIt lIt  =  std::find(lines.begin(), lines.end(), hdr);

	if( lIt == lines.end() ) return lIt; // sect and key weren't found

	noSect         =  false;
	lIt++;

	if( !keylen ) return lIt;            // return 1st key of sect, if any

	while( lIt    !=  lines.end() && (!lIt->size() || (lIt->size() && lIt->at(0) != _T('['))) )
	{
		tstring s  = *lIt;

		if( s.size()            >   keylen &&
			s.substr(0, keylen) ==  key    &&
			s.substr(keylen, 1) == _T("=") )
		{
			noKey  =  false;
			return lIt; // sect and key found
		}

		lIt++;
	}

	// look for end of required sect if we're at the beginning of the next sect
	if( lIt != lines.begin() && lIt != lines.end() && lIt->size() && lIt->at(0) == _T('[') )
	{
		// keep moving up until a non-blank line is found
		do
		{
			lIt--;
		}
		while( lIt != lines.begin() && lIt->size() == 0 );
	}

	return lIt; // sect found, key not found
}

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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace profile
{

tstring  ini;
tstring  sect;
tstrings keys, vals;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetIni(ctstring& _ini)
{
	ini  = _ini;
	sect = _T("");
	keys.clear();
	vals.clear();
}

// ----------------------------------------------------------------------------
void Get(LPCTSTR _sect, LPCTSTR _key, tstring& _val)
{
	int    siz = 1024;
	tchar* str = NULL;
	int    len;

	while( true )
	{
		str = new tchar[siz+1];
		len = GetPrivateProfileString(_sect, _key, _T(""), str, siz, ini.c_str());
		if(  _sect &&  _key && len != siz-1 ) break;
		if( !_sect || !_key && len != siz-2 ) break;
		delete [] str;
		siz *= 2;
	}

	_val = str;

	delete [] str;
}

// ----------------------------------------------------------------------------
void Out(LPCTSTR _sect, LPCTSTR _key, LPCTSTR _val)
{
	WritePrivateProfileString(_sect, _key, _val, ini.c_str());
}

// ----------------------------------------------------------------------------
void Out(LPCTSTR _sect, LPCTSTR _key, ctstring& _val)
{
	Out(_sect, _key, _val.c_str());
}

// ----------------------------------------------------------------------------
void Get(LPCTSTR _sect, tstrings& _keys, tstrings& _vals)
{
	int    siz = 1024;
	tchar* str = NULL;
	int    len;

	_keys.clear();
	_vals.clear();

	while( true )
	{
		str = new tchar[siz+1];
		len = GetPrivateProfileSection(_sect, str, siz, ini.c_str());
		if( len != siz-2 ) break;
		delete [] str;
		siz *= 2;
	}

	tchar* val;
	tchar* key = str;

	while( *key )
	{
		val = _tcschr(key, _T('=')) + 1;
		*(val-1) = _T('\0');
		_keys.push_back(key);
		_vals.push_back(val);
		key = val + _tcslen(val) + 1;
	}

	delete [] str;
}

// ----------------------------------------------------------------------------
void Out(LPCTSTR _sect, ctstrings& _keys, ctstrings& _vals)
{
	tstring str;
	tchar   eqs = _T('='), eol = _T('\n'), eos = _T('\0');
	int     num = keys.size();

	for( int k = 0; k < num; k++ )
		str += _keys[k] + eqs + _vals[k] + eol;

	int     len = str.size();
	tchar*  kvs = new tchar[len+1];
	_tcscpy(kvs,  str.c_str());
	LPTSTR  chr = kvs - 1;
	while(  chr = _tcschr(++chr, eol) ) *chr = eos;

	WritePrivateProfileSection(_sect, kvs, ini.c_str());

	delete [] kvs;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ValGet()
{
	Get(sect.c_str(), keys, vals);
}

// ----------------------------------------------------------------------------
void ValGet(ctstring& _sect, tstrings& _keys, tstrings& _vals)
{
	ValGet(_sect.c_str(), _keys, _vals);
}

// ----------------------------------------------------------------------------
void ValGet(LPCTSTR _sect, tstrings& _keys, tstrings& _vals)
{
	sect  = _sect;
	ValGet();
	_keys = keys;
	_vals = vals;
}

// ----------------------------------------------------------------------------
void ValGet(ctstring& _sect, ctstring& _key, tstring& _val)
{
	ValGet(_sect.c_str(), _key.c_str(), _val);
}

// ----------------------------------------------------------------------------
void ValGet(LPCTSTR _sect, LPCTSTR _key, tstring& _val)
{
	Get(_sect, _key, _val);
}

// ----------------------------------------------------------------------------
int ValNbr()
{
	return vals.size();
}

// ----------------------------------------------------------------------------
void ValOut()
{
	Out(sect.c_str(), keys, vals);
}

// ----------------------------------------------------------------------------
void ValOut(ctstring& _sect)
{
	ValOut(_sect.c_str());
}

// ----------------------------------------------------------------------------
void ValOut(LPCTSTR _sect)
{
	sect = _sect;
	ValGet();
}

// ----------------------------------------------------------------------------
void ValOut(ctstring& name, ctstring& valu, bool toke)
{
	ValOut(name.c_str(), valu, toke);
}

// ----------------------------------------------------------------------------
void ValOut(LPCTSTR name, ctstring& valu, bool toke)
{
	tstring nval = valu;

/*	if( toke && valu.size() )
	{
		tstring path = PathAbsToRelFile(ini,    valu);
		path         = Tokenize(apppth.c_str(), path);
		nval         = path;
	}*/

	int  num = keys.size();
	for( int k = 0; k < num; k++ )
	{
		if( _tcsicmp(keys[k].c_str(), name) == 0 )
		{
			vals[k] = nval;
			return;
		}
	}

	keys.push_back(name);
	vals.push_back(nval);
}

// ----------------------------------------------------------------------------
void ValClr()
{
	keys.clear();
	vals.clear();
	Out(sect.c_str(), NULL, NULL);
}

}; // profile namespace

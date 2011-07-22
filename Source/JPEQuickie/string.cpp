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
#include "string.h"
#include <stdlib.h>
#include <ctype.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace string
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ciEqual(ctstring& s1, ctstring& s2)
{
	int    l1 =  s1.size();
	int    l2 =  s2.size();
	return l1 == l2 && _tcsicmp(s1.c_str(), s2.c_str()) == 0;
}

// ----------------------------------------------------------------------------
bool ciLessThan(ctstring& s1, ctstring& s2)
{
	int     l1  = s1.size();
	int     l2  = s2.size();
	int     len = l1 < l2 ? l1 : l2;
	int     cmp = _tcsnicmp(s1.c_str(), s2.c_str(), len);
	return (cmp < 0) || (cmp == 0 && l1 < l2);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
unsigned int tcshash(ctstring& str)
{
	return tcshash(str.c_str());
}

// ----------------------------------------------------------------------------
unsigned int tcshash(LPCTSTR str)
{
//	unsigned int i   = 0;
	unsigned int ret = 0;

	if( str )
	{
		while( *str )
		{
//			ret += *str;
//			ret += *str << i;
//			ret += _rotl(tolower(*str), i);
			ret  = 5*ret + _totlower(*str);
			str++;
//			i++;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static inline BYTE HtoBN(tchar chr)
{
	return chr <= _T('9') ? chr - _T('0') : chr - (chr < _T('a') ? _T('A') : _T('a')) + 10;
}

// ----------------------------------------------------------------------------
static inline tchar HtoBT(LPCTSTR chr)
{
	return (HtoBN(chr[0]) << 4) + HtoBN(chr[1]);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BYTE* hextobytes(ctstring& str)
{
	return hextobytes(str.c_str());
}

// ----------------------------------------------------------------------------
BYTE* hextobytes(LPCTSTR str)
{
	size_t siz = (_tcslen(str)+2)/3;
	BYTE*  ret = new BYTE[siz];
	BYTE*  byt = ret;

	for( size_t  b = 0; b < siz; b++ )
	{
		byt[b] = (BYTE)HtoBT(str);
		str   +=  3;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring hextotstr(ctstring& str)
{
	return hextotstr(str.c_str());
}

// ----------------------------------------------------------------------------
tstring hextotstr(LPCTSTR str)
{
	tstring ret;

	if( str )
	{
		while( *str )
		{
			ret += HtoBT(str);
#ifdef _UNICODE
			str += 3;
#else
			str += 6;
#endif
		}
	}

	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring mstotstr(ulong nbr)
{
	ulong m2s =  1000;
	ulong m2m =  m2s*60;
	ulong m2h =  m2m*60;
	ulong hor =  nbr                     /m2h;
	ulong min = (nbr - hor*m2h)          /m2m;
	ulong sec = (nbr - hor*m2h - min*m2m)/m2s;
	ulong msc = (nbr - hor*m2h - min*m2m - sec*m2s);

	tchar      txt[16];
	_sntprintf(txt, SIZEOF(txt), _T("%2.2d:%2.2d:%2.2d.%3.3d"), (int)hor, (int)min, (int)sec, (int)msc);
	return     txt;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring totstr(int nbr)
{
	tchar  str[16];
	_itot (nbr, str, 10);
	return str;
}

// ----------------------------------------------------------------------------
tstring totstr(ulong nbr)
{
	tchar  str[16];
	_ultot(nbr, str, 10);
	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring astrlwr(castring& str)
{
	LPSTR   tmp = _strdup(str.c_str());
	_strlwr(tmp);
	astring ret = tmp;
	free   (tmp);
	return  ret;
}

// ----------------------------------------------------------------------------
wstring wstrlwr(cwstring& str)
{
	LPWSTR  tmp = _wcsdup(str.c_str());
	_wcslwr(tmp);
	wstring ret = tmp;
	free   (tmp);
	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring split(ctstring& path, bool bdrv, bool bdir, bool bfnm, bool bext)
{
	return split(path.c_str(), bdrv, bdir, bfnm, bext);
}

// ----------------------------------------------------------------------------
tstring split(LPCTSTR path, bool bdrv, bool bdir, bool bfnm, bool bext)
{
	tstring ret;
	tchar   drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];

	_tsplitpath(path, drv, dir, fnm, ext);

	if( bdrv ) ret += drv;
	if( bdir ) ret += dir;
	if( bfnm ) ret += fnm;
	if( bext ) ret += ext;

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void split(ctstring& path, LPTSTR drv, LPTSTR dir, LPTSTR fnm, LPTSTR ext)
{
	split(path.c_str(), drv, dir, fnm, ext);
}

// ----------------------------------------------------------------------------
void split(LPCTSTR path, LPTSTR drv, LPTSTR dir, LPTSTR fnm, LPTSTR ext)
{
	_tsplitpath(path, drv, dir, fnm, ext);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring CharToWChar(castring& astr)
{
	return CharToWChar(astr.c_str());
}

// ----------------------------------------------------------------------------
wstring CharToWChar(LPCSTR astr)
{
	int     len  = strlen(astr);
	wchar*  wstr = new wchar[len+2];
	for( int c   = 0; c <   len+1; c++ )
		wstr[c]  = (wchar)astr[c];
	wstring ret  = wstr;
	delete  []     wstr;
	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring WCharToChar(cwstring& wstr)
{
	return WCharToChar(wstr.c_str());
}

// ----------------------------------------------------------------------------
astring WCharToChar(LPCWSTR wstr)
{
	int     len  = wcslen(wstr);
	char*   astr = new char[len+2];
	for( int c   = 0; c <   len+1; c++ )
		astr[c]  = (char)wstr[c];
	astring ret  = astr;
	delete  []     astr;
	return  ret;
}

}; // string namespace

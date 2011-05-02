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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace string
{

// ----------------------------------------------------------------------------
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
tchar fromhexa(const uchar* chr)
{
	BYTE buf[2] = { 0, 0 };
	buf[0]     += *chr >= '0' && *chr <= '9' ? *chr - '0' : *chr - 'A' + 10;
	buf[0]    <<= 4;
	chr++;
	buf[0]     += *chr >= '0' && *chr <= '9' ? *chr - '0' : *chr - 'A' + 10;
	chr++;
	chr++; // skip the comma
	buf[1]     += *chr >= '0' && *chr <= '9' ? *chr - '0' : *chr - 'A' + 10;
	buf[1]    <<= 4;
	chr++;
	buf[1]     += *chr >= '0' && *chr <= '9' ? *chr - '0' : *chr - 'A' + 10;
	uchar  ret  = *((uchar*)buf);
#ifdef _UNICODE
	return (tchar)ret;
#else
	return ret;
#endif
}

// ----------------------------------------------------------------------------
tchar fromhexw(const wchar* chr)
{
	BYTE buf[2] = { 0, 0 };
	buf[0]     += *chr >= L'0' && *chr <= L'9' ? *chr - L'0' : *chr - L'A' + 10;
	buf[0]    <<= 4;
	chr++;
	buf[0]     += *chr >= L'0' && *chr <= L'9' ? *chr - L'0' : *chr - L'A' + 10;
	chr++;
	chr++; // skip the comma
	buf[1]     += *chr >= L'0' && *chr <= L'9' ? *chr - L'0' : *chr - L'A' + 10;
	buf[1]    <<= 4;
	chr++;
	buf[1]     += *chr >= L'0' && *chr <= L'9' ? *chr - L'0' : *chr - L'A' + 10;
	wchar  ret  = *((wchar*)buf);
#ifdef _UNICODE
	return ret;
#else
	return (tchar)ret;
#endif
}

// ----------------------------------------------------------------------------
tstring fromhext(ctstring& str)
{
	tchar   chr;
	tstring ret;
	size_t  n = str.size();

	for( size_t c = 0; c < n; c += 6 )
	{
#ifdef _UNICODE
		chr  = fromhexw(&str[c]);
#else
		chr  = fromhexa((uchar*)&str[c]);
#endif
		if(   !chr ) break;
		ret += chr;
	}

	return  ret;
}

// ----------------------------------------------------------------------------
tstring atohext(BYTE* chr)
{
	uchar  ret[] = "00";
	ret[0]       = (*chr & 0xF0) >> 4; if( ret[0] < 10 ) ret[0] += '0'; else ret[0] += 'A' - 10;
	ret[1]       = (*chr & 0x0F);      if( ret[1] < 10 ) ret[1] += '0'; else ret[1] += 'A' - 10;
#ifdef _UNICODE
	return CharToWChar((char*)ret);
#else
	return (char*)ret;
#endif
}

// ----------------------------------------------------------------------------
tstring wtohext(BYTE* chr)
{
	wchar  ret[] = L"00,00";
	ret[0]       = (*chr & 0xF0) >> 4; if( ret[0] < 10 ) ret[0] += L'0'; else ret[0] += L'A' - 10;
	ret[1]       = (*chr & 0x0F);      if( ret[1] < 10 ) ret[1] += L'0'; else ret[1] += L'A' - 10;
	chr++; // skip the comma
	ret[3]       = (*chr & 0xF0) >> 4; if( ret[3] < 10 ) ret[3] += L'0'; else ret[3] += L'A' - 10;
	ret[4]       = (*chr & 0x0F);      if( ret[4] < 10 ) ret[4] += L'0'; else ret[4] += L'A' - 10;
#ifdef _UNICODE
	return ret;
#else
	return WCharToChar(ret);
#endif
}

// ----------------------------------------------------------------------------
tstring tohext(ctstring& str)
{
	tstring ret;
	size_t  n = str.size();

	for( size_t c = 0; c < n; c++ )
	{
#ifdef _UNICODE
		ret +=  wtohext((BYTE*)&str[c]);
		ret += _T(",");
#else
		ret +=  atohext((BYTE*)&str[c]);
		ret += _T(",00,");
#endif
	}

	ret += _T("00,00");

	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring tosize(int64 nbr)
{
	static LPCTSTR pf[] = { _T(""), _T("K"), _T("M"), _T("G"), _T("T"), _T("P"), _T("E") };
	static int     lpf  =    SIZEOF(pf) - 1;

	int    i    =  0;
	double siz  = (double)nbr;
	while( siz >=  1024.0 && i < lpf )
	{
		siz /= 1024.0;
		i++;
	}

	return totstr((float)siz) + _T(" ") + pf[i] + _T("B");
}

// ----------------------------------------------------------------------------
tstring totstr(float nbr)
{
	tchar     str[16];
	_stprintf(str, _T("%.2f"), nbr);
	return    str;
}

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

#ifdef _UNICODE
// ----------------------------------------------------------------------------
tstring totstr(castring& str)
{
	return CharToWChar(str);
}

// ----------------------------------------------------------------------------
tstring totstr(cwstring& str)
{
	return str;
}

// ----------------------------------------------------------------------------
astring toastr(ctstring& str)
{
	return WCharToChar(str);
}

// ----------------------------------------------------------------------------
wstring towstr(ctstring& str)
{
	return str;
}

#else // _UNICODE

// ----------------------------------------------------------------------------
tstring totstr(castring& str)
{
	return str;
}

// ----------------------------------------------------------------------------
tstring totstr(cwstring& str)
{
	return WCharToChar(str);
}

// ----------------------------------------------------------------------------
astring toastr(ctstring& str)
{
	return str;
}

// ----------------------------------------------------------------------------
wstring towstr(ctstring& str)
{
	return CharToWChar(str);
}

#endif // _UNICODE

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
tstring strip(ctstring& str)
{
	size_t beg = str.find_first_not_of(_T(' '));
	size_t end = str.find_last_not_of (_T(' '));
	bool   ok  = beg != tstring::npos && end != tstring::npos && end > beg;
	return ok  ? str.substr(beg, end-beg+1) : str;
}

// ----------------------------------------------------------------------------
tstring strip(LPCTSTR str)
{
	tstring ret = str;
	return  strip(ret);
}

// ----------------------------------------------------------------------------
astring astrip(castring& str)
{
	size_t beg = str.find_first_not_of(' ');
	size_t end = str.find_last_not_of (' ');
	bool   ok  = beg != astring::npos && end != astring::npos && end > beg;
	return ok  ? str.substr(beg, end-beg+1) : str;
}

// ----------------------------------------------------------------------------
astring astrip(LPCSTR str)
{
	astring ret = str;
	return  astrip(ret);
}

// ----------------------------------------------------------------------------
wstring wstrip(cwstring& str)
{
	size_t beg = str.find_first_not_of(L' ');
	size_t end = str.find_last_not_of (L' ');
	bool   ok  = beg != wstring::npos && end != wstring::npos && end > beg;
	return ok  ? str.substr(beg, end-beg+1) : str;
}

// ----------------------------------------------------------------------------
wstring wstrip(LPCWSTR str)
{
	wstring ret = str;
	return  wstrip(ret);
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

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

namespace string
{
tchar fromhexa(const uchar* chr);
tchar fromhexw(const wchar* chr);
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool string::ciLessThan(ctstring& s1, ctstring& s2)
{
	int     l1  = s1.size();
	int     l2  = s2.size();
	int     len = l1 < l2 ? l1 : l2;
	int     cmp = _tcsnicmp(s1.c_str(), s2.c_str(), len);
	return (cmp < 0) || (cmp == 0 && l1 < l2);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
unsigned int string::tcshash(ctstring& str)
{
	return tcshash(str.c_str());
}

// ----------------------------------------------------------------------------
unsigned int string::tcshash(LPCTSTR str)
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
tchar string::fromhexa(const uchar* chr)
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
tchar string::fromhexw(const wchar* chr)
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
tstring string::fromhext(ctstring& str)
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
array<BYTE> string::fromhext(ctstring& str, int skip)
{
	array<BYTE> ret;
	tchar       chr;
	BYTE        buf;
	size_t      n = str.size();

	skip += 2;

	for( size_t c = 0; c < n; c += skip )
	{
		chr   =  str[c+0];
		buf   = (chr >= _T('0') && chr <= _T('9') ? chr - _T('0') : chr - _T('A') + 10) & 0xF;
		buf <<=  4;
		chr   =  str[c+1];
		buf  += (chr >= _T('0') && chr <= _T('9') ? chr - _T('0') : chr - _T('A') + 10) & 0xF;
		ret.push_back(buf);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring string::atohext(const BYTE* chr)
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
tstring string::wtohext(const BYTE* chr)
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
tstring string::tohext(ctstring& str)
{
	tstring ret;
	size_t  n = str.size();

	for( size_t c = 0; c < n; c++ )
	{
#ifdef _UNICODE
		ret +=  wtohext((const BYTE*)&str[c]);
		ret += _T(",");
#else
		ret +=  atohext((const BYTE*)&str[c]);
		ret += _T(",00,");
#endif
	}

	ret += _T("00,00");

	return  ret;
}

// ----------------------------------------------------------------------------
tstring string::tohext(const BYTE* data, ulong size, tchar fill)
{
	array<BYTE> byts;

	while( size-- )
	{
		byts.push_back(*data);
		data++;
	}

	return tohext(byts, fill);
}

// ----------------------------------------------------------------------------
tstring string::tohext(const array<BYTE>& data, tchar fill)
{
	tstring ret;
	tchar   chr[] = _T("00,");
	size_t  n     =  data.size();

	chr[2]        =  fill;

	for( size_t c =  0; c < n; c++ )
	{
#ifdef _UNICODE
		chr[0] = (data[c] & 0xF0) >> 4; if( chr[0] < 10 ) chr[0] += L'0'; else chr[0] += L'A' - 10;
		chr[1] = (data[c] & 0x0F);      if( chr[1] < 10 ) chr[1] += L'0'; else chr[1] += L'A' - 10;
		ret   +=  chr;
#else
		chr[0] = (data[c] & 0xF0) >> 4; if( chr[0] < 10 ) chr[0] +=  '0'; else chr[0] +=  'A' - 10;
		chr[1] = (data[c] & 0x0F);      if( chr[1] < 10 ) chr[1] +=  '0'; else chr[1] +=  'A' - 10;
		ret   +=  chr;
#endif
	}

	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring string::toattr(ulong attr)
{
	tstring ret  = _T("");
	ret         += (attr & FILE_ATTRIBUTE_READONLY) == FILE_ATTRIBUTE_READONLY ? _T("R") : _T("");
	ret         += (attr & FILE_ATTRIBUTE_HIDDEN)   == FILE_ATTRIBUTE_HIDDEN   ? _T("H") : _T("");
	ret         += (attr & FILE_ATTRIBUTE_SYSTEM)   == FILE_ATTRIBUTE_SYSTEM   ? _T("S") : _T("");
	ret         += (attr & FILE_ATTRIBUTE_ARCHIVE)  == FILE_ATTRIBUTE_ARCHIVE  ? _T("A") : _T("");
//	ret         += (attr & FILE_ATTRIBUTE_HIDDEN)   == FILE_ATTRIBUTE_HIDDEN   ? _T("N") : _T("");

	return ret;
}

// ----------------------------------------------------------------------------
tstring string::todate(FILETIME date)
{
	SYSTEMTIME time;
	tchar      datesz[1024] = _T("");
	tchar      timesz[1024] = _T("");

	FileTimeToSystemTime(&date, &time);
	GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &time, NULL, datesz, SIZEOF(datesz));
	GetTimeFormat(LOCALE_USER_DEFAULT, TIME_NOSECONDS, &time, NULL, timesz, SIZEOF(timesz));

	return tstring(datesz) + _T(" ") + timesz;
}

// ----------------------------------------------------------------------------
tstring string::tosize(int64 nbr)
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
tstring string::totstr(float nbr)
{
	tchar      str[16];
	_sntprintf(str, SIZEOF(str), _T("%.2f"), nbr);
	return     str;
}

// ----------------------------------------------------------------------------
tstring string::totstr(int nbr)
{
	tchar  str[16];
	_itot (nbr, str, 10);
	return str;
}

// ----------------------------------------------------------------------------
tstring string::totstr(ulong nbr)
{
	tchar  str[16];
	_ultot(nbr, str, 10);
	return str;
}

#ifdef _UNICODE
// ----------------------------------------------------------------------------
tstring string::totstr(castring& str)
{
	return CharToWChar(str);
}

// ----------------------------------------------------------------------------
tstring string::totstr(cwstring& str)
{
	return str;
}

// ----------------------------------------------------------------------------
astring string::toastr(ctstring& str)
{
	return WCharToChar(str);
}

// ----------------------------------------------------------------------------
wstring string::towstr(ctstring& str)
{
	return str;
}

#else // _UNICODE

// ----------------------------------------------------------------------------
tstring string::totstr(castring& str)
{
	return str;
}

// ----------------------------------------------------------------------------
tstring string::totstr(cwstring& str)
{
	return WCharToChar(str);
}

// ----------------------------------------------------------------------------
astring string::toastr(ctstring& str)
{
	return str;
}

// ----------------------------------------------------------------------------
wstring string::towstr(ctstring& str)
{
	return CharToWChar(str);
}

#endif // _UNICODE

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring string::astrlwr(castring& str)
{
	LPSTR   tmp = _strdup(str.c_str());
	_strlwr(tmp);
	astring ret = tmp;
	free   (tmp);
	return  ret;
}

// ----------------------------------------------------------------------------
wstring string::wstrlwr(cwstring& str)
{
	LPWSTR  tmp = _wcsdup(str.c_str());
	_wcslwr(tmp);
	wstring ret = tmp;
	free   (tmp);
	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring string::split(ctstring& path, bool bdrv, bool bdir, bool bfnm, bool bext)
{
	return split(path.c_str(), bdrv, bdir, bfnm, bext);
}

// ----------------------------------------------------------------------------
tstring string::split(LPCTSTR path, bool bdrv, bool bdir, bool bfnm, bool bext)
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
void string::split(ctstring& path, LPTSTR drv, LPTSTR dir, LPTSTR fnm, LPTSTR ext)
{
	split(path.c_str(), drv, dir, fnm, ext);
}

// ----------------------------------------------------------------------------
void string::split(LPCTSTR path, LPTSTR drv, LPTSTR dir, LPTSTR fnm, LPTSTR ext)
{
	_tsplitpath(path, drv, dir, fnm, ext);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring string::strip(ctstring& str)
{
	size_t beg = str.find_first_not_of(_T(' '));
	size_t end = str.find_last_not_of (_T(' '));
	bool   ok  = beg != tstring::npos && end != tstring::npos && end > beg;
	return ok  ? str.substr(beg, end-beg+1) : str;
}

// ----------------------------------------------------------------------------
tstring string::strip(LPCTSTR str)
{
	tstring ret = str;
	return  strip(ret);
}

// ----------------------------------------------------------------------------
astring string::astrip(castring& str)
{
	size_t beg = str.find_first_not_of(' ');
	size_t end = str.find_last_not_of (' ');
	bool   ok  = beg != astring::npos && end != astring::npos && end > beg;
	return ok  ? str.substr(beg, end-beg+1) : str;
}

// ----------------------------------------------------------------------------
astring string::astrip(LPCSTR str)
{
	astring ret = str;
	return  astrip(ret);
}

// ----------------------------------------------------------------------------
wstring string::wstrip(cwstring& str)
{
	size_t beg = str.find_first_not_of(L' ');
	size_t end = str.find_last_not_of (L' ');
	bool   ok  = beg != wstring::npos && end != wstring::npos && end > beg;
	return ok  ? str.substr(beg, end-beg+1) : str;
}

// ----------------------------------------------------------------------------
wstring string::wstrip(LPCWSTR str)
{
	wstring ret = str;
	return  wstrip(ret);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring string::CharToWChar(castring& astr)
{
	return CharToWChar(astr.c_str());
}

// ----------------------------------------------------------------------------
wstring string::CharToWChar(LPCSTR astr)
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
astring string::WCharToChar(cwstring& wstr)
{
	return WCharToChar(wstr.c_str());
}

// ----------------------------------------------------------------------------
astring string::WCharToChar(LPCWSTR wstr)
{
	int     len  = wcslen(wstr);
	char*   astr = new char[len+2];
	for( int c   = 0; c <   len+1; c++ )
		astr[c]  = (char)wstr[c];
	astring ret  = astr;
	delete  []     astr;
	return  ret;
}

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
#ifndef _string_h_
#define _string_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace string
{

bool ciLessThan(ctstring& s1, ctstring& s2);

unsigned int tcshash(ctstring& str);
unsigned int tcshash(LPCTSTR   str);

array<BYTE> fromhext(ctstring& str, int skip);
tstring     fromhext(ctstring& str);

tstring atohext(const BYTE* chr);
tstring wtohext(const BYTE* chr);

tstring tohext (const BYTE* data,  ulong size, tchar fill);
tstring tohext (const array<BYTE>& data, tchar fill);

tstring toattr (ulong     attr);
tstring todate (FILETIME  date);
tstring tohext (ctstring& str);
tstring tosize (int64     nbr);
tstring totstr (int       nbr);
tstring totstr (float     nbr);
tstring totstr (ulong     nbr);
tstring totstr (castring& str);
tstring totstr (cwstring& str);
astring toastr (ctstring& str);
wstring towstr (ctstring& str);

astring astrlwr(castring& str);
wstring wstrlwr(cwstring& str);

#ifdef _UNICODE
#define tstrlwr wstrlwr
#else
#define tstrlwr astrlwr
#endif

tstring split(ctstring& path, bool  bdrv=false, bool  bdir=false, bool  bfnm=false, bool  bext=false);
tstring split(LPCTSTR   path, bool  bdrv=false, bool  bdir=false, bool  bfnm=false, bool  bext=false);
void    split(ctstring& path, LPTSTR drv,       LPTSTR dir,       LPTSTR fnm,       LPTSTR ext);
void    split(LPCTSTR   path, LPTSTR drv,       LPTSTR dir,       LPTSTR fnm,       LPTSTR ext);

tstring  strip(ctstring& str);
tstring  strip(LPCTSTR   str);
astring astrip(castring& str);
astring astrip(LPCSTR    str);
wstring wstrip(cwstring& str);
wstring wstrip(LPCWSTR   str);

wstring CharToWChar(castring& astr);
wstring CharToWChar(LPCSTR    astr);
astring WCharToChar(cwstring& wstr);
astring WCharToChar(LPCWSTR   wstr);

};

#ifdef  _UNICODE
#define  TCHARTOWCHAR(t) t
#define  WCHARTOTCHAR(t) t
#else
#define  TCHARTOWCHAR(t) string::CharToWChar(t).c_str()
#define  WCHARTOTCHAR(t) string::WCharToChar(t).c_str()
#endif

#endif

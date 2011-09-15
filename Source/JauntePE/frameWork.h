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
#ifndef _frameWork_h_
#define _frameWork_h_

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define _WIN95
#define _WIN98
#define _WIN2K
#define _WINXP

// for a Windows 95 build
#ifdef  _WIN95
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0400
#define _WIN32_WINNT   0x0400
#define _WIN32_WINDOWS 0x0400
#endif

// for a Windows 98 build
#ifdef  _WIN98
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0410
#define _WIN32_WINNT   0x0400
#define _WIN32_WINDOWS 0x0410
#endif

// for a Windows 2000 build
#ifdef  _WIN2K
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0500
#define _WIN32_WINNT   0x0500
#define _WIN32_WINDOWS 0x0500
#define _WINNT
#endif

// for a Windows XP build
#ifdef  _WINXP
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0501
#define _WIN32_WINNT   0x0501
#define _WIN32_WINDOWS 0x0501
#define _WINNT
#endif

#define _WIN32_IE      0x0600

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma  warning(disable:4251)
#pragma  warning(disable:4530)
#pragma  warning(disable:4786)

#define _CRT_SECURE_NO_WARNINGS       //
//#define _CRT_NON_CONFORMING_SWPRINTFS //

#include <windows.h>
#include <tchar.h>

// CodeBlocks 10.05 included mingw version

#if __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
#include <stdlib.h>
#include <ctype.h>
#endif

// workaround for VC++ 6.0 "var scope in for statement" non-standard behavior

#if _MSC_VER == 1200
#define for if(0);else for
#endif

// ----------------------------------------------------------------------------
#include <algorithm>
#include <string>
#include <vector>
#include <list>
#include <map>

#define  array                       std::vector
#define  stdlist                     std::list
#define  stdmap                      std::map
#define  citerator                   const_iterator

typedef  std::string                 astring;
typedef  std::wstring                wstring;

class astringi : public astring
{
public:
	astringi() : astring() {}
	astringi(const astring& p) { assign(p); }

	bool operator ==(const astringi& p) const { return _stricmp(c_str(), p.c_str()) == 0; }
	bool operator < (const astringi& p) const { return _stricmp(c_str(), p.c_str()) <  0; }
};

class wstringi : public wstring
{
public:
	wstringi() : wstring() {}
	wstringi(const wstring& p) { assign(p); }

	bool operator ==(const wstringi& p) const { return _wcsicmp(c_str(), p.c_str()) == 0; }
	bool operator < (const wstringi& p) const { return _wcsicmp(c_str(), p.c_str()) <  0; }
};

#ifdef  _UNICODE
typedef  wstring                     tstring;
typedef  wstringi                    tstringi;
#else
typedef  astring                     tstring;
typedef  astringi                    tstringi;
#endif

#define  tchar                       TCHAR
#define  int64                       __int64
#define  uchar                       unsigned char
#define  wchar                       wchar_t
#define  uint                        unsigned int
#define  ulong                       unsigned long
typedef  array<uchar>                bytes;

#define  castring              const astring
#define  cwstring              const wstring
#define  ctstring              const tstring

#define  castringi             const astringi
#define  cwstringi             const wstringi
#define  ctstringi             const tstringi

typedef  array<astring>              astrings;
typedef  array<astring>::iterator    astringIt;
typedef  array<astring>::citerator  castringIt;
#define  castrings             const astrings

typedef  array<astringi>             astringsi;
typedef  array<astringi>::iterator   astringiIt;
typedef  array<astringi>::citerator castringiIt;
#define  castringsi            const astringsi

typedef  array<wstring>              wstrings;
typedef  array<wstring>::iterator    wstringIt;
typedef  array<wstring>::citerator  cwstringIt;
#define  cwstrings             const wstrings

typedef  array<wstringi>             wstringsi;
typedef  array<wstringi>::iterator   wstringiIt;
typedef  array<wstringi>::citerator cwstringiIt;
#define  cwstringsi            const wstringsi

typedef  array<tstring>              tstrings;
typedef  array<tstring>::iterator    tstringIt;
typedef  array<tstring>::citerator  ctstringIt;
#define  ctstrings             const tstrings

typedef  array<tstringi>             tstringsi;
typedef  array<tstringi>::iterator   tstringiIt;
typedef  array<tstringi>::citerator ctstringiIt;
#define  ctstringsi            const tstringsi

// ----------------------------------------------------------------------------
#ifdef  _UNICODE
#define  GPASUFFIX  "W"
#else
#define  GPASUFFIX  "A"
#endif

#define  SIZEOF(a)  (sizeof(a)/sizeof(a[0]))

#ifndef  max
#define  max(a, b)  (((a) > (b)) ? (a) : (b))
#endif

#ifndef  min
#define  min(a, b)  (((a) < (b)) ? (a) : (b))
#endif

#define PATHSEP  _T("\\")
#define PATHSEPC _T('\\')

#endif

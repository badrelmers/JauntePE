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

#define _WIN32_IE      0x0600      // for hooked shell api functions

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma  warning (disable:4251)
#pragma  warning (disable:4530)
#pragma  warning (disable:4786)

#define _CRT_SECURE_NO_WARNINGS       //

#define  WIN32_NO_STATUS           // so winnt.h doesn't define nt status macros
#include <windows.h>

#define  SIZEOF(x) ((int)sizeof(x)/(int)sizeof(x[0]))
#define  MAXPATH     1024
#define  HMOD        HMODULE
#define  DWRD        DWORD
#define  DPTR        DWORD_PTR
#define  HFIL        HFILE
#define  HINS        HINSTANCE
#define  HNDL        HANDLE
#define  HRES        HRESULT
#define  LPVD        LPVOID
#define  LRES        LRESULT
#define  NTST        NTSTATUS
#define  SC_H        SC_HANDLE
#define  ULNG        ULONG

#define  UINT8       unsigned char
#define  UINT16      unsigned short
#define  UINT32      unsigned int
#define  QWORD       ULONGLONG
#define  LODWORD(l) ((DWORD)(l))
#define  HIDWORD(l) ((DWORD)(((QWORD)(l) >> 32) & 0xFFFFFFFF))

#ifdef  _MSC_VER
#define  fnline   __forceinline
#else
#define  fnline     inline
#endif

#include <stdio.h>
#include <algorithm>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>

#ifndef  min
#define  min(X, Y)  ((X) < (Y) ? (X) : (Y))
#endif
#ifndef  max
#define  max(X, Y)  ((X) > (Y) ? (X) : (Y))
#endif

typedef std::string                           astring;
typedef std::wstring                          wstring;

typedef const std::string                    castring;
typedef const std::wstring                   cwstring;

typedef std::list<astring>                    astrings;
typedef std::list<wstring>                    wstrings;

typedef const std::list<astring>             castrings;
typedef const std::list<wstring>             cwstrings;

typedef std::list<astring>::iterator          astringIt;
typedef std::list<wstring>::iterator          wstringIt;

typedef std::list<astring>::const_iterator   castringIt;
typedef std::list<wstring>::const_iterator   cwstringIt;

typedef std::set<astring>                     astringsS;
typedef std::set<wstring>                     wstringsS;

typedef const std::set<astring>              castringsS;
typedef const std::set<wstring>              cwstringsS;

typedef std::set<astring>::iterator           astringSIt;
typedef std::set<wstring>::iterator           wstringSIt;

typedef std::set<astring>::const_iterator    castringSIt;
typedef std::set<wstring>::const_iterator    cwstringSIt;

typedef std::vector<astring>                  astringsA;
typedef std::vector<wstring>                  wstringsA;

typedef const std::vector<astring>           castringsA;
typedef const std::vector<wstring>           cwstringsA;

typedef std::vector<astring>::iterator        astringAIt;
typedef std::vector<wstring>::iterator        wstringAIt;

typedef std::vector<astring>::const_iterator castringAIt;
typedef std::vector<wstring>::const_iterator cwstringAIt;

struct astriless : public std::binary_function<astring, astring, bool>
{
	bool operator()(castring& x, castring& y) const
	{
		return _stricmp(x.c_str(), y.c_str()) < 0;
	}
};

struct wstriless : public std::binary_function<wstring, wstring, bool>
{
	bool operator()(cwstring& x, cwstring& y) const
	{
		return _wcsicmp(x.c_str(), y.c_str()) < 0;
	}
};

class astringsSI : public std::set<astring, astriless> {};
class wstringsSI : public std::set<wstring, wstriless> {};

typedef astringsSI::const_iterator castringSIIt;
typedef wstringsSI::const_iterator cwstringSIIt;

#endif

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
#ifndef __Framework_h__
#define __Framework_h__
#pragma once

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define _WIN95
#define _WIN98
#define _WIN2K
#define _WINXP

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef  _WIN95
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0400
#define _WIN32_WINNT   0x0400
#define _WIN32_WINDOWS 0x0400
#endif

// ----------------------------------------------------------------------------
#ifdef  _WIN98
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0410
#define _WIN32_WINNT   0x0400
#define _WIN32_WINDOWS 0x0410
#endif

// ----------------------------------------------------------------------------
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

// ----------------------------------------------------------------------------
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
#pragma warning(disable:4251) // due to thread-safety changes to stl code
#pragma warning(disable:4530) // due to disabling of handling of C++ exceptions
#pragma warning(disable:4786) // due to long var names in stl templates

#define _CRT_SECURE_NO_WARNINGS       //
//#define _CRT_NON_CONFORMING_SWPRINTFS //

#include <windows.h>
#include <windowsx.h>
#include <tchar.h>
//#include <fstream>
#include <stdio.h>
#include <string>
#include <vector>

// workaround for VC++ 6.0 "var scope in for statement" non-standard behavior

#if _MSC_VER == 1200
#define for if(0);else for
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define  array                      std::vector
#define  citerator            const_iterator

typedef  std::string                astring;
typedef  std::wstring               wstring;

#ifdef  _UNICODE
typedef  wstring                    tstring;
#else
typedef  astring                    tstring;
#endif

#define  ctstring             const tstring

typedef  array<tstring>             tstrings;
typedef  array<tstring>::iterator   tstringIt;
typedef  array<tstring>::iterator  ctstringIt;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define SIZEOF(x)     (sizeof(x)/sizeof(x[0]))

#undef  MAX_PATH
#define MAX_PATH       1024

#define BCAL  BOOL     CALLBACK
#define LRES  LRESULT  CALLBACK
#define ICAL  int      CALLBACK

#define QWORD unsigned __int64

#endif

// --------------------------------------------------------------------
//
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
// --------------------------------------------------------------------

#ifndef _frameWork_h_
#define _frameWork_h_

#define   WINVER        0x0501
#define  _WIN32_WINNT   0x0501
#define  _WIN32_WINDOWS 0x0501
#define  _WIN32_IE      0x0600
#define  _WINNT

#pragma   warning(disable:4251)
#pragma   warning(disable:4530)
#pragma   warning(disable:4786)

#include <windows.h>
#include <tchar.h>
#include <string>
#include <vector>
#include <map>

#if      _MSC_VER == 1200
#define   for if(0);else for
#endif

typedef   std::string           astring;
typedef   std::wstring          wstring;
#define   stdmap                std::map

typedef   std::vector<astring>  astrings;
typedef   std::vector<wstring>  wstrings;

#ifdef _UNICODE
typedef   wstring               tstring;
#else
typedef   astring               tstring;
#endif

typedef   std::vector<tstring>  tstrings;
typedef   const tstring        ctstring;
typedef   const tstrings       ctstrings;

#define   ARRAYOF(a)           sizeof(a)/sizeof(a[0])

#endif

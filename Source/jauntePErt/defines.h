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

#ifdef  BLDANSI
#undef  BLDUNICODE
#undef  CPS
#undef  _T
#undef  tstring
#undef  tstrings
#undef  tstringIt
#undef  LPTSTR
#undef  LPCTSTR
#undef  tcscpy
#undef  tcscat
#undef  tcslen
#undef  tcstok
#undef  tcsnicmp
#undef  LogIt
#undef  LogRet
#undef  gregprof
#undef  PIPENAME
#undef  s_tzDllPath
#undef  s_tzExePath
#define CPS         "A"
#define _T(x)       x
#define tstring     astring
#define tstrings    astrings
#define tstringIt   astringIt
#define LPTSTR      LPSTR
#define LPCTSTR     LPCSTR
#define tcscpy      strcpy
#define tcscat      strcat
#define tcslen      strlen
#define tcstok      strtok
#define tcsnicmp    strnicmp
#define LogIt       LogItA
#define LogRet      LogRetA
#define gregprof    gregprofA
#define PIPENAME    PIPENAMEA
#define s_tzDllPath s_azDllPath
#define s_tzExePath s_azExePath
#endif

#ifdef  BLDUNICODE
#undef  BLDANSI
#undef  CPS
#undef  _T
#undef  tstring
#undef  tstrings
#undef  tstringIt
#undef  LPTSTR
#undef  LPCTSTR
#undef  tcscpy
#undef  tcscat
#undef  tcslen
#undef  tcstok
#undef  tcsnicmp
#undef  LogIt
#undef  LogRet
#undef  gregprof
#undef  PIPENAME
#undef  s_tzDllPath
#undef  s_tzExePath
#define CPS         L"W"
#define _T(x)       L ## x
#define tstring     wstring
#define tstrings    wstrings
#define tstringIt   wstringIt
#define LPTSTR      LPWSTR
#define LPCTSTR     LPCWSTR
#define tcscpy      wcscpy
#define tcscat      wcscat
#define tcslen      wcslen
#define tcstok      wcstok
#define tcsnicmp    wcsnicmp
#define LogIt       LogItW
#define LogRet      LogRetW
#define gregprof    gregprofW
#define PIPENAME    PIPENAMEW
#define s_tzDllPath s_wzDllPath
#define s_tzExePath s_wzExePath
#endif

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
#pragma  comment(lib, "shlwapi")

#include "sstring.h"
#include <shlwapi.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int sstring::Find(const tstring& str, const tstring& substr)
{
	size_t ret    = tstring::npos;
	size_t lenstr = str.size();
	size_t lensub = substr.size();

	if( lenstr && lensub )
	{
		for( size_t i = 0; i < lenstr-lensub+1; i++ )
		{
			if( _tcsnicmp(str.c_str()+i, substr.c_str(), lensub) == 0 )
			{
				ret = i;
				break;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool sstring::Find(const tstrings& strs, const tstring& str)
{
	bool found = false;

	for( ctstringIt it = strs.begin(); it != strs.end(); ++it )
	{
		if( _tcsicmp(str.c_str(), it->c_str()) == 0 )
		{
			found = true;
			break;
		}
	}

	return found;
}

// ----------------------------------------------------------------------------
tstring sstring::GetDlgItemText(HWND hDlg, UINT id)
{
	HWND    hWnd = id ? GetDlgItem(hDlg, id) : hDlg;
	int     len  = GetWindowTextLength(hWnd);
	tstring retText;

	if( len )
	{
		TCHAR* text = new TCHAR[len+2];
		GetWindowText(hWnd, text, len+1);
		retText = text;
		delete [] text;
	}

	return retText;
}

// ----------------------------------------------------------------------------
tstring sstring::Number(int nbr)
{
	TCHAR  snbr[32];
	return tstring(_itot(nbr, snbr, 10));
}

// ----------------------------------------------------------------------------
tstring sstring::Number(UINT nbr)
{
	TCHAR  snbr[32];
	return tstring(_ultot(nbr, snbr, 10));
}

// ----------------------------------------------------------------------------
void sstring::SetDlgItemPath(HWND hDlg, UINT id, ctstring& path)
{
	PathSetDlgItemPath(hDlg, id, path.c_str());
}

// ----------------------------------------------------------------------------
tstring sstring::sprintf(LPCTSTR fmt, ...)
{
	va_list  args;
	va_start(args, fmt);

#ifdef _UNICODE
	WCHAR* buf = new WCHAR[4096];
	_vsnwprintf(buf, 4096, fmt, args);
#else
	CHAR*  buf = new  CHAR[4096];
	_vsnprintf (buf, 4096, fmt, args);
#endif

	va_end(args);

	tstring ret = buf;

	delete [] buf;

	return ret;
}

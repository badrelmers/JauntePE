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
#ifndef _sstring_h_
#define _sstring_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class sstring
{
public:
	static int     Find(const tstring&  str,  const tstring& substr);
	static bool    Find(const tstrings& strs, const tstring& str);
	static tstring GetDlgItemText(HWND hDlg, UINT id);
	static tstring Number(int  nbr);
	static tstring Number(UINT nbr);
	static void    SetDlgItemPath(HWND hDlg, UINT id, ctstring& path);
	static tstring sprintf(LPCTSTR fmt, ...);

	inline static bool tstringGreater(ctstring& s1, ctstring& s2)
	{
		return _tcsicmp(s1.c_str(), s2.c_str()) <= 0;
	};
};

#endif

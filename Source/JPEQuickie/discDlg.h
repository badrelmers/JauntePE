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
#ifndef _discDlg_h_
#define _discDlg_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK DiscDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

tstring DiscGetDirPath(ctstring& _path, int s);
HKEY    DiscGetRegHKEY(ctstring& _path, LPCTSTR* _subs=NULL);
tstring DiscGetRegPath(ctstring& _path);

#endif

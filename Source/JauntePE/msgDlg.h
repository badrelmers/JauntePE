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
#ifndef _msgDlg_h_
#define _msgDlg_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace msgDlg
{

int Show(HWND hWnd, ctstring& text, ctstring& caption, UINT type, HFONT hFont, ctstring* check=NULL, bool* checked=NULL);
int Show(HWND hWnd, LPCTSTR   text, LPCTSTR   caption, UINT type, HFONT hFont, LPCTSTR   check,      bool* checked=NULL);

};

#endif

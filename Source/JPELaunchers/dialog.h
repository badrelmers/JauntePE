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
#ifndef _dialog_h_
#define _dialog_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class dialog
{
//protected:
public:
	static tstring GetCtlTabName(HWND hCtl);
	static bool    GetDlgItemChek(HWND hDlg, UINT id);
	static tstring GetWndClass(HWND hWnd);
	static tstring GetWndText(HWND hWnd);

	static void    ShowHelp(HWND hDlg, LPARAM lParam, bool useDlg);
	static void    ShowLocale(HWND hDlg, bool tabbed=false);
	static void    ShowLocaleTabs(HWND hCtl, LPCTSTR prefix=NULL);

	static void    KillHelp();
};

#endif

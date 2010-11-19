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
#ifndef _help_h_
#define _help_h_

#include "frameWork.h"
#include "main.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace help
{

bool Init(HWND hPar, HMODULE hMod, int maxW, tstrings& wndTxts, keyvals& helpers);
BOOL GetHelp(HWND hDlg, UINT uMsg,  WPARAM wParam, LPARAM lParam, UINT msgID=0);
BOOL GetHelp(HWND hDlg, UINT ctlID, UINT msgID);

};

#endif

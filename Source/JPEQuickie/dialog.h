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
namespace dialog
{

void BtnCheck(HWND hDlg, UINT ctlID, bool* check);
void BtnCheck(HWND hDlg, UINT ctlID, BYTE* check);
void BtnCheck(HWND hDlg, UINT ctlID, bool  check);
void BtnCheck(HWND hDlg, UINT ctlID, BYTE  check);
bool BtnCheck(HWND hDlg, UINT ctlID);
void SetIcon (HWND hDlg, UINT icoID);
void SetTabVS(HWND hDlg);

};

#endif

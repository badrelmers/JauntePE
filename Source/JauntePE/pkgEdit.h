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
#ifndef _pkgEdit_h_
#define _pkgEdit_h_

#include "frameWork.h"
#include "main.h" // must go here to get TESTADVPAGES (needs redesign)
#include <shlobj.h>
#include <shlwapi.h>
#include "commctrlx.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace pkgEdit
{

#ifdef TESTADVPAGES
void Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc, uint showAdvID, bool showAdvanced);
#else
void Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc);
#endif

bool Popup();

tstring GetJPESpecialFolder(int folder);
bool    IsPathIncluded(ctstring& path);
bool    IsPathMerged(ctstring& path);

//#ifdef TESTADVPAGES
//void    ShowAdvanced(HWND hPSDlg); // called when "showAdvID" is received
//#endif
};

#endif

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
#include "main.h" // needed for pkgcfg, which needs to be moved elsewhere
#include <shlobj.h>
#include <shlwapi.h>
#include "commctrlx.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace pkgEdit
{

enum regtype
{
	rtCustom       = -1,
	rtNone         =  0,
	rtBasic        =  1,
	rtBasicPlus    =  2,
	rtRestricted   =  3,
	rtSandbox      =  4,
	rtReadonly     =  5,
	rtReadonlyPlus =  6,
};

void Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc, uint showAdvID, bool showAdvanced, HFONT hFont);
bool Popup(tstring& pkgname, pkgcfg& package);

tstring GetJPESpecialFolder(int folder);
int     GetRegType(const pkgcfg& package);
LPARAM  GetUniqueKey(HWND hList);

bool    IsPathIncluded(ctstring& path, const pkgcfg& package);
bool    IsPathMerged  (ctstring& path, const pkgcfg& package);

void    SetSpecialsPortability(pkgcfg& package, ctstring& sfn, ctstring& spath, bool newredird);

};

#endif

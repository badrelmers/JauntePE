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
#ifndef _pkgMake_h_
#define _pkgMake_h_

#include "frameWork.h"
#include "main.h"

#include <shlwapi.h>
#include "commctrlx.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace pkgMake
{

void Init(HMODULE hModule,  HWND   hDlg,    void*  PropSheetProc,  void*    WizardDlgProc, void* BasicDlgProc, HFONT hFont);
bool PopupNewAll (pkgData&  pdata, pkgApp&  papp,  pkgDocs& pdocs, pkgFnts& pfont, LPCTSTR title);
bool PopupAddAll (pkgApp&   papp,  pkgDocs& pdocs, pkgFnts& pfont, LPCTSTR  title);
bool PopupAddApp (pkgApp&   papp,  LPCTSTR  title);
bool PopupAddDoc (pkgDocs&  pdocs, LPCTSTR  title);
bool PopupAddFont(pkgFnts&  pfont, LPCTSTR  title);
bool PopupSelApp (tstrings& exes,  bool     launchers);

};

#endif

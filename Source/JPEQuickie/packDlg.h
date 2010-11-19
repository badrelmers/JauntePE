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
#ifndef _packDlg_h_
#define _packDlg_h_

#include "frameWork.h"
#include "main.h"

enum pkgType
{
	ptInvalid   = -1,
	ptNormal    =  0,
	ptFullOpt   =  1, // fully optimized
	ptPartOpt   =  2, // partially optimized
//	ptInitOpt   =  5, // init (startup) optimized
	ptDiscovery =  3, // discovery ready
	ptQuickies  =  4  // 
};

struct packDlgParms
{
	pkgType  type;
	tstring  name;
	tstring  path;
	tstrings exes;
	bool     inexe;  // store the config in the launcher
	bool     bestrt; // auto-choose the best runtime build
	bool     optbeg; // optimize the app's startup via HookInitExclude/Include usage
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK PackDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

#endif

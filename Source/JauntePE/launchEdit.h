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
#ifndef _launchEdit_h_
#define _launchEdit_h_

#include "frameWork.h"
#include "main.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace launchEdit
{

struct prefs
{
	bool operator !=(const prefs& p) const
	{
		return launcher != p.launcher || lpath != p.lpath || ipath != p.ipath || iindx != p.iindx;
	}

	pkgLauncher launcher;
	tstring     lpath;    // launcher's path
	tstring     ipath;    // launcher icon's path
	int         iindx;    // launcher icon's icon index
};

void Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc, HFONT hFont);
bool Popup(prefs* newPrefs);

};

#endif

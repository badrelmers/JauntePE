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
#ifndef _pkgsList_h_
#define _pkgsList_h_

#include "frameWork.h"

#define  SANDBOX _T("<default>")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct package
{
	tstring name;
	tstring appl;
	tstring runs;
	tstring prcs;
	HICON   hIco;
	int     nico;
	int     aico;
	UINT    hash;
};

typedef stdlist<package>                  packages;
typedef stdlist<package>::iterator        packageIt;
typedef stdlist<package>::const_iterator cpackageIt;

// ----------------------------------------------------------------------------
void PkgsList(HWND hPkgs, int numCols, packages& pkgs);

#endif

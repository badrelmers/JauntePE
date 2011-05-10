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
#ifndef _path_h_
#define _path_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace path
{

tstring  AbsToRelDir (ctstring& iniFile, ctstring& absDir);
tstring  AbsToRelFile(ctstring& iniFile, ctstring& relFile);
tstring  RelPathToAbs(ctstring& absDir,  ctstring& relPath);
bool     Exists      (ctstring& path);
bool     Exists      (LPCTSTR   path);
bool     IsApp       (ctstring& path);
bool     IsApp       (LPCTSTR   path);
bool     IsDir       (ctstring& path);
bool     IsDir       (LPCTSTR   path);
ulong    Attr        (ctstring& path);
ulong    Attr        (LPCTSTR   path);
FILETIME Date        (ctstring& path);
FILETIME Date        (LPCTSTR   path);
int64    Size        (ctstring& path);
int64    Size        (LPCTSTR   path);

};

#endif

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
#ifndef _shell_h_
#define _shell_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace shell
{

void    StartLinks(bool internal=false);
void    StopLinks(bool internal=false);

bool    FileOps(SHFILEOPSTRUCT& fo, bool showWait, bool showUI);
void    GetLinkInfo(ctstring& pathLink, tstring* pathExe=NULL, tstring* pathWork=NULL, tstring* pathArgs=NULL, tstring* linkDesc=NULL, tstring* pathIco=NULL, int* icon=NULL);
void    SetLinkInfo(ctstring& pathLink, tstring* pathExe=NULL, tstring* pathWork=NULL, tstring* pathArgs=NULL, tstring* linkDesc=NULL, tstring* pathIco=NULL, int* icon=NULL);

tstring GetSpecialFolder(int s, bool abbrev);
int     GetSpecialFolder(ctstring& path);
int     GetSpecialFolder(ctstring& path, tstring& subfold);
int     GetSpecialFolderGood(int ret);
int     GetSpecialFolderName(ctstring& name);
tstring GetSpecialFolderPath(int s);

};

#endif

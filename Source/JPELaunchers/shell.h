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
class shell
{
public:
	static void    StartLinks();
	static void    StopLinks ();

	static void    AppStartLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName, int userFolder, int commonFolder);
	static bool    BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, LPTSTR folder);
	static HRESULT CreateLink(LPCTSTR pathExe, LPCTSTR pathWork, LPCTSTR pathLink, LPCTSTR linkDesc);
	static void    DesktopLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName);
	static void    FolderLink(bool makeLink, LPCTSTR pathExe, LPCTSTR pathWork, LPCTSTR appName, int folderType);
	static bool    NotifyIcon(DWORD uMsg, NOTIFYICONDATA* nid);
	static void    ProgramLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName);
	static void    StartMenuLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName);
	static void    StartupLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName);

	static void    GetLinkInfo(LPCTSTR pathLink, LPTSTR  pathExe, LPTSTR  pathWork=NULL, LPTSTR  pathArgs=NULL, LPTSTR  linkDesc=NULL, LPTSTR  pathIco=NULL, int* icon=NULL);
	static void    SetLinkInfo(LPCTSTR pathLink, LPCTSTR pathExe, LPCTSTR pathWork,      LPCTSTR pathArgs,      LPCTSTR linkDesc,      LPCTSTR pathIco,      int  icon);
};

#endif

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
#ifndef _discoverWiz_h_
#define _discoverWiz_h_

#include "frameWork.h"
#include "profile.h"
#include "tray.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class discoverWiz
{
public:

	static bool DoWizardBeg(HINSTANCE hInstance, HWND hWnd, tray* pTray);
	static bool DoWizardEnd(HINSTANCE hInstance, HWND hWnd, tray* pTray);

private:
	static BOOL CALLBACK Dialog0Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog1Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog2Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

	static void    Dlg1BuildList(HWND hDlg, const tstrings& list, const tstringIt& liste, const tstrings& addl);
	static tstring GetListItem(HWND hLst, int item, tstring* type);

	static void    GetIniRegKey(tstring& path);
	static bool    SetIniRegKey(tstring& path);
	static void    RegKeyExtract(HKEY pKey, LPCTSTR skey, LPCTSTR subKey, profile& ini);

	static HINSTANCE ghInstance;
	static tray*     gpTray;
};

#endif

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
#ifndef _tray_h_
#define _tray_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class tray
{
public:
	tray();
	void  SetIcon  (HICON   hIcon);
	void  SetIconID(UINT    uID);
	void  SetID    (UINT    uID);
	void  SetMenu  (HMENU   hMenu,     UINT   uDefaultID=-1, UINT uExitID=0);
	void  SetMenu  (UINT    uID,       UINT   uDefaultID=-1, UINT uExitID=0);
	void  SetMsg   (UINT    uCallback, UINT   uDummy);
	void  SetPopup (HWND    hWndPopup);
	void  SetTip   (LPCTSTR szTooltip);
	void  SetWnd   (HWND    hWndMain,  HWND   hWndPopup, bool showOnClick=true);
	void  AddIcon  ();
	void  ModIcon  ();
	void  DelIcon  ();
	void  Callback (WPARAM  wParam,    LPARAM lParam);

private:
	void  Message  (UINT    uMsg);

	HICON m_hIcon;
	HMENU m_hMenu;
	HWND  m_hWndMain;
	HWND  m_hWndPopup;
	UINT  m_uID;
	UINT  m_uCallbackMsg;
	UINT  m_uDummyMsg;
	UINT  m_uDefaultID;
	UINT  m_uExitID;
	TCHAR m_szTooltip[MAX_PATH];
	bool  m_trackingMenu;
	bool  m_showOnClick;
};

#endif

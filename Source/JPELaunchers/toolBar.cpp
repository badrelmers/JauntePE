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
#include "toolBar.h"

HINSTANCE toolBar::hInst;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
toolBar::toolBar()
{
	hCtl      = NULL;
	wstyle    = WS_CHILD;
	wexStyle  = 0;
	bstyle    = CCS_TOP;
	bexStyle  = 0;
	showText  = false;
	smallIcon = true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void toolBar::Styles(DWORD _wstyle, DWORD _wexStyle, DWORD _bstyle, DWORD _bexStyle, bool _showText, bool _smallIcon)
{
	wstyle    = _wstyle | WS_CHILD;
	wexStyle  = _wexStyle;
	bstyle    = _bstyle;
	bexStyle  = _bexStyle;
	showText  = _showText;
	smallIcon = _smallIcon;
}

// ----------------------------------------------------------------------------
void toolBar::Create(HWND hPar, int id, int x, int y, int w, int h)
{
	INITCOMMONCONTROLSEX  icce = { sizeof(icce), ICC_BAR_CLASSES };
	InitCommonControlsEx(&icce);

	hCtl = CreateWindowEx(wexStyle, TOOLBARCLASSNAME, NULL, wstyle | bstyle,
						  x, y, w, h, hPar, (HMENU)id, hInst, NULL);

//	SetView(vstyle);

//	SetExtendedListViewStyle(lexStyle);
}

// ----------------------------------------------------------------------------
void toolBar::Attach(HWND hWnd)
{
	hCtl = hWnd;
}

// ----------------------------------------------------------------------------
void toolBar::Delete()
{
	buttonIL.Delete();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void toolBar::AddIcons(const array<HICON>& icons)
{
	int w = GetSystemMetrics(smallIcon ? SM_CXSMICON : SM_CXICON);
	int h = GetSystemMetrics(smallIcon ? SM_CYSMICON : SM_CYICON);
	int n = (int)icons.size();

	buttonIL.Create(w, h);

	int  i;
	for( i = 0; i < n; i++ )
		buttonIL.Append(icons[i]);

	SendMessage(hCtl, TB_SETIMAGELIST, 0, (LPARAM)buttonIL.hIL());

	for( i = 0; i < n; i++ )
		DestroyIcon(icons[i]);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool toolBar::AddButtons(const array<TBBUTTON>& buttons) const
{
	SendMessage(hCtl, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);

	TBBUTTON* pButtons = new TBBUTTON[buttons.size()];

	for( size_t b = 0; b < buttons.size(); b++ )
		pButtons[b] = buttons[b];

	bool ret = SendMessage(hCtl, TB_ADDBUTTONS, buttons.size(), (LPARAM)pButtons) == TRUE;

	SendMessage(hCtl, TB_AUTOSIZE, 0, 0);

	delete [] pButtons;

	return ret;
}

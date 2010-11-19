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
#ifndef _toolBar_h_
#define _toolBar_h_

#include "frameWork.h"
#include "imageList.h"

#define HINST HINSTANCE

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class toolBar
{
public:
	toolBar();

	static void  Init(HINST _hInstance) { hInst = _hInstance; };
	static HINST hInstance()            { return hInst; };

	void Styles(DWORD _wstyle, DWORD _wexStyle, DWORD _bstyle, DWORD _bexStyle, bool _showText, bool _smallIcon);
	void Create(HWND hPar, int id, int x, int y, int w, int h);
	void Attach(HWND hWnd);
	void Delete();

	void AddIcons  (const array<HICON>&    icons);
	bool AddButtons(const array<TBBUTTON>& buttons) const;

private:
	static HINST hInst;

	HWND      hCtl;
	DWORD     wstyle;
	DWORD     wexStyle;
	DWORD     bstyle;
	DWORD     bexStyle;
	bool      showText;
	bool      smallIcon;

	imageList buttonIL;
};

#endif

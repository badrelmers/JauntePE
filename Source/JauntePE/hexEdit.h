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
#ifndef _hexEdit_h_
#define _hexEdit_h_

//#include "ListItem.h"
#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class hexEdit
{
public:
	static bool Init(HWND hDlg, UINT idPlacemat, UINT idControl, tstring* str, bool canAdjLen, bool view, TCHAR fill);
	static void GetData();

private:
	static void    Caret(HWND hWnd);
	static LRESULT HandleMouseWheel(HWND hWnd, WPARAM wParam, LPARAM lParam, bool checkMP);
	static bool    KeyIsDown(UINT keyCode);
	static void    Paint(HDC hWC, HWND hWnd);
	static void    PaintCaret(HDC hDC);
	static void    Pos(bool right);
	static void    ToNextChar(HWND hWnd);
	static void    ToPrevChar(HWND hWnd);

	static LRESULT CALLBACK Proc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

#endif

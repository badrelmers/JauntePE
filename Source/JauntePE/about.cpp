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
#include "about.h"
#include "resource.h"
#include "graphics.h"
#include "dialog.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace about
{

BOOL CALLBACK AboutDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef BOOL (CALLBACK *tdBasicDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE        ghModule       = NULL;
HWND           ghDlg          = NULL;
tdBasicDlgProc gpBasicDlgProc = NULL;
HFONT          ghFont         = NULL;

}; // namespace about

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void about::Init(HMODULE hModule, HWND hDlg, void* BasicDlgProc, HFONT hFont)
{
	ghModule       =  hModule;
	ghDlg          =  hDlg;
	gpBasicDlgProc = (tdBasicDlgProc)BasicDlgProc;
	ghFont         =  hFont;
}

// ----------------------------------------------------------------------------
bool about::Popup()
{
//	DialogBox(ghModule, MAKEINTRESOURCE(IDD_ABOUT_NEW), ghDlg, AboutDlgProc);
	dlg::CreateModal(ghModule, ghDlg, IDD_ABOUT_NEW, AboutDlgProc, 0, ghFont);
	return true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK about::AboutDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			HICON hIcon = gfx::LoadIcon(ghModule, IDI_MAIN, true,  64);
			SendDlgItemMessage(hDlg, IDC_ABOUT_ICON, STM_SETICON, (WPARAM)hIcon, 0);
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

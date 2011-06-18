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
#include "launchEdit.h"
#include "resource.h"
#include "dialog.h"

#include <shlwapi.h>
#include "commctrlx.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace launchEdit
{

BOOL CALLBACK LaunchDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef BOOL (CALLBACK *tdBasicDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE        ghModule       = NULL;
HWND           ghDlg          = NULL;
tdBasicDlgProc gpBasicDlgProc = NULL;

}; // namespace launchEdit

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchEdit::Init(HMODULE hModule, HWND hDlg, void* BasicDlgProc)
{
	ghModule       =  hModule;
	ghDlg          =  hDlg;
	gpBasicDlgProc = (tdBasicDlgProc)BasicDlgProc;
}

// ----------------------------------------------------------------------------
bool launchEdit::Popup(pkgLauncher* newPrefs)
{
	return DialogBoxParam(ghModule, MAKEINTRESOURCE(IDD_LAUNCH_PREFS), ghDlg, LaunchDlgProc, (LPARAM)newPrefs) == IDOK;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK launchEdit::LaunchDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgLauncher* pPrefs = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			static  LPCTSTR prios[] = { _T("Normal"), _T("Idle"),   _T("High"),      _T("Realtime")  };
			static  LPCTSTR types[] = { _T("Normal"), _T("Hidden"), _T("Minimized"), _T("Maximized") };
			tstring text;

			dlg::Init(hDlg);

			pPrefs = (pkgLauncher*)lParam;

			for( size_t p = 0; p < SIZEOF(prios); p++ )
			{
				text = main::LoadText(prios[p]);
				SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_SETCURSEL, 0, 0);

			for( size_t t = 0; t < SIZEOF(types); t++ )
			{
				text = main::LoadText(types[t]);
				SendDlgItemMessage(hDlg, IDC_TYPE, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			SendDlgItemMessage(hDlg, IDC_TYPE, CB_SETCURSEL, 0, 0);

			if( pPrefs )
			{
				SetDlgItemPath(hDlg, IDC_NAME,    pPrefs->name.c_str());
				SetDlgItemPath(hDlg, IDC_EXENAME, pPrefs->lexe.c_str());
				SetDlgItemPath(hDlg, IDC_PATH,    pPrefs->apath.c_str());
				dlg::SetCtlTxt(hDlg, IDC_PARAMS,  pPrefs->parms);
				dlg::SetCtlTxt(hDlg, IDC_RTPATH,  pPrefs->paths);

				SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_SETCURSEL, pPrefs->priority, 0);
				SendDlgItemMessage(hDlg, IDC_TYPE,     CB_SETCURSEL, pPrefs->wtype,    0);
			}

			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 50, 0);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pPrefs )
			{
				pPrefs->name     = dlg::GetCtlTxt(hDlg, IDC_NAME);
				pPrefs->parms    = dlg::GetCtlTxt(hDlg, IDC_PARAMS);
				pPrefs->paths    = dlg::GetCtlTxt(hDlg, IDC_RTPATH);
				pPrefs->lexe     = dlg::GetCtlTxt(hDlg, IDC_EXENAME);

				pPrefs->priority = SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_GETCURSEL, 0, 0);
				pPrefs->wtype    = SendDlgItemMessage(hDlg, IDC_TYPE,     CB_GETCURSEL, 0, 0);
			}
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

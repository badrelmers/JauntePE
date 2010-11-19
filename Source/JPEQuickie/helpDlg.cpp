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
#include "helpDlg.h"
#include "resource.h"
#include "help.h"
#include "main.h"
#include "path.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK SHlpDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND hShoHlp  =   NULL;
RECT hShoRect = { 0, 0, 0, 0 };

// ----------------------------------------------------------------------------
BOOL CALLBACK HelpDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			tstring eol   = _T("\r\n");
			tstring split = eol + eol + eol;
			HWND    hHelp = GetDlgItem(hDlg, IDC_HELPTEXT);
			tstring sHelp =   main::LoadText(IDS_HELPTEXT1) + split +
							  main::LoadText(IDS_HELPTEXT2) + split +
							  main::LoadText(IDS_HELPTEXT3) + eol;
			SetWindowText(hHelp, sHelp.c_str());
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_SHOWPOPUP:
						{
							if( hShoHlp == NULL )
							{
								hShoHlp =  CreateDialogParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_SHOHLP), NULL, SHlpDlgProc, (LPARAM)hCtl);
								EnableWindow(hCtl, FALSE);
							}
						}
						break;

					case IDC_HELPDOCS:
						{
//							tstring html = path::RelPathToAbs(gRuntime.dir, gProps.htmPath);
							tstring html = gProps.htmPath;
							tstring docs = gRuntime.dir + _T("\\help\\jpequickie.html");

							if( html.size() && path::IsApp(html) )
								ShellExecute(NULL, NULL, html.c_str(), docs.c_str(), NULL, SW_SHOW);
							else
								ShellExecute(NULL, NULL, docs.c_str(), NULL, NULL, SW_SHOW);
						}
						break;
					}
				}
				break;
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK SHlpDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool init = true;
	static HWND hCtl = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			hCtl = (HWND)lParam;

			int     ww, wh;
			tstring eol   = _T("\r\n");
			tstring split = eol + eol + eol;
			tstring title = gRuntime.apptitl + main::GetWindowText(hDlg);
			HWND    hHelp = GetDlgItem(hDlg, IDC_HELPTEXT);
			tstring sHelp =   main::LoadText(IDS_HELPTEXT1) + split +
							  main::LoadText(IDS_HELPTEXT2) + split +
							  main::LoadText(IDS_HELPTEXT3) + eol;

			SetWindowText(hHelp, sHelp.c_str());
			SetWindowText(hDlg,  title.c_str());

			if( (ww=hShoRect.right-hShoRect.left) && (wh=hShoRect.bottom-hShoRect.top) )
				SetWindowPos(hDlg, NULL, hShoRect.left, hShoRect.top, ww, wh, 0);

			ShowWindow(hDlg, SW_SHOW);

			init = false;
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_CLOSE:
		{
			DestroyWindow(hDlg);
		}
		break;

	case WM_DESTROY:
		{
			EnableWindow(hCtl, TRUE);
			hShoHlp = NULL;
			hCtl = NULL;
			init = true;
		}
		break;

	case WM_MOVE:
		{
			if( !init )
				GetWindowRect(hDlg, &hShoRect);
		}
		break;

	case WM_SIZE:
		{
			if( wParam == SIZE_MAXIMIZED || wParam == SIZE_RESTORED )
			{
				SetWindowPos (GetDlgItem(hDlg, IDC_HELPTEXT), NULL, 0, 0, LOWORD(lParam), HIWORD(lParam), SWP_NOMOVE | SWP_NOZORDER);
				GetWindowRect(hDlg, &hShoRect);
			}
		}
		break;
	}

	return ret;
}

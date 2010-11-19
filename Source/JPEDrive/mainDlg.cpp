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
#include "mainDlg.h"
#include "driveDlg.h"
#include "helpDlg.h"
#include "resource.h"
#include "afxres.h"
#include "dialog.h"
#include "help.h"
#include "main.h"

#include <commctrl.h>

// ----------------------------------------------------------------------------
LRESULT CALLBACK MsgFilterProc(int nCode, WPARAM wParam, LPARAM lParam);

static HWND   ghDlg    = NULL;
static HACCEL ghAccel  = NULL;
static HHOOK  ghMFHook = NULL;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK MainDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND hPar = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			hPar  = GetParent(hDlg);

			HMODULE hMod  =   GetModuleHandle(NULL);
			HWND    hTab  =   GetDlgItem(hDlg, IDC_TAB);
			TCITEM  tci   = { TCIF_TEXT | TCIF_PARAM };
			tstring title =   gRuntime.apptitl + main::GetWindowText(hDlg);

			struct tab
			{
				UINT    strID;
				UINT    dlgID;
				DLGPROC proc;
				HWND    hTab;
			};

			tab tabs[] =
			{
				IDS_TABDRIVE, IDD_DRIVE, DriveDlgProc, NULL,
				IDS_TABHELP,  IDD_HELP,  HelpDlgProc,  NULL,
				IDS_TABABOUT, IDD_ABOUT, ChldDlgProc,  NULL
			};

			RECT wr;
//			GetWindowRect(hPar, &wr);
			wr.left  = 0;
			wr.right = 375;
			int maxW = (wr.right-wr.left)*4/5;

			ghDlg    = hDlg;
			ghAccel  = LoadAccelerators(hMod, MAKEINTRESOURCE(IDR_MAIN));
			ghMFHook = SetWindowsHookEx(WH_MSGFILTER, MsgFilterProc, NULL, GetCurrentThreadId());

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText(hDlg, title.c_str());
			help::Init(hPar, hMod, maxW, gWndTxts, gHelpers);

			for( int t = 0; t < SIZEOF(tabs); t++ )
			{
				tstring  tab = main::LoadText(tabs[t].strID);
				tabs[t].hTab = CreateDialogParam(hMod, MAKEINTRESOURCE(tabs[t].dlgID), hDlg, tabs[t].proc, lParam);

				if( tabs[t].hTab ) SetWindowLong(tabs[t].hTab, GWL_ID, tabs[t].dlgID);

				tci.pszText = (LPTSTR)tab.c_str();
				tci.lParam  = (LPARAM)tabs[t].hTab;
				TabCtrl_InsertItem(hTab, t, &tci);
			}

			NMHDR nmh = { hTab, IDC_TAB, TCN_SELCHANGE };
			SendMessage(hDlg, WM_NOTIFY, IDC_TAB, (LPARAM)&nmh);

			ret = FALSE;
		}
		break;

	case WM_CLOSE:
	case WM_DESTROY:
		{
			UnhookWindowsHookEx(ghMFHook);
			DestroyAcceleratorTable(ghAccel);
			PostQuitMessage(0);
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_NOTIFY:
		{
			UINT   ctlID = wParam;
		    NMHDR* pNMH  = (NMHDR*)lParam; 

			switch( ctlID )
			{
			case IDC_TAB:
				{
					switch( pNMH->code )
					{
					case TCN_SELCHANGE:
						{
							int ntab  =  TabCtrl_GetItemCount(pNMH->hwndFrom);
							int ctab  =  TabCtrl_GetCurSel   (pNMH->hwndFrom);
							if( ctab != -1 )
							{
								TCITEM tci = { TCIF_PARAM };
								TabCtrl_GetItem(pNMH->hwndFrom, ctab, &tci);

								if( tci.lParam )
								{
									SetWindowPos((HWND)tci.lParam, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
									ShowWindow((HWND)tci.lParam, SW_NORMAL);
									SetActiveWindow((HWND)tci.lParam);
									SetFocus((HWND)tci.lParam);
								}

								for( int t = 0; t < ntab; t++ )
								{
									if( t != ctab )
									{
										TabCtrl_GetItem(pNMH->hwndFrom, t, &tci);
										if( tci.lParam )
											ShowWindow((HWND)tci.lParam, SW_HIDE);
									}
								}
							}
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			if( hCtl  == NULL && (msgID == 0 || msgID == 1) )
				msgID =  BN_CLICKED;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					TCITEM tci  = { TCIF_PARAM };
					HWND   hTab =   GetDlgItem(hDlg, IDC_TAB);
					int    ntab =   TabCtrl_GetItemCount(hTab);

					for( int t = ntab-1; t >= 0; t-- )
					{
						TabCtrl_GetItem(hTab, t, &tci);
						if( tci.lParam )
							SendMessage((HWND)tci.lParam, uMsg, wParam, lParam);
					}

					switch( ctlID )
					{
					case IDOK:
					case IDCANCEL:
					case ID_APP_EXIT:
						{
							if( hPar )
								DestroyWindow(hDlg);
							else
								EndDialog(hDlg, wParam);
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
LRESULT CALLBACK MsgFilterProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	if( nCode >= 0 && ghDlg && ghAccel && GetForegroundWindow() == ghDlg &&
		TranslateAccelerator(ghDlg, ghAccel, (MSG*)lParam) )
		return TRUE;

	return CallNextHookEx(ghMFHook, nCode, wParam, lParam);
}

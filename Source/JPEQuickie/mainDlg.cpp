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
#include "portDlg.h"
#include "qwksDlg.h"
#include "optsDlg.h"
#include "helpDlg.h"
#include "resource.h"
#include "afxres.h"
#include "dialog.h"
#include "help.h"
#include "main.h"
#include "path.h"

#include <shlobj.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND TabCtrl_GethDlg(HWND hCtl, int ctab)
{
	HWND hDlg  =  NULL;
	if(  ctab != -1 )
	{
		TCITEM  tci = { TCIF_PARAM, 0, 0, 0, 0, 0, 0 };
		TabCtrl_GetItem(hCtl, ctab, &tci);
		hDlg        = (HWND)tci.lParam;
	}
	return hDlg;
}

// ----------------------------------------------------------------------------
void SwitchToTab(HWND hCtl, int ctab, bool setcur=false)
{
	if( setcur ) TabCtrl_SetCurSel(hCtl, ctab);
	HWND hDlg =  TabCtrl_GethDlg  (hCtl, ctab);
	if(  hDlg )
	{
		SetWindowPos(hDlg, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		SendMessage(hDlg, WM_CHANGETAB, 0, 0);
		ShowWindow(hDlg, SW_NORMAL);
		SetActiveWindow(hDlg);
		SetFocus(hDlg);
	}

	int  ntab  = TabCtrl_GetItemCount(hCtl);
	for( int t = 0; t < ntab; t++ )
	{
		if( t != ctab )
		{
			TCITEM  tci = { TCIF_PARAM, 0, 0, 0, 0, 0, 0 };
			TabCtrl_GetItem(hCtl, t, &tci);
			if( hDlg    =   TabCtrl_GethDlg(hCtl, t) )
				ShowWindow(hDlg, SW_HIDE);
		}
	}
}

// ----------------------------------------------------------------------------
void ReflectToTabs(HWND hCtl, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	HWND hTPg;
	int  ntab = TabCtrl_GetItemCount(hCtl);

	for( int tab = ntab-1; tab >= 0; tab-- )
	{
		if( hTPg = TabCtrl_GethDlg(hCtl, tab) )
			SendMessage(hTPg, uMsg, wParam, lParam);
	}
}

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
			hPar = GetParent(hDlg);

			HMODULE hMod  =   GetModuleHandle(NULL);
			HWND    hTab  =   GetDlgItem(hDlg, IDC_TAB);
			TCITEM  tci   = { TCIF_TEXT | TCIF_PARAM, 0, 0, 0, 0, 0, 0 };
//			tstring title =   gRuntime.apptitl + main::GetWindowText(hDlg);
			tstring title =   (gProps.lastQwk.size() ? gProps.lastQwk : _T("<new>")) + _T(" - ") + gRuntime.apptitl;

			struct tab
			{
				UINT    strID;
				UINT    dlgID;
				DLGPROC proc;
				HWND    hTab;
			};

			tab tabs[] =
			{
				IDS_TABQUICKIE,  IDD_QUICKIE,  PortDlgProc, NULL,
				IDS_TABQUICKIES, IDD_QUICKIES, QwksDlgProc, NULL,
				IDS_TABSETTINGS, IDD_SETTINGS, OptsDlgProc, NULL,
				IDS_TABHELP,     IDD_HELP,     HelpDlgProc, NULL,
				IDS_TABABOUT,    IDD_ABOUT,    ChldDlgProc, NULL
			};

			RECT wr;
//			GetWindowRect(hPar, &wr);
			wr.left  = 0;
			wr.right = 375;
			int maxW = (wr.right-wr.left)*4/5;

			help::Init(hPar, hMod, maxW, gWndTxts, gHelpers);
			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

			for( size_t t = 0; t < SIZEOF(tabs); t++ )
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
			PostQuitMessage(0);
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_QUICKSEL:
		{
			HWND hQwk = GetDlgItem(hDlg, IDD_QUICKIE);
			SendMessage(hQwk, WM_QUICKSEL, 0, 0);
			SwitchToTab(GetDlgItem(hDlg, IDC_TAB), 0, true);
		}
		break;

/*	case WM_MENUSELECT:
		{
			if( LOWORD(wParam) == ID_HELP && (HMENU)lParam == GetMenu(hDlg) )
			{
				// the main menu's ? item was clicked
				// this is my own "context sensitive" "titlebar button"
				RECT wr;
				GetWindowRect(hDlg, &wr);
//				PostMessage  (hDlg, WM_SYSCOMMAND, SC_CONTEXTHELP, MAKELPARAM(wr.left, wr.top));
//				return DefWindowProc(hDlg, WM_SYSCOMMAND, SC_CONTEXTHELP, MAKELPARAM(wr.left, wr.top));
//				return DefDlgProc   (hDlg, WM_SYSCOMMAND, SC_CONTEXTHELP, MAKELPARAM(wr.left, wr.top));
//				ReflectToTabs(GetDlgItem(hDlg, IDC_TAB), WM_SYSCOMMAND, SC_CONTEXTHELP, MAKELPARAM(wr.left, wr.top));
				HWND hCtl = GetDlgItem(hDlg, IDC_TAB);
				int  ctab = TabCtrl_GetCurSel(hCtl);
				HWND hTab = TabCtrl_GethDlg  (hCtl, ctab);
				SendMessage(hTab, WM_SYSCOMMAND, SC_CONTEXTHELP, MAKELPARAM(wr.left, wr.top));
				break;
			}
		}
		break;*/

//	case WM_SYSCOMMAND:
//		{
//			ReflectToTabs(GetDlgItem(hDlg, IDC_TAB), uMsg, wParam, lParam);
//		}
//		break;

	case WM_INITMENUPOPUP:
		{
			if( HIWORD(lParam) ) break;      // window menu
//			if( LOWORD(lParam) == 5 ) break; // the "context sensitive" menu

			ReflectToTabs(GetDlgItem(hDlg, IDC_TAB), uMsg, wParam, lParam);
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
							SwitchToTab(pNMH->hwndFrom, TabCtrl_GetCurSel(pNMH->hwndFrom));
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

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDOK:
					case IDCANCEL:
					case IDC_BUILD:
					case ID_APP_EXIT:
						{
							ReflectToTabs(GetDlgItem(hDlg, IDC_TAB), uMsg, wParam, lParam);

							if( ctlID != IDC_BUILD )
							{
								if( hPar )
									DestroyWindow(hDlg);
								else
									EndDialog(hDlg, wParam);
							}
						}
						break;

					case ID_TOOLS_LOGGER:
					case ID_TOOLS_REGGER:
					case ID_TOOLS_SNAPSHOT:
					case ID_TOOLS_TOKENIZER:
					case ID_TOOLS_CONFIGURE:
						{
							static UINT    ctls[] = { ID_TOOLS_LOGGER, ID_TOOLS_REGGER, ID_TOOLS_SNAPSHOT, ID_TOOLS_TOKENIZER, ID_TOOLS_CONFIGURE   };
							static LPCTSTR apps[] = {      _T("Logger"),    _T("Regger"),    _T("SnapShot"),    _T("Tokenizer"),    _T("Configure") };

							for( size_t c = 0; c < SIZEOF(ctls); c++ )
							{
								if( ctls[c] == ctlID )
								{
									tstring app = gRuntime.dir + _T("\\JPE") + apps[c] + _T(".exe");

									if( path::IsApp(app) )
										ShellExecute(NULL, NULL, app.c_str(), NULL, NULL, SW_SHOW);

									break;
								}
							}
						}
						break;

					case ID_FILE_OPEN:
					case ID_FILE_OPEN_PORTABLE:
						{
							HWND hTab = GetDlgItem     (hDlg, IDC_TAB);
							HWND hDlg = TabCtrl_GethDlg(hTab, 0);
							if(  hDlg )
							{
								bool selApp = ctlID == ID_FILE_OPEN;
								UINT btnID  = selApp ? IDC_SELAPP : IDC_SELQUICKIE;
								SwitchToTab(hTab, 0, true);
								PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(btnID, BN_CLICKED), (LPARAM)GetDlgItem(hDlg, btnID));
							}
						}
						break;

					case ID_TAB_QUICKIE:
					case ID_TAB_QUICKIES:
					case ID_TAB_SETTINGS:
					case ID_TAB_HELP:
					case ID_TAB_ABOUT:
					case ID_HELP_USING:
					case ID_APP_ABOUT:
						{
							static UINT ctls[] = { ID_TAB_QUICKIE, ID_TAB_QUICKIES, ID_TAB_SETTINGS, ID_TAB_HELP, ID_TAB_ABOUT, ID_HELP_USING, ID_APP_ABOUT };
							static int  tabs[] = { 0,              1,               2,               3,           4,            3,             4 };

							for( size_t c = 0; c < SIZEOF(ctls); c++ )
							{
								if( ctls[c] == ctlID )
								{
									SwitchToTab(GetDlgItem(hDlg, IDC_TAB), tabs[c], true);
									break;
								}
							}
						}
						break;

					case ID_HELP_FINDER: // contents
						{
							tstring html = gProps.htmPath;
							tstring docs = gRuntime.dir + _T("\\help\\jpequickie.html");

							if( html.size() && path::IsApp(html) )
								ShellExecute(NULL, NULL, html.c_str(), docs.c_str(), NULL, SW_SHOW);
							else
								ShellExecute(NULL, NULL, docs.c_str(), NULL, NULL, SW_SHOW);
						}
						break;

					case ID_HELP_INDEX:
						{
						}
						break;

					default:
						{
							// reflect the command as-is to the quickie tab
							HWND hTab = GetDlgItem     (hDlg, IDC_TAB);
							HWND hDlg = TabCtrl_GethDlg(hTab, 0);
							if(  hDlg )
							{
								SwitchToTab(hTab, 0, true);
								PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(ctlID, BN_CLICKED), 0);
							}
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

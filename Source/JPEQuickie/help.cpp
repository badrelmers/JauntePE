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
#include "help.h"

#include <shlwapi.h>
#include <shlobj.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace help
{

LRESULT CALLBACK HelpWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

const   LPCTSTR   helpWndProc = _T("HelpWndProc");
static  HWND      ghHelpTTip  = NULL;
static  HWND      ghHelpCtl   = NULL;
static  tstrings* gpWndTxts   = NULL;
static  keyvals*  gpHelpers   = NULL;
static  UINT      gHelpMsgID  = 0;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool Init(HWND hPar, HMODULE hMod, int maxW, tstrings& wndTxts, keyvals& helpers)
{
	gpWndTxts = &wndTxts;
	gpHelpers = &helpers;

	if( ghHelpTTip == NULL )
	{
		ghHelpTTip =  CreateWindow(TOOLTIPS_CLASS, NULL, TTS_ALWAYSTIP | TTS_BALLOON | TTS_NOPREFIX, 0, 0, 0, 0, hPar, NULL, hMod, NULL);

		if( ghHelpTTip )
		{
			SendMessage(ghHelpTTip, TTM_SETDELAYTIME,   TTDT_INITIAL, 0);
			SendMessage(ghHelpTTip, TTM_SETDELAYTIME,   TTDT_AUTOPOP, MAKELONG(30*1000, 0));
			SendMessage(ghHelpTTip, TTM_SETMAXTIPWIDTH, 0,            maxW);
		}
	}

	return ghHelpTTip != NULL;
}

// ----------------------------------------------------------------------------
BOOL GetHelp(HWND hDlg, UINT ctlID, UINT msgID)
{
	RECT     wr;
	HELPINFO hi = { sizeof(hi), HELPINFO_WINDOW, ctlID, GetDlgItem(hDlg, ctlID), 0, 0, 0 };

	GetCursorPos(&hi.MousePos);
	GetWindowRect((HWND)hi.hItemHandle, &wr);

	if( hi.MousePos.x < wr.left || hi.MousePos.x > wr.right ||
		hi.MousePos.y < wr.top  || hi.MousePos.y > wr.bottom )
		SetCursorPos((wr.right+wr.left)/2, (wr.top+wr.bottom)/2);

	return GetHelp(hDlg, 0, 0, (LPARAM)&hi, msgID);
}

// ----------------------------------------------------------------------------
BOOL GetHelp(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT msgID)
{
	HELPINFO* pHI = (HELPINFO*)lParam;
	tstring   msg;

	gHelpMsgID = msgID;

	if( pHI )
	{
		switch( pHI->iContextType )
		{
		case HELPINFO_WINDOW:
			{
				HWND hCtl = (HWND)pHI->hItemHandle;

				if( hCtl )
				{
					if( !GetProp(hDlg, helpWndProc) )
					{
						LONG prevWndProc =  GetWindowLong(hDlg,  GWL_WNDPROC);
						SetProp      (hDlg, helpWndProc, (HANDLE)prevWndProc);
						SetWindowLong(hDlg, GWL_WNDPROC, (LONG)  HelpWndProc);
					}

					if( ghHelpTTip )
					{
						ghHelpCtl   =   hCtl;
						TOOLINFO ti = { sizeof(ti), TTF_IDISHWND | TTF_SUBCLASS | TTF_TRANSPARENT, hDlg, (UINT)hCtl, 0, 0, 0, 0, NULL, LPSTR_TEXTCALLBACK, 0 };
						SendMessage(ghHelpTTip, TTM_ADDTOOL, 0, (LPARAM)&ti);
					}
				}
			}
			break;

		case HELPINFO_MENUITEM:
			{
			}
			break;
		}
	}

	return TRUE;
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK HelpWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	WNDPROC prevWndProc = (WNDPROC)GetProp(hWnd, helpWndProc);

	switch( uMsg )
	{
	case WM_NOTIFY:
		{
			UINT    ctlID = wParam;
		    NMHDR*  pNMH  = (NMHDR*)lParam;

			switch( pNMH->code )
			{
			case TTN_POP:
				{
					if( ghHelpCtl )
						ghHelpCtl = NULL;
				}
				break;

			case TTN_GETDISPINFO:
				{
					static LPCTSTR clsss[] = { _T("Combobox"), _T("Edit"), _T("Listbox"), _T("RichEdit"), _T("SysListView32"), _T("SysTreeView32") };
					NMTTDISPINFO*  pNMTTDI = (NMTTDISPINFO*)lParam;
					HWND           hCtl    = (HWND)pNMH->idFrom;
					bool           tabctl  =  false;
					tchar          clss[80];
					static tstring msg;

					if( hCtl == ghHelpCtl )
					{
						if( gHelpMsgID )
						{
							msg               = main::LoadText(gHelpMsgID);
							msg               = main::LoadText(msg.c_str());
							pNMTTDI->lpszText = (LPTSTR)msg.c_str();
							pNMTTDI->hinst    = NULL;
							break;
						}

						GetClassName(hCtl, clss, SIZEOF(clss));

						if( _tcsicmp(clss, _T("SysTabControl32")) == 0 )
						{
/*							int t  =  TabCtrl_GetCurSel(hCtl);
							if( t != -1 )
							{
								tchar  txt[80];
								TCITEM tci = { TCIF_TEXT, 0, 0, txt, SIZEOF(txt) };
								if( TabCtrl_GetItem(hCtl, t, &tci) )
								{
								}
							}*/
							tabctl = true;
						}
						else
						{
							for( size_t c = 0; c < SIZEOF(clsss); c++ )
							{
								if( _tcsicmp(clss, clsss[c]) == 0 )
								{
									hCtl = GetWindow(hCtl, GW_HWNDPREV);
									break;
								}
							}
						}

						if( tabctl )
						{
							msg = _T("TabControl");
						}
						else
						{
							msg           =  main::GetWindowText(hCtl);
							tstring sProp =  gRuntime.appname + _T("WndTxt");
							int     index = (int)GetProp(hCtl, sProp.c_str());

							if( gpWndTxts && index && (size_t)index-1 < gpWndTxts->size() )
								msg       =  gpWndTxts->at(index-1);
						}

						keyvalIt it = gpHelpers->find(msg);

						if( it != gpHelpers->end() )
						{
							msg = it->second;
						}
						else
							msg = _T("No help available for \"") + msg + _T("\"");

						msg               = main::LoadText(msg.c_str());
						pNMTTDI->lpszText = (LPTSTR)msg.c_str();
						pNMTTDI->hinst    = NULL;
					}
					else
					{
						msg               = _T("");
						pNMTTDI->lpszText = NULL;
						pNMTTDI->hinst    = NULL;
					}
				}
				break;
			}
		}
		break;
	}

	return CallWindowProc(prevWndProc, hWnd, uMsg, wParam, lParam);
}

}; // help namespace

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
#include "optsDlg.h"
#include "cfgsDlg.h"
#include "resource.h"
#include "dialog.h"
#include "string.h"
#include "help.h"
#include "main.h"

#include <commctrl.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK OptsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool okayd = false;

	BOOL   ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			okayd = false;
			ret   = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			tstring cfg = gProps.config.size() && gProps.config[0] != _T('_') ? gProps.config : _T("Generic") + gProps.config;

			dialog::BtnCheck(hDlg, IDC_NOPROMPTS,    &gProps.noPrompts);
			dialog::BtnCheck(hDlg, IDC_DELINSTFILES, &gProps.delInsts);
			dialog::BtnCheck(hDlg, IDC_EXCTEMP,      &gProps.excTemp);
			dialog::BtnCheck(hDlg, IDC_REUSEAPP,     &gProps.reuseApp);
			dialog::BtnCheck(hDlg, IDC_USEDEFAULT,   &gProps.useDefault);
//			SetDlgItemText  (hDlg, IDC_DEFCONFIG,     gProps.config.c_str());
			SetDlgItemText  (hDlg, IDC_DEFCONFIG,     cfg.c_str());

			HWND     hCats =   GetDlgItem(hDlg, IDC_INSTALL_CAT);
			HWND     hList =   GetDlgItem(hDlg, IDC_INSTALL_LIST);
			LVCOLUMN lvc   = { LVCF_TEXT, 0, 0, _T("Identifying String"), 0, 0, 0, 0 };

			ListView_InsertColumn(hList, 0, &lvc);
//			ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
			ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);
			ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE_USEHEADER);

			LPCTSTR cats[] = { _T("Comment"), _T("FileDescription"), _T("InternalName"), _T("OriginalFilename"), _T("Manifest"), _T("Path") };

			for( size_t c = 0; c < SIZEOF(cats); c++ )
				SendMessage(hCats, CB_ADDSTRING, 0, (LPARAM)cats[c]);

			SendMessage(hCats, CB_SETCURSEL, 0, 0);
			SendMessage(hDlg,  WM_COMMAND,   MAKEWPARAM(IDC_INSTALL_CAT, CBN_SELCHANGE), (LPARAM)hCats);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_CHANGETAB:
		{
			dialog::BtnCheck(hDlg, IDC_NOPROMPTS,  &gProps.noPrompts);
			dialog::BtnCheck(hDlg, IDC_USEDEFAULT, &gProps.useDefault);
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
					case IDC_NOPROMPTS:
					case IDC_DELINSTFILES:
					case IDC_EXCTEMP:
					case IDC_REUSEAPP:
					case IDC_USEDEFAULT:
						{
							dialog::BtnCheck(hDlg, ctlID);
						}
						break;

					case IDC_BROWSE:
						{
							tstring      cfg;
							cfgsDlgParms parms;
							tstring      cfgm = _T("_*.ini");
							tstring      cfgd = gRuntime.dir + CONFGPTH;
							HMODULE      hMod = GetModuleHandle(NULL);
							bool         fnd  = main::FindFiles(cfgd.c_str(), cfgm.c_str(), parms.cfgs);
							tstringIt    cIt  = parms.cfgs.begin(), eIt = parms.cfgs.end();

							for( ; cIt != eIt; ++cIt )
							{
								 cfg    = string::split(cIt->c_str(), false, false, true, false);
								*cIt    = cfg;
							}

							parms.useD  =  false;
							parms.desc  = _T("One or more JauntePE generic configurations were found and are listed below. Your current default has been highlighted.");
							bool  okay  =  DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_CONFIGS), hDlg, CfgsDlgProc, (LPARAM)&parms) == IDOK;
							if(   okay  && parms.cfgs.size() == 1 )
							{
								gProps.config = parms.cfgs.front();
								cfg           = gProps.config.size() && gProps.config[0] != _T('_') ? gProps.config : _T("Generic") + gProps.config;
								SetDlgItemText (hDlg, IDC_DEFCONFIG, cfg.c_str());
							}
						}
						break;

					case IDOK:
					case IDCANCEL:
						{
							if( okayd == false )
							{
								okayd =  true;
								SendMessage(GetParent(hDlg), uMsg, wParam, lParam);
								okayd =  false;
							}
						}
						break;
					}
				}
				break;

			case CBN_SELCHANGE:
				{
					switch( ctlID )
					{
					case IDC_INSTALL_CAT:
						{
							tchar  cat[1024];
							int    i     =  -1;
							LVITEM lvi   = { LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
							HWND   hList =   GetDlgItem(hDlg, IDC_INSTALL_LIST);
							int    len   =   GetDlgItemText(hDlg, IDC_INSTALL_CAT, cat, SIZEOF(cat));
							int    c     =   SendDlgItemMessage(hDlg, IDC_INSTALL_CAT, CB_GETCURSEL, 0, 0);
							if(    c     ==  CB_ERR ) break;

							ListView_DeleteAllItems(hList);

							for( keyvalIt it = gIsInsts.begin(); it != gIsInsts.end(); ++it )
							{
								if( _tcsnicmp(cat, it->first.c_str(), len) == 0 )
								{
									lvi.pszText = (LPTSTR)it->second.c_str();
									i = ListView_InsertItem(hList, &lvi);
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

	case WM_NOTIFY:
		{
			UINT   ctlID = wParam;
		    NMHDR* pNMH  = (NMHDR*)lParam;

			switch( ctlID )
			{
			case IDC_INSTALL_LIST:
				{
					switch( pNMH->code )
					{
					case LVN_ITEMACTIVATE:
						{
							bool okay = ListView_GetSelectedCount(pNMH->hwndFrom) > 0;

							if( okay )
							{
								int i  =  ListView_GetNextItem(pNMH->hwndFrom, (WPARAM)-1, LVNI_ALL | LVNI_SELECTED);
								if( i != -1 )
								{
//									main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL);
									help::GetHelp(hDlg, ctlID, IDS_ERRNOIMPL);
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
	}

	return ret;
}

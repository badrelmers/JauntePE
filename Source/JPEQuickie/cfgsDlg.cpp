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
#include "cfgsDlg.h"
#include "resource.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
#include "main.h"
#include "help.h"
#include "path.h"

#include <shlobj.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int CALLBACK CfgsSortDefs(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK CfgsSortName(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK CfgsSortVers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK CfgsSortDesc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

BOOL CALLBACK InfoDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
BOOL CALLBACK CfgsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static cfgsDlgParms* parms = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms = (cfgsDlgParms*)lParam;

			size_t     c, t, i;
			tchar      desc[1024];
			tstring    cfg, col, name, vers;

			tstring    title  =   gRuntime.apptitl + main::GetWindowText(hDlg);
			HWND       hList  =   GetDlgItem(hDlg, IDC_LIST);
			tstring    base   =   gRuntime.dir + CONFGDIR;
			LVCOLUMN   lvc    = { LVCF_TEXT, LVCFMT_LEFT, 0, NULL, 0,  0, 0, 0 };
			LVITEM     lvi    = { LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM, 0, 0, 0, 0, NULL, 0, 0, NULL, 0 };
			UINT       cols[] = { IDS_CFGNAME, IDS_CFGVERS, IDS_CFGDESC };
			int        sel    =  -1;

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

//			ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
			ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);

			for( c = 0; c < SIZEOF(cols); c++ )
			{
				col          = main::LoadText(cols[c]);
				lvc.iSubItem = c;
				lvc.iOrder   = c;
				lvc.pszText  = (LPTSTR)col.c_str();
				ListView_InsertColumn(hList, c, &lvc);
			}

			if( parms )
			{
				if( parms->useD == false )
				{
					HWND hCtl   =  GetDlgItem(hDlg, IDC_USEDEFAULT);
					ShowWindow  (hCtl, SW_HIDE);
					EnableWindow(hCtl, FALSE);
				}

				if( parms->desc.size() )
					SetDlgItemText(hDlg, IDC_DESCRIPTION, parms->desc.c_str());

//				parms->cfgs.push_back(gProps.config);

				tstringIt sIt = std::find(parms->cfgs.begin(), parms->cfgs.end(), gProps.config);

				if( sIt == parms->cfgs.end() )
					parms->cfgs.push_back(gProps.config);

				c = 0;
				for( tstringIt cIt = parms->cfgs.begin(); cIt != parms->cfgs.end(); ++cIt, c++ )
				{
					t = tstring::npos;
					if( (t = cIt->rfind(_T('_'))) != tstring::npos )
					{
						if( t == 0 )
						{
							name = _T("Generic");
							vers = cIt->substr(t+1);
						}
						else
						{
							name = cIt->substr(0,t);
							vers = cIt->substr(t+1);
						}
					}
					else
					{
						name = *cIt;
						vers = _T("");
					}

					cfg = base + *cIt + _T(".ini");
					GetPrivateProfileString(_T("Build"), _T("Description"), _T(""), desc, SIZEOF(desc), cfg.c_str());

					lvi.mask     = LVIF_TEXT | LVIF_PARAM;
					lvi.iItem    = c;
					lvi.iSubItem = 0;
					lvi.pszText  = (LPTSTR)name.c_str();
					lvi.lParam   = c;
					i            = ListView_InsertItem(hList, &lvi);

					lvi.mask     = LVIF_TEXT;
					lvi.iItem    = i;
					lvi.iSubItem = 1;
					lvi.pszText  = (LPTSTR)vers.c_str();
					ListView_SetItem(hList, &lvi);

					lvi.mask     = LVIF_TEXT;
					lvi.iItem    = i;
					lvi.iSubItem = 2;
					lvi.pszText  = desc;
					ListView_SetItem(hList, &lvi);

					if( cIt == sIt )
						sel =  i;
				}
			}

			if( ListView_GetItemCount(hList) )
			{
				ListView_SortItems(hList, CfgsSortDefs, (LPARAM)hList);

				ListView_SetItemState(hList, -1, 0,                            LVIS_FOCUSED | LVIS_SELECTED);
//				ListView_SetItemState(hList,  0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);

				if( sel )
					ListView_SetItemState(hList, sel, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			}

			for( c = 0; c < SIZEOF(cols); c++ )
				ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE);

			ret = FALSE;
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
			case IDC_LIST:
				{
					switch( pNMH->code )
					{
					case LVN_ITEMACTIVATE:
					case LVN_ITEMCHANGED:
						{
							bool okay = ListView_GetSelectedCount(pNMH->hwndFrom) > 0;

							main::SetDlgCtlMode(hDlg, IDOK, okay);

							if( pNMH->code == LVN_ITEMCHANGED || !okay || !parms ) break;

							int i  =  ListView_GetNextItem(pNMH->hwndFrom, -1, LVNI_ALL | LVNI_SELECTED);
							if( i == -1 ) break;

							LVITEM  lvi = { LVIF_PARAM, i, 0, 0, 0, NULL, 0, 0, NULL, 0 };
							ListView_GetItem(pNMH->hwndFrom, &lvi);
							tstring cfg = (size_t)lvi.lParam < parms->cfgs.size() ? parms->cfgs.at(lvi.lParam) : _T("");

							if( cfg.size() )
								DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_CFGINFO), hDlg, InfoDlgProc, (LPARAM)&cfg);
						}
						break;

					case LVN_COLUMNCLICK:
						{
							int     col = ((LPNMLISTVIEW)lParam)->iSubItem;
							switch( col )
							{
							case 0: // by name
								ListView_SortItems(pNMH->hwndFrom, CfgsSortName, (LPARAM)pNMH->hwndFrom);
								break;
							case 1: // by version
								ListView_SortItems(pNMH->hwndFrom, CfgsSortVers, (LPARAM)pNMH->hwndFrom);
								break;
							case 2: // by description
								ListView_SortItems(pNMH->hwndFrom, CfgsSortDesc, (LPARAM)pNMH->hwndFrom);
								break;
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

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDOK:
						{
							HWND hList = GetDlgItem(hDlg, IDC_LIST);
							bool okay  = ListView_GetSelectedCount(hList) > 0;

							if( okay && parms )
							{
								int i  =      ListView_GetNextItem(hList, -1, LVNI_ALL | LVNI_SELECTED);
								if( i != -1 )
								{
									LVITEM  lvi = { LVIF_PARAM, i, 0, 0, 0, NULL, 0, 0, NULL, 0 };
									ListView_GetItem(hList, &lvi);
									tstring cfg = (size_t)lvi.lParam < parms->cfgs.size() ? parms->cfgs.at(lvi.lParam) : _T("");

									if( cfg.size() )
									{
										parms->cfgs.clear();
										parms->cfgs.push_back(cfg);
										gProps.useDefault = IsDlgButtonChecked(hDlg, IDC_USEDEFAULT) == BST_CHECKED;
									}
								}
							}
						}
						// fall thru to call EndDialog

					case IDCANCEL:
						{
							EndDialog(hDlg, ctlID);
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
int CfgsSortCols(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort, int col1, int col2=-1)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 =  ListView_GetSubItem(hList, lParam1, col1);
	tstring parm2 =  ListView_GetSubItem(hList, lParam2, col1);
	int     ret1  = _tcsicmp(parm1.c_str(), parm2.c_str());

	if( ret1 || col2 == -1 ) return ret1;

	tstring parm3 =  ListView_GetSubItem(hList, lParam1, col2);
	tstring parm4 =  ListView_GetSubItem(hList, lParam2, col2);
	int     ret2  = _tcsicmp(parm3.c_str(), parm4.c_str());
	return  ret2;
}

// ----------------------------------------------------------------------------
int CALLBACK CfgsSortDefs(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	return CfgsSortCols(lParam1, lParam2, lParamSort, 0, 1);
}

// ----------------------------------------------------------------------------
int CALLBACK CfgsSortName(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
//	return CfgsSortCols(lParam1, lParam2, lParamSort, 0);
	return CfgsSortCols(lParam1, lParam2, lParamSort, 0, 1);
}

// ----------------------------------------------------------------------------
int CALLBACK CfgsSortVers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
//	return CfgsSortCols(lParam1, lParam2, lParamSort, 1);
	return CfgsSortCols(lParam1, lParam2, lParamSort, 1, 0);
}

// ----------------------------------------------------------------------------
int CALLBACK CfgsSortDesc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
//	return CfgsSortCols(lParam1, lParam2, lParamSort, 2);
	return CfgsSortCols(lParam1, lParam2, lParamSort, 2, 0);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK InfoDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			tstring  cfg = *((tstring*)lParam);
			tstring  ttl = gRuntime.apptitl + main::GetWindowText(hDlg);
			tstring  prf = gRuntime.dir     + CONFGDIR + cfg + _T(".ini");
			tstrings keys, vals;

			if( cfg.empty() || (cfg.size() && cfg[0] == _T('_')) )
				cfg = _T("Generic") + cfg;

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, ttl.c_str());
			SetDlgItemText (hDlg, IDC_NAME,  cfg.c_str());
			SetDlgItemText (hDlg, IDC_USAGE, main::LoadText(IDS_NONEGIVEN).c_str());

			main::GetIniSectVals(_T("Build"), NULL, 0, prf.c_str(), keys, vals);

			for( tstringIt kIt = keys.begin(), vIt = vals.begin(); kIt != keys.end(); ++kIt, ++vIt )
			{
				*vIt = main::LoadText(vIt->c_str());

				if( *kIt == _T("Applications") )
					SetDlgItemText(hDlg, IDC_APPS,  vIt->c_str());
				else
				if( *kIt == _T("Description") )
					SetDlgItemText(hDlg, IDC_DESC,  vIt->c_str());
				else
				if( *kIt == _T("Usage") )
				{
					*vIt =  main::LoadText(vIt->c_str());
					SetDlgItemText(hDlg, IDC_USAGE, vIt->c_str());
				}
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
						{
							EndDialog(hDlg, ctlID);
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

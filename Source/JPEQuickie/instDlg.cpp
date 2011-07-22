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
#include "instDlg.h"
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
int CALLBACK InstSortName(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK InstSortType(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK InstSortLoca(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

// ----------------------------------------------------------------------------
BOOL CALLBACK InstDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstrings* fnds = NULL;
	static tstrings  apps;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			SHFILEINFO sfi;
			size_t     c, f, i;
			tchar      drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];

			fnds = (tstrings*)lParam;
			apps.clear();

			tstring    title  =   gRuntime.apptitl + main::GetWindowText(hDlg);
			HWND       hList  =   GetDlgItem(hDlg, IDC_LIST);
			HIMAGELIST hILN   =   ImageList_Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
			tstring    base   =   gRuntime.dir + main::QuickDir(true) + JPESHDIR;
			LVCOLUMN   lvc    = { LVCF_TEXT, LVCFMT_LEFT, 0, NULL, 0,  0, 0, 0 };
			LVITEM     lvi    = { LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			LPCTSTR    cols[] = { _T("Name"), _T("Type"), _T("Location") };

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

//			ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
			ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);
			ListView_SetImageList(hList, hILN, LVSIL_SMALL);

			for( c = 0; c < SIZEOF(cols); c++ )
			{
				lvc.iSubItem = c;
				lvc.iOrder   = c;
				lvc.pszText  = (LPTSTR)cols[c];
				ListView_InsertColumn(hList, c, &lvc);
			}

			if( fnds )
			{
				f =  0;
				for( tstringIt fIt = fnds->begin(); fIt != fnds->end(); ++fIt, f++ )
				{
					string::split(*fIt, drv, dir, fnm, ext);
					dir[_tcslen(dir)-1] = _T('\0'); // get rid of trailing slash

					tstring tgt = *fIt;
					bool    add = path::IsApp(tgt);

					if( !add )
					{
						if( _tcsicmp(ext, _T(".lnk")) == 0 )
						{
							shell::GetLinkInfo(tgt, &tgt, NULL, NULL, NULL, NULL, NULL);
							tgt = tgt.size() ?  main::PathToJPE(tgt, base) : tgt;
							add = tgt.size() && path::IsApp(tgt);
						}
					}

					apps.push_back(tgt);

					if( !add ) continue;

					SHGetFileInfo(fIt->c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON | SHGFI_DISPLAYNAME | SHGFI_TYPENAME);
					i = ImageList_ReplaceIcon(hILN, -1, sfi.hIcon);
					DestroyIcon(sfi.hIcon);

					lvi.mask     = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
					lvi.iItem    = i;
					lvi.iSubItem = 0;
					lvi.iImage   = i;
					lvi.pszText  = sfi.szDisplayName;
					lvi.lParam   = f;
					i            = ListView_InsertItem(hList, &lvi);

					lvi.mask     = LVIF_TEXT;
					lvi.iItem    = i;
					lvi.iSubItem = 1;
					lvi.pszText  = sfi.szTypeName;
					ListView_SetItem(hList, &lvi);

					lvi.iSubItem = 2;
					lvi.pszText  = dir + base.size() - _tcslen(drv);
					ListView_SetItem(hList, &lvi);
				}
			}

			if( ListView_GetItemCount(hList) )
			{
				ListView_SetItemState(hList, (WPARAM)-1, 0,                    LVIS_FOCUSED | LVIS_SELECTED);
				ListView_SetItemState(hList,  0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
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

							if( okay )
							{
								int i  =  ListView_GetNextItem(pNMH->hwndFrom, (WPARAM)-1, LVNI_ALL | LVNI_SELECTED);
								if( i != -1 )
								{
									if( fnds )
									{
										if( pNMH->code == LVN_ITEMACTIVATE )
										{
//											if( fnds->size() == 1 )
//												EndDialog(hDlg, IDOK);
												help::GetHelp(hDlg, ctlID, IDS_ERRNOIMPL);
										}
										else
										{
											LVITEM  lvi = { LVIF_PARAM, i, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
											ListView_GetItem(pNMH->hwndFrom, &lvi);
											int     num = apps.size();
											tstring app = lvi.lParam < num ? apps[lvi.lParam] : _T("");

											if( app.size() )
											{
												fnds->clear();
												fnds->push_back(app);
											}
										}
									}
								}
							}
						}
						break;

					case LVN_COLUMNCLICK:
						{
							int     col = ((LPNMLISTVIEW)lParam)->iSubItem;
							switch( col )
							{
							case 0: // by name
								ListView_SortItems(pNMH->hwndFrom, InstSortName, (LPARAM)pNMH->hwndFrom);
								break;
							case 1: // by type
								ListView_SortItems(pNMH->hwndFrom, InstSortType, (LPARAM)pNMH->hwndFrom);
								break;
							case 2: // by location
								ListView_SortItems(pNMH->hwndFrom, InstSortLoca, (LPARAM)pNMH->hwndFrom);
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
int CALLBACK InstSortName(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 = ListView_GetSubItem(hList, lParam1, 0);
	tstring parm2 = ListView_GetSubItem(hList, lParam2, 0);
	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

// ----------------------------------------------------------------------------
int CALLBACK InstSortType(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 = ListView_GetSubItem(hList, lParam1, 1);
	tstring parm2 = ListView_GetSubItem(hList, lParam2, 1);
	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

// ----------------------------------------------------------------------------
int CALLBACK InstSortLoca(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 = ListView_GetSubItem(hList, lParam1, 2);
	tstring parm2 = ListView_GetSubItem(hList, lParam2, 2);
	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

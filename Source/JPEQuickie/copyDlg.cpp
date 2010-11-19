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
#include "copyDlg.h"
#include "resource.h"
#include "version.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
#include "help.h"
#include "path.h"
#include "main.h"

#include <shlobj.h>

struct copyDlgSort
{
	captures* pCopys;
	int       col;
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK CopyDetailDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
int  CALLBACK CopyDlgSort(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

tstring CopyDlgGetDirPath(ctstring& _path, int s);
tstring CopyDlgGetRegPath(ctstring& _path);

// ----------------------------------------------------------------------------
tstring GetActionString(BYTE type)
{
	LPCTSTR action;
	switch( type )
	{
	case 0:  action = _T("Create");    break;
	case 1:  action = _T("Access");    break;
	case 2:  action = _T("Modify");    break;
	case 3:  action = _T("Delete");    break;
	default: action = _T("<unknown>"); break;
	}
	return action;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK CopyDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static captures* copys = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			copys = (captures*)lParam;

			tstring  title  =   gRuntime.apptitl + main::GetWindowText(hDlg);
			HWND     hList  =   GetDlgItem(hDlg, IDC_LIST);
			LVCOLUMN lvc    = { LVCF_TEXT, LVCFMT_LEFT, 0, NULL, 0,  0, 0, 0 };
			LVITEM   lvi    = { LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, NULL, 0, 0, NULL, 0 };
			UINT     cols[] = { IDS_ACTION, IDS_PATH, IDS_MODULE, IDS_APIFUNC };
			int      c, p, i;
			tstring  colt, path;
			tstring  action;

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

			ListView_SetExtendedListViewStyle(hList, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);

			for( c = 0; c < SIZEOF(cols); c++ )
			{
				colt         = main::LoadText(cols[c]);
				lvc.iSubItem = c;
				lvc.iOrder   = c;
				lvc.pszText  = (LPTSTR)colt.c_str();
				ListView_InsertColumn(hList, c, &lvc);
			}

			if( copys )
			{
				p =  0;
				for( captureIt pIt = copys->begin(); pIt != copys->end(); ++pIt, p++ )
				{
					action = GetActionString(pIt->action);

//					path = pIt->type == 0 ? CopyDlgGetRegPath(pIt->path) :
//											CopyDlgGetDirPath(pIt->path, pIt->folder);
					path = CopyDlgGetDirPath(pIt->path, pIt->folder);

					lvi.mask     = LVIF_TEXT | LVIF_PARAM;
					lvi.iItem    = p;
					lvi.iSubItem = 0;
					lvi.pszText  = (LPTSTR)action.c_str();
					lvi.lParam   = p;
					i            = ListView_InsertItem(hList, &lvi);

					lvi.mask     = LVIF_TEXT;
					lvi.iItem    = i;
					lvi.iSubItem = 1;
					lvi.pszText  = (LPTSTR)path.c_str();
					ListView_SetItem(hList, &lvi);

					lvi.iSubItem = 2;
					lvi.pszText  = (LPTSTR)pIt->call.c_str();
					ListView_SetItem(hList, &lvi);

					lvi.iSubItem = 3;
					lvi.pszText  = (LPTSTR)pIt->func.c_str();
					ListView_SetItem(hList, &lvi);
				}
			}

			if( ListView_GetItemCount(hList) )
			{
				ListView_SetItemState(hList, -1, 0,                            LVIS_FOCUSED | LVIS_SELECTED);
				ListView_SetItemState(hList,  0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			}

			for( c = 0; c < SIZEOF(cols); c++ )
				ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE);

//#ifdef _DEBUG
			EnableWindow(GetDlgItem(hDlg, IDOK), TRUE);
//#else
//			SetTimer(hDlg, 1, 250, NULL);
//#endif
			ret = FALSE;
		}
		break;

	case WM_TIMER:
		{
			KillTimer(hDlg, 1);
			main::ErrorMsg (hDlg, NULL,
				_T("The use of this dialog box is incomplete, ")
				_T("so you can only Cancel out of it for now."), false, 0);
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
//					case LVN_ITEMCHANGED:
						{
							bool okay = ListView_GetSelectedCount(pNMH->hwndFrom) > 0;

//							SetDlgCtlMode(hDlg, IDOK, okay);

							if( okay )
							{
								int i  =  ListView_GetNextItem(pNMH->hwndFrom, -1, LVNI_ALL | LVNI_SELECTED);
								if( i != -1 )
								{
/*									if( fnds )
									{
										if( pNMH->code == LVN_ITEMACTIVATE )
										{
											if( fnds->size() == 1 )
												EndDialog(hDlg, IDOK);
										}
										else
										{
											LVITEM  lvi = { LVIF_PARAM, i, 0, 0, 0, NULL, 0, 0, NULL, 0 };
											ListView_GetItem(pNMH->hwndFrom, &lvi);
											int     num = apps.size();
											tstring app = lvi.lParam < num ? apps[lvi.lParam] : _T("");

											if( app.size() )
											{
												fnds->clear();
												fnds->push_back(app);
											}
										}
									}*/
									LVITEM lvi = { LVIF_PARAM, i, 0 };
									if( ListView_GetItem(pNMH->hwndFrom, &lvi) && (size_t)lvi.lParam < copys->size() )
									{
/*										tstring msg = _T("Path:\t") + copys->at(lvi.lParam).path + _T("\\n") +
													  _T("Full:\t") + copys->at(lvi.lParam).full + _T("\\n") +
													  _T("Func:\t") + copys->at(lvi.lParam).func + _T("\\n") +
													  _T("Call:\t") + copys->at(lvi.lParam).call + _T("\\n");*/
//										main::ErrorMsg(hDlg, _T("Open info for this path?"), msg.c_str(), false, MB_YESNO);
										capture copy = copys->at(lvi.lParam);
										HMODULE hMod = GetModuleHandle(NULL);
										bool    okay = DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_COPYDETAIL), hDlg, CopyDetailDlgProc, (LPARAM)&copy) == IDOK;
									}
								}
							}
						}
						break;

					case LVN_COLUMNCLICK:
						{
							int         col = ((LPNMLISTVIEW)lParam)->iSubItem;
							copyDlgSort data = { copys, col };
							ListView_SortItems(pNMH->hwndFrom, CopyDlgSort, (LPARAM)&data);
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
							int    n     =   copys->size();
							HWND   hList =   GetDlgItem(hDlg, IDC_LIST);
							LVITEM lvi   = { LVIF_PARAM, 0, 0 };

							for( lvi.iItem = 0; lvi.iItem < n; lvi.iItem++ )
							{
								if( ListView_GetItem(hList, &lvi) && lvi.lParam < n )
								{
									copys->at(lvi.lParam).include = ListView_GetCheckState(hList, lvi.iItem) > 0;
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
// ----------------------------------------------------------------------------
BOOL CALLBACK CopyDetailDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static capture* copy = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			copy = (capture*)lParam;

			tstring title = gRuntime.apptitl + main::GetWindowText(hDlg);

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

			if( copy )
			{
				UINT    action = IDS_UNKNOWN;
				switch( copy->action )
				{
				case 0: action = IDS_CREATE; break;
				case 1: action = IDS_ACCESS; break;
				case 2: action = IDS_MODIFY; break;
				case 3: action = IDS_DELETE; break;
				}

				tstring actstr = main::LoadText(action);
				SetDlgItemText(hDlg, IDC_PATH,     copy->path.c_str());
				SetDlgItemText(hDlg, IDC_FULLPATH, copy->full.c_str());
				SetDlgItemText(hDlg, IDC_FUNC,     copy->func.c_str());
				SetDlgItemText(hDlg, IDC_CALL,     copy->call.c_str());
				SetDlgItemText(hDlg, IDC_ACTION,   actstr.c_str());

				SYSTEMTIME                stm;
				ULARGE_INTEGER            siz;
				WIN32_FILE_ATTRIBUTE_DATA fad;
				tchar                     str[1024];

				GetFileAttributesEx(copy->full.c_str(), GetFileExInfoStandard, &fad);

				if( !path::IsDir(copy->full) )
				{
					siz.LowPart  = fad.nFileSizeLow;
					siz.HighPart = fad.nFileSizeHigh;
					_i64tot(siz.QuadPart, str, 10);
					GetNumberFormat(LOCALE_NEUTRAL, 0, str, NULL, str, SIZEOF(str));
					SetDlgItemText(hDlg, IDC_FSIZE, str);
				}

				FileTimeToSystemTime(&fad.ftCreationTime,     &stm);
				GetDateFormat(LOCALE_NEUTRAL, DATE_SHORTDATE, &stm, NULL, str, SIZEOF(str));
				SetDlgItemText(hDlg, IDC_CREATED,  str);

				FileTimeToSystemTime(&fad.ftLastWriteTime,    &stm);
				GetDateFormat(LOCALE_NEUTRAL, DATE_SHORTDATE, &stm, NULL, str, SIZEOF(str));
				SetDlgItemText(hDlg, IDC_MODIFIED, str);

				FileTimeToSystemTime(&fad.ftLastAccessTime,   &stm);
				GetDateFormat(LOCALE_NEUTRAL, DATE_SHORTDATE, &stm, NULL, str, SIZEOF(str));
				SetDlgItemText(hDlg, IDC_ACCESSED, str);

				if(   path::IsApp(copy->full) ||
					string::split(copy->full, false, false, false, true) == _T(".dll") )
				{
					version ver(copy->full);
					tstring cn = WCHARTOTCHAR(ver.GetCompanyName());
					tstring pn = WCHARTOTCHAR(ver.GetProductName());
					tstring fd = WCHARTOTCHAR(ver.GetFileDescription());
					tstring cm = WCHARTOTCHAR(ver.GetComments());
					tstring dc;

					if( !cn.size() )               cn = main::LoadText(IDS_NONEGIVEN);
					if( !pn.size() )               pn = main::LoadText(IDS_NONEGIVEN);
					if( !fd.size() && !cm.size() ) dc = main::LoadText(IDS_NONEGIVEN);
					if(  fd.size() && !cm.size() ) dc = fd;
					if( !fd.size() &&  cm.size() ) dc = cm;
					if(  fd.size() &&  cm.size() ) dc = fd + _T(" - ") + cm;

					SetDlgItemText(hDlg, IDC_COMPANY,     cn.c_str());
					SetDlgItemText(hDlg, IDC_PRODUCT,     pn.c_str());
					SetDlgItemText(hDlg, IDC_DESCRIPTION, dc.c_str());
				}
			}

			ret  = FALSE;
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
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
					case IDC_EXCLUDE:
						{
//							main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL);
							help::GetHelp(hDlg, ctlID, IDS_ERRNOIMPL);
						}
						break;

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
// ----------------------------------------------------------------------------
int CALLBACK CopyDlgSort(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	if( !lParamSort ) return 0;

	tstring        parm1,   parm2;
	copyDlgSort*   pData = (copyDlgSort*)lParamSort;
	const capture& capt1 =  pData->pCopys->at(lParam1);
	const capture& capt2 =  pData->pCopys->at(lParam2);

	switch( pData->col )
	{
	case 0: parm1 = GetActionString(capt1.action);
			parm2 = GetActionString(capt2.action);  break;
	case 1: parm1 = capt1.path; parm2 = capt2.path; break;
	case 2: parm1 = capt1.call; parm2 = capt2.call; break;
	case 3: parm1 = capt1.func; parm2 = capt2.func; break;
	}

	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring CopyDlgGetDirPath(ctstring& _path, int s)
{
	tstring special = shell::GetSpecialFolder(s);
	tstring path    = _path;

	tchar   folder[MAX_PATH] = _T("");
	int     p;

	SHGetSpecialFolderPath(NULL, folder, s, FALSE);

	if( special.size() && *folder && ((p = path.find(folder)) != tstring::npos) )
	{
		special = _T("%") + special + _T("%");
		path.replace(p, _tcslen(folder), special);
	}

	return  path;
}

// ----------------------------------------------------------------------------
tstring CopyDlgGetRegPath(ctstring& _path)
{
	static tstring hkeys[] =
	{
		_T("HKEY_CLASSES_ROOT"),
		_T("HKEY_CURRENT_USER"),
		_T("HKEY_LOCAL_MACHINE"),
		_T("HKEY_USERS"),
		_T("HKEY_CURRENT_CONFIG")
	};
	static tstring hsubs[] =
	{
		_T("HKCR"),
		_T("HKCU"),
		_T("HKLM"),
		_T("HKU"),
		_T("HKCC")
	};

	int     p;
	tstring path = _path;

	for( int s = 0; s < SIZEOF(hkeys); s++ )
	{
		while( (p = path.find(hkeys[s])) != tstring::npos )
			path.replace(p, hkeys[s].size(), hsubs[s]);
	}

	return  path;
}

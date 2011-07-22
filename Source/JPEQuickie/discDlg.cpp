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
#include "discDlg.h"
#include "resource.h"
#include "version.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
#include "help.h"
#include "path.h"
#include "main.h"

#include <shlobj.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK RegIssueDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK WFSIssueDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

int CALLBACK DiscSortType(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK DiscSortActn(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK DiscSortPath(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK DiscSortModl(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int CALLBACK DiscSortFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

void RegIssueUndo(HWND hDlg, UINT ctlID, capture* cap);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK DiscDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static captures* probs = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			probs = (captures*)lParam;

			tstring  title  =   gRuntime.apptitl + main::GetWindowText(hDlg);
			HWND     hList  =   GetDlgItem(hDlg, IDC_LIST);
			LVCOLUMN lvc    = { LVCF_TEXT, LVCFMT_LEFT, 0, NULL, 0, 0, 0, 0 };
			LVITEM   lvi    = { LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			UINT     cols[] = { IDS_TYPE, IDS_ACTION, IDS_PATH, IDS_MODULE, IDS_APIFUNC };
			LPCTSTR  type   =   NULL;
			LPCTSTR  action =   NULL;
			size_t   c, p, i;
			tstring  colt, path;

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

//			ListView_SetExtendedListViewStyle(hList, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
			ListView_SetExtendedListViewStyle(hList, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);

			for( c = 0; c < SIZEOF(cols); c++ )
			{
				colt         = main::LoadText(cols[c]);
				lvc.iSubItem = c;
				lvc.iOrder   = c;
				lvc.pszText  = (LPTSTR)colt.c_str();
				ListView_InsertColumn(hList, c, &lvc);
			}

			if( probs )
			{
				p =  0;
				for( ccaptureIt pIt = probs->begin(); pIt != probs->end(); ++pIt, p++ )
				{
					switch( pIt->type )
					{
					case 0: type = _T("Reg"); break;
					case 1: type = _T("WFS"); break;
					}

					switch( pIt->action )
					{
					case 0: action = _T("Create"); break;
					case 1: action = _T("Access"); break;
					case 2: action = _T("Modify"); break;
					case 3: action = _T("Delete"); break;
					}

					path = pIt->type == 0 ?
						   DiscGetRegPath(pIt->path) :
						   DiscGetDirPath(pIt->path, pIt->folder);

					lvi.mask     = LVIF_TEXT | LVIF_PARAM;
					lvi.iItem    = p;
					lvi.iSubItem = 0;
					lvi.pszText  = (LPTSTR)type;
					lvi.lParam   = p;
					i            = ListView_InsertItem(hList, &lvi);

					lvi.mask     = LVIF_TEXT;
					lvi.iItem    = i;
					lvi.iSubItem = 1;
					lvi.pszText  = (LPTSTR)action;
					ListView_SetItem(hList, &lvi);

					lvi.iSubItem = 2;
					lvi.pszText  = (LPTSTR)path.c_str();
					ListView_SetItem(hList, &lvi);

					lvi.iSubItem = 3;
					lvi.pszText  = (LPTSTR)pIt->call.c_str();
					ListView_SetItem(hList, &lvi);

					lvi.iSubItem = 4;
					lvi.pszText  = (LPTSTR)pIt->func.c_str();
					ListView_SetItem(hList, &lvi);

					ListView_SetCheckState(hList, lvi.iItem, TRUE);
				}
			}

			if( ListView_GetItemCount(hList) )
			{
				ListView_SetItemState(hList, (WPARAM)-1, 0,                    LVIS_FOCUSED | LVIS_SELECTED);
				ListView_SetItemState(hList,  0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			}

			for( c = 0; c < SIZEOF(cols); c++ )
				ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE);

			SetTimer(hDlg, 1, 250, NULL);

			ret = FALSE;
		}
		break;

	case WM_TIMER:
		{
			KillTimer(hDlg, 1);
			if( !gProps.noPrompts )
			{
				main::ErrorMsg (hDlg, NULL,
					_T("The use of this dialog box is incomplete, ")
					_T("so you can only Cancel out of it for now."), false, 0);
			}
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
							if( pNMH->code == LVN_ITEMCHANGED || !okay || !probs ) break;

							int i  =  ListView_GetNextItem(pNMH->hwndFrom, (WPARAM)-1, LVNI_ALL | LVNI_SELECTED);
							if( i == -1 ) break;

							LVITEM   lvi = { LVIF_PARAM, i, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
							ListView_GetItem(pNMH->hwndFrom, &lvi);
							capture* cap = (size_t)lvi.lParam < probs->size() ? &probs->at(lvi.lParam) : NULL;

							if( cap )
							{
								UINT    idDlg   = 0;
								DLGPROC dlgProc = NULL;

								switch( cap->type )
								{
								case 0: idDlg = IDD_REGISSUE; dlgProc = RegIssueDlgProc; break;
								case 1: idDlg = IDD_WFSISSUE; dlgProc = WFSIssueDlgProc; break;
								}

								if( idDlg )
									DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(idDlg), hDlg, dlgProc, (LPARAM)cap);
								else
								{
//									main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL);
									help::GetHelp(hDlg, ctlID, IDS_ERRNOIMPL);
								}
							}
						}
						break;

					case LVN_COLUMNCLICK:
						{
							int     col = ((LPNMLISTVIEW)lParam)->iSubItem;
							switch( col )
							{
							case 0: // by type
								ListView_SortItems(pNMH->hwndFrom, DiscSortType, (LPARAM)pNMH->hwndFrom);
								break;
							case 1: // by action
								ListView_SortItems(pNMH->hwndFrom, DiscSortActn, (LPARAM)pNMH->hwndFrom);
								break;
							case 2: // by path
								ListView_SortItems(pNMH->hwndFrom, DiscSortPath, (LPARAM)pNMH->hwndFrom);
								break;
							case 3: // by module
								ListView_SortItems(pNMH->hwndFrom, DiscSortModl, (LPARAM)pNMH->hwndFrom);
								break;
							case 4: // by api function
								ListView_SortItems(pNMH->hwndFrom, DiscSortFunc, (LPARAM)pNMH->hwndFrom);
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
							int  p     = 0;

							for( captureIt pIt = probs->begin(); pIt != probs->end(); ++pIt, p++ )
							{
								pIt->include = ListView_GetCheckState(hList, p) > 0;
							}
						}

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
int CALLBACK DiscSortType(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 = ListView_GetSubItem(hList, lParam1, 0);
	tstring parm2 = ListView_GetSubItem(hList, lParam2, 0);
	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

// ----------------------------------------------------------------------------
int CALLBACK DiscSortActn(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 = ListView_GetSubItem(hList, lParam1, 1);
	tstring parm2 = ListView_GetSubItem(hList, lParam2, 1);
	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

// ----------------------------------------------------------------------------
int CALLBACK DiscSortPath(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 = ListView_GetSubItem(hList, lParam1, 2);
	tstring parm2 = ListView_GetSubItem(hList, lParam2, 2);
	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

// ----------------------------------------------------------------------------
int CALLBACK DiscSortModl(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 = ListView_GetSubItem(hList, lParam1, 3);
	tstring parm2 = ListView_GetSubItem(hList, lParam2, 3);
	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

// ----------------------------------------------------------------------------
int CALLBACK DiscSortFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	HWND    hList = (HWND)lParamSort;
	tstring parm1 = ListView_GetSubItem(hList, lParam1, 4);
	tstring parm2 = ListView_GetSubItem(hList, lParam2, 4);
	return _tcsicmp(parm1.c_str(), parm2.c_str());
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring DiscGetDirPath(ctstring& _path, int s)
{
	tstring special = shell::GetSpecialFolder(s);
	tstring path    = _path;

	if( special.size() )
	{
		tchar  longdir[MAX_PATH] = _T("");
		tchar  shrtdir[MAX_PATH] = _T("");
		size_t p;

		SHGetSpecialFolderPath(NULL, longdir, s, FALSE);

		if( *longdir )
		{
			if( ((p = path.find(longdir)) != tstring::npos) )
			{
				special = _T("%") + special + _T("%");
				path.replace(p, _tcslen(longdir), special);
			}
			else
			{
				GetShortPathName(longdir, shrtdir, SIZEOF(shrtdir));

				if( *shrtdir && ((p = path.find(shrtdir)) != tstring::npos) )
				{
					special = _T("%") + special + _T("%");
					path.replace(p, _tcslen(shrtdir), special);
				}
			}
		}
	}

	return  path;
}

// ----------------------------------------------------------------------------
HKEY DiscGetRegHKEY(ctstring& _path, LPCTSTR* _subs)
{
	static ctstring hkeys[] =
	{
		_T("HKEY_CLASSES_ROOT"),
		_T("HKEY_CURRENT_USER"),
		_T("HKEY_LOCAL_MACHINE"),
		_T("HKEY_USERS"),
		_T("HKEY_CURRENT_CONFIG")
	};
	static HKEY hsubs[] =
	{
		HKEY_CLASSES_ROOT,
		HKEY_CURRENT_USER,
		HKEY_LOCAL_MACHINE,
		HKEY_USERS,
		HKEY_CURRENT_CONFIG
	};

	HKEY path = NULL;

	for( size_t s = 0; s < SIZEOF(hkeys); s++ )
	{
		if( _tcsnicmp(_path.c_str(), hkeys[s].c_str(), hkeys[s].size()) == 0 )
		{
			path = hsubs[s];
			if(   _subs )
				 *_subs = _path.c_str() + hkeys[s].size() + 1;
			break;
		}
	}

	return  path;
}

// ----------------------------------------------------------------------------
tstring DiscGetRegPath(ctstring& _path)
{
	static ctstring hkeys[] =
	{
		_T("HKEY_CLASSES_ROOT"),
		_T("HKEY_CURRENT_USER"),
		_T("HKEY_LOCAL_MACHINE"),
		_T("HKEY_USERS"),
		_T("HKEY_CURRENT_CONFIG")
	};
	static ctstring hsubs[] =
	{
		_T("HKCR"),
		_T("HKCU"),
		_T("HKLM"),
		_T("HKU"),
		_T("HKCC")
	};

	size_t  p;
	tstring path = _path;

	for( size_t s = 0; s < SIZEOF(hkeys); s++ )
	{
		while( (p = path.find(hkeys[s])) != tstring::npos )
			path.replace(p, hkeys[s].size(), hsubs[s]);
	}

	return  path;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK RegIssueDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static capture* cap = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			tstring title = gRuntime.apptitl + main::GetWindowText(hDlg);
			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());
			if( !lParam )   break;

			cap = (capture*)lParam;

			LPCTSTR acts[]   = { _T("Create"), _T("Access"), _T("Modify"), _T("Delete") };
			LPCTSTR act      =   _T("<unknown>");
			if( cap->action >= (BYTE)0 && cap->action < (BYTE)SIZEOF(acts) )
				act          = acts[cap->action];

			LPCTSTR typs[]   = { _T("REG_NONE"), _T("REG_SZ"), _T("REG_EXPAND_SZ"), _T("REG_BINARY"), _T("REG_DWORD"), _T("REG_DWORD_BIG_ENDIAN"), _T("REG_LINK"), _T("REG_MULTI_SZ"), _T("REG_RESOURCE_LIST"), _T("REG_FULL_RESOURCE_DESCRIPTOR"), _T("REG_RESOURCE_REQUIREMENTS_LIST"), _T("REG_QWORD") };
			LPCTSTR typ      =   _T("<unknown>");
			if( cap->valtyp >= (BYTE)0 && cap->valtyp < (BYTE)SIZEOF(typs) )
				typ          = typs[cap->valtyp];

			bool    rsz = cap->valtyp == REG_SZ || cap->valtyp == REG_EXPAND_SZ;
			tstring bef = rsz ?  string::hextotstr(cap->valbef) : cap->valbef;
			tstring aft = rsz ?  string::hextotstr(cap->valaft) : cap->valaft;

			SetDlgItemText(hDlg, IDC_PATH,    DiscGetRegPath(cap->path).c_str());
			SetDlgItemText(hDlg, IDC_FUNC,    cap->func.c_str());
			SetDlgItemText(hDlg, IDC_CALL,    cap->call.c_str());
			SetDlgItemText(hDlg, IDC_ACTION,  act);
			SetDlgItemText(hDlg, IDC_VALNAME, cap->valnam.c_str());
			SetDlgItemText(hDlg, IDC_VALTYPE, typ);
			SetDlgItemText(hDlg, IDC_VALBEF,  bef.c_str());
			SetDlgItemText(hDlg, IDC_VALAFT,  aft.c_str());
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
					if( ctlID == IDOK || ctlID == IDCANCEL )
					{
						EndDialog(hDlg, ctlID);
						break;
					}

					if( ctlID == IDC_UNDO )
					{
						RegIssueUndo(hDlg, ctlID, cap);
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
void RegIssueUndo(HWND hDlg, UINT ctlID, capture* cap)
{
	wstring vnam;
	LONG    retc = 0;
	bool    ereg = false;
	bool    diff = true;  // true if not the same as before app was run
	bool    chgd = false; // true if not the same as after  app was run
	LPCTSTR path = NULL;
	HKEY    hPar = NULL,  hKey = NULL;
	BYTE   *pBef = NULL, *pAft = NULL,  *pCur = NULL;
	DWORD   size = 0;
	DWORD   type = REG_NONE;
	bool    okay = cap != NULL;
	bool    vadd = cap->action == 0 && cap->valnam.size() && (cap->valbef.size() == 0);
	bool    vchg = cap->action == 2 && cap->valnam.size() && (cap->valbef.size() || cap->valaft.size());
	bool    vdel = cap->action == 3 && cap->valnam.size() && (cap->valaft.size() == 0);
	bool    vfnd = true;

	if( okay )
	{
		hPar =  DiscGetRegHKEY(cap->path, &path);
		okay =  hPar && path;
	}

	if( okay )
	{
		retc =  RegOpenKey(hPar, path,  &hKey);
		okay =  retc == ERROR_SUCCESS && hKey;
		ereg =  okay == false;
	}

	if( okay && vchg )
	{
		#ifdef _UNICODE
		vnam =  cap->valnam;
		#else
		vnam =  string::CharToWChar(cap->valnam);
		#endif
		retc =  RegQueryValueExW(hKey, vnam.c_str(), NULL, &type, NULL, &size);
		okay =  retc == ERROR_SUCCESS;
		ereg =  okay == false;

		if( retc == ERROR_FILE_NOT_FOUND )
		{
			size =  0;
			okay =  true;
			ereg =  false;
			vfnd =  false;
		}
	}

	if( okay && vchg )
	{
		diff = (type != cap->valtyp) || ((size ? size*3-1 : 0) != cap->valbef.size());
		chgd = (type != cap->valtyp) || ((size ? size*3-1 : 0) != cap->valaft.size());
	}

	if( okay && vchg && (diff || chgd) )
	{
		pCur =  new BYTE[size+1];
		okay =  pCur != NULL;
	}

	if( okay && vchg && (diff || chgd) && vfnd )
	{
		retc =  RegQueryValueExW(hKey, vnam.c_str(), NULL, NULL, pCur, &size);
		okay =  retc == ERROR_SUCCESS;
		ereg =  okay == false;

		if( retc == ERROR_FILE_NOT_FOUND )
		{
			size =  0;
			okay =  true;
			ereg =  false;
			vfnd =  false;
		}
	}

	if( okay && vchg && (diff || chgd) )
	{
		pBef =  string::hextobytes(cap->valbef);
		pAft =  string::hextobytes(cap->valaft);
		okay =  pBef && pAft;
	}

	if( okay && vchg && !diff )
		diff =  memcmp(pBef, pCur, size) != 0;

	if( okay && vchg && !chgd )
		chgd =  memcmp(pAft, pCur, size) != 0;

	if( okay && vchg )
	{
		tstring msg;

		if( diff )
		{
			if( chgd )
			{
				if( vfnd )
				{
					msg  = _T("The registry value has been changed since the application was run.\n\n");
					msg += _T("Are you sure you want to change it back to what it was before?");
				}
				else
				{
					msg  = _T("The registry value has been renamed or deleted since the application was run.\n\n");
					msg += _T("Are you sure you want to add it back in to what it was before?");
				}
			}
			else
				msg = _T("Are you sure you want to change it back to what it was before?");

			diff = main::ErrorMsg(hDlg, NULL, msg.c_str(), false, MB_YESNO | MB_ICONQUESTION) == IDYES;
		}
		else
		{
			msg  = _T("The registry value is already the same as it was before the application was run.\n\n")
				   _T("So there is no need to update the registry.");
			main::ErrorMsg(hDlg, NULL, msg.c_str());
		}
	}

	if( okay && vchg && diff )
	{
		size_t sbef = (cap->valbef.size()+2)/3;
		retc        =  RegSetValueExW(hKey, vnam.c_str(), 0, cap->valtyp, pBef, sbef);
		if(    retc == ERROR_SUCCESS )
		{
			main::ErrorMsg(hDlg, NULL, _T("The registry value was successfully changed back to its value before the application was run."));
		}
		else
		{
			main::ErrorMsg(hDlg, NULL, _T("Due to an error, the registry value was not changed back to its value before the applcation was run."));
		}
	}

	if( okay == false )
	{
		if( ereg )
			main::ErrorMsg(hDlg, NULL, _T("A registry error occurred that can't be dealt with."), (DWORD)retc);
		else
		{
//			main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL);
			help::GetHelp(hDlg, ctlID, IDS_ERRNOIMPL);
		}
	}

	if( pAft ) delete []   pAft;
	if( pBef ) delete []   pBef;
	if( pCur ) delete []   pCur;
	if( hKey ) RegCloseKey(hKey);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK WFSIssueDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static capture* cap = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			tstring title = gRuntime.apptitl + main::GetWindowText(hDlg);
			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());
			if( !lParam )   break;

			cap = (capture*)lParam;

			UINT    action = IDS_UNKNOWN;
			switch( cap->action )
			{
			case 0: action = IDS_CREATE; break;
			case 1: action = IDS_ACCESS; break;
			case 2: action = IDS_MODIFY; break;
			case 3: action = IDS_DELETE; break;
			}

			tstring actstr = main::LoadText(action);

			SetDlgItemText(hDlg, IDC_PATH,     cap->path.c_str());
			SetDlgItemText(hDlg, IDC_FULLPATH, cap->full.c_str());
			SetDlgItemText(hDlg, IDC_FUNC,     cap->func.c_str());
			SetDlgItemText(hDlg, IDC_CALL,     cap->call.c_str());
			SetDlgItemText(hDlg, IDC_ACTION,   actstr.c_str());

			SYSTEMTIME                stm;
			ULARGE_INTEGER            siz;
			WIN32_FILE_ATTRIBUTE_DATA fad;
			tchar                     str[1024];

			GetFileAttributesEx(cap->full.c_str(), GetFileExInfoStandard, &fad);

			if( !path::IsDir(cap->full) )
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

			if(   path::IsApp(cap->full) ||
				string::split(cap->full, false, false, false, true) == _T(".dll") )
			{
				version ver(cap->full);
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
					if( ctlID == IDOK || ctlID == IDCANCEL )
					{
						EndDialog(hDlg, ctlID);
						break;
					}

/*					if( ctlID == IDC_UNDO )
					{
						RegIssueUndo(hDlg, ctlID, cap);
						break;
					}*/
				}
				break;
			}
		}
		break;
	}

	return ret;
}

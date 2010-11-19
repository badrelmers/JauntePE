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
#include "genlDlg.h"
#include "resource.h"
#include <commctrl.h>
#include "string.h"
#include "help.h"
#include "main.h"
#include "path.h"

struct genlParms
{
	LPARAM    lParam;
	UINT      idPath;
	UINT      idChng;
	UINT      idSyst;
	UINT      idRelP;
	UINT      idToks;
	UINT      idTyps;
	UINT      idExts;
	UINT      idTitl;
	bool      onlyDir;
	propPath* prpPath;
};

struct chgTxtParms
{
	tstring mode;
	tstring tool;
	tstring type;
	tstring ctrl;
	tstring text;
};

BOOL CALLBACK Gen1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK Gen2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK Gen3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK Gen4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL CALLBACK GenPDlgProc(genlParms& parms, propPath& curPath, HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK ChgTxtProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL GenlDlgInit(HWND hDlg, HWND hChild, UINT uMsg, WPARAM wParam, LPARAM lParam);
void GenlDlgText(HWND hDlg, UINT ctlPath, UINT ctlRelPath, UINT ctlTokens, propPath& path);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK GenlDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND hCats[4];

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			HMODULE hMod   =   GetModuleHandle(NULL);
			HWND    hChild =   GetDlgItem(hDlg, IDC_CHILD);
			UINT    cats[] = { IDS_GENERAL2, IDS_GENERAL3, IDS_GENERAL4, IDS_GENERAL1 };
			UINT    dlgs[] = { IDD_GENERAL2, IDD_GENERAL3, IDD_GENERAL4, IDD_GENERAL1 };
			DLGPROC prcs[] = { Gen2DlgProc,  Gen3DlgProc,  Gen4DlgProc,  Gen1DlgProc  };
			int     curc   =   0;

			genlParms parms[] =
			{
				0, IDC_HTMPATH, IDC_HTMSELECT, IDC_HTMRESET, IDC_HTMRELP, IDC_HTMTOKS, IDS_HTMTYPS, IDS_HTMEXTS, IDS_HTMTTL, false, &gProps.htmPath,
				0, IDC_JPEPATH, IDC_JPESELECT, IDC_JPERESET, IDC_JPERELP, IDC_JPETOKS, IDS_JPETYPS, IDS_JPEEXTS, IDS_JPETTL, true,  &gProps.dllPath,
				0, IDC_UPXPATH, IDC_UPXSELECT, IDC_UPXRESET, IDC_UPXRELP, IDC_UPXTOKS, IDS_UPXTYPS, IDS_UPXEXTS, IDS_UPXTTL, false, &gProps.upxPath,
				0, 0,           0,             0,            0,           0,           0,           0,           0,          false, NULL
			};

			for( int c = 0; c < SIZEOF(hCats); c++ )
			{
				parms[c].lParam = (LPARAM)hChild;
				SendDlgItemMessage(hDlg, IDC_CATEGORY, CB_ADDSTRING, 0, (LPARAM)main::LoadText(cats[c]).c_str());
				hCats[c] = CreateDialogParam(hMod, MAKEINTRESOURCE(dlgs[c]), hDlg, prcs[c], parms[c].prpPath ? (LPARAM)&parms[c] : (LPARAM)hChild);
			}

			SendDlgItemMessage(hDlg, IDC_CATEGORY, CB_SELECTSTRING, -1, (LPARAM)main::LoadText(cats[curc]).c_str());

			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			ShowWindow(hCats[curc], SW_SHOWNORMAL);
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
			case CBN_SELCHANGE:
				{
					switch( ctlID )
					{
					case IDC_CATEGORY:
						{
							int i  = SendDlgItemMessage(hDlg, ctlID, CB_GETCURSEL, 0, 0);
							if( i == CB_ERR ) break;

							ShowWindow(hCats[i], SW_SHOWNORMAL);

							for( int c = 0; c < SIZEOF(hCats); c++ )
							{
								if( c != i )
									ShowWindow(hCats[c], SW_HIDE);
							}
						}
						break;
					}
				}
				break;

			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDOK:
					case IDCANCEL:
						{
							for( int c = 0; c < SIZEOF(hCats); c++ )
							{
								SendMessage(hCats[c], uMsg, wParam, lParam);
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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK Gen1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND hSects, hEntries;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			for( keyvalIt it = gTxtMods.begin(); it != gTxtMods.end(); ++it )
				SendDlgItemMessage(hDlg, IDC_TEXTMODE, CB_ADDSTRING, 0, (LPARAM)it->second.c_str());

			LVCOLUMN lvc = { LVCF_TEXT };
			hSects       =   GetDlgItem(hDlg, IDC_SECTS);
			hEntries     =   GetDlgItem(hDlg, IDC_ENTRIES);
			tstring  s0s =   main::LoadText(IDS_TOOL);
			tstring  s1s =   main::LoadText(IDS_TYPE);
			tstring  e0s =   main::LoadText(IDS_ENTRY);
			tstring  e1s =   main::LoadText(IDS_VALUE);

			lvc.pszText  =   (LPTSTR)s0s.c_str();
			ListView_InsertColumn(hSects,   0, &lvc);
			lvc.pszText  =   (LPTSTR)s1s.c_str();
			ListView_InsertColumn(hSects,   1, &lvc);

			lvc.pszText  =   (LPTSTR)e0s.c_str();
			ListView_InsertColumn(hEntries, 0, &lvc);
			lvc.pszText  =   (LPTSTR)e1s.c_str();
			ListView_InsertColumn(hEntries, 1, &lvc);

			ListView_SetColumnWidth(hSects,   0, LVSCW_AUTOSIZE_USEHEADER);
			ListView_SetColumnWidth(hSects,   1, LVSCW_AUTOSIZE_USEHEADER);
			ListView_SetColumnWidth(hEntries, 0, LVSCW_AUTOSIZE_USEHEADER);
			ListView_SetColumnWidth(hEntries, 1, LVSCW_AUTOSIZE_USEHEADER);

			ListView_SetExtendedListViewStyle(hSects,   LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
			ListView_SetExtendedListViewStyle(hEntries, LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);

			int i  = SendDlgItemMessage(hDlg, IDC_TEXTMODE, CB_FINDSTRINGEXACT, -1, (LPARAM)gProps.textMode.c_str());
			if( i != CB_ERR )
			{
				SendDlgItemMessage(hDlg, IDC_TEXTMODE, CB_SETCURSEL, i, 0);
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDC_TEXTMODE, CBN_SELCHANGE), (LPARAM)GetDlgItem(hDlg, IDC_TEXTMODE));
			}

			ret = GenlDlgInit(hDlg, (HWND)lParam, uMsg, wParam, lParam);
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
			case CBN_SELCHANGE:
				{
					switch( ctlID )
					{
					case IDC_TEXTMODE:
						{
							int i  = SendDlgItemMessage(hDlg, ctlID, CB_GETCURSEL, 0, 0);
							if( i == CB_ERR ) break;

							int     p;
							tstring tool, type;
							LVITEM  lvi  = { LVIF_TEXT };
							int     tlen =   SendDlgItemMessage(hDlg, ctlID, CB_GETLBTEXTLEN, i, 0);
							tchar*  mode =   new tchar[tlen+1];

							SendDlgItemMessage(hDlg, ctlID, CB_GETLBTEXT, i, (LPARAM)mode);

							ListView_DeleteAllItems(hSects);
							ListView_DeleteAllItems(hEntries);

							for( size_t s = 0; s < gSects.size(); s++ )
							{
								p = tstring::npos;
								if( (p = gSects[s].find(mode)) == tstring::npos ) continue;

								tool = gSects[s].substr(0, p);
								type = gSects[s].substr(p+tlen, gSects[s].size()-p-tlen-4);

								lvi.pszText = (LPTSTR)tool.c_str();
								i = ListView_InsertItem(hSects, &lvi);
								ListView_SetItemText(hSects, i, 1, (LPTSTR)type.c_str());
							}

							ListView_SetColumnWidth(hSects,   0, LVSCW_AUTOSIZE);
							ListView_SetColumnWidth(hSects,   1, LVSCW_AUTOSIZE_USEHEADER);
							ListView_SetColumnWidth(hEntries, 0, LVSCW_AUTOSIZE_USEHEADER);
							ListView_SetColumnWidth(hEntries, 1, LVSCW_AUTOSIZE_USEHEADER);

							delete [] mode;
						}
						break;
					}
				}
				break;

			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDOK:
					case IDCANCEL:
						{
							gProps.textMode = main::GetDlgCtlText(hDlg, IDC_TEXTMODE);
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
			case IDC_SECTS:
				{
					switch( pNMH->code )
					{
					case LVN_ITEMCHANGED:
						{
							NMLISTVIEW* pNMLV = (NMLISTVIEW*)lParam;

							if( (pNMLV->uChanged  & LVIF_STATE)    != LVIF_STATE )    break;
							if( (pNMLV->uNewState & LVIS_SELECTED) != LVIS_SELECTED ) break;

							tstrings keys, vals;
							tchar    tool[1024], type[1024];

							ListView_DeleteAllItems(hEntries);
							ListView_GetItemText(hSects, pNMLV->iItem, 0, tool, SIZEOF(tool));
							ListView_GetItemText(hSects, pNMLV->iItem, 1, type, SIZEOF(type));

							tstring  mode = main::GetDlgCtlText(hDlg, IDC_TEXTMODE);
							tstring  sect = tool + mode + type + _T("Text");

							main::GetIniSectVals(sect.c_str(), NULL, NULL, gRuntime.profile.c_str(), keys, vals);

							LVITEM lvi = { LVIF_TEXT };
							size_t n   =   keys.size();

							if( !n )
							{
								n = 1;
								keys.push_back(main::LoadText(IDS_NOENTRIES));
								vals.push_back(_T(""));
							}

							for( size_t k = 0; k < n; k++ )
							{
								lvi.pszText = (LPTSTR)keys[k].c_str();
								int i       = ListView_InsertItem(hEntries, &lvi);
								ListView_SetItemText(hEntries, i, 1, (LPTSTR)vals[k].c_str());
							}

							ListView_SetColumnWidth(hEntries, 0, n ? LVSCW_AUTOSIZE : LVSCW_AUTOSIZE_USEHEADER);
							ListView_SetColumnWidth(hEntries, 1, LVSCW_AUTOSIZE_USEHEADER);
						}
						break;
					}
				}
				break;

			case IDC_ENTRIES:
				{
					switch( pNMH->code )
					{
					case LVN_ITEMACTIVATE:
						{
							bool oks =  ListView_GetSelectedCount(hSects)   > 0;
							bool oke =  ListView_GetSelectedCount(hEntries) > 0;
							if( !oks || !oke ) break;

							int s =  ListView_GetNextItem(hSects,   -1, LVNI_ALL | LVNI_SELECTED);
							int e =  ListView_GetNextItem(hEntries, -1, LVNI_ALL | LVNI_SELECTED);
							if( s == -1 || e == -1 ) break;

							tchar tool[1024], type[1024], ctrl[8192], text[8192];
							ListView_GetItemText(hSects,   s, 0, tool, SIZEOF(tool));
							ListView_GetItemText(hSects,   s, 1, type, SIZEOF(type));
							ListView_GetItemText(hEntries, e, 0, ctrl, SIZEOF(ctrl));
							ListView_GetItemText(hEntries, e, 1, text, SIZEOF(text));

							chgTxtParms parms;
							parms.mode = main::GetDlgCtlText(hDlg, IDC_TEXTMODE);
							parms.tool = tool;
							parms.type = type;
							parms.ctrl = ctrl;
							parms.text = text;

							if( DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_CHGTXT), hDlg, ChgTxtProc, (LPARAM)&parms) != IDOK ) break;

							ListView_SetItemText(hEntries, e, 1, (LPTSTR)parms.text.c_str());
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
BOOL CALLBACK Gen2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static genlParms parms;
	static propPath  curPath;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
	case WM_HELP:
	case WM_COMMAND:
		{
			ret = GenPDlgProc(parms, curPath, hDlg, uMsg, wParam, lParam);
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK Gen3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static genlParms parms;
	static propPath  curPath;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
	case WM_HELP:
	case WM_COMMAND:
		{
			ret = GenPDlgProc(parms, curPath, hDlg, uMsg, wParam, lParam);
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK Gen4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static genlParms parms;
	static propPath  curPath;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			SetDlgItemText(hDlg, IDC_UPXDLLPAK, gProps.upxDllPack.c_str());
			SetDlgItemText(hDlg, IDC_UPXEXEPAK, gProps.upxExePack.c_str());
			SetDlgItemText(hDlg, IDC_UPXUNPACK, gProps.upxUnpack.c_str());

			ret = GenPDlgProc(parms, curPath, hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_HELP:
		{
			ret = GenPDlgProc(parms, curPath, hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			ret = GenPDlgProc(parms, curPath, hDlg, uMsg, wParam, lParam);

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
							gProps.upxDllPack = main::GetDlgCtlText(hDlg, IDC_UPXDLLPAK);
							gProps.upxExePack = main::GetDlgCtlText(hDlg, IDC_UPXEXEPAK);
							gProps.upxUnpack  = main::GetDlgCtlText(hDlg, IDC_UPXUNPACK);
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
BOOL CALLBACK GenPDlgProc(genlParms& parms, propPath& curPath, HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms   = *(genlParms*)lParam;
			curPath = *parms.prpPath;

			main::SetDlgCtlPath(hDlg, parms.idPath, curPath.path.size() ? curPath.path : main::LoadText(IDS_ERRNOSEL));

			CheckDlgButton(hDlg, parms.idRelP, curPath.relPath   ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, parms.idToks, curPath.useTokens ? BST_CHECKED : BST_UNCHECKED);

			ret = GenlDlgInit(hDlg, (HWND)lParam, uMsg, wParam, parms.lParam);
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
					case IDOK:
					case IDCANCEL:
						{
							*parms.prpPath = curPath;
						}
						break;

					default:
						if( ctlID == parms.idRelP || ctlID == parms.idToks )
						{
							GenlDlgText(hDlg, parms.idPath, parms.idRelP, parms.idToks, curPath);
						}

						if( ctlID == parms.idChng )
						{
							tstring typs[] = { main::LoadText(parms.idTyps) };
							tstring exts[] = { main::LoadText(parms.idExts) };
							LPCTSTR ptyp[] = { typs[0].c_str() };
							LPCTSTR pext[] = { exts[0].c_str() };
							tstring ttl    =   main::LoadText(parms.idTitl);
							tstring cdir   =   curPath.path;
							cdir           =   main::Detokenize  (cdir, gRuntime.profile.c_str());
							cdir           =   path::RelPathToAbs(gRuntime.dir, cdir);
							tstring dir    =   curPath.path.size() ? cdir : gRuntime.dir + _T("\\..");
							tstring fnm    =  _T("");
							tstring path   =   main::GetOpenFile(hDlg, ptyp, pext, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true);

							if( path.size() )
							{
								if( parms.onlyDir )
								{
									path   =   string::split(path, true, true, false, false);
									path   =   path.substr(0, path.size()-1);
								}

								curPath.path = path;
								GenlDlgText(hDlg, parms.idPath, parms.idRelP, parms.idToks, curPath);
							}
						}

						if( ctlID == parms.idSyst )
						{
							curPath.path = _T("");
							GenlDlgText(hDlg, parms.idPath, parms.idRelP, parms.idToks, curPath);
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
BOOL CALLBACK ChgTxtProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static chgTxtParms* parms;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms = (chgTxtParms*)lParam;

			if( parms )
			{
				SetDlgItemText(hDlg, IDC_MODE, parms->mode.c_str());
				SetDlgItemText(hDlg, IDC_TOOL, parms->tool.c_str());
				SetDlgItemText(hDlg, IDC_TYPE, parms->type.c_str());
				SetDlgItemText(hDlg, IDC_CTRL, parms->ctrl.c_str());
				SetDlgItemText(hDlg, IDC_TEXT, parms->text.c_str());
			}

			ret = TRUE;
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
					if( ctlID == IDOK && parms )
						parms->text = main::GetDlgCtlText(hDlg, IDC_TEXT);

					EndDialog(hDlg, ctlID);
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
BOOL GenlDlgInit(HWND hDlg, HWND hChild, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	RECT wr;

	GetWindowRect(hChild, &wr);
	MapWindowPoints(NULL, GetParent(hDlg), (POINT*)&wr, 2);
	SetWindowPos(hDlg, hChild, wr.left, wr.top, wr.right-wr.left, wr.bottom-wr.top, 0);

	return ChldDlgProc(hDlg, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GenlDlgText(HWND hDlg, UINT ctlPath, UINT ctlRelPath, UINT ctlTokens, propPath& path)
{
	path.path      = main::Detokenize  (path.path,    gRuntime.profile.c_str());
	path.path      = path::RelPathToAbs(gRuntime.dir, path.path);

	path.relPath   = IsDlgButtonChecked(hDlg, ctlRelPath) == BST_CHECKED;
	path.useTokens = IsDlgButtonChecked(hDlg, ctlTokens)  == BST_CHECKED;

	if( path.relPath )
		path.path = path::AbsPathToRel(gRuntime.dir, path.path);
	else
		path.path = path::RelPathToAbs(gRuntime.dir, path.path);

	if( path.useTokens )
		path.path = main::Tokenize    (path.path,    gRuntime.profile.c_str());
	else
		path.path = main::Detokenize  (path.path,    gRuntime.profile.c_str());

	main::SetDlgCtlPath(hDlg, ctlPath, path.path.size() ? path.path : main::LoadText(IDS_ERRNOSEL));
}

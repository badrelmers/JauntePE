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
#include "pkgEdit.h"
#include "commctrlx.h"
#include "resource.h"
#include "support.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
//#include "main.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace pkgEdit
{

BOOL CALLBACK GeneralsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK SpecialsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK RegrTypeDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK ChildrenDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK FileSystDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK RegistryDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK Reg1PlusDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK RegTokenDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK PortaRegDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK BasicLogDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

UINT CALLBACK PropSheetPageProc(HWND hWnd, UINT uMsg, LPPROPSHEETPAGE pPSP);

void          FileSystInsert(HWND hList, ctstrings* pKeys, ctstrings* pVals, ctstrings* pValso, bool includes, int i);

int           CompareColText (LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort, int col);
int  CALLBACK CompareFolders (LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int  CALLBACK CompareMerged  (LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int  CALLBACK CompareNames   (LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int  CALLBACK ComparePortPath(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int  CALLBACK CompareSystPath(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

void          SetKeyVal(tstrings& keys, tstrings& vals, tstrings& valso, ctstring& key, LPCTSTR val, LPCTSTR valo);
void          SetRegTypeDesc(HWND hDlg, int type);
void          SetSpecialsPortability(HWND hList, int item, bool newredird);
void          ToggleSortCol(HWND hList, uint col);

typedef BOOL (CALLBACK *tdBasicDlgProc) (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
typedef int  (CALLBACK *tdPropSheetProc)(HWND hDlg, UINT uMsg, LPARAM lParam);
typedef BOOL (CALLBACK *tdWizardDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE         ghModule        =   NULL;
HWND            ghDlg           =   NULL;
tdBasicDlgProc  gpBasicDlgProc  =   NULL;
tdPropSheetProc gpPropSheetProc =   NULL;
tdWizardDlgProc gpWizardDlgProc =   NULL;
PFNLVCOMPARE    gCompares[]     = { CompareNames, CompareMerged, CompareFolders, ComparePortPath, CompareSystPath };
bool            gSortUp[]       = { false,        false,         false,          false,           false };
uint            gSortCol        =   SIZEOF(gCompares);
uint            gShowAdvancedID =   0;
bool            gShowAdvPages   =   false;
HFONT           ghFont          =   NULL;

const tchar     gInactive       =  _T('<');

tstring         gPkgname;
pkgcfg          gPackage;

}; // namespace pkgEdit

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void pkgEdit::Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc, uint showAdvID, bool showAdvanced, HFONT hFont)
{
	ghModule        =  hModule;
	ghDlg           =  hDlg;
	gpBasicDlgProc  = (tdBasicDlgProc) BasicDlgProc;
	gpPropSheetProc = (tdPropSheetProc)PropSheetProc;
	gpWizardDlgProc = (tdWizardDlgProc)WizardDlgProc;
	gShowAdvancedID =  showAdvID;
	gShowAdvPages   =  showAdvanced;
	ghFont          =  hFont;
}

// ----------------------------------------------------------------------------
bool pkgEdit::Popup(tstring& pkgname, pkgcfg& package)
{
	static uint     idds[] = { IDD_PKG_PREFS_GENERAL, IDD_PKG_PREFS_SFS, IDD_PKG_PREFS_REG_TYPE, IDD_PKG_PREFS_PRC, IDD_PKG_PREFS_PFS, IDD_PKG_PREFS_REG, IDD_PKG_PREFS_REG1, IDD_PKG_PREFS_RPT, IDD_PKG_PREFS_PRS, IDD_PKG_PREFS_LOG };
	static DLGPROC  prcs[] = { GeneralsDlgProc,       SpecialsDlgProc,   RegrTypeDlgProc,        ChildrenDlgProc,   FileSystDlgProc,   RegistryDlgProc,   Reg1PlusDlgProc,    RegTokenDlgProc,   PortaRegDlgProc,   BasicLogDlgProc };
	static uint     icos[] = { 0,                     0,                 0,                      0,                 IDI_PKGEDTADV,     IDI_PKGEDTADV,     IDI_PKGEDTADV,      IDI_PKGEDTADV,     IDI_PKGEDTADV,     IDI_PKGEDTADV };
	LPCDLGTEMPLATE  tmps[] = { NULL,                  NULL,              NULL,                   NULL,              NULL,              NULL,              NULL,               NULL,              NULL,              NULL };

	tstring         title  =   main::LoadText(_T("Package Settings"));
	LPCTSTR         ttls   =   title.c_str();
	const int       npgs   =  (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		tmps[p] = dlg::Load(ghModule, idds[p], ghFont);

		memset(&psp[p], 0,    sizeof(psp[0]));
		psp[p].dwSize      =  sizeof(psp[0]);
		psp[p].dwFlags     =  PSP_PREMATURE | PSP_USECALLBACK;
		psp[p].dwFlags    |=  tmps[p] ? PSP_DLGINDIRECT : 0;
		psp[p].hInstance   =  ghModule;

		if( tmps[p] )
			psp[p].pResource   = tmps[p];
		else
			psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);

		psp[p].pfnDlgProc  =  prcs[p];
		psp[p].pfnCallback =  PropSheetPageProc;

		if( icos[p] )
		{
			psp[p].dwFlags |= PSP_USEICONID;
			psp[p].pszIcon  = MAKEINTRESOURCE(icos[p]);
		}
	}

	gPackage        = package;
	gPkgname        = pkgname;

	memset(&psh, 0,   sizeof(psh));
	psh.dwSize      = sizeof(psh);
	psh.dwFlags     = PSH_PROPSHEETPAGE | PSH_NOAPPLYNOW | PSH_USECALLBACK;
	psh.hwndParent  = ghDlg;
	psh.hInstance   = ghModule;
	psh.pszCaption  = ttls;
	psh.nPages      = npgs;
	psh.ppsp        = psp;
	psh.pfnCallback = gpPropSheetProc;

	bool ret = PropertySheet(&psh) > 0;

	for( int p = 0; p < npgs; p++ )
	{
		if( tmps[p] )
			GlobalFree((HGLOBAL)tmps[p]);
	}

	if( ret )
	{
		pkgname = gPkgname;
		package = gPackage;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::GeneralsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 32, 0); // set a "reasonable" length limit

			tstring pkgpath = gRuntime.pkgpath.size() ? gRuntime.pkgpath : main::LoadText(_T("< not given >"));

			dlg::SetCtlTxt(hDlg, IDC_NAME, gPkgname);
 			SetDlgItemPath(hDlg, IDC_PATH, pkgpath.c_str());
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == EN_UPDATE && LOWORD(wParam) == IDC_NAME )
			{
				size_t  pos;
				tstring bads = _T("\\/:*?\"<>|");
				tstring name = main::GetWndText(GetDlgItem(hDlg, LOWORD(wParam)));
				tstring nbef = name;

				while( (pos  = name.find_first_of(bads)) != tstring::npos )
					name.replace(pos, 1, _T(""));

				if( name != nbef )
				{
					DWORD beg, end;
					SendDlgItemMessage(hDlg, LOWORD(wParam), EM_GETSEL, (WPARAM)&beg, (LPARAM)&end);
					dlg::SetCtlTxt    (hDlg, LOWORD(wParam), name);
					SendDlgItemMessage(hDlg, LOWORD(wParam), EM_SETSEL, (WPARAM) beg-1, (LPARAM) end-1);
				}
			}
			else
			if( HIWORD(wParam)  == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				gPkgname = main::GetWndText(GetDlgItem(hDlg, IDC_NAME));
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::SpecialsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
#ifdef _UNICODE
	static tchar yes[] = { 0x25CF,  _T('\0') };
#else
	static tchar yes[] = { _T('*'), _T('\0') };
#endif

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

#ifndef _UNICODE // chinese, korean, & japanese windows charsets don't have a 1 byte "bullet" available
			LOGFONT                        lf;
			GetObject(ghFont, sizeof(lf), &lf);
			bool   useAsterisk =  lf.lfCharSet == CHINESEBIG5_CHARSET ||
								  lf.lfCharSet == HANGUL_CHARSET      ||
								  lf.lfCharSet == SHIFTJIS_CHARSET;
			*yes = useAsterisk ? _T('*') : 0x95;
#endif
			LVITEM   lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT,           LVCFMT_CENTER, LVCFMT_CENTER, LVCFMT_LEFT,         LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Portably Stored"), _T("Merged"),  _T("Folder"),  _T("Portable Path"), _T("Current System Path") };
			HWND     hList  =    GetDlgItem(hDlg, IDC_WFS_LIST);

			for( size_t c = 0; c < SIZEOF(ttls); c++ )
			{
				tstring  txt =   main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str(), 0, 0, 0, 0 };

				ListView_InsertColumn(hList, c, &lvc);
			}

			uint lvExStyle = LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT;
#ifdef LVS_EX_DOUBLEBUFFER
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_DOUBLEBUFFER : 0;
#endif
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_LABELTIP     : 0;

			ListView_SetExtendedListViewStyle(hList, lvExStyle);

			int     item;
			tstring ppath, spath, text1, text2;

			for( int s = 0; s < 256; s++ )
			{
				if( s == 40 ) continue; // skip the user profile folder

				ppath = GetJPESpecialFolder(s);
				spath = shell::GetSpecialFolderPath(s);

				if( ppath.size() && spath.size() )
				{
					text1       =  shell::GetSpecialFolder(s, false);
					text1       =  main::LoadText(text1);
					lvi.lParam  =  s;
					lvi.pszText = (LPTSTR)text1.c_str();
					item        =  ListView_InsertItem(hList, &lvi);
					text2       =  string::totstr(s);

					ListView_SetItemText(hList, item, 2, (LPTSTR)text2.c_str());
					ListView_SetItemText(hList, item, 3, (LPTSTR)ppath.c_str());
					ListView_SetItemText(hList, item, 4, (LPTSTR)spath.c_str());
				}
			}

			for( size_t c = 0; c < SIZEOF(ttls); c++ )
				ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);

			if( gSortCol < SIZEOF(gSortUp) )
			{
				gSortUp[gSortCol] = !gSortUp[gSortCol];
				ToggleSortCol(hList, gSortCol);
			}
			else
				ToggleSortCol(hList, 0);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED )
			{
				bool notify = false;

				switch( LOWORD(wParam) )
				{
				case ID_EDIT_REDIRECT:
					{
						HWND hList   = GetDlgItem(hDlg, IDC_WFS_LIST);
						int  item    = ListView_GetNextItem(hList, (WPARAM)-1, LVNI_SELECTED);
						bool checked = item != -1 ? ListView_GetCheckState(hList, item) == TRUE : false;
						SetSpecialsPortability(hList, item, !checked);
						notify = true;
					}
					break;

				case ID_EDIT_MERGE:     break;
				case ID_EDIT_RELTOROOT: break;
				case ID_EDIT_RELOUTREL: break;
				case ID_EDIT_RELOUTABS: break;
				}

				if( notify )
					SendMessage(hDlg, WM_APP, 0, 0);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
				SendMessage(hDlg, WM_APP, 0, 0);
			}
			else
			if( pNMH->code == (UINT)NM_CLICK )
			{
				LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
				if(          pNMH->idFrom != IDC_WFS_LIST ) break;

				bool notify = false;

				switch( pNMLV->iSubItem )
				{
				case 0: // portably stored column
					{
						LVHITTESTINFO hti     = { pNMLV->ptAction.x, pNMLV->ptAction.y, 0, 0, 0};
						int           item    =   ListView_HitTest(pNMH->hwndFrom, &hti);
						bool          checked =   item != -1 ? ListView_GetCheckState(pNMH->hwndFrom, item) == TRUE : false;

						if( (hti.flags & LVHT_ONITEMSTATEICON) == LVHT_ONITEMSTATEICON )
						{
							SetSpecialsPortability(pNMH->hwndFrom, pNMLV->iItem, !checked);
							notify = true;
						}
					}
					break;

				case 1: // merge column
					{
						tchar merge[2]  = _T(""), szsfn[3] = _T(""), spath[1024] = _T("");
						ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, merge, SIZEOF(merge));
						ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, 2,               szsfn, SIZEOF(szsfn));
						ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, 4,               spath, SIZEOF(spath));
						bool  newmerged = *merge == _T('\0'); // state toggle
						ListView_SetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, (LPTSTR)(newmerged ? yes : _T('\0')));
						SetKeyVal(gPackage.wfsignk, gPackage.wfsignv, gPackage.wfsignvo, szsfn, newmerged ? NULL : spath, newmerged ? NULL : szsfn);
						notify = true;
					}
					break;

				case 3: // portable path column
					{
						tchar                                                 spath[1024] = _T("");
						ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, 4, spath, SIZEOF(spath));

						HMENU hMenu  = LoadMenu(gRuntime.hModule, MAKEINTRESOURCE(IDR_POPUP));
						HMENU hPopup = GetSubMenu(hMenu, POPUPPFSSDIR);

						bool  redird = IsPathIncluded(spath, gPackage);
						bool  merged = IsPathMerged  (spath, gPackage);

						CheckMenuItem(hPopup, ID_EDIT_REDIRECT, MF_BYCOMMAND | (redird ? MF_CHECKED: MF_UNCHECKED));
						CheckMenuItem(hPopup, ID_EDIT_MERGE,    MF_BYCOMMAND | (merged ? MF_CHECKED: MF_UNCHECKED));

						MapWindowPoints(pNMLV->hdr.hwndFrom, NULL, (POINT*)&pNMLV->ptAction, 2);
						main::LoadText (hPopup);
						TrackPopupMenu (hPopup, 0, pNMLV->ptAction.x, pNMLV->ptAction.y, 0, hDlg, 0);
						DestroyMenu(hMenu);
					}
					break;
				}

				if( notify )
					SendMessage(hDlg, WM_APP, 0, 0);
			}
			else
			if( pNMH->code == LVN_COLUMNCLICK )
			{
				LPNMLISTVIEW  pNMLV = (LPNMLISTVIEW)pNMH;
				if(           pNMH->idFrom != IDC_WFS_LIST ) break;
				if(          !pNMLV )                        break;

				ToggleSortCol(pNMLV->hdr.hwndFrom, pNMLV->iSubItem);
			}
		}
		break;

	case WM_APP:
		{
			tchar spath[1024];
			bool  redird, merged;
			HWND  hList = GetDlgItem(hDlg, IDC_WFS_LIST);
			int   n     = ListView_GetItemCount(hList);

			for( int i  = 0; i < n; i++ )
			{
				ListView_GetItemText(hList, i, 4, spath, SIZEOF(spath));

				redird  = IsPathIncluded(spath, gPackage);
				merged  = IsPathMerged  (spath, gPackage);

				ListView_SetCheckState(hList, i, redird ? TRUE : FALSE);
				ListView_SetItemText  (hList, i, 1, (LPTSTR)(merged ? yes : _T("")));
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::RegrTypeDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static  uint ids[] = { IDC_CUSTOM, IDC_NONE, IDC_BASIC, IDC_BASICPLUS, IDC_RESTRICTED, IDC_SANDBOX, IDC_READONLY, IDC_ROPLUS };

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

/*			uint id      = IDC_BASIC;

			int regtype  = gPackage.regtype + 1;

			if( regtype >= 0 && regtype < (int)SIZEOF(ids) )
				id       = ids[regtype];

			for( int i   = 0; i < (int)SIZEOF(ids); i++ )
			{
				CheckDlgButton(hDlg, ids[i], id == ids[i] ? BST_CHECKED : BST_UNCHECKED);

				if( id == ids[i] )
					SetRegTypeDesc(hDlg, i);
			}*/
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED )
			{
				for( size_t i = 0; i < SIZEOF(ids); i++ )
				{
					if( LOWORD(wParam) == ids[i] )
					{
						SetRegTypeDesc(hDlg, i);
						break;
					}
				}

				if( LOWORD(wParam) != IDC_CUSTOM )
					CheckDlgButton(hDlg, IDC_CUSTOM, BST_UNCHECKED);

				switch( LOWORD(wParam) )
				{
				case IDC_CUSTOM:
					{
						gPackage.regtype   = rtCustom;
					}
					break;

				case IDC_NONE:
					{
						gPackage.regtype   = rtNone;
						gPackage.regredi   = false;
					}
					break;

				case IDC_BASIC:
					{
						gPackage.regtype   = rtBasic;
						gPackage.regredi   = true;
						gPackage.regfill   = true;
						gPackage.regmem    = 3;
						gPackage.regigndel = true;
						gPackage.regmerge  = true;
						gPackage.regtokens = true;
						gPackage.regdbase  = false;
					}
					break;

				case IDC_BASICPLUS:
					{
						gPackage.regtype   = rtBasicPlus;
						gPackage.regredi   = true;
						gPackage.regfill   = true;
						gPackage.regmem    = 3;
						gPackage.regigndel = true;
						gPackage.regmerge  = true;
						gPackage.regtokens = true;
						gPackage.regdbase  = true;
					}
					break;

				case IDC_RESTRICTED:
					{
						gPackage.regtype   = rtRestricted;
						gPackage.regredi   = true;
						gPackage.regfill   = true;
						gPackage.regmem    = 3;
						gPackage.regigndel = false;
						gPackage.regmerge  = false;
						gPackage.regtokens = true;
						gPackage.regdbase  = false;
					}
					break;

				case IDC_SANDBOX:
					{
						gPackage.regtype   = rtSandbox;
						gPackage.regredi   = true;
						gPackage.regfill   = true;
						gPackage.regmem    = 3;
						gPackage.regigndel = false;
						gPackage.regmerge  = false;
						gPackage.regtokens = true;
						gPackage.regdbase  = true;
					}
					break;

				case IDC_READONLY:
					{
						gPackage.regtype   = rtReadonly;
						gPackage.regredi   = true;
						gPackage.regfill   = true;
						gPackage.regmem    = 5;
						gPackage.regigndel = true;
						gPackage.regmerge  = true;
						gPackage.regtokens = true;
						gPackage.regdbase  = false;
					}
					break;

				case IDC_ROPLUS:
					{
						gPackage.regtype   = rtReadonlyPlus;
						gPackage.regredi   = true;
						gPackage.regfill   = true;
						gPackage.regmem    = 5;
						gPackage.regigndel = true;
						gPackage.regmerge  = false;
						gPackage.regtokens = true;
						gPackage.regdbase  = true;
					}
					break;
				}
			}

/*			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				if( IsDlgButtonChecked(hDlg, IDC_CUSTOM) == BST_CHECKED )
				{
					gPackage.regtype = rtCustom;
				}
				else
				{
					tstring reguse, regfill, regmem, regigndel, regmerge, regtokens, regdbase;
					tstring yes = _T("1"), no = _T("0"), three = _T("3"), five = _T("5");

					if( IsDlgButtonChecked(hDlg, IDC_NONE) == BST_CHECKED )
					{
						gPackage.regtype = rtNone;
						reguse           = no;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_BASIC) == BST_CHECKED )
					{
						gPackage.regtype = rtBasic;
						reguse           = yes;
						regfill          = yes;
						regmem           = three;
						regigndel        = yes;
						regmerge         = yes;
						regtokens        = yes;
						regdbase         = no;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_BASICPLUS) == BST_CHECKED )
					{
						gPackage.regtype = rtBasicPlus;
						reguse           = yes;
						regfill          = yes;
						regmem           = three;
						regigndel        = yes;
						regmerge         = yes;
						regtokens        = yes;
						regdbase         = yes;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_RESTRICTED) == BST_CHECKED )
					{
						gPackage.regtype = rtRestricted;
						reguse           = yes;
						regfill          = yes;
						regmem           = three;
						regigndel        = no;
						regmerge         = no;
						regtokens        = yes;
						regdbase         = no;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_SANDBOX) == BST_CHECKED )
					{
						gPackage.regtype = rtSandbox;
						reguse           = yes;
						regfill          = yes;
						regmem           = three;
						regigndel        = no;
						regmerge         = no;
						regtokens        = yes;
						regdbase         = yes;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_READONLY) == BST_CHECKED )
					{
						gPackage.regtype = rtReadonly;
						reguse           = yes;
						regfill          = yes;
						regmem           = five;
						regigndel        = yes;
						regmerge         = yes;
						regtokens        = yes;
						regdbase         = no;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_ROPLUS) == BST_CHECKED )
					{
						gPackage.regtype = rtReadonlyPlus;
						reguse           = yes;
						regfill          = yes;
						regmem           = five;
						regigndel        = yes;
						regmerge         = no;
						regtokens        = yes;
						regdbase         = yes;
					}

					tstring cfgpath = gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");

					if( reguse.size() )
						WritePrivateProfile(_T("Registry"),    _T("Use"),          reguse,    cfgpath);
					if( regfill.size() )
						WritePrivateProfile(_T("Redirection"), _T("FillRegistry"), regfill,   cfgpath);
					if( regmem.size() )
						WritePrivateProfile(_T("Redirection"), _T("MemRegistry"),  regmem,    cfgpath);
					if( regigndel.size() )
						WritePrivateProfile(_T("Redirection"), _T("RegIgnDel"),    regigndel, cfgpath);
					if( regmerge.size() )
						WritePrivateProfile(_T("Redirection"), _T("RegMerge"),     regmerge,  cfgpath);
					if( regtokens.size() )
						WritePrivateProfile(_T("Redirection"), _T("RegTokens"),    regtokens, cfgpath);
					if( regdbase.size() )
						WritePrivateProfile(_T("Redirection"), _T("RegDBase"),     regdbase,  cfgpath);
				}
			}*/
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
				uint id      = IDC_BASIC;

				int regtype  = gPackage.regtype + 1;

				if( regtype >= 0 && regtype < (int)SIZEOF(ids) )
					id       = ids[regtype];

				for( int i   = 0; i < (int)SIZEOF(ids); i++ )
				{
					CheckDlgButton(hDlg, ids[i], id == ids[i] ? BST_CHECKED : BST_UNCHECKED);

					if( id == ids[i] )
						SetRegTypeDesc(hDlg, i);
				}
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::ChildrenDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			LVITEM   lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Name"),  _T("Type"),  _T("") };
			HWND     hList  =    GetDlgItem(hDlg, IDC_LIST);

			for( size_t c = 0; c < SIZEOF(ttls); c++ )
			{
				tstring  txt =   main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str(), 0, 0, 0, 0 };

				ListView_InsertColumn(hList, c, &lvc);
			}

			uint lvExStyle = LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT;
#ifdef LVS_EX_DOUBLEBUFFER
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_DOUBLEBUFFER : 0;
#endif
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_LABELTIP     : 0;

			ListView_SetExtendedListViewStyle(hList, lvExStyle);

			int     item;
			bool    used;
			tstring name, type;
			bool    includes = gPackage.prcexcvo.size() == 1 && gPackage.prcexcvo[0] == _T("*");

			CheckDlgButton(hDlg, IDC_USE,       gPackage.prcredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			tstrings* pKeys = includes ? &gPackage.prcinck  : &gPackage.prcexck;
			tstrings* pVals = includes ? &gPackage.prcincvo : &gPackage.prcexcvo;

			for( size_t i = 0; i < pVals->size(); i++ )
			{
				name        =  string::split(pVals->at(i), false, false, true,  true);
				type        =  string::split(pVals->at(i), false, false, false, true);
				used        =  name.size() && name[0] != gInactive;
				lvi.pszText = (LPTSTR)name.c_str();
				lvi.lParam  = _ttoi(pKeys->at(i).c_str());

				if( !used )
					 lvi.pszText++;

				if( _tcsicmp(type.c_str(), _T(".exe")) == 0 )
					type =   main::LoadText(_T("Application"));
				else
				if( _tcsicmp(type.c_str(), _T(".scr")) == 0 )
					type =   main::LoadText(_T("Screen saver"));
				else
					type =   main::LoadText(_T("Unknown"));

				item = ListView_InsertItem(hList, &lvi);

				ListView_SetCheckState(hList, item, used ? TRUE : FALSE);
				ListView_SetItemText  (hList, item, 1, (LPTSTR)type.c_str());
			}

			if( ListView_GetItemCount(hList) )
			{
				for( size_t c = 0; c < SIZEOF(ttls); c++ )
					ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
			}
			else
			{
				for( size_t c = 0; c < SIZEOF(ttls); c++ )
					ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);
			}
		}
		break;

	case WM_APP:
		{
			HWND   hList = (HWND)lParam;
			size_t nc    =  Header_GetItemCount(ListView_GetHeader(hList));

			for( size_t c = 0; c < nc; c++ )
				ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);

			ListView_Update(hList, wParam);
			ListView_Arrange(hList, LVA_DEFAULT);
			ListView_RedrawItems(hList, 0, ListView_GetItemCount(hList));
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_ADD )
			{
				LVITEM lvi   = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Filename.exe");
				lvi.lParam   =    GetUniqueKey(hList);
				int    item  =    ListView_InsertItem(hList, &lvi);

				SetFocus(hList);
				ListView_SetItemState(hList, (WPARAM)-1, 0, LVIS_FOCUSED | LVIS_SELECTED);
				ListView_SetCheckState(hList, item, TRUE);

				HWND   hEdit =    ListView_EditLabel(hList, item);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_REMOVE )
			{
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);

				int     item;
				while( (item = ListView_GetNextItem(hList, (WPARAM)-1, LVNI_SELECTED)) != -1 )
				{
					ListView_DeleteItem(hList, item);
				}
			}
/*			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  name;
				tchar    val[1024];
				tstrings itmk, itmv;

				HWND     hList   =   GetDlgItem(hDlg, IDC_LIST);
				size_t   nitems  =   ListView_GetItemCount(hList);
				LVITEM   lvi     = { LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//				tstring  cfgpath =   gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
				bool     exclude =   IsDlgButtonChecked(hDlg, IDC_EXCLUDES) == BST_CHECKED;
				gPackage.prcredi =   IsDlgButtonChecked(hDlg, IDC_USE)      == BST_CHECKED;

				for( size_t i = 0; i < nitems; i++ )
				{
					lvi.iItem = i;
					ListView_GetItemText(hList, i, 0, val, SIZEOF(val));
					ListView_GetItem(hList, &lvi);

					name = val;
					if( !ListView_GetCheckState(hList, i) )
						name = gInactive + name;

					itmk.push_back(string::totstr(lvi.lParam));
					itmv.push_back(name);
				}

//				WritePrivateProfile(_T("Redirection"), _T("RedirMisc"), gPackage.prcredi, cfgpath);
//
//				for( size_t i = 0; i < gPackage.prcexck.size(); i++ )
//					WritePrivateProfile(_T("ChildExclude"), gPackage.prcexck[i].c_str(), (LPCTSTR)NULL, cfgpath);
//
//				for( size_t i = 0; i < gPackage.prcinck.size(); i++ )
//					WritePrivateProfile(_T("ChildInclude"), gPackage.prcinck[i].c_str(), (LPCTSTR)NULL, cfgpath);

				gPackage.prcexck.clear();
				gPackage.prcexcv.clear();
				gPackage.prcexcvo.clear();
				gPackage.prcinck.clear();
				gPackage.prcincv.clear();
				gPackage.prcincvo.clear();

				if( exclude )
				{
					gPackage.prcexck = itmk;
					gPackage.prcexcv = gPackage.prcexcvo = itmv;
				}
				else
				{
//					WritePrivateProfile(_T("ChildExclude"), _T("1"), _T("*"), cfgpath);

					gPackage.prcinck = itmk;
					gPackage.prcincv = gPackage.prcincvo = itmv;
				}

//				for( size_t i = 0; i < gPackage.prcexck.size(); i++ )
//					WritePrivateProfile(_T("ChildExclude"), gPackage.prcexck[i].c_str(), gPackage.prcexcvo[i], cfgpath);
//
//				for( size_t i = 0; i < gPackage.prcinck.size(); i++ )
//					WritePrivateProfile(_T("ChildInclude"), gPackage.prcinck[i].c_str(), gPackage.prcincvo[i], cfgpath);
			}*/
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
			}
			else
			if( pNMH->code == LVN_ENDLABELEDIT )
			{
				NMLVDISPINFO* pDI = (NMLVDISPINFO*)lParam;

				if( pDI && pDI->item.pszText && *pDI->item.pszText )
				{
					PostMessage(hDlg, WM_APP, pDI->item.iItem, (LPARAM)pDI->hdr.hwndFrom);
					SetWindowLong(hDlg, DWL_MSGRESULT, TRUE);
					return TRUE;
				}
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::FileSystDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static  int gNCols;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			int      fmtse[]  = {  LVCFMT_LEFT,                  LVCFMT_CENTER,     LVCFMT_LEFT,              LVCFMT_LEFT };
			LPCTSTR  ttlse[]  = { _T("PFS Relative Path Name"), _T("Stored Subs"), _T("Config Path String"), _T("") };
			int      fmtsi[]  = {  LVCFMT_LEFT,                  LVCFMT_LEFT,              LVCFMT_LEFT };
			LPCTSTR  ttlsi[]  = { _T("PFS Relative Path Name"), _T("Config Path String"), _T("") };
			HWND     hList    =    GetDlgItem(hDlg, IDC_LIST);
			bool     includes =    gPackage.wfsexcvo.size() == 1 && gPackage.wfsexcv[0] == _T("*");
			int      ncols    =    includes ? SIZEOF(ttlsi) : SIZEOF(ttlse);
			LPCTSTR* ttls     =    includes ? ttlsi         : ttlse;
			int*     fmts     =    includes ? fmtsi         : fmtse;

			gNCols = ncols;

			for( int c = 0; c < gNCols; c++ )
			{
				tstring  txt =   main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str(), 0, 0, 0, 0 };

				ListView_InsertColumn(hList, c, &lvc);
			}

			uint lvExStyle = LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT;
#ifdef LVS_EX_DOUBLEBUFFER
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_DOUBLEBUFFER : 0;
#endif
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_LABELTIP     : 0;

			ListView_SetExtendedListViewStyle(hList, lvExStyle);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_ADD )
			{
				LVITEM lvi   = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Filesystem Path");
				lvi.lParam   =    GetUniqueKey(hList);
				int    item  =    ListView_InsertItem(hList, &lvi);

				SetFocus(hList);
				ListView_SetItemState(hList, (WPARAM)-1, 0, LVIS_FOCUSED | LVIS_SELECTED);
				ListView_SetCheckState(hList, item, TRUE);

				HWND   hEdit =    ListView_EditLabel(hList, item);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_REMOVE )
			{
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);

				int     item;
				while( (item = ListView_GetNextItem(hList, (WPARAM)-1, LVNI_SELECTED)) != -1 )
				{
					ListView_DeleteItem(hList, item);
				}
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
/*				HWND    hList    =   GetDlgItem(hDlg, IDC_LIST);
				bool    includes =   gPackage.wfsexcvo.size() == 1 && gPackage.wfsexcv[0] == _T("*");

				CheckDlgButton(hDlg, IDC_USE,       gPackage.wfsredi ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

				SetDlgItemText(hDlg, IDC_PATH,      gPackage.wfspath.c_str());

				tstrings* pKeys = includes ? &gPackage.wfsinck  : &gPackage.wfsexck;
				tstrings* pVals = includes ? &gPackage.wfsincvo : &gPackage.wfsexcvo;

				ListView_DeleteAllItems(hList);

				for( size_t i = 0; i < pKeys->size(); i++ )
					FileSystInsert(hList, pKeys, pVals, pVals, includes, i);

//				if( !includes ) // these need to go into a separate list somehow
//				{
//					pKeys = &gPackage.wfsinck;
//					pVals = &gPackage.wfsincvo;
//
//					for( size_t i = 0; i < pKeys->size(); i++ )
//						FileSystInsert(hList, pKeys, pVals, pVals, false, i);
//				}

				if( ListView_GetItemCount(hList) )
				{
					for( int c = 0; c < gNCols; c++ )
						ListView_SetColumnWidth(hList, c, c == 0 && gNCols > 1 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
				}
				else
				{
					for( int c = 0; c < gNCols; c++ )
						ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);
				}*/
				SendMessage(hDlg, WM_APP+1, 0, 0);
			}
			else
			if( pNMH->code == (UINT)NM_CLICK )
			{
				LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
				if(          pNMH->idFrom != IDC_LIST ) break;
				if(          pNMLV->iSubItem != 0 ) break;

				LVHITTESTINFO hti     = { pNMLV->ptAction.x, pNMLV->ptAction.y, 0, 0, 0};
				int           item    =   ListView_HitTest(pNMH->hwndFrom, &hti);
				bool          checked =   item != -1 ? ListView_GetCheckState(pNMH->hwndFrom, item) == TRUE : false;

				if( (hti.flags & LVHT_ONITEMSTATEICON) == LVHT_ONITEMSTATEICON )
				{
					checked = !checked; // state toggle

					bool   includes =   gPackage.wfsexcvo.size() == 1 && gPackage.wfsexcv[0] == _T("*");
					int    sub      =   includes ? 1 : 2;
					LVITEM lvi      = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

					if( ListView_GetItem(pNMH->hwndFrom, &lvi) )
					{
						tchar                                           text[1024];
						ListView_GetItemText(pNMH->hwndFrom, item, sub, text, SIZEOF(text));

						tstring   cpath =  text;
						tstring   key   =  string::totstr((ulong)lvi.lParam);
						tstring   val   = !checked  ?  gInactive + cpath : main::GetSpecialFolderPathDetokenize(cpath);
						tstring   valo  = !checked  ?  val               : cpath;
						tstrings& keys  =  includes ?  gPackage.wfsinck  : gPackage.wfsexck;
						tstrings& vals  =  includes ?  gPackage.wfsincv  : gPackage.wfsexcv;
						tstrings& valso =  includes ?  gPackage.wfsincvo : gPackage.wfsexcvo;

						SetKeyVal(keys, vals, valso, key, val.c_str(), valo.c_str());
						PostMessage(hDlg, WM_APP+1, 0, 0); // do after listview check state has been properly set
					}
				}
			}
			else
			if( pNMH->code == LVN_ENDLABELEDIT )
			{
				NMLVDISPINFO* pDI = (NMLVDISPINFO*)lParam;

				if( pDI && pDI->item.pszText && *pDI->item.pszText )
				{
					ListView_SetItemText(pDI->hdr.hwndFrom, pDI->item.iItem, 2, pDI->item.pszText);
					PostMessage(hDlg, WM_APP, pDI->item.iItem, (LPARAM)pDI->hdr.hwndFrom);
					SetWindowLong(hDlg, DWL_MSGRESULT, TRUE);
					return TRUE;
				}
			}
		}
		break;

	case WM_APP:
		{
			HWND   hList  = (HWND)lParam;
			size_t nc     =  Header_GetItemCount(ListView_GetHeader(hList));

			for( size_t c =  0; c < nc; c++ )
				ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);

			ListView_Update(hList, wParam);
			ListView_Arrange(hList, LVA_DEFAULT);
			ListView_RedrawItems(hList, 0, ListView_GetItemCount(hList));
		}
		break;

	case WM_APP+1:
		{
			HWND    hList    =   GetDlgItem(hDlg, IDC_LIST);
			bool    includes =   gPackage.wfsexcvo.size() == 1 && gPackage.wfsexcv[0] == _T("*");

			CheckDlgButton(hDlg, IDC_USE,       gPackage.wfsredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			SetDlgItemText(hDlg, IDC_PATH,      gPackage.wfspath.c_str());

			tstrings* pKeys = includes ? &gPackage.wfsinck  : &gPackage.wfsexck;
			tstrings* pVals = includes ? &gPackage.wfsincvo : &gPackage.wfsexcvo;

			ListView_DeleteAllItems(hList);

			for( size_t i = 0; i < pKeys->size(); i++ )
				FileSystInsert(hList, pKeys, pVals, pVals, includes, i);

/*			if( !includes ) // these need to go into a separate list somehow
			{
				pKeys = &gPackage.wfsinck;
				pVals = &gPackage.wfsincvo;

				for( size_t i = 0; i < pKeys->size(); i++ )
					FileSystInsert(hList, pKeys, pVals, pVals, false, i);
			}*/

			if( ListView_GetItemCount(hList) )
			{
				for( int c = 0; c < gNCols; c++ )
					ListView_SetColumnWidth(hList, c, c == 0 && gNCols > 1 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
			}
			else
			{
				for( int c = 0; c < gNCols; c++ )
					ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
void pkgEdit::FileSystInsert(HWND hList, ctstrings* pKeys, ctstrings* pVals, ctstrings* pValso, bool includes, int i)
{
	LVITEM  lvi  = { LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	tstring cpth =   pVals->at(i);
	tstring name =   main::GetSpecialFolderPathDetokenize(cpth, false);
	tstring subs =  _T("");
	bool    used =   cpth.size() && cpth[0] != gInactive;
	lvi.pszText  =  (LPTSTR)name.c_str();
	lvi.lParam   =  _ttoi(pKeys->at(i).c_str());

	if( !used )
		 lvi.pszText++;

	if( !includes )
	{
		for( size_t inc = 0; inc < gPackage.wfsincvo.size(); inc++ )
		{
			if( gPackage.wfsincvo[inc].size() >= cpth.size() )
			{
				if( _tcsnicmp(gPackage.wfsincvo[inc].c_str(), cpth.c_str(), cpth.size()) == 0 )
				{
					if( gPackage.wfsincvo[inc][cpth.size()] == PATHSEPC )
					{
						subs = main::LoadText(_T("Yes"));
						break;
					}
				}
			}
		}
	}

	int item = ListView_InsertItem(hList, &lvi);

	ListView_SetCheckState(hList, item, used ? TRUE : FALSE);

	if( !used )
		cpth = cpth.substr(1);

	if( includes )
	{
		ListView_SetItemText(hList, item, 1, (LPTSTR)cpth.c_str());
	}
	else
	{
		ListView_SetItemText(hList, item, 1, (LPTSTR)subs.c_str());
		ListView_SetItemText(hList, item, 2, (LPTSTR)cpth.c_str());
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::RegistryDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

//			LVITEM   lvi    = {  LVIF_TEXT |  LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Name"),  _T("") };
			HWND     hList  =    GetDlgItem(hDlg, IDC_LIST);

			for( size_t c = 0; c < SIZEOF(ttls); c++ )
			{
				tstring  txt =   main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str(), 0, 0, 0, 0 };

				ListView_InsertColumn(hList, c, &lvc);
			}

			uint lvExStyle = LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT;
#ifdef LVS_EX_DOUBLEBUFFER
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_DOUBLEBUFFER : 0;
#endif
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_LABELTIP     : 0;

			ListView_SetExtendedListViewStyle(hList, lvExStyle);

/*			int     item;
			bool    used;
			tstring name, type;
			bool    includes = gPackage.regexcvo.size() == 1 && gPackage.regexcvo[0] == _T("*");

			CheckDlgButton(hDlg, IDC_USE,       gPackage.regredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			SetDlgItemText(hDlg, IDC_PATH,      gPackage.regpath.c_str());

			tstrings* pKeys = includes ? &gPackage.reginck  : &gPackage.regexck;
			tstrings* pVals = includes ? &gPackage.regincvo : &gPackage.regexcvo;

			for( size_t i = 0; i < pVals->size(); i++ )
			{
				name        =  pVals->at(i);
				used        =  name.size() && name[0] != gInactive;
				lvi.pszText = (LPTSTR)name.c_str();
				lvi.lParam  = _ttoi(pKeys->at(i).c_str());

				if( !used )
					 lvi.pszText++;

				item = ListView_InsertItem(hList, &lvi);

				ListView_SetCheckState(hList, item, used ? TRUE : FALSE);
			}

			if( ListView_GetItemCount(hList) )
			{
				for( size_t c = 0; c < SIZEOF(ttls); c++ )
					ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
			}
			else
			{
				for( size_t c = 0; c < SIZEOF(ttls); c++ )
					ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);
			}*/
		}
		break;

	case WM_APP:
		{
			HWND   hList = (HWND)lParam;
			size_t nc    =  Header_GetItemCount(ListView_GetHeader(hList));

			for( size_t c = 0; c < nc; c++ )
				ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);

			ListView_Update(hList, wParam);
			ListView_Arrange(hList, LVA_DEFAULT);
			ListView_RedrawItems(hList, 0, ListView_GetItemCount(hList));
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_ADD )
			{
				LVITEM lvi   = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Registry Key");
				lvi.lParam   =    GetUniqueKey(hList);
				int    item  =    ListView_InsertItem(hList, &lvi);

				SetFocus(hList);
				ListView_SetItemState(hList, (WPARAM)-1, 0, LVIS_FOCUSED | LVIS_SELECTED);
				ListView_SetCheckState(hList, item, TRUE);

				HWND   hEdit =    ListView_EditLabel(hList, item);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_REMOVE )
			{
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);

				int     item;
				while( (item = ListView_GetNextItem(hList, (WPARAM)-1, LVNI_SELECTED)) != -1 )
				{
					ListView_DeleteItem(hList, item);
				}
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_USE )
			{
				gPackage.regredi = IsDlgButtonChecked(hDlg, IDC_USE) == BST_CHECKED;
				gPackage.regtype = GetRegType(gPackage);
			}
/*			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  name;
				tchar    val[1024];
				tstrings itmk, itmv;

				HWND     hList   =   GetDlgItem(hDlg, IDC_LIST);
				size_t   nitems  =   ListView_GetItemCount(hList);
				LVITEM   lvi     = { LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//				tstring  cfgpath =   gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
				bool     exclude =   IsDlgButtonChecked(hDlg, IDC_EXCLUDES) == BST_CHECKED;
				gPackage.regredi =   IsDlgButtonChecked(hDlg, IDC_USE)      == BST_CHECKED;
				gPackage.regpath =   dlg::GetCtlTxt(hDlg, IDC_PATH);

				for( size_t i = 0; i < nitems; i++ )
				{
					lvi.iItem = i;
					ListView_GetItemText(hList, i, 0, val, SIZEOF(val));
					ListView_GetItem(hList, &lvi);

					name = val;
					if( !ListView_GetCheckState(hList, i) )
						name = gInactive + name;

					itmk.push_back(string::totstr(lvi.lParam));
					itmv.push_back(name);
				}

//				WritePrivateProfile(_T("Registry"), _T("Use"),  gPackage.regredi, cfgpath);
//				WritePrivateProfile(_T("Registry"), _T("Data"), gPackage.regpath, cfgpath);
//
//				for( size_t i = 0; i < gPackage.regexck.size(); i++ )
//					WritePrivateProfile(_T("RegistryExclude"), gPackage.regexck[i].c_str(), (LPCTSTR)NULL, cfgpath);
//
//				for( size_t i = 0; i < gPackage.reginck.size(); i++ )
//					WritePrivateProfile(_T("RegistryInclude"), gPackage.reginck[i].c_str(), (LPCTSTR)NULL, cfgpath);

				gPackage.regexck.clear();
				gPackage.regexcv.clear();
				gPackage.regexcvo.clear();
				gPackage.reginck.clear();
				gPackage.regincv.clear();
				gPackage.regincvo.clear();

				if( exclude )
				{
					gPackage.regexck = itmk;
					gPackage.regexcv = gPackage.regexcvo = itmv;
				}
				else
				{
//					WritePrivateProfile(_T("RegistryExclude"), _T("1"), _T("*"), cfgpath);
//					SetKeyVal(gPackage.regexck, gPackage.regexcv, _T("1"), _T("*"));

					gPackage.reginck = itmk;
					gPackage.regincv = gPackage.regincvo = itmv;
				}

//				for( size_t i = 0; i < gPackage.regexck.size(); i++ )
//					WritePrivateProfile(_T("RegistryExclude"), gPackage.regexck[i].c_str(), gPackage.regexcvo[i], cfgpath);
//
//				for( size_t i = 0; i < gPackage.reginck.size(); i++ )
//					WritePrivateProfile(_T("RegistryInclude"), gPackage.reginck[i].c_str(), gPackage.regincvo[i], cfgpath);
			}*/
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
				int     item;
				bool    used;
				tstring name, type;
//				size_t  ncols    =    SIZEOF(ttls);
				size_t  ncols    =    2;
				HWND    hList    =    GetDlgItem(hDlg, IDC_LIST);
				LVITEM  lvi      = {  LVIF_TEXT |  LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				bool    includes =    gPackage.regexcvo.size() == 1 && gPackage.regexcvo[0] == _T("*");

				CheckDlgButton(hDlg, IDC_USE,       gPackage.regredi ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

				SetDlgItemText(hDlg, IDC_PATH,      gPackage.regpath.c_str());

				tstrings* pKeys = includes ? &gPackage.reginck  : &gPackage.regexck;
				tstrings* pVals = includes ? &gPackage.regincvo : &gPackage.regexcvo;

				ListView_DeleteAllItems(hList);

				for( size_t i = 0; i < pVals->size(); i++ )
				{
					name        =  pVals->at(i);
					used        =  name.size() && name[0] != gInactive;
					lvi.pszText = (LPTSTR)name.c_str() + (used ? 0 : 1);
					lvi.lParam  = _ttoi(pKeys->at(i).c_str());
					item        =  ListView_InsertItem(hList, &lvi);

					ListView_SetCheckState(hList, item, used ? TRUE : FALSE);
				}

				if( ListView_GetItemCount(hList) )
				{
					for( size_t c = 0; c < ncols; c++ )
						ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
				}
				else
				{
					for( size_t c = 0; c < ncols; c++ )
						ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);
				}
			}
			else
			if( pNMH->code == LVN_ENDLABELEDIT )
			{
				NMLVDISPINFO* pDI = (NMLVDISPINFO*)lParam;

				if( pDI && pDI->item.pszText && *pDI->item.pszText )
				{
					PostMessage(hDlg, WM_APP, pDI->item.iItem, (LPARAM)pDI->hdr.hwndFrom);
					SetWindowLong(hDlg, DWL_MSGRESULT, TRUE);
					return TRUE;
				}
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::Reg1PlusDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED )
			{
				uint ctrlID  = LOWORD(wParam);
				bool checked = IsDlgButtonChecked(hDlg, ctrlID) == BST_CHECKED;

				switch( LOWORD(wParam) )
				{
				case IDC_REGFILL:   gPackage.regfill   = checked;         break;
				case IDC_REGMEM:    gPackage.regmem    = checked ? 3 : 5; break;
				case IDC_REGIGNDEL: gPackage.regigndel = checked;         break;
				case IDC_REGMERGE:  gPackage.regmerge  = checked;         break;
				case IDC_REGTOKENS: gPackage.regtokens = checked;         break;
				case IDC_REGDBASE:  gPackage.regdbase  = checked;         break;
				}

				gPackage.regtype = GetRegType(gPackage);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
				CheckDlgButton(hDlg, IDC_REGFILL,   gPackage.regfill     ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_REGMEM,    gPackage.regmem == 3 ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_REGIGNDEL, gPackage.regigndel   ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_REGMERGE,  gPackage.regmerge    ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_REGTOKENS, gPackage.regtokens   ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_REGDBASE,  gPackage.regdbase    ? BST_CHECKED : BST_UNCHECKED);
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::RegTokenDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			LVITEM   lvi    = {  LVIF_TEXT |  LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Name"),  _T("") };
			HWND     hList  =    GetDlgItem(hDlg, IDC_LIST);

			for( size_t c = 0; c < SIZEOF(ttls); c++ )
			{
				tstring  txt =   main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str(), 0, 0, 0, 0 };

				ListView_InsertColumn(hList, c, &lvc);
			}

			uint lvExStyle = LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT;
#ifdef LVS_EX_DOUBLEBUFFER
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_DOUBLEBUFFER : 0;
#endif
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_LABELTIP     : 0;

			ListView_SetExtendedListViewStyle(hList, lvExStyle);

			int     item;
			bool    used;
			tstring name, type;
			bool    includes = gPackage.tokexcvo.size() == 1 && gPackage.tokexcvo[0] == _T("*");

//			CheckDlgButton(hDlg, IDC_USE,       gPackage.regredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			tstrings* pKeys = includes ? &gPackage.tokinck  : &gPackage.tokexck;
			tstrings* pVals = includes ? &gPackage.tokincvo : &gPackage.tokexcvo;

			for( size_t i = 0; i < pVals->size(); i++ )
			{
				name        =  pVals->at(i);
				used        =  name.size() && name[0] != gInactive;
				lvi.pszText = (LPTSTR)name.c_str();
				lvi.lParam  = _ttoi(pKeys->at(i).c_str());

				if( !used )
					 lvi.pszText++;

				item = ListView_InsertItem(hList, &lvi);

				ListView_SetCheckState(hList, item, used ? TRUE : FALSE);
			}

			if( ListView_GetItemCount(hList) )
			{
				for( size_t c = 0; c < SIZEOF(ttls); c++ )
					ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
			}
			else
			{
				for( size_t c = 0; c < SIZEOF(ttls); c++ )
					ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);
			}
		}
		break;

	case WM_APP:
		{
			HWND   hList = (HWND)lParam;
			size_t nc    =  Header_GetItemCount(ListView_GetHeader(hList));

			for( size_t c = 0; c < nc; c++ )
				ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);

			ListView_Update(hList, wParam);
			ListView_Arrange(hList, LVA_DEFAULT);
			ListView_RedrawItems(hList, 0, ListView_GetItemCount(hList));
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_ADD )
			{
				LVITEM lvi   = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Registry Key");
				lvi.lParam   =    GetUniqueKey(hList);
				int    item  =    ListView_InsertItem(hList, &lvi);

				SetFocus(hList);
				ListView_SetItemState(hList, (WPARAM)-1, 0, LVIS_FOCUSED | LVIS_SELECTED);
				ListView_SetCheckState(hList, item, TRUE);

				HWND   hEdit =    ListView_EditLabel(hList, item);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_REMOVE )
			{
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);

				int     item;
				while( (item = ListView_GetNextItem(hList, (WPARAM)-1, LVNI_SELECTED)) != -1 )
				{
					ListView_DeleteItem(hList, item);
				}
			}
/*			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  name;
				tchar    val[1024];
				tstrings itmk, itmv;

				HWND     hList   =   GetDlgItem(hDlg, IDC_LIST);
				size_t   nitems  =   ListView_GetItemCount(hList);
				LVITEM   lvi     = { LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//				tstring  cfgpath =   gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
				bool     exclude =   IsDlgButtonChecked(hDlg, IDC_EXCLUDES) == BST_CHECKED;

				for( size_t i = 0; i < nitems; i++ )
				{
					lvi.iItem = i;
					ListView_GetItemText(hList, i, 0, val, SIZEOF(val));
					ListView_GetItem(hList, &lvi);

					name = val;
					if( !ListView_GetCheckState(hList, i) )
						name = gInactive + name;

					itmk.push_back(string::totstr(lvi.lParam));
					itmv.push_back(name);
				}

//				for( size_t i = 0; i < gPackage.tokexck.size(); i++ )
//					WritePrivateProfile(_T("RegistryTokenExclude"), gPackage.tokexck[i].c_str(), (LPCTSTR)NULL, cfgpath);
//
//				for( size_t i = 0; i < gPackage.tokinck.size(); i++ )
//					WritePrivateProfile(_T("RegistryTokenInclude"), gPackage.tokinck[i].c_str(), (LPCTSTR)NULL, cfgpath);

				gPackage.tokexck.clear();
				gPackage.tokexcv.clear();
				gPackage.tokexcvo.clear();
				gPackage.tokinck.clear();
				gPackage.tokincv.clear();
				gPackage.tokincvo.clear();

				if( exclude )
				{
					gPackage.tokexck = itmk;
					gPackage.tokexcv = gPackage.tokexcvo = itmv;
				}
				else
				{
//					WritePrivateProfile(_T("RegistryTokenExclude"), _T("1"), _T("*"), cfgpath);

					gPackage.tokinck = itmk;
					gPackage.tokincv = gPackage.tokincvo = itmv;
				}

//				for( size_t i = 0; i < gPackage.tokexck.size(); i++ )
//					WritePrivateProfile(_T("RegistryTokenExclude"), gPackage.tokexck[i].c_str(), gPackage.tokexcvo[i], cfgpath);
//
//				for( size_t i = 0; i < gPackage.tokinck.size(); i++ )
//					WritePrivateProfile(_T("RegistryTokenInclude"), gPackage.tokinck[i].c_str(), gPackage.tokincvo[i], cfgpath);
			}*/
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
			}
			else
			if( pNMH->code == LVN_ENDLABELEDIT )
			{
				NMLVDISPINFO* pDI = (NMLVDISPINFO*)lParam;

				if( pDI && pDI->item.pszText && *pDI->item.pszText )
				{
					PostMessage(hDlg, WM_APP, pDI->item.iItem, (LPARAM)pDI->hdr.hwndFrom);
					SetWindowLong(hDlg, DWL_MSGRESULT, TRUE);
					return TRUE;
				}
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::PortaRegDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			LVITEM   lvi    = {  LVIF_TEXT |  LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Name"),  _T("") };
			HWND     hList  =    GetDlgItem(hDlg, IDC_LIST);

			for( size_t c = 0; c < SIZEOF(ttls); c++ )
			{
				tstring  txt =   main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str(), 0, 0, 0, 0 };

				ListView_InsertColumn(hList, c, &lvc);
			}

			uint lvExStyle = LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT;
#ifdef LVS_EX_DOUBLEBUFFER
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_DOUBLEBUFFER : 0;
#endif
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_LABELTIP     : 0;

			ListView_SetExtendedListViewStyle(hList, lvExStyle);

			int     item;
			bool    used;
			tstring name, type;
			bool    includes = gPackage.prsexcvo.size() == 1 && gPackage.prsexcvo[0] == _T("*");

//			CheckDlgButton(hDlg, IDC_USE,       gPackage.regredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			tstrings* pKeys = includes ? &gPackage.prsinck  : &gPackage.prsexck;
			tstrings* pVals = includes ? &gPackage.prsincvo : &gPackage.prsexcvo;

			for( size_t i = 0; i < pVals->size(); i++ )
			{
				name        =  pVals->at(i);
				used        =  name.size() && name[0] != gInactive;
				lvi.pszText = (LPTSTR)name.c_str();
				lvi.lParam  = _ttoi(pKeys->at(i).c_str());

				if( !used )
					 lvi.pszText++;

				item = ListView_InsertItem(hList, &lvi);

				ListView_SetCheckState(hList, item, used ? TRUE : FALSE);
			}

			if( ListView_GetItemCount(hList) )
			{
				for( size_t c = 0; c < SIZEOF(ttls); c++ )
					ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
			}
			else
			{
				for( size_t c = 0; c < SIZEOF(ttls); c++ )
					ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);
			}
		}
		break;

	case WM_APP:
		{
			HWND   hList = (HWND)lParam;
			size_t nc    =  Header_GetItemCount(ListView_GetHeader(hList));

			for( size_t c = 0; c < nc; c++ )
				ListView_SetColumnWidth(hList, c, c == 0 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);

			ListView_Update(hList, wParam);
			ListView_Arrange(hList, LVA_DEFAULT);
			ListView_RedrawItems(hList, 0, ListView_GetItemCount(hList));
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_ADD )
			{
				LVITEM lvi   = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Registry Key");
				lvi.lParam   =    GetUniqueKey(hList);
				int    item  =    ListView_InsertItem(hList, &lvi);

				SetFocus(hList);
				ListView_SetItemState(hList, (WPARAM)-1, 0, LVIS_FOCUSED | LVIS_SELECTED);
				ListView_SetCheckState(hList, item, TRUE);

				HWND   hEdit =    ListView_EditLabel(hList, item);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_REMOVE )
			{
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);

				int     item;
				while( (item = ListView_GetNextItem(hList, (WPARAM)-1, LVNI_SELECTED)) != -1 )
				{
					ListView_DeleteItem(hList, item);
				}
			}
/*			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  name;
				tchar    val[1024];
				tstrings itmk, itmv;

				HWND     hList   =   GetDlgItem(hDlg, IDC_LIST);
				size_t   nitems  =   ListView_GetItemCount(hList);
				LVITEM   lvi     = { LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//				tstring  cfgpath =   gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
				bool     exclude =   IsDlgButtonChecked(hDlg, IDC_EXCLUDES) == BST_CHECKED;

				for( size_t i = 0; i < nitems; i++ )
				{
					lvi.iItem = i;
					ListView_GetItemText(hList, i, 0, val, SIZEOF(val));
					ListView_GetItem(hList, &lvi);

					name = val;
					if( !ListView_GetCheckState(hList, i) )
						name = gInactive + name;

					itmk.push_back(string::totstr(lvi.lParam));
					itmv.push_back(name);
				}

//				for( size_t i = 0; i < gPackage.prsexck.size(); i++ )
//					WritePrivateProfile(_T("PortableRegExclude"), gPackage.prsexck[i].c_str(), (LPCTSTR)NULL, cfgpath);
//
//				for( size_t i = 0; i < gPackage.prsinck.size(); i++ )
//					WritePrivateProfile(_T("PortableRegInclude"), gPackage.prsinck[i].c_str(), (LPCTSTR)NULL, cfgpath);

				gPackage.prsexck.clear();
				gPackage.prsexcv.clear();
				gPackage.prsexcvo.clear();
				gPackage.prsinck.clear();
				gPackage.prsincv.clear();
				gPackage.prsincvo.clear();

				if( exclude )
				{
					gPackage.prsexck = itmk;
					gPackage.prsexcv = gPackage.prsexcvo = itmv;
				}
				else
				{
//					WritePrivateProfile(_T("PortableRegExclude"), _T("1"), _T("*"), cfgpath);

					gPackage.prsinck = itmk;
					gPackage.prsincv = gPackage.prsincvo = itmv;
				}

//				for( size_t i = 0; i < gPackage.prsexck.size(); i++ )
//					WritePrivateProfile(_T("PortableRegExclude"), gPackage.prsexck[i].c_str(), gPackage.prsexcvo[i], cfgpath);
//
//				for( size_t i = 0; i < gPackage.prsinck.size(); i++ )
//					WritePrivateProfile(_T("PortableRegInclude"), gPackage.prsinck[i].c_str(), gPackage.prsincvo[i], cfgpath);
			}*/
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
			}
			else
			if( pNMH->code == LVN_ENDLABELEDIT )
			{
				NMLVDISPINFO* pDI = (NMLVDISPINFO*)lParam;

				if( pDI && pDI->item.pszText && *pDI->item.pszText )
				{
					PostMessage(hDlg, WM_APP, pDI->item.iItem, (LPARAM)pDI->hdr.hwndFrom);
					SetWindowLong(hDlg, DWL_MSGRESULT, TRUE);
					return TRUE;
				}
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::BasicLogDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED )
			{
				if( LOWORD(wParam) == IDC_USE || LOWORD(wParam) == IDC_DEBUG )
				{
					bool basic       = IsDlgButtonChecked(hDlg, IDC_USE)   == BST_CHECKED;
					bool debug       = IsDlgButtonChecked(hDlg, IDC_DEBUG) == BST_CHECKED;
					gPackage.logtype = debug ? 2 : (basic ? 1 : 0);
				}
			}
			else
			if( HIWORD(wParam) == EN_CHANGE   && LOWORD(wParam) == IDC_PATH )
			{
				tchar                          path[1024];
				GetDlgItemText(hDlg, IDC_PATH, path, SIZEOF(path));
				gPackage.logpath = path;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_SETACTIVE )
			{
				CheckDlgButton(hDlg, IDC_USE,   gPackage.logtype >  0 ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_DEBUG, gPackage.logtype == 2 ? BST_CHECKED : BST_UNCHECKED);
				SetDlgItemText(hDlg, IDC_PATH,  gPackage.logpath.c_str());
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int pkgEdit::CompareColText(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort, int col)
{
	tchar      text1[1024] =  _T("");
	tchar      text2[1024] =  _T("");
	LVFINDINFO lvfi        = { LVFI_PARAM, 0, 0, 0, 0, 0 };
	HWND       hList       =  (HWND)lParamSort;

	lvfi.lParam = lParam1;
	int  item1  = ListView_FindItem(hList, -1, &lvfi);
	lvfi.lParam = lParam2;
	int  item2  = ListView_FindItem(hList, -1, &lvfi);

	ListView_GetItemText(hList, item1, col, text1, SIZEOF(text1));
	ListView_GetItemText(hList, item2, col, text2, SIZEOF(text2));

	if( gSortUp[col] )
		return _tcsicmp(text1, text2);
	else
		return _tcsicmp(text2, text1);
}

// ----------------------------------------------------------------------------
int CALLBACK pkgEdit::CompareFolders(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	if( lParam1 == lParam2 ) return 0;

	if( gSortUp[2] )
		return lParam1 < lParam2 ? -1 : 1;
	else
		return lParam2 < lParam1 ? -1 : 1;
}

// ----------------------------------------------------------------------------
int CALLBACK pkgEdit::CompareMerged(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	return CompareColText(lParam1, lParam2, lParamSort, 1);
}

// ----------------------------------------------------------------------------
int CALLBACK pkgEdit::CompareNames(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	return CompareColText(lParam1, lParam2, lParamSort, 0);
}

// ----------------------------------------------------------------------------
int CALLBACK pkgEdit::ComparePortPath(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	return CompareColText(lParam1, lParam2, lParamSort, 3);
}

// ----------------------------------------------------------------------------
int CALLBACK pkgEdit::CompareSystPath(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	return CompareColText(lParam1, lParam2, lParamSort, 4);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring pkgEdit::GetJPESpecialFolder(int folder)
{
	tstring   sfold = string::totstr(folder);
	tstringIt kIt   = gPackage.wfspclk.begin();
	tstringIt vIt   = gPackage.wfspclv.begin();

	for( ; kIt != gPackage.wfspclk.end(); ++kIt, ++vIt )
	{
		if( _tcsicmp(kIt->c_str(), sfold.c_str()) == 0 )
			return *vIt;
	}

	return main::GetJPESpecialFolder(folder);
}

// ----------------------------------------------------------------------------
int pkgEdit::GetRegType(const pkgcfg& package)
{
	int regtype =  package.regredi ? pkgEdit::rtCustom : pkgEdit::rtNone;

	if( regtype == pkgEdit::rtCustom )
	{
	if( package.regfill && package.regmem == 3 &&  package.regigndel &&  package.regmerge && package.regtokens && !package.regdbase )
		regtype =  pkgEdit::rtBasic;        // basic - standalone
	else
	if( package.regfill && package.regmem == 3 &&  package.regigndel &&  package.regmerge && package.regtokens &&  package.regdbase )
		regtype =  pkgEdit::rtBasicPlus;    // basic plus - concurrent
	else
	if( package.regfill && package.regmem == 3 && !package.regigndel && !package.regmerge && package.regtokens && !package.regdbase )
		regtype =  pkgEdit::rtRestricted;   // restricted - standalone isolated
	else
	if( package.regfill && package.regmem == 3 && !package.regigndel && !package.regmerge && package.regtokens &&  package.regdbase )
		regtype =  pkgEdit::rtSandbox;      // sandbox - concurrent isolated
	else
	if( package.regfill && package.regmem == 5 &&  package.regigndel &&  package.regmerge && package.regtokens && !package.regdbase )
		regtype =  pkgEdit::rtReadonly;     // read-only - standalone
	else
	if( package.regfill && package.regmem == 5 &&  package.regigndel && !package.regmerge && package.regtokens && !package.regdbase )
		regtype =  pkgEdit::rtReadonlyPlus; // read-only restricted - standalone isolated
	}

	return regtype;
}

// ----------------------------------------------------------------------------
LPARAM pkgEdit::GetUniqueKey(HWND hList)
{
	LVITEM lvi = { LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	int    n   =   ListView_GetItemCount(hList);
	LPARAM ret =   n + 1;

	array<LPARAM>  keys;

	keys.reserve(n);

	for( lvi.iItem = 0; lvi.iItem < n; lvi.iItem++ )
	{
		if( ListView_GetItem(hList, &lvi) )
			keys.push_back(lvi.lParam);
	}

	if( !keys.empty() )
	{
		bool fnd = false;

		for( ret = 1000; ret < 1256; ret++ )
		{
			if( std::find(keys.begin(), keys.end(), ret) == keys.end() )
			{
				fnd = true;
				break;
			}
		}

		if( !fnd )
			ret = n + 1;
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool pkgEdit::IsPathIncluded(ctstring& path, const pkgcfg& package)
{
	if( !package.wfsredi ) return false;

	size_t plen     =   path.size(), vlen;
	bool   included = !(package.wfsexcv.size() == 1 && package.wfsexcv[0] == _T("*"));

	if( included )
	{
		int sf   = shell::GetSpecialFolder(path);
		included = sf != -1 && sf != 40;

		if( included )
		{
			for( size_t v = 0; v < package.wfsexcv.size(); v++ )
			{
				vlen = package.wfsexcv[v].size();

				if( plen < vlen ) continue;
				if( _tcsnicmp(package.wfsexcv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
				if( plen > vlen && path[vlen] != PATHSEPC ) continue;

				included = false;
				break;
			}
		}
#ifdef _DEBUG
		else
			bool breakit = true;
#endif
	}

	if( !included )
	{
		for( size_t v = 0; v < package.wfsincv.size(); v++ )
		{
			vlen = package.wfsincv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(package.wfsincv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != PATHSEPC ) continue;

			included = true;
			break;
		}
	}

/*	if( included )
	{
		included = false;

		for( size_t v = 0; v < package.wfspclk.size(); v++ )
		{
			vlen = package.wfspclk[v].size();

			if( plen >= vlen )
			{
				if( _tcsnicmp(package.wfspclk[v].c_str(), path.c_str(), vlen) == 0 )
				{
					included = true;
					break;
				}
			}
		}

		if( !included )
		{
			int sf   = shell::GetSpecialFolder(path);
			included = sf != -1 && sf != 40;
		}
	}*/

	return included;
}

// ----------------------------------------------------------------------------
bool pkgEdit::IsPathMerged(ctstring& path, const pkgcfg& package)
{
	bool   merged = true;
	size_t plen   = path.size(), vlen;

	for( size_t v = 0; v < package.wfsignv.size(); v++ )
	{
		vlen = package.wfsignv[v].size();

		if( plen < vlen ) continue;
		if( _tcsnicmp(package.wfsignv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
		if( plen > vlen && path[vlen] != PATHSEPC ) continue;

		merged = false;
		break;
	}

	return merged;
}

// ----------------------------------------------------------------------------
void pkgEdit::SetKeyVal(tstrings& keys, tstrings& vals, tstrings& valso, ctstring& key, LPCTSTR val, LPCTSTR valo)
{
	bool   fnd = false;
	size_t n   = keys.size();

	for( size_t i = 0; i < n; i++ )
	{
		if( keys[i] == key )
		{
			if( val )
			{
				vals [i] = val;
				valso[i] = valo;
			}
			else
			{
				for( size_t j = i+1; j < n; i++, j++ )
				{
					keys [i] = keys [j];
					vals [i] = vals [j];
					valso[i] = valso[j];
				}

				keys. resize(n-1);
				vals. resize(n-1);
				valso.resize(n-1);
			}

			fnd = true;
			break;
		}
	}

	if( !fnd && val )
	{
		keys. push_back(key);
		vals. push_back(val);
		valso.push_back(valo);
	}
}

// ----------------------------------------------------------------------------
void pkgEdit::SetRegTypeDesc(HWND hDlg, int type)
{
	static LPCTSTR text0[] =
	{
		_T("Custom setup that does not match any of the above types."),
		_T("Refer to the Registry Usage+ tab for the individual settings."),
		_T(""),
		_T(""),
	};
	static LPCTSTR text1[] =
	{
		_T("No registry changes are stored portably. All changes are made to the system registry."),
		_T(""),
		_T(""),
		_T(""),
	};
	static LPCTSTR text2[] =
	{
		_T("Registry changes related to typical app usage are stored portably."),
		_T("Registry changes are written to the file store at process end."),
		_T("Apps see a full registry hierarchy that combines portable entries with system entries, with portable entries taking precedence if in both."),
		_T("Each app keeps a copy of the portable registry that is isolated from other apps."),
	};
	static LPCTSTR text3[] =
	{
		_T("Registry changes related to typical app usage are stored portably."),
		_T("Registry changes are written to and read from the file store as they occur."),
		_T("Apps see a full registry hierarchy that combines portable entries with system entries, with portable entries taking precedence if in both."),
		_T("Each app shares the portable registry with other apps, and the JPE gui. Each app also keeps a copy of the portable registry in memory for fast access."),
	};
	static LPCTSTR text4[] =
	{
		_T("Registry changes related to typical app usage are stored portably."),
		_T("Registry changes are written to the file store at process end."),
		_T("Apps see a full registry hierarchy that contains only the entries from the portable registry, or any temporary keys necessary to present a full hierarchy to the apps."),
		_T("Each app keeps a copy of the portable registry that is isolated from other apps."),
	};
	static LPCTSTR text5[] =
	{
		_T("Registry changes related to typical app usage are stored portably."),
		_T("Registry changes are written to and read from the file store as they occur."),
		_T("Apps see a full registry hierarchy that contains only the entries from the portable registry, or any temporary keys necessary to present a full hierarchy to the apps."),
		_T("Each app shares the portable registry with other apps, and the JPE gui. Each app also keeps a copy of the portable registry in memory for fast access."),
	};
	static LPCTSTR text6[] =
	{
		_T("Registry changes related to typical app usage are stored portably."),
		_T("Registry changes are never written to the file store at any time."),
		_T("Apps see a full registry hierarchy that combines portable entries with system entries, with portable entries taking precedence if in both."),
		_T("Each app keeps a copy of the portable registry that is isolated from other apps."),
	};
	static LPCTSTR text7[] =
	{
		_T("Registry changes related to typical app usage are stored portably."),
		_T("Registry changes are never written to the file store at any time."),
		_T("Apps see a full registry hierarchy that contains only the entries from the portable registry, or any temporary keys necessary to present a full hierarchy to the apps."),
		_T("Each app keeps a copy of the portable registry that is isolated from other apps."),
	};

	static LPCTSTR* texts[] = { text0, text1, text2, text3, text4, text5, text6, text7 };

	if( type >= 0 && type < (int)SIZEOF(texts) )
	{
		tstring text, desc;
		int     lines = SIZEOF(text0);

		for( int l = 0; l < lines; l++ )
		{
			if( texts[type][l] && *texts[type][l] )
				text =  main::LoadText(texts[type][l]);
			else
				text = _T("");

			desc += text + _T("\n\n");
		}

		SetDlgItemText(hDlg, IDC_TEXT1, desc.c_str());
	}
}

// ----------------------------------------------------------------------------
void pkgEdit::SetSpecialsPortability(HWND hList, int item, bool newredird)
{
	tchar szsfn[3]  = _T(""), spath[1024] = _T("");

	ListView_GetItemText(hList, item, 2, szsfn, SIZEOF(szsfn));
	ListView_GetItemText(hList, item, 4, spath, SIZEOF(spath));

//	SetKeyVal(gPackage.wfsexck, gPackage.wfsexcv, gPackage.wfsexcvo, szsfn, newredird ? NULL : spath, newredird ? NULL : szsfn);
//
//	bool redirdnow  =  IsPathIncluded(spath, gPackage);
//
//	if(  redirdnow !=  newredird )
//		 SetKeyVal(gPackage.wfsinck, gPackage.wfsincv, gPackage.wfsincvo, szsfn, newredird ? spath : NULL, newredird ? szsfn : NULL);

	SetSpecialsPortability(gPackage, szsfn, spath, newredird);
}

// ----------------------------------------------------------------------------
void pkgEdit::SetSpecialsPortability(pkgcfg& package, ctstring& sfn, ctstring& spath, bool newredird)
{
	bool    uprof   = sfn   == _T("40");
	LPCTSTR sfnsz   = uprof ?  _T("99")            : sfn.c_str();
	LPCTSTR spathsz = uprof ?  _T("%UserProfile%") : spath.c_str();
	LPCTSTR spvalsz = uprof ?  _T("User")          : NULL;

	SetKeyVal(package.wfsexck, package.wfsexcv, package.wfsexcvo, sfnsz, newredird ? NULL : spathsz, newredird ? NULL : sfnsz);

	bool redirdnow  = IsPathIncluded(spath, package);

	if(  redirdnow != newredird )
	{
		// need to include since some dir before this one in the full path is excluded

		if( uprof ) // set to correct value for special specials
			SetKeyVal(package.wfsinck, package.wfsincv, package.wfsincvo, sfnsz, newredird ? spathsz : NULL, newredird ? spathsz : NULL);
		else
			SetKeyVal(package.wfsinck, package.wfsincv, package.wfsincvo, sfnsz, newredird ? spathsz : NULL, newredird ? sfnsz   : NULL);
	}

	if(  spvalsz )
		 SetKeyVal(package.wfspclk, package.wfspclv, package.wfspclvo, spathsz, newredird ? spvalsz : NULL, newredird ? spvalsz : NULL);
}

// ----------------------------------------------------------------------------
void pkgEdit::ToggleSortCol(HWND hList, uint col)
{
	if( col     >=   SIZEOF(gCompares) ) return;

	gSortUp[col] =  !gSortUp[col] || col != gSortCol;
	gSortCol     =   col;

	ListView_SortItems(hList, gCompares[col], (LPARAM)hList);

	if( !main::IsXPPlus() ) return;

#ifdef HDF_SORTUP
	HWND   hHead =   ListView_GetHeader(hList);
	uint   n     =   Header_GetItemCount(hHead);
	HDITEM hdi   = { HDI_FORMAT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	Header_GetItem(hHead, col, &hdi);
	hdi.fmt |=     gSortUp[col] ? HDF_SORTUP   : HDF_SORTDOWN;
	hdi.fmt &=   ~(gSortUp[col] ? HDF_SORTDOWN : HDF_SORTUP);
	Header_SetItem(hHead, col, &hdi);

	for( uint i = 0; i < n; i++ )
	{
		if( i != col )
		{
			Header_GetItem(hHead, i, &hdi);
			hdi.fmt &=   ~(HDF_SORTDOWN | HDF_SORTUP);
			Header_SetItem(hHead, i, &hdi);
		}
	}
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT CALLBACK pkgEdit::PropSheetPageProc(HWND hWnd, UINT uMsg, LPPROPSHEETPAGE pPSP)
{
	if( !gShowAdvPages && uMsg == PSPCB_CREATE )
	{
		static uint idds[] = { IDD_PKG_PREFS_PFS, IDD_PKG_PREFS_REG, IDD_PKG_PREFS_REG1, IDD_PKG_PREFS_RPT, IDD_PKG_PREFS_PRS, IDD_PKG_PREFS_LOG };
		const  int  npgs   =  (int)SIZEOF(idds);

		for( int p = 0; p < npgs; p++ )
		{
			if( pPSP->pszTemplate == MAKEINTRESOURCE(idds[p]) )
				return FALSE;
		}
	}

	return TRUE;
}

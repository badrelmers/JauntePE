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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace pkgEdit
{

int           CompareColText (LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort, int col);
int  CALLBACK CompareFolders (LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int  CALLBACK CompareMerged  (LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int  CALLBACK CompareNames   (LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int  CALLBACK ComparePortPath(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
int  CALLBACK CompareSystPath(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

BOOL CALLBACK GeneralsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK SpecialsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK RegrTypeDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK ChildrenDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK FileSystDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK RegistryDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK PortaRegDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

UINT CALLBACK PropSheetPageProc(HWND hWnd, UINT uMsg, LPPROPSHEETPAGE pPSP);

void          SetRegTypeDesc (HWND hDlg,  int  type);
void          ToggleSortCol  (HWND hList, uint col);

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
#ifdef TESTADVPAGES
uint            gShowAdvancedID =   0;
bool            gShowAdvPages   =   false;
#endif

}; // namespace pkgEdit

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef TESTADVPAGES
void pkgEdit::Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc, uint showAdvID, bool showAdvanced)
#else
void pkgEdit::Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc)
#endif
{
	ghModule        =  hModule;
	ghDlg           =  hDlg;
	gpBasicDlgProc  = (tdBasicDlgProc) BasicDlgProc;
	gpPropSheetProc = (tdPropSheetProc)PropSheetProc;
	gpWizardDlgProc = (tdWizardDlgProc)WizardDlgProc;
#ifdef TESTADVPAGES
	gShowAdvancedID =  showAdvID;
	gShowAdvPages   =  showAdvanced;
#endif
}

// ----------------------------------------------------------------------------
bool pkgEdit::Popup()
{
//#ifdef TESTADVPAGES
//	static uint     idds[] = { IDD_PKG_PREFS_GENERAL, IDD_PKG_PREFS_SFS, IDD_PKG_PREFS_PRC };
//	static DLGPROC  prcs[] = { GeneralsDlgProc,       SpecialsDlgProc,   ChildrenDlgProc };
//#else
	static uint     idds[] = { IDD_PKG_PREFS_GENERAL, IDD_PKG_PREFS_SFS, IDD_PKG_PREFS_REG_TYPE, IDD_PKG_PREFS_PRC, IDD_PKG_PREFS_PFS, IDD_PKG_PREFS_REG, IDD_PKG_PREFS_PRS };
	static DLGPROC  prcs[] = { GeneralsDlgProc,       SpecialsDlgProc,   RegrTypeDlgProc,        ChildrenDlgProc,   FileSystDlgProc,   RegistryDlgProc,   PortaRegDlgProc };
//#endif

	tstring         title  = main::LoadText(_T("Package Settings"));
	LPCTSTR         ttls   = title.c_str();
	const int       npgs   = (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		memset(&psp[p], 0,   sizeof(psp[0]));
		psp[p].dwSize      = sizeof(psp[0]);
		psp[p].dwFlags     = PSP_PREMATURE | PSP_USECALLBACK;
		psp[p].hInstance   = ghModule;
		psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);
		psp[p].pfnDlgProc  = prcs[p];
#ifdef TESTADVPAGES
		psp[p].pfnCallback = PropSheetPageProc;
#endif
	}

	memset(&psh, 0,   sizeof(psh));
	psh.dwSize      = sizeof(psh);
	psh.dwFlags     = PSH_PROPSHEETPAGE | PSH_NOAPPLYNOW | PSH_USECALLBACK;
	psh.hwndParent  = ghDlg;
	psh.hInstance   = ghModule;
	psh.pszCaption  = ttls;
	psh.nPages      = npgs;
	psh.ppsp        = psp;
	psh.pfnCallback = gpPropSheetProc;

	return PropertySheet(&psh) > 0;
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

			// set a "reasonable" length limit
			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 32, 0);

			tstring pkgpath = gRuntime.pkgpath.size() ? gRuntime.pkgpath : main::LoadText(_T("< not given >"));

			dlg::SetCtlTxt(hDlg, IDC_NAME, gRuntime.pkgname);
 			SetDlgItemPath(hDlg, IDC_PATH, pkgpath.c_str());

/*#ifdef TESTADVPAGES
//			gShowAdvPages = false;
			if( gShowAdvPages )
				EnableWindow(GetDlgItem(hDlg, IDC_ADVANCED), FALSE);
#else
			DestroyWindow(GetDlgItem(hDlg, IDC_ADVANCED));
#endif*/
		}
		break;

	case WM_COMMAND:
		{
/*			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_ADVANCED )
			{
#ifdef TESTADVPAGES
				if( !gShowAdvPages )
				{
					PostMessage(ghDlg, gShowAdvancedID, 0, (LPARAM)GetParent(hDlg));
					EnableWindow(GetDlgItem(hDlg, IDC_ADVANCED), FALSE);
//					gShowAdvPages = true;
				}
#endif
			}
			else*/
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
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				gRuntime.pkgname = main::GetWndText(GetDlgItem(hDlg, IDC_NAME));
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
//			else
//			if( pNMH->code == PSN_SETACTIVE )
//			{
//				LPPSHNOTIFY pPSN = (LPPSHNOTIFY)lParam;
//				hPSH             =  pPSN->hdr.hwndFrom;
//			}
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
//	static tchar yes[] = { 0x2022,  _T('\0') };
	static tchar yes[] = { 0x25CF,  _T('\0') };
#else
	static tchar yes[] = { _T('*'), _T('\0') };
#endif

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			LVITEM   lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT,           LVCFMT_CENTER, LVCFMT_CENTER, LVCFMT_LEFT,         LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Portably Stored"), _T("Merged"),  _T("Folder"),  _T("Portable Path"), _T("System Path") };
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
			bool    redird, merged;
			tstring ppath,  spath, text1, text2, text3;

			for( int s = 0; s < 256; s++ )
			{
				if( s == 40 ) continue; // skip the user profile folder

				ppath = GetJPESpecialFolder(s);
//				ppath = main::GetJPESpecialFolder(s);
				spath = shell::GetSpecialFolderPath(s);

				if( ppath.size() && spath.size() )
				{
					text1       =  shell::GetSpecialFolder(s, false);
					text1       =  main::LoadText(text1);
					lvi.lParam  =  s;
					lvi.pszText = (LPTSTR)text1.c_str();
					item        =  ListView_InsertItem(hList, &lvi);
					redird      =  IsPathIncluded(spath);
					merged      =  IsPathMerged  (spath);
					text2       =  merged ? yes : _T("");
					text3       =  string::totstr(s);

					ListView_SetCheckState(hList, item, redird ? TRUE : FALSE);
					ListView_SetItemText  (hList, item, 1, (LPTSTR)text2.c_str());
					ListView_SetItemText  (hList, item, 2, (LPTSTR)text3.c_str());
					ListView_SetItemText  (hList, item, 3, (LPTSTR)ppath.c_str());
					ListView_SetItemText  (hList, item, 4, (LPTSTR)spath.c_str());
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
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  cfgpath =   gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
				HWND     hList   =   GetDlgItem(hDlg, IDC_WFS_LIST);
				int      n       =   ListView_GetItemCount(hList);
				LVITEM   lvi     = { LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

				for( int i = 0; i < n; i++ )
				{
					tchar szmerge[2] = _T("");
					lvi.iItem        =  i;

					ListView_GetItem(hList, &lvi);
					ListView_GetItemText(hList, i, 1, szmerge, SIZEOF(szmerge));

					tstring path       = shell::GetSpecialFolderPath(lvi.lParam);
					bool    oldredird  = IsPathIncluded(path);
					bool    newredird  = ListView_GetCheckState(hList, i) == TRUE;
					bool    oldmerged  = IsPathMerged(path);
					bool    newmerged  = szmerge[0] != _T('\0');

					if( newredird != oldredird )
					{
						tstring key    = string::totstr((int)lvi.lParam);
						LPCTSTR valexc = newredird ? NULL        : key.c_str();
						LPCTSTR valinc = newredird ? key.c_str() : NULL;

						WritePrivateProfileString(_T("FilesystemExclude"), key.c_str(), valexc, cfgpath.c_str());
						WritePrivateProfileString(_T("FilesystemInclude"), key.c_str(), valinc, cfgpath.c_str());
					}

					if( newmerged != oldmerged )
					{
						tstring key    = string::totstr((int)lvi.lParam);
						LPCTSTR valign = newmerged ? NULL : key.c_str();

						WritePrivateProfileString(_T("FilesystemIgnore"), key.c_str(), valign, cfgpath.c_str());
					}
				}
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
			{
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
			}
			else
			if( pNMH->code == (UINT)NM_CLICK )
			{
				LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
				if(          pNMH->idFrom    != IDC_WFS_LIST ) break;
				if(          pNMLV->iSubItem != 1 )            break;

				tchar szmerge[2] = _T("");
				ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, szmerge, SIZEOF(szmerge));
				tstring merge    =  szmerge;

				if( merge.size() )
					merge = _T('\0');
				else
					merge = yes;

				ListView_SetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, (LPTSTR)merge.c_str());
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

			uint id      =   IDC_BASIC;

			int regtype  =   gRuntime.regtype + 1;

			if( regtype >= 0 && regtype < (int)SIZEOF(ids) )
				id       = ids[regtype];

			for( int i   = 0; i < (int)SIZEOF(ids); i++ )
			{
				CheckDlgButton(hDlg, ids[i], id == ids[i] ? BST_CHECKED : BST_UNCHECKED);

				if( id == ids[i] )
					SetRegTypeDesc(hDlg, i);
			}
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
			}

			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				if( IsDlgButtonChecked(hDlg, IDC_CUSTOM) == BST_CHECKED )
				{
					gRuntime.regtype = -1;
				}
				else
				{
					tstring reguse, regfill, regmem, regigndel, regmerge, regtokens, regdbase;
					tstring yes = _T("1"), no = _T("0"), three = _T("3"), five = _T("5");

					if( IsDlgButtonChecked(hDlg, IDC_NONE) == BST_CHECKED )
					{
						gRuntime.regtype = 0;
						reguse = no;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_BASIC) == BST_CHECKED )
					{
						gRuntime.regtype = 1;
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
						gRuntime.regtype = 2;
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
						gRuntime.regtype = 3;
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
						gRuntime.regtype = 4;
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
						gRuntime.regtype = 5;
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
						gRuntime.regtype = 6;
						reguse           = yes;
						regfill          = yes;
						regmem           = five;
						regigndel        = yes;
						regmerge         = no;
						regtokens        = yes;
						regdbase         = yes;
					}

					tstring cfgpath = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");

					if( reguse.size() )
						WritePrivateProfileString(_T("Registry"),    _T("Use"),          reguse.c_str(),    cfgpath.c_str());
					if( regfill.size() )
						WritePrivateProfileString(_T("Redirection"), _T("FillRegistry"), regfill.c_str(),   cfgpath.c_str());
					if( regmem.size() )
						WritePrivateProfileString(_T("Redirection"), _T("MemRegistry"),  regmem.c_str(),    cfgpath.c_str());
					if( regigndel.size() )
						WritePrivateProfileString(_T("Redirection"), _T("RegIgnDel"),    regigndel.c_str(), cfgpath.c_str());
					if( regmerge.size() )
						WritePrivateProfileString(_T("Redirection"), _T("RegMerge"),     regmerge.c_str(),  cfgpath.c_str());
					if( regtokens.size() )
						WritePrivateProfileString(_T("Redirection"), _T("RegTokens"),    regtokens.c_str(), cfgpath.c_str());
					if( regdbase.size() )
						WritePrivateProfileString(_T("Redirection"), _T("RegDBase"),     regdbase.c_str(),  cfgpath.c_str());
				}
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::ChildrenDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
/*#ifdef _UNICODE
//	static tchar yes[] = { 0x2022,  _T('\0') };
	static tchar yes[] = { 0x25CF,  _T('\0') };
#else
	static tchar yes[] = { _T('*'), _T('\0') };
#endif*/

	static tchar inactive = _T('<');

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			LVITEM   lvi    = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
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
			bool    includes = gRuntime.prcexcvo.size() == 1 && gRuntime.prcexcvo[0] == _T("*");

			CheckDlgButton(hDlg, IDC_USE,       gRuntime.prcredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			tstrings* pList = includes ? &gRuntime.prcincvo : &gRuntime.prcexcvo;

			for( size_t i = 0; i < pList->size(); i++ )
			{
				name        = string::split(pList->at(i), false, false, true,  true);
				type        = string::split(pList->at(i), false, false, false, true);
				used        = name.size() && name[0] != inactive;
				lvi.pszText = (LPTSTR)name.c_str();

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

/*			if( gSortCol < SIZEOF(gSortUp) )
			{
				gSortUp[gSortCol] = !gSortUp[gSortCol];
				ToggleSortCol(hList, gSortCol);
			}
			else
				ToggleSortCol(hList, 0);*/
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
				LVITEM lvi   = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Filename.exe");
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
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  name;
				tstrings itmk,    itmv;
				tchar    key[32], val[1024];

				tstring  cfgpath = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
				HWND     hList   = GetDlgItem(hDlg, IDC_LIST);
				size_t   nitems  = ListView_GetItemCount(hList);
				bool     exclude = IsDlgButtonChecked(hDlg, IDC_EXCLUDES) == BST_CHECKED;
				gRuntime.prcredi = IsDlgButtonChecked(hDlg, IDC_USE)      == BST_CHECKED;

				for( size_t i = 0; i < nitems; i++ )
				{
					ListView_GetItemText(hList, i, 0, val, SIZEOF(val));

					name = val;
					if( !ListView_GetCheckState(hList, i) )
						name = inactive + name;

					itmk.push_back(string::totstr((int)i+1));
					itmv.push_back(name);
				}

				WritePrivateProfileString(_T("Redirection"), _T("RedirMisc"), gRuntime.prcredi ? _T("1") : _T("0"), cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.prcexck.size(); i++ )
					WritePrivateProfileString(_T("ChildExclude"), _itot(i+1, key, 10), 0, cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.prcinck.size(); i++ )
					WritePrivateProfileString(_T("ChildInclude"), _itot(i+1, key, 10), 0, cfgpath.c_str());

				gRuntime.prcexck.clear();
				gRuntime.prcexcvo.clear();
				gRuntime.prcinck.clear();
				gRuntime.prcincvo.clear();

				if( exclude )
				{
					gRuntime.prcexck = itmk;
					gRuntime.prcexcvo = itmv;
				}
				else
				{
					WritePrivateProfileString(_T("ChildExclude"), _T("1"), _T("*"), cfgpath.c_str());

					gRuntime.prcinck = itmk;
					gRuntime.prcincvo = itmv;
				}

				for( size_t i = 0; i < gRuntime.prcexck.size(); i++ )
					WritePrivateProfileString(_T("ChildExclude"), gRuntime.prcexck[i].c_str(), gRuntime.prcexcvo[i].c_str(), cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.prcinck.size(); i++ )
					WritePrivateProfileString(_T("ChildInclude"), gRuntime.prcinck[i].c_str(), gRuntime.prcincvo[i].c_str(), cfgpath.c_str());
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
			{
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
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
/*			else
			if( pNMH->code == (UINT)NM_CLICK )
			{
				LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
				if(          pNMH->idFrom    != IDC_WFS_LIST ) break;
				if(          pNMLV->iSubItem != 1 )            break;

				tchar szmerge[2] = _T("");
				ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, szmerge, SIZEOF(szmerge));
				tstring merge    =  szmerge;

				if( merge.size() )
					merge = _T('\0');
				else
					merge = yes;

				ListView_SetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, (LPTSTR)merge.c_str());
			}*/
/*			else
			if( pNMH->code == LVN_COLUMNCLICK )
			{
				LPNMLISTVIEW  pNMLV = (LPNMLISTVIEW)pNMH;
				if(           pNMH->idFrom != IDC_WFS_LIST ) break;
				if(          !pNMLV )                        break;

				ToggleSortCol(pNMLV->hdr.hwndFrom, pNMLV->iSubItem);
			}*/
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::FileSystDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
/*#ifdef _UNICODE
//	static tchar yes[] = { 0x2022,  _T('\0') };
	static tchar yes[] = { 0x25CF,  _T('\0') };
#else
	static tchar yes[] = { _T('*'), _T('\0') };
#endif*/

	static tchar inactive = _T('<');

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			int      item;
			bool     used;
			tstring  name, subs, cpth;
			LVITEM   lvi      = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			int      fmtse[]  = {  LVCFMT_LEFT,                  LVCFMT_CENTER,     LVCFMT_LEFT,              LVCFMT_LEFT };
			LPCTSTR  ttlse[]  = { _T("PFS Relative Path Name"), _T("Stored Subs"), _T("Config Path String"), _T("") };
			int      fmtsi[]  = {  LVCFMT_LEFT,                  LVCFMT_LEFT,              LVCFMT_LEFT };
			LPCTSTR  ttlsi[]  = { _T("PFS Relative Path Name"), _T("Config Path String"), _T("") };
			HWND     hList    =    GetDlgItem(hDlg, IDC_LIST);
			bool     includes =    gRuntime.wfsexcvo.size() == 1 && gRuntime.wfsexcv[0] == _T("*");
			int      ncols    =    includes ? SIZEOF(ttlsi) : SIZEOF(ttlse);
			LPCTSTR* ttls     =    includes ? ttlsi         : ttlse;
			int*     fmts     =    includes ? fmtsi         : fmtse;

			for( int c = 0; c < ncols; c++ )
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

			CheckDlgButton(hDlg, IDC_USE,       gRuntime.wfsredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			SetDlgItemText(hDlg, IDC_PATH,      gRuntime.wfspath.c_str());

			tstrings* pList = includes ? &gRuntime.wfsincvo : &gRuntime.wfsexcvo;

			for( size_t i = 0; i < pList->size(); i++ )
			{
				cpth        =  pList->at(i);
				name        =  main::GetSpecialFolderPathDetokenize(cpth, false);
				subs        = _T("");
				used        =  cpth.size() && cpth[0] != inactive;
				lvi.pszText = (LPTSTR)name.c_str();

				if( !used )
					 lvi.pszText++;

				if( !includes )
				{
					for( size_t inc = 0; inc < gRuntime.wfsincvo.size(); inc++ )
					{
						if( gRuntime.wfsincvo[inc].size() >= cpth.size() )
						{
							if( _tcsnicmp(gRuntime.wfsincvo[inc].c_str(), cpth.c_str(), cpth.size()) == 0 )
							{
								if( gRuntime.wfsincvo[inc][cpth.size()] == _T('\\') )
								{
									subs = main::LoadText(_T("Yes"));
									break;
								}
							}
						}
					}
				}

				item = ListView_InsertItem(hList, &lvi);

				ListView_SetCheckState(hList, item, used ? TRUE : FALSE);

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

			if( ListView_GetItemCount(hList) )
			{
				for( int c = 0; c < ncols; c++ )
					ListView_SetColumnWidth(hList, c, c == 0 && ncols > 1 ? LVSCW_AUTOSIZE: LVSCW_AUTOSIZE_USEHEADER);
			}
			else
			{
				for( int c = 0; c < ncols; c++ )
					ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);
			}

/*			if( gSortCol < SIZEOF(gSortUp) )
			{
				gSortUp[gSortCol] = !gSortUp[gSortCol];
				ToggleSortCol(hList, gSortCol);
			}
			else
				ToggleSortCol(hList, 0);*/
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
				LVITEM lvi   = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Filesystem Path");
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
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  name;
				tstrings itmk,    itmv;
				tchar    key[32], val[1024];

				tstring  cfgpath = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
				HWND     hList   = GetDlgItem(hDlg, IDC_LIST);
				size_t   nitems  = ListView_GetItemCount(hList);
				bool     exclude = IsDlgButtonChecked(hDlg, IDC_EXCLUDES) == BST_CHECKED;
				gRuntime.wfsredi = IsDlgButtonChecked(hDlg, IDC_USE)      == BST_CHECKED;
				gRuntime.wfspath = dlg::GetCtlTxt(hDlg, IDC_PATH);

				for( size_t i = 0; i < nitems; i++ )
				{
					ListView_GetItemText(hList, i, 0, val, SIZEOF(val));

					name = val;
					if( !ListView_GetCheckState(hList, i) )
						name = inactive + name;

					itmk.push_back(string::totstr((int)i+1));
					itmv.push_back(name);
				}

				WritePrivateProfileString(_T("Filesystem"), _T("Use"),  gRuntime.wfsredi ? _T("1") : _T("0"), cfgpath.c_str());
				WritePrivateProfileString(_T("Filesystem"), _T("Data"), gRuntime.wfspath.c_str(),             cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.wfsexck.size(); i++ )
					WritePrivateProfileString(_T("FilesystemExclude"), _itot(i+1, key, 10), 0, cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.wfsinck.size(); i++ )
					WritePrivateProfileString(_T("FilesystemInclude"), _itot(i+1, key, 10), 0, cfgpath.c_str());

				gRuntime.wfsexck.clear();
				gRuntime.wfsexcv.clear();
				gRuntime.wfsexcvo.clear();
				gRuntime.wfsinck.clear();
				gRuntime.wfsincv.clear();
				gRuntime.wfsincvo.clear();

				if( exclude )
				{
					gRuntime.wfsexck = itmk;
					gRuntime.wfsexcv = gRuntime.wfsexcvo = itmv;
					main::GetSpecialFolderPaths(gRuntime.wfsexcv);
				}
				else
				{
					WritePrivateProfileString(_T("FilesystemExclude"), _T("1"), _T("*"), cfgpath.c_str());

					gRuntime.wfsinck = itmk;
					gRuntime.wfsincv = gRuntime.wfsincvo = itmv;
					main::GetSpecialFolderPaths(gRuntime.wfsincv);
				}

				for( size_t i = 0; i < gRuntime.wfsexck.size(); i++ )
					WritePrivateProfileString(_T("FilesystemExclude"), gRuntime.wfsexck[i].c_str(), gRuntime.wfsexcvo[i].c_str(), cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.wfsinck.size(); i++ )
					WritePrivateProfileString(_T("FilesystemInclude"), gRuntime.wfsinck[i].c_str(), gRuntime.wfsincvo[i].c_str(), cfgpath.c_str());
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
			{
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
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
/*			else
			if( pNMH->code == (UINT)NM_CLICK )
			{
				LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
				if(          pNMH->idFrom    != IDC_WFS_LIST ) break;
				if(          pNMLV->iSubItem != 1 )            break;

				tchar szmerge[2] = _T("");
				ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, szmerge, SIZEOF(szmerge));
				tstring merge    =  szmerge;

				if( merge.size() )
					merge = _T('\0');
				else
					merge = yes;

				ListView_SetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, (LPTSTR)merge.c_str());
			}*/
/*			else
			if( pNMH->code == LVN_COLUMNCLICK )
			{
				LPNMLISTVIEW  pNMLV = (LPNMLISTVIEW)pNMH;
				if(           pNMH->idFrom != IDC_WFS_LIST ) break;
				if(          !pNMLV )                        break;

				ToggleSortCol(pNMLV->hdr.hwndFrom, pNMLV->iSubItem);
			}*/
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::RegistryDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
/*#ifdef _UNICODE
//	static tchar yes[] = { 0x2022,  _T('\0') };
	static tchar yes[] = { 0x25CF,  _T('\0') };
#else
	static tchar yes[] = { _T('*'), _T('\0') };
#endif*/

	static tchar inactive = _T('<');

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			LVITEM   lvi    = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_LEFT };
			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT };
//			LPCTSTR  ttls[] = { _T("Name"),  _T("Type"),  _T("") };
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
			bool    includes = gRuntime.regexcvo.size() == 1 && gRuntime.regexcvo[0] == _T("*");

			CheckDlgButton(hDlg, IDC_USE,       gRuntime.regredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			SetDlgItemText(hDlg, IDC_PATH,      gRuntime.regpath.c_str());

			tstrings* pList = includes ? &gRuntime.regincvo : &gRuntime.regexcvo;

			for( size_t i = 0; i < pList->size(); i++ )
			{
//				name        = string::split(pList->at(i), false, false, true,  true);
				name        = pList->at(i);
//				type        = string::split(pList->at(i), false, false, false, true);
//				type        = main::LoadText(_T("Unknown"));
				used        = name.size() && name[0] != inactive;
				lvi.pszText = (LPTSTR)name.c_str();

				if( !used )
					 lvi.pszText++;

/*				if( _tcsicmp(type.c_str(), _T(".exe")) == 0 )
					type =   main::LoadText(_T("Application"));
				else
				if( _tcsicmp(type.c_str(), _T(".scr")) == 0 )
					type =   main::LoadText(_T("Screen saver"));
				else
					type =   main::LoadText(_T("Unknown"));*/

				item = ListView_InsertItem(hList, &lvi);

				ListView_SetCheckState(hList, item, used ? TRUE : FALSE);
//				ListView_SetItemText  (hList, item, 1, (LPTSTR)type.c_str());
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

/*			if( gSortCol < SIZEOF(gSortUp) )
			{
				gSortUp[gSortCol] = !gSortUp[gSortCol];
				ToggleSortCol(hList, gSortCol);
			}
			else
				ToggleSortCol(hList, 0);*/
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
				LVITEM lvi   = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Registry Key");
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
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  name;
				tstrings itmk,    itmv;
				tchar    key[32], val[1024];

				tstring  cfgpath = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
				HWND     hList   = GetDlgItem(hDlg, IDC_LIST);
				size_t   nitems  = ListView_GetItemCount(hList);
				bool     exclude = IsDlgButtonChecked(hDlg, IDC_EXCLUDES) == BST_CHECKED;
				gRuntime.regredi = IsDlgButtonChecked(hDlg, IDC_USE)      == BST_CHECKED;
				gRuntime.regpath = dlg::GetCtlTxt(hDlg, IDC_PATH);

				for( size_t i = 0; i < nitems; i++ )
				{
					ListView_GetItemText(hList, i, 0, val, SIZEOF(val));

					name = val;
					if( !ListView_GetCheckState(hList, i) )
						name = inactive + name;

					itmk.push_back(string::totstr((int)i+1));
					itmv.push_back(name);
				}

				WritePrivateProfileString(_T("Registry"), _T("Use"),  gRuntime.regredi ? _T("1") : _T("0"), cfgpath.c_str());
				WritePrivateProfileString(_T("Registry"), _T("Data"), gRuntime.regpath.c_str(),             cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.regexck.size(); i++ )
					WritePrivateProfileString(_T("RegistryExclude"), _itot(i+1, key, 10), 0, cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.reginck.size(); i++ )
					WritePrivateProfileString(_T("RegistryInclude"), _itot(i+1, key, 10), 0, cfgpath.c_str());

				gRuntime.regexck.clear();
				gRuntime.regexcv.clear();
				gRuntime.regexcvo.clear();
				gRuntime.reginck.clear();
				gRuntime.regincv.clear();
				gRuntime.regincvo.clear();

				if( exclude )
				{
					gRuntime.regexck = itmk;
					gRuntime.regexcv = gRuntime.regexcvo = itmv;
				}
				else
				{
					WritePrivateProfileString(_T("RegistryExclude"), _T("1"), _T("*"), cfgpath.c_str());

					gRuntime.reginck = itmk;
					gRuntime.regincv = gRuntime.regincvo = itmv;
				}

				for( size_t i = 0; i < gRuntime.regexck.size(); i++ )
					WritePrivateProfileString(_T("RegistryExclude"), gRuntime.regexck[i].c_str(), gRuntime.regexcvo[i].c_str(), cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.reginck.size(); i++ )
					WritePrivateProfileString(_T("RegistryInclude"), gRuntime.reginck[i].c_str(), gRuntime.regincvo[i].c_str(), cfgpath.c_str());
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
			{
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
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
/*			else
			if( pNMH->code == (UINT)NM_CLICK )
			{
				LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
				if(          pNMH->idFrom    != IDC_WFS_LIST ) break;
				if(          pNMLV->iSubItem != 1 )            break;

				tchar szmerge[2] = _T("");
				ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, szmerge, SIZEOF(szmerge));
				tstring merge    =  szmerge;

				if( merge.size() )
					merge = _T('\0');
				else
					merge = yes;

				ListView_SetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, (LPTSTR)merge.c_str());
			}*/
/*			else
			if( pNMH->code == LVN_COLUMNCLICK )
			{
				LPNMLISTVIEW  pNMLV = (LPNMLISTVIEW)pNMH;
				if(           pNMH->idFrom != IDC_WFS_LIST ) break;
				if(          !pNMLV )                        break;

				ToggleSortCol(pNMLV->hdr.hwndFrom, pNMLV->iSubItem);
			}*/
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::PortaRegDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
/*#ifdef _UNICODE
//	static tchar yes[] = { 0x2022,  _T('\0') };
	static tchar yes[] = { 0x25CF,  _T('\0') };
#else
	static tchar yes[] = { _T('*'), _T('\0') };
#endif*/

	static tchar inactive = _T('<');

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			LVITEM   lvi    = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT, LVCFMT_LEFT };
			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT };
//			LPCTSTR  ttls[] = { _T("Name"),  _T("Type"),  _T("") };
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
			bool    includes = gRuntime.prsexcvo.size() == 1 && gRuntime.prsexcvo[0] == _T("*");

			CheckDlgButton(hDlg, IDC_USE,       gRuntime.regredi ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_EXCLUDES, !includes         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_INCLUDES,  includes         ? BST_CHECKED : BST_UNCHECKED);

			tstrings* pList = includes ? &gRuntime.prsincvo : &gRuntime.prsexcvo;

			for( size_t i = 0; i < pList->size(); i++ )
			{
//				name        = string::split(pList->at(i), false, false, true,  true);
				name        = pList->at(i);
//				type        = string::split(pList->at(i), false, false, false, true);
//				type        = main::LoadText(_T("Unknown"));
				used        = name.size() && name[0] != inactive;
				lvi.pszText = (LPTSTR)name.c_str();

				if( !used )
					 lvi.pszText++;

/*				if( _tcsicmp(type.c_str(), _T(".exe")) == 0 )
					type =   main::LoadText(_T("Application"));
				else
				if( _tcsicmp(type.c_str(), _T(".scr")) == 0 )
					type =   main::LoadText(_T("Screen saver"));
				else
					type =   main::LoadText(_T("Unknown"));*/

				item = ListView_InsertItem(hList, &lvi);

				ListView_SetCheckState(hList, item, used ? TRUE : FALSE);
//				ListView_SetItemText  (hList, item, 1, (LPTSTR)type.c_str());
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

/*			if( gSortCol < SIZEOF(gSortUp) )
			{
				gSortUp[gSortCol] = !gSortUp[gSortCol];
				ToggleSortCol(hList, gSortCol);
			}
			else
				ToggleSortCol(hList, 0);*/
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
				LVITEM lvi   = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
				HWND   hList =    GetDlgItem(hDlg, IDC_LIST);
				lvi.pszText  =   _T("Registry Key");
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
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				tstring  name;
				tstrings itmk,    itmv;
				tchar    key[32], val[1024];

				tstring  cfgpath = gRuntime.wrkpath + _T("\\JPE\\JauntePE_jauntePE.ini");
				HWND     hList   = GetDlgItem(hDlg, IDC_LIST);
				size_t   nitems  = ListView_GetItemCount(hList);
				bool     exclude = IsDlgButtonChecked(hDlg, IDC_EXCLUDES) == BST_CHECKED;
//				gRuntime.prsredi = IsDlgButtonChecked(hDlg, IDC_USE)      == BST_CHECKED;

				for( size_t i = 0; i < nitems; i++ )
				{
					ListView_GetItemText(hList, i, 0, val, SIZEOF(val));

					name = val;
					if( !ListView_GetCheckState(hList, i) )
						name = inactive + name;

					itmk.push_back(string::totstr((int)i+1));
					itmv.push_back(name);
				}

//				WritePrivateProfileString(_T("PortableReg"), _T("Use"), gRuntime.prsredi ? _T("1") : _T("0"), cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.prsexck.size(); i++ )
					WritePrivateProfileString(_T("PortableRegExclude"), _itot(i+1, key, 10), 0, cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.prsinck.size(); i++ )
					WritePrivateProfileString(_T("PortableRegInclude"), _itot(i+1, key, 10), 0, cfgpath.c_str());

				gRuntime.prsexck.clear();
				gRuntime.prsexcvo.clear();
				gRuntime.prsinck.clear();
				gRuntime.prsincvo.clear();

				if( exclude )
				{
					gRuntime.prsexck = itmk;
					gRuntime.prsexcvo = itmv;
				}
				else
				{
					WritePrivateProfileString(_T("PortableRegExclude"), _T("1"), _T("*"), cfgpath.c_str());

					gRuntime.prsinck = itmk;
					gRuntime.prsincvo = itmv;
				}

				for( size_t i = 0; i < gRuntime.prsexck.size(); i++ )
					WritePrivateProfileString(_T("PortableRegExclude"), gRuntime.prsexck[i].c_str(), gRuntime.prsexcvo[i].c_str(), cfgpath.c_str());

				for( size_t i = 0; i < gRuntime.prsinck.size(); i++ )
					WritePrivateProfileString(_T("PortableRegInclude"), gRuntime.prsinck[i].c_str(), gRuntime.prsincvo[i].c_str(), cfgpath.c_str());
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
			{
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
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
/*			else
			if( pNMH->code == (UINT)NM_CLICK )
			{
				LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
				if(          pNMH->idFrom    != IDC_WFS_LIST ) break;
				if(          pNMLV->iSubItem != 1 )            break;

				tchar szmerge[2] = _T("");
				ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, szmerge, SIZEOF(szmerge));
				tstring merge    =  szmerge;

				if( merge.size() )
					merge = _T('\0');
				else
					merge = yes;

				ListView_SetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, (LPTSTR)merge.c_str());
			}*/
/*			else
			if( pNMH->code == LVN_COLUMNCLICK )
			{
				LPNMLISTVIEW  pNMLV = (LPNMLISTVIEW)pNMH;
				if(           pNMH->idFrom != IDC_WFS_LIST ) break;
				if(          !pNMLV )                        break;

				ToggleSortCol(pNMLV->hdr.hwndFrom, pNMLV->iSubItem);
			}*/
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
	tstringIt kIt   = gRuntime.wfspclk.begin();
	tstringIt vIt   = gRuntime.wfspclv.begin();

	for( ; kIt != gRuntime.wfspclk.end(); ++kIt, ++vIt )
	{
		if( _tcsicmp(kIt->c_str(), sfold.c_str()) == 0 )
			return *vIt;
	}

	return main::GetJPESpecialFolder(folder);
}

// ----------------------------------------------------------------------------
bool pkgEdit::IsPathIncluded(ctstring& path)
{
	if( !gRuntime.wfsredi ) return false;

	size_t plen     =   path.size(), vlen;
	bool   included = !(gRuntime.wfsexcv.size() == 1 && gRuntime.wfsexcv[0] == _T("*"));

	if( included )
	{
		for( size_t v = 0; v < gRuntime.wfsexcv.size(); v++ )
		{
			vlen = gRuntime.wfsexcv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.wfsexcv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != _T('\\') ) continue;

			included = false;
			break;
		}
	}

	if( !included )
	{
		for( size_t v = 0; v < gRuntime.wfsincv.size(); v++ )
		{
			vlen = gRuntime.wfsincv[v].size();

			if( plen < vlen ) continue;
			if( _tcsnicmp(gRuntime.wfsincv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
			if( plen > vlen && path[vlen] != _T('\\') ) continue;

			included = true;
			break;
		}
	}

	if( included )
	{
		included = false;

		for( size_t v = 0; v < gRuntime.wfspclk.size(); v++ )
		{
			vlen = gRuntime.wfspclk[v].size();

			if( plen >= vlen )
			{
				if( _tcsnicmp(gRuntime.wfspclk[v].c_str(), path.c_str(), vlen) == 0 )
				{
//					if( plen == vlen || (plen > vlen && path[vlen] == _T('\\')) )
					{
						included = true;
						break;
					}
				}
			}
		}

		if( !included )
		{
			int sf   = shell::GetSpecialFolder(path);
			included = sf != -1 && sf != 40;
		}
	}

	return included;
}

// ----------------------------------------------------------------------------
bool pkgEdit::IsPathMerged(ctstring& path)
{
	bool   merged = true;
	size_t plen   = path.size(), vlen;

	for( size_t v = 0; v < gRuntime.wfsignv.size(); v++ )
	{
		vlen = gRuntime.wfsignv[v].size();

		if( plen < vlen ) continue;
		if( _tcsnicmp(gRuntime.wfsignv[v].c_str(), path.c_str(), vlen) != 0 ) continue;
		if( plen > vlen && path[vlen] != _T('\\') ) continue;

		merged = false;
		break;
	}

	return merged;
}

// ----------------------------------------------------------------------------
void pkgEdit::SetRegTypeDesc(HWND hDlg, int type)
{
	static LPCTSTR text0[] =
	{
		_T("Custom setup that does not match any of the above types"),
		_T(""),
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

	tstring text,  desc;
	int     ntxt = SIZEOF(text0);

	for( int t = 0; t < ntxt; t++ )
	{
		if( texts[type][t] && *texts[type][t] )
			text =  main::LoadText(texts[type][t]);
		else
			text = _T("");

		desc += text + _T("\n\n");
	}

	SetDlgItemText(hDlg, IDC_TEXT1, desc.c_str());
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
/*
#ifdef TESTADVPAGES
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void pkgEdit::ShowAdvanced(HWND hPSDlg)
{
	if( gShowAdvPages == false )
	{
		gShowAdvPages =  true;
		DWORD size    =  sizeof(PROPSHEETPAGE);
		DWORD flags   =  PSP_PREMATURE;

		static uint    idds[] = { IDD_PKG_PREFS_PFS, IDD_PKG_PREFS_REG, IDD_PKG_PREFS_PRS };
		static DLGPROC prcs[] = { FileSystDlgProc,   RegistryDlgProc,   PortaRegDlgProc };

		const int      npgs   = (int)SIZEOF(idds);
		PROPSHEETPAGE  psp[npgs];
		HPROPSHEETPAGE hPage;

		for( int p = 0; p < npgs; p++ )
		{
			memset(&psp[p], 0,   sizeof(psp[0]));
			psp[p].dwSize      = sizeof(psp[0]);
			psp[p].dwFlags     = PSP_PREMATURE;
			psp[p].hInstance   = ghModule;
			psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);
			psp[p].pfnDlgProc  = prcs[p];

			if( hPage = CreatePropertySheetPage(&psp[p]) )
			{
				PropSheet_AddPage(hPSDlg, hPage);
			}
		}

		PostMessage(ghDlg, gShowAdvancedID, 0, (LPARAM)hPSDlg);
	}
}
#endif*/

#ifdef TESTADVPAGES
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT CALLBACK pkgEdit::PropSheetPageProc(HWND hWnd, UINT uMsg, LPPROPSHEETPAGE pPSP)
{
	if( !gShowAdvPages && uMsg == PSPCB_CREATE )
	{
		static uint idds[] = { IDD_PKG_PREFS_PFS, IDD_PKG_PREFS_REG, IDD_PKG_PREFS_PRS };
		const int   npgs   = (int)SIZEOF(idds);

		for( int p = 0; p < npgs; p++ )
		{
			if( pPSP->pszTemplate == MAKEINTRESOURCE(idds[p]) )
				return FALSE;
		}
	}

	return TRUE;
}

#endif

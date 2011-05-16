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
#include "resource.h"
#include "support.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
#include "main.h"

#include <shlobj.h>
#include <shlwapi.h>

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

BOOL CALLBACK GeneralDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK FilesysDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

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
uint            gSortCol        =   SIZEOF(gCompares) + 1;

}; // namespace pkgEdit

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void pkgEdit::Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc)
{
	ghModule        =  hModule;
	ghDlg           =  hDlg;
	gpBasicDlgProc  = (tdBasicDlgProc) BasicDlgProc;
	gpPropSheetProc = (tdPropSheetProc)PropSheetProc;
	gpWizardDlgProc = (tdWizardDlgProc)WizardDlgProc;
}

// ----------------------------------------------------------------------------
bool pkgEdit::Popup()
{
//	return DialogBoxParam(ghModule, MAKEINTRESOURCE(IDD_PACKAGE_PREFS), ghDlg, PackageDlgProc, (LPARAM)NULL) == IDOK;

	DWORD   size  = sizeof(PROPSHEETPAGE);
	DWORD   flags = PSP_PREMATURE;
	tstring title = main::LoadText(_T("Package Settings"));
	LPCTSTR ttls  = title.c_str();

	PROPSHEETPAGE psp[] =
	{
		size, flags, ghModule, MAKEINTRESOURCE(IDD_PKG_PREFS_GENERAL), NULL,
		NULL, GeneralDlgProc, (LPARAM)NULL, NULL, NULL, NULL, NULL,    NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_PKG_PREFS_PFS),     NULL,
		NULL, FilesysDlgProc, (LPARAM)NULL, NULL, NULL, NULL, NULL,    NULL,
	};

	PROPSHEETHEADER psh =
	{
		sizeof(PROPSHEETHEADER), PSH_PROPSHEETPAGE | PSH_NOAPPLYNOW | PSH_USECALLBACK,
		ghDlg, ghModule, NULL, ttls, SIZEOF(psp), 0, psp, gpPropSheetProc, NULL, NULL
	};

	return PropertySheet(&psh) > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::GeneralDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
/*#ifdef _UNICODE
//	static tchar yes[] = { 0x2022,  _T('\0') };
	static tchar yes[] = { 0x25CF,  _T('\0') };
#else
	static tchar yes[] = { _T('*'), _T('\0') };
#endif*/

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
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == PSN_APPLY )
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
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
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				gRuntime.pkgname = main::GetWndText(GetDlgItem(hDlg, IDC_NAME));
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::FilesysDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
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

			LVITEM   lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT,           LVCFMT_CENTER, LVCFMT_CENTER, LVCFMT_LEFT,         LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Portably Stored"), _T("Merged"),  _T("Folder"),  _T("Portable Path"), _T("System Path") };
			HWND     hList  =    GetDlgItem(hDlg, IDC_WFS_LIST);

			main::SetWndText(hList, main::GetWndText(hDlg).c_str());

			for( int c = 0; c < SIZEOF(ttls); c++ )
			{
				tstring  txt =   main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str() };

				ListView_InsertColumn(hList, c, &lvc);
			}

			uint lvExStyle = LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT;
			lvExStyle     |= main::IsXPPlus()  ? LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP : 0;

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
					text1       =  shell::GetSpecialFolder(s);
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

			for( int c = 0; c < SIZEOF(ttls); c++ )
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
				LVITEM   lvi     = { LVIF_PARAM, 0, 0 };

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
						tstring key    = string::totstr(lvi.lParam);
						LPCTSTR valexc = newredird ? NULL        : key.c_str();
						LPCTSTR valinc = newredird ? key.c_str() : NULL;

						WritePrivateProfileString(_T("FilesystemExclude"), key.c_str(), valexc, cfgpath.c_str());
						WritePrivateProfileString(_T("FilesystemInclude"), key.c_str(), valinc, cfgpath.c_str());
					}

					if( newmerged != oldmerged )
					{
						tstring key    = string::totstr(lvi.lParam);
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

			if( pNMH->code == PSN_APPLY )
			{
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
			}
			else
			if( pNMH->code == NM_CLICK )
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
int pkgEdit::CompareColText(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort, int col)
{
	tchar      text1[1024] =  _T("");
	tchar      text2[1024] =  _T("");
	LVFINDINFO lvfi        = { LVFI_PARAM };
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
void pkgEdit::ToggleSortCol(HWND hList, uint col)
{
	if( col > SIZEOF(gCompares) ) return;

	gSortUp[col] =  !gSortUp[col] || col != gSortCol;
	gSortCol     =   col;

	ListView_SortItems(hList, gCompares[col], hList);

	if( !main::IsXPPlus() ) return;

	HWND   hHead =   ListView_GetHeader(hList);
	uint   n     =   Header_GetItemCount(hHead);
	HDITEM hdi   = { HDI_FORMAT };

	Header_GetItem(hHead, col, &hdi);
	hdi.fmt |=    gSortUp[col] ? HDF_SORTUP   : HDF_SORTDOWN;
	hdi.fmt &=  ~(gSortUp[col] ? HDF_SORTDOWN : HDF_SORTUP);
	Header_SetItem(hHead, col, &hdi);

	for( uint i = 0; i < n; i++ )
	{
		if( i != col )
		{
			Header_GetItem(hHead, i, &hdi);
			hdi.fmt &= ~(HDF_SORTDOWN | HDF_SORTUP);
			Header_SetItem(hHead, i, &hdi);
		}
	}
}

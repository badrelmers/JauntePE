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

BOOL CALLBACK PackageDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef BOOL (CALLBACK *tdBasicDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE        ghModule       = NULL;
HWND           ghDlg          = NULL;
tdBasicDlgProc gpBasicDlgProc = NULL;

}; // namespace pkgEdit

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void pkgEdit::Init(HMODULE hModule, HWND hDlg, void* BasicDlgProc)
{
	ghModule       =  hModule;
	ghDlg          =  hDlg;
	gpBasicDlgProc = (tdBasicDlgProc)BasicDlgProc;
}

// ----------------------------------------------------------------------------
bool pkgEdit::Popup()
{
	return DialogBoxParam(ghModule, MAKEINTRESOURCE(IDD_PACKAGE_PREFS), ghDlg, PackageDlgProc, (LPARAM)NULL) == IDOK;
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
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgEdit::PackageDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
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

			// set a "reasonable" length limit
			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 32, 0);

			tstring pkgpath = gRuntime.pkgpath.size() ? gRuntime.pkgpath : main::LoadText(_T("< not given >"));

//			SetDlgItemText(hDlg, IDC_NAME, gRuntime.pkgname.c_str());
			dlg::SetCtlTxt(hDlg, IDC_NAME, gRuntime.pkgname);
 			SetDlgItemPath(hDlg, IDC_PATH, pkgpath.c_str());

			LVITEM   lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0 };
			int      fmts[] = {  LVCFMT_LEFT,           LVCFMT_CENTER, LVCFMT_CENTER, LVCFMT_LEFT,         LVCFMT_LEFT };
			LPCTSTR  ttls[] = { _T("Portably Stored"), _T("Merged"),  _T("Folder"),  _T("Portable Path"), _T("System Path") };
			HWND     hList  =    GetDlgItem(hDlg, IDC_WFS_LIST);

			for( int c = 0; c < SIZEOF(ttls); c++ )
			{
				tstring  txt =  main::LoadText(ttls[c]);
				LVCOLUMN lvc = { LVCF_FMT | LVCF_TEXT, fmts[c], 0, (LPTSTR)txt.c_str() };

				ListView_InsertColumn(hList, c, &lvc);
			}

			ListView_SetExtendedListViewStyle(hList, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);

			int     item;
			bool    redird, merged;
			tstring ppath, spath, text1, text2, text3;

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
//					SetDlgItemText    (hDlg, LOWORD(wParam), name.c_str());
					dlg::SetCtlTxt    (hDlg, LOWORD(wParam), name);
					SendDlgItemMessage(hDlg, LOWORD(wParam), EM_SETSEL, (WPARAM) beg-1, (LPARAM) end-1);
				}

				break;
			}

			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				gRuntime.pkgname =   main::GetWndText(GetDlgItem(hDlg, IDC_NAME));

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

				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;
			if(     pNMH->idFrom != IDC_WFS_LIST ) break;
			if(     pNMH->code   != NM_CLICK )     break;

			LPNMLISTVIEW pNMLV = (LPNMLISTVIEW)pNMH;
			if(          pNMLV->iSubItem != 1 )    break;

			tchar szmerge[2] = _T("");
			ListView_GetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, szmerge, SIZEOF(szmerge));
			tstring merge    =  szmerge;

			if( merge.size() )
				merge = _T('\0');
			else
				merge = yes;

			ListView_SetItemText(pNMH->hwndFrom, pNMLV->iItem, pNMLV->iSubItem, (LPTSTR)merge.c_str());
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

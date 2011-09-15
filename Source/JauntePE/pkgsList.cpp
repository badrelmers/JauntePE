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
#include "main.h"
#include "discovery.h"
#include "pkgsList.h"
#include "resource.h"
//#include "profile.h"
//#include "dialog.h"
#include "string.h"
//#include "path.h"
#include "help.h"

#include "commctrlx.h"

// ----------------------------------------------------------------------------
void PkgsList(HWND hPrjs, ctstring& dir, LPCTSTR prj, packages& pkgs);

static tstring qcurr = SANDBOX;
static tstring qnone = _T("<none>");

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void PkgsList(HWND hPkgs, int numCols, packages& pkgs)
{
	PkgsList(hPkgs, _T("Quickie"), qcurr.c_str(), pkgs);

	tstring         dir;
	WIN32_FIND_DATA wfd;
	LVITEM          lvi   = { LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	tstring         mask  = gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + _T("Quickies") + PATHSEP + _T("*");
	HANDLE          hFile = FindFirstFile(mask.c_str(), &wfd);
	bool            okay  = hFile != INVALID_HANDLE_VALUE;

	while( okay )
	{
		if( _tcscmp(wfd.cFileName, _T("."))                    != 0 &&
			_tcscmp(wfd.cFileName, _T(".."))                   != 0 &&
			(wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ) == FILE_ATTRIBUTE_DIRECTORY )
		{
			dir = tstring(_T("Quickies")) + PATHSEP + wfd.cFileName;
			PkgsList(hPkgs, dir, wfd.cFileName, pkgs);
		}

		okay = FindNextFile(hFile, &wfd) == TRUE;
	}

	FindClose(hFile);

	if( ListView_GetItemCount(hPkgs) )
	{
		ListView_SetColumnWidth(hPkgs, 0, LVSCW_AUTOSIZE);
		ListView_SetColumnWidth(hPkgs, 1, LVSCW_AUTOSIZE);
		ListView_SetColumnWidth(hPkgs, 2, LVSCW_AUTOSIZE_USEHEADER);
		ListView_SetColumnWidth(hPkgs, 3, LVSCW_AUTOSIZE_USEHEADER);
	}
	else
	{
		for( int p = 0; p < numCols-1; p++ )
			ListView_SetColumnWidth(hPkgs, p, LVSCW_AUTOSIZE_USEHEADER);
	}

	ListView_SetColumnWidth(hPkgs, numCols-1, LVSCW_AUTOSIZE_USEHEADER);
}

// ----------------------------------------------------------------------------
void PkgsList(HWND hPrjs, ctstring& dir, LPCTSTR prj, packages& pkgs)
{
	int             itm;
	tstring         fnm;
	WIN32_FIND_DATA wfd;
	array<DWORD>    jruns;
	discovery::job  aruns;
	tstring         arunss,   jrunss;
	LVITEM          lvi   = { LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	tstring         qdir  =   tstring(_T("Toolbox")) + PATHSEP + dir;
	tstring         mask  =   gRuntime.dir + PATHSEP + qdir    + PATHSEP + _T("*.exe");
	HANDLE          hFile =   FindFirstFile(mask.c_str(), &wfd);
	bool            okay  =   hFile != INVALID_HANDLE_VALUE;
	bool            first =   true;

	while( okay )
	{
		lvi.iItem   = ListView_GetItemCount(hPrjs);
		fnm         = string::split(wfd.cFileName, false, false, true, false);
		lvi.pszText = first ? (LPTSTR)prj : (LPTSTR)_T("");
		itm         = ListView_InsertItem(hPrjs, &lvi);
		ListView_SetItemText(hPrjs, itm, 1, (LPTSTR)fnm.c_str());

		jruns.clear(); aruns.clear();

		discovery::JobResults(qdir.c_str(), fnm.c_str(), aruns, false);
		arunss = string::totstr((int)aruns.size());

		for( discovery::crunIt pIt = aruns.begin(); pIt != aruns.end(); ++pIt )
		{
			if( std::find(jruns.begin(), jruns.end(), pIt->job) == jruns.end() )
				jruns.push_back(pIt->job);
		}

		jrunss = jruns.size() == 1 && jruns.front() == 0 ? _T("<unknown>") : string::totstr((int)jruns.size());

		ListView_SetItemText(hPrjs, itm, 2, (LPTSTR)jrunss.c_str());
		ListView_SetItemText(hPrjs, itm, 3, (LPTSTR)arunss.c_str());

		okay  = FindNextFile(hFile, &wfd) == TRUE;
		first = false;
	}

	FindClose(hFile);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool fileLessThan(ctstring& s1, ctstring& s2)
{
	tstring p1  = string::split(s1, false, false, true, false);
	tstring p2  = string::split(s2, false, false, true, false);
	int     l1  = p1.size();
	int     l2  = p2.size();
	int     len = l1 < l2 ? l1 : l2;
	int     cmp = _tcsnicmp(p1.c_str(), p2.c_str(), len);
	return (cmp < 0) || (cmp == 0 && l1 < l2);
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool UpdateList(HWND hDlg)
{
	HMODULE  hMod    =   GetModuleHandle(NULL);
	HWND     hList   =   GetDlgItem(hDlg, IDC_LIST);
	UINT     icons[] = { IDI_BLANK, IDI_BLANK1, IDI_CLOSED, IDI_OPENED, IDI_OPENED1, IDI_OPENED2, IDI_OPENED3 };
	tstring  home    =   gRuntime.dir + QWIKSPTH;
	tstring  qdir, qexe, jdir;
	tstrings qwks, exes;
	array<DWORD>   runs;
	packages list;
	package  qwk;
	job      prcs;
	HICON    hIco;

	qwks.push_back(qcurr);
	main::FindFiles(home.c_str(), _T("*.*"), qwks);

	bool      q1   = true;
	tstringIt qbIt = qwks.begin();
	tstringIt qeIt = qwks.end();
	tstringIt qlIt = qeIt;
	qlIt--;
	std::sort(qbIt, qeIt, fileLessThan);

	for( tstringIt qIt = qbIt; qIt != qeIt; ++qIt )
	{
		exes.clear();
		qdir = *qIt == qcurr ? gRuntime.dir+QUICKPTH : *qIt;
		main::FindFiles(qdir.c_str(), _T("*.exe"), exes);

		qdir = string::split(*qIt+_T(".ext"), false, false, true, false);

		if( exes.size() == 0 && *qIt == qcurr )
			exes.push_back(qnone);

		bool      ql   = qIt == qlIt;
		bool      e1   = true;
		bool      em   = exes.size() > 1;
		tstringIt ebIt = exes.begin();
		tstringIt eeIt = exes.end();
		std::sort(ebIt, eeIt, fileLessThan);

		for( tstringIt eIt = ebIt; eIt != eeIt; ++eIt )
		{
			qexe = string::split(*eIt, false, false, true, false);

			prcs.clear();
			runs.clear();

			jdir = qdir == qcurr ? QUICKDNM : tstring(QWIKSDNM)+PATHSEP+qdir;
			discovery::JobResults(jdir.c_str(), qexe.c_str(), prcs, false);

			for( crunIt pIt = prcs.begin(); pIt != prcs.end(); ++pIt )
			{
				if( std::find(runs.begin(), runs.end(), pIt->job) == runs.end() )
					runs.push_back(pIt->job);
			}

			ExtractIconEx(eIt->c_str(), 0, NULL, &hIco, 1);

			qwk.name = e1 ? qdir : _T("");
			qwk.appl = qexe;
//			qwk.hIco = hIco;
			qwk.hIco = hIco ? hIco : LoadIcon(hMod, MAKEINTRESOURCE(IDI_BLANK1));
			qwk.runs = runs.size() == 1 && runs.front() == 0 ? _T("<unknown>") : string::totstr((ulong)runs.size());
			qwk.prcs = string::totstr((ulong)prcs.size());
			qwk.nico = e1 ? (em ? (ql ? 5 : 3) : (ql ? 6 : 4)) : (ql ? 1 : 0);
			qwk.aico = list.size() + SIZEOF(icons);
			qwk.hash = string::tcshash(*qIt) +  string::tcshash(*eIt);

			list.push_back(qwk);
			e1 = false;
		}

		q1 = false;
	}

	SendMessage(hList, WM_SETREDRAW, FALSE, 0);

	bool empty =  list.size() == 0;
	int  top   =  ListView_GetTopIndex(hList);
	int  sel   =  ListView_GetNextItem(hList, -1, LVNI_ALL | LVNI_SELECTED);
	if(  sel   == -1 ) sel = 0;

	LVITEM lvi      = { LVIF_PARAM, sel, 0, 0, 0, NULL, 0, 0, 0 };
	bool   gotIt    =   ListView_GetItem(hList, &lvi) == TRUE;
	UINT   selParam =   lvi.lParam;
	if(    selParam ==  0 && !empty )
		   selParam =   list.front().hash;

	ListView_DeleteAllItems(hList);
	while( ListView_DeleteColumn(hList, 0) ) ;

	HIMAGELIST hIL = ListView_GetImageList(hList, LVSIL_SMALL);

	if( hIL )
	{
		ListView_SetImageList(hList, NULL, LVSIL_SMALL);
		ImageList_Destroy(hIL);
	}

	if( empty )
	{
		UINT     mask =   LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
		LVCOLUMN lvc0 = { mask, LVCFMT_LEFT,   0, _T(""), 0, 0 };
		LVCOLUMN lvc1 = { mask, LVCFMT_CENTER, 0, _T(""), 0, 1 };
		LVITEM   lvi  = { LVIF_TEXT, 0, 0, 0,  0, _T("") };

		ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);
		ListView_InsertColumn  (hList, 0, &lvc0);
		ListView_InsertColumn  (hList, 1, &lvc1);
		ListView_DeleteColumn  (hList, 0);
		ListView_InsertItem    (hList,    &lvi);
		ListView_SetItemText   (hList, 0, 0, _T("<no Packages to list>"));
		ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE_USEHEADER);

		EnableWindow(GetDlgItem(hDlg,  IDC_SELPACKAGE), FALSE);
//		EnableWindow(hList, FALSE);
	}
	else
	{
		HIMAGELIST hIL  =   ImageList_Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
		LVCOLUMN   lvc0 = { LVCF_TEXT | LVCF_FMT,   LVCFMT_LEFT,   0, _T("Name"),        0, 0 };
		LVCOLUMN   lvc1 = { LVCF_TEXT | LVCF_FMT,   LVCFMT_LEFT,   0, _T("Application"), 0, 1 };
		LVCOLUMN   lvc2 = { LVCF_TEXT | LVCF_FMT,   LVCFMT_CENTER, 0, _T("Job Runs"),    0, 2 };
		LVCOLUMN   lvc3 = { LVCF_TEXT | LVCF_FMT,   LVCFMT_CENTER, 0, _T("App Runs"),    0, 3 };
		LVITEM     lvi  = { LVIF_TEXT | LVIF_IMAGE, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

		ListView_InsertColumn(hList, 0, &lvc0);
		ListView_InsertColumn(hList, 1, &lvc1);
		ListView_InsertColumn(hList, 2, &lvc2);
		ListView_InsertColumn(hList, 3, &lvc3);
//		ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
		ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE | LVS_EX_SUBITEMIMAGES);
		ListView_SetImageList(hList, hIL, LVSIL_SMALL);

		for( int i = 0; i < SIZEOF(icons); i++ )
		{
//			hIco = LoadIcon(hMod, MAKEINTRESOURCE(icons[i]));
			switch( icons[i] )
			{
			case IDI_BLANK:
			case IDI_BLANK1:
				{
					hIco = LoadIcon(hMod, MAKEINTRESOURCE(icons[i]));
				}
				break;

			case IDI_CLOSED:
				{
					SHFILEINFO sfi;
					SHGetFileInfo(_T("."), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON);
					hIco = sfi.hIcon;
				}
				break;

			case IDI_OPENED:
			case IDI_OPENED1:
			case IDI_OPENED2:
			case IDI_OPENED3:
				{
					SHFILEINFO sfi;
					SHGetFileInfo(_T("."), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_OPENICON | SHGFI_SMALLICON);
					hIco = sfi.hIcon;
				}
				break;
			}

			ImageList_ReplaceIcon(hIL, -1, hIco);
			DestroyIcon(hIco);
		}

		for( packageIt qIt = list.begin(); qIt != list.end(); ++qIt )
		{
			ImageList_ReplaceIcon(hIL, -1, qIt->hIco);
			DestroyIcon(qIt->hIco);

			lvi.mask     = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
			lvi.iSubItem = 0;
			lvi.iImage   = qIt->nico;
			lvi.pszText  = (LPTSTR)qIt->name.c_str();
			lvi.lParam   = qIt->hash;
			ListView_InsertItem (hList, &lvi);

			lvi.mask     = LVIF_TEXT | LVIF_IMAGE;
//			lvi.mask     = LVIF_TEXT | (qIt->appl == qnone ? 0 : LVIF_IMAGE);
			lvi.iSubItem = 1;
			lvi.iImage   = qIt->aico;
			lvi.pszText  = (LPTSTR)qIt->appl.c_str();
			ListView_SetItem(hList, &lvi);

			lvi.mask     = LVIF_TEXT;
			lvi.iSubItem = 2;
			lvi.iImage   = 0;
			lvi.pszText  = (LPTSTR)qIt->runs.c_str();
			ListView_SetItem(hList, &lvi);

			lvi.mask     = LVIF_TEXT;
			lvi.iSubItem = 3;
			lvi.iImage   = 0;
			lvi.pszText  = (LPTSTR)qIt->prcs.c_str();
			ListView_SetItem(hList, &lvi);

			lvi.iItem++;
		}

		ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE);
		ListView_SetColumnWidth(hList, 1, LVSCW_AUTOSIZE);
		ListView_SetColumnWidth(hList, 2, LVSCW_AUTOSIZE_USEHEADER);
		ListView_SetColumnWidth(hList, 3, LVSCW_AUTOSIZE_USEHEADER);

		RECT r;
		ListView_GetItemRect(hList, 0, &r, LVIR_BOUNDS);
		r.top = (r.bottom - r.top)*top;
		ListView_Scroll(hList, r.left, r.top);

		LVFINDINFO lvfi = { LVFI_PARAM, NULL, selParam };
		sel = ListView_FindItem(hList, -1, &lvfi);

		if( sel >= 0 )
		{
			ListView_SetSelectionMark(hList, sel);
			ListView_SetItemState(hList, sel, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
		}
	}

	SendMessage(hList, WM_SETREDRAW, TRUE, 0);
	InvalidateRect(hList, NULL, FALSE);

	return empty;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD WINAPI DirChngProc(LPVOID pParam)
{
	CoInitialize(0);

	HWND    hDlg    =  (HWND)pParam;
	HANDLE  hChgs[] = { INVALID_HANDLE_VALUE,         INVALID_HANDLE_VALUE };
	DWORD   filts[] = { FILE_NOTIFY_CHANGE_FILE_NAME, FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_ATTRIBUTES };
	tstring homes[] = { gRuntime.dir + QUICKPTH,      gRuntime.dir + QWIKSPTH };
	int     nChgs   =   SIZEOF(hChgs), c;
	bool    okay    =   true;

	for( c = 0; c < nChgs; c++ )
	{
		if( (hChgs[c] = FindFirstChangeNotification(homes[c].c_str(), FALSE, filts[c])) == INVALID_HANDLE_VALUE )
		{
			okay = false;
			break;
		}
	}

	if( okay )
	{
		while( true )
		{
			DWORD event  = WaitForMultipleObjects(nChgs, hChgs, FALSE, INFINITE);
			if(   event >= WAIT_OBJECT_0 && (event < WAIT_OBJECT_0+nChgs) )
			 {
				UpdateList(hDlg);
				FindNextChangeNotification(hChgs[event-WAIT_OBJECT_0]);
			 }
			 else
				 break;
		}
	}

	for( c = 0; c < nChgs; c++ )
	{
		if( hChgs[c] && hChgs[c] != INVALID_HANDLE_VALUE )
			FindCloseChangeNotification(hChgs[c]);
	}

	CoUninitialize();
	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int GetSelected(HWND hDlg, tstring& selName, tstring& selApp)
{
	HWND hList =   GetDlgItem(hDlg, IDC_LIST);
	bool okay  =   ListView_GetSelectedCount(hList) > 0;
	if( !okay )    return -1;
	int  i =       ListView_GetNextItem(hList, -1, LVNI_ALL | LVNI_SELECTED);
	if(  i == -1 ) return -1;

	tchar name[MAX_PATH] = _T("");
	tchar appl[MAX_PATH] = _T("");
	ListView_GetItemText(hList, i, 1, appl, SIZEOF(appl));

	int     n = i;
	while( !name[0] && n >= 0 )
		ListView_GetItemText(hList, n--, 0, name, SIZEOF(name));

	if( !name[0] || !appl[0] ) return -1;

	bool newq = qcurr == name;
	bool newa = qnone == appl;
	selName   = newq  ?  _T("") : name;
	selApp    = newa  ?  _T("") : appl;

	if( selApp.size() )
	{
		tstring inip = newq  ?  gRuntime.dir + QUICKDIR +                  selApp + _T("_jauntePE.ini")
							 :  gRuntime.dir + QWIKSDIR + name + PATHSEP + selApp + _T("_jauntePE.ini");
		tstring inid = string::split(inip, true, true, false, false);

		profile::SetIni(inip);
		profile::ValGet(_T("Launch"), _T("Path"), selApp);

		selApp = main::Detokenize  (selApp, appl);
		selApp = path::RelPathToAbs(inid,   selApp);
	}

	return i;
}

//#define _FANCYDRAW

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK QwksDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool   okayd = false;
	static bool   empty = false;
	static HANDLE hThrd = NULL;

	BOOL   ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			okayd = false;
			ret   = ChldDlgProc(hDlg, uMsg, wParam, lParam);

//			ListView_SetBkColor(GetDlgItem(hDlg, IDC_LIST), CLR_NONE);

			DWORD   tid;
			empty = UpdateList(hDlg);
			hThrd = CreateThread(NULL, 0, DirChngProc, (LPVOID)hDlg, CREATE_SUSPENDED, &tid);

			if( hThrd )
			{
				SetThreadPriority(hThrd, THREAD_PRIORITY_LOWEST);
				ResumeThread(hThrd);
				CloseHandle(hThrd);
			}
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
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_SELPACKAGE:
						{
							if( GetSelected(hDlg, gProps.lastQwk, gProps.lastApp) != -1 )
							{
								EnableWindow(GetDlgItem(hDlg, IDC_SELPACKAGE), FALSE);
								EnableWindow(GetDlgItem(hDlg, IDC_DELETE),     FALSE);
								PostMessage (GetParent(hDlg), WM_APP+1, 0, 0);
							}
						}
						break;

					case IDC_DELETE:
						{
							main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL, false, 0);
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
			}
		}
		break;

	case WM_NOTIFY:
		{
			UINT   ctlID = wParam;
		    NMHDR* pNMH  = (NMHDR*)lParam;

			if( ctlID   != IDC_LIST ) break;

			if( pNMH->code == LVN_ITEMCHANGING || pNMH->code == LVN_HOTTRACK )
			{
				ret = empty;
				SetWindowLong(hDlg, DWL_MSGRESULT, ret);
				break;
			}

			if( pNMH->code == LVN_ITEMCHANGED )
			{
				NMLISTVIEW* pNMLV = (NMLISTVIEW*)pNMH;

				if( ((pNMLV->uChanged  & LVIF_STATE)    != LVIF_STATE) ||
					((pNMLV->uNewState & LVIS_SELECTED) != LVIS_SELECTED) )
					break;

				int  i;
				tstring  qwk, app;
				if( (i = GetSelected(hDlg, qwk, app)) != -1 )
				{
					BOOL seld =  gProps.lastQwk != qwk || gProps.lastApp != app;
//					BOOL deld =  seld && i != 0;
					BOOL deld =  seld;
					EnableWindow(GetDlgItem(hDlg, IDC_SELPACKAGE), seld);
					EnableWindow(GetDlgItem(hDlg, IDC_DELETE),     deld);
				}
				break;
			}

			if( pNMH->code == LVN_ITEMACTIVATE )
			{
				main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL, false, 0);
				break;
			}

#ifdef _FANCYDRAW
			if( pNMH->code == NM_CUSTOMDRAW )
			{
				NMLVCUSTOMDRAW* pNMCD = (NMLVCUSTOMDRAW*)pNMH;

				switch( pNMCD->nmcd.dwDrawStage )
				{
				case CDDS_PREPAINT:
					{
						ret = CDRF_NOTIFYITEMDRAW;
						SetWindowLong(hDlg, DWL_MSGRESULT, ret);
					}
					break;

				case CDDS_ITEMPREPAINT:
					{
						tchar      text[1024];
						RECT       rb, ri, rl, r;
						HWND       hList =  pNMH->hwndFrom;
						HDC        hDC   =  pNMCD->nmcd.hdc;
						int        item  =  pNMCD->nmcd.dwItemSpec;
						bool       hih   = (pNMCD->nmcd.uItemState & (CDIS_FOCUS | CDIS_SELECTED)) == (CDIS_FOCUS | CDIS_SELECTED);
//						bool       hih   = (pNMCD->nmcd.uItemState & CDIS_SELECTED) == CDIS_SELECTED;
//						bool       hih   = (pNMCD->nmcd.uItemState & CDIS_FOCUS) == CDIS_FOCUS;
//						bool       hih1  = (pNMCD->nmcd.uItemState & CDIS_FOCUS)    == CDIS_FOCUS;
//						bool       hih2  = (pNMCD->nmcd.uItemState & CDIS_SELECTED) == CDIS_SELECTED;
//						bool       hih3  = (pNMCD->nmcd.uItemState & CDIS_HOT)      == CDIS_HOT;
//						bool       hih   =  hih1 || hih2 || hih3;
//						COLORREF   fgclr =  hih ? GetSysColor(COLOR_HIGHLIGHT)     : ListView_GetTextColor(hList);
//						COLORREF   bgclr =  hih ? GetSysColor(COLOR_HIGHLIGHTTEXT) : ListView_GetBkColor  (hList);
						COLORREF   fgclr =  hih ? GetSysColor(COLOR_HIGHLIGHT)     : pNMCD->clrText;
						COLORREF   bgclr =  hih ? GetSysColor(COLOR_HIGHLIGHTTEXT) : pNMCD->clrTextBk;
//						HBRUSH     hbr   =  CreateSolidBrush(hih ? fgclr : bgclr);
						HBRUSH     hbr   =  CreateSolidBrush(bgclr);

//						ListView_GetItemRect(hList, item, &rb, LVIR_BOUNDS);
						rb = pNMCD->nmcd.rc;

//						if( hih )
						FillRect(hDC, &rb, hbr);
						DeleteObject(hbr);
//						if( !hih ) break;

//						SetTextColor(hDC, bgclr);
//						SetBkColor  (hDC, fgclr);
						SetTextColor(hDC, fgclr);
						SetBkColor  (hDC, bgclr);

						LVITEM     lvi = { LVIF_IMAGE, item, 0 };
						HIMAGELIST hIL =   ListView_GetImageList(hList, LVSIL_SMALL);
						lvi.iSubItem   =   pNMCD->iSubItem;

						if( pNMCD->iSubItem == 0 )
						{
						ListView_GetItem    (hList, &lvi);
						ListView_GetItemRect(hList, item, &ri, LVIR_ICON);
						ImageList_DrawEx    (hIL,   lvi.iImage, hDC, ri.left, ri.top, ri.right-ri.left, ri.bottom-ri.top, CLR_NONE, CLR_NONE, ILD_TRANSPARENT);
						ListView_GetItemRect(hList, item, &rl, LVIR_LABEL);
						ListView_GetItemText(hList, item, 0,   text, SIZEOF(text));
						DrawText(hDC, text, -1, &rl, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
						}

						if( pNMCD->iSubItem < 2 )
						{
						lvi.iSubItem = 1;
						ListView_GetItem       (hList, &lvi);
						ListView_GetSubItemRect(hList, item, lvi.iSubItem, LVIR_ICON, &r);
						ImageList_DrawEx(hIL, lvi.iImage, hDC, r.left, r.top, r.right-r.left, r.bottom-r.top, CLR_NONE, CLR_NONE, ILD_TRANSPARENT);
						}

						if( pNMCD->iSubItem > 0 )
//						while( lvi.iSubItem < 4 )
						{
							bool col1 = lvi.iSubItem == 1;
							ListView_GetSubItemRect(hList, item, lvi.iSubItem, LVIR_LABEL, &r);
							ListView_GetItemText   (hList, item, lvi.iSubItem, text, SIZEOF(text));
							if(  col1 )
								 r.left += rl.left - rb.left + 4;
							UINT fmt = (col1 ? DT_LEFT : DT_CENTER) | DT_SINGLELINE | DT_VCENTER;
							DrawText(hDC, text, -1, &r, fmt);
//							lvi.iSubItem++;
						}

						if( hih )
						DrawFocusRect(hDC, &rb);

						ret = CDRF_SKIPDEFAULT;
						SetWindowLong(hDlg, DWL_MSGRESULT, ret);
					}
					break;
				}
				break;
			}
#endif // _FANCYDRAW
		}
		break;
	}

	return ret;
}*/

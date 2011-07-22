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
#include "qwksDlg.h"
#include "discDlg.h"
#include "resource.h"
#include "profile.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
#include "help.h"
#include "path.h"
#include "main.h"

#include <commctrl.h>

#ifndef LVN_HOTTRACK
#define LVN_HOTTRACK (LVN_FIRST-21)
#endif

struct quickie
{
	tstring name;
	tstring appl;
	tstring runs;
	tstring prcs;
	HICON   hIco;
	int     nico;
	int     aico;
	UINT    hash;
};

typedef array<quickie>                  quickies;
typedef array<quickie>::iterator        quickieIt;
typedef array<quickie>::const_iterator cquickieIt;

static HWND    qDlg  =  NULL;
static HANDLE  gStop =  NULL;
static tstring qcur  = _T(" <new> ");
static tstring qnone = _T(" <none> ");
static tstring unkwn = _T("<unknown>");

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool fileLessThan(ctstring& s1, ctstring& s2)
{
	tstring p1  = string::split(s1, false, false, true, false);
	tstring p2  = string::split(s2, false, false, true, false);
/*	int     l1  = p1.size();
	int     l2  = p2.size();
	int     len = l1 < l2 ? l1 : l2;
	int     cmp = _tcsnicmp(p1.c_str(), p2.c_str(), len);
	return (cmp < 0) || (cmp == 0 && l1 < l2);*/
	return  string::ciLessThan(p1, p2);
}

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
	quickies list;
	quickie  qwk;
	job      prcs;
	HICON    hIco;

	qwks.push_back(qcur);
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
		qdir = *qIt == qcur ? gRuntime.dir+QUICKPTH : *qIt;
		main::FindFiles(qdir.c_str(), _T("*.exe"), exes);

		qdir = string::split(*qIt+_T(".ext"), false, false, true, false);

		if( exes.size() == 0 && *qIt == qcur )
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

			jdir = qdir == qcur ? QUICKDNM : tstring(QWIKSDNM)+CHILDDIR+qdir;
			main::JobResults(jdir.c_str(), qexe.c_str(), prcs, false);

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
			qwk.runs = runs.size() == 1 && runs.front() == 0 ? unkwn : string::totstr((ulong)runs.size());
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
	int  sel   =  ListView_GetNextItem(hList, (WPARAM)-1, LVNI_ALL | LVNI_SELECTED);
	if(  sel   == -1 ) sel = 0;

	LVITEM lvi      = { LVIF_PARAM, sel, 0, 0, 0, NULL, 0, 0, 0, 0, 0, 0, 0 };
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
		LVCOLUMN lvc0 = { mask, LVCFMT_LEFT,   0, _T(""), 0, 0, 0, 0 };
		LVCOLUMN lvc1 = { mask, LVCFMT_CENTER, 0, _T(""), 0, 1, 0, 0 };
		LVITEM   lvi  = { LVIF_TEXT, 0, 0, 0,  0, _T(""), 0, 0, 0, 0, 0, 0, 0 };

		ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);
		ListView_InsertColumn  (hList, 0, &lvc0);
		ListView_InsertColumn  (hList, 1, &lvc1);
		ListView_DeleteColumn  (hList, 0);
		ListView_InsertItem    (hList,    &lvi);
		ListView_SetItemText   (hList, 0, 0, _T("<no Quickie projects to list>"));
		ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE_USEHEADER);

		EnableWindow(GetDlgItem(hDlg,  IDC_SELQUICKIE), FALSE);
//		EnableWindow(hList, FALSE);
	}
	else
	{
		HIMAGELIST hIL  =   ImageList_Create(16, 16, ILC_COLOR32 | ILC_MASK, 0, 1);
		LVCOLUMN   lvc0 = { LVCF_TEXT | LVCF_FMT,   LVCFMT_LEFT,   0, _T("Name"),        0, 0, 0, 0 };
		LVCOLUMN   lvc1 = { LVCF_TEXT | LVCF_FMT,   LVCFMT_LEFT,   0, _T("Application"), 0, 1, 0, 0 };
		LVCOLUMN   lvc2 = { LVCF_TEXT | LVCF_FMT,   LVCFMT_CENTER, 0, _T("Job Runs"),    0, 2, 0, 0 };
		LVCOLUMN   lvc3 = { LVCF_TEXT | LVCF_FMT,   LVCFMT_CENTER, 0, _T("App Runs"),    0, 3, 0, 0 };
		LVITEM     lvi  = { LVIF_TEXT | LVIF_IMAGE, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

		ListView_InsertColumn(hList, 0, &lvc0);
		ListView_InsertColumn(hList, 1, &lvc1);
		ListView_InsertColumn(hList, 2, &lvc2);
		ListView_InsertColumn(hList, 3, &lvc3);
//		ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_ONECLICKACTIVATE);
		ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE | LVS_EX_SUBITEMIMAGES);
		ListView_SetImageList(hList, hIL, LVSIL_SMALL);

		for( size_t i = 0; i < SIZEOF(icons); i++ )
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

		for( quickieIt qIt = list.begin(); qIt != list.end(); ++qIt )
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

		LVFINDINFO lvfi = { LVFI_PARAM, NULL, selParam, 0, 0, 0 };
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
	HWND    hDlg    =  (HWND)pParam;
	HANDLE  hWait[] = { gStop,  INVALID_HANDLE_VALUE,          INVALID_HANDLE_VALUE,         INVALID_HANDLE_VALUE };
	DWORD   filts[] = {  0,     FILE_NOTIFY_CHANGE_LAST_WRITE, FILE_NOTIFY_CHANGE_FILE_NAME, FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_ATTRIBUTES };
	tstring homes[] = { _T(""), gRuntime.dir,                  gRuntime.dir + QUICKPTH,      gRuntime.dir + QWIKSPTH };
	size_t  nWait   =   SIZEOF(hWait), c;
	bool    okay    =   true;

	WIN32_FILE_ATTRIBUTE_DATA wfadProfile;
	ZeroMemory(&wfadProfile, sizeof(wfadProfile));
	GetFileAttributesEx(gRuntime.profile.c_str(), GetFileExInfoStandard, &wfadProfile);

	for( c = 1; c < nWait; c++ )
	{
		if( (hWait[c] = FindFirstChangeNotification(homes[c].c_str(), FALSE, filts[c])) == INVALID_HANDLE_VALUE )
		{
			okay = false;
			break;
		}
	}

	if( okay )
	{
		while( true )
		{
			DWORD event  = WaitForMultipleObjects(nWait, hWait, FALSE, INFINITE);
			if(   event >= (DWORD)WAIT_OBJECT_0 && event < (DWORD)(WAIT_OBJECT_0+nWait) )
			{
				int type =  event - WAIT_OBJECT_0;

				if( type == 0 ) break; // stop thread event was signaled

				if( type == 1 )        // runtime directory last write change(s)
				{
					WIN32_FILE_ATTRIBUTE_DATA wfad;
					if( GetFileAttributesEx(gRuntime.profile.c_str(), GetFileExInfoStandard, &wfad) )
					{
						if( wfad.ftLastWriteTime.dwLowDateTime  != wfadProfile.ftLastWriteTime.dwLowDateTime ||
							wfad.ftLastWriteTime.dwHighDateTime != wfadProfile.ftLastWriteTime.dwHighDateTime )
						{
							wfadProfile = wfad;
							LoadProps(gProps, false, true);
						}
					}
				}
				else
					UpdateList(hDlg);

				FindNextChangeNotification(hWait[type]);
			 }
			 else
				 break;
		}
	}

	for( c = 1; c < nWait; c++ )
	{
		if( hWait[c] && hWait[c] != INVALID_HANDLE_VALUE )
			FindCloseChangeNotification(hWait[c]);
	}

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int GetSelected(HWND hDlg, tstring& selName, tstring& selApp, tstring& selIni)
{
	HWND hList =   GetDlgItem(hDlg, IDC_LIST);
	bool okay  =   ListView_GetSelectedCount(hList) > 0;
	if( !okay )    return -1;
	int  i =       ListView_GetNextItem(hList, (WPARAM)-1, LVNI_ALL | LVNI_SELECTED);
	if(  i == -1 ) return -1;

	tchar name[MAX_PATH] = _T("");
	tchar appl[MAX_PATH] = _T("");
	ListView_GetItemText(hList, i, 1, appl, SIZEOF(appl));

	int     n = i;
	while( !name[0] && n >= 0 )
		ListView_GetItemText(hList, n--, 0, name, SIZEOF(name));

	if( !name[0] || !appl[0] ) return -1;

	bool newq = qcur  == name;
	bool newa = qnone == appl;
	selName   = newq  ?  _T("") : name;
	selApp    = newa  ?  _T("") : appl;

	if( selApp.size() )
	{
		tstring inip = newq  ?  gRuntime.dir + QUICKDIR +                   selApp + _T("_jauntePE.ini")
							 :  gRuntime.dir + QWIKSDIR + name + CHILDDIR + selApp + _T("_jauntePE.ini");
		tstring inid = string::split(inip, true, true, false, false);

		profile::SetIni(inip);
		profile::ValGet(_T("Launch"), _T("Path"), selApp);

		selApp = main::Detokenize  (selApp, appl);
		selApp = path::RelPathToAbs(inid,   selApp);
		selIni = inip;
	}

	return i;
}

//#define _FANCYDRAW

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct jdtlDlgParms
{
	tstring qwkdir;
	tstring appname;
	job     runs;
};

BOOL CALLBACK JDtlDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
BOOL CALLBACK QwksDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool   okayd = false;
	static bool   empty = false;
	static HANDLE gThrd = NULL;

	BOOL   ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			qDlg  = hDlg;
			okayd = false;
			ret   = ChldDlgProc(hDlg, uMsg, wParam, lParam);

//			ListView_SetBkColor(GetDlgItem(hDlg, IDC_LIST), CLR_NONE);

			DWORD   tid;
			empty = UpdateList  (hDlg);
			gStop = CreateEvent (NULL, TRUE, FALSE, JPESHORT JPEAPPNM _T("Stop"));
			gThrd = CreateThread(NULL, 0, DirChngProc, (LPVOID)hDlg, CREATE_SUSPENDED, &tid);

			if( gThrd )
			{
				SetThreadPriority(gThrd, THREAD_PRIORITY_LOWEST);
				ResumeThread(gThrd);
//				CloseHandle(gThrd);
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
					case IDC_SELQUICKIE:
						{
							tstring lastIni;

							if( GetSelected(hDlg, gProps.lastQwk, gProps.lastApp, lastIni) != -1 )
							{
								EnableWindow(GetDlgItem(hDlg,  IDC_SELQUICKIE), FALSE);
								EnableWindow(GetDlgItem(hDlg,  IDC_DELETE),     FALSE);
								PostMessage (GetParent (hDlg), WM_QUICKSEL, 0, 0);
							}
						}
						break;

					case IDC_DELETE:
						{
//							main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL);
							help::GetHelp(hDlg, ctlID, IDS_ERRNOIMPL);
						}
						break;

					case IDOK:
					case IDCANCEL:
						{
							if( okayd == false )
							{
								if( gStop )
								{
									SetThreadPriority(gThrd, THREAD_PRIORITY_HIGHEST);
									SetEvent   (gStop);
									CloseHandle(gThrd);
									CloseHandle(gStop);
									gStop = NULL;
								}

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
				tstring  qwk, app, ini;
				if( (i = GetSelected(hDlg, qwk, app, ini)) != -1 )
				{
					BOOL seld =  gProps.lastQwk != qwk || gProps.lastApp != app;
//					BOOL deld =  seld && i != 0;
					BOOL deld =  seld;
					EnableWindow(GetDlgItem(hDlg, IDC_SELQUICKIE), seld);
					EnableWindow(GetDlgItem(hDlg, IDC_DELETE),     deld);
				}
				break;
			}

			if( pNMH->code == LVN_ITEMACTIVATE )
			{
//				main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL);
//				help::GetHelp(hDlg, ctlID, IDS_ERRNOIMPL);
				int  i;
				tstring  qwk, app, ini;
				if( (i = GetSelected(hDlg, qwk, app, ini)) != -1 )
				{
					jdtlDlgParms  parms;
					parms.qwkdir  = qwk.size() ? tstring(QWIKSDNM)+CHILDDIR+qwk : QUICKDNM;
					parms.appname = string::split(app, false, false, true, false);

					if( main::JobResults(parms.qwkdir, parms.appname.c_str(), parms.runs, true) )
					{
						DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_JOBDETAIL), hDlg, JDtlDlgProc, (LPARAM)&parms);
					}
					else
						help::GetHelp(hDlg, ctlID, IDS_NOJOBDATA);
				}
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
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void QwksDlgUpdateList()
{
	UpdateList(qDlg);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
enum jdType
{
	jdFirstType = 0,
	jdAppRuns,
	jdAllWarns,
	jdAllRedirs,
	jdAllCreates,
	jdAllOpens,
	jdAllModifies,
	jdAllDeletes,
	jdAllPaths,
	jdAllFuncs,
	jdAllModules,
	jdAllSeqCalls,
	jdRegWarns,
	jdRegRedirs,
	jdRegCreates,
	jdRegOpens,
	jdRegModifies,
	jdRegDeletes,
	jdRegPaths,
	jdRegFuncs,
	jdRegModules,
	jdRegSeqCalls,
	jdWFSWarns,
	jdWFSRedirs,
	jdWFSCreates,
	jdWFSOpens,
	jdWFSModifies,
	jdWFSDeletes,
	jdWFSPaths,
	jdWFSFuncs,
	jdWFSModules,
	jdWFSSeqCalls,
	jdPrcWarns,
	jdPrcRedirs,
	jdPrcCreates,
	jdPrcOpens,
	jdPrcModifies,
	jdPrcDeletes,
	jdPrcPaths,
	jdPrcFuncs,
	jdPrcModules,
	jdPrcSeqCalls,
	jdSpecialFolds,
	jdLastType
};

typedef void (*tdJobDtlProc)(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);

void JobDtlAppRuns     (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllWarns    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllRedirs   (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllCreates  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllOpens    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllModifies (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllDeletes  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllPaths    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllFuncs    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllModules  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlAllSeqCalls (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegWarns    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegRedirs   (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegCreates  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegOpens    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegModifies (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegDeletes  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegPaths    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegFuncs    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegModules  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlRegSeqCalls (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSWarns    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSRedirs   (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSCreates  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSOpens    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSModifies (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSDeletes  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSPaths    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSFuncs    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSModules  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlWFSSeqCalls (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcWarns    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcRedirs   (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcCreates  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcOpens    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcModifies (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcDeletes  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcPaths    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcFuncs    (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcModules  (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlPrcSeqCalls (HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);
void JobDtlSpecialFolds(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms);

tstring JobDtlGetDirPath(ctstring& path, ctstrings* keys, ctstrings* vals, bool token);

void    JobDtlSetCols    (HWND hList, LPCTSTR* cols, int ncol, bool sort, bool* ctrs=NULL);
void    JobDtlSetList    (HWND hDlg,  HWND hList, LPCTSTR filter, const job& runs, ctstrings& sects, bool valPtrs, bool tokens=true);
void    JobDtlSetSeqCalls(HWND hDlg,  HWND hList, LPCTSTR filter, jdtlDlgParms* parms, LPCTSTR type);

static int typs[] =
{
	jdAppRuns,
	jdAllWarns, jdAllRedirs, jdAllCreates, jdAllOpens, jdAllModifies, jdAllDeletes, jdAllPaths, jdAllFuncs, jdAllModules, jdAllSeqCalls,
	jdRegWarns, jdRegRedirs, jdRegCreates, jdRegOpens, jdRegModifies, jdRegDeletes, jdRegPaths, jdRegFuncs, jdRegModules, jdRegSeqCalls,
	jdWFSWarns, jdWFSRedirs, jdWFSCreates, jdWFSOpens, jdWFSModifies, jdWFSDeletes, jdWFSPaths, jdWFSFuncs, jdWFSModules, jdWFSSeqCalls,
	jdPrcWarns, jdPrcRedirs, jdPrcCreates, jdPrcOpens, jdPrcModifies, jdPrcDeletes, jdPrcPaths, jdPrcFuncs, jdPrcModules, jdPrcSeqCalls,
	jdSpecialFolds
};

static LPCTSTR dtls[] =
{
	_T("All applications runs"),
	_T("All warnings"),           _T("All redirected changes"),           _T("All creates"),           _T("All opens"),           _T("All modifies"),           _T("All deletes"),           _T("All paths"),           _T("All API functions"),           _T("All calling modules"),           _T("All calls in sequence"),
	_T("Registry warnings"),      _T("Registry redirected changes"),      _T("Registry creates"),      _T("Registry opens"),      _T("Registry modifies"),      _T("Registry deletes"),      _T("Registry paths"),      _T("Registry API functions"),      _T("Registry calling modules"),      _T("Registry calls in sequence"),
	_T("File system warnings"),   _T("File system redirected changes"),   _T("File system creates"),   _T("File system opens"),   _T("File system modifies"),   _T("File system deletes"),   _T("File system paths"),   _T("File system API functions"),   _T("File system calling modules"),   _T("File system calls in sequence"),
	_T("Child process warnings"), _T("Child process redirected changes"), _T("Child process creates"), _T("Child process opens"), _T("Child process modifies"), _T("Child process deletes"), _T("Child process paths"), _T("Child process API functions"), _T("Child process calling modules"), _T("Child process calls in sequence"),
	_T("Special Folders"),
};

static tdJobDtlProc procs[] =
{
	JobDtlAppRuns,
	JobDtlAllWarns, JobDtlAllRedirs, JobDtlAllCreates, JobDtlAllOpens, JobDtlAllModifies, JobDtlAllDeletes, JobDtlAllPaths, JobDtlAllFuncs, JobDtlAllModules, JobDtlAllSeqCalls,
	JobDtlRegWarns, JobDtlRegRedirs, JobDtlRegCreates, JobDtlRegOpens, JobDtlRegModifies, JobDtlRegDeletes, JobDtlRegPaths, JobDtlRegFuncs, JobDtlRegModules, JobDtlRegSeqCalls,
	JobDtlWFSWarns, JobDtlWFSRedirs, JobDtlWFSCreates, JobDtlWFSOpens, JobDtlWFSModifies, JobDtlWFSDeletes, JobDtlWFSPaths, JobDtlWFSFuncs, JobDtlWFSModules, JobDtlWFSSeqCalls,
	JobDtlPrcWarns, JobDtlPrcRedirs, JobDtlPrcCreates, JobDtlPrcOpens, JobDtlPrcModifies, JobDtlPrcDeletes, JobDtlPrcPaths, JobDtlPrcFuncs, JobDtlPrcModules, JobDtlPrcSeqCalls,
	JobDtlSpecialFolds
};

// ----------------------------------------------------------------------------
BOOL CALLBACK JDtlDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static jdtlDlgParms* parms;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms       = (jdtlDlgParms*)lParam;
			tstring ttl = gRuntime.apptitl + main::GetWindowText(hDlg);

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, ttl.c_str());

			if( !parms ) break;

			array<DWORD> jobs;

			for( crunIt  pIt = parms->runs.begin(); pIt != parms->runs.end(); ++pIt )
			{
				if( std::find(jobs.begin(), jobs.end(), pIt->job) == jobs.end() )
					jobs.push_back(pIt->job);
			}

			tstring prj  = parms->qwkdir == QUICKDNM ? _T("<new>") : string::split(parms->qwkdir, false, false, true, false);
			tstring app  = parms->appname;
			tstring runs = string::totstr((ulong)jobs.size());
			tstring prcs = string::totstr((ulong)parms->runs.size());

			SetDlgItemText(hDlg, IDC_PRJNAME, prj.c_str());
			SetDlgItemText(hDlg, IDC_APPNAME, app.c_str());
			SetDlgItemText(hDlg, IDC_JOBRUNS, runs.c_str());
			SetDlgItemText(hDlg, IDC_APPRUNS, prcs.c_str());

			for( size_t d = 0; d < SIZEOF(dtls); d++ )
			{
				int i = SendDlgItemMessage(hDlg, IDC_LIST, CB_ADDSTRING,   0, (LPARAM)dtls[d]);
				int e = SendDlgItemMessage(hDlg, IDC_LIST, CB_SETITEMDATA, i, (LPARAM)typs[d]);
			}

			SendDlgItemMessage(hDlg, IDC_LIST, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)dtls[0]);
			PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDC_LIST, CBN_SELCHANGE), (LPARAM)GetDlgItem(hDlg, IDC_LIST));

			ListView_SetExtendedListViewStyle(GetDlgItem(hDlg, IDC_DETAIL), LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);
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

			case CBN_SELCHANGE: // change in list type
			case EN_CHANGE:     // change in filter
				{
					if( !parms ) break;
					HWND hList = GetDlgItem (hDlg,  IDC_LIST);
					HWND hDetl = GetDlgItem (hDlg,  IDC_DETAIL);
					int  i     = SendMessage(hList, CB_GETCURSEL,   0, 0);
					if(  i    == CB_ERR )    break;
					int  d     = SendMessage(hList, CB_GETITEMDATA, i, 0);
					if(  d    == CB_ERR )    break;

					if( d > jdFirstType && d < jdLastType )
					{
						tchar filter[128];
						GetDlgItemText(hDlg, IDC_FILTER, filter, SIZEOF(filter));

						SendMessage(hDetl, WM_SETREDRAW, FALSE, 0);

						ListView_DeleteAllItems(hDetl);
							while( ListView_DeleteColumn(hDetl, 0) );

						procs[d-jdAppRuns](hDlg, hDetl, filter, parms);

						SendMessage(hDetl, WM_SETREDRAW, TRUE,  0);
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
void JobDtlAppRuns(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	int      col;
	ulong    dif;
	tstring  txt;
	LVITEM   lvi    = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//	LPCTSTR  cols[] = { _T("Run #"), _T("Job ID"), _T("App"), _T("Status"), _T("Startup"), _T("Run Length"), _T("Idle Point"), _T("Init Funcs"), _T("Total Funcs") };
//  bool     ctrs[] = {     true,        false,        false,     false,        false,         false,            false,            true,             true };
//	bool     hdrs[] = {     true,        false,        false,     false,        false,         false,            false,            true,             true };
	LPCTSTR  cols[] = { _T("Run #"), _T("App"), _T("Status"), _T("Startup"), _T("Run Length"), _T("Idle Point"), _T("Init Funcs"), _T("Total Funcs") };
	bool     ctrs[] = {     true,        false,     false,        false,         false,            false,            true,             true };
	bool     hdrs[] = {     true,        false,     false,        false,         false,            false,            true,             true };
	DWORD    job    =    0;
	int      run    =    0;

	JobDtlSetCols(hList, cols, SIZEOF(cols), false, ctrs);

	for( size_t p = 0; p < parms->runs.size(); p++ )
	{
		if( job != parms->runs[p].job )
		{
			job  = parms->runs[p].job;
			run++;
		}

		lvi.iItem    = p;
		lvi.iSubItem = col = 0;
		txt          = string::totstr(run);
		lvi.pszText  = (LPTSTR)txt.c_str();
		int i        = ListView_InsertItem(hList, &lvi);

//		txt = parms->runs[p].job != 0 ? string::totstr(parms->runs[p].job) : unkwn;
//		ListView_SetItemText(hList, i, ++col, (LPTSTR)txt.c_str());

		profile::SetIni(parms->runs[p].dscini);
		profile::ValGet(_T("RegModules"), _T("*"), txt);
		if( !txt.size() ) profile::ValGet(_T("WFSModules"), _T("*"), txt);
		if( !txt.size() ) profile::ValGet(_T("PrcModules"), _T("*"), txt);

		txt = txt.size() ? string::split(txt, false, false, true, false) : unkwn;
		ListView_SetItemText(hList, i, ++col, (LPTSTR)txt.c_str());

		switch( parms->runs[p].stat )
		{
		case 2:  txt = _T("didn't finish"); break;
		case 3:  txt = _T("good run");      break;
		default: txt = unkwn;               break;
		}

		ListView_SetItemText(hList, i, ++col, (LPTSTR)txt.c_str());

		dif = parms->runs[p].start - parms->runs[p].init;
		txt = dif != 0 ? string::mstotstr(dif) : unkwn;
		ListView_SetItemText(hList, i, ++col, (LPTSTR)txt.c_str());

		dif = parms->runs[p].stop  - parms->runs[p].init;
		txt = dif != 0 ? string::mstotstr(dif) : unkwn;
		ListView_SetItemText(hList, i, ++col, (LPTSTR)txt.c_str());

		dif = parms->runs[p].idle;
		txt = dif != 0 ? string::mstotstr(dif) : unkwn;
		ListView_SetItemText(hList, i, ++col, (LPTSTR)txt.c_str());

		dif = parms->runs[p].idlehks.size();
		txt = dif != 0 ? string::totstr(dif) : unkwn;
		ListView_SetItemText(hList, i, ++col, (LPTSTR)txt.c_str());

		dif = parms->runs[p].usedhks.size();
		txt = dif != 0 ? string::totstr(dif) : unkwn;
		ListView_SetItemText(hList, i, ++col, (LPTSTR)txt.c_str());
	}

	ListView_SetExtendedListViewStyleEx(hList, LVS_EX_CHECKBOXES, LVS_EX_CHECKBOXES);

	if( ListView_GetItemCount(hList) )
	{
		for( size_t c = 1; c < SIZEOF(cols); c++ )
			ListView_SetColumnWidth(hList, c, hdrs[c] ? LVSCW_AUTOSIZE_USEHEADER : LVSCW_AUTOSIZE);
	}

	EnableWindow(GetDlgItem(hDlg, IDC_FILTER), FALSE);
}

// ----------------------------------------------------------------------------
void JobDtlAllWarns(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegWarns"));
	sects.push_back(_T("WFSWarns"));
	sects.push_back(_T("PrcWarns"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, true);
}

// ----------------------------------------------------------------------------
void JobDtlAllRedirs(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegRedirs"));
	sects.push_back(_T("WFSRedirs"));
	sects.push_back(_T("PrcRedirs"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlAllCreates(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegCreate"));
	sects.push_back(_T("WFSCreate"));
	sects.push_back(_T("PrcCreate"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlAllOpens(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegOpen"));
	sects.push_back(_T("WFSOpen"));
	sects.push_back(_T("PrcOpen"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlAllModifies(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegModify"));
	sects.push_back(_T("WFSModify"));
	sects.push_back(_T("PrcModify"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlAllDeletes(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegDelete"));
	sects.push_back(_T("WFSDelete"));
	sects.push_back(_T("PrcDelete"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlAllPaths(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegPaths"));
	sects.push_back(_T("WFSPaths"));
	sects.push_back(_T("PrcPaths"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlAllFuncs(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegFuncs"));
	sects.push_back(_T("WFSFuncs"));
	sects.push_back(_T("PrcFuncs"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlAllModules(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegModules"));
	sects.push_back(_T("WFSModules"));
	sects.push_back(_T("PrcModules"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlAllSeqCalls(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	JobDtlSetSeqCalls(hDlg, hList, filter, parms, NULL);
}

// ----------------------------------------------------------------------------
void JobDtlRegWarns(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegWarns"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, true);
}

// ----------------------------------------------------------------------------
void JobDtlRegRedirs(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegRedirs"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlRegCreates(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegCreate"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlRegOpens(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegOpen"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlRegModifies(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegModify"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlRegDeletes(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegDelete"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlRegPaths(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegPaths"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlRegFuncs(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegFuncs"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlRegModules(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("RegModules"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlRegSeqCalls(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	JobDtlSetSeqCalls(hDlg, hList, filter, parms, _T("0"));
}

// ----------------------------------------------------------------------------
void JobDtlWFSWarns(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSWarns"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, true);
}

// ----------------------------------------------------------------------------
void JobDtlWFSRedirs(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSRedirs"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlWFSCreates(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSCreate"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlWFSOpens(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSOpen"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlWFSModifies(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSModify"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlWFSDeletes(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSDelete"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlWFSPaths(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSPaths"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlWFSFuncs(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSFuncs"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlWFSModules(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("WFSModules"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlWFSSeqCalls(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	JobDtlSetSeqCalls(hDlg, hList, filter, parms, _T("1"));
}

// ----------------------------------------------------------------------------
void JobDtlPrcWarns(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcWarns"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, true);
}

// ----------------------------------------------------------------------------
void JobDtlPrcRedirs(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcRedirs"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlPrcCreates(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcCreate"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlPrcOpens(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcOpen"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlPrcModifies(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcModify"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlPrcDeletes(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcDelete"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlPrcPaths(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcPaths"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlPrcFuncs(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcFuncs"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlPrcModules(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstrings sects;
	sects.push_back(_T("PrcModules"));
	JobDtlSetList(hDlg, hList, filter, parms->runs, sects, false);
}

// ----------------------------------------------------------------------------
void JobDtlPrcSeqCalls(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	JobDtlSetSeqCalls(hDlg, hList, filter, parms, _T("2"));
}

// ----------------------------------------------------------------------------
void JobDtlSpecialFolds(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms)
{
	tstring  txt;
	tstrings skys[2], svls[2];
	LVITEM   lvi    = { LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	LPCTSTR  cols[] = { _T("Type"), _T("Folder #"), _T("Path") };

	JobDtlSetCols(hList, cols, SIZEOF(cols), true);

	for( size_t p = 0; p < parms->runs.size(); p++ )
	{
		profile::SetIni(parms->runs[p].dscini);
		profile::ValGet(_T("SpecialFoldersLong"),  skys[0], svls[0]);
		profile::ValGet(_T("SpecialFoldersShort"), skys[1], svls[1]);

		for( size_t f = 0; f < svls[0].size(); f++ )
		{
			lvi.iItem   = f;
//			txt         = JobDtlGetDirPath(svls[0].at(f), skys, svls, false);
			txt         = shell::GetSpecialFolder(_ttoi(skys[0].at(f).c_str()));
			lvi.pszText = (LPTSTR)txt.c_str();
			int i       = ListView_InsertItem(hList, &lvi);

			txt = skys[0].at(f);
			ListView_SetItemText(hList, i, 1, (LPTSTR)txt.c_str());

			txt = svls[0].at(f);
			ListView_SetItemText(hList, i, 2, (LPTSTR)txt.c_str());
		}
	}

	ListView_SetExtendedListViewStyleEx(hList, LVS_EX_CHECKBOXES, 0);

	if( ListView_GetItemCount(hList) )
	{
		ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE);
		ListView_SetColumnWidth(hList, 1, LVSCW_AUTOSIZE_USEHEADER);
		ListView_SetColumnWidth(hList, 2, LVSCW_AUTOSIZE);
	}

	EnableWindow(GetDlgItem(hDlg, IDC_FILTER), FALSE);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring JobDtlGetDirPath(ctstring& _path, ctstrings* keys, ctstrings* vals, bool token)
{
	for( int t = 0; t < 2; t++ )
	{
		for( size_t v = 0; v < vals[t].size(); v++ )
		{
			size_t  l = vals[t].at(v).size();

			if( _tcsnicmp(_path.c_str(), vals[t].at(v).c_str(), l) == 0 )
			{
				int     s    = _ttoi(keys[t].at(v).c_str());
				tstring toks =  token ? _T("%") : _T("");
				tstring spcl =  toks  + shell::GetSpecialFolder(s) + toks;
				tstring path = _path;
				return  path.replace(0, l, spcl);
			}
		}
	}

	return _path;
}

// ----------------------------------------------------------------------------
void JobDtlSetCols(HWND hList, LPCTSTR* cols, int ncol, bool sort, bool* ctrs)
{
	size_t   c;
	tstring  txt;
	LVCOLUMN lvc = { LVCF_TEXT | LVCF_FMT, 0, 0, 0, 0, 0, 0, 0 };

	for( c = 0; c < (size_t)ncol; c++ )
	{
		lvc.pszText = (LPTSTR)cols[c];
		lvc.fmt     = ctrs && ctrs[c] ? LVCFMT_CENTER : LVCFMT_LEFT;

		ListView_InsertColumn(hList, c, &lvc);

		if( !c && ctrs && ctrs[c] )
		ListView_SetColumn   (hList, c, &lvc); // need to reset due to control limitation
	}

	for( c = 0; c < SIZEOF(cols); c++ )
		ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE_USEHEADER);

	DWORD style = GetWindowLong(hList, GWL_STYLE);

	if(   sort )  style |=   LVS_SORTASCENDING;
	else          style &= ~(LVS_SORTASCENDING);

	SetWindowLong(hList, GWL_STYLE, style);
}

// ----------------------------------------------------------------------------
void JobDtlSetList(HWND hDlg, HWND hList, LPCTSTR filter, const job& runs, ctstrings& sects, bool valPtrs, bool tokens)
{
	bool      reg;
	tstring   val;
	tstringIt vIt,  cIt,  end;
	tstrings  keys, vals, dtls, skys[2], svls[2];

	bool      all    =    sects.size() >  1;
	tstring   path   =   _T("path");
	tstring   full   =   _T("full");
	LVITEM    lvi    = {  LVIF_TEXT,   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//	LPCTSTR   alls[] = { _T("Path"), _T("Type") };
	LPCTSTR   alls[] = { _T("Path") };
	LPCTSTR   nrms[] = { _T("Path") };
	LPCTSTR   wrns[] = { _T("Path"), _T("Action"), _T("API Function"), _T("Caller") };
	tstring   tfilt  =    filter && *filter ? string::tstrlwr(filter) : _T("");
	int       ncols  =    all ? SIZEOF(alls) : SIZEOF(nrms);

//	JobDtlSetCols(hList, all ? alls : (valPtrs ? wrns : nrms), ncols, true);
	JobDtlSetCols(hList, all ? alls : nrms, ncols, true);

	for( size_t p = 0; p < runs.size(); p++ )
	{
		profile::SetIni(runs[p].dscini);

		for( size_t s = 0; s < sects.size(); s++ )
		{
			if( ! sects[s].size() ) continue;
			reg = sects[s].size() && sects[s].at(0) == _T('R');

			profile::ValGet(sects[s], keys, vals);

			if( tokens && !reg )
			{
				profile::ValGet(_T("SpecialFoldersLong"),  skys[0], svls[0]);
				profile::ValGet(_T("SpecialFoldersShort"), skys[1], svls[1]);
			}

			for( vIt = vals.begin(); vIt != vals.end(); ++vIt )
			{
				val  = *vIt;

				if( valPtrs )
				{
					if( reg )
						profile::ValGet(val, path, val);
					else
					{
						profile::ValGet(val, full, val);
						if( !val.size() )
							profile::ValGet(*vIt, path, val);
					}
				}

				if( _tcsnicmp(val.c_str(), _T("\\\\.\\pipe"), 8) == 0 ) continue;

				if( tokens  )
				{
					if( reg )
						val = DiscGetRegPath  (val);
					else
						val = JobDtlGetDirPath(val, skys, svls, true);
				}

				if( tfilt.size() )
				{
					tstring lcv = string::tstrlwr(val);
					if( lcv.find(tfilt) == tstring::npos ) continue;
				}

				dtls.push_back(val);
			}
		}
	}

	std::sort(dtls.begin(), dtls.end(), string::ciLessThan);
	end = std::unique(dtls.begin(), dtls.end(), string::ciEqual);

	for( cIt = dtls.begin(); cIt != end; ++cIt )
	{
		lvi.pszText = (LPTSTR)cIt->c_str();
		int i       = ListView_InsertItem(hList, &lvi);
		lvi.iItem++;
	}

	ListView_SetExtendedListViewStyleEx(hList, LVS_EX_CHECKBOXES, 0);

	if( ListView_GetItemCount(hList) )
	{
		for( int c = 0; c < ncols; c++ )
			ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE);
	}

	EnableWindow(GetDlgItem(hDlg, IDC_FILTER), TRUE);
}

// ----------------------------------------------------------------------------
void JobDtlSetSeqCalls(HWND hDlg, HWND hList, LPCTSTR filter, jdtlDlgParms* parms, LPCTSTR type)
{
	int      col;
	bool     use;
	tstring  seq, pth, api, mod, red;
	tstrings keys,  vals;
	LVITEM   lvi    = {  LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	LPCTSTR  cols[] = { _T("Seq #"), _T("Path"), _T("API Function"), _T("Caller"), _T("Redirected") };
	bool     ctrs[] = {     true,        false,      true,               true,         true };
	bool     hdrs[] = {     true,        false,      true,               true,         true };
	tstring  tfilt  =    filter && *filter ? string::tstrlwr(filter) : _T("");

	JobDtlSetCols(hList, cols, SIZEOF(cols), true, ctrs);

	for( size_t p = 0; p < parms->runs.size(); p++ )
	{
		profile::SetIni(parms->runs[p].dscini);

		size_t  s = 1;

		while( true )
		{
			profile::ValGet(string::totstr((ulong)s), keys, vals);
			if( !keys.size() || !vals.size() || keys.size() != vals.size() ) break;

			use = true;
			seq = pth = api = mod = red = _T("<unknown>");

			for( size_t k = 0; k < keys.size(); k++ )
			{
				if( type && keys[k] == _T("type") && vals[k] != type )
				{
					use = false;
					break;
				}

				if( keys[k] == _T("seq#")  ) seq = vals[k];
				if( keys[k] == _T("path")  ) pth = DiscGetRegPath(vals[k]);
				if( keys[k] == _T("func")  ) api = vals[k];
				if( keys[k] == _T("call")  ) mod = vals[k];
				if( keys[k] == _T("redir") ) red = vals[k] == _T("1") ? _T("yes") : _T("");
			}

			if( use )
			{
				if( tfilt.size() )
				{
					tstring lcv = string::tstrlwr(pth);
					use         = lcv.find(tfilt) != tstring::npos;
				}

				if( use )
				{
					if( seq[0] != _T('<') )
					{
						tchar num[16];
						int   n = _ttol(seq.c_str());
						_sntprintf(num, SIZEOF(num), _T("%5.5d"), n);
						seq     =  num;
					}

//					lvi.iItem    = s   - 1;
					lvi.iSubItem = col = 0;
					lvi.pszText  = (LPTSTR)seq.c_str();
					int i        = ListView_InsertItem(hList, &lvi);

					ListView_SetItemText(hList, i, ++col, (LPTSTR)pth.c_str());
					ListView_SetItemText(hList, i, ++col, (LPTSTR)api.c_str());
					ListView_SetItemText(hList, i, ++col, (LPTSTR)mod.c_str());
					ListView_SetItemText(hList, i, ++col, (LPTSTR)red.c_str());
				}
			}

			s++;
		}

		break; // only want first run for now
	}

	ListView_SetExtendedListViewStyleEx(hList, LVS_EX_CHECKBOXES, 0);

	if( ListView_GetItemCount(hList) )
	{
		for( size_t c = 1; c < SIZEOF(cols); c++ )
			ListView_SetColumnWidth(hList, c, hdrs[c] ? LVSCW_AUTOSIZE_USEHEADER : LVSCW_AUTOSIZE);
	}

	EnableWindow(GetDlgItem(hDlg, IDC_FILTER), TRUE);
}

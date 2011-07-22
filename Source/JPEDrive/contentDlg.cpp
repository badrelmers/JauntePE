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
#include "contentDlg.h"
#include "resource.h"
//#include "afxres.h"
#include <commctrl.h>
#include "dialog.h"
#include "string.h"
#include "help.h"
#include "main.h"
#include "path.h"

void    wfdAppend(HWND hList, const WIN32_FIND_DATAW& wfd, int e);
void    wfdUpdate(HWND hList, fakeDirEx* pFake, dirEntryIt& it, cwstring& nfpath, int i);

tstring wfdAttrs(DWORD attrs);
tstring wfdDateTime(const FILETIME& ft);
tstring wfdSize(DWORD low, DWORD hih);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static HWND ghDlg = NULL;

struct chgret
{
	DWORD   action;
	tstring file;
	tstring old;
};

#define       WM_CHGRETS (WM_APP+1)
#define       chglen      4*(sizeof(FILE_NOTIFY_INFORMATION)+MAX_PATH*2)
BYTE          chgbuf[chglen];
OVERLAPPED    chgovl = { 0, 0, 0, 0, 0 };
array<chgret> chgrets;
CritSect      chglock;

// ----------------------------------------------------------------------------
void CALLBACK SDirGetChgCB(DWORD err, DWORD num, LPOVERLAPPED pOvl)
{
	if( err == 0 && num )
	{
		chglock.Lock();
		chgrets.clear();

		FILE_NOTIFY_INFORMATION* pFNI = (FILE_NOTIFY_INFORMATION*)chgbuf;
		wchar_t                  fnm[MAX_PATH];
		wstring                  onm, nnm;

		while( pFNI )
		{
			memcpy(fnm, pFNI->FileName, pFNI->FileNameLength);
			fnm[pFNI->FileNameLength/2] = L'\0';

			switch( pFNI->Action )
			{
			case FILE_ACTION_ADDED:                       break;
			case FILE_ACTION_REMOVED:                     break;
			case FILE_ACTION_MODIFIED:                    break;
			case FILE_ACTION_RENAMED_OLD_NAME: onm = fnm; break;
			case FILE_ACTION_RENAMED_NEW_NAME: nnm = fnm; break;
			}

			if( pFNI->Action != FILE_ACTION_RENAMED_OLD_NAME &&
				pFNI->Action != FILE_ACTION_RENAMED_NEW_NAME )
			{
				chgret nfo;
				nfo.action = pFNI->Action;
#ifdef _UNICODE
				nfo.file   = fnm;
#else
				nfo.file   = string::WCharToChar(fnm);
#endif
				chgrets.push_back(nfo);
			}
			else
			{
				if( onm.size() && nnm.size() )
				{
					chgret nfo;
					nfo.action = FILE_ACTION_RENAMED_NEW_NAME;
#ifdef _UNICODE
					nfo.file   = nnm;
					nfo.old    = onm;
#else
					nfo.file   = string::WCharToChar(nnm);
					nfo.old    = string::WCharToChar(onm);
#endif
					chgrets.push_back(nfo);
				}
			}

			pFNI = pFNI->NextEntryOffset ? (FILE_NOTIFY_INFORMATION*)((LPBYTE)pFNI + pFNI->NextEntryOffset) : NULL;
		}

		if( chgrets.size() )
			PostMessage(ghDlg, WM_CHGRETS, 0, 0);

		chglock.Unlock();
	}

	fakeDirEx* pFake = (fakeDirEx*)pOvl->Offset;
	bool       okay;

	if( pFake->IsVirtual() )
		okay = pFake->SDirGetChg    (pOvl->hEvent, chgbuf, chglen, FALSE, FILE_NOTIFY_CHANGE_FILE_NAME, NULL, &chgovl, SDirGetChgCB) == TRUE;
	else
		okay = ReadDirectoryChangesW(pOvl->hEvent, chgbuf, chglen, FALSE, FILE_NOTIFY_CHANGE_FILE_NAME, NULL, &chgovl, SDirGetChgCB) == TRUE;
	err = GetLastError();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD WINAPI SDirGetChgThrdProc(LPVOID pParam)
{
	fakeDirEx* pFake = (fakeDirEx*)pParam;
	wstring    sdir  =  pFake->Dir() + L"\\";
	bool       okay;
	DWORD      err;

	if( pFake->IsVirtual() )
	{
		chgovl.Offset = (DWORD)pFake;
		chgovl.hEvent = pFake->FileCreate(sdir.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, NULL);
		okay = pFake->SDirGetChg(chgovl.hEvent, chgbuf, chglen, FALSE, FILE_NOTIFY_CHANGE_FILE_NAME, NULL, &chgovl, SDirGetChgCB) == TRUE;
		err  = GetLastError();
	}
	else
	{
		chgovl.Offset = (DWORD)pFake;
		chgovl.hEvent = CreateFileW(sdir.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, NULL);
		okay = ReadDirectoryChangesW(chgovl.hEvent, chgbuf, chglen, FALSE, FILE_NOTIFY_CHANGE_FILE_NAME, NULL, &chgovl, SDirGetChgCB) == TRUE;
		err  = GetLastError();
	}

	while( true )
	{
		MsgWaitForMultipleObjectsEx(0, NULL, INFINITE, QS_ALLINPUT, MWMO_ALERTABLE);
	}

/*	HANDLE hNotify = pFake->SDirGetChg(sdir.c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME);

	if( hNotify )
	{
		WaitForSingleObject(hNotify, INFINITE);
	}*/

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK ContentDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static fakeDirEx* pFake = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pFake = (fakeDirEx*)lParam;
			ghDlg =  hDlg;

			int      c;
			tstring  col;
			DWORD    ttl    =    0;
			tstring  title  =    gRuntime.apptitl + main::GetWindowText(hDlg);
			HWND     hList  =    GetDlgItem(hDlg, IDC_LIST);
			LVCOLUMN lvc    = {  LVCF_TEXT | LVCF_FMT,   LVCFMT_LEFT, 0, NULL, 0, 0, 0, 0 };
			LVITEM   lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, NULL, 0, 0, NULL, 0 };
			LPCTSTR  cols[] = { _T("Name"),  _T("Directory"), _T("Short Name"), _T("Size"),   _T("Type"),  _T("Created (GMT)"), _T("Modified (GMT)"), _T("Access (GMT)"), _T("Attributes") };
			int      fmts[] = {  LVCFMT_LEFT, LVCFMT_LEFT,     LVCFMT_LEFT,      LVCFMT_RIGHT, LVCFMT_LEFT, LVCFMT_LEFT,         LVCFMT_LEFT,          LVCFMT_LEFT,        LVCFMT_LEFT };

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

			ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);

			for( c = 0; c < SIZEOF(cols); c++ )
			{
//				col          = main::LoadText(cols[c]);
				col          = cols[c];
				lvc.fmt      = fmts[c];
				lvc.iSubItem = c;
				lvc.iOrder   = c;
				lvc.pszText  = (LPTSTR)col.c_str();
				ListView_InsertColumn(hList, c, &lvc);
			}

			if( !pFake ) break;

			tstring     siz;
			cdirEntryIt bIt = pFake->Entries().begin(), eIt = pFake->Entries().end(), it;
			size_t      e   = 0;

			wfdAppend(hList, pFake->Root(), -1);

			for( it = bIt; it != eIt; ++it )
			{
				wfdAppend(hList, *it, e);
				ttl += it->nFileSizeLow;
				e++;
			}

			for( c = 0; c < SIZEOF(cols); c++ )
				ListView_SetColumnWidth(hList, c, LVSCW_AUTOSIZE);

			siz = wfdSize (ttl,  0);
			SetDlgItemInt (hDlg, IDC_TTLCOUNT, pFake->Entries().size(), FALSE);
			SetDlgItemText(hDlg, IDC_TTLSIZE,  siz.c_str());

			DWORD  tid;
			HANDLE hThread = CreateThread(NULL, 0, SDirGetChgThrdProc, pFake, 0, &tid);
			CloseHandle(hThread);

			ret = TRUE;
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_CHGRETS:
		{
			size_t n = chgrets.size();
			if(   !n ) break;

			chglock.Lock();

			HWND hList = GetDlgItem(hDlg, IDC_LIST);

			for( size_t c = 0; c < n; c++ )
			{
				switch( chgrets[c].action )
				{
				case FILE_ACTION_RENAMED_NEW_NAME:
					{
						LVFINDINFO fi = { LVFI_STRING, chgrets[c].old.c_str() };
						int         i =   ListView_FindItem(hList, -1, &fi);

						if( i != -1 )
						{
							ListView_SetItemText(hList, i, 0, (LPTSTR)chgrets[c].file.c_str());

							LVITEM lvi;
							lvi.mask   =  LVIF_PARAM;
							lvi.iItem  =  i;
							lvi.lParam = -1;
							ListView_GetItem(hList, &lvi);

							if( lvi.lParam != -1 )
							{
								dirEntryIt bIt = pFake->Entries().begin(), eIt = pFake->Entries().end(), it;
								size_t     e   = 0, i = lvi.lParam, l = lvi.iItem;

								for( it = bIt; it != eIt; ++it, e++ )
								{
									if( e != i ) continue;

#ifdef _UNICODE
									wstring nfpath = pFake->Dir() + L"\\" + chgrets[c].file;
									wfdUpdate(hList, pFake, it, nfpath, l);
									tstring msg = _T("***** File renaming: new=\"") + chgrets[c].file + _T("\", old=\"") + chgrets[c].old + _T("\", entry=\"") + it->cFileName + _T("\"\n");
#else
									wstring nfpath = pFake->Dir() + L"\\" + string::CharToWChar(chgrets[c].file);
									wfdUpdate(hList, pFake, it, nfpath, l);
									tstring msg = _T("***** File renaming: new=\"") + chgrets[c].file + _T("\", old=\"") + chgrets[c].old + _T("\", entry=\"") + string::WCharToChar(it->cFileName) + _T("\"\n");
#endif
									OutputDebugString(msg.c_str());
									break;
								}
							}
						}
					}
					break;
				}
			}

			chgrets.clear();
			chglock.Unlock();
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

	case WM_NOTIFY:
		{
			NMHDR* pNMH  = (NMHDR*)lParam;
			UINT   ctlID = pNMH->idFrom;
			UINT   msgID = pNMH->code;
			HWND   hCtl  = pNMH->hwndFrom;

			if( ctlID != IDC_LIST ) break;

			switch( msgID )
			{
			case LVN_ITEMACTIVATE:
				{
					NMITEMACTIVATE* pNMIA = (NMITEMACTIVATE*)lParam;
					UINT            nsel  = ListView_GetSelectedCount(hCtl);

					if( nsel == 1 )
					{
						SetFocus(hCtl);
						ListView_EditLabel(hCtl, pNMIA->iItem);
					}
				}
				break;

			case LVN_BEGINLABELEDIT:
				{
					NMLVDISPINFO* pNMDI = (NMLVDISPINFO*)lParam;
					ret = pNMDI->item.iItem == 0;
					SetWindowLong(hDlg, DWL_MSGRESULT, ret);
				}
				break;

			case LVN_ENDLABELEDIT:
				{
					NMLVDISPINFO* pNMDI = (NMLVDISPINFO*)lParam;

					if( !pNMDI->item.pszText ) break;
					if( !pNMDI->item.pszText[0] ) break;
					if( !pFake ) break;

					pNMDI->item.mask   =  LVIF_PARAM;
					pNMDI->item.lParam = -1;
					ListView_GetItem(hCtl, &pNMDI->item);

					if( pNMDI->item.lParam == -1 ) break;

					dirEntryIt bIt = pFake->Entries().begin(), eIt = pFake->Entries().end(), it;
					size_t     e   = 0, i = pNMDI->item.lParam, l = pNMDI->item.iItem;

					for( it  = bIt; it != eIt; ++it, e++ )
					{
						if( e != i ) continue;

						wstring fdir   =  pFake->Dir() + L"\\";
#ifdef _UNICODE
						wstring odir   =  string::split(it->cFileName, true, true);
						wstring npath  =  odir + pNMDI->item.pszText;
#else
						wstring odir   =  string::CharToWChar(string::split(string::WCharToChar(it->cFileName), true, true));
						wstring npath  =  odir + string::CharToWChar(pNMDI->item.pszText);
#endif
						wstring ofpath =  fdir + it->cFileName;
						wstring nfpath =  fdir + npath;
						bool    okay;

						if( pFake->IsVirtual() )
								okay   =  pFake->FileMove(ofpath.c_str(), nfpath.c_str()) == TRUE;
						else
								okay   =  MoveFileW      (ofpath.c_str(), nfpath.c_str()) == TRUE;
						DWORD   err    =  GetLastError();

						if( okay )
						{
							ret = TRUE;
							wfdUpdate(hCtl, pFake, it, nfpath, l);
							SetWindowLong(hDlg, DWL_MSGRESULT, ret);
						}
						else
						{
							SetLastError(err);
							main::ErrorMsg(hDlg, NULL, _T("rename the file"), true, MB_OK);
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
void wfdAppend(HWND hList, const WIN32_FIND_DATAW& wfd, int e)
{
#ifdef _UNICODE
	tstring pth = wfd.cFileName;
	tstring sht = wfd.cAlternateFileName;
#else
	tstring pth = string::WCharToChar(wfd.cFileName);
	tstring sht = string::WCharToChar(wfd.cAlternateFileName);
#endif
	bool    fld = (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;
	tstring dir = string::split(pth, true,  true,  false, false);
	tstring fnm = string::split(pth, false, false, true,  true);
	tstring crt = wfdDateTime(wfd.ftCreationTime);
	tstring mod = wfdDateTime(wfd.ftLastWriteTime);
	tstring acc = wfdDateTime(wfd.ftLastAccessTime);
	tstring att = wfdAttrs   (wfd.dwFileAttributes);
	tstring siz = wfdSize    (wfd.nFileSizeLow, wfd.nFileSizeHigh);

	if( fnm == _T(".") )
	{
		fnm =  _T("<root>");
		dir =  _T("");
	}
	else
	{
		if( dir.size() )
			dir =  dir.substr(0, dir.size()-1);
		else
			dir = _T("<root>");
	}

	int    col  =   1;
	LVITEM lvi  = { LVIF_TEXT | LVIF_PARAM, e+1, 0, 0, 0, (LPTSTR)fnm.c_str(), 0, 0, e, 0 };
	int    i    =   ListView_InsertItem(hList, &lvi);
	if(    i   ==  -1 ) return;

	ListView_SetItemText(hList, i, col++, (LPTSTR)dir.c_str());
	ListView_SetItemText(hList, i, col++, (LPTSTR)sht.c_str());
	ListView_SetItemText(hList, i, col++, fld ? (LPTSTR)_T("")          : (LPTSTR)siz.c_str());
	ListView_SetItemText(hList, i, col++, fld ? (LPTSTR)_T("Directory") : (LPTSTR)_T("File"));
	ListView_SetItemText(hList, i, col++, (LPTSTR)crt.c_str());
	ListView_SetItemText(hList, i, col++, (LPTSTR)mod.c_str());
	ListView_SetItemText(hList, i, col++, (LPTSTR)acc.c_str());
	ListView_SetItemText(hList, i, col++, (LPTSTR)att.c_str());
}

// ----------------------------------------------------------------------------
void wfdUpdate(HWND hList, fakeDirEx* pFake, dirEntryIt& it, cwstring& nfpath, int i)
{
	bool             okay;
	WIN32_FIND_DATAW wfd;

	if( pFake->IsVirtual() )
	{
		okay = pFake->FileAttrs(nfpath.c_str(), &wfd) == TRUE;
	}
	else
	{
		HANDLE hFind  = FindFirstFileExW(nfpath.c_str(), FindExInfoStandard, &wfd, FindExSearchNameMatch, NULL, 0);
		okay = hFind != INVALID_HANDLE_VALUE;
		if( okay ) FindClose(hFind);
	}

	if( okay )
	{
		*it =   wfd;
#ifdef _UNICODE
		tstring fnm = it->cFileName;
		tstring sht = it->cAlternateFileName;
#else
		tstring fnm = string::WCharToChar(it->cFileName);
		tstring sht = string::WCharToChar(it->cAlternateFileName);
#endif
		tstring mod = wfdDateTime(it->ftLastWriteTime);
		tstring att = wfdAttrs   (it->dwFileAttributes);

		ListView_SetItemText(hList, i, 2, (LPTSTR)sht.c_str());
		ListView_SetItemText(hList, i, 6, (LPTSTR)mod.c_str());
		ListView_SetItemText(hList, i, 8, (LPTSTR)att.c_str());
	}
}

// ----------------------------------------------------------------------------
tstring wfdAttrs(DWORD attrs)
{
	static  DWORD   flgs[] = { FILE_ATTRIBUTE_ARCHIVE, FILE_ATTRIBUTE_COMPRESSED, FILE_ATTRIBUTE_ENCRYPTED, FILE_ATTRIBUTE_HIDDEN, FILE_ATTRIBUTE_OFFLINE, FILE_ATTRIBUTE_READONLY, FILE_ATTRIBUTE_REPARSE_POINT, FILE_ATTRIBUTE_SPARSE_FILE, FILE_ATTRIBUTE_SYSTEM, FILE_ATTRIBUTE_TEMPORARY };
	static  LPCTSTR lbls[] = { _T("a"),                _T("c"),                   _T("e"),                  _T("h"),               _T("o"),                _T("r"),                 _T("rp"),                     _T("sf"),                   _T("s"),               _T("t") };
	tstring ret =  _T("");

	for( int f  = 0; f < SIZEOF(flgs); f++ )
	{
		if( (attrs & flgs[f]) == flgs[f] )
		{
			if( f ) ret += _T(" ");
			ret += lbls[f];
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring wfdDateTime(const FILETIME& ft)
{
	FILETIME   lt;
	SYSTEMTIME st;
	tchar      dat[64], tim[64];

	FileTimeToLocalFileTime(&ft, &lt);
	FileTimeToSystemTime   (&lt, &st);
	GetDateFormat(LOCALE_NEUTRAL, 0, &st, _T("yyyy-MM-dd"), dat, SIZEOF(dat));
	GetTimeFormat(LOCALE_NEUTRAL, 0, &st, _T("HH:mm"),      tim, SIZEOF(tim));

	return tstring(dat) + _T(" ") + tim;
}

// ----------------------------------------------------------------------------
tstring wfdSize(DWORD low, DWORD hih)
{
	// MAX QWORD = 18446744073709551615 = 0xFFFFFFFFFFFFFFFF = 16.00 EB - 1
	// 1024^6    =  1152921504606846976 = 0x1000000000000000 =  1.00 EB

	tchar tstr[64];

	if( !hih && low < 1024 )
	{
		_sntprintf(tstr, SIZEOF(tstr), _T("%d B"), (int)low);
	}
	else
	{
		static  LPCTSTR lbls[] = { _T("KB"), _T("MB"), _T("GB"), _T("TB"), _T("PB"), _T("EB") };
		LARGE_INTEGER   lnbr;
		lnbr.LowPart  = low;
		lnbr.HighPart = hih;
		double  fnbr  = (double)lnbr.QuadPart/1024.0f;
		DWORD   l     = 0;

		while( l < SIZEOF(lbls) )
		{
			if( fnbr  < 1024.0f ) break;
			fnbr     /= 1024.0f;
			l++;
		}

		_sntprintf(tstr, SIZEOF(tstr), _T("%.2f %s"), fnbr, lbls[l]);
	}

	return tstr;
}

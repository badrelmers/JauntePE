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
#pragma  comment(lib, "advapi32")
#pragma  comment(lib, "comctl32")
#pragma  warning(disable:4251)
#pragma  warning(disable:4530)
#pragma  warning(disable:4786)

#define _WIN32_WINNT 0x0501
#define _WIN32_IE    0x0500
//#define _UNICODE
//#define  UNICODE
//#undef  _MBCS

#define _CRT_SECURE_NO_WARNINGS       //
//#define _CRT_NON_CONFORMING_SWPRINTFS //

#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <stdio.h>
#include <tchar.h>
#include <string>
#include <vector>
#include <set>

// workaround for VC++ 6.0 "var scope in for statement" non-standard behavior

#if _MSC_VER == 1200
#define for if(0);else for
#endif

#include "resource.h"

#define  array          std::vector
#define  set            std::set
typedef  std::string    astring;
typedef  array<astring> astrings;
typedef  std::wstring   wstring;
typedef  array<wstring> wstrings;

#ifdef  _UNICODE
#define  tstring        wstring
#define  tstrings       wstrings
#define  tchar          TCHAR
#else
#define  tstring        astring
#define  tstrings       astrings
#define  tchar          char
#endif

#define  SIZEOF(a)      sizeof(a)/sizeof(a[0])

#define  ctstring       const tstring
#define  uchar          unsigned char
#define  ulong          unsigned long

#define  APPNAME        _T("JPE Logger")
#define  MAINWNDCLASS   _T("JPELoggerWndClass")
#define  MAINWNDTITLE   APPNAME _T(" v Alpha 0.3.0")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool   gOnlyAPI = false;

// ----------------------------------------------------------------------------
struct captTID
{
	size_t item;
	DWORD  tid;

	bool operator == (const captTID& p) const { return tid == p.tid; }
	bool operator <  (const captTID& p) const { return tid <  p.tid; }
};

class captTIDs : public set<captTID>
{
public:
	captTIDs     () { InitializeCriticalSection(&cs); }
	void   Lock  () { EnterCriticalSection     (&cs); }
	void   Unlock() { LeaveCriticalSection     (&cs); }

	void   Clear () { Lock(); clear(); Unlock(); }
	size_t Size  () { Lock(); size_t ret = size(); Unlock(); return ret; }

	void   Insert(const captTID& ct) { Lock(); insert(ct); Unlock(); }

private:
	CRITICAL_SECTION cs;
};

typedef set<captTID>::iterator captTIDsIt;

// ----------------------------------------------------------------------------
struct captInfo
{
	size_t   item;
//	LONGLONG time;
	DWORD    pid;
	DWORD    tid;
	tstring  msg;
	tstring  txt[5];

	bool operator == (const captInfo& p) const { return item == p.item; }
	bool operator <  (const captInfo& p) const { return item <  p.item; }
};

class captInfos : public set<captInfo>
{
public:
	captInfos    () { InitializeCriticalSection(&cs); }
	void   Lock  () { EnterCriticalSection     (&cs); }
	void   Unlock() { LeaveCriticalSection     (&cs); }

	void   Clear () { Lock(); clear(); Unlock(); }
	size_t Size  () { Lock(); size_t ret = size(); Unlock(); return ret; }

	void   Insert(const captInfo& ci) { Lock(); insert(ci); Unlock(); }

private:
	CRITICAL_SECTION cs;
};

typedef set<captInfo>::iterator captInfosIt;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT CALLBACK MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK FindDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL    CALLBACK AboutProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMENU            CreateMainMenu(HACCEL& hAccel);
HWND             CreateList (HWND hWnd, HINSTANCE hInstance, HFONT hFont);
DWORD   WINAPI   CaptureThread(LPVOID lParam);
void             CaptureAdd(ctstring& lstStr, DWORD pid, float tim=-1.0f);

tstring          GetDlgCtlText(HWND hDlg, int ctlID);

int       gNCols   = 0;
bool      gCapture = true;
tstring   gFind;
HWND      hList    = NULL;
double    pff      = 1.0f;
const int append   = 9999999;
LONGLONG  fTime    = 0;
captInfos gMessages, gApiCalls;
captTIDs  gTIDs;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR  cmdLine, int showCmd)
#elif _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR  cmdLine, int showCmd)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR cmdLine, int showCmd)
#endif
{
	HWND hMine = FindWindow(MAINWNDCLASS, MAINWNDTITLE);
	if(  hMine )
	{
		ShowWindow(hMine, SW_RESTORE);
		SetForegroundWindow(hMine);
		return 0;
	}

	WNDCLASSEX wce     = { sizeof(wce), CS_DBLCLKS, MainWndProc, 0, 0, hInstance, NULL, NULL, NULL, NULL, MAINWNDCLASS, NULL };
	int        lrgico  =   GetSystemMetrics(SM_CXICON);
	int        smlico  =   GetSystemMetrics(SM_CXSMICON);
	wce.hIcon          =   (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_MAIN), IMAGE_ICON, lrgico, lrgico, LR_SHARED);
	wce.hIconSm        =   (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_MAIN), IMAGE_ICON, smlico, smlico, LR_SHARED);
	ATOM       atom    =   RegisterClassEx(&wce);
	int        sw      =   GetSystemMetrics(SM_CXSCREEN);
	int        sh      =   GetSystemMetrics(SM_CYSCREEN);
	int        ww      =   sw - 100;
	int        wh      =   sh - 200;
	int        wx      =  (sw - ww)/2;
	int        wy      =  (sh - wh)/5;
	HDC        hDC     =   GetDC(NULL);
	int        fh      =  -MulDiv(8, GetDeviceCaps(hDC, LOGPIXELSY), 72);
	int        release =   ReleaseDC(NULL, hDC);
//	LPCTSTR    sFont   =  _T("Courier New");
//	LPCTSTR    sFont   =  _T("Tahoma");
//	LPCTSTR    sFont   =  _T("Verdana");
//	HFONT      hFont   =   CreateFont(fh, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, sFont);
	HFONT      hFont   =   NULL;
	HACCEL     hAccel  =   NULL;
	HMENU      hMenu   =   CreateMainMenu(hAccel);
	HWND       hMain   =   CreateWindowEx(0, wce.lpszClassName, MAINWNDTITLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE, wx, wy, ww, wh, NULL, hMenu, hInstance, NULL);
	HWND       hMDI    =   NULL;
	HWND       hList   =   CreateList(hMain, hInstance, hFont);
	HANDLE     hThread =   CreateThread(NULL, 0, CaptureThread, (LPDWORD)hList, 0, NULL);
	BOOL       close   =   CloseHandle(hThread);

	MSG    msg;
	while( GetMessage(&msg, NULL, 0, 0) )
	{
		if( hMDI )
			TranslateMDISysAccel(hMDI,  &msg);
		if( TranslateAccelerator(hMain, hAccel, &msg) == 0 )
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	if( hAccel )
		DestroyAcceleratorTable(hAccel);

	return msg.wParam;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define FILEMENU 100
#define EDITMENU 200
#define VIEWMENU 300
#define HELPMENU 400

enum fileMenu
{
	fmLoad = 1,
	fmSaveAll,
	fmSaveText,
	fmSep1,
	fmExit
};

enum editMenu
{
	emCopy = 1,
	emClear,
	emCapture,
	emSep1,
	emFind,
	emFindNext
};

enum viewMenu
{
	vmNbr = 1,
	vmTime,
	vmPID,
	vmTID,
	vmMsg,
	vmSep1,
	vmAll,
	vmSep2,
	vmAPI
};

enum helpMenu
{
	hmAbout = 1
};

// ----------------------------------------------------------------------------
HMENU CreatePoppMenu(HMENU hMain, LPCTSTR items[], int size, int base);
bool  viewCols[] =  { true, true, true, true, true };

// ----------------------------------------------------------------------------
HMENU CreateMainMenu(HACCEL& hAccel)
{
	LPCTSTR fileItems[] = { _T("&File"), _T("L&oad"), _T("Save &All"), _T("&Save Only Messages\tCtrl+S"), NULL, _T("E&xit\tAlt+F4") };
	LPCTSTR editItems[] = { _T("&Edit"), _T("&Copy\tCtrl+C"), _T("Clear &Display\tCtrl+X"), _T("Capture &Events\tCtrl+E"), NULL, _T("&Find...\tCtrl+F"), _T("Find &Next\tF3") };
	LPCTSTR viewItems[] = { _T("&View"), _T("Message &Number\tCtrl+N"), _T("&Log Time\tCtrl+L"), _T("&Process ID\tCtrl+P"), _T("&Thread ID\tCtrl+T"), _T("Runtime &Message\tCtrl+M"), NULL, _T("&All Columns\tCtrl+A"), NULL, _T("Only &Hooked API Calls\tCtrl+H") };
	LPCTSTR helpItems[] = { _T("&Help"), _T("&About ") APPNAME };

	HMENU hMain = CreateMenu();

	CreatePoppMenu(hMain, fileItems, SIZEOF(fileItems), FILEMENU);
	CreatePoppMenu(hMain, editItems, SIZEOF(editItems), EDITMENU);
	CreatePoppMenu(hMain, viewItems, SIZEOF(viewItems), VIEWMENU);
	CreatePoppMenu(hMain, helpItems, SIZEOF(helpItems), HELPMENU);

	ACCEL accel[] =
	{
		FNOINVERT | FVIRTKEY | FCONTROL, 'O',   FILEMENU+fmLoad,
		FNOINVERT | FVIRTKEY | FCONTROL, 'S',   FILEMENU+fmSaveText,
		FNOINVERT | FVIRTKEY | FCONTROL, 'C',   EDITMENU+emCopy,
		FNOINVERT | FVIRTKEY | FCONTROL, 'X',   EDITMENU+emClear,
		FNOINVERT | FVIRTKEY | FCONTROL, 'E',   EDITMENU+emCapture,
		FNOINVERT | FVIRTKEY | FCONTROL, 'F',   EDITMENU+emFind,
		FNOINVERT | FVIRTKEY,            VK_F3, EDITMENU+emFindNext,
		FNOINVERT | FVIRTKEY | FCONTROL, 'N',   VIEWMENU+vmNbr,
		FNOINVERT | FVIRTKEY | FCONTROL, 'L',   VIEWMENU+vmTime,
		FNOINVERT | FVIRTKEY | FCONTROL, 'P',   VIEWMENU+vmPID,
		FNOINVERT | FVIRTKEY | FCONTROL, 'T',   VIEWMENU+vmTID,
		FNOINVERT | FVIRTKEY | FCONTROL, 'M',   VIEWMENU+vmMsg,
		FNOINVERT | FVIRTKEY | FCONTROL, 'A',   VIEWMENU+vmAll,
		FNOINVERT | FVIRTKEY | FCONTROL, 'H',   VIEWMENU+vmAPI,
		FNOINVERT | FVIRTKEY,            VK_F1, HELPMENU+hmAbout
	};

	hAccel = CreateAcceleratorTable(accel, SIZEOF(accel));

	return hMain;
}

// ----------------------------------------------------------------------------
HMENU CreatePoppMenu(HMENU hMain, LPCTSTR items[], int size, int base)
{
	HMENU hSubM = CreatePopupMenu();

	for( int s = 1; s < size; s++ )
	{
		bool text  = items[s] != NULL;
		UINT flags = text ? MF_STRING : MF_SEPARATOR;
		UINT itmID = text ? base+s    : 0;
		AppendMenu(hSubM, MF_STRING | flags, itmID, items[s]);
	}

	AppendMenu(hMain, MF_POPUP | MF_STRING, (UINT)hSubM, items[0]);

	return hSubM;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND CreateList(HWND hWnd, HINSTANCE hInstance, HFONT hFont)
{
	RECT r;
	InitCommonControls();
	GetClientRect(hWnd, &r);

//	DWORD style = LVS_REPORT | LVS_SHOWSELALWAYS | LVS_OWNERDATA;
	DWORD style = LVS_REPORT | LVS_SHOWSELALWAYS | LVS_OWNERDATA | LVS_OWNERDRAWFIXED;

	HWND  hList = CreateWindowEx(WS_EX_CLIENTEDGE, WC_LISTVIEW, _T(""), WS_CHILD | WS_VISIBLE | style,
								 0, 0, r.right, r.bottom, hWnd, (HMENU)1, hInstance, NULL);

	LVCOLUMN lvc   = { LVCF_TEXT | LVCF_WIDTH, 0, 0, 0, 0, 0, 0, 0 };
	LPCTSTR  ttl[] = { _T("Msg"), _T("Time"), _T("PID"), _T("TID"), _T("Runtime Message") };
	int      wid[] = { 50, 60, 60, 60, 100 };

	gNCols = SIZEOF(ttl);

	for( int col = 0; col < gNCols; col++ )
	{
		lvc.cx      = wid[col];
		lvc.pszText = (LPTSTR)ttl[col];
		ListView_InsertColumn(hList, gNCols, &lvc);
		r.right    -= lvc.cx;
	}

	if( viewCols[gNCols-1] )
		ListView_SetColumnWidth(hList, gNCols-1, LVSCW_AUTOSIZE_USEHEADER);

	ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT);

	if( hFont )
		SendMessage(hList, WM_SETFONT, (WPARAM)hFont, FALSE);

	ListView_SetBkColor(hList, CLR_NONE);
//	ListView_SetBkColor(hList, RGB(0, 0, 0));

	return hList;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool GetFind(HWND hWnd, tstring* find)
{
	return DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_FIND), hWnd, FindDlgProc, (LPARAM)find) == IDOK;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK FindDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstring* find;

	BOOL   ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			find = (tstring*)lParam;

			if( find )
				SetDlgItemText(hDlg, IDC_FIND, find->c_str());

			ret  = TRUE;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED )
			{
				if( LOWORD(wParam) == IDOK && find )
				{
					*find = GetDlgCtlText(hDlg, IDC_FIND);

					if( find->size() )
						EndDialog(hDlg, wParam);
				}

				if( LOWORD(wParam) == IDCANCEL )
					EndDialog(hDlg, wParam);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK AboutProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDOK:
			case IDCANCEL:
				{
					EndDialog(hDlg, 0);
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
void ToggleColView(HMENU hMenu, HWND hList, UINT cmd, int col)
{
	viewCols[col] = !viewCols[col];

	bool mpty = ListView_GetItemCount(hList) == 0;
	int  size = mpty ? LVSCW_AUTOSIZE_USEHEADER : LVSCW_AUTOSIZE;

	ListView_SetColumnWidth(hList, col, viewCols[col] ? size : 0);

	if( viewCols[gNCols-1] )
		ListView_SetColumnWidth(hList, gNCols-1, LVSCW_AUTOSIZE_USEHEADER);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ListErr(LPCTSTR msg)
{
	LVCOLUMN lvc = { LVCF_FMT, LVCFMT_CENTER, 0, 0, 0, 0, 0, 0 };
	ListView_SetColumn(hList, gNCols-1, &lvc);

	LVITEM   lvi = { LVIF_TEXT, append, 0, 0, 0, _T(""), 0, 0, 0, 0, 0, 0, 0 };
	lvi.iItem    =   ListView_InsertItem(hList, &lvi);
	lvi.iSubItem =   gNCols - 1;
	lvi.pszText  =  (LPTSTR)msg;
	ListView_SetItem(hList, &lvi);

	lvi.iItem    =   append;
	lvi.iSubItem =   0;
	lvi.pszText  =   _T("");
	lvi.iItem    =   ListView_InsertItem(hList, &lvi);
	lvi.iSubItem =   gNCols - 1;
	lvi.pszText  =  (LPTSTR)_T("-- You'll need to restart ") APPNAME _T(" after correcting the problem --");
	ListView_SetItem(hList, &lvi);

	for( int c = 0; c < gNCols; c++ )
	{
		if( viewCols[c] )
			ListView_SetColumnWidth(hList, c, c < gNCols-1 ? 0 : LVSCW_AUTOSIZE_USEHEADER);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT CALLBACK MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_DESTROY:
		{
			PostQuitMessage(0);
		}
		break;

	case WM_SETFOCUS:
		{
			SetFocus(hList);
		}
		break;

	case WM_SIZE:
		{
			if(	wParam != SIZE_MINIMIZED )
			{
				int w = LOWORD(lParam);
				int h = HIWORD(lParam);
				SetWindowPos(hList, NULL, 0, 0, w, h, SWP_NOMOVE | SWP_NOZORDER);
				if( viewCols[gNCols-1] )
					ListView_SetColumnWidth(hList, gNCols-1, LVSCW_AUTOSIZE_USEHEADER);
			}
		}
		break;

	case WM_INITMENUPOPUP:
		{
			if( HIWORD(lParam) ) break;
			HMENU hMain = (HMENU)wParam;

			switch( LOWORD(lParam) )
			{
			case 1: // edit menu
				{
					CheckMenuItem(hMain, EDITMENU+emCapture, MF_BYCOMMAND | (gCapture ? MF_CHECKED : MF_UNCHECKED));
				}
				break;

			case 2: // view menu
				{
					CheckMenuItem(hMain, VIEWMENU+vmAPI,     MF_BYCOMMAND | (gOnlyAPI ? MF_CHECKED : MF_UNCHECKED));

					for( int i = vmNbr; i <= vmMsg; i++ )
						CheckMenuItem(hMain, VIEWMENU+i, MF_BYCOMMAND | (viewCols[i-1] ? MF_CHECKED : MF_UNCHECKED));
				}
				break;
			}
		}
		break;

	case WM_COMMAND:
		{
			WORD cmd = LOWORD(wParam);

			switch( cmd )
			{
			case FILEMENU+fmLoad:
//			case FILEMENU+fmLoadAll:
				{
					gCapture = false;
					ListView_DeleteAllItems(hList);
					ListView_SetItemCountEx(hList, 0, 0);
					gMessages.Clear();
					gApiCalls.Clear();

					int     size = 65535;
					tchar*  text = new tchar[size];
//					bool    all  = cmd == FILEMENU+fmLoadAll;
					bool    all  = true;
					tstring file = tstring(_T(".\\JPELogger_")) + (all ? _T("all") : _T("msg")) + _T(".log");
					FILE*   f    = _tfopen(file.c_str(), _T("rb"));

					int     lno;
					float   tim;
					DWORD   pid, tid;
					tchar   key[128];
					tstring str;

					while( !feof(f) )
					{
						if( !_fgetts(text, size, f) ) break;

						_stscanf(text, _T("%d\t%f\t%lu\t%lu"), &lno, &tim, &pid, &tid);
						_sntprintf(key, SIZEOF(key), _T("%8.8d-%8.8d(%5.5d)"), pid,  tid,  lno);

						str = tstring(key) + _T("=") + &text[33] + _T("\n");

						gCapture = true;
						CaptureAdd(str, pid, tim);
						gCapture = false;
					}

					delete [] text;
					fclose(f);

					int msize  = gOnlyAPI ? gApiCalls.Size() : gMessages.Size();
					int lsize  = ListView_GetItemCount(hList);
					if( lsize != msize )
					{
						ListView_SetItemCountEx(hList, msize, LVSICF_NOINVALIDATEALL | LVSICF_NOSCROLL);
						tstring msg = _T("The log contents from ") + file + _T(" have been loaded.");
						MessageBox(hWnd, msg.c_str(), MAINWNDTITLE, MB_OK);
					}
				}
				break;

			case FILEMENU+fmSaveAll:
			case FILEMENU+fmSaveText:
				{
					int     size  = 65535;
					tchar*  text  = new tchar[size];
					int     n     = ListView_GetItemCount(hList);
					HCURSOR hCurs = SetCursor(LoadCursor(NULL, IDC_WAIT));
					bool    all   = cmd == FILEMENU+fmSaveAll;
					tstring file  = tstring(_T(".\\JPELogger_")) + (all ? _T("all") : _T("msg")) + _T(".log");
					FILE*   f     = _tfopen(file.c_str(), _T("w"));
					tstring line;

					for( int i = 0; i < n; i++ )
					{
						line = _T("");

						for( int c = 0; c < gNCols; c++ )
						{
							if( all || (!all && c == (gNCols-1)) )
							{
								ListView_GetItemText(hList, i, c, text, size);
								line  += text;
								if( c != (gNCols-1) ) line += _T("\t");
							}
						}

//						if( line[line.size()-1] == _T('\n') && line[line.size()-2] == _T('\n') )
//							line[line.size()-1] =  _T('\0');
						size_t n = line.size();
						while( n-- && line[n] < ' ' );
						line.resize(n+1);
						line += _T('\n');

						_fputts(line.c_str(), f);
					}

					delete [] text;
					fclose(f);

					SetCursor(hCurs);

					tstring msg = _T("The logs current contents have been saved to ") + file + _T(".");
					MessageBox(hWnd, msg.c_str(), MAINWNDTITLE, MB_OK);
				}
				break;

			case FILEMENU+fmExit:
				{
					DestroyWindow(hWnd);
				}
				break;

			case EDITMENU+emClear:
				{
					ListView_DeleteAllItems(hList);
					ListView_SetItemCountEx(hList, 0, 0);
					gMessages.Clear();
					gApiCalls.Clear();
				}
				break;

			case EDITMENU+emCapture:
				{
					gCapture = !gCapture;
				}
				break;

			case EDITMENU+emFind:
				{
					if( GetFind(hWnd, &gFind) )
						SendMessage(hWnd, uMsg, EDITMENU+emFindNext, lParam);

				}
				break;

			case EDITMENU+emFindNext:
				{
					if( !gFind.size() )
					{
						SendMessage(hWnd, uMsg, EDITMENU+emFind, lParam);
						break;
					}

					int    size  = 65535;
					tchar* text  = new tchar[size];
					int    n     = ListView_GetItemCount(hList);
					int    b     = ListView_GetSelectionMark(hList);
					int    sc    = ListView_GetSelectedCount(hList);
					tchar* find  = new tchar[gFind.size() + 1];

					_tcscpy(find, gFind.c_str());
					_tcslwr(find);

					for( int i = b+1; i < n; i++ )
					{
						*text = _T('\0');
						ListView_GetItemText(hList, i, vmMsg-1, text, size);
						_tcslwr(text);

						if( _tcsstr(text, find) )
						{
							if( b != -1 && sc > 0 )
							{
								while( true )
								{
									sc--;
									ListView_SetItemState(hList, b, 0, LVIS_FOCUSED | LVIS_SELECTED);
									while( (b = ListView_GetNextItem(hList, b, LVIS_SELECTED)) == 0 && !sc )
										b =   0;
									if( b == -1 && !sc ) break;
								}
							}

							ListView_SetItemState    (hList, i, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
							ListView_EnsureVisible   (hList, i, FALSE);
							ListView_SetSelectionMark(hList, i);
							break;
						}
					}

					delete [] text;
				}
				break;

			case VIEWMENU+vmNbr:
			case VIEWMENU+vmTime:
			case VIEWMENU+vmPID:
			case VIEWMENU+vmTID:
			case VIEWMENU+vmMsg:
				{
					int c = cmd - VIEWMENU - 1;
					ToggleColView(GetMenu(hWnd), hList, cmd, c);
				}
				break;

			case VIEWMENU+vmAll:
				{
					for( size_t c = 0; c < SIZEOF(viewCols); c++ )
					{
						viewCols[c] = false;
						ToggleColView(GetMenu(hWnd), hList, VIEWMENU+c+1, c);
					}
				}
				break;

			case VIEWMENU+vmAPI:
				{
					gOnlyAPI    = !gOnlyAPI;
					size_t itms =  gOnlyAPI ? gApiCalls.Size() : gMessages.Size();
					ListView_SetItemCountEx(hList, itms, LVSICF_NOSCROLL);
				}
				break;

			case HELPMENU+hmAbout:
				{
					DialogBox(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_ABOUT), hWnd, AboutProc);
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR         pNMH  = (LPNMHDR)lParam;
			NMLVDISPINFO*   pDI   = (NMLVDISPINFO*)lParam;
			NMLVCUSTOMDRAW* pNMCD = (NMLVCUSTOMDRAW*)pNMH;
			bool            gdi   =  pNMH->code == LVN_GETDISPINFO;
//			bool            cd    =  pNMH->code == NM_CUSTOMDRAW;

//			if( !gdi &&  !cd ) break;
			if( !gdi ) break;
			if(  gdi && (pDI->item.mask & LVIF_TEXT) != LVIF_TEXT ) break;

			captInfo    ci;
			captInfosIt end, it;
			ci.item =   gdi ? pDI->item.iItem : pNMCD->nmcd.dwItemSpec;

			if( gOnlyAPI )
			{
				gApiCalls.Lock();
				end = gApiCalls.end();
				it  = gApiCalls.find(ci);
				gApiCalls.Unlock();
			}
			else
			{
				gMessages.Lock();
				end = gMessages.end();
				it  = gMessages.find(ci);
				gMessages.Unlock();
			}

			if( it == end ) break;

			if( gdi )
			{
				if( pDI->item.iSubItem >= 0 && pDI->item.iSubItem < gNCols )
					pDI->item.pszText   = (LPTSTR)it->txt[pDI->item.iSubItem].c_str();
			}
/*			else
			if( cd )
			{

				switch( pNMCD->nmcd.dwDrawStage )
				{
				case CDDS_PREPAINT:
					{
						return CDRF_NOTIFYITEMDRAW;
					}
					break;

				case CDDS_ITEMPOSTERASE:
				case CDDS_ITEMPREPAINT:
					{
						bool hih = (pNMCD->nmcd.uItemState & (CDIS_FOCUS | CDIS_SELECTED)) == (CDIS_FOCUS | CDIS_SELECTED);
						if(  hih )  break;

						captTID  ct;
						ct.tid = it->tid;

						gTIDs.Lock();
						captTIDsIt end = gTIDs.end();
						captTIDsIt it  = gTIDs.find(ct);
						size_t     nt  = gTIDs.size();
						gTIDs.Unlock();

						if( it != end )
						{
							static const int nr   = 2,      ng = 3,      nb = 3;
							static const int rs   = 256/nr, gs = 256/ng, bs = 256/nb;
							static const int nc   = nr*ng*nb;
							static bool      init = true;

							static COLORREF  colors[nc];

							if( init )
							{
								init  = false;
								int c = 0;

								for( int r = 0; r < nr; r++ )
								{
									for( int g = 0; g < nr; g++ )
									{
										for( int b = 0; b < nr; b++ )
										{
											colors[c++] = RGB(r*rs, g*gs, b*bs);
										}
									}
								}
							}

							pNMCD->clrText   = RGB(255, 255, 255);
							pNMCD->clrTextBk = colors[it->item % nc];

							return CDRF_NEWFONT;
						}
					}
					break;
				}
			}*/
		}
		break;

/*	case WM_ERASEBKGND:
		{
			RECT        rc;
			captInfo    ci;
			captInfosIt nfoEnd, nfoIt;
			HDC         hDC = wParam ? (HDC)wParam : GetDC(hWnd);

			GetClientRect(hWnd, &rc);

			ci.item = ListView_GetTopIndex(hList);

			if( ci.item < 0 )
			{
				HBRUSH   hBrush = CreateSolidBrush(0);
				FillRect(hDC, &rc, hBrush);
				DeleteObject(hBrush);
				return 1;
			}

			if( gOnlyAPI )
			{
				gApiCalls.Lock();
				nfoEnd = gApiCalls.end();
				nfoIt  = gApiCalls.find(ci);
				gApiCalls.Unlock();
			}
			else
			{
				gMessages.Lock();
				nfoEnd = gMessages.end();
				nfoIt  = gMessages.find(ci);
				gMessages.Unlock();
			}

			if( nfoIt == nfoEnd ) break;

			captTID  ct;
			ct.tid = nfoIt->tid;

			gTIDs.Lock();
			captTIDsIt tidEnd = gTIDs.end();
			captTIDsIt tidIt  = gTIDs.find(ct);
			size_t     tidCnt = gTIDs.size();
			gTIDs.Unlock();

			if( tidIt == tidEnd ) break;

			static const int nr   = 2,      ng = 3,      nb = 3;
			static const int rs   = 256/nr, gs = 256/ng, bs = 256/nb;
			static const int nc   = nr*ng*nb;
			static bool      init = true;

			static COLORREF  colors[nc];

			if( init )
			{
				init  = false;
				int c = 0;

				for( int r = 0; r < nr; r++ )
				{
					for( int g = 0; g < nr; g++ )
					{
						for( int b = 0; b < nr; b++ )
						{
							colors[c++] = RGB(r*rs, g*gs, b*bs);
						}
					}
				}
			}

			HBRUSH   hBrush = CreateSolidBrush(colors[tidIt->item % nc]);
			FillRect(hDC, &rc, hBrush);
			DeleteObject(hBrush);

			return 1;
		}
		break;

	case WM_DRAWITEM:
		{
			LPDRAWITEMSTRUCT pDI = (LPDRAWITEMSTRUCT)lParam;

			captInfo    ci;
			captInfosIt nfoEnd, nfoIt;
			ci.item =   pDI->itemID;

			if( gOnlyAPI )
			{
				gApiCalls.Lock();
				nfoEnd = gApiCalls.end();
				nfoIt  = gApiCalls.find(ci);
				gApiCalls.Unlock();
			}
			else
			{
				gMessages.Lock();
				nfoEnd = gMessages.end();
				nfoIt  = gMessages.find(ci);
				gMessages.Unlock();
			}

			if( nfoIt == nfoEnd ) break;

			captTID  ct;
			ct.tid = nfoIt->tid;

			gTIDs.Lock();
			captTIDsIt tidEnd = gTIDs.end();
			captTIDsIt tidIt  = gTIDs.find(ct);
			size_t     tidCnt = gTIDs.size();
			gTIDs.Unlock();

			if( tidIt == tidEnd ) break;

//			static const int nr   = 2,      ng = 3,      nb = 3;
//			static const int rs   = 256/nr, gs = 256/ng, bs = 256/nb;
//			static const int nc   = nr*ng*nb;
//			static bool      init = true;
//
//			static COLORREF  colors[nc];
//
//			if( init )
//			{
//				init  = false;
//				int c = 0;
//
//				for( int r = 0; r < nr; r++ )
//				{
//					for( int g = 0; g < nr; g++ )
//					{
//						for( int b = 0; b < nr; b++ )
//						{
//							colors[c++] = RGB(r*rs, g*gs, b*bs);
//						}
//					}
//				}
//			}

			bool hih = ((pDI->itemState & ODS_FOCUS) == ODS_FOCUS) || ((pDI->itemState & ODS_SELECTED) == ODS_SELECTED);

			int      bakMode;
			COLORREF txtColor, bakColor;

			if( hih )
			{
				txtColor = RGB(0,   0,   0);
//				bakColor = RGB(255, 255, 255);
				bakMode  = OPAQUE;
			}
			else
			{
				txtColor = RGB(255, 255, 255);
//				bakColor = colors[tidIt->item % nc];
				bakMode  = TRANSPARENT;
			}

			bakColor = RGB(255, 255, 255);

//			HBRUSH   hBrush  = CreateSolidBrush(bakColor);
			int      oldMode = SetBkMode(pDI->hDC, bakMode);
			COLORREF oldBack = SetBkColor(pDI->hDC, bakColor);
			COLORREF oldText = SetTextColor(pDI->hDC, txtColor);

//			FillRect(pDI->hDC, &pDI->rcItem, hBrush);
			DrawText(pDI->hDC, nfoIt->msg.c_str(), -1, &pDI->rcItem, DT_SINGLELINE | DT_VCENTER);

			if( hih )
				DrawFocusRect(pDI->hDC, &pDI->rcItem);

			SetTextColor(pDI->hDC, oldText);
			SetBkColor(pDI->hDC, oldBack);
			SetBkMode(pDI->hDC, oldMode);
//			DeleteObject(hBrush);
		}
		break;*/

	case WM_ERASEBKGND:
		{
			RECT   rc;
			HDC    hDC    = wParam ? (HDC)wParam : GetDC(hWnd);
			HBRUSH hBrush = CreateSolidBrush(0);

			GetClientRect(hWnd, &rc);
			FillRect(hDC, &rc, hBrush);
			DeleteObject(hBrush);

			return 1;
		}
		break;

	case WM_DRAWITEM:
		{
			LPDRAWITEMSTRUCT pDI = (LPDRAWITEMSTRUCT)lParam;

			captInfo    ci;
			captInfosIt nfoEnd, nfoIt;
			ci.item =   pDI->itemID;

			if( gOnlyAPI )
			{
				gApiCalls.Lock();
				nfoEnd = gApiCalls.end();
				nfoIt  = gApiCalls.find(ci);
				gApiCalls.Unlock();
			}
			else
			{
				gMessages.Lock();
				nfoEnd = gMessages.end();
				nfoIt  = gMessages.find(ci);
				gMessages.Unlock();
			}

			if( nfoIt == nfoEnd ) break;

			captTID  ct;
			ct.tid = nfoIt->tid;

			gTIDs.Lock();
			captTIDsIt tidEnd = gTIDs.end();
			captTIDsIt tidIt  = gTIDs.find(ct);
			size_t     tidCnt = gTIDs.size();
			gTIDs.Unlock();

			if( tidIt == tidEnd ) break;

			static const int nr   = 2,      ng = 3,      nb = 3;
			static const int rs   = 256/nr, gs = 256/ng, bs = 256/nb;
			static const int nc   = nr*ng*nb;
			static bool      init = true;

			static COLORREF  colors[nc];

			if( init )
			{
				init  = false;
				int c = 0;

				for( int r = 0; r < nr; r++ )
				{
					for( int g = 0; g < nr; g++ )
					{
						for( int b = 0; b < nr; b++ )
						{
							colors[c++] = RGB(r*rs, g*gs, b*bs);
						}
					}
				}
			}

			int      bakMode;
			COLORREF txtColor, bakColor;
			bool     focus =  (pDI->itemState & ODS_FOCUS)    == ODS_FOCUS;
			bool     high  =  (pDI->itemState & ODS_SELECTED) == ODS_SELECTED;


			if( high || focus )
			{
				txtColor = RGB(0,   0,   0);
				bakColor = RGB(255, 255, 255);
				bakMode  = OPAQUE;
			}
			else
			{
				txtColor = RGB(255, 255, 255);
				bakColor = colors[tidIt->item % nc];
				bakMode  = TRANSPARENT;
			}

			HBRUSH   hBrush  = CreateSolidBrush(bakColor);
			int      oldMode = SetBkMode(pDI->hDC, bakMode);
			COLORREF oldBack = SetBkColor(pDI->hDC, bakColor);
			COLORREF oldText = SetTextColor(pDI->hDC, txtColor);

			FillRect(pDI->hDC, &pDI->rcItem, hBrush);
			DrawText(pDI->hDC, nfoIt->msg.c_str(), -1, &pDI->rcItem, DT_SINGLELINE | DT_VCENTER);

			if( focus )
				DrawFocusRect(pDI->hDC, &pDI->rcItem);

			SetTextColor(pDI->hDC, oldText);
			SetBkColor(pDI->hDC, oldBack);
			SetBkMode(pDI->hDC, oldMode);
			DeleteObject(hBrush);
		}
		break;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CaptureAdd(ctstring& lstStr, DWORD pid, float tim)
{
	if( !gCapture )                return;
	if( lstStr.size() <=  25 )     return;
	if( lstStr[8]     != _T('-') ) return;
	if( lstStr[17]    != _T('(') ) return;
	if( lstStr[23]    != _T(')') ) return;
	if( lstStr[24]    != _T('=') ) return;

	tstring str   =   lstStr;
	LPCTSTR msg   =   str.c_str();
	tchar             slin[6], sstm[16], spid[9], stid[9];
	LPCTSTR txt[] = { slin,    sstm,     spid,    stid,    msg+25 };
	size_t  msgs  =   gMessages.Size();
	float   dt    =   0.0f;

	if( msgs == 0 )
	{
		if( tim  >= 0.0f )
			dt    = tim;
		else
		{
			LARGE_INTEGER mt;
			QueryPerformanceCounter(&mt);
			fTime = mt.QuadPart;
		}
	}
	else
	{
		if( tim >=  0.0f )
			dt   =  tim;
		else
		{
			LARGE_INTEGER mt;
			QueryPerformanceCounter(&mt);
			dt   = (float)((double)(mt.QuadPart - fTime)/pff);
		}
	}

	int    loc =  str.size() - 1;
	while( loc > -1 && str[loc] < _T(' ') )
	{
		str[loc] = _T('\0');
		loc--;
	}

	_tcsncpy  (spid, msg,    8); spid[8] = 0;
	_tcsncpy  (stid, msg+9,  8); stid[8] = 0;
	_tcsncpy  (slin, msg+18, 5); slin[5] = 0;
	_sntprintf(sstm, SIZEOF(sstm), _T("%f"),   dt);

	captInfo    ci;
	ci.item   = msgs;
//	ci.time   = mt.QuadPart;
	ci.pid    = pid;
	ci.tid    = _tcstoul(stid, 0, 10);
	ci.msg    = str;
	ci.txt[0] = txt[0];
	ci.txt[1] = txt[1];
	ci.txt[2] = txt[2];
	ci.txt[3] = txt[3];
	ci.txt[4] = txt[4];

	if( *txt[4] && *txt[4] != _T(' ') && *txt[4] != _T('*') )
	{
		size_t n = ci.item;
		ci.item  = gApiCalls.Size();
		gApiCalls.Insert(ci);
		ci.item  = n;
	}

	gMessages.Insert(ci);

	captTID   ct;
	ct.item = gTIDs.size();
	ct.tid  = ci.tid;

	gTIDs.Insert(ct);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// The basis for "talking" with the OutputDebugString api function was taken
// from the MSDN article on DBMON, "A simple program to print strings passed
// to OutputDebugString when the app printing the strings is not being
// debugged", by Kent Forschmiedt (kentf) 30-Sep-1994, Copyright (c) 1990
// Microsoft Corporation.

// ----------------------------------------------------------------------------
DWORD WINAPI CaptureThread(LPVOID lParam)
{
	hList = (HWND)lParam;

	SECURITY_ATTRIBUTES sa;
	SECURITY_DESCRIPTOR sd;
	tchar               err[1024];
	HANDLE              hBuffReady, hDataReady, hFile;
	LPVOID              pMap;

	sa.nLength              = sizeof(SECURITY_ATTRIBUTES);
	sa.bInheritHandle       = TRUE;
	sa.lpSecurityDescriptor = &sd;

	if( !InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION) )
	{
		_sntprintf(err, SIZEOF(err), _T("Unable to InitializeSecurityDescriptor, error: %d\n"), GetLastError());
		ListErr   (err);
		return     0;
	}

	if( !SetSecurityDescriptorDacl(&sd, TRUE, (PACL)NULL, FALSE) )
	{
		_sntprintf(err, SIZEOF(err), _T("Unable to SetSecurityDescriptorDacl, error: %d\n"), GetLastError());
		ListErr   (err);
		return     0;
	}

	if( !(hBuffReady = CreateEvent(&sa, FALSE, FALSE, _T("DBWIN_BUFFER_READY"))) )
	{
		_sntprintf(err, SIZEOF(err), _T("Unable to create synchronization object, error: %d\n"), GetLastError());
		ListErr   (err);
		return     0;
	}

	if( GetLastError() == ERROR_ALREADY_EXISTS )
	{
		_sntprintf(err, SIZEOF(err), _T("An OutputDebugString capturer is already running\n"));
		ListErr   (err);
		return     0;
	}

	if( !(hDataReady = CreateEvent(&sa, FALSE, FALSE, _T("DBWIN_DATA_READY"))) )
	{
		_sntprintf(err, SIZEOF(err), _T("Unable to create synchronization object, error: %d\n"), GetLastError());
		ListErr   (err);
		return     0;
	}

	if( !(hFile = CreateFileMapping((HANDLE)-1, &sa, PAGE_READWRITE, 0, 4096, _T("DBWIN_BUFFER"))) )
	{
		_sntprintf(err, SIZEOF(err), _T("Unable to create file mapping object, error: %d\n"), GetLastError());
		ListErr   (err);
		return     0;
	}

	if( !(pMap = MapViewOfFile(hFile, FILE_MAP_READ, 0, 0, 512)) )
	{
		_sntprintf(err, SIZEOF(err), _T("Unable to map shared memory, error: %d\n"), GetLastError());
		ListErr   (err);
		return     0;
	}

	tstring lstStr,  tmpStr;
	LPSTR   msgStr = (LPSTR)  pMap + sizeof(DWORD);
	LPDWORD msgPID = (LPDWORD)pMap;
	DWORD   prvPID = 0xffffffff, newPID, wait;

	LARGE_INTEGER pf;
	QueryPerformanceFrequency(&pf);
	pff = (double)pf.QuadPart;

	SetEvent(hBuffReady);

	while( (wait =  WaitForSingleObject(hDataReady, 100)) != WAIT_ABANDONED )
	{
		if( wait == WAIT_OBJECT_0 )
		{
			#ifdef _UNICODE
//			tmpStr = msgStr;
			#else
			tmpStr = msgStr;
			#endif

			newPID = *msgPID;

			SetEvent(hBuffReady);

			if( newPID != prvPID )
			{
				if( lstStr.size() )
				{
					CaptureAdd(lstStr, prvPID);
					lstStr = _T("");
				}

				prvPID = newPID;
			}

			lstStr += tmpStr;

			if( lstStr.size() && lstStr[lstStr.size()-1] == _T('\n') )
			{
				CaptureAdd(lstStr, newPID);
				lstStr = _T("");
				prvPID = newPID;
			}
		}
		else // timed out - time to print some new messages, if any
		{
			int msize  = gOnlyAPI ? gApiCalls.Size() : gMessages.Size();
			int lsize  = ListView_GetItemCount(hList);
			if( lsize != msize )
				ListView_SetItemCountEx(hList, msize, LVSICF_NOINVALIDATEALL | LVSICF_NOSCROLL);
		}
	}

	_sntprintf(err, SIZEOF(err), _T("Wait failed, error: %d\n"), GetLastError());
	ListErr   (err);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsNTBased()
{
	OSVERSIONINFO vi = { sizeof(vi), 0, 0, 0, 0, 0 };
	GetVersionEx(&vi);
	return (vi.dwPlatformId == VER_PLATFORM_WIN32_NT) ||
		   (vi.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS && vi.dwMajorVersion >= 5);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int ErrorMsg(LPCTSTR file)
{
	LPTSTR  buf;
	DWORD   err = GetLastError();
	tstring msg = _T("Received the following system error");

	if( file )
	{
		msg += _T(" while processing \"");
		msg += file;
		msg += _T("\"");
	}

	msg += _T(":\n\n");

	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				  NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&buf, 0, NULL);

	msg += buf;

	MessageBox(NULL, msg.c_str(), _T("LockDir - Error"), MB_OK | MB_ICONINFORMATION);

	LocalFree(buf);
	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring GetDlgCtlText(HWND hDlg, int ctlID)
{
	int     size = GetWindowTextLength(GetDlgItem(hDlg, ctlID));
	tchar*  text = new tchar[size+2];
	tstring str;

	if( GetDlgItemText(hDlg, ctlID, text, size+1) ) str = text;
	delete [] text;

	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
/*
This Crypt routine uses an algorithm created by Rodney Thayer. This algorithm
can use keys of various sizes. With a 40-bit key (5 characters) it can be
freely exported from the U.S. The cipher is considered robust with 128 bits of
key material but can use up to 2048 bits. It is compatible with RSA’s RC4
algorithm.
*/

#define KEYSIZE 256

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void rc4Crypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen)
{
	if( !buf || buflen < 1 || !buf || buflen < 1 ) return;

	uchar  sbox1[KEYSIZE+1], sbox2[KEYSIZE+1], tbox;
	int    i, j, x;

	uchar* b = (uchar*)buf;
	uchar* p = (uchar*)pwd;
	int    l =  pwdlen;

	sbox1[KEYSIZE] = sbox2[KEYSIZE] = 0;

	for( i = 0; i < KEYSIZE; i++ )
	{
		sbox1[i] = i;  // initialize sbox1
		sbox2[i] = *p; // initialize sbox2 with key (as many times as necessary)

		p++; l--;

		if( l <= 0 )
		{
			l  = pwdlen;
			p  = (uchar*)pwd;
		}
	}

	// scramble sbox1 with sbox2

	for( i = j = 0; i < KEYSIZE; i++ )
	{
		j    = (j + (ulong)sbox1[i] + (ulong)sbox2[i]) % KEYSIZE;
		tbox =  sbox1[i]; sbox1[i] = sbox1[j]; sbox1[j] = tbox;
	}

	// a temporary but very, very, bad kludge - but it works
	// position the algorithm's variables up to the file position

	for( x = i = j = 0; x < filpos; x++ )
	{
		i = (i + 1)               % KEYSIZE;
		j = (j + (ulong)sbox1[i]) % KEYSIZE;

		// scramble sbox1 further so the encryption only repeats after large intervals

		tbox = sbox1[i]; sbox1[i] = sbox1[j]; sbox1[j] = tbox;
	}

	// finally, scramble the data

	for( x = 0; x < buflen; x++ )
	{
		i = (i + 1)               % KEYSIZE;
		j = (j + (ulong)sbox1[i]) % KEYSIZE;

		// scramble sbox1 further so the encryption only repeats after large intervals

		tbox  = sbox1[i]; sbox1[i] = sbox1[j]; sbox1[j] = tbox;

		b[x] ^= sbox1[((ulong)sbox1[i] + (ulong)sbox1[j]) % KEYSIZE];
	}
}

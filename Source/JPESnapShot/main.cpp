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
#include "frameWork.h"
#include "resource.h"
#include "regFile.h"
#include "regSnap.h"
#include "wfsSnap.h"
#include "system.h"

#include <commctrl.h>
#include <afxres.h>
#include <ctype.h>

#define  USERICHEDIT
#define  WNDTITLE _T("JPE SnapShot")
#define  UNTITLED _T("Untitled")
#define  IDC_EDIT 32000

#ifdef   USERICHEDIT
#include <richedit.h>
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static LRES    MainProc (HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
static BCAL    AboutProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
static ICAL    EditWBProc(LPTSTR text, int pos, int len, int action);

static HFONT   LoadData(HWND hWnd, HWND hEdit);

static bool    FindNext(LPCTSTR str,   HWND hWnd, HWND  hEdit, HWND hFind, UINT flags, bool prompt=true);
static tstring EditLine(HWND    hEdit, int  line, long* pChr=NULL);
static void    EditFile(LPCTSTR file,  HWND hWnd, HWND  hEdit, bool onlyJPE);
static void    SaveFile(LPCTSTR file,             HWND  hEdit, bool onlyJPE);

static bool    gRegOwnMem = false;
static HWND    ghFind     = NULL;
static RegFile gReg;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#elif _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPTSTR cmdLine, int cmdShow)
#endif
{
	#pragma comment(lib, "comctl32")
	#pragma comment(lib, "comdlg32")
	#pragma comment(lib, "shell32")

	InitCommonControls();

#ifdef USERICHEDIT
	LoadLibrary(_T("riched20.dll"));
#endif

	HICON      hIcon   = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_MAIN), IMAGE_ICON, 32, 32, LR_DEFAULTCOLOR);
	HICON      hIconSm = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_MAIN), IMAGE_ICON, 16, 16, LR_DEFAULTCOLOR);
	HCURSOR    hCursor = LoadCursor(NULL, IDC_ARROW);
	HBRUSH     hBrush  = NULL;
	HMENU      hMenu   = LoadMenu(hInstance, MAKEINTRESOURCE(IDR_MENU));
	HACCEL     hAccel  = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDR_ACCELERATOR));
	WNDCLASSEX wce     = { sizeof(wce), CS_DBLCLKS, MainProc, 0, 0, hInstance, hIcon, hCursor, hBrush, NULL, WNDTITLE _T("WndClass"), hIconSm };

	RegisterClassEx(&wce);

	int  sw   = GetSystemMetrics(SM_CXSCREEN);
	int  sh   = GetSystemMetrics(SM_CYSCREEN);
	int  ww   = 640;
	int  wh   = 480;
	int  wx   = (sw-ww)/2;
	int  wy   = (sh-wh)/2;
	HWND hWnd = CreateWindowEx(0, wce.lpszClassName, WNDTITLE, WS_TILEDWINDOW | WS_VISIBLE, wx, wy, ww, wh, NULL, hMenu, hInstance, cmdLine);
	MSG  msg;

	if( hWnd )
	{
		RegSnapshot(NULL, 0, gRegOwnMem);
		WFSSnapshot(NULL, 0);

		while( GetMessage(&msg, NULL, 0, 0) )
		{
			if( ghFind && IsWindow(ghFind) && IsDialogMessage(ghFind, &msg) )
				;
			else
			{
				if( !TranslateAccelerator(hWnd, hAccel, &msg) )
				{
					TranslateMessage(&msg);
					DispatchMessage (&msg);
				}
			}
		}
	}

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static LRESULT CALLBACK MainProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND        hEdit          = NULL;
	static HFONT       hFont          = NULL;
	static TCHAR       gFind   [1024] = _T("");
	static TCHAR       gReplace[1024] = _T("");
	static FINDREPLACE gFR            = { sizeof(gFR), NULL, NULL, FR_FINDNEXT | FR_DOWN, gFind, gReplace, SIZEOF(gFind), SIZEOF(gReplace), 0, NULL, NULL };
	static UINT        gFindMsg       = 0;
	static bool        gOnlyJPE       = false;
	static bool        gChanged       = false;
	static BYTE        snapMode       = 0;
	static tstring     file;

	switch( uMsg )
	{
	case WM_CREATE:
		{
			RECT cr, dr;
			GetClientRect(hWnd, &cr);
			GetWindowRect(hWnd, &dr);

			gFR.hInstance = GetModuleHandle(NULL);
			gFR.hwndOwner = hWnd;
			gFindMsg      = RegisterWindowMessage(FINDMSGSTRING);

			#ifdef USERICHEDIT
			#define CTLCLASS RICHEDIT_CLASS
			#else
			#define CTLCLASS _T("EDIT")
			#endif

			hEdit = CreateWindowEx(WS_EX_CLIENTEDGE, CTLCLASS, _T(""),
								   WS_CHILD | WS_HSCROLL | WS_VSCROLL | WS_VISIBLE |
								   ES_AUTOHSCROLL | ES_AUTOVSCROLL | ES_DISABLENOSCROLL | ES_LEFT | ES_MULTILINE | ES_NOHIDESEL | ES_NOOLEDRAGDROP | ES_WANTRETURN,
								   0, 0, cr.right, cr.bottom, hWnd, (HMENU)IDC_EDIT, GetModuleHandle(NULL), 0);

			SendMessage(hEdit, EM_FMTLINES,         FALSE,         0);
			SendMessage(hEdit, EM_LIMITTEXT,        0,             0);
			SendMessage(hEdit, WM_SETFONT,         (WPARAM)GetStockObject(DEFAULT_GUI_FONT), FALSE);
			SendMessage(hEdit, EM_SETLIMITTEXT,     0,             0); // set to max allowed
//			SendMessage(hEdit, EM_SETWORDBREAKPROC, 0,            (LPARAM)EditWBProc);
#ifdef USERICHEDIT
			SendMessage(hEdit, EM_AUTOURLDETECT,    FALSE,         0);
			SendMessage(hEdit, EM_EXLIMITTEXT,      0,             0xFFFFFFFF);
//			SendMessage(hEdit, EM_SETOPTIONS,       ECOOP_OR,      ECO_AUTOWORDSELECTION);
//			SendMessage(hEdit, EM_SETTEXTMODE,      TM_PLAINTEXT,  0);
			SendMessage(hEdit, EM_SETEVENTMASK,     0, ENM_DROPFILES);
#endif
			SetFocus(hEdit);
			DragAcceptFiles(hEdit, TRUE);

			hFont = LoadData(hWnd, hEdit);

			LPCREATESTRUCT pCS = (LPCREATESTRUCT)lParam;

			if( pCS->lpCreateParams )
			{
				tstring nfile = (LPCTSTR)pCS->lpCreateParams;

				if( nfile.size() )
				{
					if( nfile[0] == _T('\"') )
						nfile    =  nfile.substr(1, nfile.size()-2);

					TCHAR  fpath[MAX_PATH], *fpart;
					GetFullPathName(nfile.c_str(), SIZEOF(fpath), fpath, &fpart);
					file = fpath;
				}
			}

			PostMessage(hWnd, WM_APP, 0, 0);
			ResetMemUsage();
		}
		break;

	case WM_DESTROY:
		{
			if( hFont )
				DeleteObject(hFont);

			DragAcceptFiles(hEdit, FALSE);
			PostQuitMessage(0);
		}
		break;

	case WM_INITMENUPOPUP:
		{
			HMENU hMenu    =   GetMenu(hWnd);
//			bool  canSave  =   file.size() && GetWindowTextLength(hEdit)  >  0;
			bool  canSave  =   file.size()                                >  0;
			bool  canUndo  =   SendMessage(hEdit, EM_CANUNDO,       0, 0) == TRUE;
#ifdef USERICHEDIT
			CHARRANGE cr;      SendMessage(hEdit, EM_EXGETSEL,      0, (LPARAM)&cr);
			bool  hasSlct  =   cr.cpMin                                   != cr.cpMax;
#else
			DWORD selPoss  =   SendMessage(hEdit, EM_GETSEL,        0, 0);
			bool  hasSlct  =   LOWORD(selPoss)                            != HIWORD(selPoss);
#endif
			bool  hasPaste =   IsClipboardFormatAvailable(CF_TEXT)        == TRUE;
			bool  hasText  =   SendMessage(hEdit, WM_GETTEXTLENGTH, 0, 0) >  0;

			UINT  id    [] = { ID_FILE_SAVE, ID_EDIT_UNDO, ID_EDIT_CUT, ID_EDIT_COPY, ID_EDIT_PASTE, ID_EDIT_DELETE, ID_EDIT_FIND, ID_EDIT_FIND_NEXT, ID_EDIT_REPLACE, ID_EDIT_SELECT_ALL, ID_SNAP_FIRST, ID_SNAP_SECOND, ID_SNAP_COMPARE, ID_SNAP_CLEAR, ID_SNAP_CLEAR2ND };
			bool  enable[] = { canSave,      canUndo,      hasSlct,     hasSlct,      hasPaste,      hasSlct,        hasText,      hasText,           hasText,         hasText,            snapMode == 0, snapMode == 1,  snapMode == 2,   snapMode != 0, snapMode == 2    };

			for( size_t i  = 0; i < SIZEOF(id); i++ )
			{
				EnableMenuItem(hMenu, id[i], MF_BYCOMMAND |
											(enable[i] ? MF_ENABLED : MF_GRAYED));
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			switch( pNMH->code )
			{
			case EN_DROPFILES:
				{
					if( pNMH->hwndFrom == hEdit )
					{
						TCHAR        path[MAX_PATH] = _T("");
						ENDROPFILES* pDF = (ENDROPFILES*)lParam;
						UINT         nDF =  DragQueryFile((HDROP)pDF->hDrop, 0xFFFFFFFF, NULL, 0);

						if( nDF == 1 )
							DragQueryFile((HDROP)pDF->hDrop, 0, path, SIZEOF(path));

						DragFinish((HDROP)pDF->hDrop);
						SetForegroundWindow(hWnd);

						if( *path )
						{
							file = path;
							PostMessage(hWnd, WM_APP, 0, 0);
						}
						else
						if( nDF > 1 )
						{
							MessageBox(hWnd, WNDTITLE _T(" does not support multi-file editing."), WNDTITLE, MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
						}
					}
				}
				break;
			}
		}
		break;

	case WM_COMMAND:
		{
			if( (HWND)lParam == hEdit )
			{
				switch( HIWORD(wParam) )
				{
				case EN_UPDATE:
					{
						bool chgd  = SendMessage(hEdit, EM_CANUNDO, 0, 0) == TRUE;
						if(  chgd != gChanged )
						{
							tstring    title = file.size() ? file : UNTITLED;
							if( chgd ) title = _T("< ") + title + _T(" >");
							title           += _T(" - ") WNDTITLE;

							SetWindowText(hWnd, title.c_str());
							gChanged = chgd;
						}
					}
					break;
				}
			}

#ifdef USERICHEDIT
			if( (HWND)lParam == hEdit )
			{
				switch( HIWORD(wParam) )
				{
				case EN_UPDATE:
					{
						static bool updating = false;
						if( updating ) break;

						CHARRANGE cr;
						                 SendMessage(hEdit, EM_EXGETSEL,       0, (LPARAM)&cr);
						int       i    = SendMessage(hEdit, EM_EXLINEFROMCHAR, 0, cr.cpMin);
						tstring   line = EditLine(hEdit, i);
						int       len  = line.size();

						if( len == 0 && cr.cpMin ) // newline from a key line?
						{
							cr.cpMin  -= 1;
							i          = SendMessage(hEdit, EM_EXLINEFROMCHAR, 0, cr.cpMin);
							line       = EditLine(hEdit, i) + _T("d");
							len        = line.size();
							cr.cpMin  += 1;
						}

						if( len > 2 && line[0] == _T('[') && line[len-2] == _T(']') )
						{
							CHARFORMAT cf = { sizeof(cf), 0, 0, 0, 0, 0, 0, 0, 0 };

							SendMessage(hEdit, EM_GETCHARFORMAT, 0,             (LPARAM)&cf);

							cf.dwMask    |=   CFM_BOLD;
							cf.dwEffects &= ~(CFE_BOLD);
							cr.cpMin     -= 1;

							updating      = true;

							SendMessage(hEdit, EM_SETUNDOLIMIT,  0,              0);
							SendMessage(hEdit, EM_EXSETSEL,      0,             (LPARAM)&cr);
							SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

							cr.cpMin     += 1;

							SendMessage(hEdit, EM_EXSETSEL,      0,             (LPARAM)&cr);
							SendMessage(hEdit, EM_SETUNDOLIMIT,  100,            0);

							updating      = false;
						}
					}
					break;
				}
				break;
			}
#endif
			if( HIWORD(wParam) != BN_CLICKED &&
				HIWORD(wParam) != 1          &&
				HIWORD(wParam) != 0 )
				break;

			switch( LOWORD(wParam) )
			{
			case ID_FILE_NEW:
				{
					file = _T("");
					PostMessage(hWnd, WM_APP, 0, 0);
				}
				break;

			case ID_FILE_OPEN:
				{
					LPCTSTR eIDs[] = { _T("JauntePE .regs"), _T("All Files") };
					LPCTSTR exes[] = { _T("reg"),            _T("*") };
					tstring init   =   _T("");
					tstring name   =   _T("");
					tstring nfile  =   GetOpenFile(hWnd, eIDs, exes, SIZEOF(exes), _T("Open a JPE .reg file"), false, init, name, false);

					if( nfile.size() )
					{
						file = nfile;
						PostMessage(hWnd, WM_APP, 0, 0);
					}
				}
				break;

			case ID_FILE_SAVE:
				{
					SaveFile(file.c_str(), hEdit, gOnlyJPE);
					ResetMemUsage();
				}
				break;

			case ID_FILE_EXIT:
				{
					PostMessage(hWnd, WM_CLOSE, 0, 0);
				}
				break;

			case ID_EDIT_UNDO:
			case ID_EDIT_CUT:
			case ID_EDIT_COPY:
			case ID_EDIT_PASTE:
			case ID_EDIT_DELETE:
				{
					UINT eMsg = 0;

					switch( LOWORD(wParam) )
					{
					case ID_EDIT_UNDO:   eMsg = EM_UNDO;  break;
					case ID_EDIT_CUT:    eMsg = WM_CUT;   break;
					case ID_EDIT_COPY:   eMsg = WM_COPY;  break;
					case ID_EDIT_PASTE:  eMsg = WM_PASTE; break;
					case ID_EDIT_DELETE: eMsg = WM_CLEAR; break;
					}

					if( eMsg )
						SendMessage(hEdit, eMsg, 0, 0);

//					ResetMemUsage();
				}
				break;

			case ID_EDIT_SELECT_ALL:
				{
					SendMessage(hEdit, EM_SETSEL, 0, -1);
				}
				break;

			case ID_EDIT_FIND:
				{
					int bpos = 0, epos = 0;

					#ifdef USERICHEDIT
					CHARRANGE cr;   SendMessage(hEdit, EM_EXGETSEL, 0, (LPARAM)&cr);
					bpos          = cr.cpMin;
					epos          = cr.cpMax;
					#else
					DWORD selPoss = SendMessage(hEdit, EM_GETSEL,   0, 0);
					bpos          = LOWORD(selPoss);
					epos          = HIWORD(selPoss);
					#endif

					TCHAR* buf = new TCHAR[epos-bpos+1];
					*buf       = _T('\0');

					SendMessage(hEdit, EM_GETSELTEXT, 0, (LPARAM)buf);
					_tcscpy(gFind, buf);

					delete [] buf;

					ghFind = FindText(&gFR);
				}
				break;

			case ID_EDIT_FIND_NEXT:
				{
					if( *gFind )
						FindNext(gFind, hWnd, hEdit, NULL, gFR.Flags);
					else
						SendMessage(hWnd, WM_COMMAND, ID_EDIT_FIND, 0);
				}
				break;

			case ID_EDIT_REPLACE:
				{
					ghFind = ReplaceText(&gFR);
				}
				break;

			case ID_SNAP_FIRST:
			case ID_SNAP_SECOND:
			case ID_SNAP_COMPARE:
			case ID_SNAP_CLEAR:
			case ID_SNAP_CLEAR2ND:
				{
					snapMode = LOWORD(wParam) - ID_SNAP_FIRST + 1;

					SetWindowText (hEdit, _T(""));
					InvalidateRect(hEdit, NULL, TRUE);
					UpdateWindow  (hEdit);
					HCURSOR hCurs = SetCursor(LoadCursor(NULL, IDC_WAIT));
					wstring rshot = RegSnapshot(hEdit, snapMode, gRegOwnMem);
					wstring wshot = WFSSnapshot(hEdit, snapMode);
					astring ashot = WCharToChar(rshot.c_str()) + WCharToChar(wshot.c_str());
					SetWindowTextA(hEdit, ashot.c_str());
					SetCursor     (hCurs);

					if( snapMode == 5 )
						snapMode =  1;

					if( snapMode >  2 )
					{
						snapMode =  0;
						ResetMemUsage ();
					}
				}
				break;

			case ID_HELP_ABOUT:
				{
					DialogBox(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_ABOUT), hWnd, AboutProc);
//					ResetMemUsage();
				}
				break;
			}
		}
		break;

	case WM_CONTEXTMENU:
		{
			TrackPopupMenu(GetSubMenu(GetMenu(hWnd), 1), 0, LOWORD(lParam), HIWORD(lParam), 0, hWnd, NULL);
		}
		break;

	case WM_SETFOCUS:
		{
			SetFocus(hEdit);
		}
		break;

	case WM_SIZE:
		{
			if( wParam == SIZE_MAXIMIZED || wParam == SIZE_RESTORED )
			{
				SetWindowPos(hEdit, NULL, 0, 0, LOWORD(lParam), HIWORD(lParam), SWP_NOMOVE | SWP_NOZORDER);
//				ResetMemUsage();
			}
		}
		break;

	case WM_APP:
		{
			EditFile(file.c_str(), hWnd, hEdit, gOnlyJPE);
			gChanged = false;
			ResetMemUsage();
		}
		break;

	default:
		{
			if( gFindMsg && (uMsg == gFindMsg) )
			{
				LPFINDREPLACE pFR = (LPFINDREPLACE)lParam;
				int           sel =  0;

				sel = (pFR->Flags & FR_FINDNEXT)   == FR_FINDNEXT   ? 1 : sel;
				sel = (pFR->Flags & FR_REPLACE)    == FR_REPLACE    ? 2 : sel;
				sel = (pFR->Flags & FR_REPLACEALL) == FR_REPLACEALL ? 3 : sel;

				switch( sel )
				{
				case 1:
					{
						FindNext(gFind, hWnd, hEdit, ghFind, pFR->Flags);
					}
					break;

				case 2:
					{
						CHARRANGE cr;
						SendMessage(hEdit, EM_EXGETSEL,   0,    (LPARAM)&cr);
						if( cr.cpMin != cr.cpMax )
						SendMessage(hEdit, EM_REPLACESEL, TRUE, (LPARAM)gReplace);
						FindNext(gFind, hWnd, hEdit, ghFind, pFR->Flags);
					}
					break;

				case 3:
					{
						SendMessage(hEdit, EM_SETSEL, 0, 0);

						while( FindNext(gFind, hWnd, hEdit, ghFind, pFR->Flags, false) )
						{
							SendMessage(hEdit, EM_REPLACESEL, TRUE, (LPARAM)gReplace);
						}

						SendMessage(hEdit, EM_SETSEL, 0, 0);
					}
					break;
				}

//				ResetMemUsage();
			}
		}
		break;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static BOOL CALLBACK AboutProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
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
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static int CALLBACK EditWBProc(LPTSTR text, int pos, int len, int code)
{
	switch( code )
	{
	case WB_CLASSIFY:    pos = 0;    break; // treat every char as the same
	case WB_ISDELIMITER: pos = TRUE; break; // can break at every char
	}

	return pos;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool isdelim(TCHAR chr)
{
	return (_istspace(chr) || _istpunct(chr) || _istcntrl(chr)) &&
		   (chr != _T('_') && chr != _T('@') && chr != _T('!'));
}

int isclass(TCHAR chr)
{
	return isdelim(chr) ? (_istcntrl(chr) ? 0 : 1) : 2;
}

// ----------------------------------------------------------------------------
static int CALLBACK EditWBProc(LPTSTR text, int pos, int len, int code)
{
	int   ret;
	bool  beg, cur;

#if defined USERICHEDIT && !defined _UNICODE
	len        /= 2;
	WCHAR*  wcs = new WCHAR[len+1];
	memcpy (wcs, text, len*sizeof(WCHAR));
	wcs[len]    = L'\0';
	tstring txt = WCharToChar(wcs);
	delete  []  wcs;
#else
	CHAR*  acs = new CHAR[len+1];
	memcpy (acs, text, len*sizeof(CHAR));
	acs[len]    = '\0';
	tstring txt = CharToWChar(acs);
	delete  []  acs;
#endif

#ifdef _DEBUG
	LPCTSTR str = _T("unknown");
	switch( code )
	{
	case WB_CLASSIFY:      str = _T("classify");        break;
	case WB_ISDELIMITER:   str = _T("is delimiter");    break;
	case WB_LEFT:          str = _T("left");            break;
	case WB_LEFTBREAK:     str = _T("left break");      break;
	case WB_MOVEWORDLEFT:  str = _T("move word left");  break;
	case WB_RIGHT:         str = _T("right");           break;
	case WB_RIGHTBREAK:    str = _T("right break");     break;
	case WB_MOVEWORDRIGHT: str = _T("move word right"); break;
	}

	TCHAR      msg[1024];
	_sntprintf(msg, SIZEOF(msg), _T("EditWBProc: txt=\"%s\", pos=%d, len=%d, code=%s\n"), txt.c_str(), pos, len, str);
	OutputDebugString(msg);
#endif

	switch( code )
	{
	case WB_CLASSIFY:
		{
			ret = isclass(txt[pos]);
		}
		break;

	case WB_ISDELIMITER:
		{
//			ret = TRUE;
			ret = isdelim(txt[pos]) ? TRUE : FALSE;
		}
		break;

	case WB_LEFT:
	case WB_RIGHT:
	case WB_LEFTBREAK:
	case WB_RIGHTBREAK:

	case WB_MOVEWORDLEFT:
        {
			ret = pos - 1;
			beg = isdelim(txt[ret]);

			while( --ret > -1 )
			{
				cur = isdelim(txt[ret]);
				if( cur != beg ) { ret++; break; }
			}
		}
		break;

	case WB_MOVEWORDRIGHT:
		{
			ret = pos;
			beg = isdelim(txt[ret]);

			while( ++ret < len )
			{
				cur = isdelim(txt[ret]);
				if( cur != beg ) { break; }
			}
		}
		break;
	}

#ifdef _DEBUG
	_sntprintf(msg, SIZEOF(msg), _T("            len=%d, ret=%d\n"), len, ret);
	OutputDebugString(msg);
#endif

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static HFONT LoadData(HWND hWnd, HWND hEdit)
{
	#pragma comment(lib, "advapi32")

	HKEY  hKey  = NULL;
	HFONT hFont = NULL;

	RegOpenKey(HKEY_CURRENT_USER, _T("Software\\Microsoft\\Notepad"), &hKey);

	if( hKey )
	{
		DWORD   sz;
		TCHAR   fn[1024];
		LPCTSTR ns[] =
		{
			_T("iWindowPosX"),     _T("iWindowPosY"),
			_T("iWindowPosDX"),    _T("iWindowPosDY"),
			_T("iPointSize"),      _T("lfEscapement"), _T("lfOrientation"),
			_T("lfWeight"),        _T("lfItalic"),     _T("lfUnderline"),
			_T("lfStrikeOut"),     _T("lfCharSet"),    _T("lfOutPrecision"),
			_T("lfClipPrecision"), _T("lfQuality"),    _T("lfPitchAndFamily")
		};
		int vs[SIZEOF(ns)];

		for( size_t v = 0; v < SIZEOF(ns); v++ )
		{
			sz = sizeof(int);
			RegQueryValueEx(hKey, ns[v], NULL, NULL, (LPBYTE)&vs[v], &sz);
		}

		sz = SIZEOF(fn);
		RegQueryValueEx(hKey, _T("lfFaceName"), NULL, NULL, (LPBYTE)fn, &sz);

		HDC   hDC =  GetDC(hWnd);
		int   fh  = -MulDiv(vs[4]/10, GetDeviceCaps(hDC, LOGPIXELSY), 72);
		hFont     =  CreateFont(fh, 0, vs[5], vs[6], vs[7], vs[8], vs[9], vs[10], vs[11], vs[12], vs[13], vs[14], vs[15], fn);

		SetWindowPos(hWnd, NULL, vs[0], vs[1], vs[2], vs[3], SWP_NOZORDER);
		SendMessage(hEdit, WM_SETFONT, (WPARAM)hFont, FALSE);
		ReleaseDC(hWnd, hDC);
		RegCloseKey(hKey);
	}

	return hFont;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static bool FindNext(LPCTSTR str, HWND hWnd, HWND hEdit, HWND hFind, UINT flags, bool prompt)
{
	bool ret = false;

	if( str && *str )
	{
#ifdef USERICHEDIT
		CHARRANGE cr;
		SendMessage(hEdit, EM_EXGETSEL, 0, (LPARAM)&cr);

		LONG     loc = (flags  &  FR_DOWN) == FR_DOWN ? cr.cpMax : cr.cpMin;
		FINDTEXT ft  = { loc, -1, (LPTSTR)str };
		int      pos = SendMessage(hEdit, EM_FINDTEXT, flags, (LPARAM)&ft);

		if( pos != -1 )
		{
			CHARRANGE cr = { pos, pos+_tcslen(str) };
			SendMessage(hEdit, EM_EXSETSEL, 0, (LPARAM)&cr);
			ret  = true;
		}
		else
		{
			if( prompt )
			{
				tstring msg = tstring(_T("Cannot find \"")) + str + _T("\"");
				MessageBox(IsWindow(hFind) ? hFind : hWnd, msg.c_str(), WNDTITLE, MB_OK | MB_ICONINFORMATION);
			}
		}
#endif
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static tstring EditLine(HWND hEdit, int line, long* pChr)
{
	int      idx  = SendMessage(hEdit, EM_LINEINDEX,  line, 0);
	int      len  = SendMessage(hEdit, EM_LINELENGTH, idx,  0);
	TCHAR*   buf  = new TCHAR[len+8];
	*((WORD*)buf) = len+4;

	SendMessage(hEdit, EM_GETLINE, line, (LPARAM)buf);

	if( pChr ) *pChr = idx;

	buf[len]    = _T('\0');
	tstring ret = buf;
	delete  [] buf;
	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static void EditFile(LPCTSTR file, HWND hWnd, HWND hEdit, bool onlyJPE)
{
	tstring title =  file && *file ? file : UNTITLED;
	title        += _T(" - ") WNDTITLE;

	SetWindowText(hWnd,   title.c_str());
	SetWindowText(hEdit, _T(""));
	UpdateWindow (hEdit);
	SendMessage  (hEdit, EM_EMPTYUNDOBUFFER, 0, 0);

	if( !file || !file[0] ) return;

	HCURSOR hCurs = SetCursor(LoadCursor(NULL, IDC_WAIT));
	SendMessage(hEdit, WM_SETREDRAW, FALSE, 0);

	gReg.OpenFile(file);
	gReg.CombineLines();
	gReg.ConvertLines(true, onlyJPE);
//	gReg.ContinueLines();

	if( gReg.lines.size() )
	{
#ifdef USERICHEDIT
		CHARRANGE        ca;
		array<CHARRANGE> sects;
		size_t           lnsz = 0, ln = 0;
#endif

		ctstringIt bIt  = gReg.lines.begin(), eIt = gReg.lines.end(), it;
		size_t     size = 0, itsz;

		for( it = bIt; it != eIt; ++it )
		{
			itsz  = it->size();
			size += itsz + 2;
			lnsz += itsz;

#ifdef USERICHEDIT
			if( itsz && it->at(0) == _T('[') && it->at(itsz-1) == _T(']') )
			{
				ca.cpMax = lnsz + ln;
				ca.cpMin = ca.cpMax - itsz;
				sects.push_back(ca);
			}

			ln++;
#endif
		}

		TCHAR* buff = new TCHAR[size+1];
		TCHAR* b    = buff;
		*(b+size)   = _T('\0');

		for( it  = bIt; it != eIt; ++it )
		{
			size = it->size()*sizeof(TCHAR);
			if( size )
			{
				memcpy(b,  it->c_str(), size);
				b += size;
			}
			memcpy(b, _T("\r\n"), 2*sizeof(TCHAR));
			b   += 2*sizeof(TCHAR);
		}

		SetWindowText(hEdit, buff);
		delete [] buff;

#ifdef USERICHEDIT
		if( sects.size() )
		{
			CHARFORMAT2 cf;
			cf.cbSize = sizeof(cf);
			SendMessage(hEdit, EM_GETCHARFORMAT, 0, (LPARAM)&cf);

			cf.dwMask     |=   CFM_BOLD;
			cf.dwEffects  |=   CFE_BOLD;
//			cf.dwMask     |=   CFM_SIZE;
//			cf.yHeight    +=   cf.yHeight/8;
//			cf.dwMask      =   CFM_WEIGHT;
//			cf.wWeight     =   FW_ULTRABOLD;
//			cf.dwMask     |=   CFM_COLOR     | CFM_BACKCOLOR;
//			cf.dwEffects  &= ~(CFE_AUTOCOLOR | CFE_AUTOBACKCOLOR);
//			cf.crTextColor = GetSysColor(COLOR_WINDOW);
//			cf.crBackColor = GetSysColor(COLOR_WINDOWTEXT);
//			cf.crTextColor = RGB(0, 128, 0);
//			cf.crBackColor = RGB(0, 0,   0);

			array<CHARRANGE>::const_iterator bit = sects.begin();
			array<CHARRANGE>::const_iterator eit = sects.end();
			array<CHARRANGE>::const_iterator  it;

			for( it = bit; it != eit; ++it )
			{
				SendMessage(hEdit, EM_EXSETSEL,      0,             (LPARAM)&*it);
				SendMessage(hEdit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
			}
		}
#endif
	}

	SendMessage   (hEdit, EM_EMPTYUNDOBUFFER, 0, 0);
	SendMessage   (hEdit, WM_SETREDRAW, TRUE, 0);
	SendMessage   (hEdit, EM_SETSEL,    0,    0);
	InvalidateRect(hEdit, NULL, TRUE);
	UpdateWindow  (hEdit);
	SetCursor     (hCurs);

	// force scrollbar to redraw since calls made above won't do the trick
	ShowScrollBar (hEdit, SB_VERT, FALSE);
	ShowScrollBar (hEdit, SB_VERT, TRUE);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static void SaveFile(LPCTSTR file, HWND hEdit, bool onlyJPE)
{
	if( file && *file )
	{
		tstring  line;
		tstrings lines;
		int      num = SendMessage(hEdit, EM_GETLINECOUNT, 0, 0);

		for( int i = 0; i < num; i++ )
		{
			line = EditLine(hEdit, i);
			lines.push_back(line);
		}

		TCHAR   drv[1024], dir[1024], fnm[1024], ext[1024];
		_tsplitpath(file, drv, dir, fnm, ext);
		tstring path = tstring(drv) + dir + fnm + _T("_new") + ext;

		gReg.lines = lines;
		gReg.CombineLines();
		gReg.ConvertLines(false, onlyJPE);
		gReg.SaveFile(path.c_str());
	}
}

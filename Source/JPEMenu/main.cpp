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
#define _WIN32_WINNT   0x0501
#define _WIN32_WINDOWS 0x0501

#define _CRT_SECURE_NO_WARNINGS       //
//#define _CRT_NON_CONFORMING_SWPRINTFS //

#include <windows.h>
#include <commctrl.h>
#include <tchar.h>

// workaround for VC++ 6.0 "var scope in for statement" non-standard behavior

#if _MSC_VER == 1200
#define for if(0);else for
#endif

#include "resource.h"

#define  SIZEOF(a) sizeof(a)/sizeof(a[0])

#ifdef _MSC_VER
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPTSTR cmdLine, int cmdShow);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int __stdcall main()
{
	TCHAR* cmdLine = GetCommandLine();

	if( *cmdLine == _T('"') )
	{
		cmdLine++;
		while( *cmdLine && (*cmdLine != _T('"')) ) cmdLine++;
		if   ( *cmdLine == _T('"') )               cmdLine++;
	}
	else
	{
		while( *cmdLine > _T(' ') ) cmdLine++;
	}

	while( *cmdLine && (*cmdLine <= _T(' ')) ) cmdLine++;

	STARTUPINFOA     si = { sizeof(si) };
	GetStartupInfoA(&si);

	int sho = si.dwFlags & STARTF_USESHOWWINDOW ? si.wShowWindow : SW_SHOWDEFAULT;
	int ret = _tWinMain(GetModuleHandle(NULL), NULL, cmdLine, sho);

	ExitProcess(ret);
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define   WNDCLSS WNDCLASSEX
#define   TMEVENT TRACKMOUSEEVENT
#define   LRESCB  LRESULT CALLBACK

LRESCB    MainWndProc(HWND hWnd, UINT  uMsg, WPARAM wParam, LPARAM lParam);
void      GetSetProps(bool get,  bool& popJPE);
void      ResetMemUsage();

HINSTANCE ghInstance = NULL;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPTSTR cmdLine, int cmdShow)
#endif
{
	HWND hStart = FindWindowEx(FindWindow(_T("Shell_TrayWnd"), NULL), NULL, _T("Button"), NULL);
	if( !hStart ) return 1;

	ghInstance  = hInstance;

	RECT r;
	GetWindowRect(hStart, &r);
	r.right  -= r.left;
	r.bottom -= r.top;

	HICON   hIcon   =   LoadIcon  (NULL, IDI_WINLOGO);
	HCURSOR hCursor =   LoadCursor(NULL, IDC_HAND);
	HBRUSH  hBkgnd  =   NULL;
	WNDCLSS wce     = { sizeof(wce), CS_DBLCLKS, MainWndProc, 0, 0, hInstance, hIcon, hCursor, hBkgnd, NULL, _T("JPEMenuWndClass"), hIcon };
	ATOM    atom    =   RegisterClassEx(&wce);
	HWND    hWnd    =   CreateWindowEx (WS_EX_TOOLWINDOW | WS_EX_TOPMOST, wce.lpszClassName, NULL, WS_POPUP, r.left, r.top, r.right, r.bottom, hStart, NULL, hInstance, NULL);
	if(    !hWnd )      return 2;

	ResetMemUsage();

	MSG    msg;
	while( GetMessage(&msg, NULL, 0, 0) )
	{
		TranslateMessage(&msg);
		DispatchMessage (&msg);
	}

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsPopped();

int  HoverCancel(HWND hWnd);
int  HoverTrack (HWND hWnd);

int  ShowContextMenu(HINSTANCE hInstance, HWND hWnd);
int  ShowJPEAppsMenu(HINSTANCE hInstance, HWND hWnd);
int  ShowWindowsMenu(HINSTANCE hInstance, HWND hWnd);

// ----------------------------------------------------------------------------
LRESULT CALLBACK MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool popJPE = true;

	switch( uMsg )
	{
	case WM_CREATE:
		{
			GetSetProps(true,  popJPE);
			ShowWindow (hWnd,  SW_SHOWNOACTIVATE);
			HoverTrack (hWnd);
		}
		break;

	case WM_DESTROY:
		{
			GetSetProps(false, popJPE);
			HoverCancel(hWnd);
			PostQuitMessage(0);
		}
		break;

	case WM_INITMENUPOPUP:
		{
			if( !HIWORD(lParam) )
			{
				HMENU hMenu = (HMENU)wParam;
				CheckMenuItem(hMenu, ID_SHOWJPE, MF_BYCOMMAND | (popJPE ? MF_CHECKED   : MF_UNCHECKED));
				CheckMenuItem(hMenu, ID_SHOWWIN, MF_BYCOMMAND | (popJPE ? MF_UNCHECKED : MF_CHECKED));
			}
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case ID_SHOWJPE:
			case ID_SHOWWIN:
				{
					popJPE = LOWORD(wParam) == ID_SHOWJPE;
				}
				break;

			case ID_EXIT:
				{
					DestroyWindow(hWnd);
				}
				break;
			}
		}
		break;

	case WM_LBUTTONDOWN:
		{
			PostMessage(hWnd, WM_MOUSEHOVER, 0, 0);
		}
		break;

	case WM_RBUTTONDOWN:
		{
			if( !IsPopped() )
			{
				HoverCancel(hWnd);
				ShowContextMenu(ghInstance, hWnd);
				ResetMemUsage();
			}
		}
		break;

	case WM_MOUSEMOVE:
		{
			if( !IsPopped() )
				HoverTrack(hWnd);
		}
		break;

	case WM_MOUSELEAVE:
		{
			HoverCancel(hWnd);
		}
		break;

	case WM_MOUSEHOVER:
		{
			if( !IsPopped() )
			{
				HoverCancel(hWnd);

				if( popJPE )
					ShowJPEAppsMenu(ghInstance, hWnd);
				else
					ShowWindowsMenu(ghInstance, hWnd);

				ResetMemUsage();
			}
		}
		break;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GetSetProps(bool get, bool& popJPE)
{
	static TCHAR   inipath[MAX_PATH] = _T("");
	static LPCTSTR sGen              = _T("General");
	static LPCTSTR kShow             = _T("ShowJPE");
	static LPCTSTR vYes              = _T("1");
	static LPCTSTR vNo               = _T("0");

	if( get )
	{
		GetModuleFileName(NULL, inipath, SIZEOF(inipath));
		lstrcat(inipath, _T(".ini"));
	}

	bool oldJPE = GetPrivateProfileInt(sGen, kShow, 1, inipath) == 1;

	if( get )
	{
		popJPE = oldJPE;
	}
	else if( popJPE != oldJPE )
	{
		WritePrivateProfileString(sGen, kShow, popJPE ? vYes : vNo, inipath);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static bool gHover  = false;
static bool gChkWnd = false;
static bool gPopped = false;

// ----------------------------------------------------------------------------
bool IsPopped()
{
	if(   !gChkWnd ) return gPopped;
	HWND   hStart  = FindWindowEx(FindWindow(_T("DV2ControlHost"), NULL), NULL, _T("DesktopSFTBarHost"), NULL);
	return gPopped = hStart && IsWindowVisible(hStart);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int HoverCancel(HWND hWnd)
{
	TMEVENT tme = { sizeof(tme), TME_CANCEL, hWnd, HOVER_DEFAULT };
	BOOL    ok  =   TrackMouseEvent(&tme);
	gHover      =   false;
	return  ok  ?   0 : 1;
}

// ----------------------------------------------------------------------------
int HoverTrack(HWND hWnd)
{
	if( IsPopped() ) return 1;
	if( gHover     ) return 2;
	TMEVENT tme =  { sizeof(tme), TME_HOVER | TME_LEAVE, hWnd, HOVER_DEFAULT };
	BOOL    ok  =    TrackMouseEvent(&tme);
	gHover      =    true;
	return  0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int ShowContextMenu(HINSTANCE hInstance, HWND hWnd)
{
	RECT  r;
	HMENU hMenu = LoadMenu(hInstance, MAKEINTRESOURCE(IDR_MENU));
	HMENU hSub  = GetSubMenu(hMenu, 0);

	gChkWnd = false;
	gPopped = true;
	SetForegroundWindow(hWnd);
	SetFocus           (hWnd);
	GetWindowRect      (hWnd, &r);
	TrackPopupMenu     (hSub, 0, r.left, r.top, 0, hWnd, 0);
	DestroyMenu        (hMenu);
	SendMessage        (hWnd, WM_CANCELMODE, 0, 0);
	PostMessage        (hWnd, WM_USER, 0, 0);
	gPopped = false;

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int ShowWindowsMenu(HINSTANCE hInstance, HWND hWnd)
{
	gChkWnd = true;
	gPopped = true;
	SetForegroundWindow(hWnd);
	SetFocus           (hWnd);

	UINT sc = MapVirtualKey(VK_RWIN, 0);
	keybd_event(VK_RWIN,   (BYTE)sc, KEYEVENTF_EXTENDEDKEY, 0);
	keybd_event(VK_RWIN,   (BYTE)sc, KEYEVENTF_EXTENDEDKEY  | KEYEVENTF_KEYUP, 0);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <shlobj.h>
#include <shlwapi.h>

#pragma comment(lib, "comctl32")
#pragma comment(lib, "gdi32")
#pragma comment(lib, "shell32")
#pragma comment(lib, "shlwapi")

//#pragma comment(lib,    "delayimp")
//#pragma comment(linker, "/delayload:comctl32.dll")
//#pragma comment(linker, "/delayload:gdi32.dll")
//#pragma comment(linker, "/delayload:shell32.dll")
//#pragma comment(linker, "/delayload:shlwapi.dll")
//#pragma comment(linker, "/delayload:user32.dll")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct menuItem
{
	TCHAR      path[MAX_PATH];
	SHFILEINFO sfi;
};

#define   ICONSIZE  16
#define   MENUSIZE (ICONSIZE+4)
LRESULT   CALLBACK  MenuWndProc(HWND   hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
DWORD     WINAPI    MenuThdProc(LPVOID pParam);

HWND      ghWnd  =  NULL;
HMENU     ghMenu =  NULL;
menuItem* gItems =  NULL;
int       gNumIs =  0;
int       gBase  =  1000;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int ShowJPEAppsMenu(HINSTANCE hInstance, HWND hWnd)
{
	ghWnd  = NULL;
	ghMenu = NULL;
	gItems = NULL;
	gNumIs = 0;

	RECT  r;
	TCHAR mask[MAX_PATH], modp[MAX_PATH], appn[MAX_PATH], icon[MAX_PATH], *file;

	GetWindowRect(hWnd, &r);

	POINT  pos     = { r.left, r.top };
	LPTSTR cmdLine =   GetCommandLine();

	if( cmdLine && cmdLine[0] )
		lstrcpy(mask, cmdLine);
	else
	{
		GetCurrentDirectory(MAX_PATH, mask);
	}

#ifdef _DEBUG
	lstrcpy(mask, _T("C:\\myPortables\\zPopup"));
	SetCurrentDirectory(mask);
#endif

	if(  GetFileAttributes(mask) == 0xFFFFFFFF ) return 1;
	if( (GetFileAttributes(mask) &  FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY ) return 2;

	WIN32_FIND_DATA wfd;
	menuItem*       pItem;

	lstrcat(mask, _T("\\*.*"));
	GetModuleFileName(NULL, modp, MAX_PATH);
	lstrcpy(appn, PathFindFileName(modp));
	lstrcpy(icon, appn);
	lstrcpy(PathFindExtension(icon), _T(".ico"));

	gChkWnd =  false;
	gPopped =  true;
	ghMenu  =  CreatePopupMenu();
	gItems  = (menuItem*)HeapAlloc(GetProcessHeap(), 0, 1);

	HANDLE hFind = FindFirstFile(mask, &wfd);
	bool   okay  = hFind != INVALID_HANDLE_VALUE && hFind != NULL;
	bool   loop  = okay;
	int    item  = 0;

	while( loop )
	{
		if( lstrcmpi(wfd.cFileName, _T("."))  != 0 && lstrcmpi(wfd.cFileName, _T("..")) != 0 &&
			lstrcmpi(wfd.cFileName, appn)     != 0 && lstrcmpi(wfd.cFileName, icon)     != 0 )
		{
			gItems = (menuItem*)HeapReAlloc(GetProcessHeap(), 0, gItems, sizeof(menuItem)*(item+1));
			pItem  = &gItems[item];

			GetFullPathName(wfd.cFileName, MAX_PATH, pItem->path, &file);

			if( SHGetFileInfo(pItem->path, 0, &pItem->sfi, sizeof(SHFILEINFO), SHGFI_ATTRIBUTES | SHGFI_DISPLAYNAME) )
				AppendMenu(ghMenu, MF_ENABLED | MF_OWNERDRAW, gBase+item, (LPCTSTR)item);

			item++;
		}

		loop = FindNextFile(hFind, &wfd) == TRUE;
	}

	if( okay )
		FindClose(hFind);

	if( ghMenu )
	{
		if( gNumIs = GetMenuItemCount(ghMenu) )
		{
			WNDCLSS wce   = { sizeof(wce), CS_CLASSDC, MenuWndProc, 0, 0, hInstance, NULL, NULL, NULL, NULL, _T("JPEMenuPopupClass"), NULL };
			BOOL    regok =   RegisterClassEx(&wce);
			HWND    hWnd  =   CreateWindowEx (WS_EX_TOOLWINDOW, wce.lpszClassName, NULL, WS_POPUP | WS_VISIBLE, 0, 0, 0, 0, NULL, NULL, hInstance, NULL);
			BOOL    cmd   =   TrackPopupMenu (ghMenu, TPM_NONOTIFY | TPM_RETURNCMD, pos.x, pos.y, 0, hWnd, NULL);
			if( cmd )
				ShellExecute(NULL, NULL, gItems[cmd-gBase].path, NULL, NULL, SW_SHOWNORMAL);

			SendMessage(hWnd, WM_CANCELMODE, 0, 0);
			PostMessage(hWnd, WM_USER, 0, 0);
		}

		DestroyMenu(ghMenu);
	}

	if( gItems )
		HeapFree(GetProcessHeap(), 0, gItems);

	SendMessage(hWnd, WM_CANCELMODE, 0, 0);
	PostMessage(hWnd, WM_USER, 0, 0);

	gPopped = false;

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT CALLBACK MenuWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HDC     ghDC;
	static HFONT   ghFont;
	static HGDIOBJ ghDCFont;
	static DWORD   gsColorH, gsColorM, gsColorHT, gsColorMT;
	static HBRUSH  ghBrushH, ghBrushM;

	switch( uMsg )
	{
	case WM_CREATE:
		{
			ghWnd     =  hWnd;
			ghDC      =  GetDC(hWnd);
			ghFont    = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
			ghDCFont  =  SelectObject(ghDC, ghFont);
			gsColorH  =  GetSysColor(COLOR_HIGHLIGHT);
			gsColorM  =  GetSysColor(COLOR_MENU);
			gsColorHT =  GetSysColor(COLOR_HIGHLIGHTTEXT);
			gsColorMT =  GetSysColor(COLOR_MENUTEXT);
			ghBrushH  =  GetSysColorBrush(COLOR_HIGHLIGHT);
			ghBrushM  =  GetSysColorBrush(COLOR_MENU);

			DWORD tid;
			CloseHandle(CreateThread(NULL, 0, MenuThdProc, 0, 0, &tid));

			SetForegroundWindow(hWnd);
			SetFocus(hWnd);
		}
		break;

	case WM_DESTROY:
		{
			SendMessage(hWnd, WM_CANCELMODE, 0, 0);
			PostMessage(hWnd, WM_USER, 0, 0);
			SelectObject(ghDC, ghDCFont);
			ReleaseDC(hWnd, ghDC);
		}
		break;

	case WM_MEASUREITEM:
		{
			RECT                r    = { 0, 0, 0, 0 };
			LPMEASUREITEMSTRUCT pMIS = (LPMEASUREITEMSTRUCT)lParam;
			menuItem*           pMI  = &gItems[(int)pMIS->itemData];
//			bool                adir = (pMI->sfi.dwAttributes & SFGAO_FOLDER) == SFGAO_FOLDER;
//			bool                adir =  false;

			DrawText(ghDC, pMI->sfi.szDisplayName, -1, &r, DT_CALCRECT | DT_SINGLELINE);

			pMIS->itemHeight = MENUSIZE;
//			pMIS->itemWidth  = MENUSIZE + r.right - r.left + (adir ? MENUSIZE : 0);
			pMIS->itemWidth  = MENUSIZE + r.right - r.left;

			return TRUE;
		}
		break;

	case WM_DRAWITEM:
		{
			LPDRAWITEMSTRUCT pDIS = (LPDRAWITEMSTRUCT)lParam;
			menuItem*        pMI  = &gItems[(int)pDIS->itemData];
			bool             sel  = (pDIS->itemState & ODS_SELECTED) == ODS_SELECTED;
			HGDIOBJ          hDCF =  SelectObject(pDIS->hDC, ghFont);
//			bool             adir = (pMI->sfi.dwAttributes & SFGAO_FOLDER) == SFGAO_FOLDER;
//			bool             adir =  false;

			FillRect    (pDIS->hDC, &pDIS->rcItem, sel ? ghBrushH : ghBrushM);
			SetTextColor(pDIS->hDC, sel ? gsColorHT : gsColorMT);

			pDIS->rcItem.left += MENUSIZE + 2;

			SetBkMode (pDIS->hDC, TRANSPARENT);
			SetBkColor(pDIS->hDC, sel ? gsColorH : gsColorM);

			if( pMI->sfi.hIcon )
				ImageList_DrawEx((HIMAGELIST)pMI->sfi.hIcon, pMI->sfi.iIcon, pDIS->hDC, pDIS->rcItem.left-MENUSIZE, pDIS->rcItem.top+2, 0, 0, CLR_NONE, CLR_NONE, ILD_NORMAL);

			DrawText(pDIS->hDC, pMI->sfi.szDisplayName, -1, &pDIS->rcItem, DT_SINGLELINE | DT_VCENTER);

/*			if( adir )
			{
				pDIS->rcItem.left = pDIS->rcItem.right - ICONSIZE;

				RECT    r    = { 0, 0, pDIS->rcItem.right-pDIS->rcItem.left, pDIS->rcItem.bottom-pDIS->rcItem.top };
				HDC     hMC  =   CreateCompatibleDC    (pDIS->hDC);
				HBITMAP hBmp =   CreateCompatibleBitmap(pDIS->hDC, r.right-r.left, r.bottom-r.top);
				HGDIOBJ hMCB =   SelectObject(hMC, hBmp);

				DrawFrameControl(hMC, &r, DFC_MENU, DFCS_MENUARROW);
				BitBlt(pDIS->hDC, pDIS->rcItem.left, pDIS->rcItem.top, r.right, r.bottom, hMC, 0, 0, SRCAND);

				SelectObject(hMC, hMCB);
				DeleteObject(hBmp);
				DeleteDC(hMC);
			}*/

			SelectObject(pDIS->hDC, hDCF);
			return TRUE;
		}
		break;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD WINAPI MenuThdProc(LPVOID pParam)
{
	menuItem*  pMI;
	SHFILEINFO sfi;

	for( int item = 0; item < gNumIs; item++ )
	{
		pMI = &gItems[item];

		if( !pMI->sfi.hIcon )
		{
			pMI->sfi.hIcon = (HICON)SHGetFileInfo(pMI->path, 0, &sfi, sizeof(SHFILEINFO), SHGFI_SMALLICON | SHGFI_SYSICONINDEX);
			pMI->sfi.iIcon =  sfi.iIcon;

			if( pMI->sfi.hIcon )
				ModifyMenu(ghMenu, item, MF_BYPOSITION | MF_OWNERDRAW, gBase+item, (LPCTSTR)item);
		}
	}

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ResetMemUsage()
{
	HMODULE hKernel32 = GetModuleHandle(_T("kernel32.dll"));

	if( hKernel32 )
	{
		typedef DWORD  (__stdcall *pGetProcessHeaps)         (DWORD,  PHANDLE);
		typedef HANDLE (__stdcall *pGetProcessHeap)          (VOID);
		typedef UINT   (__stdcall *pHeapCompact)             (HANDLE, DWORD);
		typedef BOOL   (__stdcall *pSetProcessWorkingSetSize)(HANDLE, DWORD, DWORD);

		#define MAXHEAPS 16

		pGetProcessHeaps pGPHs = (pGetProcessHeaps)GetProcAddress(hKernel32, "GetProcessHeaps");
		pGetProcessHeap  pGPH  = (pGetProcessHeap) GetProcAddress(hKernel32, "GetProcessHeap");
		pHeapCompact     pHC   = (pHeapCompact)    GetProcAddress(hKernel32, "HeapCompact");

		if( pGPHs && pGPH && pHC )
		{
			int numHeaps1 = pGPHs(0, NULL);

			if( numHeaps1 > MAXHEAPS )
				pHC(pGPH(), 0);
			else
			{
				HANDLE heaps[MAXHEAPS];
				int numHeaps2 = pGPHs(numHeaps1, heaps);

				for( int h = 0; h < numHeaps1; h++ )
					pHC(heaps[h], 0);
			}
		}

		pSetProcessWorkingSetSize pSPWSS = (pSetProcessWorkingSetSize)GetProcAddress(hKernel32, "SetProcessWorkingSetSize");

		if( pSPWSS )
			pSPWSS(GetCurrentProcess(), (DWORD)-1, (DWORD)-1);
	}
}

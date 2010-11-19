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
#include "dialog.h"
#include "main.h"

#include <uxtheme.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dialog
{

void Init(HWND hDlg);
void Quit(HWND hDlg);
void Hook(int thread, bool on, HWND hWnd=NULL, HICON hIconSm=NULL, HICON hIconLg=NULL);

LRESULT CALLBACK CallWndProc(int nCode, WPARAM wParam, LPARAM lParam);

static HHOOK ghCWHook[] = { NULL, NULL, NULL, NULL };
static DWORD ghCWThrd[] = { 0,    0,    0,    0    };
static HWND  ghWnd      =   NULL;
static HICON ghIconSm   =   NULL;
static HICON ghIconLg   =   NULL;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Hook(int thread, bool on, HWND hWnd, HICON hIconSm, HICON hIconLg)
{
	if( thread >= 0 && thread < SIZEOF(ghCWHook) )
	{
		if( on )
		{
			if( ghCWHook[thread] == NULL )
			{
				ghCWThrd[thread] =  GetCurrentThreadId();
				ghCWHook[thread] =  SetWindowsHookEx(WH_CALLWNDPROC, CallWndProc, NULL, ghCWThrd[thread]);

				ghWnd    = hWnd;
				ghIconSm = hIconSm;
				ghIconLg = hIconLg;
			}
		}
		else
		{
			if( ghCWHook[thread] )
				UnhookWindowsHookEx(ghCWHook[thread]);

			ghCWHook[thread] = NULL;
			ghCWThrd[thread] = 0;
		}
	}
}

// ----------------------------------------------------------------------------
void Init(HWND hDlg)
{
	RECT pr, cr, sr;
	HWND hPar = IsWindow(ghWnd) ? ghWnd : GetDesktopWindow();

	GetWindowRect(hPar, &pr);
	GetWindowRect(hDlg, &cr);

	int w  = cr.right  - cr.left;
	int h  = cr.bottom - cr.top;
	int x  = pr.left   + ((pr.right  - pr.left) - w)/2;
	int y  = pr.top    + ((pr.bottom - pr.top ) - h)/2;

	MONITORINFO mi   = { sizeof(mi) };
	HMONITOR    hMon =   MonitorFromWindow(hPar, MONITOR_DEFAULTTONEAREST);

	if( hMon && GetMonitorInfo(hMon, &mi) )
	{
		sr = mi.rcMonitor;
	}
	else
	{
		sr.left   = sr.top = 0;
		sr.right  = GetSystemMetrics(SM_CXSCREEN);
		sr.bottom = GetSystemMetrics(SM_CYSCREEN);
	}

	if( x   < sr.left   ) x = sr.left;
	if( y   < sr.top    ) y = sr.top;
	if( x+w > sr.right  ) x = sr.right  - w - 1;
	if( y+h > sr.bottom ) x = sr.bottom - h - 1;

	SetWindowPos(hDlg, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

	SendMessage (hDlg, WM_SETICON, ICON_SMALL, (LPARAM)ghIconSm);
	SendMessage (hDlg, WM_SETICON, ICON_BIG,   (LPARAM)ghIconLg);

	HWND   hChild = GetWindow(hDlg, GW_CHILD);
	while( hChild )
	{
		main::SetWindowText(hChild);
		hChild = GetWindow(hChild, GW_HWNDNEXT);
	}
}

// ----------------------------------------------------------------------------
void Quit(HWND hDlg)
{
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK CallWndProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	DWORD threadID = GetCurrentThreadId();

	for( int t = 0; t < SIZEOF(ghCWThrd); t++ )
	{
		if( ghCWThrd[t] && ghCWThrd[t] == threadID )
		{
			if( nCode == HC_ACTION )
			{
				CWPSTRUCT* pCWPS = (CWPSTRUCT*)lParam;

				switch( pCWPS->message )
				{
				case WM_INITDIALOG:
					{
						Init(pCWPS->hwnd);
					}
					break;
				}
			}

			return CallNextHookEx(ghCWHook[t], nCode, wParam, lParam);
		}
	}

	return 0;
}

// ----------------------------------------------------------------------------
void SetIcon(HWND hDlg, UINT icoID)
{
	static  int    szs[] = { SM_CXSMICON, SM_CXICON };
	static  WPARAM wps[] = { ICON_SMALL,  ICON_BIG  };
	static  HICON  his[] = { NULL,        NULL      };
	HMODULE hMod         =   GetModuleHandle(NULL);
	int     size;

	for( int s = 0; s < SIZEOF(szs); s++ )
	{
		size   = GetSystemMetrics(szs[s]);
		his[s] = (HICON)LoadImage(hMod, MAKEINTRESOURCE(icoID), IMAGE_ICON, size, size, LR_SHARED);
		SendMessage(hDlg, WM_SETICON, wps[s], (LPARAM)his[s]);
	}

	Hook(0, true, hDlg, his[0], his[1]);
}

// ----------------------------------------------------------------------------
bool BtnCheck(HWND hDlg, UINT ctlID)
{
	UINT    state = IsDlgButtonChecked(hDlg, ctlID);
	bool    check = state == BST_CHECKED || state == BST_INDETERMINATE;
	tstring prop2 = gRuntime.appname + _T("BtnCheck2");
	tstring prop3 = gRuntime.appname + _T("BtnCheck3");

	bool*   pBool = (bool*)GetProp(GetDlgItem(hDlg, ctlID), prop2.c_str());
	if(     pBool ) *pBool = check;

	BYTE*   pByte = (BYTE*)GetProp(GetDlgItem(hDlg, ctlID), prop3.c_str());
	if(     pByte ) *pByte = check ? (state == BST_INDETERMINATE ? 2 : 1) : 0;

	return  check;
}

// ----------------------------------------------------------------------------
void BtnCheck(HWND hDlg, UINT ctlID, bool* check)
{
	tstring prop2 = gRuntime.appname + _T("BtnCheck2");
	SetProp(GetDlgItem(hDlg, ctlID), prop2.c_str(), check);
	CheckDlgButton(hDlg, ctlID, *check ? BST_CHECKED : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void BtnCheck(HWND hDlg, UINT ctlID, BYTE* check)
{
	tstring prop3 = gRuntime.appname + _T("BtnCheck3");
	SetProp(GetDlgItem(hDlg, ctlID), prop3.c_str(), check);
	CheckDlgButton(hDlg, ctlID, *check ? (*check == 2 ? BST_INDETERMINATE : BST_CHECKED) : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void BtnCheck(HWND hDlg, UINT ctlID, bool check)
{
	tstring prop2 = gRuntime.appname + _T("BtnCheck2");
	bool*   pBool = (bool*)GetProp(GetDlgItem(hDlg, ctlID), prop2.c_str());
	if(     pBool ) *pBool = check;
	CheckDlgButton(hDlg, ctlID, check ? BST_CHECKED : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void BtnCheck(HWND hDlg, UINT ctlID, BYTE check)
{
	tstring prop3 = gRuntime.appname + _T("BtnCheck3");
	BYTE*   pByte = (BYTE*)GetProp(GetDlgItem(hDlg, ctlID), prop3.c_str());
	if(     pByte ) *pByte = check;
	CheckDlgButton(hDlg, ctlID, check ? (check == 2 ? BST_INDETERMINATE : BST_CHECKED) : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void SetTabVS(HWND hDlg)
{
	if( main::IsXPPlus() && IsAppThemed() )
		EnableThemeDialogTexture(hDlg, ETDT_ENABLETAB);
}

}; // dialog namespace

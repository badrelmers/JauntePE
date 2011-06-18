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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dlg
{

void Hook(int thread, bool on, HWND hWnd=NULL, HICON hIconSm=NULL, HICON hIconLg=NULL);

LRESULT CALLBACK CallWndProc(int nCode, WPARAM wParam, LPARAM lParam);

static tstring gAppname;
static HMODULE ghModule   =   NULL;
static HHOOK   ghCWHook[] = { NULL, NULL, NULL, NULL };
static DWORD   ghCWThrd[] = { 0,    0,    0,    0    };
static HWND    ghWnd      =   NULL;
static HICON   ghIconSm   =   NULL;
static HICON   ghIconLg   =   NULL;

};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{
void    SetWndText(HWND hWnd);
tstring GetWndText(HWND hWnd);
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void dlg::Init(HMODULE hModule, ctstring& appname)
{
	ghModule = hModule;
	gAppname = appname;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void dlg::Hook(int thread, bool on, HWND hWnd, HICON hIconSm, HICON hIconLg)
{
	if( thread >= 0 && thread < (int)SIZEOF(ghCWHook) )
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
void dlg::Init(HWND hDlg)
{
	RECT pr, cr;

	GetWindowRect(IsWindow(ghWnd) ? ghWnd : GetDesktopWindow(), &pr);
	GetWindowRect(hDlg, &cr);

	int x = pr.left + ((pr.right  - pr.left) - (cr.right  - cr.left))/2;
	int y = pr.top  + ((pr.bottom - pr.top ) - (cr.bottom - cr.top ))/2;

	SetWindowPos(hDlg, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

	SendMessage (hDlg, WM_SETICON, ICON_SMALL, (LPARAM)ghIconSm);
	SendMessage (hDlg, WM_SETICON, ICON_BIG,   (LPARAM)ghIconLg);

	main::SetWndText(hDlg);

	HWND   hChild = GetWindow(hDlg, GW_CHILD);
	while( hChild )
	{
		main::SetWndText(hChild);
		hChild = GetWindow(hChild, GW_HWNDNEXT);
	}
}

// ----------------------------------------------------------------------------
void dlg::Quit(HWND hDlg, int thread)
{
	Hook(thread, false, hDlg, 0, 0);
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK dlg::CallWndProc(int nCode, WPARAM wParam, LPARAM lParam)
{
	DWORD threadID = GetCurrentThreadId();

	for( size_t t = 0; t < SIZEOF(ghCWThrd); t++ )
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

/*				case WM_HELP:
					{
						bool breakit = true;
						help::GetHelp(pCWPS->hwnd, pCWPS->message, wParam, lParam);
					}
					break;*/
				}
			}

			return CallNextHookEx(ghCWHook[t], nCode, wParam, lParam);
		}
	}

	return 0;
}

// ----------------------------------------------------------------------------
bool dlg::BtnCheck(HWND hDlg, UINT ctrl)
{
	UINT    state = IsDlgButtonChecked(hDlg, ctrl);
	bool    check = state == BST_CHECKED || state == BST_INDETERMINATE;
	tstring prop2 = gAppname + _T("BtnCheck2");
	tstring prop3 = gAppname + _T("BtnCheck3");

	bool*   pBool = (bool*)GetProp(GetDlgItem(hDlg, ctrl), prop2.c_str());
	if(     pBool ) *pBool = check;

	BYTE*   pByte = (BYTE*)GetProp(GetDlgItem(hDlg, ctrl), prop3.c_str());
	if(     pByte ) *pByte = check ? (state == BST_INDETERMINATE ? 2 : 1) : 0;

	return  check;
}

// ----------------------------------------------------------------------------
void dlg::BtnCheck(HWND hDlg, UINT ctrl, bool* check)
{
	tstring prop2 = gAppname + _T("BtnCheck2");
	SetProp(GetDlgItem(hDlg, ctrl), prop2.c_str(), check);
	CheckDlgButton(hDlg, ctrl, *check ? BST_CHECKED : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void dlg::BtnCheck(HWND hDlg, UINT ctrl, BYTE* check)
{
	tstring prop3 = gAppname + _T("BtnCheck3");
	SetProp(GetDlgItem(hDlg, ctrl), prop3.c_str(), check);
	CheckDlgButton(hDlg, ctrl, *check ? (*check == 2 ? BST_INDETERMINATE : BST_CHECKED) : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
RECT dlg::CtlPos(HWND hDlg, UINT ctrl)
{
	RECT r;
	HWND hCtl = GetDlgItem(hDlg, ctrl);

	GetWindowRect  (hCtl, &r);
	MapWindowPoints(NULL, hDlg, (POINT*)&r, 2);

	return r;
}

// ----------------------------------------------------------------------------
tstrings dlg::GetCtlLines(HWND hDlg, UINT ctrl)
{
	tstrings    strs;
	ulong       cnt  = SendDlgItemMessage(hDlg, ctrl, EM_GETLINECOUNT, 0, 0);

	for( size_t nbr  = 0; nbr < cnt; nbr++ )
	{
		size_t  idx  = SendDlgItemMessage(hDlg, ctrl, EM_LINEINDEX,  nbr, 0);
		size_t  len  = SendDlgItemMessage(hDlg, ctrl, EM_LINELENGTH, idx, 0);
		tchar*  txt  = new tchar[len+2];
		*(WORD*)txt  = len + 2;

		if( SendDlgItemMessage(hDlg, ctrl, EM_GETLINE, nbr, (LPARAM)txt) )
		{
			txt[len] = _T('\0');
			strs.push_back(txt);
		}

		delete [] txt;
	}

	return strs;
}

// ----------------------------------------------------------------------------
tstring dlg::GetCtlTxt(HWND hDlg, UINT ctrl)
{
	return main::GetWndText(GetDlgItem(hDlg, ctrl));
}

// ----------------------------------------------------------------------------
void dlg::SetCtlTxt(HWND hDlg, UINT ctrl, LPCTSTR text)
{
	SetDlgItemText(hDlg, ctrl, text);
}

// ----------------------------------------------------------------------------
void dlg::SetCtlTxt(HWND hDlg, UINT ctrl, ctstring& text)
{
	SetDlgItemText(hDlg, ctrl, text.c_str());
}

// ----------------------------------------------------------------------------
void dlg::SetIcon(HWND hDlg, UINT icoID, int thread)
{
	static  int    szs[] = { SM_CXSMICON, SM_CXICON };
	static  WPARAM wps[] = { ICON_SMALL,  ICON_BIG  };
	static  HICON  his[] = { NULL,        NULL      };
	int     size;

	for( size_t s = 0; s < SIZEOF(szs); s++ )
	{
		size   =  GetSystemMetrics(szs[s]);
		his[s] = (HICON)LoadImage(ghModule, MAKEINTRESOURCE(icoID), IMAGE_ICON, size, size, LR_SHARED);
		SendMessage(hDlg, WM_SETICON, wps[s], (LPARAM)his[s]);
	}

	Hook(thread, true, hDlg, his[0], his[1]);
}

// ----------------------------------------------------------------------------
void dlg::SndClick(HWND hDlg, UINT ctrl)
{
	SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(ctrl, BN_CLICKED), (LPARAM)GetDlgItem(hDlg, ctrl));
}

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
#include "support.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dlg
{

void Hook(int thread, bool on, HWND hWnd=NULL, HICON hIconSm=NULL, HICON hIconLg=NULL);

LRESULT CALLBACK CallWndProc(int nCode, WPARAM wParam, LPARAM lParam);

static tstring gAppname;
static HMODULE ghModule   =   NULL;
static HHOOK   ghCWHook[] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };
static DWORD   ghCWThrd[] = { 0,    0,    0,    0,    0,    0,    0,    0    };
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
int dlg::CreateModal(HINSTANCE hMod, HWND hPar, uint dlgID, DLGPROC proc, LPARAM param, HFONT hFontToUse)
{
	if( !main::IsVistaPlus() )
		return DialogBoxParam(hMod, MAKEINTRESOURCE(dlgID), hPar, proc, param);

	LPCDLGTEMPLATE pTmplt = Load(hMod, dlgID, hFontToUse);
	int            ret    = 0;

	if( pTmplt )
	{
		ret = DialogBoxIndirectParam(hMod, pTmplt, hPar, proc, param);

		GlobalFree((HGLOBAL)pTmplt);
	}
	else
		ret = DialogBoxParam(hMod, MAKEINTRESOURCE(dlgID), hPar, proc, param);

	return ret;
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
LPCDLGTEMPLATE dlg::Load(HINSTANCE hMod, uint dlgID, HFONT hFontToUse)
{
	if( !hFontToUse )
		return NULL;

	LOGFONTW                           lf;
	GetObject(hFontToUse, sizeof(lf), &lf);

	if( _wcsicmp(lf.lfFaceName, L"MS Shell Dlg")   == 0 ||
		_wcsicmp(lf.lfFaceName, L"MS Shell Dlg 2") == 0 )
		return NULL;

	BYTE*   ret   = NULL;
	HRSRC   hRes  = FindResource  (hMod, MAKEINTRESOURCE(dlgID), RT_DIALOG);
	HGLOBAL hGlb  = LoadResource  (hMod, hRes);
	DWORD   tmpsz = SizeofResource(hMod, hRes);
	BYTE*   pGlb  = (BYTE*)LockResource(hGlb);
	DWORD   magic = *(DWORD*)pGlb;
	bool    xtmp  = magic == 0xFFFF0001;
	size_t  offs  = 0; // offset passed fixed struct vars to variable menu, class, title, font var's data
	size_t  offf  = 0; // offset from start of font data to font typeface name

	if( xtmp )
	{
		#ifndef DLGTEMPLATEEX
		#pragma pack(push, 1)
		typedef struct
		{
			WORD   dlgVer;
			WORD   signature;
			DWORD  helpID;
			DWORD  exStyle;
			DWORD  style;
			WORD   cDlgItems;
			short  x;
			short  y;
			short  cx;
			short  cy;
		} DLGTEMPLATEEX;
		#pragma pack(pop)
		#endif

		DLGTEMPLATEEX* tmplt = (DLGTEMPLATEEX*)pGlb;

		if( (tmplt->style & DS_SETFONT)   == DS_SETFONT ||
			(tmplt->style & DS_SHELLFONT) == DS_SHELLFONT )
		{
			offs = sizeof(DLGTEMPLATEEX);
			offf = sizeof(short)*3; // point size, weight, italic
		}
	}
	else
	{
		DLGTEMPLATE* tmplt = (DLGTEMPLATE*)pGlb;

		if( (tmplt->style & DS_SETFONT)   == DS_SETFONT ||
			(tmplt->style & DS_SHELLFONT) == DS_SHELLFONT )
		{
			offs = sizeof(DLGTEMPLATE);
			offf = sizeof(short)*1; // point size
		}
	}

	if( offs )
	{
		WORD* pMenu     = (WORD*)(pGlb + offs);
		bool  hasNoMenu = *pMenu == 0x0000;
		bool  hasMenuID = *pMenu == 0xFFFF;
		WORD* pClass    =  pMenu +  1;

		if( hasNoMenu )
		{
			// nothing to do
		}
		else
		if( hasMenuID )
		{
			pClass++; // skip the menu string ID
		}
		else // skip the menu title string
		{
			LPCWSTR pString = (LPCWSTR)pMenu;
			pClass         +=  wcslen(pString) + 1;
		}

		bool  hasNoClass = *pClass == 0x0000;
		bool  hasClassID = *pClass == 0xFFFF;
		WORD* pTitle     =  pClass +  1;

		if( hasNoClass )
		{
			// nothing to do
		}
		else
		if( hasClassID )
		{
			pTitle++; // skip the class string ID
		}
		else // skip the class name string
		{
			LPCWSTR pString = (LPCWSTR)pClass;
			pTitle         +=  wcslen(pString) + 1;
		}

		bool  hasNoTitle = *pTitle == 0x0000;
		WORD* pFont      =  pTitle +  1;

		if( hasNoTitle )
		{
			// nothing to do
		}
		else // skip the title name string
		{
			LPCWSTR pString = (LPCWSTR)pTitle;
			pFont          +=  wcslen(pString);
		}

		LPWSTR fontName = (LPWSTR)((BYTE*)pFont + offf);

		if( _wcsicmp(fontName, L"MS Shell Dlg")   == 0 ||
			_wcsicmp(fontName, L"MS Shell Dlg 2") == 0 )
		{
			LOGFONTW lf;
			HDC      hDC       =  GetDC(0);
			int      osz       =  GetObject(hFontToUse, sizeof(lf), &lf);
			int      logPixelY =  GetDeviceCaps(hDC, LOGPIXELSY);
			int      ptSize    = -MulDiv(lf.lfHeight, 72, logPixelY);
			int      releaseok =  ReleaseDC(0, hDC);
			int      fnlenOld  =  wcslen(fontName);
			int      fnlenNew  =  wcslen(lf.lfFaceName);

			// make a new in-memory template containing the new facename

			if( fnlenNew == fnlenOld )
			{
				BYTE*  pDat = (BYTE*)GlobalAlloc(GMEM_FIXED, tmpsz);
				memcpy(pDat,   pGlb, tmpsz);

				fontName = (LPWSTR)((BYTE*)fontName - pGlb + pDat);
				pFont    = (WORD*) ((BYTE*)pFont    - pGlb + pDat);

				wcscpy(fontName, lf.lfFaceName);
				*pFont = ptSize;
				ret    = pDat;
			}
			else
			{
				int    fnlenDif = (fnlenNew - fnlenOld)*sizeof(WCHAR);
				int    fnobytes = (fnlenOld+1)*sizeof(WCHAR); // old facename # of bytes
				int    fnnbytes = (fnlenNew+1)*sizeof(WCHAR); // new facename # of bytes
				int    len1     = (BYTE*)fontName - pGlb;     // # bytes before old facename
				int    off2     =  len1           + fnobytes; // offset to bytes beyond old facename
				int    off3     =  len1           + fnnbytes; // offset to bytes beyond new facename
				int    len4     =  tmpsz          - off2;     // # bytes after old facename
				int    padold   =  off2 % sizeof(DWORD);      // # pad bytes needed after new facename
				int    padnew   =  off3 % sizeof(DWORD);      // # pad bytes needed after new facename

				off2           +=  padold;
				off3           +=  padnew;

				BYTE*  pDat     = (BYTE*)GlobalAlloc(GMEM_FIXED, tmpsz+fnlenDif+padnew);

				memcpy(pDat,       pGlb,          len1);      // template bytes before old facename
				memcpy(pDat+len1,  lf.lfFaceName, fnnbytes);  // template's new facename
				memcpy(pDat+off3,  pGlb+off2,     len4);      // template bytes after old facename

				pFont  = (WORD*)((BYTE*)pFont - pGlb + pDat);
				*pFont =  ptSize;
				ret    =  pDat;
			}
		}
	}

//	UnlockResource(hGlb);
	FreeResource(hGlb);

	return (LPCDLGTEMPLATE)ret;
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
void dlg::SetCtlTxt(HWND hDlg, UINT ctrl, ctstring& text)
{
	SetCtlTxt(hDlg, ctrl, text.c_str());
}

// ----------------------------------------------------------------------------
void dlg::SetCtlTxt(HWND hDlg, UINT ctrl, LPCTSTR text)
{
	SetDlgItemText(hDlg, ctrl, text);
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

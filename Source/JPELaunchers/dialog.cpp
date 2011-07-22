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

#include <shlobj.h>
#include "settings.h"
#include "sstring.h"
#include "system.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring dialog::GetCtlTabName(HWND hCtl)
{
	HWND hKid = GetWindow(GetParent(hCtl), GW_CHILD);

	while( hKid )
	{
		if( hKid != hCtl )
		{
			tstring name = GetWndClass(hKid);

			if( _tcsicmp(name.c_str(), WC_TABCONTROL) == 0 )
			{
				TCHAR  txt[80];
				TCITEM tci = { TCIF_TEXT, 0, 0, txt, SIZEOF(txt), 0, 0 };
				int    tab =   TabCtrl_GetCurSel(hKid);
				TabCtrl_GetItem(hKid, tab, &tci);
				return txt;
			}
		}

		hKid = GetWindow(hKid, GW_HWNDNEXT);
	}

	return _T("");
}

// ----------------------------------------------------------------------------
bool dialog::GetDlgItemChek(HWND hDlg, UINT id)
{
	return IsDlgButtonChecked(hDlg, id) == BST_CHECKED;
}

// ----------------------------------------------------------------------------
tstring dialog::GetWndClass(HWND hWnd)
{
	TCHAR   name[80];
	GetClassName(hWnd, name, SIZEOF(name));
	return  name;
}

// ----------------------------------------------------------------------------
tstring dialog::GetWndText(HWND hWnd)
{
//	TCHAR    text[4096];
//	GetWindowText(hWnd, text, SIZEOF(text));
//	return   text;

	return sstring::GetDlgItemText(hWnd, 0);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static HWND hTTip = NULL;

// ----------------------------------------------------------------------------
void dialog::KillHelp()
{
	if( hTTip ) DestroyWindow(hTTip);
	hTTip = NULL;
}

// ----------------------------------------------------------------------------
void dialog::ShowHelp(HWND hDlg, LPARAM lParam, bool useDlg)
{
	HELPINFO* pHI  = (HELPINFO*)lParam;
	tstring   txt  = sstring::GetDlgItemText(hDlg, pHI->iCtrlId);
	HWND      hCtl = GetDlgItem(hDlg, pHI->iCtrlId);

	if( !txt.size() && hTTip ) return; // guard against secondary calls for controls on a tab that's on a tab

	if( true ) // use the label or group box's text for edit and list boxes
	{
		static LPCTSTR classes[] = { _T("edit"),   _T("listbox"), _T("combobox") };
		static LPCTSTR labels [] = { _T("static"), _T("button"),  _T("static")   };

		tstring name = GetWndClass(hCtl);

		for( size_t c = 0; c < SIZEOF(classes); c++ )
		{
			if( _tcsicmp(name.c_str(), classes[c]) == 0 )
			{
				HWND    hPrv = GetWindow(hCtl, GW_HWNDPREV);
				tstring cprv = GetWndClass(hPrv);

				if( _tcsicmp(cprv.c_str(), labels[c]) == 0 )
					txt = GetWndText(hPrv);

				break;
			}
		}
	}

	if( hTTip ) DestroyWindow(hTTip);

	if( true ) // build the help identifier string based on the control's parentage
	{
		HWND    hPar = hDlg;
		tstring stab = GetCtlTabName(hCtl);
		if( stab.size() ) txt = stab + (txt.size() ? _T("\\") + txt : _T(""));

		while( hPar )
		{
			tstring text;
//			TCHAR   name[80];

//			GetClassName(hPar, name, SIZEOF(name));

			if( hPar == GetForegroundWindow() ) break;

//			tstring stab = GetCtlTabName(hPar);

			text = sstring::GetDlgItemText(hPar, 0);

			txt  = text + _T("\\") + txt;
			hPar = GetParent(hPar);
		}
	}

	if( true ) // strip out any unwanted chars, e.g., "&" and ":" and "..." and anything at the end that's in parens
	{
		static LPCTSTR strips[] = { _T("&"), _T(":"), _T("...") };
		size_t beg, end;

		for( size_t s = 0; s < SIZEOF(strips); s++ )
		{
			while( (beg = txt.find(strips[s])) != tstring::npos )
			{
				txt.erase(beg, lstrlen(strips[s]));
			}
		}

		beg = txt.find(_T("("));
		end = txt.find(_T(")"));

		if( beg && txt[beg-1] == _T(' ') && beg < end && end == txt.size()-1 )
		{
			txt.erase(beg-1, end-beg+2);
		}
	}

	if( useDlg )
		txt = GetWndText(hDlg) + _T("\\") + txt;

	#ifdef LAUNCHPAD
	tstring   msg  = txt.size() ? settings::GetTip(txt) : _T("");
	#else
	tstring   msg  = txt;
	#endif

//	tstring   hlp  = _T("No help available. If you want help to be displayed for this setting, add a line of:\\n\\n") + txt + _T("=help-text-here\\n\\nto the [Tooltips] section of JauntePE_launchapd.ini.");
	tstring   hlp  = settings::GetMsg(_T("No help available for \"%s\"."));
	msg            = msg == txt ? sstring::sprintf(hlp.c_str(), msg.c_str()) : msg;

/*	{
		tstring ods = _T("dialog::ShowHelp - ") + msg;
		OutputDebugString(ods.c_str());
	}*/

	RECT r;
	GetWindowRect(hCtl, &r);
	MapWindowPoints(NULL, hDlg, (POINT*)&r, 2);
	bool enabled   = IsWindowEnabled(hCtl) == TRUE;

	TOOLINFO    ti;
	ZeroMemory(&ti,  sizeof(ti));
	ti.cbSize      = sizeof(ti);
//	ti.uFlags      = TTF_IDISHWND | TTF_SUBCLASS    | TTF_TRANSPARENT;
	ti.uFlags      = TTF_SUBCLASS | TTF_TRANSPARENT | (enabled ? TTF_IDISHWND : 0);
	ti.hwnd        = hDlg;
	ti.uId         = (UINT)pHI->hItemHandle;
//	ti.rect.left   = r.left;
//	ti.rect.top    = r.top;
//	ti.rect.right  = r.right;
//	ti.rect.bottom = r.bottom;
	ti.rect        = r;
	ti.lpszText    = (LPTSTR)msg.c_str();

#ifdef _WIN2K
	DWORD exStyle  = WS_EX_TOPMOST;
	exStyle       |= system::IsOS2KPlus() ? WS_EX_NOACTIVATE : 0;
#else
	DWORD exStyle  = WS_EX_TOPMOST;
#endif

//	DWORD style    = WS_POPUP | TTS_NOPREFIX | TTS_BALLOON | TTS_ALWAYSTIP,
//	DWORD style    = WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP,
//	DWORD style    = WS_POPUP | TTS_ALWAYSTIP,
	DWORD style    = WS_POPUP | WS_VISIBLE | TTS_ALWAYSTIP;

	hTTip = CreateWindowEx(exStyle, TOOLTIPS_CLASS, NULL, style,
						   0, 0, 0, 0, hDlg, NULL, GetModuleHandle(NULL), NULL);
	if( hTTip )
	{
//		TEXTMETRIC tm;
//		HDC        hDC    = GetDC(NULL);
//		HGDIOBJ    hDCFnt = SelectObject(hDC, GetStockObject(DEFAULT_GUI_FONT));
//
//		GetTextMetrics(hDC, &tm);
//		SelectObject  (hDC,  hDCFnt);
//		ReleaseDC     (NULL, hDC);
//
//		const int acw     = tm.tmAveCharWidth;
//		const int ncpl    = 55;          // # of characters per line (on average)
//
//		const int nmspc   = 200;         // # of milli-seconds per character
//		const int ncint   = msg.size();  // # of characters in the tip
//		const int autopop = nmspc*ncint; // # of milli-seconds to display the tip
		const int autopop = 30000;
		const int initial = 0;           // want the tip to appear immediately
		const int reshow  = 0;           // doesn't apply for now
//		const int width   = ncpl*acw;    // tip window width in pixels
		const int width   = 275;

		SendMessage(hTTip, TTM_SETDELAYTIME,   TTDT_AUTOPOP, MAKELPARAM(autopop, 0));
		SendMessage(hTTip, TTM_SETDELAYTIME,   TTDT_INITIAL, MAKELPARAM(initial, 0));
		SendMessage(hTTip, TTM_SETDELAYTIME,   TTDT_RESHOW,  MAKELPARAM(reshow,  0));
		SendMessage(hTTip, TTM_ADDTOOL,        0, (LPARAM)&ti);
//		SendMessage(hTTip, TTM_UPDATETIPTEXT,  0, (LPARAM)&ti);
		SendMessage(hTTip, TTM_SETMAXTIPWIDTH, 0,  width);
		SendMessage(hTTip, TTM_ACTIVATE, TRUE, 0);

//		OutputDebugString(_T("dialog::ShowHelp - successfully created tooltip window"));
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void dialog::ShowLocale(HWND hDlg, bool tabbed)
{
	tstring sect   = GetWndText(hDlg);
	HWND    hChild = GetWindow (hDlg, GW_CHILD);
//	tstring wclass,  text, stab, csec;
	tstring wclass,  text;

	if( tabbed )
	{
		HWND hCtl = PropSheet_GetTabControl(GetParent(hDlg));
		if(  hCtl ) ShowLocaleTabs(hCtl);
	}

	text = settings::GetLocaleString(sect, _T("Title"), sect);
	SetWindowText(hDlg, text.c_str());

	while( hChild )
	{
		wclass = GetWndClass(hChild);

		if( wclass == _T("#32770") )
			ShowLocale (hChild);
		else
		if( wclass == _T("STATIC") || wclass == _T("BUTTON") )
		{
			text   =  GetWndText(hChild);
/*			stab   =  GetCtlTabName(hChild);
			csec   =  sect;

			if( stab.size() )
			{
				csec += _T("\\");
				csec += stab;
			}

			text   =  settings::GetLocaleString(csec, text, text);*/
			text   =  settings::GetLocaleString(sect, text, text);

			SetWindowText(hChild, text.c_str());
		}

		hChild = GetWindow(hChild, GW_HWNDNEXT);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void dialog::ShowLocaleTabs(HWND hCtl, LPCTSTR prefix)
{
	int     num =   TabCtrl_GetItemCount(hCtl);
	TCITEM  tci = { TCIF_TEXT, 0, 0, 0, 0, 0, 0 };
	tstring sect, text;
	TCHAR   txt[80];

	for( int tab = 0; tab < num; tab++ )
	{
		tci.pszText    = txt;
		tci.cchTextMax = SIZEOF(txt);

		TabCtrl_GetItem(hCtl, tab, &tci);

		sect           = prefix ? tstring(prefix) + _T("\\") + txt :  txt;
		text           = settings::GetLocaleString(sect, _T("Title"), txt);
		tci.pszText    = (LPTSTR)text.c_str();

		TabCtrl_SetItem(hCtl, tab, &tci);
	}
}

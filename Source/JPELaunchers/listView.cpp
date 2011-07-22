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
#include "listView.h"
#include "system.h"
#include "shell.h"
//#include <shlwapi.h>

HINSTANCE listView::hInst;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
listView::listView()
{
	hCtl      = NULL;
	wstyle    = WS_CHILD;
	wexStyle  = 0;
#ifdef _WINXP
	vstyle    = LV_VIEW_ICON;
#else
	vstyle    = 0;
#endif
	lstyle    = 0;
	lexStyle  = 0;
	showText  = false;
	smallIcon = false;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void listView::Styles(DWORD _wstyle, DWORD _wexStyle, DWORD _vstyle, DWORD _lstyle, DWORD _lexStyle, bool _showText, bool _smallIcon)
{
	wstyle    = _wstyle | WS_CHILD;
	wexStyle  = _wexStyle;
	vstyle    = _vstyle;
	lstyle    = _lstyle;
	lexStyle  = _lexStyle;
	showText  = _showText;
	smallIcon = _smallIcon;
}

// ----------------------------------------------------------------------------
void listView::Create(HWND hPar, int id, int x, int y, int w, int h)
{
	INITCOMMONCONTROLSEX  icce = { sizeof(icce), ICC_LISTVIEW_CLASSES };
	InitCommonControlsEx(&icce);

/*	switch( vstyle )
	{
	case LV_VIEW_ICON:      wstyle |= LVS_ICON;      break;
	case LV_VIEW_SMALLICON: wstyle |= LVS_SMALLICON; break;
	case LV_VIEW_LIST:      wstyle |= LVS_LIST;      break;
	case LV_VIEW_DETAILS:   wstyle |= LVS_REPORT;    break;
	}*/

	hCtl = CreateWindowEx(wexStyle, WC_LISTVIEW, NULL, wstyle | lstyle,
						  x, y, w, h, hPar, (HMENU)id, hInst, NULL);

	SetView(vstyle);

	SetExtendedListViewStyle(lexStyle);
}

// ----------------------------------------------------------------------------
void listView::Attach(HWND hWnd)
{
	hCtl = hWnd;
}

// ----------------------------------------------------------------------------
void listView::Delete()
{
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void listView::DropLite(int item) const
{
	SetItemState(-1, 0, LVIS_DROPHILITED);

	if( item != -1 )
	{
		SetItemState (item, LVIS_DROPHILITED, LVIS_DROPHILITED);
		EnsureVisible(item, FALSE);
	}

	if( GetFocus() ) SetFocus(hCtl);
}

// ----------------------------------------------------------------------------
int listView::GetParam(int item) const
{
	LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	return GetItem(lvi) ? lvi.lParam : -1;
}

// ----------------------------------------------------------------------------
void listView::SetParam(int item, LPARAM lParam) const
{
	LVITEM  lvi = { LVIF_PARAM, item, 0, 0, 0, NULL, 0, 0, lParam, 0, 0, 0, 0 };
	SetItem(lvi);
}

// ----------------------------------------------------------------------------
void listView::Select(int item) const
{
	SetSelectionMark(item);
	SetItemState    (item, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
//	SetItemState    (item, LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	EnsureVisible   (item, FALSE);

	if( GetFocus() ) SetFocus(hCtl);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD listView::ApproxViewRect(int w, int h, int c) const
{
	return ListView_ApproximateViewRect(hCtl, w, h, c);
}

// ----------------------------------------------------------------------------
bool listView::DeleteAllItems() const
{
	return ListView_DeleteAllItems(hCtl) == TRUE;
}

// ----------------------------------------------------------------------------
bool listView::DeleteItem(int i) const
{
	return ListView_DeleteItem(hCtl, i) == TRUE;
}

// ----------------------------------------------------------------------------
bool listView::EnsureVisible(int i, bool partial) const
{
	return ListView_EnsureVisible(hCtl, i, partial ? TRUE : FALSE) == TRUE;
}

// ----------------------------------------------------------------------------
bool listView::GetCheckState(int i) const
{
	return ListView_GetCheckState(hCtl, i) == TRUE;
}

// ----------------------------------------------------------------------------
int listView::GetCountPerPage() const
{
	return ListView_GetCountPerPage(hCtl);
}

// ----------------------------------------------------------------------------
HIMAGELIST listView::GetImageList(int il) const
{
	return ListView_GetImageList(hCtl, il);
}

// ----------------------------------------------------------------------------
bool listView::GetItem(LVITEM& lvi) const
{
	return ListView_GetItem(hCtl, &lvi) == TRUE;
}

// ----------------------------------------------------------------------------
int listView::GetItemCount() const
{
	return ListView_GetItemCount(hCtl);
}

// ----------------------------------------------------------------------------
POINT listView::GetItemPosition(int i) const
{
	POINT  pt;
	ListView_GetItemPosition(hCtl, i, &pt);
	return pt;
}

// ----------------------------------------------------------------------------
bool listView::GetItemPosition(int i, POINT& pt) const
{
	return ListView_GetItemPosition(hCtl, i, &pt) == TRUE;
}

// ----------------------------------------------------------------------------
RECT listView::GetItemRect(int i, int c) const
{
	RECT   r;
	ListView_GetItemRect(hCtl, i, &r, c);
	return r;
}

// ----------------------------------------------------------------------------
bool listView::GetItemRect(int i, RECT& r, int c) const
{
	return ListView_GetItemRect(hCtl, i, &r, c) == TRUE;
}

// ----------------------------------------------------------------------------
DWORD listView::GetItemSpacing() const
{
	return ListView_GetItemSpacing(hCtl, smallIcon ? TRUE : FALSE);
}

// ----------------------------------------------------------------------------
tstring listView::GetItemText(int i, int s) const
{
	TCHAR  text[MAX_PATH];
	ListView_GetItemText(hCtl, i, s, text, SIZEOF(text));
	return text;
}

// ----------------------------------------------------------------------------
POINT listView::GetOrigin() const
{
	POINT  pt;
	ListView_GetOrigin(hCtl, &pt);
	return pt;
}

// ----------------------------------------------------------------------------
bool listView::GetOrigin(POINT& pt) const
{
	return ListView_GetOrigin(hCtl, &pt) == TRUE;
}

// ----------------------------------------------------------------------------
int listView::GetSelectedCount() const
{
	return ListView_GetSelectedCount(hCtl);
}

// ----------------------------------------------------------------------------
int listView::GetSelectionMark() const
{
	return ListView_GetSelectionMark(hCtl);
}

// ----------------------------------------------------------------------------
HWND listView::GetToolTips() const
{
	return ListView_GetToolTips(hCtl);
}

// ----------------------------------------------------------------------------
int listView::GetTopIndex() const
{
	return ListView_GetTopIndex(hCtl);
}

// ----------------------------------------------------------------------------
RECT listView::GetViewRect() const
{
	RECT   r;
	ListView_GetViewRect(hCtl, &r);
	return r;
}

// ----------------------------------------------------------------------------
bool listView::GetViewRect(RECT& r) const
{
	return ListView_GetViewRect(hCtl, &r) == TRUE;
}

// ----------------------------------------------------------------------------
int listView::InsertColumn(int c, LVCOLUMN& lvc) const
{
	return ListView_InsertColumn(hCtl, c, &lvc);
}

// ----------------------------------------------------------------------------
int listView::InsertItem(LVITEM& lvi) const
{
	return ListView_InsertItem(hCtl, &lvi);
}

// ----------------------------------------------------------------------------
bool listView::RedrawItems(int f, int l) const
{
	return ListView_RedrawItems(hCtl, f, l == -1 ? ListView_GetItemCount(hCtl) : l) == TRUE;
}

// ----------------------------------------------------------------------------
bool listView::SetBkColor(COLORREF c) const
{
	return ListView_SetBkColor(hCtl, c) == TRUE;
}

// ----------------------------------------------------------------------------
bool listView::SetCheckState(int i, bool check) const
{
	return SetItemState(i, INDEXTOSTATEIMAGEMASK(check ? 2 : 1), LVIS_STATEIMAGEMASK);
}

// ----------------------------------------------------------------------------
bool listView::SetColumnWidth(int c, int w) const
{
	return ListView_SetColumnWidth(hCtl, c, w) == TRUE;
}

// ----------------------------------------------------------------------------
HCURSOR listView::SetHotCursor(HCURSOR hCursor) const
{
	return ListView_SetHotCursor(hCtl, hCursor);
}

// ----------------------------------------------------------------------------
DWORD listView::SetHoverTime(DWORD ht) const
{
	return ListView_SetHoverTime(hCtl, ht);
}

// ----------------------------------------------------------------------------
DWORD listView::SetIconSpacing(int x, int y) const
{
	return ListView_SetIconSpacing(hCtl, x, y);
}

// ----------------------------------------------------------------------------
HIMGL listView::SetImageList(HIMGL hIL, int il) const
{
	return ListView_SetImageList(hCtl, hIL, il);
}

// ----------------------------------------------------------------------------
bool listView::SetItem(LVITEM& lvi) const
{
	return ListView_SetItem(hCtl, &lvi) == TRUE;
}

// ----------------------------------------------------------------------------
bool listView::SetItemState(int i, UINT s, UINT m) const
//bool listView::SetItemState(int item, UINT state, UINT mask) const
{
//	return ListView_SetItemState(hCtl, i, s, m) == TRUE;
//	bool ret = ListView_SetItemState(hCtl, i, s, m) == TRUE;
//	return ret;
	LVITEM lvi = { 0, i, 0, s, m, 0, 0, 0, 0, 0, 0, 0, 0 };
	return SendMessage(hCtl, LVM_SETITEMSTATE, (WPARAM)i, (LPARAM)&lvi) == TRUE;
//	return ListView_SetItemState(hCtl, item, state, mask) == TRUE;
}

// ----------------------------------------------------------------------------
void listView::SetItemText(int i, int s, LPCTSTR t) const
{
	ListView_SetItemText(hCtl, i, s, (LPTSTR)t);
}

// ----------------------------------------------------------------------------
int listView::SetSelectionMark(int i) const
{
	return ListView_SetSelectionMark(hCtl, i);
}

// ----------------------------------------------------------------------------
bool listView::SetTextBkColor(COLORREF c) const
{
	return ListView_SetTextBkColor(hCtl, c) == TRUE;
}

#ifdef _WINXP
// ----------------------------------------------------------------------------
bool listView::SetTileViewInfo(LVTILEVIEWINFO& tvi) const
{
	return ListView_SetTileViewInfo (hCtl, &tvi) == TRUE;
}
#endif

// ----------------------------------------------------------------------------
HWND listView::SetToolTips(HWND hTips) const
{
	return ListView_SetToolTips(hCtl, hTips);
}

// ----------------------------------------------------------------------------
bool listView::SortItems(PFNLVCOMPARE CompareFunc, LPARAM lParam) const
{
	return ListView_SortItems(hCtl, CompareFunc, lParam) == TRUE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void listView::SetExtendedListViewStyle(DWORD _lexStyle)
{
	lexStyle = _lexStyle;
	ListView_SetExtendedListViewStyle(hCtl, _lexStyle);
}

// ----------------------------------------------------------------------------
void listView::SetListViewStyle(DWORD _lstyle)
{
	lstyle = _lstyle;

	if( hCtl && IsWindow(hCtl) )
	{
		DWORD style = GetWindowLong(hCtl, GWL_STYLE);

		wstyle = style & ~(LVS_ALIGNMASK | LVS_TYPESTYLEMASK | LVS_TYPEMASK);
		style  = style & ~(LVS_ALIGNMASK | LVS_TYPESTYLEMASK);
		style  = style |   lstyle;

		SetWindowLong(hCtl, GWL_STYLE, style);
	}
}

// ----------------------------------------------------------------------------
int listView::SetView(DWORD v)
{
	vstyle = v;

	if( hCtl && IsWindow(hCtl) )
	{
#ifdef _WINXP
		if( system::IsOSXPPlus() )
			return ListView_SetView(hCtl, vstyle);
#endif

		DWORD style = GetWindowLong(hCtl, GWL_STYLE);

		wstyle = style & ~(LVS_TYPEMASK | LVS_ALIGNMASK | LVS_TYPESTYLEMASK);
		style  = style & ~(LVS_TYPEMASK);

#ifdef _WINXP
		switch( v )
		{
		case LV_VIEW_ICON:      style |= LVS_ICON;      break;
		case LV_VIEW_SMALLICON: style |= LVS_SMALLICON; break;
		case LV_VIEW_LIST:      style |= LVS_LIST;      break;
		case LV_VIEW_DETAILS:   style |= LVS_REPORT;    break;
		default:                return   -1;
		}
#endif

		SetWindowLong(hCtl, GWL_STYLE, style);
	}

	return 1;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int listView::GetItem(const POINT& sp, int sel) const
{
	POINT      ip;
	int        icow, icoh;

	POINT      pos = sp;
	int        ret = sel;
	RECT       wr  = system::WindowRect(hCtl);
	HIMAGELIST hIL = GetImageList(smallIcon ? LVSIL_SMALL : LVSIL_NORMAL);
	bool       ok1 = ImageList_GetIconSize(hIL,  &icow, &icoh) == TRUE;
	int        n   = GetItemCount();
	POINT      vo  = GetOrigin();

	pos.x += vo.x;
	pos.y += vo.y;

	for( int i = 0; i < n; i++ )
	{
		ip = GetItemPosition(i);

		if( pos.x >= ip.x+wr.left && pos.x <= ip.x+wr.left+icow &&
			pos.y >= ip.y+wr.top  && pos.y <= ip.y+wr.top +icow )
		{
			ret = i;
			break;
		}
	}

	return ret;
}

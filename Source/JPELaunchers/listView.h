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
#ifndef _listView_h_
#define _listView_h_

#include "frameWork.h"
#include <shlobj.h>

// missing from mingw32 commctrl.h
#ifndef _MSC_VER

#if   (_WIN32_IE >= 0x0400)
#define LVN_HOTTRACK      (LVN_FIRST-21)
#endif

#if   (_WIN32_WINNT >= 0x501)
#define LV_VIEW_ICON       0x0000
#define LV_VIEW_DETAILS    0x0001
#define LV_VIEW_SMALLICON  0x0002
#define LV_VIEW_LIST       0x0003
#define LV_VIEW_TILE       0x0004
#define LV_VIEW_MAX        0x0004

#define LVTVIF_AUTOSIZE    0x00000000
#define LVTVIF_FIXEDWIDTH  0x00000001
#define LVTVIF_FIXEDHEIGHT 0x00000002
#define LVTVIF_FIXEDSIZE   0x00000003

#define LVTVIM_TILESIZE    0x00000001
#define LVTVIM_COLUMNS     0x00000002
#define LVTVIM_LABELMARGIN 0x00000004

typedef struct tagLVTILEVIEWINFO
{
	UINT cbSize;
	DWORD dwMask;     //LVTVIM_*
	DWORD dwFlags;    //LVTVIF_*
	SIZE sizeTile;
	int  cLines;
	RECT rcLabelMargin;
} LVTILEVIEWINFO, *PLVTILEVIEWINFO;

#ifndef LVM_SETVIEW
#define LVM_SETVIEW         (LVM_FIRST + 142)
#endif

#ifndef ListView_SetView
#define ListView_SetView(hwnd, iView) \
    (DWORD)SNDMSG((hwnd), LVM_SETVIEW, (WPARAM)(DWORD)iView, 0)
#endif

#ifndef LVM_SETTILEVIEWINFO
#define LVM_SETTILEVIEWINFO (LVM_FIRST + 162)
#endif

#ifndef ListView_SetTileViewInfo
#define ListView_SetTileViewInfo(hwnd, ptvi) \
    SNDMSG((hwnd), LVM_SETTILEVIEWINFO, 0, (LPARAM)ptvi)
#endif
#endif

#endif

#define LRES  LRESULT
#define CBACK CALLBACK
#define HINST HINSTANCE
#define HCURS HCURSOR
#define HIMGL HIMAGELIST
#define CMPFN PFNLVCOMPARE

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class listView
{
public:
	listView();

	static void  Init(HINST _hInstance) { hInst = _hInstance; };
	static HINST hInstance()            { return hInst; };

	void    Styles(DWORD _wstyle, DWORD _wexStyle, DWORD _vstyle, DWORD _lstyle, DWORD _lexStyle, bool _showText, bool _smallIcon);
	void    Create(HWND hPar, int id, int x, int y, int w, int h);
	void    Attach(HWND hWnd);
	void    Delete();

	void    DropLite(int item)                const;
	int     GetParam(int item)                const;
	void    SetParam(int item, LPARAM lParam) const;
	void    Select  (int item)                const;

	DWORD   ApproxViewRect  (int w, int h, int c)          const;
	bool    DeleteAllItems  ()                             const;
	bool    DeleteItem      (int i)                        const;
	bool    EnsureVisible   (int i, bool partial)          const;
	bool    GetCheckState   (int i)                        const;
	int     GetCountPerPage ()                             const;
	HIMGL   GetImageList    (int il)                       const;
	bool    GetItem         (LVITEM& lvi)                  const;
	int     GetItemCount    ()                             const;
	POINT   GetItemPosition (int i)                        const;
	bool    GetItemPosition (int i, POINT& pt)             const;
	RECT    GetItemRect     (int i, int c)                 const;
	bool    GetItemRect     (int i, RECT& r, int c)        const;
	DWORD   GetItemSpacing  ()                             const;
	tstring GetItemText     (int i, int s)                 const;
	POINT   GetOrigin       ()                             const;
	bool    GetOrigin       (POINT& pt)                    const;
	int     GetSelectedCount()                             const;
	int     GetSelectionMark()                             const;
	HWND    GetToolTips     ()                             const;
	int     GetTopIndex     ()                             const;
	RECT    GetViewRect     ()                             const;
	bool    GetViewRect     (RECT& r)                      const;
	int     InsertColumn    (int c, LVCOLUMN& lvc)         const;
	int     InsertItem      (LVITEM& lvi)                  const;
	bool    RedrawItems     (int f=0, int l=-1)            const;
	bool    SetBkColor      (COLORREF c)                   const;
	bool    SetCheckState   (int i, bool check)            const;
	bool    SetColumnWidth  (int c, int w)                 const;
	HCURS   SetHotCursor    (HCURSOR hCursor)              const;
	DWORD   SetHoverTime    (DWORD ht)                     const;
	DWORD   SetIconSpacing  (int x, int y)                 const;
	HIMGL   SetImageList    (HIMGL hIL, int il)            const;
	bool    SetItem         (LVITEM& lvi)                  const;
	bool    SetItemState    (int i, UINT s, UINT m)        const;
	void    SetItemText     (int i, int s, LPCTSTR t)      const;
	int     SetSelectionMark(int i)                        const;
	bool    SetTextBkColor  (COLORREF c)                   const;

#ifdef _WINXP
	bool    SetTileViewInfo (LVTILEVIEWINFO& tvi)          const;
#endif

	HWND    SetToolTips     (HWND hTips)                   const;
	bool    SortItems       (CMPFN Compare, LPARAM lParam) const;

	void    SetExtendedListViewStyle(DWORD _lexStyle);
	void    SetListViewStyle(DWORD _lstyle);
	int     SetView         (DWORD v);

	HWND    hWnd() const { return hCtl; };

protected:
	int     GetItem(const POINT& pos, int sel) const;

private:
	static HINST hInst;

	HWND   hCtl;
	DWORD  wstyle;
	DWORD  wexStyle;
	DWORD  vstyle;
	DWORD  lstyle;
	DWORD  lexStyle;
	bool   showText;
	bool   smallIcon;
};

#endif

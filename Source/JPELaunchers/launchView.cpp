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
#ifdef   LAUNCHPAD

#include "app.h"
#include "resource.h"
#include "launchView.h"
#include "propsDlg.h"
#include "settings.h"
#include "version.h"
#include "system.h"
#include "shell.h"

#include <ctype.h>
#include <stdlib.h>
#include <time.h>
//#include <shlwapi.h>

#define OLDPROCPROP    _T("OldProcProp")
#define LAUNCHVIEWPROP _T("LaunchViewProp")

// ----------------------------------------------------------------------------
launchView::launchView()
{
	smallicon  = false;
	showicon   = true;
	showlist   = false;
	showsmall  = false;
	showtext   = false;
	showreport = false;
	showmenu   = false;
	showpanel  = false;
	showscrl   = true;
	pApps      = NULL;
	gpIni      = NULL;
	selApp     = -1;
	loading    = true;
	group      = 0;
}

// ----------------------------------------------------------------------------
void launchView::Init(bool _smallicon, bool _showicon, bool _showlist, bool _showsmall, bool _showtext, bool _showreport, bool _showmenu, bool _showpanel, bool _showscrl)
{
	smallicon  = _smallicon;
	showicon   = _showicon;
	showlist   = _showlist;
	showsmall  = _showsmall;
	showtext   = _showtext;
	showreport = _showreport;
	showmenu   = _showmenu;
	showpanel  = _showpanel;
	showscrl   = _showscrl;

	if( showmenu || showpanel ) showtext = true;
}

// ----------------------------------------------------------------------------
void launchView::Create(HWND hPar, appList* _pApps, profile* _gpIni, int id, int x, int y, int w, int h)
{
	pApps = _pApps;
	gpIni = _gpIni;

	int   icos     = GetSystemMetrics(SM_CXSMICON);
	int   icol     = GetSystemMetrics(SM_CXICON);
	int   icow     = smallicon ?   icos : icol;

	bool  menu     =  showmenu ||  showpanel;
	bool  normal   = !showlist && !showsmall && !showreport && !menu;

	DWORD vstyle   = 0;
	DWORD lstyle   = 0;
	DWORD lexStyle = 0;

	listView::Styles(WS_CHILD | WS_GROUP | WS_TABSTOP, menu ? 0 : WS_EX_CLIENTEDGE,
					 vstyle, lstyle, lexStyle, showtext, smallicon);

	listView::Create(hPar, id, x, y, w, h);

#ifdef _WINXP
	if( showpanel && system::IsOSXPPlus() )
	{
		LVTILEVIEWINFO  tvi = { sizeof(tvi), LVTVIM_TILESIZE, LVTVIF_FIXEDSIZE, w, icow+icow/8, 1, 0, 0, 0, 0 };
		SetTileViewInfo(tvi);
	}
#endif

	if( !showtext )
	{
		int icom = icow/8;
		int icot = 0;

		SetIconSpacing(icow+icom, icow+icom+icot);
	}

	SetDisplayMode(smallicon, showicon, showlist, showsmall, showtext, showreport, showmenu, showpanel, showscrl);

	if( showreport )
	{
		LVCOLUMN lvc = {  LVCF_FMT | LVCF_ORDER | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH,  LVCFMT_LEFT, w, _T("Name"), 0, 0, 0, 0 };
		InsertColumn  (0, lvc);
		SetColumnWidth(0, LVSCW_AUTOSIZE);
	}

	if( menu )
	{
		LVCOLUMN lvc = { LVCF_WIDTH, 0, w, 0, 0, 0, 0, 0 };
		InsertColumn(0,  lvc);
		SetHoverTime(1);
		SetHotCursor(LoadCursor(NULL, IDC_ARROW));
	}

	if( showpanel )
	{
		SetBkColor(CLR_NONE);
		SetTextBkColor(CLR_NONE);
	}
	else if( showreport )
	{
		HDC      hDC   = GetDC(hPar);
		COLORREF color = GetPixel(hDC, x, y);
		color          = RGB(GetRValue(color), GetGValue(color), GetBValue(color));
		SetBkColor(color);
		SetTextBkColor(CLR_NONE);
		ReleaseDC(hPar, hDC);
	}
	else
	{
		SetBkColor(CLR_NONE);
		SetTextBkColor(CLR_NONE);
	}

	WNDPROC oldProc = (WNDPROC)GetWindowLong(hWnd(), GWL_WNDPROC);

	SetProp      (hWnd(), LAUNCHVIEWPROP, this);
	SetProp      (hWnd(), OLDPROCPROP,   (HANDLE)oldProc);
	SetWindowLong(hWnd(), GWL_WNDPROC,   (LONG)  SubclassProc);

	LoadStart();
}

// ----------------------------------------------------------------------------
void launchView::LoadStart()
{
	LockWindowUpdate(hWnd());
	loading = true;
}

// ----------------------------------------------------------------------------
void launchView::LoadStop()
{
	loading = false;

	if( showreport )
		SetColumnWidth(0, LVSCW_AUTOSIZE);

	LockWindowUpdate(NULL);
}

// ----------------------------------------------------------------------------
void launchView::Delete()
{
	listView::Delete();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchView::DisplayGroup(int newGroup)
{
	listApp la;
	int     app  = 0;
	int     item = 0;

	group = newGroup;

	LoadStart();
	DeleteAllItems();

	while( pApps->GetInfo(app, -1, la, true) )
	{
		if( (!showpanel && la.groupIn == group) || (showpanel && la.panelpin) )
		{
			Add(item, app, la, la.SortID());
			item++;
		}

		app++;
	}

	LoadStop();

	if( GetItemCount() )
	{
		Select(0);
		Sort();
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int launchView::Add(LPCTSTR spath, bool grouper)
{
	tstring name, vol, ser;
	TCHAR   path  [MAX_PATH];
	TCHAR   drv  [_MAX_DRIVE], dir  [_MAX_DIR],  fnm  [_MAX_FNAME], ext[_MAX_EXT];
	TCHAR   w1path[MAX_PATH],  w2path[MAX_PATH], w3path[MAX_PATH];
	int     item             = -1;

	_tcscpy(path, spath);
	_tsplitpath(path, drv, dir, fnm, ext);
	name = fnm;

	if( !grouper )
	{
		tstring  version;
		tstrings information;
		system::ExeVerInfo(spath, version, information);
		if( information[viFileDescription].size() )
			name = information[viFileDescription];
	}

	if( !grouper )
	{
		GetWindowsDirectory(w1path, SIZEOF(w1path));
		GetSystemDirectory (w2path, SIZEOF(w2path));
		SHGetSpecialFolderPath(NULL, w3path, CSIDL_PROGRAM_FILES, FALSE);

		if( _tcsnicmp(spath, w3path, lstrlen(w3path)) == 0 )
		{
			_tcscpy(path, _T("%ProgramFiles%\\"));
			_tcscat(path, spath+lstrlen(w3path)+1);
		}
		else
		if( _tcsnicmp(spath, w2path, lstrlen(w2path)) == 0 )
		{
			_tcscpy(path, _T("%System%\\"));
			_tcscat(path, spath+lstrlen(w2path)+1);
		}
		else
		if( _tcsnicmp(spath, w1path, lstrlen(w1path)) == 0 )
		{
			_tcscpy(path, _T("%Windows%\\"));
			_tcscat(path, spath+lstrlen(w1path)+1);
		}
		else
		{
			if( settings::gRelPath )
			{
//				TCHAR tmppath[MAX_PATH];
//				if( PathRelativePathTo(tmppath, settings::IniDir().c_str(), FILE_ATTRIBUTE_DIRECTORY, spath, 0) )
//					_tcscpy(path, tmppath);
				tstring tmppath = system::PathAbsToRel(settings::IniDir(), true, spath, false);
				if( tmppath.size() ) _tcscpy(path, tmppath.c_str());
			}

			if( path[0] != _T('.') )
			{
				tstring vol, ser;
				if( !system::VolumeInfo(path[0], vol, ser) )
					path[0]  = _T('?'); // show that it's on another device & it's removable
			}
		}
	}

	while( (item = pApps->FindName(name.c_str(), group)) != -1 )
	{
		tstring sname = tstring(_T("Copy of ")) + pApps->GetName(item, group);
		name =  sname;
	}

	listApp la;
	la.name = name;

	if( grouper )
	{
		time_t t;
		la.path            = la.parms          = la.volume         = la.serialno       = _T("");
		la.options.redMisc = la.options.redMSI = la.options.redReg = la.options.redFS  =
		la.options.appReg  = la.options.appFS  = la.options.memReg = la.options.runScr =
		la.options.exeDir  = false;
		la.noplugins       = la.panelpin       = false;
		la.groupIn         = group;
		la.groupID         = (int)time(&t);
	}
	else
	{
		la.path             = path;
		la.parms            = _T("");
		la.volume           = vol;
		la.serialno         = ser;
		la.options.redMisc  = true;
		la.options.redMSI   = true;
		la.options.redReg   = settings::gUseReg;
		la.options.redFS    = settings::gUseFS;
		la.options.appReg   = settings::gAppReg;
		la.options.appFS    = settings::gAppFS;
		la.options.memReg   = settings::gMemReg;
		la.options.filReg   = settings::gFilReg;
		la.options.runScr   = settings::gRunScr;
		la.options.exeDir   = settings::gExeDir;
//		la.options.defCLE   = false;
		la.noplugins        = false;
		la.logrun           = 0;
		la.pipeonly         = false;
		la.injectonly       = false;
		la.regMerge         = false;
		la.regIgnDel        = false;
		la.excAppDir        = false;
		la.wfsMerge         = false;
		la.stopMRU          = false;
		la.fakedrvs         = false;
		la.panelpin         = false;
		la.groupIn          = group;
		la.groupID          = 0;
	}

	item = pApps->Add(la);

	if( settings::gIcons )
	{
		int app = pApps->GetSort(item, group);
		Add(item, item, la, app);
	}

	return item;
}

// ----------------------------------------------------------------------------
void launchView::Add(int item, int image, listApp& la, int lParam)
{
	bool    grouper =   la.groupID > 0;
	LPCTSTR name    =   la.name.c_str();
	LPCTSTR icoPath =   grouper  ? _T(".\\Data\\group.ico") : la.path.c_str();
	LPCTSTR vol     =   la.volume.c_str();
	LPCTSTR ser     =   la.serialno.c_str();
	LPCTSTR ipath   =   icoPath;
	LVITEM  lvi     = { LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	lvi.pszText     =   showtext ? (LPTSTR)name : (LPTSTR)NULL;
	lvi.iImage      =   la.icon;
	lvi.lParam      =   lParam;

	if( !loading )
	{
		TCHAR   ePath[MAX_PATH], wPath[MAX_PATH], iPath[MAX_PATH];
		tstring spath = settings::GetFullPath(icoPath);

		if( _tcsicmp(icoPath+lstrlen(icoPath)-4, _T(".ico")) == 0 )
		{
		}
		else
		if( _tcsicmp(icoPath+lstrlen(icoPath)-4, _T(".lnk")) == 0 )
		{
			int ico = 0;
			shell::GetLinkInfo(spath.c_str(), ePath, wPath, NULL, NULL, iPath, &ico);
			ipath = *iPath ? iPath : ePath;
		}
		else if( icoPath && *icoPath != _T('?') && !system::PathIsExecutable(spath.c_str()) )
		{
			FindExecutable(icoPath, settings::IniDir().c_str(), iPath);
			ipath = iPath;
		}
	}

	if( !loading )
	{
		lvi.iImage = SetIcon(ipath, -1, vol, ser);
		la.icon    = lvi.iImage;
		pApps->SetInfo(item, group, la, true, false, false);
	}

	item = InsertItem(lvi);

	if( !loading )
	{
		if( showreport )
			SetColumnWidth(0, LVSCW_AUTOSIZE);

		RedrawItems();
		UpdateWindow(hWnd());
	}
}

// ----------------------------------------------------------------------------
void launchView::Context(HWND hPar, int icon, POINT p, int id) const
{
	const UINT item[] = {     'A',                   'G',             0,         'L',               'B',                          'D',                          'P',                      'C',                 VK_DELETE,      0,         'R',                      'S',                   'H',              0,          'X'        };
	LPCTSTR    text[] = { _T("&Add...\\tA"), _T("Add &Group...\\tG"), NULL,  _T("&Launch\\tL"), _T("&Build Portable...\\tB"), _T("&Discover Usage...\\tD"), _T("&Properties...\\tP"), _T("&Clone...\\tC"), _T("Remove\\tDel"), NULL,  _T("&Refresh Icons\\tR"), _T("&Settings...\\tS"), _T("About...\\tF1"), NULL,  _T("E&xit\\tX") };
	const bool test[] = {      false,            false,               false,      true,              true,                         true,                         false,                    false,              false,          false,      false,                    false,                 false,           false,     false       };
	const bool selo[] = {      false,            false,               false,      true,              false,                        false,                        true,                     true,               true,           true,       false,                    false,                 false,           false,     false       };
	const bool show[] = {      true,             false,               true,       true,              true,                         true,                         true,                     true,               true,           true,       true,                     true,                  false,           true,      true        };
	HMENU      hMenu  = CreatePopupMenu();
	bool       select = icon   != -1;
//	int        def    = select ?   3  :  0;
	UINT       def    = select ?  'L' : 'A';
	tstring    txts;

	for( size_t i = 0; i < SIZEOF(item); i++ )
	{
		if( show[i] && (select || (!select && !selo[i])) )
//		if( select || (!select && !selo[i]) )
		{
			UINT flags = item[i] ? MF_STRING : MF_SEPARATOR;

			if( select && test[i] )
			{
				tstring vol, ser;
				tstring spath = pApps->GetPath(icon, group, vol, ser);
				tstring dpath = appList::FindDriveLetter(spath, vol.c_str(), ser.c_str());
				tstring fpath = settings::GetFullPath(dpath);
				bool    okay  = system::PathExists(fpath);
				flags        |= okay                    ? MF_ENABLED : MF_GRAYED;
				def           = def == item[i] && !okay ? 'P'        : def;
			}

			if( item[i] )
				txts = settings::GetMnu(text[i]);

			AppendMenu(hMenu, flags, item[i], item[i] ? txts.c_str() : _T(""));
		}
	}

//	SetMenuDefaultItem(hMenu, def, TRUE);
	SetMenuDefaultItem(hMenu, def, FALSE);

	int cmd = TrackPopupMenu(hMenu, TPM_NONOTIFY | TPM_RETURNCMD, p.x, p.y, 0, hPar, NULL);

	if( cmd )
	{
		NMLVKEYDOWN nmh = { hWnd(), id, LVN_KEYDOWN, cmd, 0 };
		SendMessage(hPar, WM_NOTIFY, id, (LPARAM)&nmh);
	}

	DestroyMenu(hMenu);

	if( GetFocus() )
		SetFocus(hWnd());
}

// ----------------------------------------------------------------------------
bool launchView::GetTargetPaths(LPCTSTR tgtPath, LPTSTR appPath, LPTSTR cmdPath)
{
	TCHAR   ePath[MAX_PATH], wPath[MAX_PATH], cPath[MAX_PATH];
	tstring tpath = settings::GetFullPath(tgtPath);

	*appPath = *cmdPath = _T('\0');

	if( _tcsicmp(tgtPath+lstrlen(tgtPath)-4, _T(".lnk")) == 0 )
	{
		shell::GetLinkInfo(tpath.c_str(), ePath, wPath, cPath, NULL, NULL);
		_tcscpy(cmdPath, cPath);
		tpath = ePath;
	}

	if( tpath.size() && tpath[0] != _T('?') && !system::PathIsExecutable(tpath) )
	{
		FindExecutable(tpath.c_str(), settings::IniDir().c_str(), ePath);
		_tcscpy(cmdPath, tpath.c_str());
		tpath = ePath;
	}

	_tcscpy(appPath, tpath.c_str());

	return system::PathIsExecutable(appPath);
}

// ----------------------------------------------------------------------------
void launchView::SetDisplayMode(bool _smallicon, bool _showicon, bool _showlist, bool _showsmall, bool _showtext, bool _showreport, bool _showmenu, bool _showpanel, bool _showscrl)
{
	Init(_smallicon, _showicon, _showlist, _showsmall, _showtext, _showreport, _showmenu, _showpanel, _showscrl);

	if( showicon )
	{
		int ils   =   smallicon ? 0 : 1;
		int iIL[] = { LVSIL_SMALL, LVSIL_NORMAL };

		for( size_t il = 0; il < SIZEOF(iIL); il++ )
		{
			SetImageList(pApps->AppIL(ils)->hIL(), iIL[il]);
		}
	}

	int   icos      = GetSystemMetrics(SM_CXSMICON);
	int   icol      = GetSystemMetrics(SM_CXICON);
	int   icow      = smallicon ?   icos : icol;

	bool  menu      =  showmenu ||  showpanel;
	bool  normal    = !showlist && !showsmall && !showreport && !menu;

	DWORD _vstyle   = 0;
	DWORD _lstyle   = 0;
	DWORD _lexStyle = 0;

#ifdef _WINXP
	_vstyle         = normal     ? LV_VIEW_ICON      : _vstyle;
	_vstyle         = showsmall  ? LV_VIEW_SMALLICON : _vstyle;
	_vstyle         = showlist   ? LV_VIEW_LIST      : _vstyle;
	_vstyle         = showmenu   ? LV_VIEW_DETAILS   : _vstyle;
	_vstyle         = showreport ? LV_VIEW_DETAILS   : _vstyle;
	_vstyle         = showpanel  ? LV_VIEW_TILE      : _vstyle;
#endif

	_lstyle        |= LVS_SINGLESEL;
	_lstyle        |= LVS_SHOWSELALWAYS;
	_lstyle        |= LVS_SHAREIMAGELISTS;
//	_lstyle        |= menu       ? LVS_NOSCROLL       : 0;
	_lstyle        |= menu       ? LVS_NOCOLUMNHEADER : 0;
//	_lstyle        |= menu       ? LVS_NOLABELWRAP    : 0;
	_lstyle        |= menu       ? 0                  : LVS_AUTOARRANGE;
	_lstyle        |= showpanel  ? LVS_NOSCROLL       : 0;

	_lexStyle      |= WS_EX_TRANSPARENT;
	_lexStyle      |= showtext ? 0                       : LVS_EX_INFOTIP;
	_lexStyle      |= showtext ? LVS_EX_LABELTIP         : 0;
	_lexStyle      |= menu     ? LVS_EX_FULLROWSELECT    : 0;
	_lexStyle      |= menu     ? LVS_EX_ONECLICKACTIVATE : 0;
	_lexStyle      |= menu     ? LVS_EX_TRACKSELECT      : 0;
//	_lexStyle      |= menu     ? LVS_EX_FLATSB           : 0;

	SetView(_vstyle);
	SetListViewStyle(_lstyle);
	SetExtendedListViewStyle(_lexStyle);
}

// ----------------------------------------------------------------------------
int launchView::SetIcon(LPCTSTR icoPath, int i, LPCTSTR vol, LPCTSTR ser) const
{
	return pApps->SetIcon(icoPath, i, vol, ser);
}

// ----------------------------------------------------------------------------
void launchView::SetIcon(int item, LPCTSTR icoPath, LPCTSTR vol, LPCTSTR ser)
{
	LVITEM lvi = { LVIF_IMAGE, item, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	GetItem(lvi);
	SetIcon(icoPath, lvi.iImage, vol, ser);
	RedrawItems(item, item);
}

// ----------------------------------------------------------------------------
bool launchView::Notify(HWND hPar, WPARAM wParam, LPARAM lParam, int& selRet, bool& launch, bool& discover, bool& build, bool& back)
{
	NMHDR* pNMH = (NMHDR*)lParam;
	int    id   =  pNMH->idFrom;
	POINT  pcp  =  system::CursorPos();
	int    cnt  =  GetSelectedCount();
	int    sel  =  cnt ? GetSelectionMark()          : -1;
	int    alt  =  cnt ? GetItem(pcp, sel)           : -1;
	int    srt  =  cnt ? GetParam(sel)               : -1;
	int    app  =  cnt ? pApps->FindSort(srt, group) : -1;

	selRet = -1;
	launch = discover = build = back = false;

	switch( pNMH->code )
	{
	case NM_RCLICK:
		{
			POINT p;

			if( sel == -1 )
				p   =   pcp;
			else
			{
				RECT  ir = GetItemRect(sel, LVIR_ICON);
				RECT  wr = system::WindowRect(hWnd());
				p.x = wr.left+(ir.left+ir.right) /2;
				p.y = wr.top +(ir.top +ir.bottom)/2;
			}

			Context(hPar, sel, p, id);
		}
		break;

	case LVN_BEGINDRAG:
		{
			if( sel != -1 )
			{
				listApp la;
				int     is = showsmall ? 0 : 1;
				RECT    r  = GetItemRect(sel, LVIR_ICON);
				pApps->GetInfo(sel, group, la, true);
				dragIcon.Begin(hWnd(), *pApps->AppIL(is), la.icon, r.left, r.top);
			}
		}
		break;

	case LVN_GETINFOTIP:
		{
			NMLVGETINFOTIP* pGIT = (NMLVGETINFOTIP*)lParam;
			int             item = showtext ? sel : alt;
			tstring         ttip = item == -1 ? _T("") : pApps->GetName(item, group);

			_tcsncpy(pGIT->pszText, ttip.c_str(), pGIT->cchTextMax);
		}
		break;

	case LVN_HOTTRACK:
		{
			if( (showmenu || showpanel) && !showscrl )
			{
				NMLISTVIEW* pLV = (NMLISTVIEW*)lParam;
				if( pLV->iItem >=  0 )
				{
					int top = GetTopIndex();
					int npg = GetCountPerPage();
					int cnt = GetItemCount();
					int bot = top + npg;
					int itm = pLV->iItem == bot ? bot : (pLV->iItem == top && top ? top-1 : 0);

					if( itm == bot   || itm == top-1 )
					{
						SetTimer(hPar, itm, 100, NULL);
						return 1;
					}
				}
			}
		}
		break;

	case LVN_ITEMACTIVATE:
		{
			if( sel != -1 )
			{
				tstring path    = pApps->GetPath(sel, group);
				bool    grouper = pApps->GetGrID(sel, group) > 0;

				if( path.size() || grouper )
				{
					launch = true;
					selRet = app;
					return true;
				}
			}
		}
		break;

	case LVN_ITEMCHANGING:
		{
			if( showtext ) break;

			NMLISTVIEW* pLV = (NMLISTVIEW*)lParam;
		}
		break;

	case LVN_KEYDOWN:
		{
			NMLVKEYDOWN* pKD = (NMLVKEYDOWN*)lParam;

			if( pKD->wVKey == VK_CONTROL ) break;
			if( pKD->wVKey == VK_MENU )    break;
			if( pKD->wVKey == VK_SHIFT )   break;

			switch( pKD->wVKey )
			{
			case VK_APPS: // bring up the context menu for the selected launch item
				{
					POINT p;
					RECT  ir;
					RECT  wr = system::WindowRect(hWnd());

					if( sel == -1 )
					{
						ir.right  = wr.right  - wr.left; ir.left = 0;
						ir.bottom = wr.bottom - wr.top;  ir.top  = 0;
					}
					else
					{
						ir = GetItemRect(sel, LVIR_ICON);
					}

					p.x = wr.left + (ir.left+ir.right) /2;
					p.y = wr.top  + (ir.top +ir.bottom)/2;

					Context(hPar, sel, p, id);
				}
				break;

			case VK_BACK: // up to the parent group, if any
				{
					if( group )
					{
						int  groupIn;
						if( (groupIn = pApps->GetGrIn(group)) != -1 )
						{
							back   = true;
							selRet = groupIn;
							return true;
						}
					}
				}
				break;

			case VK_DELETE: // remove the selected launch item from the list
				{
					if( sel != -1 )
					{
						listApp la;
						DeleteItem(sel);
						pApps->GetInfo(sel, group, la, true);
						pApps->Delete (sel, group, true);
						int     icon = la.icon;

						for( int i = 0; i < GetItemCount(); i++ )
						{
							LVITEM  lvi = { LVIF_IMAGE, i, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
							GetItem(lvi);

							if( lvi.iImage > icon )
							{
								lvi.iImage--;
								pApps->GetInfo(i, group, la, true);
								la.icon = lvi.iImage;
								pApps->SetInfo(i, group, la, true, false, false);
								SetItem(lvi);
							}
						}
					}
				}
				break;

			case _T('A'): // add an app to the launch list
				{
//					LPCTSTR eIDs[] = { _T("Applications"), _T("Shortcuts"), _T("Screen Savers"), _T("Windows Installer Packages"), _T("All Files") };
//					LPCTSTR exes[] = { _T("exe"), _T("lnk"), _T("scr"), _T("msi"), _T("*") };
					LPCTSTR eIDs[] = { _T("Applications"), _T("Shortcuts"), _T("Screen Savers"), _T("All Files") };
					LPCTSTR exes[] = { _T("exe"), _T("lnk"), _T("scr"), _T("*") };
					tstring spath  = _T("");
					tstring sfile;

					spath = system::GetOpenFile(hPar, eIDs, exes, SIZEOF(exes), _T("Select the desired executable:"), false, spath, sfile, false);

					if( spath.size() )
					{
						int    item = Add(spath.c_str(), false);
						Select(item);
						Sort();

						NMLVKEYDOWN nmh = { hWnd(),  id, LVN_KEYDOWN, 'P', 0 };
						SendMessage(hPar, WM_NOTIFY, id, (LPARAM)&nmh);
					}
				}
				break;

			case _T('B'): // build a portable version of the selected launch item
				{
					if( sel != -1 )
					{
						tstring path = pApps->GetPath(sel, group);

						if( path.size() )
						{
							build  = true;
							selRet = app;
							return true;
						}
					}
					else
					{
						PostMessage(hPar, WM_COMMAND, IDBUILD, 0);
					}
				}
				break;

			case _T('C'): // clone (make a copy of) the selected launch item
				{
					if( sel != -1 )
					{
						tstring path = pApps->GetPath(sel, group);

						if( path.size() )
						{
							listApp la;
							pApps->GetInfo(sel, group, la, true);
							la.name  = _T("Clone of ") + la.name;

							int item = pApps->Add(la);
							int app  = pApps->GetSort(item, group);

							Add(item, item, la, app);
							Select(item);
							Sort();

							NMLVKEYDOWN nmh = { hWnd(), id, LVN_KEYDOWN, 'P', 0 };
							SendMessage(hPar, WM_NOTIFY, id, (LPARAM)&nmh);

						}
					}
				}
				break;

			case _T('D'): // run the selected launch item in discover mode
				{
					if( sel != -1 )
					{
						tstring path = pApps->GetPath(sel, group);

						if( path.size() )
						{
							discover = true;
							launch   = true;
							selRet   = app;
							return true;
						}
					}
					else
					{
						PostMessage(hPar, WM_COMMAND, IDDISCOVER, 0);
					}
				}
				break;

			case _T('G'): // add a group to the launch list
				{
					int    item = Add(_T("New Group"), true);
					Select(item);
					Sort();

					NMLVKEYDOWN nmh = { hWnd(),  id, LVN_KEYDOWN, 'P', 0 };
					SendMessage(hPar, WM_NOTIFY, id, (LPARAM)&nmh);
				}
				break;

			case VK_F1:
			case _T('H'):
				{
					PostMessage(hPar, WM_COMMAND, ID_ABOUT, 0);
				}
				break;

			case _T('L'): // launch the app for the selected launch item
				{
					if( sel != -1 )
					{
						tstring path = pApps->GetPath(sel, group);

						if( path.size() )
						{
							launch = true;
							selRet = app;
							return true;
						}
					}
				}
				break;

			case _T('P'): // open the properties dialog box for the selected launch item
				{
					if( sel == -1 ) break;

					tstring path = pApps->GetPath(sel, group);
					selApp       = sel;

					listApp    la;
					runOpts    ro;
					WNDCLASSEX wce = { sizeof(wce), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

					pApps->GetInfo(sel, group, la, true);
					GetClassInfoEx(hInstance(), WNDCLASS, &wce);

					ro.useMisc = la.options.redMisc;
					ro.useMSI  = la.options.redMSI;
					ro.useReg  = la.options.redReg;
					ro.useFS   = la.options.redFS;
					ro.appReg  = la.options.appReg;
					ro.appFS   = la.options.appFS;
					ro.memReg  = la.options.memReg;
					ro.filReg  = la.options.filReg;
//					ro.filReg  = settings::gAddPar;
					ro.runScr  = la.options.runScr;
					ro.exeDir  = la.options.exeDir;
					ro.regPath = settings::gRegPath;
					ro.wfsPath = settings::gWFSPath;

					tstring  oname = la.name;
					tstring  opath = la.path;
					profile* ini   = NULL;

					if( la.path.size() )
					{
//						TCHAR   drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME];
						tstring tpth = settings::GetFullPath(la.path);
//						_tsplitpath(tpth.c_str(), drv, dir, fnm, NULL);
						tstring fnm;
						tstring drvdir = system::PathDir(tpth, &fnm) + _T("\\");

//						tstring inip = tstring(drv) + dir + fnm + _T("_") DLLNAME _T(".ini");
						tstring inip = drvdir + fnm + _T("_") DLLNAME _T(".ini");

						if( !system::PathExists(inip) )
						{
//							inip = tstring(drv) + dir + APPNAME _T("_") DLLNAME _T(".ini");
							inip = drvdir + APPNAME _T("_") DLLNAME _T(".ini");

							if( !system::PathExists(inip) )
							{
								inip = settings::IniDir() + _T("\\") + fnm + _T("_") DLLNAME _T(".ini");

								if( !system::PathExists(inip) )
								{
									inip = settings::IniDir() + _T("\\") + APPNAME _T("_") DLLNAME _T(".ini");
								}
							}
						}

						ini = new profile(inip, true);

						tstring ipath = ini->Get(_T("Registry"), _T("Ini"), tstring(_T("")));

						if( ipath.size() )
						{
							delete ini;
							inip = system::PathRelFileToAbsDir(system::PathDir(inip), ipath);
							ini  = new profile(inip, true);
						}

						ro.regPath = ini->Get(_T("Registry"),   _T("Data"), ro.regPath);
						ro.wfsPath = ini->Get(_T("Filesystem"), _T("Data"), ro.wfsPath);

						tstring iniDir = system::PathDir(inip);
						ro.regPath     = system::PathRelFileToAbsDir(iniDir, ro.regPath);
						ro.wfsPath     = system::PathRelFileToAbsDir(iniDir, ro.wfsPath);
						ro.regPath     = system::PathAbsToRel(tpth, false, ro.regPath, false);
						ro.wfsPath     = system::PathAbsToRel(tpth, false, ro.wfsPath, true);

						if( ro.wfsPath[ro.wfsPath.size()-1] != _T('\\') )
							ro.wfsPath += _T('\\');
					}

					if( propsDlg::DoDialog(hInstance(), hWnd(), wce.hIconSm, NULL, &ro, ini, &la) )
					{
						la.options.redMisc = ro.useMisc;
						la.options.redMSI  = ro.useMSI;
						la.options.redReg  = ro.useReg;
						la.options.redFS   = ro.useFS;
						la.options.appReg  = ro.appReg;
						la.options.appFS   = ro.appFS;
						la.options.memReg  = ro.memReg;
						la.options.filReg  = ro.filReg;
						la.options.runScr  = ro.runScr;
						la.options.exeDir  = ro.exeDir;
//						settings::gRegPath = ro.regPath;
//						settings::gWFSPath = ro.wfsPath;

						bool sort = la.name != oname;
						int  i    = pApps->SetInfo(sel, group, la, true, true, sort);

						if( la.path != opath )
						{
							SetIcon(sel, la.path.c_str(), la.volume.c_str(), la.serialno.c_str());
						}

						if( sort )
						{
							if( settings::gShowText )
								SetItemText(sel, 0, la.name.c_str());
							Sort();
						}

						if( ini && ini->Changed() )
						{
							if( ini->Path() == gpIni->Path() )
							{
								tstring dir, fnm;
								bool    comstore = !la.options.appReg && !la.options.appFS;
								tstring pth      = settings::GetFullPath(la.path);

								if( comstore )
								{
									dir = system::PathDir(pth);
									fnm = APPNAME;
								}
								else
								{
									dir = settings::IniDir();
									system::PathDir(pth, &fnm);
								}

								tstring inip = dir + _T("\\") + fnm + _T("_") DLLNAME _T(".ini");

								tstring msg  = _T("Changes have been made which require the creation of a new ");
								msg         += comstore ? _T("common")  : _T("app-specific");
								msg         += _T(" ini:\n\n\"") + inip + _T("\".\n\nDo you wish to continue?");

								int     cmd  = system::MsgBox(false, msg, NULL, MB_YESNO);

								if( cmd == IDNO )
									ini->Changed(false);
								else
									ini->Path(inip);
							}

							if( ini->Changed() )
								ini->Exit();
						}
					}
					else if( ini )
						ini->Changed(false);

					if( ini ) delete ini;

					if( GetFocus() ) SetFocus(hWnd());
					system::ResetMemUsage();
				}
				break;

			case _T('R'):
				{
					PostMessage(hPar, WM_COMMAND, ID_REFRESHICONS, 0);
				}
				break;

			case _T('S'):
				{
					PostMessage(hPar, WM_COMMAND, ID_SETTINGS, 0);
				}
				break;

			case _T('X'):
				{
					PostMessage(hPar, WM_COMMAND, ID_CLOSE, 0);
				}
				break;
			}
		}
		break;
	}

	return false;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchView::Select(int item) const
{
	SetSelectionMark(item);
	SetItemState    (item, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
//	SetItemState    (item, LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	EnsureVisible   (item, FALSE);

	if( GetFocus() ) SetFocus(hWnd());
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchView::Sort()
{
	SortItems(SortCB, (LPARAM)this);
}

// ----------------------------------------------------------------------------
int CALLBACK launchView::SortCB(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	launchView* pLV = (launchView*)lParamSort;

	int app1 = lParam1;
	int app2 = lParam2;

	int idx1 = pLV->pApps->FindSort(app1, pLV->group);
	int idx2 = pLV->pApps->FindSort(app2, pLV->group);

	return idx1 - idx2;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT CALLBACK launchView::SubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	launchView* pLV     = (launchView*)GetProp(hWnd, LAUNCHVIEWPROP);
	WNDPROC     oldProc = (WNDPROC)    GetProp(hWnd, OLDPROCPROP);

	switch( uMsg )
	{
	case WM_DESTROY:
		{
			RemoveProp(hWnd, OLDPROCPROP);
			RemoveProp(hWnd, LAUNCHVIEWPROP);
		}
		break;

	case WM_GETDLGCODE:
		{
			if( lParam )
			{
				MSG* pMsg = (MSG*)lParam;
				if( (pMsg->message == WM_KEYDOWN ||
					 pMsg->message == WM_KEYUP   ||
					 pMsg->message == WM_CHAR)   && wParam == VK_TAB )
				{
					 return 0;       // let tabs through
				}
			}

			return DLGC_WANTALLKEYS; // needed to get the Enter key to work properly
		}
		break;

	case WM_CHAR:
		{
			TCHAR chr    = tolower(wParam);
			TCHAR keys[] = { _T('b'), _T('d'), _T('s'), _T('a'), _T('l'), _T('p'), _T('c'), _T('x') };

			for( int k = 0; k < lstrlen(keys); k++ )
				if( chr == keys[k] ) return 0;
		}
		break;

	case WM_SETFOCUS:
		{
			if( pLV && pLV->GetSelectedCount() == 0 )
			{
				pLV->SetSelectionMark(0);
				pLV->SetItemState    (0, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
//				pLV->SetItemState    (0, LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			}
		}
		break;

	case WM_NOTIFY:
		{
			NMHDR* pNMH = (NMHDR*)lParam;

			switch( pNMH->code )
			{
/*			case TTN_GETDISPINFO:
			case TTN_NEEDTEXT:
				{
					bool breakit = true;
				}
				break;*/

			case TTN_SHOW:
				{
					if( !pLV || pLV->showtext ) break;

					POINT p  =   system::CursorPos();
					RECT  wr =   system::WindowRect(hWnd);
					int item =   pLV->GetItem(p, -1);
					if( item == -1 )
//					if( item == -1 && !PtInRect(&wr, p) )
						item =   pLV->GetSelectionMark();

					if( item != -1 )
					{
						RECT ir = pLV->GetItemRect(item, LVIR_ICON);
						RECT tr = system::WindowRect(pNMH->hwndFrom);
						int  sw = GetSystemMetrics(SM_CXSCREEN);
						int  sh = GetSystemMetrics(SM_CYSCREEN);
						int  tw = tr.right  - tr.left;
						int  th = tr.bottom - tr.top;
						p.x = wr.left + (ir.left   + ir.right)/2;
						p.y = wr.top  + (ir.bottom - ir.top)  /8 + ir.bottom;
						if( p.x+tw > sw ) p.x = sw - tw;
						if( p.y+th > sh ) p.y = sh - th;
						SetWindowPos(pNMH->hwndFrom, HWND_TOPMOST, p.x, p.y, 0, 0, SWP_NOACTIVATE | SWP_NOSIZE);
						return TRUE;
					}
				}
				break;
			}
		}
		break;

	case WM_NCPAINT:
		{
			if( pLV && (pLV->showmenu || pLV->showpanel) )
				ShowScrollBar(hWnd, pLV->showscrl ? SB_HORZ : SB_BOTH, FALSE);
		}
		break;

	case WM_LBUTTONUP:
		{
			if( pLV && pLV->dragIcon.Dragging() )
			{
				pLV->dragIcon.End();

				int dragItem  = pLV->GetSelectionMark();
				int dropItem  = pLV->GetItem(system::CursorPos(), -1);

				if( dragItem != -1 && dropItem != -1 )
				{
					listApp dragLa, dropLa;
					pLV->pApps->GetInfo(dragItem, pLV->group, dragLa, true);
					pLV->pApps->GetInfo(dropItem, pLV->group, dropLa, true);

					if( dropLa.groupID )
					{
						dragLa.groupIn = dropLa.groupID;
						pLV->pApps->SetInfo(dragItem, pLV->group, dragLa, true, true, true);
						pLV->DisplayGroup(pLV->group);
						dropItem = pLV->pApps->FindName(dropLa.name.c_str(), pLV->group);
						pLV->Select(dropItem);
					}
				}
			}
		}
		break;

	case WM_MOUSEMOVE:
		{
			if( pLV && pLV->dragIcon.Dragging() )
			{
				static int dropItem = 65535;

				int dropNew = pLV->GetItem(system::CursorPos(), -1);

				if( dropItem != dropNew )
				{
					if( dropNew != -1 )
					{
						listApp dropLa;
						pLV->pApps->GetInfo(dropNew, pLV->group, dropLa, true);

						if( dropLa.groupID == 0 )
							dropNew = -1;
					}
				}

				if( dropItem != dropNew )
				{
					dropItem  = dropNew;
					pLV->dragIcon.Show(false);
					pLV->DropLite(dropItem);
					pLV->dragIcon.Move();
					pLV->dragIcon.Show(true);
				}
				else
					pLV->dragIcon.Move();
			}
		}
		break;
	}

	if( oldProc )
		return CallWindowProc(oldProc, hWnd, uMsg, wParam, lParam);

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

#endif // LAUNCHPAD

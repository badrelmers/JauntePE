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
#include "treeView.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HTREEITEM treeView::FindItem(HWND hWndTV, LPARAM lParam, HTREEITEM hRoot)
{
	HTREEITEM hItem =   NULL;
	uint      flag  =   TVGN_CHILD;
	hRoot           =   hRoot ? hRoot : TreeView_GetRoot(hWndTV);
	TVITEM    tvi   = { TVIF_PARAM, hRoot, 0, 0, 0, 0, 0, 0, 0, -1 };

	while( tvi.hItem )
	{
		tvi.hItem = TreeView_GetNextItem(hWndTV, tvi.hItem, flag);
		flag      = TVGN_NEXT;

		if( !tvi.hItem )                      break;
		if( !TreeView_GetItem(hWndTV, &tvi) ) break;

		if( tvi.lParam == lParam )
		{
			hItem = tvi.hItem;
			break;
		}

		if( hItem = FindItem(hWndTV, lParam, tvi.hItem) )
			break;
	}

	return hItem;
}

// ----------------------------------------------------------------------------
HTREEITEM treeView::FindItem(HWND hWndTV, ctstring& fpath, HTREEITEM hRoot)
{
	tchar     text[1024];
	tstring   tpath, bpath;

	HTREEITEM hItem =   NULL;
	uint      flag  =   TVGN_CHILD;
	size_t    fsize =   fpath.size();
	hRoot           =   hRoot ? hRoot : TreeView_GetRoot(hWndTV);
	TVITEM    tvi   = { TVIF_PARAM | TVIF_TEXT, hRoot, 0, 0, text, SIZEOF(text), 0, 0, 0, -1 };

	while( tvi.hItem )
	{
		tvi.hItem   =   TreeView_GetNextItem(hWndTV, tvi.hItem, flag);

		if( !tvi.hItem )                      break;
		if( !TreeView_GetItem(hWndTV, &tvi) ) break;

		bpath       =   tpath;
		tpath      +=   tpath.size() ? _T("\\") : _T("");
		tpath      +=   text;
		flag        =   TVGN_NEXT;

		if( tpath  ==   fpath )
		{
			hItem   =   tvi.hItem;
			break;
		}

		if( fsize   >   tpath.size() &&
			tpath  ==   fpath.substr(0, tpath.size()) )
			flag    =   TVGN_CHILD;
		else
			tpath   =   bpath;
	}

	return hItem;
}

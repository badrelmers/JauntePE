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
#ifndef _treeView_h_
#define _treeView_h_

#include "frameWork.h"
#include <commctrl.h>

#ifndef TreeView_GetCheckState
#define TreeView_GetCheckState(hTV, hItem) \
   ((((UINT)(SNDMSG((hTV), TVM_GETITEMSTATE, (WPARAM)(hItem), TVIS_STATEIMAGEMASK))) >> 12) -1)
#endif

#ifndef TreeView_SetCheckState
#define TreeView_SetCheckState(hTV, hItem, check) \
  TreeView_SetItemState(hTV, hItem, INDEXTOSTATEIMAGEMASK((check)?2:1), TVIS_STATEIMAGEMASK)
#endif

namespace treeView
{

HTREEITEM FindItem(HWND hWndTV, LPARAM    lParam, HTREEITEM hRoot=NULL);
HTREEITEM FindItem(HWND hWndTV, ctstring& fpath,  HTREEITEM hRoot=NULL);

};

#endif

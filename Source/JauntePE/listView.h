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
#include <commctrl.h>

#ifndef LVGF_HEADER

struct  LVGROUP
{
	UINT   cbSize;
	UINT   mask;
	LPWSTR pszHeader;
	int    cchHeader;
	LPWSTR pszFooter;
	int    cchFooter;
    int    iGroupId;
	UINT   stateMask;
	UINT   state;
	UINT   uAlign;
};

#define LVGF_HEADER      1
#define LVGF_STATE       4
#define LVGF_ALIGN       8
#define LVGF_GROUPID    16
#define LVGS_NORMAL      0
#define LVGA_HEADER_LEFT 1

#endif

#ifndef ListView_SetCheckState
#define ListView_SetCheckState(hLV, item, check) \
  ListView_SetItemState(hLV, item, INDEXTOSTATEIMAGEMASK((check)?2:1), LVIS_STATEIMAGEMASK)
#endif

namespace listView
{
};

#endif

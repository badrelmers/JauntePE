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
#ifndef _commctrlx_h_
#define _commctrlx_h_

#include "frameWork.h"
#include <commctrl.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define SetDlgItemPath PathSetDlgItemPath

#ifndef TreeView_SetExtendedStyle
#define TreeView_SetExtendedStyle(hWnd, flags, flagmask) \
		SendMessage((hWnd), TVM_SETEXTENDEDSTYLE, (WPARAM)flags, (LPARAM)flagmask)
#endif

#ifndef TVM_SETEXTENDEDSTYLE
#define TVM_SETEXTENDEDSTYLE (TV_FIRST+44)
#endif

#ifndef TVS_EX_DOUBLEBUFFER
#define TVS_EX_DOUBLEBUFFER   0x0004
#endif

#ifndef LVS_EX_AUTOAUTOARRANGE
#define LVS_EX_AUTOAUTOARRANGE  0x01000000
#endif

#ifndef LVS_EX_HEADERINALLVIEWS
#define LVS_EX_HEADERINALLVIEWS 0x02000000
#endif

#endif

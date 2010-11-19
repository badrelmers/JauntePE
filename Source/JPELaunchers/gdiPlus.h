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
#ifndef _gdiPlus_h_
#define _gdiPlus_h_

#include "frameWork.h"

#include <gdiplus.h>
	using namespace Gdiplus;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class gdiPlus
{
public:
	static void Init();
	static void Stop();

	static Bitmap* ImageLoad(LPCTSTR file, HINSTANCE hInstance);

private:
	static ULONG_PTR token;
};

#endif

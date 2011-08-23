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
#ifndef _cabX_h_
#define _cabX_h_

#include "frameWork.h"

#ifndef LPCBYTE
#define LPCBYTE const BYTE*
#endif

// ----------------------------------------------------------------------------
namespace cabX
{
	typedef bool (*tdcabCallback)(bool open, ctstring& file, ctstring& path, size_t size, void* pv);
};

// ----------------------------------------------------------------------------
class cab
{
public:
	static bool IsValid           (LPCTSTR cab,                size_t& size, size_t& folders, size_t&   files);
	static bool IsValid           (LPCBYTE data, size_t  dasz, size_t& size, size_t& folders, size_t&   files);

	static bool ExtractToDirectory(HWND    hWnd, LPCTSTR cab,                LPCTSTR dir,     tstrings& files, cabX::tdcabCallback cabCallback);
	static bool ExtractToDirectory(HWND    hWnd, LPCBYTE data, size_t  dasz, LPCTSTR dir,     tstrings& files, cabX::tdcabCallback cabCallback);
};
#endif

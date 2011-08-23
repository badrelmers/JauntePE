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
#ifndef _msiX_h_
#define _msiX_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
class msi
{
public:
	static bool IsValid           (LPCTSTR msi);
	static bool InstallToDirectory(HWND    hWnd, LPCTSTR msi, LPCTSTR dir);

private:
	static BOOL CALLBACK ExtractDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static DWORD WINAPI  ExtractFunc(LPVOID pParam);
	static bool          Extract(HWND hMain, HWND hMsg, LPCTSTR msi, LPCTSTR dir, const bool& quit);
};

#endif

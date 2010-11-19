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
#ifndef __System_h__
#define __System_h__
#pragma once

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
enum tOSVersion
{
	osNotInitd = -1,
	osUnknown  =  0,
	osWinCE,
	osWinNT,
	osWin95,
	osWin98,
	osWinME,
	osWin2K,
	osWinXP,
	osWinS2K3,
	osWinFuture
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring    CharToWChar(LPCSTR  cstr);
astring    WCharToChar(LPCWSTR wstr);

wstring    IntToStr(int num, int width=0);

tstring    GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR titleID, bool multiple, tstring& initialDir, tstring& fileNameStr, bool* readOnly);

tOSVersion OSVersion();
void       ResetMemUsage();

#endif

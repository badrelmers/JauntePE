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
#ifndef _system_h_
#define _system_h_

#include "frameWork.h"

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
	osWinVista,
	osWinSeven,
	osWinFuture
};

enum tExeVerInfo
{
	viCompanyName = 0,
	viFileDescription,
	viFileVersion,
	viInternalName,
	viLegalCopyright,
	viOriginalFilename,
	viProductName,
	viProductVersion,
	viComments,
	viLegalTrademarks,
	viPrivateBuild,
	viSpecialBuild
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class system
{
public:
	static void ExeVerInfo(ctstring& path, tstring& version, tstrings& information);

	static bool    GetBinaryType(LPCTSTR path, DWORD& type);
	static tstring GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR titleID, bool multiple, tstring& initialDir, tstring& fileNameStr, bool* readOnly);

	static HWND GetPopup(HWND hParent);

	static int MsgBox(bool error, ctstring& msg, LPCTSTR ttl=NULL, UINT type=MB_OK, HWND hWnd=NULL);

	static void ResetMemUsage();

	static RECT  ClientRect(HWND hWnd) { RECT  r = { 0, 0, 0, 0 }; GetClientRect(hWnd, &r); return r; };
	static RECT  WindowRect(HWND hWnd) { RECT  r = { 0, 0, 0, 0 }; GetWindowRect(hWnd, &r); return r; };
	static POINT CursorPos()           { POINT p = { 0, 0 };       GetCursorPos(&p);        return p; };

	static tOSVersion OSVersion();
	static bool       OSVersion(OSVERSIONINFOEX& osvi, bool& extended);
	static bool       IsOSNTBased();
	static bool       IsOS2KPlus();
	static bool       IsOSXPPlus();

	static tstring PathAbsToRel(ctstring& fromPath, bool fromIsDir, ctstring& toPath, bool toIsDir);
	static tstring PathDetokenize(ctstring& path);
	static tstring PathDir(ctstring& path, tstring* pfnm=NULL, tstring* pext=NULL);
	static bool    PathExists(ctstring& path);
	static bool    PathIsExecutable(ctstring& path);
	static bool    PathIsToDir (ctstring& path);
	static bool    PathIsToFile(ctstring& path);
	static tstring PathRelFileToAbsDir(ctstring& absDir, ctstring& relFile);

	static wstring CharToWChar(castring& cstr);
	static astring WCharToChar(cwstring& wstr);

	static bool VolumeInfo(TCHAR dev, tstring& volume, tstring& serial);

	static HANDLE LoadInMemoryFile  (LPCTSTR path, LPCTSTR name);
	static HANDLE CreateFileMap     (LPCTSTR path, LPCTSTR name, DWORD& fsize);
	static HANDLE CreateInMemoryFile(LPCTSTR name, const BYTE* data, DWORD size);

private:
	static UINT_PTR CALLBACK GetFNHookProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK GetPopupProc(HWND hWnd, LPARAM lParam);

	static tOSVersion version;
};

#endif

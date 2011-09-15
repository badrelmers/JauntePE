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
#ifndef _zip_h_
#define _zip_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
class zip
{
public:
	static bool IsValid         (LPCTSTR zip);
	static bool UnZipToDirectory(HWND    hWnd, LPCTSTR zip, LPCTSTR dir, bool expDir=false, int numInFiles=0, LPCSTR* inFiles=NULL, int numExFiles=0, LPCSTR* exFiles=NULL);

private:
	static BOOL CALLBACK ExtractDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static DWORD WINAPI  ExtractFunc(LPVOID pParam);
	static bool          Extract(HWND hMain, HWND hMsg, LPCTSTR zip, LPCTSTR dir, bool expDir, int numInFiles, LPCSTR* inFiles, int numExFiles, LPCSTR* exFiles, const bool& quit);

private:
	static int  WINAPI DisplayBuf(LPSTR buf, unsigned long size);
	static int  WINAPI ReplaceVal(LPSTR filename);
	static int  WINAPI Password  (LPSTR p, int n, LPCSTR m, LPCSTR name);
	static void WINAPI SendAppMsg(unsigned long ucsize, unsigned long csiz, unsigned cfactor,
								  unsigned mo, unsigned dy, unsigned yr, unsigned hh, unsigned mm,
								  char c, LPSTR filename, LPSTR methbuf, unsigned long crc, char fCrypt);
	static int  WINAPI ServiceCB (LPCSTR filename, unsigned long osiz);
};

#endif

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
#ifndef _standAlone_h_
#define _standAlone_h_

#include "app.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class standAlone : public app
{
public:
	static bool Init(HINSTANCE hInstance);
//	static void DoCmdLine(LPSTR cmdLine);
	static void DoCmdLine(LPCTSTR cmdLine);
	static void Run();
	static void ProcessOK(DWORD pid);

private:
	static bool LaunchExes(const runOpts& runopts);
	static bool LaunchJobWait(HANDLE hProcess);
	static void LaunchPrePost(ctstring& path);
	static bool SearchPathEx(LPCTSTR file, LPTSTR pathOut, runOpts& runopts, LPTSTR iniRelDir);
#if _JPEBUILD < 0x00060000
	static bool ExtractExecutable(const runOpts& runopts, bool& delExe, bool& delJPE, bool& delReg);
#endif
	static bool ExtractExecutable(DWORD pid);
	static void GetRunOpts(LPCTSTR iniRelDir, runOpts& runopts);

private:
	static tstring Detokenize(LPCTSTR app, tstring& str);

	static TCHAR   launcher[MAX_PATH];
	static TCHAR   edrv[_MAX_DRIVE], edir[_MAX_DIR], efnm[_MAX_FNAME];
	static tstring exe,    jpe,    reg;
#if _JPEBUILD < 0x00060000
	static bool    delExe, delJPE, delReg;
#endif
	static HANDLE  hIniMap;
	static DWORD   sIniMap;
	static HANDLE  hRegMap;
	static runOpts ro;

private:
	static LRESULT CALLBACK TrayWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

#endif

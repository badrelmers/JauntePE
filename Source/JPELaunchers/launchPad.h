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
#ifndef _launchPad_h_
#define _launchPad_h_

#include "app.h"
#include "tray.h"
#include "profile.h"
#include "toolBar.h"
#include "launchView.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class launchPad : public app
{
public:
	static bool Init(HINSTANCE hInstance);
//	static void DoCmdLine(LPSTR cmdLine);
	static void DoCmdLine(LPCTSTR cmdLine);
	static void Run();

private:
//	static void    ProcessCmdLine(tstrings& apps, tstrings& cmds, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool& renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& gbl, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem);
	static void    ProcessCmdLine(tstrings& apps, tstrings& cmds, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool& renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem);
//	static bool    GetCmdLineFile(bool& first, LPCTSTR commandLine, tstring& filePath, tstring& fileName, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool& renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& gbl, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem);
//	static bool    GetCmdLineFile(bool& first, LPCTSTR commandLine, tstring& filePath, tstring& fileName, tstring& parms, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool& renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& gbl, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem);
	static bool    GetCmdLineFile(bool& first, LPCTSTR commandLine, tstring& filePath, tstring& fileName, tstring& parms, bool& bld, bool& icochg, bool& pakexe, bool& pakini, bool& cpyapp, bool& renapp, bool& cpyjpe, bool& cwd, bool& scr, bool& reg, bool& wfs, bool& arg, bool& afs, BYTE& mem);
	static tstring TokenizeCmdLine(LPTSTR* cmdLine, LPTSTR cmdPath, LPTSTR* cmdFileName);

	static bool    LaunchExes(HWND hWnd, const runOpts& runopts, LPCTSTR plugins);

//	static bool    BuildPortables(tstrings& apps, tstrings* pors, tstrings* dlls, bool exeIni);
	static bool    BuildPortables(ctstrings& apps, ctstrings& pors, ctstrings& dlls, bool exeIni);

	static bool    MakePortable(LPCTSTR appPath, LPCTSTR newPath, LPCTSTR dllDir, bool exeIni);

	static void    RunWnd();

	static int     CalcCorner(int& x, int& y, int& c, bool corner);
	static SIZE    CalcRect(HFONT hFont, LPCTSTR text);
	static POINT   ControlMid(HWND hWnd, int id);
	static RECT    ControlRect(HWND hWnd, int id);
	static HICON   LoadBkgnd(HINSTANCE hInstance, HICON&   hIcon);
	static HBITMAP LoadBkgnd(HINSTANCE hInstance, HBITMAP& hBmap);
	static VOID*   Make32DIB(HBITMAP hBmp, BITMAP& bm);
	static void    Paint(HWND hWnd, HICON hIcon, HBITMAP hBitmap);
	static void    PreMultiply(HBITMAP hBmp, HBITMAP hMsk);

	static void    MakeThemePanel(HWND hWnd, bool smallIcon, HBITMAP* hBitmap);
	static void    DrawThemePanel(HWND hWnd, HDC hDC, RECT& r, int icow);

	static void    DoBuild    (HWND hWnd, bool  useMouse, listApp* pLA=NULL);
	static void    DoDropFiles(HWND hWnd, HDROP hDrop);
	static void    DoGroup    (int  group);
	static void    DoLaunch   (HWND hWnd, bool  useMouse);
	static void    DoSettings (HWND hWnd, bool  useMouse, HICON hIcon);

	static LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL    CALLBACK AboutProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

	static void    LaunchApp(HWND hWnd, LPCTSTR exe, LPCTSTR cmd, LPCTSTR prm, const runOpts& ro, tstring& plugins);

#ifdef ERRORLOG
	static bool    Resize(HWND hWnd, WPARAM wParam, LPARAM lParam, profile& log);
#else
	static bool    Resize(HWND hWnd, WPARAM wParam, LPARAM lParam);
#endif

	static void    SetTray(HWND hWnd, HICON  hIcon);
	static void    SetIcon(HWND hDlg);

	static bool    gBld;
	static bool    gIcoChg;
	static bool    gPakExe;
	static bool    gPakIni;
	static bool    gCpyApp;
	static bool    gRenApp;
	static bool    gCpyJPE;
	static bool    gRunExe;
	static bool    gCwd;

	static bool    gUseMisc;
	static bool    gUseMSI;
	static BYTE    gDiscover;
	static BYTE    gLogRun;
	static bool    gJustLaunch;
	static bool    gJustNjct;
	static bool    gJustPipe;
	static bool    gRegMerge;
	static bool    gRegIgnDel;
	static bool    gExcAppDir;
	static bool    gWFSMerge;
	static bool    gStopMRU;
	static bool    gDrvFakes;

#ifdef LAUNCHPAD
	struct option
	{
		LPCTSTR ttl;
		int     id;
		bool*   pBool;
		bool    main;
		bool    menu;
		bool    launch;
		bool    build;
		bool    opts;
	};

	static bool       gBkgnd;
	static int        gCtrlFocus;
	static HWND       ghWnd;
	static HICON      ghIconLg;
	static HICON      ghIconSm;
	static HICON      ghIconBkgnd;
	static HBITMAP    ghBmapBkgnd;
	static tray*      gpTray;
	static profile*   gpIni;
//	static toolBar    gTools;
	static launchView gList;
	static appList    gApps;
	static int        gGroup;
	static RECT       gPanelMargins;
	static int        gFreePercent;
	static option     gOptions[];
	static int        gNumOpts;
#endif // LAUNCHPAD
};

#endif

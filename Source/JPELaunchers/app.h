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
//#define _JPEBUILD 0x00050200 // 0.5.* are the latest builds using the MadCodeHook library
//#define _JPEBUILD 0x00050201 // 0.5.* are the latest builds using the MadCodeHook library
  #define _JPEBUILD 0x00060000 // 0.6.* are the latest builds not using the MadCodeHook library

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifndef _app_h_
#define _app_h_

#include "frameWork.h"
#include "settings.h"
#include "profile.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define  APPNAME   _T("JauntePE")
#if   defined(_WIN64)
#define  DLLNAME   _T("jauntePE64")
#elif defined(_WIN32)
#define  DLLNAME   _T("jauntePE32")
#else
#define  DLLNAME   _T("jauntePE")
#endif
#define  NOPLUGINS _T("<none>")
#define  APPFILE    APPNAME _T(".exe")
#define  DLLFILE    DLLNAME _T(".dll")
#define  WNDCLASS   APPNAME _T("WndClass")
#define  WNDTITLE   APPNAME
#define  MAXPATH    1024

struct runOpts
{
	runOpts();

	bool     noPlugins;
	BYTE     injector;
	BYTE     discover;
	bool     useMisc;
	bool     useMSI;
	bool     useReg;
	bool     useFS;
	bool     appReg;
	bool     appFS;
	BYTE     memReg;
	bool     filReg;
	bool     useIcon;
	bool     modFrame;
	bool     flashDisc;
	bool     iconDisc;
	bool     runScr;
	bool     exeDir;
	BYTE     logRun;
	bool     pipeOnly;
	BYTE     injectOnly;
	bool     regMerge;
	bool     regIgnDel;
	bool     excAppDir;
	bool     wfsMerge;
	bool     stopMRU;
	bool     fakeDrvs;
	BYTE     runMonitor;
	BYTE     runPriority;
	BYTE     runType;
	COLORREF innerCol;
	COLORREF outerCol;
	tstring  iniPath;
	tstring  regPath;
	tstring  wfsPath;
	tstring  jpePath;
	tstring  dllPaths;
	tstring  jobini;
	tstring  prePath;
	tstring  postPath;
};

#include "pipeData.h" // is here since it needs DLLNAME definition

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define  IDLAUNCH   2001
#define  IDBUILD    2002
#define  IDDISCOVER 2003
#define  IDSETTINGS 2004
#define  IDHELPME   2005
#define  IDABOUT	2006
#define  IDDRIVE    2007
#define  IDFREE     2008
#define  IDSIZE     2009
#define  IDDIVIDER  2010
#define  IDUPARROW  2011
#define  IDDNARROW  2012
#define  IDPROGRESS 2013

#define  IDBLDPRT   2050
#define  IDFORCEB   2051
#define  IDEXEINI   2052
#define  IDEXERFS   2053
#define  IDDLLREL   2054
#define  IDRUNSCR   2055
#define  IDRUNEXE   2056
#define  IDCHGDIR   2057
#define  IDAPPREG   2058
#define  IDAPPFS    2059
#define  IDRELATIVE 2060
#define  IDSHADOW   2061
#define  IDTOOLS    2062
#define  IDICONS    2063
#define  IDSKIN     2064
#define  IDTRAY     2065

#define  IDAPPS     2255

#define  WM_DUMMY   WM_USER
#define  WM_TRAY    WM_USER+1

// ----------------------------------------------------------------------------
typedef  array<HANDLE>           handles;
typedef  array<HANDLE>::iterator handleIt;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class app
{
public:
	static tstring errPath;
	static tstring errAddl;

protected:
	static bool Init(HINSTANCE hInstance);

//	static void DoCmdLine(LPSTR cmdLine) {}
	static void DoCmdLine(LPCTSTR cmdLine) {}
	static void Run() {}

	static void ErrorMsg(int ret, HWND hWnd);

	static bool LaunchExes(HWND hWnd, const runOpts& runopts, void (*ProcessOK)(DWORD pid)=NULL);
	static int  InjectApp(LPCTSTR appName, const tstrings& dllPaths, const pipeData& pd, BYTE injector);

	static void SetPipe(pipeData& pd,
						ctstring& regIni,   ctstring&    regDat,    ctstring&   wfsIni, ctstring& wfsDat,
						bool      useMisc,   bool        useMSI,    bool        useReg,
						bool      useFS,     BYTE        memReg,    bool        filReg,
						BYTE      discover,  bool        useIcon,   bool        modFrame,
						bool      flashDisc, bool        iconDisc
#if PIPEVERS >  PIPEVERS2
					   ,BYTE      logRun,    bool        justPipe
#endif
#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
					   ,COLORREF  innerCol,  COLORREF    outerCol
					   ,bool      regMerge,  bool        regIgnDel, bool        excAppDir,
					    bool      wfsMerge,
					    bool      stopMRU,   bool        drvFakes,  pipeDrives& drives
#if PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
					   ,ctstring& jobini
#endif
#endif
					   );

	static HANDLE SetPipe(const pipeData& pd, DWORD  pid,   HANDLE& hData);
	static int    SndPipe(const pipeData& pd, HANDLE hProc, HANDLE  hPipe, HANDLE& hData);

protected:
	static HINSTANCE ghInstance;
	static bool      gOnXPPlus;
	static tstrings  apps;
	static tstrings  cmds;
	static tstrings  prms;
	static tstrings  dlls;
	static handles   procs;
//	static bool      sysWide;

#ifdef _TIMELAUNCH
public:
	static DWORD TimeFuncTime();
	static DWORD gGetOptTime;
	static DWORD gLaunchTime;
	static DWORD gLaunchedTime;
	static DWORD gPipedTime;
#endif
};

#endif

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

// Code for IPC data passed between a JPE-launched parent process and its just-
// launched-and/or-dll injected child process

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifndef _pipeData_h_
#define _pipeData_h_

// year+month+day+within-day-increment (all 2 digits)

#define PIPEVERS1 (0x07011101) // use for any 0.1.* JPE exe and dll version
#define PIPEVERS2 (0x07041001) // use for the 0.2.0 JPE exe and dll version
                               // (for testing of plugin support)
#define PIPEVERS3 (0x08012101) // use for the 0.1.7 JPE exe and dll version
                               // (for pre-2K support, fake drive and prevent recent files functionality)
#define PIPEVERS4 (0x08031101) // use for the 0.3.0 JPE exe and dll version
#define PIPEVERS5 (0xFFFFFFFF)
#define PIPEVERS   PIPEVERS4

#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4
struct pipeDrive
{
	BYTE letter;
	BYTE type;
	BYTE crypt;
	int  serialno;
	CHAR volume[16];
	CHAR password[256];
};

typedef std::vector<pipeDrive>  pipeDrives;
#endif

#if PIPEVERS == PIPEVERS4
struct pipePlugin
{
	int  version;
	CHAR name[16];
	CHAR path[MAX_PATH];
	int  numData;
	BYTE data[1];
};

typedef std::vector<pipePlugin> pipePlugins;
#endif

struct pipeData1
{
	pipeData1 () { reset(); }
	void reset() { ZeroMemory(this, sizeof(pipeData1)); version = PIPEVERS1; }

	int        version;
	bool       redirMisc;
	bool       redirMSI;
	bool       redirReg;
	bool       redirWFS;
	BYTE       memReg;
	bool       filReg;
	BYTE       discovery;
	bool       drawIcon;
	bool       drawFrame;
	bool       flashDisc;
	bool       iconDisc;
	bool       suspended;
	COLORREF   frameInner;
	COLORREF   frameOuter;
	CHAR       regIni[MAX_PATH];
	CHAR       regDat[MAX_PATH];
	CHAR       wfsIni[MAX_PATH];
	CHAR       wfsDat[MAX_PATH];
};

struct pipeData2
{
	pipeData2 () { reset(); }
	void reset() { ZeroMemory(this, sizeof(pipeData2)); version = PIPEVERS2; }

	int        version;
	bool       redirMisc;
	bool       redirMSI;
	bool       redirReg;
	bool       redirWFS;
	BYTE       memReg;
	bool       filReg;
	BYTE       discovery;
	bool       drawIcon;
	bool       drawFrame;
	bool       flashDisc;
	bool       iconDisc;
	bool       suspended;
	COLORREF   frameInner;
	COLORREF   frameOuter;
	short      regIni;
	short      regDat;
	short      wfsIni;
	short      wfsDat;
	short      pthEnd;
	CHAR       paths[MAX_PATH*4];
};

struct pipeData3
{
	pipeData3 () { reset(); }
	void reset() { ZeroMemory(this, sizeof(pipeData3)); version = PIPEVERS3; launchApp = true; }

	int        version;
	bool       redirMisc;
	bool       redirMSI;
	bool       redirReg;
	bool       redirWFS;
	BYTE       memReg;
	bool       filReg;
	BYTE       discovery;
	bool       drawIcon;
	bool       drawFrame;
	bool       flashDisc;
	bool       iconDisc;
	bool       suspended;
	COLORREF   frameInner;
	COLORREF   frameOuter;
	CHAR       regIni[MAX_PATH];
	CHAR       regDat[MAX_PATH];
	CHAR       wfsIni[MAX_PATH];
	CHAR       wfsDat[MAX_PATH];
	BYTE       logRunInfo;
	bool       justPipeDat;
	bool       launchApp;
	bool       regMerge;
	bool       regIgnDel;
	bool       excAppDir;
	bool       wfsMerge;
	bool       stopMRU;
	bool       drvFakes;
	int        drvCount;
	CHAR       drvBase[MAX_PATH];
	pipeDrive  drvList[4];
};

struct pipeData4
{
	pipeData4 () { reset(); }
	void reset() { ZeroMemory(this, sizeof(pipeData4)); version = PIPEVERS4; launchApp = true; }

	int        version;
	bool       redirMisc;
	bool       redirMSI;
	bool       redirReg;
	bool       redirWFS;
	BYTE       memReg;
	bool       filReg;
	BYTE       discovery;
	bool       drawIcon;
	bool       drawFrame;
	bool       flashDisc;
	bool       iconDisc;
	bool       suspended;
	COLORREF   frameInner;
	COLORREF   frameOuter;
	CHAR       regIni[MAX_PATH];
	CHAR       regDat[MAX_PATH];
	CHAR       wfsIni[MAX_PATH];
	CHAR       wfsDat[MAX_PATH];
	BYTE       logRunInfo;
	bool       justPipeDat;
	bool       launchApp;
	bool       regMerge;
	bool       regIgnDel;
	bool       excAppDir;
	bool       wfsMerge;
	bool       stopMRU;
	bool       drvFakes;
	int        drvCount;
	CHAR       drvBase[MAX_PATH];
	pipeDrive  drvList[4];
};

struct pipeData5
{
	pipeData5 () { reset(); }
	void reset() { ZeroMemory(this, sizeof(pipeData5)); version = PIPEVERS5; launchApp = true; }

	int        version;
	BYTE       logRunInfo;
	bool       justPipeDat;
	bool       suspended;
	bool       launchApp;
	bool       redirMisc;
	int        numPlugins;
	pipePlugin plugins[1]; // this is just a base address for the first plugin's data
};

#if PIPEVERS == PIPEVERS1
#define pipeData pipeData1
#endif

#if PIPEVERS == PIPEVERS2
#define pipeData pipeData2
#endif

#if PIPEVERS == PIPEVERS3
#define pipeData pipeData3
#endif

#if PIPEVERS == PIPEVERS4
#define pipeData pipeData4
#endif

#if PIPEVERS == PIPEVERS5
#define pipeData pipeData5
#endif

#define PIPESIZE  sizeof(pipeData)
#define PIPESIZE1 sizeof(pipeData1)
#define PIPESIZE2 sizeof(pipeData2)
#define PIPESIZE3 sizeof(pipeData3)
#define PIPESIZE4 sizeof(pipeData4)
#define PIPESIZE5 sizeof(pipeData5)

#ifdef  DLLNAME
	#if PIPEVERS < PIPEVERS3
	#define PIPENAME _T("\\\\.\\pipe\\") DLLNAME
	#else
	#define PIPENAME  DLLNAME            _T("dat")
	#endif
#else
	#if PIPEVERS < PIPEVERS3
	#define PIPENAMEA  "\\\\.\\pipe\\"   DLLNAMEA
	#define PIPENAMEW L"\\\\.\\pipe\\"   DLLNAMEW
	#else
	#define PIPENAMEA DLLNAMEA            "dat"
	#define PIPENAMEW DLLNAMEW           L"dat"
	#endif

	#ifdef _UNICODE
		#define PIPENAME PIPENAMEW
	#else
		#define PIPENAME PIPENAMEA
	#endif
#endif

#endif

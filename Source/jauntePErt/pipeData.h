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
#define PIPEVERS5 (0x10120101) // use for the 0.6.0 JPE exe and dll version
#define PIPEVERS6 (0xFFFFFFFF)

// Following was moved to main.cpp
/*
#ifdef _JPEANSI
#define PIPEVERS   PIPEVERS4
#else
#define PIPEVERS   PIPEVERS5
#endif*/

#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
struct pipeDrive
{
	BYTE letter;
	BYTE type;
	BYTE crypt;
	int  serialno;
	CHAR volume[16];
	CHAR password[256];
};

typedef std::vector<pipeDrive> pipeDrives;
#endif

#if PIPEVERS == PIPEVERS6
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

struct pipeData
{
	int        version;
#if PIPEVERS <  PIPEVERS6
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
#endif
#if PIPEVERS == PIPEVERS1 || PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4
	CHAR       regIni[MAX_PATH];
	CHAR       regDat[MAX_PATH];
	CHAR       wfsIni[MAX_PATH];
	CHAR       wfsDat[MAX_PATH];
#endif
#if PIPEVERS == PIPEVERS5
	WCHAR      regIni[MAX_PATH];
	WCHAR      regDat[MAX_PATH];
	WCHAR      wfsIni[MAX_PATH];
	WCHAR      wfsDat[MAX_PATH];
#endif
#if PIPEVERS == PIPEVERS2
	short      regIni;
	short      regDat;
	short      wfsIni;
	short      wfsDat;
	short      pthEnd;
	CHAR       paths[MAX_PATH*4];
#endif
#if PIPEVERS >  PIPEVERS2
	BYTE       logRunInfo;
	bool       justPipeDat;
#endif
#if PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4 || PIPEVERS == PIPEVERS5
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
#endif
#if PIPEVERS == PIPEVERS4
	bool       stopBin;
	DWORD      jobPID;
	CHAR       jobIni[MAX_PATH];
#endif
#if PIPEVERS == PIPEVERS5
	bool       stopBin;
	DWORD      jobPID;
	WCHAR      jobIni[MAX_PATH];
	WCHAR      launch[MAX_PATH];
#endif
#if PIPEVERS == PIPEVERS6
	bool       suspended;
	bool       launchApp;
	bool       redirMisc;
	int        numPlugins;
	pipePlugin plugins[1];
#endif
};

#define PIPESIZE sizeof(pipeData)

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

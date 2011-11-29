// --------------------------------------------------------------------
//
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
// --------------------------------------------------------------------

#include "frameWork.h"
#include "eresource.h"
#include "version.h"

#undef  _MSGBOXINFO

#undef  _RESCOMPNONE
#undef  _RESCOMPZIP
#define _RESCOMPLZMA

#ifdef  _RESCOMPZIP
#include "zlib.h"
#endif

#ifdef  _RESCOMPLZMA
#include "lzma\lzmaEnc.h"
#include "lzma\lzmaDec.h"
#endif

// --------------------------------------------------------------------
#ifdef  _BUILD_MAKER
#include <commctrl.h>
#pragma comment(lib,    "user32")
#endif

// --------------------------------------------------------------------
#ifdef  _BUILD_CLEANUP
#pragma comment(lib,    "user32")
#endif

// --------------------------------------------------------------------
#ifdef  _BUILD_LOADER
extern "C" NTSYSAPI LONG NTAPI NtUnmapViewOfSection(HANDLE hProcess, PVOID baseAddr);

#ifndef STATUS_SUCCESS
#define STATUS_SUCCESS  0L
#endif

#pragma comment(lib,    "user32")
#pragma comment(lib,    "ntdll")
#endif

// --------------------------------------------------------------------
#ifdef  _BUILD_MAKER
#pragma comment(lib,    "comctl32")
#pragma comment(lib,    "comdlg32")
#pragma comment(lib,    "delayimp")
#pragma comment(linker, "/DELAYLOAD:comctl32.dll")
#pragma comment(linker, "/DELAYLOAD:comdlg32.dll")
#endif

// --------------------------------------------------------------------
#ifdef  _RESCOMPZIP
#ifdef  _DEBUG
#pragma comment(lib,    "zlibmt")
//#pragma comment(lib,    "zdll")
#else
#pragma comment(lib,    "zlibmt")
//#pragma comment(lib,    "zdll")
#endif
#endif

// --------------------------------------------------------------------
struct pipeDrive
{
	BYTE      letter;
	BYTE      type;
	BYTE      crypt;
	int       serialno;
	CHAR      volume[16];
	CHAR      password[256];
};

struct pipeData
{
	int       version;
	bool      redirMisc;
	bool      redirMSI;
	bool      redirReg;
	bool      redirWFS;
	BYTE      memReg;
	bool      filReg;
	BYTE      discovery;
	bool      drawIcon;
	bool      drawFrame;
	bool      flashDisc;
	bool      iconDisc;
	bool      suspended;
	COLORREF  frameInner;
	COLORREF  frameOuter;
	WCHAR     regIni[MAX_PATH];
	WCHAR     regDat[MAX_PATH];
	WCHAR     wfsIni[MAX_PATH];
	WCHAR     wfsDat[MAX_PATH];
	BYTE      logRunInfo;
	bool      justPipeDat;
	bool      launchApp;
	bool      regMerge;
	bool      regIgnDel;
	bool      excAppDir;
	bool      wfsMerge;
	bool      stopMRU;
	bool      drvFakes;
	int       drvCount;
	CHAR      drvBase[MAX_PATH];
	pipeDrive drvList[4];
	bool      stopBin;
	DWORD     jobPID;
	WCHAR     jobIni[MAX_PATH];
	WCHAR     launch[MAX_PATH];
};

// --------------------------------------------------------------------
enum resType
{
	rtAppExe=1,
	rtJPEDLL,
	rtJPEDat,
	rtJPEIni,
	rtJPEReg,
	rtCleanup
};

#pragma pack(push, packkeep, 1)

struct ResHdr
{
	BYTE  magic[4]; // JPEv, where v is the version number
	ULONG size;     // original size of the stored compressed data
};

#pragma pack(pop, packkeep)

// --------------------------------------------------------------------
#define DLLNAME     _T("jauntePE32")
#define MINREGMAPSZ (1024*128)

// --------------------------------------------------------------------
BYTE*   ExtractResource(UINT resID, DWORD& size, bool open=true);
BYTE*   GetPipeData(LPCTSTR modpath, LPCTSTR ininame, DWORD& pdsize);
ULONG   GetSectCharsAccess(ULONG chars);
int     LoadInMemoryExe(HANDLE hProcess, HANDLE hThread, LPCBYTE pExe);
int     PackResIntoMe(LPCTSTR modpath);
int     PrepApp(LPCTSTR modpath, LPCTSTR apppath, LPCTSTR jpepath, PROCESS_INFORMATION& pi);
int     PrepDat(LPCTSTR name, DWORD pid, HANDLE& hMap, LPCTSTR modpath);
int     PrepIni(LPCTSTR name, DWORD pid, HANDLE& hMap);
int     PrepJPE(LPTSTR  path, int plen);
int     PrepReg(LPCTSTR name, DWORD pid, HANDLE& hMap);
int     PrepZZZ(HANDLE hProcess, LPCTSTR jpepath, LPCTSTR ldrpath, HANDLE hDatMap, HANDLE hIniMap, HANDLE hRegMap, PROCESS_INFORMATION& pi);
bool    ProcessJobWait(HANDLE hProcess, LPCTSTR name);
bool    ResOpen(LPBYTE  pDest, LPCBYTE pData, ULONG& size);
BYTE*   ResOpen(LPCBYTE pData, ULONG&  size);
BYTE*   ResSave(LPCBYTE pData, ULONG&  size);
bool    ResSaveBeg(LPCTSTR dstp);
bool    ResSaveEnd(bool discard);
void    ResSaveAppInfo(LPCTSTR exepath);
int     ResSaveData(LPCBYTE data, DWORD size, UINT resID);
int     ResSaveFile(LPCTSTR file, UINT resID);
bool    ResSaveSet(UINT resID, LPCVOID data, UINT size);
void    SetPipeWFSDat(pipeData& pd, LPCTSTR apppath, int size);
int     StopMe(int status, HANDLE& hRegMap, HANDLE& hDatMap, HANDLE& hIniMap, PROCESS_INFORMATION& pi);
int     WaitAndCleanup();
int     WaitAndCleanup(HANDLE hProcess, LPCTSTR jpepath, LPCTSTR ldrpath, HANDLE hRegMap, HANDLE hDatMap, HANDLE hIniMap);
LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

void    ToAChar(LPSTR  astr, LPCTSTR tstr, int size);
void    ToWChar(LPWSTR wstr, LPCTSTR tstr, int size);

#ifdef _BUILD_CLEANUP
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int main()
#else
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR cmdLine, int showCmd)
#endif
{
#ifdef _BUILD_CLEANUP
	return WaitAndCleanup();
#endif

	TCHAR                modpath[4096];
	GetModuleFileName(0, modpath, ARRAYOF(modpath));

#ifdef _BUILD_MAKER
	InitCommonControls();
	return PackResIntoMe(modpath);
#endif

#ifdef _BUILD_LOADER
	int                 rc;
	PROCESS_INFORMATION pia, piz;
	HANDLE              hRegMap = 0, hDatMap = 0, hIniMap = 0;

	ZeroMemory(&pia,  sizeof(pia));
	ZeroMemory(&piz,  sizeof(piz));

	TCHAR             jpepath[4096] = _T("");
	if( rc = PrepJPE (jpepath, ARRAYOF(jpepath)) )
		return StopMe(rc, hRegMap, hDatMap, hIniMap, pia);

	if( rc = PrepApp (_T("JPELoader"), modpath, jpepath, pia) )
		return StopMe(rc, hRegMap, hDatMap, hIniMap, pia);

	TCHAR             datpath[4096] = DLLNAME _T("dat");
	if( rc = PrepDat (datpath, pia.dwProcessId, hDatMap, modpath) )
		return StopMe(rc, hRegMap, hDatMap, hIniMap, pia);

	TCHAR             inipath[4096] = DLLNAME _T("ini");
	if( rc = PrepIni (inipath, pia.dwProcessId, hIniMap) )
		return StopMe(rc, hRegMap, hDatMap, hIniMap, pia);

	TCHAR             regpath[4096] = DLLNAME _T("reg");
	if( rc = PrepReg (regpath, pia.dwProcessId, hRegMap) )
		return StopMe(rc, hRegMap, hDatMap, hIniMap, pia);

	if( rc = PrepZZZ (pia.hProcess, jpepath, modpath, hDatMap, hIniMap, hRegMap, piz) )
		return StopMe(rc, hRegMap, hDatMap, hIniMap, pia);

	ResumeThread(pia.hThread);
	CloseHandle (pia.hThread);
	CloseHandle (pia.hProcess);

	ResumeThread(piz.hThread);
	CloseHandle (piz.hThread);
	CloseHandle (piz.hProcess);

	CloseHandle (hRegMap);
	CloseHandle (hDatMap);
	CloseHandle (hIniMap);
#endif

	return 0;
} 

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
BYTE* ExtractResource(UINT resID, DWORD& size, bool open)
{
	// locate, load, and get a pointer to the resource data

	HRSRC   hResDat = FindResource(0, MAKEINTRESOURCE(resID), RT_RCDATA);

	HGLOBAL hResGbl = hResDat ?  LoadResource  (0, hResDat) : 0;
	PVOID   pResDat = hResGbl ?  LockResource     (hResGbl) : 0;
	DWORD   resSize = hResDat ?  SizeofResource(0, hResDat) : 0;

	if( !pResDat ||  !resSize )  return (BYTE*)1;

	// ResOpen call has resSize returned as the uncompressed size
	// ResOpen call has pMemDat returned as the uncompressed buffer, newly allocated

	BYTE* pMemDat   = open    ?  ResOpen((BYTE*)pResDat, resSize) : (BYTE*)pResDat;
	if(  !pMemDat )   return (BYTE*)2;

	size =  resSize; // ResOpen returns uncompressed buffer size via 2nd parm

	if( open )
	{
		UnlockResource(hResGbl);
		FreeResource  (hResGbl);
	}

	return pMemDat;
}
#endif

#ifdef _BUILD_MAKER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
BYTE* GetPipeData(LPCTSTR apppath, LPCTSTR ininame, DWORD& pdsize)
{
	pipeData    pd;
	ZeroMemory(&pd,  sizeof(pd));

	TCHAR                                 inipath[4096];
	GetCurrentDirectory(ARRAYOF(inipath), inipath);

	_tcscat(inipath, _T("\\"));
	_tcscat(inipath,  ininame);

	pd.version     = 0x10120101; // 0.6.0 compatible
	pd.redirMisc   = GetPrivateProfileInt(_T("Redirection"), _T("RedirMisc"),    0, inipath) == 1;
	pd.redirMSI    = GetPrivateProfileInt(_T("Redirection"), _T("RedirMSI"),     0, inipath) == 1;
	pd.redirReg    = GetPrivateProfileInt(_T("Registry"),    _T("Use"),          0, inipath) == 1;
	pd.redirWFS    = GetPrivateProfileInt(_T("Filesystem"),  _T("Use"),          0, inipath) == 1;
	pd.memReg      = 3;
	pd.filReg      = GetPrivateProfileInt(_T("Redirection"), _T("FillRegistry"), 0, inipath) == 1;
//	pd.discovery;
//	pd.drawIcon;
//	pd.drawFrame;
//	pd.flashDisc;
//	pd.iconDisc;
//	pd.suspended;
//	pd.frameInner;
//	pd.frameOuter;
	wcsncpy(pd.regIni, L"jauntePE.ini", MAX_PATH);
	wcsncpy(pd.regDat, L"jauntePE.reg", MAX_PATH);
	wcsncpy(pd.wfsIni, L"jautnePE.ini", MAX_PATH);
//	wcsncpy(pd.wfsDat, L".",            MAX_PATH);
//	wcsncpy(pd.wfsDat, appdirw,         MAX_PATH);
//	wcsncat(pd.wfsDat, L"\\",           MAX_PATH);
//	pd.logRunInfo;
	pd.justPipeDat = true;
//	pd.launchApp;
	pd.regMerge    = GetPrivateProfileInt(_T("Redirection"), _T("RegMerge"),     0, inipath) == 1;
	pd.regIgnDel   = GetPrivateProfileInt(_T("Redirection"), _T("RegIgnDel"),    0, inipath) == 1;
	pd.wfsMerge    = GetPrivateProfileInt(_T("Redirection"), _T("WFSMerge"),     0, inipath) == 1;

	SetPipeWFSDat(pd, apppath, MAX_PATH);

	pdsize         = sizeof(pd);

	BYTE*  ppd     = new BYTE[pdsize];
	memcpy(ppd, &pd, pdsize);
	return ppd;
}
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
ULONG GetSectCharsAccess(ULONG chars)
{
	static const ULONG map[] =
	{
		PAGE_NOACCESS,  PAGE_EXECUTE,           PAGE_READONLY,  PAGE_EXECUTE_READ,
		PAGE_READWRITE, PAGE_EXECUTE_READWRITE, PAGE_READWRITE, PAGE_EXECUTE_READWRITE
	};

	return map[chars >> 29];
}
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
// This function has its origins in a forum post made in the thread at
// http://stackoverflow.com/questions/305203/createprocess-from-memory-buffer.
//
// Code for the method indicated was originally posted to the public domain at
// http://www.deja.com/getdoc.xp?AN=588030398.
//
// A follow up reworked code post was made and can be found at
// http://groups.google.com/group/comp.os.ms-windows.programmer.win32/msg/3fa4e10562db1d03
// --------------------------------------------------------------------
int LoadInMemoryExe(HANDLE hProcess, HANDLE hThread, LPCBYTE pExe)
{
	CONTEXT                         context = { CONTEXT_INTEGER };
	if( !GetThreadContext(hThread, &context) )
		return 1;

	// get the ImageBaseAddress of the process

	PVOID                                                   iba;
	if( !ReadProcessMemory(hProcess, (PCHAR)context.Ebx+8, &iba, sizeof(iba), 0) )
		return 2;

	// unmap the virtual address of the IBA so we can 'step on it' with our in-memory exe

	if( NtUnmapViewOfSection(hProcess, iba) != STATUS_SUCCESS )
		return 3;

	PIMAGE_NT_HEADERS nt = PIMAGE_NT_HEADERS(PCHAR(pExe) + PIMAGE_DOS_HEADER(pExe)->e_lfanew);

	// 'load' the in-memory exe's nt header to the process

	PVOID base = VirtualAllocEx(hProcess, (PVOID)nt->OptionalHeader.ImageBase,
								nt->OptionalHeader.SizeOfImage, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
	if(  !base ) return 4;

	if( !WriteProcessMemory(hProcess, base, pExe, nt->OptionalHeader.SizeOfHeaders, 0) )
		return 5;

	// 'load' all of the in-memory exe's sections to the process

	DWORD                 op;
	LPVOID                sectAddr;
	PIMAGE_SECTION_HEADER sect = IMAGE_FIRST_SECTION(nt);

	for( ULONG i = 0; i < nt->FileHeader.NumberOfSections; i++ )
	{
		sectAddr = (PCHAR)base + sect[i].VirtualAddress;

		if( !WriteProcessMemory(hProcess, sectAddr, (PCHAR)pExe+sect[i].PointerToRawData, sect[i].SizeOfRawData, 0) )
			return 6;

		if( !VirtualProtectEx(hProcess, sectAddr, sect[i].Misc.VirtualSize, GetSectCharsAccess(sect[i].Characteristics), &op) )
			return 7;
	}

	// change the process's pointer to the PEB to that of the in-memory exe's ImageBase

	if( !WriteProcessMemory(hProcess, (PCHAR)context.Ebx+8, &base, sizeof(base), 0) )
		return 8;

	// change the process's entry point to that of the in-memory exe's

	context.Eax = (ULONG)base + nt->OptionalHeader.AddressOfEntryPoint;

	if( !SetThreadContext(hThread, &context) )
		return 9;

	return 0;
}
#endif

#ifdef _BUILD_MAKER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int PackResIntoMe(LPCTSTR modpath)
{
	TCHAR        cdir[4096] =  _T("");
	TCHAR        exep[4096] =  _T("");
	LPCTSTR      filter     =  _T("Apps\0*.exe\0\0\0");
	LPCTSTR      title      =  _T("Browse to and 'Open' the app exe to pack into a JPE Loader executable:");
	DWORD        flags      =   OFN_DONTADDTORECENT | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	OPENFILENAME ofn        = { sizeof(ofn), 0, 0, filter, 0, 0, 1, exep, ARRAYOF(exep), 0, 0, 0, title, flags, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	GetCurrentDirectory(ARRAYOF(cdir), cdir);

	if( !GetOpenFileName(&ofn) )
		return 1;

	SetCurrentDirectory(cdir);

	TCHAR dstp[4096], srcp[4096], *file;

	GetFullPathName(modpath, ARRAYOF(dstp), dstp, &file);

	_tcsncpy(file, _T("JPELoader.exe"),  ARRAYOF(dstp)-(file-dstp));
	_tcsncpy(srcp, dstp,                 ARRAYOF(srcp));

	_tcsncpy(file, exep+ofn.nFileOffset, ARRAYOF(dstp)-(file-dstp));

	if( CopyFile(srcp, dstp, FALSE) )
	{
		if( ResSaveBeg(dstp) )
		{
			DWORD   pipeLen;
			LPCTSTR jpename = _T("jauntePE.dll");
			LPCTSTR ininame = _T("jauntePE.ini");
			LPCTSTR regname = _T("jauntePE.reg");
			LPCTSTR zzzname = _T("JPECleanup.exe");
			BYTE*   pipeDat =     GetPipeData(exep, ininame, pipeLen);
			LPCTSTR files[] =   { exep,  jpename, 0,       ininame, regname, zzzname };
			BYTE*   datas[] =   { 0,     0,       pipeDat, 0,       0,       0 };
			DWORD   sizes[] =   { 0,     0,       pipeLen, 0,       0,       0 };

			for( size_t f = 0; f < ARRAYOF(files); f++ )
			{
				if( files[f] )
				{
					ResSaveFile(files[f], f+1);
				}
				else
				if( datas[f] && sizes[f] )
				{
					ResSaveData(datas[f], sizes[f], f+1);
				}
			}

			delete [] pipeDat;

			ResSaveAppInfo(exep);

			ResSaveEnd(false);
		}
	}

	return 0;
}
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int PrepApp(LPCTSTR modpath, LPCTSTR apppath, LPCTSTR jpepath, PROCESS_INFORMATION& pi)
{
	DWORD size    =  0;
	BYTE* pMemExe =  ExtractResource(rtAppExe, size);
	if(   pMemExe < (BYTE*)3 ) return (int)pMemExe;

	STARTUPINFO         si;
	int                 rc    =   0; // default to success
	DWORD               flags =   CREATE_SEPARATE_WOW_VDM | CREATE_SUSPENDED;
	SECURITY_ATTRIBUTES psa   = { sizeof(psa), 0, TRUE };

	ZeroMemory(&si, sizeof(si));
	si.cb =         sizeof(si);

	TCHAR    cmdline[4096];
	_tcsncpy(cmdline, GetCommandLine(), ARRAYOF(cmdline));

	if( CreateProcess(0, cmdline, &psa, 0, FALSE, flags, 0, 0, &si, &pi) )
	{
		rc = LoadInMemoryExe(pi.hProcess, pi.hThread, (LPCBYTE)pMemExe);

		if( rc )
		{
			rc += 3;
		}
		else
		{
			HMODULE hJPE = LoadLibrary(jpepath);

			if( hJPE )
			{
				typedef int (WINAPI *tdJPEInject)(HANDLE hProcess, HANDLE hThread);
				tdJPEInject JPEInject = (tdJPEInject)GetProcAddress(hJPE, "JPEInject");

				if( JPEInject )
				{
					int rc = JPEInject(pi.hProcess, pi.hThread);
					if( rc ) rc = 14;
				}

				FreeLibrary(hJPE);
			}
			else
				rc = 13;
		}
	}
	else
		rc = 3;

	delete [] pMemExe;

	return rc;
}
#endif

#ifdef _BUILD_LOADER
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int PrepDat(LPCTSTR name, DWORD pid, HANDLE& hMap, LPCTSTR modpath)
{
	DWORD resSize =  0;
	BYTE* pMemRes =  ExtractResource(rtJPEDat, resSize, false);
	if(   pMemRes < (BYTE*)3 )  return (int)pMemRes;

	int                 rc  =   0; // default to success
	SECURITY_ATTRIBUTES msa = { sizeof(msa), 0, TRUE };

	TCHAR      mapn[1024];
	_sntprintf(mapn, ARRAYOF(mapn), _T("%s%lu"), name, pid);

	hMap = CreateFileMapping(INVALID_HANDLE_VALUE, &msa, PAGE_READWRITE | SEC_COMMIT, 0, ((ResHdr*)pMemRes)->size+sizeof(UINT), mapn);

	if( hMap )
	{
		BYTE* pData = (BYTE*)MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

		if( pData )
		{
			*((UINT*)pData) =  ((ResHdr*)pMemRes)->size;
			ResOpen (pData+sizeof(UINT), pMemRes, resSize);
			SetPipeWFSDat(*((pipeData*)pData), modpath, MAX_PATH);
			UnmapViewOfFile(pData);
		}
		else
			rc = 4;
	}
	else
		rc = 3;

	return rc;
}
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int PrepIni(LPCTSTR name, DWORD pid, HANDLE& hMap)
{
	DWORD resSize =  0;
	BYTE* pMemRes =  ExtractResource(rtJPEIni, resSize, false);
	if(   pMemRes < (BYTE*)3 )  return (int)pMemRes;

	int                 rc  =   0; // default to success
	SECURITY_ATTRIBUTES msa = { sizeof(msa), 0, TRUE };

	TCHAR      mapn[1024];
	_sntprintf(mapn, ARRAYOF(mapn), _T("%s%lu"), name, pid);

	hMap = CreateFileMapping(INVALID_HANDLE_VALUE, &msa, PAGE_READWRITE | SEC_COMMIT, 0, ((ResHdr*)pMemRes)->size+sizeof(UINT), mapn);

	if( hMap )
	{
		BYTE* pData = (BYTE*)MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

		if( pData )
		{
			*((UINT*)pData) =  ((ResHdr*)pMemRes)->size;
			ResOpen (pData+sizeof(UINT), pMemRes, resSize);
			UnmapViewOfFile(pData);
		}
		else
			rc = 4;
	}
	else
		rc = 3;

	return rc;
}
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int PrepJPE(LPTSTR path, int plen)
{
	DWORD  resSize =  0;
	BYTE*  pMemRes =  ExtractResource(rtJPEDLL, resSize, false);
	if(    pMemRes < (BYTE*)3 ) return (int)pMemRes;

	TCHAR  dlldir[4096];
	int    rc = 0; // default to success

	GetTempPath    (plen,  path);
	GetTempFileName(path, _T("JPE"), 0, dlldir);
	DeleteFile     (dlldir);
	CreateDirectory(dlldir, 0);
	_tcsncpy(path,  dlldir,                     plen);
	_tcsncat(path, _T("\\") DLLNAME _T(".dll"), plen);

	HANDLE hFile =  CreateFile(path, GENERIC_READ | GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, 0);

	if( hFile   !=  INVALID_HANDLE_VALUE )
	{
		HANDLE hMap = CreateFileMapping(hFile, 0, PAGE_READWRITE | SEC_COMMIT, 0, ((ResHdr*)pMemRes)->size, 0);

		if( hMap )
		{
			BYTE* pData = (BYTE*)MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

			if( pData )
			{
				ResOpen(pData, pMemRes, resSize);
				UnmapViewOfFile(pData);
			}
			else
				rc = 5;

			CloseHandle(hMap);
		}
		else
			rc = 4;

		CloseHandle(hFile);
	}
	else
	{
		rc = 3;
	}

	if( rc )
	{
		DeleteFile     (path);
		RemoveDirectory(dlldir);
	}

	return rc;
}
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int PrepReg(LPCTSTR name, DWORD pid, HANDLE& hMap)
{
	DWORD resSize =  0;
	BYTE* pMemRes =  ExtractResource(rtJPEReg, resSize, false);
	if(   pMemRes < (BYTE*)3 )  return (int)pMemRes;

	int                 rc  =   0; // default to success
	SECURITY_ATTRIBUTES msa = { sizeof(msa), 0, TRUE };

	TCHAR      mapn[1024];
	_sntprintf(mapn, ARRAYOF(mapn), _T("%s%lu"), name, pid);

//	UINT sizeMap = size;
	UINT sizeMap = ((ResHdr*)pMemRes)->size;
//
	if( sizeMap  < MINREGMAPSZ )
		sizeMap  = MINREGMAPSZ;

	hMap = CreateFileMapping(INVALID_HANDLE_VALUE, &msa, PAGE_READWRITE | SEC_COMMIT, 0, sizeMap+sizeof(UINT), mapn);
//	hMap = CreateFileMapping(INVALID_HANDLE_VALUE, &msa, PAGE_READWRITE | SEC_COMMIT, 0, sizeMap+sizeof(UINT)*2, mapn);

	if( hMap )
	{
		BYTE* pData = (BYTE*)MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

		if( pData )
		{
			*((UINT*)pData)   = ((ResHdr*)pMemRes)->size;
//			*((UINT*)pData)   =   sizeMap;
//			*((UINT*)pData+1) = ((ResHdr*)pMemRes)->size;
			ResOpen (pData+sizeof(UINT), pMemRes, resSize);
//			ResOpen (pData+sizeof(UINT)*2, pMemRes, resSize);
			UnmapViewOfFile(pData);
		}
		else
			rc = 4;
	}
	else
		rc = 3;

	return rc;
}
#endif

#ifdef _BUILD_LOADER
// ----------------------------------------------------------------------------
int PrepZZZ(HANDLE hProcess, LPCTSTR jpepath, LPCTSTR ldrpath, HANDLE hDatMap, HANDLE hIniMap, HANDLE hRegMap, PROCESS_INFORMATION& pi)
{
	DWORD size    =  0;
	BYTE* pMemExe =  ExtractResource(rtCleanup, size);
	if(   pMemExe < (BYTE*)3 ) return (int)pMemExe;

	STARTUPINFO         si;
	int                 rc    = 0; // default to success
	DWORD               flags = CREATE_SUSPENDED | DETACHED_PROCESS | IDLE_PRIORITY_CLASS;

	ZeroMemory(&si,  sizeof(si));
	ZeroMemory(&pi,  sizeof(pi));
	si.cb =          sizeof(si);
	si.wShowWindow = SW_HIDE;

	TCHAR    nbr[64];
	TCHAR    cmdline[4096] = _T("dllhost -p");
	_tcsncat(cmdline,        _ultot((ULONG)hProcess, nbr, 10), ARRAYOF(cmdline));
	_tcsncat(cmdline,        _T(" -j"),                        ARRAYOF(cmdline));
	_tcsncat(cmdline,         jpepath,                         ARRAYOF(cmdline));
	_tcsncat(cmdline,        _T(" -l"),                        ARRAYOF(cmdline));
	_tcsncat(cmdline,         ldrpath,                         ARRAYOF(cmdline));
	_tcsncat(cmdline,        _T(" -d"),                        ARRAYOF(cmdline));
	_tcsncat(cmdline,        _ultot((ULONG)hDatMap,  nbr, 10), ARRAYOF(cmdline));
	_tcsncat(cmdline,        _T(" -i"),                        ARRAYOF(cmdline));
	_tcsncat(cmdline,        _ultot((ULONG)hIniMap,  nbr, 10), ARRAYOF(cmdline));
	_tcsncat(cmdline,        _T(" -r"),                        ARRAYOF(cmdline));
	_tcsncat(cmdline,        _ultot((ULONG)hRegMap,  nbr, 10), ARRAYOF(cmdline));

#ifdef _MSGBOXINFO
	MessageBox(0, cmdline, _T("JPE Loader - JPE Cleanup command line"), MB_OK);
#endif

	if( CreateProcess(0, cmdline, 0, 0, TRUE, flags, 0, 0, &si, &pi) )
	{
		rc = LoadInMemoryExe(pi.hProcess, pi.hThread, (LPCBYTE)pMemExe);

		if( rc )
			rc += 3;
	}

	delete [] pMemExe;

	return rc;
}
#endif

#ifdef _BUILD_CLEANUP
// ----------------------------------------------------------------------------
bool ProcessJobWait(HANDLE hProcess, LPCTSTR name)
{
	TCHAR    nbr[64];
	TCHAR    jobname[1024];
	_tcsncpy(jobname,  name,                         ARRAYOF(jobname));
	_tcsncat(jobname, _itot((int)hProcess, nbr, 10), ARRAYOF(jobname));
	_tcsncat(jobname, _T(".job"),                    ARRAYOF(jobname));

	bool   err  = true;
	HANDLE hJob = CreateJobObject(NULL, jobname);

	if( hJob )
	{
		HANDLE hCompPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, 0, 0, 1);

		if( hCompPort )
		{
			JOBOBJECT_ASSOCIATE_COMPLETION_PORT jacp = { 0, hCompPort };

			if( SetInformationJobObject(hJob, JobObjectAssociateCompletionPortInformation, &jacp, sizeof(jacp)) )
			{
				if( AssignProcessToJobObject(hJob, hProcess) )
				{
					DWORD       nbt = 0;
					ULONG_PTR   ck  = 0;
					OVERLAPPED* pO  = NULL;

					while( true )
					{
						if( GetQueuedCompletionStatus(hCompPort, &nbt, &ck, &pO, 500) )
						{
							if( nbt == JOB_OBJECT_MSG_ACTIVE_PROCESS_ZERO )
							{
								err =  false;
								break;
							}
						}
					}
				}
			}

			CloseHandle(hCompPort);

			if( err )
				TerminateJobObject(hJob, 0);
		}

		CloseHandle(hJob);
	}

	return !err;
}
#endif

// --------------------------------------------------------------------
// --------------------------------------------------------------------
#ifdef _RESCOMPLZMA
// --------------------------------------------------------------------
void*    LzmaSzAlloc(void* p, size_t size) { p = p; return malloc(size); }
void     LzmaSzFree (void* p, void*  addr) { p = p; free(addr); }
ISzAlloc LzmaAlloc = { LzmaSzAlloc, LzmaSzFree };
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
bool ResOpen(LPBYTE pDest, LPCBYTE pData, ULONG& size) // uncompress from one memory location to another
{
#ifdef _RESCOMPNONE
	ResHdr*     pHdr  = (ResHdr*)pData;
	ULONG       dLen  =  pHdr->size;
	memcpy(pDest, pData+sizeof(ResHdr), size-sizeof(ResHdr));
	return true;
#endif
#ifdef _RESCOMPZIP
	ResHdr*     pHdr  = (ResHdr*)pData;
	ULONG       dLen  =  pHdr->size;
	int         ret   =  uncompress(pDest, &dLen, pData+sizeof(ResHdr), size-sizeof(ResHdr));
	size              =  dLen;
	return      ret  ==  0;
#endif
#ifdef _RESCOMPLZMA
	ResHdr*     pHdr  = (ResHdr*)pData;
	size_t      dLen  =  pHdr->size;
	size_t      hLen  =  sizeof(ResHdr);
	size_t      pLen  =  LZMA_PROPS_SIZE;
	size_t      sLen  =  size  - hLen - pLen;
	const BYTE* pProp =  pData + hLen;
	ELzmaStatus stat  =  LZMA_STATUS_NOT_SPECIFIED;
	int         rc    =  LzmaDecode(pDest, &dLen, pData+hLen+pLen, &sLen, pProp, pLen, LZMA_FINISH_ANY, &stat, &LzmaAlloc);
	size              =  dLen;
	return      rc   ==  0;
#endif
}
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
BYTE* ResOpen(LPCBYTE pData, ULONG& size) // uncompress from one memory location to another
{
#ifdef _RESCOMPNONE
	ResHdr*     pHdr  = (ResHdr*)pData;
	ULONG       dLen  =  pHdr->size;
	BYTE*       pDest =  new BYTE[dLen];
	memcpy(pDest, pData+sizeof(ResHdr), size-sizeof(ResHdr));
	size              =  dLen;
	return      pDest;
#endif
#ifdef _RESCOMPZIP
	ResHdr*     pHdr  = (ResHdr*)pData;
	ULONG       dLen  =  pHdr->size;
	BYTE*       pDest =  new BYTE[dLen];
	int         ret   =  uncompress(pDest, &dLen, pData+sizeof(ResHdr), size-sizeof(ResHdr));
	size              =  dLen;
	return      pDest;
#endif
#ifdef _RESCOMPLZMA
	ResHdr*     pHdr  = (ResHdr*)pData;
	size_t      dLen  =  pHdr->size;
	size_t      hLen  =  sizeof(ResHdr);
	size_t      pLen  =  LZMA_PROPS_SIZE;
	size_t      sLen  =  size  -  hLen - pLen;
	BYTE*       pDest =  new BYTE[dLen];
	const BYTE* pProp =  pData +  hLen;
	ELzmaStatus stat  =  LZMA_STATUS_NOT_SPECIFIED;
	int         rc    =  LzmaDecode(pDest, &dLen, pData+hLen+pLen, &sLen, pProp, pLen, LZMA_FINISH_ANY, &stat, &LzmaAlloc);
	size              =  dLen;
	return      pDest;
#endif
}
#endif

#if defined(_BUILD_CLEANUP) || defined(_BUILD_MAKER)
// --------------------------------------------------------------------
BYTE* ResSave(LPCBYTE pData, ULONG& size) // compress from one memory location to another
{
#ifdef _RESCOMPNONE
	size_t     dLen  =  size;
	BYTE*      pDest =  new BYTE[dLen + sizeof(ResHdr)];
	memcpy(pDest+sizeof(ResHdr), pData, size);
	ResHdr*    pHdr  = (ResHdr*)pDest;
	pHdr->magic[0]   = 'J';
	pHdr->magic[1]   = 'P';
	pHdr->magic[2]   = 'E';
	pHdr->magic[3]   = '1';
	pHdr->size       =  size;
	size             =  dLen + sizeof(ResHdr);
	return     pDest;
#endif
#ifdef _RESCOMPZIP
	uLong      dLen  =  compressBound(size);
	BYTE*      pDest =  new  BYTE [dLen +sizeof(ResHdr)];
//	int        rc    =  compress  (pDest+sizeof(ResHdr), &dLen, (BYTE*)pData, size);
	int        rc    =  compress2 (pDest+sizeof(ResHdr), &dLen, (BYTE*)pData, size, 9);
	ResHdr*    pHdr  = (ResHdr*)pDest;
	pHdr->magic[0]   = 'J';
	pHdr->magic[1]   = 'P';
	pHdr->magic[2]   = 'E';
	pHdr->magic[3]   = '1';
	pHdr->size       =  size;
	size             =  dLen + sizeof(ResHdr);
	return     pDest;
#endif
#ifdef _RESCOMPLZMA
	CLzmaEncProps      props;
	ZeroMemory       (&props, sizeof(props));
	LzmaEncProps_Init(&props);

	props.numThreads   = 1; // LzmaEncode fails in JPE Cleanup usage if not set to 1 - why?
	props.writeEndMark = 0;

	size_t     sLen  =  size;
	size_t     dLen  =  size;
	size_t     hLen  =  sizeof(ResHdr);
	size_t     pLen  =  LZMA_PROPS_SIZE;
	BYTE*      pDest =  new BYTE  [dLen +hLen+pLen];
	BYTE*      pProp =             pDest+hLen;
	SRes       rc    =  LzmaEncode(pDest+hLen+pLen, &dLen, pData, sLen, &props, pProp, &pLen, props.writeEndMark, 0, &LzmaAlloc, &LzmaAlloc);

#ifdef _MSGBOXINFO
	if( rc != SZ_OK )
	{
		TCHAR   nbr[64];
		tstring msg = tstring(_T("LzmaEncode error: ")) + _itot(rc, nbr, 10);
		MessageBox(0, msg.c_str(), _T("ResSave"), MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
	}
#endif

	ResHdr*    pHdr  = (ResHdr*)pDest;
	pHdr->magic[0]   = 'J';
	pHdr->magic[1]   = 'P';
	pHdr->magic[2]   = 'E';
	pHdr->magic[3]   = '1';
	pHdr->size       =  size;
	size             =  dLen + hLen + pLen;
	delete []  pProp;
	return     pDest;
#endif
}
#endif

#if defined(_BUILD_CLEANUP) || defined(_BUILD_MAKER)
// --------------------------------------------------------------------
// --------------------------------------------------------------------
static eresource dres;

// --------------------------------------------------------------------
bool ResSaveBeg(LPCTSTR dstp) { return dres.Begin(dstp, false); }
bool ResSaveEnd(bool discard) { return dres.End(discard); }
bool ResSaveSet(UINT resID, LPCVOID data, UINT size) { return dres.PackData(resID, RT_RCDATA, data, size); }
// --------------------------------------------------------------------
#endif

#ifdef _BUILD_MAKER
// --------------------------------------------------------------------
void ResSaveAppInfo(LPCTSTR exepath)
{
	HMODULE hExe = LoadLibraryEx(exepath, 0, LOAD_LIBRARY_AS_DATAFILE);

	if( hExe )
	{
		dres.AddIcon(hExe, 1);
		FreeLibrary (hExe);
	}

	if( dres.SetVersionInfoBeg() )
	{
		version ever(exepath);
		wstring desc = ever.GetFileDescription();
		wstring name = ever.GetProductName();

		dres.SetFileDescription(desc.c_str());
		dres.SetProductName(name.c_str());
		dres.SetVersionInfoEnd();
	}
}
#endif

#if defined(_BUILD_CLEANUP) || defined(_BUILD_MAKER)
// --------------------------------------------------------------------
int ResSaveData(LPCBYTE data, DWORD size, UINT resID)
{
	int   ret   =   0; // default to success
	BYTE* bytes =   ResSave(data, size);
	if(  !bytes || !size )
		ret = 1;
	else
		ret = ResSaveSet(resID, bytes, size) ? 0 : 2;

	if( bytes )
		delete [] bytes;

	return ret;
}
#endif

#ifdef _BUILD_MAKER
// --------------------------------------------------------------------
int ResSaveFile(LPCTSTR file, UINT resID)
{
	int ret = 0; // default to success

	if( GetFileAttributes(file) == 0xFFFFFFFF )
	{
		ret = 1;
	}
	else
	{
		HANDLE hFile =  CreateFile(file, GENERIC_READ, 0, 0, OPEN_EXISTING, 0, 0);
		if(    hFile == INVALID_HANDLE_VALUE )
		{
			ret = 2;
		}
		else
		{
			DWORD size = GetFileSize(hFile, 0);
			if(  !size )
			{
				ret = 3;
			}
			else
			{
				BYTE* bytes = new BYTE[size];

				DWORD                              read = 0;
				if( !ReadFile(hFile, bytes, size, &read,  0) || read != size )
				{
					ret = 4;
				}
				else
				{
					CloseHandle(hFile);

					ret = ResSaveData(bytes, size, resID);

					if( ret )
						ret += 4;
				}

				if( bytes )
					delete [] bytes;
			}
		}
	}

	return ret;
}
#endif

#if defined(_BUILD_LOADER) || defined(_BUILD_MAKER)
// --------------------------------------------------------------------
// --------------------------------------------------------------------
void SetPipeWFSDat(pipeData& pd, LPCTSTR apppath, int size)
{
	WCHAR   apppathw[4096], appdirw[4096], tmpdirw[4096];

	ToWChar(apppathw, apppath, ARRAYOF(apppathw));

	_wsplitpath(apppathw,  appdirw, tmpdirw, 0, 0);
	wcsncat    (appdirw,   tmpdirw, ARRAYOF(appdirw));
//	wcsncat    (appdirw, L"JPEPFS", ARRAYOF(appdirw));
	wcsncat    (appdirw, L"\\",     ARRAYOF(appdirw));

//	wcsncpy(pd.wfsDat, L".",    size);
	wcsncpy(pd.wfsDat, appdirw, size);
}
#endif

#ifdef _BUILD_LOADER
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int StopMe(int status, HANDLE& hRegMap, HANDLE& hDatMap, HANDLE& hIniMap, PROCESS_INFORMATION& pi)
{
	if( hRegMap )
		CloseHandle(hRegMap);

	if( hDatMap )
		CloseHandle(hDatMap);

	if( hIniMap )
		CloseHandle(hIniMap);

	if( pi.hProcess )
	{
		TerminateProcess(pi.hProcess, 0);
		CloseHandle(pi.hProcess);
	}

	if( pi.hThread )
		CloseHandle(pi.hThread);

	return status;
}
#endif

#ifdef _BUILD_CLEANUP
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int WaitAndCleanup()
{
	TCHAR   jpepath[4096] = _T("");
	TCHAR   ldrpath[4096] = _T("");

	LPCTSTR cmdLine  =  GetCommandLine();
	LPCTSTR apphand  = _tcsstr(cmdLine, _T("-p")) + 2;
	HANDLE  hProcess =  apphand > (LPCTSTR)2 ? (HANDLE)_tcstoul(apphand, 0, 10) : 0;
	LPCTSTR jpepbeg  = _tcsstr(cmdLine, _T("-j")) + 2;
	LPCTSTR ldrpbeg  = _tcsstr(cmdLine, _T("-l")) + 2;
	LPCTSTR dathand  = _tcsstr(cmdLine, _T("-d")) + 2;
	HANDLE  hDatMap  =  dathand > (LPCTSTR)2 ? (HANDLE)_tcstoul(dathand, 0, 10) : 0;
	LPCTSTR inihand  = _tcsstr(cmdLine, _T("-i")) + 2;
	HANDLE  hIniMap  =  inihand > (LPCTSTR)2 ? (HANDLE)_tcstoul(inihand, 0, 10) : 0;
	LPCTSTR reghand  = _tcsstr(cmdLine, _T("-r")) + 2;
	HANDLE  hRegMap  =  reghand > (LPCTSTR)2 ? (HANDLE)_tcstoul(reghand, 0, 10) : 0;

	if( jpepbeg > (LPCTSTR)2 && ldrpbeg > (LPCTSTR)2 )
		_tcsncpy(jpepath, jpepbeg, ldrpbeg-jpepbeg-3);

	if( ldrpbeg > (LPCTSTR)2 && hRegMap )
		_tcsncpy(ldrpath, ldrpbeg, dathand-ldrpbeg-3);

	return  hProcess && jpepbeg > (LPCTSTR)2  && ldrpbeg > (LPCTSTR)2 && hRegMap && hDatMap && hIniMap ?
			WaitAndCleanup(hProcess, jpepath, ldrpath, hRegMap, hDatMap, hIniMap) : 1;
}
#endif

#ifdef _BUILD_CLEANUP
// --------------------------------------------------------------------
// --------------------------------------------------------------------
int WaitAndCleanup(HANDLE hProcess, LPCTSTR jpepath, LPCTSTR ldrpath, HANDLE hRegMap, HANDLE hDatMap, HANDLE hIniMap)
{
#ifdef _MSGBOXINFO
	{
		TCHAR   nbr[64];
		tstring msg = tstring(_T(" -p'")) + _ultot((ULONG)hProcess, nbr, 10) + _T("'");
		msg        += tstring(_T(" -j'")) +  jpepath                         + _T("'");
		msg        += tstring(_T(" -l'")) +  ldrpath                         + _T("'");
		msg        += tstring(_T(" -d'")) + _ultot((ULONG)hDatMap,  nbr, 10) + _T("'");
		msg        += tstring(_T(" -i'")) + _ultot((ULONG)hIniMap,  nbr, 10) + _T("'");
		msg        += tstring(_T(" -r'")) + _ultot((ULONG)hRegMap,  nbr, 10) + _T("'");
		MessageBox(0, msg.c_str(), _T("JPE Cleanup"),  MB_OK | MB_SETFOREGROUND);
	}
#endif

//	WaitForSingleObject(hProcess, INFINITE);

	WNDCLASSEX       wce = { sizeof(wce), 0, WndProc, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	RegisterClassEx(&wce);

	MSG   msg;
	DWORD object;
	HWND  hWnd = CreateWindowEx(0, wce.lpszClassName, 0, 0, 0, 0, 0, 0, HWND_MESSAGE, 0, 0, 0);

	while( true )
	{
		object = MsgWaitForMultipleObjects(1, &hProcess, FALSE, INFINITE, QS_ALLINPUT);

		if( object == WAIT_FAILED )        break;
		if( object -  WAIT_OBJECT_0 == 0 ) break;

		while( PeekMessage(&msg, 0, 0, 0, PM_REMOVE) )
		{
			if( msg.message == WM_QUIT ) break;
			DispatchMessage(&msg);
		}
	}

	CloseHandle(hProcess);
	DestroyWindow(hWnd);

	TCHAR                    jpedir[4096], dir[4096];
	_tsplitpath    (jpepath, jpedir, dir, 0, 0);
	_tcsncat       (jpedir,     dir, ARRAYOF(jpedir));
	DeleteFile     (jpepath);
	RemoveDirectory(jpedir);

	// NOTE: Need to add jauntePE dll in-memory reg binary write function for in-memory only
	//       regs such as the one used by these apps. Make sure to have it update the UINT
	//       size value at the beginning of the map. Contents should be the same as that
	//       stored to real file. maybe can use the utility::mfile class? Also need to pick
	//       a locking scheme. Spin lock on map content location should do. Might as well
	//       update the map data header as well, to include a size value for the total size
	//       of the map, to make sure it's not overflowed when writing back to it.

	DWORD   size    =  0;
	int     rc      =  0; // default to success
	LPCBYTE pRegMap = (LPCBYTE)MapViewOfFile(hRegMap, FILE_MAP_READ, 0, 0, 0);

	if( pRegMap )
	{
		if( ResSaveBeg(ldrpath) )
		{
			size = *((UINT*)pRegMap);

			if( ResSaveData(pRegMap+sizeof(UINT), size, rtJPEReg) == 0 )
				ResSaveEnd(false);
			else
			{
				ResSaveEnd(true);
				rc = 3;
			}
		}
		else
			rc = 2;

		UnmapViewOfFile(pRegMap);
	}
	else
		rc = 1;

#ifdef _MSGBOXINFO
	if( rc )
	{
		TCHAR     nbr[64];
		tstring   msg  =  rc == 0 ? _T("Successful restorage of portable registry changes.\n") :
									_T("Unsuccessful restorage of portable registry changes\n.");
		if( !rc ) msg += tstring(_itot((int)size, nbr, 10)) + _T(" bytes restored.\n");
		if(  1  ) msg += tstring(_T("ldrpath: '"))          +  ldrpath + _T("'\n");
		if(  rc ) msg += tstring(_T("Return code: "))       + _itot(rc, nbr, 10);

		MessageBox(0, msg.c_str(), _T("JPE Cleanup"), MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
	}
#endif

	CloseHandle(hRegMap);
	CloseHandle(hDatMap);
	CloseHandle(hIniMap);

	return rc;
}
#endif

#ifdef _BUILD_CLEANUP
// --------------------------------------------------------------------
LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( uMsg == WM_DESTROY )
		PostQuitMessage(0);

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}
#endif

// --------------------------------------------------------------------
// --------------------------------------------------------------------
void ToAChar(LPSTR astr, LPCTSTR tstr, int size)
{
#ifdef _UNICODE
	WideCharToMultiByte(CP_ACP, WC_DEFAULTCHAR, tstr, -1, astr, size, 0, 0);
#else
	_tcsncpy(astr, tstr, size);
#endif
}

// --------------------------------------------------------------------
void ToWChar(LPWSTR wstr, LPCTSTR tstr, int size)
{
#ifdef _UNICODE
	_tcsncpy(wstr, tstr, size);
#else
	MultiByteToWideChar(CP_ACP, 0, tstr, -1, wstr, size);
#endif
}

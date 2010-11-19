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
#include "shell.h"
#include <shlobj.h>
#include <stdio.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void shell::AppStartLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName, int userFolder, int commonFolder)
{
	bool  wantLink;
	TCHAR pathExe[MAX_PATH];
	int   folder = userLink ? userFolder : commonFolder;

	HMODULE hOle = LoadLibrary(_T("ole32.dll"));
	if( !hOle ) return;

	typedef HRESULT (WINAPI *COINITIALIZE)  (LPVOID pReserved);
	typedef HRESULT (WINAPI *COUNINITIALIZE)();

	COINITIALIZE   pCoInitialize   = (COINITIALIZE)  GetProcAddress(hOle, "CoInitialize");
	COUNINITIALIZE pCoUninitialize = (COUNINITIALIZE)GetProcAddress(hOle, "CoUninitialize");

	if( pCoInitialize && pCoUninitialize )
	{
		pCoInitialize(NULL);

		GetModuleFileName(NULL, pathExe, SIZEOF(pathExe));

		// handle the user-specific folder link

		wantLink = makeLink && (folder == userFolder);
		FolderLink(wantLink, pathExe, workDir, appName, userFolder);

		// handle the common (all users) folder link

		wantLink = makeLink && (folder == commonFolder);
		FolderLink(wantLink, pathExe, workDir, appName, commonFolder);

		pCoUninitialize();
	}

	FreeLibrary(hOle);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static int CALLBACK BrowseToFolderCB(HWND hWnd, UINT uMsg, LPARAM lParam, LPARAM pData)
{
	switch( uMsg )
	{
	case BFFM_INITIALIZED:
		{
			if( pData )
				SendMessage(hWnd, BFFM_SETSELECTION, TRUE, pData);
		}
		break;
	}

	return 0;
}

// ----------------------------------------------------------------------------
bool shell::BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, LPTSTR folder)
{
	TCHAR      displayName[MAX_PATH];
	BROWSEINFO bi  = { hWnd, NULL, displayName, prompt, BIF_RETURNONLYFSDIRS, BrowseToFolderCB, (LPARAM)start, 0 };
	bool       ret = false;

	LPITEMIDLIST pIDL = SHBrowseForFolder(&bi);

	if( pIDL )
	{
		SHGetPathFromIDList(pIDL, folder);

		IMalloc* pMalloc;
		SHGetMalloc(&pMalloc);
		pMalloc->Free(pIDL);
		pMalloc->Release();

		ret = true;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT shell::CreateLink(LPCTSTR pathExe, LPCTSTR pathWork, LPCTSTR pathLink, LPCTSTR linkDesc)
{
	HRESULT     res = S_FALSE;
	IShellLink* pSL;

	typedef HRESULT (WINAPI *COCREATEINSTANCE)(IN REFCLSID rclsid, IN LPUNKNOWN pUnkOuter, IN DWORD dwClsContext, IN REFIID riid, OUT LPVOID FAR* ppv);
	COCREATEINSTANCE pCoCreateInstance = (COCREATEINSTANCE)GetProcAddress(GetModuleHandle(_T("ole32.dll")), "CoCreateInstance");

	if( pCoCreateInstance )
		res = pCoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
								 IID_IShellLink, (LPVOID*)&pSL);
	if( SUCCEEDED(res) )
	{
		IPersistFile* pPF;

		pSL->SetPath(pathExe);
		pSL->SetWorkingDirectory(pathWork);
		pSL->SetDescription(linkDesc);
		pSL->SetRelativePath(pathLink, 0);

		res = pSL->QueryInterface(IID_IPersistFile, (LPVOID*)&pPF);

		if( SUCCEEDED(res) )
		{
			WCHAR wpathLink[MAX_PATH];

			#ifdef _UNICODE
			lstrcpy(wpathLink, pathLink);
			#else
			MultiByteToWideChar(CP_ACP, 0, pathLink, -1, wpathLink, MAX_PATH);
			#endif

			res = pPF->Save(wpathLink, TRUE);
			pPF->Release();
		}

		pSL->Release();
	}

	return res;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void shell::DesktopLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName)
{
	AppStartLinks(makeLink, userLink, workDir, appName, CSIDL_DESKTOPDIRECTORY, CSIDL_COMMON_DESKTOPDIRECTORY);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void shell::FolderLink(bool makeLink, LPCTSTR pathExe, LPCTSTR pathWork, LPCTSTR appName, int folderType)
{
	TCHAR pathLink[MAX_PATH];

	HMODULE hShell = LoadLibrary(_T("shell32.dll"));

	if( hShell )
	{
		typedef BOOL (WINAPI *SHGETSPECIALFOLDERPATH)(HWND hwnd, LPTSTR pszPath, int csidl, BOOL fCreate);
		SHGETSPECIALFOLDERPATH pSHGetSpecialFolderPath = (SHGETSPECIALFOLDERPATH)GetProcAddress(hShell, "SHGetSpecialFolderPath" GPASUFFIX);

		if( pSHGetSpecialFolderPath )
		{
			pSHGetSpecialFolderPath(NULL, pathLink, folderType, FALSE);

			lstrcat(pathLink, _T("\\"));
			lstrcat(pathLink,  appName);
			lstrcat(pathLink, _T(".lnk"));

			if( makeLink )
			{
				CreateLink(pathExe, pathWork, pathLink, _T(""));
			}
			else
				_tremove(pathLink);
		}

		FreeLibrary(hShell);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool shell::NotifyIcon(DWORD uMsg, NOTIFYICONDATA* nid)
{
	bool ret = false;

	HMODULE hShell = LoadLibrary(_T("shell32.dll"));

	if( hShell )
	{
		typedef BOOL (WINAPI *SHELLNOTIFYICON)(DWORD dwMessage, PNOTIFYICONDATA lpData);
		SHELLNOTIFYICON pShellNotifyIcon = (SHELLNOTIFYICON)GetProcAddress(hShell, "Shell_NotifyIcon" GPASUFFIX);

		if( pShellNotifyIcon )
			ret = pShellNotifyIcon(uMsg, nid) == TRUE;

		FreeLibrary(hShell);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void shell::ProgramLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName)
{
	AppStartLinks(makeLink, userLink, workDir, appName, CSIDL_PROGRAMS, CSIDL_COMMON_PROGRAMS);
}

// ----------------------------------------------------------------------------
void shell::StartMenuLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName)
{
	AppStartLinks(makeLink, userLink, workDir, appName, CSIDL_STARTMENU, CSIDL_COMMON_STARTMENU);
}

// ----------------------------------------------------------------------------
void shell::StartupLinks(bool makeLink, bool userLink, LPCTSTR workDir, LPCTSTR appName)
{
	AppStartLinks(makeLink, userLink, workDir, appName, CSIDL_STARTUP, CSIDL_COMMON_STARTUP);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef HRESULT (WINAPI *COINITIALIZE)  (LPVOID pReserved);
typedef HRESULT (WINAPI *COUNINITIALIZE)();

static bool           started         = false;
static HMODULE        hOle            = NULL;
static COINITIALIZE   pCoInitialize   = NULL;
static COUNINITIALIZE pCoUninitialize = NULL;

// ----------------------------------------------------------------------------
void shell::StartLinks()
{
	if( !started )
	{
		started = true;

		if( hOle = LoadLibrary(_T("ole32.dll")) )
		{
			pCoInitialize   = (COINITIALIZE)  GetProcAddress(hOle, "CoInitialize");
			pCoUninitialize = (COUNINITIALIZE)GetProcAddress(hOle, "CoUninitialize");

			if( pCoInitialize )
				pCoInitialize(NULL);
		}
	}
}

// ----------------------------------------------------------------------------
void shell::StopLinks()
{
	if( started && hOle )
	{
		if( pCoUninitialize )
			pCoUninitialize();

		FreeLibrary(hOle);
	}

	pCoUninitialize = NULL;
	pCoInitialize   = NULL;
	hOle            = NULL;
	started         = false;
}

// ----------------------------------------------------------------------------
void shell::GetLinkInfo(LPCTSTR pathLink, LPTSTR pathExe, LPTSTR pathWork, LPTSTR pathArgs, LPTSTR linkDesc, LPTSTR pathIco, int* icon)
{
	if( !pathLink ) return;

	StartLinks();

	HRESULT       res = S_FALSE;
	IShellLink*   pSL;
	IPersistFile* pPF;

	typedef HRESULT (WINAPI *COCREATEINSTANCE)(IN REFCLSID rclsid, IN LPUNKNOWN pUnkOuter, IN DWORD dwClsContext, IN REFIID riid, OUT LPVOID FAR* ppv);
	COCREATEINSTANCE pCoCreateInstance = (COCREATEINSTANCE)GetProcAddress(GetModuleHandle(_T("ole32.dll")), "CoCreateInstance");

	if( pCoCreateInstance )
		res = pCoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
								 IID_IShellLink, (LPVOID*)&pSL);

	if( SUCCEEDED(res) )
	{
		res = pSL->QueryInterface(IID_IPersistFile, (LPVOID*)&pPF);

		if( SUCCEEDED(res) )
		{
			WCHAR wpathLink[MAX_PATH];

			#ifdef _UNICODE
			lstrcpy(wpathLink, pathLink);
			#else
			MultiByteToWideChar(CP_ACP, 0, pathLink, -1, wpathLink, MAX_PATH);
			#endif

			res = pPF->Load(wpathLink, STGM_READ);

			if( SUCCEEDED(res) )
			{
				pSL->SetRelativePath(pathLink, 0);

				res = pSL->Resolve(NULL, SLR_NOLINKINFO | SLR_NOSEARCH | SLR_NOTRACK | SLR_NO_UI | SLR_NOUPDATE);

				if( SUCCEEDED(res) )
				{
					int             ico;
					WIN32_FIND_DATA wfd;

					if( pathExe )  pSL->GetPath(pathExe,              MAX_PATH, &wfd, 0);
					if( pathWork ) pSL->GetWorkingDirectory(pathWork, MAX_PATH);
					if( pathArgs ) pSL->GetArguments(pathArgs,        MAX_PATH);
					if( linkDesc ) pSL->GetDescription(linkDesc,      MAX_PATH);
					if( pathIco )  pSL->GetIconLocation(pathIco,      MAX_PATH, &ico);
					if( icon )     *icon = ico;

					if( pathIco && !(*pathIco) )
					{
						TCHAR pathFile[MAX_PATH], pathDir [MAX_PATH];
						pSL->GetPath(pathFile,             MAX_PATH, &wfd, 0);
						pSL->GetWorkingDirectory (pathDir, MAX_PATH);
						FindExecutable(pathFile,  pathDir, pathIco);
						if( icon ) *icon = 0;
					}
				}
			}

			pPF->Release();
		}

		pSL->Release();
	}

	StopLinks();
}

// ----------------------------------------------------------------------------
void shell::SetLinkInfo(LPCTSTR pathLink, LPCTSTR pathExe, LPCTSTR pathWork, LPCTSTR pathArgs, LPCTSTR linkDesc, LPCTSTR pathIco, int icon)
{
	if( !pathLink ) return;

	StartLinks();

	HRESULT       res = S_FALSE;
	IShellLink*   pSL;
	IPersistFile* pPF;

	typedef HRESULT (WINAPI *COCREATEINSTANCE)(IN REFCLSID rclsid, IN LPUNKNOWN pUnkOuter, IN DWORD dwClsContext, IN REFIID riid, OUT LPVOID FAR* ppv);
	COCREATEINSTANCE pCoCreateInstance = (COCREATEINSTANCE)GetProcAddress(GetModuleHandle(_T("ole32.dll")), "CoCreateInstance");

	if( pCoCreateInstance )
		res = pCoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
								 IID_IShellLink, (LPVOID*)&pSL);
	if( SUCCEEDED(res) )
	{
		res = pSL->QueryInterface(IID_IPersistFile, (LPVOID*)&pPF);

		if( SUCCEEDED(res) )
		{
			if( pathExe  )             pSL->SetPath(pathExe);
			if( pathWork )             pSL->SetWorkingDirectory(pathWork);
			if( pathArgs )             pSL->SetArguments(pathArgs);
			if( linkDesc )             pSL->SetDescription(linkDesc);
			if( pathIco && icon >= 0 ) pSL->SetIconLocation(pathIco, icon);

			WCHAR wpathLink[MAX_PATH];

			#ifdef _UNICODE
			lstrcpy(wpathLink, pathLink);
			#else
			MultiByteToWideChar(CP_ACP, 0, pathLink, -1, wpathLink, MAX_PATH);
			#endif

			pSL->SetRelativePath(pathLink, 0);
			pPF->Save(wpathLink, TRUE);
			pPF->Release();
		}

		pSL->Release();
	}

	StopLinks();
}

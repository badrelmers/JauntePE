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
#include <shlwapi.h>
#include <shlobj.h>

#ifndef CSIDL_PROFILES
#define CSIDL_PROFILES 62
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool shell::FileOps(SHFILEOPSTRUCT& fo, bool showWait, bool showUI)
{
	tchar curdir[MAX_PATH];

	GetCurrentDirectory(SIZEOF(curdir), curdir);

	fo.fFlags                = FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR;
//	fo.fFlags               |= showUI ? 0 : FOF_NOERRORUI | FOF_SILENT;
	fo.fFlags               |= showUI ? FOF_SIMPLEPROGRESS : FOF_NOERRORUI | FOF_SILENT;
	fo.fAnyOperationsAborted = FALSE;
	fo.hNameMappings         = NULL;
	fo.lpszProgressTitle     = NULL;

	if( showUI )
		fo.hwnd = 0; // vista shell keeps changing focus otherwise

	HCURSOR cur = showWait ? SetCursor(LoadCursor(NULL, IDC_WAIT)) : 0;
	int     ret = SHFileOperation(&fo);
	DWORD   err = GetLastError();

	if( showWait )
		SetCursor(cur);

	SetCurrentDirectory(curdir);
	SetLastError(err);

	return ret == 0 && !fo.fAnyOperationsAborted;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring shell::GetSpecialFolder(int s, bool abbrev)
{
//	tstring ret = _T("<unknown>");
	tstring ret = _T("");
	LPCTSTR typ =  NULL;

	switch( s )
	{
//	case CSIDL_DESKTOP:                 typ = abbrev ? _T("Desktop")        : _T("User Desktop (virtual)");      break;
	case CSIDL_DESKTOP:                 typ = abbrev ? _T("User Desktop")   : _T("User Desktop");                break;
	case CSIDL_INTERNET:                typ = abbrev ? _T("IE Icon")        : _T("Internet Explorer (icon)");    break;
	case CSIDL_PROGRAMS:                typ = abbrev ? _T("Programs")       : _T("Start Menu Programs");         break;
	case CSIDL_CONTROLS:                typ = abbrev ? _T("Control Panel")  : _T("Control Panel");               break;
	case CSIDL_PRINTERS:                typ = abbrev ? _T("Printers")       : _T("Printers");                    break;
	case CSIDL_PERSONAL:                typ = abbrev ? _T("Documents")      : _T("User Documents");              break;
	case CSIDL_FAVORITES:               typ = abbrev ? _T("Favorites")      : _T("User Favorites");              break;
	case CSIDL_STARTUP:                 typ = abbrev ? _T("Startup")        : _T("Start Menu Startup");          break;
	case CSIDL_RECENT:                  typ = abbrev ? _T("Recent")         : _T("User Recent");                 break;
	case CSIDL_SENDTO:                  typ = abbrev ? _T("SendTo")         : _T("User SendTo");                 break;
	case CSIDL_BITBUCKET:               typ = abbrev ? _T("Trash")          : _T("Recycle Bin");                 break;
	case CSIDL_STARTMENU:               typ = abbrev ? _T("Start Menu")     : _T("Start Menu");                  break;
#if _MSC_VER == 1200
	case CSIDL_MYDOCUMENTS:             typ = abbrev ? _T("Documents")      : _T("User Documents (icon)");       break;
#endif
	case CSIDL_MYMUSIC:                 typ = abbrev ? _T("Music")          : _T("User Music");                  break;
	case CSIDL_MYVIDEO:                 typ = abbrev ? _T("Videos")         : _T("User Videos");                 break;
//	case CSIDL_DESKTOPDIRECTORY:        typ = abbrev ? _T("Desktop")        : _T("User Desktop");                break;
	case CSIDL_DESKTOPDIRECTORY:        typ = abbrev ? _T("User Desktop")   : _T("User Desktop");                break;
	case CSIDL_DRIVES:                  typ = abbrev ? _T("Drives")         : _T("Drives");                      break;
	case CSIDL_NETWORK:                 typ = abbrev ? _T("Network")        : _T("Network");                     break;
	case CSIDL_NETHOOD:                 typ = abbrev ? _T("Hood")           : _T("Network Neighborhood");        break;
	case CSIDL_FONTS:                   typ = abbrev ? _T("Fonts")          : _T("Fonts");                       break;
	case CSIDL_TEMPLATES:               typ = abbrev ? _T("Templates")      : _T("Templates");                   break;
	case CSIDL_COMMON_STARTMENU:        typ = abbrev ? _T("Start Menu")     : _T("Common Start Menu");           break;
	case CSIDL_COMMON_PROGRAMS:         typ = abbrev ? _T("Programs")       : _T("Common Start Menu Programs");  break;
	case CSIDL_COMMON_STARTUP:          typ = abbrev ? _T("Startup")        : _T("Common Start Menu Startup");   break;
	case CSIDL_COMMON_DESKTOPDIRECTORY: typ = abbrev ? _T("Desktop")        : _T("Common Desktop");              break;
	case CSIDL_APPDATA:                 typ = abbrev ? _T("App Data")       : _T("User App Data");               break;
	case CSIDL_PRINTHOOD:               typ = abbrev ? _T("Hood")           : _T("Print Neighborhood");          break;
	case CSIDL_LOCAL_APPDATA:           typ = abbrev ? _T("App Data")       : _T("User Local App Data");         break;
	case CSIDL_ALTSTARTUP:              typ = abbrev ? _T("Startup")        : _T("User Alt Startup");            break;
	case CSIDL_COMMON_ALTSTARTUP:       typ = abbrev ? _T("Startup")        : _T("Common Alt Startup");          break;
	case CSIDL_COMMON_FAVORITES:        typ = abbrev ? _T("Favorites")      : _T("Common Favorites");            break;
	case CSIDL_INTERNET_CACHE:          typ = abbrev ? _T("Cache")          : _T("Internet Cache");              break;
	case CSIDL_COOKIES:                 typ = abbrev ? _T("Cookies")        : _T("Internet Cookies");            break;
	case CSIDL_HISTORY:                 typ = abbrev ? _T("History")        : _T("Internet History");            break;
	case CSIDL_COMMON_APPDATA:          typ = abbrev ? _T("App Data")       : _T("Common App Data");             break;
	case CSIDL_WINDOWS:                 typ = abbrev ? _T("Windows")        : _T("Windows");                     break;
	case CSIDL_SYSTEM:                  typ = abbrev ? _T("System")         : _T("Windows System");              break;
	case CSIDL_PROGRAM_FILES:           typ = abbrev ? _T("Program Files")  : _T("Program Files");               break;
	case CSIDL_MYPICTURES:              typ = abbrev ? _T("Pictures")       : _T("User Pictures");               break;
	case CSIDL_PROFILE:                 typ = abbrev ? _T("User Profile")   : _T("User Profile");                break;
//	case CSIDL_SYSTEMX86:               typ = abbrev ? _T("System")         : _T("Windows System (RISC)");       break;
	case CSIDL_SYSTEMX86:               typ = abbrev ? _T("System")         : _T("Windows System");              break;
//	case CSIDL_PROGRAM_FILESX86:        typ = abbrev ? _T("Program Files")  : _T("Program Files (RISC)");        break;
	case CSIDL_PROGRAM_FILESX86:        typ = abbrev ? _T("Program Files")  : _T("Program Files");               break;
	case CSIDL_PROGRAM_FILES_COMMON:    typ = abbrev ? _T("Common")         : _T("Program Files Common");        break;
//	case CSIDL_PROGRAM_FILES_COMMONX86: typ = abbrev ? _T("Common")         : _T("Program Files Common (RISC)"); break;
	case CSIDL_PROGRAM_FILES_COMMONX86: typ = abbrev ? _T("Common")         : _T("Program Files Common");        break;
	case CSIDL_COMMON_TEMPLATES:        typ = abbrev ? _T("Templates")      : _T("Common Templates");            break;
	case CSIDL_COMMON_DOCUMENTS:        typ = abbrev ? _T("Documents")      : _T("Common Documents");            break;
	case CSIDL_COMMON_ADMINTOOLS:       typ = abbrev ? _T("Admin Tools")    : _T("Common Admin Tools");          break;
	case CSIDL_ADMINTOOLS:              typ = abbrev ? _T("Admin Tools")    : _T("User Admin Tools");            break;
	case CSIDL_CONNECTIONS:             typ = abbrev ? _T("Connections")    : _T("Connections");                 break;
	case CSIDL_COMMON_MUSIC:            typ = abbrev ? _T("Music")          : _T("Common Music");                break;
	case CSIDL_COMMON_PICTURES:         typ = abbrev ? _T("Pictures")       : _T("Common Pictures");             break;
	case CSIDL_COMMON_VIDEO:            typ = abbrev ? _T("Videos")         : _T("Common Videos");               break;
	case CSIDL_RESOURCES:               typ = abbrev ? _T("Resource")       : _T("Resources");                   break;
	case CSIDL_RESOURCES_LOCALIZED:     typ = abbrev ? _T("Resources")      : _T("Local Resources");             break;
	case CSIDL_COMMON_OEM_LINKS:        typ = abbrev ? _T("OEM Links")      : _T("OEM Links");                   break;
	case CSIDL_CDBURN_AREA:             typ = abbrev ? _T("CD Burn Area")   : _T("CD Burn Area");                break;
	case CSIDL_COMPUTERSNEARME:         typ = abbrev ? _T("Computers")      : _T("Computers Near Me");           break;
	case CSIDL_PROFILES:                typ = abbrev ? _T("Users Profiles") : _T("Users Profiles");              break;
	}

	if( typ ) ret = typ;

	return  ret;
}

// ----------------------------------------------------------------------------
int shell::GetSpecialFolder(ctstring& path)
{
	tstring fold;
	size_t  size,  len = 0;
	int     ret = -1;

	for( int f = 0; f < 256; f++ )
	{
		fold = GetSpecialFolderPath(f);
		size = fold.size();

		if( size && _tcsnicmp(path.c_str(), fold.c_str(), size) == 0 )
		{
			if( size > len )
			{
				len  = size;
				ret  = f;
			}
		}
	}

	ret = GetSpecialFolderGood(ret);

	return ret;
}

// ----------------------------------------------------------------------------
int shell::GetSpecialFolder(ctstring& path, tstring& subfold)
{
	int fold  =  GetSpecialFolder(path);
	if( fold != -1 )
	{
		tstring  spcl = GetSpecialFolderPath(fold);
		subfold       = path.substr(spcl.size());
	}

	return fold;
}

// ----------------------------------------------------------------------------
int shell::GetSpecialFolderGood(int ret)
{
	static int foldbads[] = {  0, 41, 42, 44 };
	static int foldokas[] = { 16, 37, 38, 43 };

	for( size_t o = 0; o < SIZEOF(foldokas); o++ )
	{
		if( ret == foldbads[o] )
		{
			ret =  foldokas[o];
			break;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
int shell::GetSpecialFolderName(ctstring& name)
{
	int ret = -1;

	for( int f = 0; f < 256; f++ )
	{
		if( GetSpecialFolder(f, false) == name )
		{
			ret = f;
			break;
		}
	}

	ret = GetSpecialFolderGood(ret);

	return ret;
}

// ----------------------------------------------------------------------------
tstring shell::GetSpecialFolderPath(int s)
{
	tchar                        folder[MAX_PATH] = _T("");
	SHGetSpecialFolderPath(NULL, folder, s, FALSE);
	return                       folder;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef HRESULT (WINAPI *COINITIALIZE)  (LPVOID pReserved);
typedef HRESULT (WINAPI *COUNINITIALIZE)();

static bool           started         = false;
static bool           byme            = false;
static HMODULE        hOle            = NULL;
static COINITIALIZE   pCoInitialize   = NULL;
static COUNINITIALIZE pCoUninitialize = NULL;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void shell::StartLinks(bool internal)
{
	if( !started )
	{
		started = true;
		byme    = internal;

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
// ----------------------------------------------------------------------------
void shell::StopLinks(bool internal)
{
	if( started && hOle && byme == internal )
	{
		if( pCoUninitialize )
			pCoUninitialize();

		FreeLibrary(hOle);

		pCoUninitialize = NULL;
		pCoInitialize   = NULL;
		hOle            = NULL;
		started         = false;
		byme            = false;
	}
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void shell::GetLinkInfo(ctstring& pathLink, tstring* pathExe, tstring* pathWork, tstring* pathArgs, tstring* linkDesc, tstring* pathIco, int* icon)
{
	if( pathLink.empty() ) return;

//	StartLinks(true);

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
			_tcscpy(wpathLink, pathLink.c_str());
			#else
			MultiByteToWideChar(CP_ACP, 0, pathLink.c_str(), -1, wpathLink, MAX_PATH);
			#endif

			res = pPF->Load(wpathLink, STGM_READ);

			if( SUCCEEDED(res) )
			{
//				pSL->SetRelativePath(pathLink, 0);

//				res = pSL->Resolve(NULL, SLR_NOLINKINFO | SLR_NOSEARCH | SLR_NOTRACK | SLR_NO_UI | SLR_NOUPDATE);

//				if( SUCCEEDED(res) )
				{
					int             ico;
					WIN32_FIND_DATA wfd;
					tchar           dat[4096];

					if( pathExe )  { pSL->GetPath            (dat, SIZEOF(dat), &wfd, 0); *pathExe  = dat; };
					if( pathWork ) { pSL->GetWorkingDirectory(dat, SIZEOF(dat));          *pathWork = dat; };
					if( pathArgs ) { pSL->GetArguments       (dat, SIZEOF(dat));          *pathArgs = dat; };
					if( linkDesc ) { pSL->GetDescription     (dat, SIZEOF(dat));          *linkDesc = dat; };
					if( pathIco )  { pSL->GetIconLocation    (dat, SIZEOF(dat), &ico);    *pathIco  = dat; };
					if( icon )     *icon = ico;

					if( pathIco && !pathIco->size() )
					{
						tchar pathFile[MAX_PATH], pathDir [MAX_PATH];
						pSL->GetPath(pathFile,             MAX_PATH, &wfd, 0);
						pSL->GetWorkingDirectory (pathDir, MAX_PATH);
						FindExecutable(pathFile,  pathDir, dat);
						*pathIco         = dat;
						if( icon ) *icon = 0;
					}
				}
			}

			pPF->Release();
		}

		pSL->Release();
	}

//	StopLinks();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void shell::SetLinkInfo(ctstring& pathLink, tstring* pathExe, tstring* pathWork, tstring* pathArgs, tstring* linkDesc, tstring* pathIco, int* icon)
{
	if( pathLink.empty() ) return;

//	StartLinks(true);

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
			_tcscpy(wpathLink, pathLink.c_str());
			#else
			MultiByteToWideChar(CP_ACP, 0, pathLink.c_str(), -1, wpathLink, MAX_PATH);
			#endif

			if( pathExe )          pSL->SetPath(pathExe->c_str());
			if( pathWork )         pSL->SetWorkingDirectory(pathWork->c_str());
			if( pathArgs )         pSL->SetArguments(pathArgs->c_str());
			if( linkDesc )         pSL->SetDescription(linkDesc->c_str());
			if( pathIco && icon )  pSL->SetIconLocation(pathIco->c_str(), *icon);

			res = pPF->Save(wpathLink, TRUE);

			pPF->Release();
		}

		pSL->Release();
	}

//	StopLinks();
}

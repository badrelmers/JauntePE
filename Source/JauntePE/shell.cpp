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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace shell
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool FileOps(SHFILEOPSTRUCT& fo)
{
	tchar curdir[MAX_PATH];

	GetCurrentDirectory(SIZEOF(curdir), curdir);

	fo.fFlags                = FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT;
	fo.fAnyOperationsAborted = FALSE;
	fo.hNameMappings         = NULL;
	fo.lpszProgressTitle     = NULL;

	HCURSOR cur = SetCursor(LoadCursor(NULL, IDC_WAIT));
	int     ret = SHFileOperation(&fo);
	DWORD   err = GetLastError();

	SetCursor(cur);
	SetCurrentDirectory(curdir);
	SetLastError(err);

	return ret == 0 && !fo.fAnyOperationsAborted;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring GetSpecialFolder(int s)
{
//	tstring ret = _T("<unknown>");
	tstring ret = _T("");
	LPCTSTR typ =  NULL;

	switch( s )
	{
	case CSIDL_DESKTOP:                 typ = _T("User Desktop (virtual)"); break;
	case CSIDL_INTERNET:                typ = _T("Internet Explorer (icon)"); break;
	case CSIDL_PROGRAMS:                typ = _T("Start Menu Programs"); break;
	case CSIDL_CONTROLS:                typ = _T("Control Panel"); break;
	case CSIDL_PRINTERS:                typ = _T("Printers"); break;
	case CSIDL_PERSONAL:                typ = _T("User Documents"); break;
	case CSIDL_FAVORITES:               typ = _T("User Favorites"); break;
	case CSIDL_STARTUP:                 typ = _T("Start Menu Startup"); break;
	case CSIDL_RECENT:                  typ = _T("User Recent"); break;
	case CSIDL_SENDTO:                  typ = _T("User SendTo"); break;
	case CSIDL_BITBUCKET:               typ = _T("Recycle Bin"); break;
	case CSIDL_STARTMENU:               typ = _T("Start Menu"); break;
	case CSIDL_MYDOCUMENTS:             typ = _T("User Documents (icon)"); break;
	case CSIDL_MYMUSIC:                 typ = _T("User Music"); break;
	case CSIDL_MYVIDEO:                 typ = _T("User Videos"); break;
	case CSIDL_DESKTOPDIRECTORY:        typ = _T("User Desktop"); break;
	case CSIDL_DRIVES:                  typ = _T("Drives"); break;
	case CSIDL_NETWORK:                 typ = _T("Network"); break;
	case CSIDL_NETHOOD:                 typ = _T("Network Neighborhood"); break;
	case CSIDL_FONTS:                   typ = _T("Fonts"); break;
	case CSIDL_TEMPLATES:               typ = _T("Templates"); break;
	case CSIDL_COMMON_STARTMENU:        typ = _T("Common Start Menu"); break;
	case CSIDL_COMMON_PROGRAMS:         typ = _T("Common Start Menu Programs"); break;
	case CSIDL_COMMON_STARTUP:          typ = _T("Common Start Menu Startup"); break;
	case CSIDL_COMMON_DESKTOPDIRECTORY: typ = _T("Common Desktop"); break;
	case CSIDL_APPDATA:                 typ = _T("User App Data"); break;
	case CSIDL_PRINTHOOD:               typ = _T("Print Neighborhood"); break;
	case CSIDL_LOCAL_APPDATA:           typ = _T("User Local App Data"); break;
	case CSIDL_ALTSTARTUP:              typ = _T("User Alt Startup"); break;
	case CSIDL_COMMON_ALTSTARTUP:       typ = _T("Common Alt Startup"); break;
	case CSIDL_COMMON_FAVORITES:        typ = _T("Common Favorites"); break;
	case CSIDL_INTERNET_CACHE:          typ = _T("Internet Cache"); break;
	case CSIDL_COOKIES:                 typ = _T("Internet Cookies"); break;
	case CSIDL_HISTORY:                 typ = _T("Internet History"); break;
	case CSIDL_COMMON_APPDATA:          typ = _T("Common App Data"); break;
	case CSIDL_WINDOWS:                 typ = _T("Windows"); break;
	case CSIDL_SYSTEM:                  typ = _T("Windows System"); break;
	case CSIDL_PROGRAM_FILES:           typ = _T("Program Files"); break;
	case CSIDL_MYPICTURES:              typ = _T("User Pictures"); break;
	case CSIDL_PROFILE:                 typ = _T("User Profile"); break;
	case CSIDL_SYSTEMX86:               typ = _T("Windows System (RISC)"); break;
	case CSIDL_PROGRAM_FILESX86:        typ = _T("Program Files (RISC)"); break;
	case CSIDL_PROGRAM_FILES_COMMON:    typ = _T("Program Files Common"); break;
	case CSIDL_PROGRAM_FILES_COMMONX86: typ = _T("Program Files Common (RISC)"); break;
	case CSIDL_COMMON_TEMPLATES:        typ = _T("Common Templates"); break;
	case CSIDL_COMMON_DOCUMENTS:        typ = _T("Common Documents"); break;
	case CSIDL_COMMON_ADMINTOOLS:       typ = _T("Common Admin Tools"); break;
	case CSIDL_ADMINTOOLS:              typ = _T("User Admin Tools"); break;
	case CSIDL_CONNECTIONS:             typ = _T("Connections"); break;
	case CSIDL_COMMON_MUSIC:            typ = _T("Common Music"); break;
	case CSIDL_COMMON_PICTURES:         typ = _T("Common Pictures"); break;
	case CSIDL_COMMON_VIDEO:            typ = _T("Common Videos"); break;
	case CSIDL_RESOURCES:               typ = _T("Resources"); break;
	case CSIDL_RESOURCES_LOCALIZED:     typ = _T("Local Resources"); break;
	case CSIDL_COMMON_OEM_LINKS:        typ = _T("OEM Links"); break;
	case CSIDL_CDBURN_AREA:             typ = _T("CD Burn Area"); break;
	case CSIDL_COMPUTERSNEARME:         typ = _T("Computers Near Me"); break;
	}

	if( typ ) ret = typ;

	return  ret;
}

// ----------------------------------------------------------------------------
int GetSpecialFolder(ctstring& path)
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

	return ret;
}

// ----------------------------------------------------------------------------
int GetSpecialFolder(ctstring& path, tstring& subfold)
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
int GetSpecialFolderName(ctstring& name)
{
	int ret = -1;

	for( int f = 0; f < 256; f++ )
	{
		if( GetSpecialFolder(f) == name )
		{
			ret = f;
			break;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring GetSpecialFolderPath(int s)
{
	tchar                        folder[MAX_PATH] = _T("");
	SHGetSpecialFolderPath(NULL, folder, s, FALSE);
	return                       folder;
}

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
void StartLinks(bool internal)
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
void StopLinks(bool internal)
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
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GetLinkInfo(ctstring& pathLink, tstring* pathExe, tstring* pathWork, tstring* pathArgs, tstring* linkDesc, tstring* pathIco, int* icon)
{
	if( !pathLink.size() ) return;

	StartLinks(true);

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

	StopLinks();
}

}; // shell namespace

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
#include "frameWork.h"
#include "eresource.h"
#include "version.h"
#include "string.h"
#include "path.h"

#pragma   comment(lib, "shlwapi")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void  ChgLauncher(ctstring& jplfrpath, ctstring& jpltopath, ctstring& appexpath, ctstring& name, bool install, bool nooverride);
BYTE* ReadFile(ctstring& path, DWORD& size);

// ----------------------------------------------------------------------------
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#elif _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPTSTR cmdLine, int cmdShow)
#endif
{
	int ret = 0;

#ifdef _DEBUG
#if _MSC_VER == 1200
//	cmdLine = "C:\\myDownloads\\7z920.exe";
//	cmdLine = "C:\\myDownloads\\GPU-Z.0.5.1.exe";
//	cmdLine = "C:\\Users\\me\\Desktop\\GPU-Z.0.5.1.exe";
	cmdLine = "\"C:\\Users\\me\\Desktop\\GPU-Z.0.5.1.exe\"";
#else
//	cmdLine = _T("C:\\myDownloads\\7z920.exe");
//	cmdLine = _T("C:\\myDownloads\\GPU-Z.0.5.1.exe");
//	cmdLine = _T("C:\\Users\\me\\Desktop\\GPU-Z.0.5.1.exe");
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
	cmdLine = "\"C:\\Users\\me\\Desktop\\GPU-Z.0.5.1.exe\"";
#else
	cmdLine = _T("\"C:\\Users\\me\\Desktop\\GPU-Z.0.5.1.exe\"");
#endif
#endif
#else
	tchar                   modexpath[1024];
	GetModuleFileName(NULL, modexpath, SIZEOF(modexpath));
	tstring modexcdir = string::split(modexpath, true, true, false, false);
	SetCurrentDirectory(modexcdir.c_str());
#endif

	tchar                                  jpdfrpath[1024];
	GetCurrentDirectory(SIZEOF(jpdfrpath), jpdfrpath);
	SetCurrentDirectory(_T("..\\"));
	tchar                                  jpdtopath[1024];
	GetCurrentDirectory(SIZEOF(jpdtopath), jpdtopath);
	SetCurrentDirectory(jpdfrpath);

	tstring cmdline = GetCommandLine();

#ifdef _DEBUG
#ifdef _UNICODE
#if    _MSC_VER == 1200
	cmdline += _T(" ") + string::CharToWChar(cmdLine);
#else
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
	cmdline += _T(" ") + string::CharToWChar(cmdLine);
#else
	cmdline += _T(" ") + tstring(cmdLine);
#endif
#endif
#else
	cmdline += _T(" ") + tstring(cmdLine);
#endif
#endif

	if( cmdline.size() )
	{
		// take care of this app's path

		if( cmdline[0] == _T('\"') )
		{
			size_t end = cmdline.find(_T('\"'), 1);

			if( end   != tstring::npos )
				cmdline.replace(0, end+1, _T(""));
		}
		else
		{
			size_t end = cmdline.find(_T(' '));

			if( end   != tstring::npos )
				cmdline.replace(0, end+0, _T(""));
		}
		{
			size_t beg = cmdline.find_first_not_of(_T(' '));

			if( beg   != tstring::npos && beg > 0 )
				cmdline.replace(0, beg, _T(""));
		}
		{
			size_t  chr = tstring::npos;
			while( (chr = cmdline.find(_T('\"'))) != tstring::npos )
				cmdline.replace(chr, 1, _T(""));
		}
#ifdef _DEBUG
//		MessageBox(NULL, cmdline.c_str(), _T("JPEALMaker"), MB_OK);
//		return 1;
#endif
	}

	if( cmdline.size() && path::Exists(cmdline) )
	{
		tstring appexpath = cmdline;
		tstring appexname = string::split(appexpath, false, false, true, false);
		tstring appexfile = string::split(appexpath, false, false, true, true);

		tstring jplfrpath = tstring(jpdfrpath) + _T("\\JPEPortable.exe");
		tstring jpltopath = tstring(jpdtopath) + _T("\\") + appexfile;

		tstring cfgfrpath = tstring (jpdfrpath) + _T("\\") + appexname + _T("_jauntePE.ini");
		tstring cfgtopath = tstring (jpdtopath) + _T("\\") + appexname + _T("_jauntePE.ini");

#ifdef _DEBUG
		tstring msg = _T("jplfrpath=") + jplfrpath + _T("\n");
		msg        += _T("jpltopath=") + jpltopath + _T("\n");
		msg        += _T("cfgfrpath=") + cfgfrpath + _T("\n");
		msg        += _T("cfgtopath=") + cfgtopath + _T("\n");
		msg        += _T("appexpath=") + appexpath + _T("\n");
		msg        += _T("appexname=") + appexname + _T("\n");
		MessageBox(NULL, msg.c_str(), _T("JPEALMaker"), MB_OK);
//		return 1;
#endif

		CopyFile(jplfrpath.c_str(), jpltopath.c_str(), FALSE);
		CopyFile(cfgfrpath.c_str(), cfgtopath.c_str(), FALSE);

		ChgLauncher(jplfrpath, jpltopath, appexpath, appexname, false, false);

		{
			eresource newres;
			DWORD     sIni    = 0;
			bool      discard = false;
			BYTE*     pIni    = ReadFile(cfgtopath.c_str(), sIni);
			bool      began   = pIni  ?  newres.Begin(jpltopath, false) : false;
			discard           = began ? !newres.PackData(2, RT_RCDATA, pIni, sIni) : true;
			newres.End(discard);
			if( pIni ) delete [] pIni;
			DeleteFile(cfgtopath.c_str());
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ChgLauncher(ctstring& jplfrpath, ctstring& jpltopath, ctstring& appexpath, ctstring& name, bool install, bool nooverride)
{
	HMODULE hModJPL = LoadLibraryEx(jplfrpath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
	HMODULE hModApp = LoadLibraryEx(appexpath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);

	if( hModJPL && hModApp )
	{
		for( int loop = 0; loop < 2; loop++ )
		{
			eresource jplres;
			wstring   pnn, pdn;
			bool      discard = false;
			bool      began   = jplres.Begin(jpltopath, false);
			if(      !began )   break;

			if( nooverride && name.size() )
				pnn = TCHARTOWCHAR(name);
			else
			{
				version appver(appexpath);
				wstring wnm = TCHARTOWCHAR(name);
				wstring apn = appver.GetProductName();
				apn         = string::wstrip(apn);
				wstring dsc = appver.GetFileDescription();         // added since MS apps have app name in FD
				dsc         = string::wstrip(dsc);
				wstring nnm = apn.size() < dsc.size() ? apn : dsc; // and a PN of "MS Windows OS" rather than
				wstring pnm = nnm.size() ? nnm : wnm;              // than of app name
				pnn         = pnm + L" Portable";
				pnn        += install ? L" Install" : L"";
				pdn         = pnn;
			}

			wstring pno = jplres.GetProductName();
			wstring pdo = jplres.GetDescription();

			if( pnn.size() > pno.size() ) pnn.resize(pno.size());
			if( pdn.size() > pdo.size() ) pdn.resize(pdo.size());

			if( !discard && (pnn != pno || pdn != pdo) )
			{
				bool okay = jplres.ChgBeg();
				if(  okay )
				{
					bool updOk1 = jplres.ChgProductName(pnn);
					bool updOk2 = jplres.ChgDescription(pdn); // added since XP Explorer displays this
					discard     = !updOk1 || !updOk2;
					jplres.ChgEnd();
				}
			}

			if( !discard && loop == 0 )
			{
				bool updOk1 = jplres.DelIcons(hModJPL);
				bool updOk2 = jplres.ChgIcon (hModApp, 113);
				discard     = !updOk1 || !updOk2;
			}

			jplres.End(discard);

			if( !discard )
				break;
		}
	}

	if( hModJPL )
		FreeLibrary(hModJPL);
	if( hModApp )
		FreeLibrary(hModApp);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BYTE* ReadFile(ctstring& path, DWORD& size)
{
	size = 0;
	if( !path::Exists(path) ) return NULL;

	HANDLE hFile = NULL;
	int    tryit = 4;

	while( --tryit )
	{
		hFile = CreateFile(path.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
		if( hFile != INVALID_HANDLE_VALUE ) break;
	}

	if( hFile  == INVALID_HANDLE_VALUE ) return NULL;

	DWORD fSize = GetFileSize(hFile, NULL);
	if(  !fSize ) return NULL;

	DWORD nRead = 0;
	BYTE* pBuff = new BYTE[fSize];
	bool  rOkay = ::ReadFile(hFile, pBuff, fSize, &nRead, NULL) == TRUE;

	CloseHandle(hFile);

	if( !rOkay || !nRead || (nRead != fSize) )
	{
		delete [] pBuff;
		return NULL;
	}

	size = fSize;
	return pBuff;
}

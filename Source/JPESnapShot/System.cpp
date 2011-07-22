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
#include "frameWork.h"
#include "System.h"

#include <commdlg.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring CharToWChar(LPCSTR cstr)
{
	int    len  = strlen(cstr);
	WCHAR* wstr = new WCHAR[len+1];

	for( int c = 0; c < len; c++ )
		wstr[c] = (WCHAR)cstr[c];

	wstr[len] = L'\0';

	wstring ret = wstr;
	delete [] wstr;
	return ret;
}

// ----------------------------------------------------------------------------
astring WCharToChar(LPCWSTR wstr)
{
	int   len  = wcslen(wstr);
	CHAR* astr = new CHAR[len+1];

	for( int c = 0; c < len; c++ )
		astr[c] = (CHAR)wstr[c];

	astr[len] = '\0';

	astring ret = astr;
	delete [] astr;
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring IntToStr(int num, int width)
{
	wchar_t nbr[16];
	if( !width ) _itow(num, nbr, 10);
	else         _snwprintf(nbr, SIZEOF(nbr), L"%*d", width, num);
	return  nbr;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring GetOpenFile(HWND hWnd, LPCTSTR* extID, LPCTSTR* ext, int numExt, LPCTSTR titleID, bool multiple, tstring& initialDir, tstring& fileNameStr, bool* readOnly)
{
	OPENFILENAME ofn;
	#define      FSIZE          MAX_PATH*16
	TCHAR*       file         = new TCHAR[FSIZE];
	TCHAR*       fileName     = new TCHAR[FSIZE];
	LPCTSTR      filterToken  = _T("@");
	TCHAR        filter[1024] = _T("");
	tstring      path         = _T("");

	*file       = _T('\0');
	*fileName   = _T('\0');
	fileNameStr = _T("");

	for( int e = 0; e < numExt; e++ )
	{
		_sntprintf(filter+_tcslen(filter), SIZEOF(filter)-_tcslen(filter), _T("%s (*.%s)%s*.%s%s%s"),
				   extID[e], ext[e], filterToken, ext[e], filterToken,
				   e == numExt-1 ? filterToken : _T(""));
	}

	LPTSTR  f  =  filter;

	while( *f )
	{
		if( *f == filterToken[0] )
			*f = _T('\0');
		f++;
	}

#ifdef _WIN2K
	int ofnsz = OSVersion() >= osWin2K ? sizeof(ofn) : OPENFILENAME_SIZE_VERSION_400;
#else
	int ofnsz = sizeof(ofn);
#endif
	ZeroMemory(&ofn, ofnsz);

	ofn.lStructSize     = ofnsz;
	ofn.hwndOwner       = hWnd;
	ofn.lpstrFilter     = filter;
	ofn.nFilterIndex    = 1;
	ofn.lpstrFile       = file;
	ofn.nMaxFile        = FSIZE;
	ofn.lpstrFileTitle  = fileName;
	ofn.nMaxFileTitle   = FSIZE;
	ofn.lpstrInitialDir = initialDir.size()   ? initialDir.c_str()   : NULL;
	ofn.lpstrTitle      = titleID;
	ofn.Flags           = OFN_DONTADDTORECENT | OFN_ENABLEHOOK       | OFN_ENABLESIZING | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_NODEREFERENCELINKS | OFN_PATHMUSTEXIST;
	ofn.Flags          |= multiple            ? OFN_ALLOWMULTISELECT : 0;
	ofn.lpfnHook        = NULL;

	if( !readOnly ) ofn.Flags |= OFN_HIDEREADONLY;

	if( GetOpenFileName(&ofn) )
	{
		TCHAR curDir[MAX_PATH];
		GetCurrentDirectory(SIZEOF(curDir), curDir);

		if( multiple )
		{
			path     = _T("");
			TCHAR* p =  file + _tcslen(file) + 1;

			if( !(*p) )
			{
				path =  file;
			}
			else
			{
				while( *p )
				{
					if( path.size() ) path += _T(" ");

					path +=  tstring(_T("\"")) + file + _T("\\") + p + _T("\"");
					p    += _tcslen(p) + 1;
				}
			}
		}
		else
			path = file;

		initialDir  = curDir;
		fileNameStr = fileName;
	}

	delete [] file;
	delete [] fileName;

	return tstring(path);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static tOSVersion version = osNotInitd;

static bool OSVersion(OSVERSIONINFOEX& osvi, bool& extended);

// ----------------------------------------------------------------------------
tOSVersion OSVersion()
{
	if( version != osNotInitd ) return version;

	bool            extd;
	OSVERSIONINFOEX osvi;

	if( !OSVersion(osvi, extd) ) return version = osUnknown;

	switch( osvi.dwPlatformId )
	{
	case VER_PLATFORM_WIN32_NT:

		if( osvi.dwMajorVersion <= 4 )                              return version = osWinNT;
		if( osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 0  ) return version = osWin2K;
		if( osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 1  ) return version = osWinXP;
		if( osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 2  ) return version = osWinS2K3;
		if( osvi.dwMajorVersion == 5 && osvi.dwMinorVersion >  2  ) return version = osWinFuture;
		if( osvi.dwMajorVersion >  5 )                              return version = osWinFuture;
		break;

	case VER_PLATFORM_WIN32_WINDOWS:

		if( osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 0  ) return version = osWin95;
		if( osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 10 ) return version = osWin98;
		if( osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 90 ) return version = osWinME;
		break;
   }

   return version = osUnknown;
}

// ----------------------------------------------------------------------------
static bool OSVersion(OSVERSIONINFOEX& osvi, bool& extended)
{
	bool ret = true;
	extended = true;

	ZeroMemory(&osvi, sizeof(OSVERSIONINFOEX));
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

	if( !GetVersionEx((OSVERSIONINFO*)&osvi) )
	{
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
		if( GetVersionEx((OSVERSIONINFO*)&osvi) ) extended = false;
		else                                      ret      = false;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ResetMemUsage()
{
	HMODULE hKernel32 = GetModuleHandle(_T("kernel32.dll"));

	if( hKernel32 )
	{
		typedef DWORD  (__stdcall *pGetProcessHeaps)         (DWORD,  PHANDLE);
		typedef HANDLE (__stdcall *pGetProcessHeap)          (VOID);
		typedef UINT   (__stdcall *pHeapCompact)             (HANDLE, DWORD);
		typedef BOOL   (__stdcall *pSetProcessWorkingSetSize)(HANDLE, DWORD, DWORD);

		#define MAXHEAPS 16

		pGetProcessHeaps pGPHs = (pGetProcessHeaps)GetProcAddress(hKernel32, "GetProcessHeaps");
		pGetProcessHeap  pGPH  = (pGetProcessHeap) GetProcAddress(hKernel32, "GetProcessHeap");
		pHeapCompact     pHC   = (pHeapCompact)    GetProcAddress(hKernel32, "HeapCompact");

		if( pGPHs && pGPH && pHC )
		{
			int numHeaps1 = pGPHs(0, NULL);

			if( numHeaps1 > MAXHEAPS )
				pHC(pGPH(), 0);
			else
			{
				HANDLE heaps[MAXHEAPS];
				int numHeaps2 = pGPHs(numHeaps1, heaps);

				for( int h = 0; h < numHeaps1; h++ )
					pHC(heaps[h], 0);
			}
		}

		pSetProcessWorkingSetSize pSPWSS = (pSetProcessWorkingSetSize)GetProcAddress(hKernel32, "SetProcessWorkingSetSize");

		if( pSPWSS )
			pSPWSS(GetCurrentProcess(), (DWORD)-1, (DWORD)-1);
	}
}

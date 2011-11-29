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
#include "version.h"

#pragma  comment(lib,    "version")
#if _MSC_VER == 1200
#pragma  comment(lib,    "delayimp")
#pragma  comment(linker, "/DELAYLOAD:version.dll")
#endif

// ----------------------------------------------------------------------------
void version::Create(LPCTSTR resPath)
{
	DWORD  dummy;
	size = GetFileVersionInfoSize((LPTSTR)resPath, &dummy);
	info = size ?  new  BYTE[size] : NULL;
	okay = info && GetFileVersionInfo((LPTSTR)resPath, 0, size, info) == TRUE;
}

// ----------------------------------------------------------------------------
version::~version()
{
	if( info ) delete [] info;
}

// ----------------------------------------------------------------------------
void version::GetInfo(VS_FIXEDFILEINFO& ffi)
{
	ZeroMemory(&ffi, sizeof(ffi));

	if( okay )
	{
		LPVOID   sfi      = NULL;
		UINT     sfilen   = 0;
		wstring  subBlock = L"\\";

		if( VerQueryValueW(info, (LPWSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
			memcpy(&ffi, sfi, sizeof(ffi));
	}
}

// ----------------------------------------------------------------------------
//wstring version::GetInfo(cwstring& infoName)
wstring version::GetInfo(LPCWSTR infoName)
{
	wstring ret;

	if( okay )
	{
		WCHAR    slcpg[9];
		LPWSTR   sfi      = NULL;
		UINT     sfilen   = 0;
		wstring  subBlock = L"\\VarFileInfo\\Translation";
		wstrings lcpgs;

		lcpgs.push_back(L"00000000"); // language neutral-code page neutral
		lcpgs.push_back(L"000004b0"); // language neutral-unicode
		lcpgs.push_back(L"000004e4"); // language neutral-multilingual
		lcpgs.push_back(L"04090000"); // us english      -code page neutral
		lcpgs.push_back(L"040904b0"); // us english      -unicode
		lcpgs.push_back(L"040904e4"); // us english      -multilingual

		if( VerQueryValueW(info, (LPWSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
		{
			int    nlcpgs = sfilen/sizeof(DWORD);
			DWORD* pLCP   = (DWORD*)sfi;

			for( int i = 0; i < nlcpgs; i++ )
			{
				_snwprintf(slcpg, ARRAYOF(slcpg), L"%4.4x%4.4x", LOWORD(*pLCP), HIWORD(*pLCP));
				lcpgs.push_back(slcpg);
				pLCP += sizeof(DWORD);
			}
		}

		for( size_t i = 0; i < lcpgs.size(); i++ )
		{
			sfi      = NULL;
			sfilen   = 0;
			subBlock = L"\\StringFileInfo\\" + lcpgs[i] + L"\\" + infoName;

			if( VerQueryValueW(info, (LPWSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
			{
				ret = sfi;
				break;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void version::GetFileInfo(wstrings& sffi)
{
	VS_FIXEDFILEINFO ffi;
	WCHAR            nbr[1024];
	LPCWSTR          fmt = L"%d.%d.%d.%d";

	sffi.clear();

	GetInfo(ffi);

	_snwprintf(nbr, ARRAYOF(nbr), fmt, HIWORD(ffi.dwFileVersionMS), LOWORD(ffi.dwFileVersionMS),
			   HIWORD(ffi.dwFileVersionLS), LOWORD(ffi.dwFileVersionLS));
	sffi.push_back(nbr);

	_snwprintf(nbr, ARRAYOF(nbr), fmt, HIWORD(ffi.dwProductVersionMS), LOWORD(ffi.dwProductVersionMS),
			   HIWORD(ffi.dwProductVersionLS), LOWORD(ffi.dwProductVersionLS));
	sffi.push_back(nbr);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring version::GetComments()
{
	return GetInfo(L"Comments");
}

// ----------------------------------------------------------------------------
wstring version::GetCompanyName()
{
	return GetInfo(L"CompanyName");
}

// ----------------------------------------------------------------------------
wstring version::GetFileDescription()
{
	return GetInfo(L"FileDescription");
}

// ----------------------------------------------------------------------------
wstring version::GetFileVersion()
{
	return GetInfo(L"FileVersion");
}

// ----------------------------------------------------------------------------
wstring version::GetInternalName()
{
	return GetInfo(L"InternalName");
}

// ----------------------------------------------------------------------------
wstring version::GetLegalCopyright()
{
	return GetInfo(L"LegalCopyright");
}

// ----------------------------------------------------------------------------
wstring version::GetLegalTrademarks()
{
	return GetInfo(L"LegalTrademarks");
}

// ----------------------------------------------------------------------------
wstring version::GetOriginalFilename()
{
	return GetInfo(L"OriginalFilename");
}

// ----------------------------------------------------------------------------
wstring version::GetPrivateBuild()
{
	return GetInfo(L"PrivateBuild");
}

// ----------------------------------------------------------------------------
wstring version::GetProductName()
{
	return GetInfo(L"ProductName");
}

// ----------------------------------------------------------------------------
wstring version::GetProductVersion()
{
	return GetInfo(L"ProductVersion");
}

// ----------------------------------------------------------------------------
wstring version::GetSpecialBuild()
{
	return GetInfo(L"SpecialBuild");
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void version::GetAllInfo(LPCTSTR resPath, vervals& info)
{
	wstrings sfi;
	version  ver(resPath);

	ver.GetFileInfo(sfi);

	info.insert(vervalVT(L"FixedFileVersion",    sfi[0]));
	info.insert(vervalVT(L"FixedProductVersion", sfi[1]));
	info.insert(vervalVT(L"Comments",            ver.GetComments()));
	info.insert(vervalVT(L"CompanyName",         ver.GetCompanyName()));
	info.insert(vervalVT(L"FileDescription",     ver.GetFileDescription()));
	info.insert(vervalVT(L"FileVersion",         ver.GetFileVersion()));
	info.insert(vervalVT(L"InternalName",        ver.GetInternalName()));
	info.insert(vervalVT(L"LegalCopyright",      ver.GetLegalCopyright()));
	info.insert(vervalVT(L"LegalTrademarks",     ver.GetLegalTrademarks()));
	info.insert(vervalVT(L"OriginalFilename",    ver.GetOriginalFilename()));
	info.insert(vervalVT(L"PrivateBuild",        ver.GetPrivateBuild()));
	info.insert(vervalVT(L"ProductName",         ver.GetProductName()));
	info.insert(vervalVT(L"ProductVersion",      ver.GetProductVersion()));
	info.insert(vervalVT(L"SpecialBuild",        ver.GetSpecialBuild()));
}

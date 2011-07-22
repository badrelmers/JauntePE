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

// ----------------------------------------------------------------------------
version::version(ctstring& resPath)
{
	DWORD  stupidMS;
	size = GetFileVersionInfoSize((LPTSTR)resPath.c_str(), &stupidMS);
	info = size ?  new  BYTE[size] : NULL;
	okay = info && GetFileVersionInfo((LPTSTR)resPath.c_str(), 0, size, info) == TRUE;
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
		tstring  subBlock = _T("\\");

		if( VerQueryValue(info, (LPTSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
			memcpy(&ffi, sfi, sizeof(ffi));
	}
}

// ----------------------------------------------------------------------------
tstring version::GetInfo(ctstring& infoName)
{
	tstring ret;

	if( okay )
	{
		TCHAR    slcpg[9];
		LPTSTR   sfi      = NULL;
		UINT     sfilen   = 0;
		tstring  subBlock = _T("\\VarFileInfo\\Translation");
		tstrings lcpgs;

		lcpgs.push_back(_T("00000000")); // language neutral-code page neutral

		if( VerQueryValue(info, (LPTSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
		{
			int    nlcpgs = sfilen/sizeof(DWORD);
			DWORD* pLCP   = (DWORD*)sfi;

			for( int i = 0; i < nlcpgs; i++ )
			{
				_sntprintf(slcpg, SIZEOF(slcpg), _T("%4.4x%4.4x"), LOWORD(*pLCP), HIWORD(*pLCP));
				lcpgs.push_back(slcpg);
				pLCP += sizeof(DWORD);
			}
		}

		for( size_t i = 0; i < lcpgs.size(); i++ )
		{
			sfi      = NULL;
			sfilen   = 0;
			subBlock = _T("\\StringFileInfo\\") + lcpgs[i] + _T("\\") + infoName;

			if( VerQueryValue(info, (LPTSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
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
void version::GetFileInfo(tstrings& sffi)
{
	VS_FIXEDFILEINFO ffi;
	tchar            nbr[1024];
	LPCTSTR          fmt = _T("%d.%d.%d.%d");

	sffi.clear();

	GetInfo(ffi);

	_sntprintf(nbr, SIZEOF(nbr), fmt, HIWORD(ffi.dwFileVersionMS),    LOWORD(ffi.dwFileVersionMS),
									  HIWORD(ffi.dwFileVersionLS),    LOWORD(ffi.dwFileVersionLS));
	sffi.push_back(nbr);

	_sntprintf(nbr, SIZEOF(nbr), fmt, HIWORD(ffi.dwProductVersionMS), LOWORD(ffi.dwProductVersionMS),
									  HIWORD(ffi.dwProductVersionLS), LOWORD(ffi.dwProductVersionLS));
	sffi.push_back(nbr);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring version::GetComments()
{
	return GetInfo(_T("Comments"));
}

// ----------------------------------------------------------------------------
tstring version::GetCompanyName()
{
	return GetInfo(_T("CompanyName"));
}

// ----------------------------------------------------------------------------
tstring version::GetFileDescription()
{
	return GetInfo(_T("FileDescription"));
}

// ----------------------------------------------------------------------------
tstring version::GetFileVersion()
{
	return GetInfo(_T("FileVersion"));
}

// ----------------------------------------------------------------------------
tstring version::GetInternalName()
{
	return GetInfo(_T("InternalName"));
}

// ----------------------------------------------------------------------------
tstring version::GetLegalCopyright()
{
	return GetInfo(_T("LegalCopyright"));
}

// ----------------------------------------------------------------------------
tstring version::GetLegalTrademarks()
{
	return GetInfo(_T("LegalTrademarks"));
}

// ----------------------------------------------------------------------------
tstring version::GetOriginalFilename()
{
	return GetInfo(_T("OriginalFilename"));
}

// ----------------------------------------------------------------------------
tstring version::GetPrivateBuild()
{
	return GetInfo(_T("PrivateBuild"));
}

// ----------------------------------------------------------------------------
tstring version::GetProductName()
{
	return GetInfo(_T("ProductName"));
}

// ----------------------------------------------------------------------------
tstring version::GetProductVersion()
{
	return GetInfo(_T("ProductVersion"));
}

// ----------------------------------------------------------------------------
tstring version::GetSpecialBuild()
{
	return GetInfo(_T("SpecialBuild"));
}

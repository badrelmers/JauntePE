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
#pragma  comment(lib, "version")

#include "eresource.h"
#include "system.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HGLOBAL eresource::hExtract;
DWORD   eresource::extractSize;
VOID*   eresource::extractData;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::Begin(ctstring& file, bool delResources)
{
	hUpdate = BeginUpdateResource(file.c_str(), delResources ? TRUE : FALSE);
	return Valid();
}

// ----------------------------------------------------------------------------
void eresource::End(bool discard)
{
	if( hUpdate )
		EndUpdateResource(hUpdate, discard ? TRUE : FALSE);
	hUpdate = NULL;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::ChgIcon(HMODULE hModule, UINT iconid)
{
	iconID    = iconid;
	foundIcon = false;
	EnumResourceNames(hModule, RT_GROUP_ICON, ChgIconResourceEnum, (LONG_PTR)this);
	return foundIcon;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK eresource::ChgIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPTSTR name, LONG_PTR lParam)
{
	eresource* pResource = (eresource*)lParam;
	BOOL       ret       = TRUE;

	if( type == RT_GROUP_ICON ) // find the first icon group - this is what the shell uses
	{
		HRSRC   hResInfo = FindResource  (hModule, name, type);
		HGLOBAL hResData = LoadResource  (hModule, hResInfo);
		DWORD   size     = SizeofResource(hModule, hResInfo);
		VOID*   data     = LockResource  (hResData);

		if( data && size )
			pResource->PackData(pResource->iconID, RT_GROUP_ICON, data, size);

//		UnlockResource(hResData);
		FreeResource(hResData);

		NEWHEADER* nh = (NEWHEADER*)data;
		RESDIR*    rd = (RESDIR*)((BYTE*)nh + sizeof(NEWHEADER));
		int        ni = nh->ResCount;
		int        fi = 0;
		int        id;

		if( ni )
		{
			// get rid of the launcher app's icon
			//   (in case the real app's icon group doesn't have a #1 icon)
			pResource->PackData(1, RT_ICON, NULL, 0);
		}

		for( int i = 0; i < ni; i++ )
		{
			id       = rd->IconCursorId;
			hResInfo = FindResource  (hModule, MAKEINTRESOURCE(id), RT_ICON);
			hResData = LoadResource  (hModule, hResInfo);
			size     = SizeofResource(hModule, hResInfo);
			data     = LockResource  (hResData);
			rd       = (RESDIR*)((BYTE*)rd + sizeof(RESDIR));

			if( data && size )
			{
				pResource->PackData(id, RT_ICON, data, size);
				fi++;
			}

//			UnlockResource(hResData);
			FreeResource(hResData);
		}

		pResource->foundIcon = fi == ni;
		ret = FALSE;
	}
//	else if( type == RT_ICON )
//	{
//		BITMAPINFO* bmi = (BITMAPINFO*)data;
//	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::ChgVersionInfo(ctstring& path, ctstring& productName)
{
	DWORD stupidMS;
	DWORD size = GetFileVersionInfoSize((LPTSTR)path.c_str(), &stupidMS);
	BYTE* info = size ? new BYTE[size] : NULL;

	if( size && info )
	{
		if( GetFileVersionInfo((LPTSTR)path.c_str(), 0, size, info) )
		{
/*			VS_VERSIONINFO*   pVI  = (VS_VERSIONINFO*)info;
			VS_FIXEDFILEINFO* pFFI = NULL;
			StringFileInfo*   pSFI = NULL;

			if( wcscmp(pVI->szKey, L"VS_VERSION_INFO") == 0 )
			{
				BYTE* pValue    = (BYTE*)pVI->szKey + wcslen(pVI->szKey)*sizeof(WCHAR);
				DWORD padding1  = (DWORD)pValue % 4;
				pValue         +=  padding1;

				BYTE* pChildren =  pValue + pVI->wValueLength;
				DWORD padding2  = (DWORD)pChildren % 4;
				pChildren      +=  padding2;

				pFFI = (VS_FIXEDFILEINFO*)pValue;
				pSFI = (StringFileInfo*)  pChildren;*/

				LPWSTR sfi;
				UINT   sfilen;
				VerQueryValueW(info, L"\\StringFileInfo\\000004b0\\ProductName",
							  (VOID**)&sfi, &sfilen);
#ifdef _UNICODE
				wcsncpy(sfi, productName.c_str(), sfilen-1);
#else
				wcsncpy(sfi, system::CharToWChar(productName).c_str(), sfilen-1);
#endif
				PackData(VS_VERSION_INFO, RT_VERSION, info, size);
//			}
		}

		delete [] info;
	}

	return size > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void eresource::PackFile(UINT resID, ctstring& path)
{
	HANDLE hFile = CreateFile(path.c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if( hFile != INVALID_HANDLE_VALUE )
	{
		DWORD size  = GetFileSize(hFile, NULL);
		BYTE* bytes = new BYTE[size];
		DWORD read;

		if( ReadFile(hFile, bytes, size, &read, NULL) != FALSE )
			PackData(resID, RT_RCDATA, bytes, size);

		delete [] bytes;

		CloseHandle(hFile);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void eresource::PackData(UINT resID, LPCTSTR type, void* data, UINT size)
{
	if( hUpdate )
	{
//		UpdateResource(hUpdate, RT_RCDATA, MAKEINTRESOURCE(resID),
		UpdateResource(hUpdate, type, MAKEINTRESOURCE(resID),
			MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), data, size);
//			MAKELANGID(LANG_ENGLISH, SUBLANG_NEUTRAL), data, size);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::Extract(UINT resID, ctstring& path, bool overwrite, bool& extracted)
{
	extracted = false;

	if( system::PathExists(path) && !overwrite ) return true;

	bool ret  = Extract(resID);

	if( ret )
	{
		HANDLE hFile = CreateFile(path.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, NULL);
		DWORD  write;

		if( hFile != INVALID_HANDLE_VALUE )
		{
			WriteFile(hFile, extractData, extractSize, &write, NULL);
			CloseHandle(hFile);
			extracted = true;
			ret = true;
		}
	}

	ExtractClose();

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::Extract(UINT resID, bool overwrite, bool& extracted)
{
	extracted  = false;

	TCHAR path[MAX_PATH];
	bool  ret  = Extract(resID);
	int   lens = 0;

	if( ret )
	{
		if( system::PathExists((LPCTSTR)extractData) && !overwrite )
		{
			ret = true;
		}
		else
		{
			lstrcpy(path, (LPCTSTR)extractData);

			lens          = lstrlen((LPCTSTR)extractData) + 1;
			extractData   = (BYTE*)extractData + lens;
			extractSize  -= lens;
			HANDLE  hFile = CreateFile(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, NULL);
			DWORD   write;

			if( hFile != INVALID_HANDLE_VALUE )
			{
				WriteFile(hFile, extractData, extractSize, &write, NULL);
				CloseHandle(hFile);
				extracted = true;
				ret = true;
			}
		}
	}

	ExtractClose();

	return ret;
}

// ----------------------------------------------------------------------------
bool eresource::Extract(UINT resID, BYTE** pDLL)
{
	*pDLL    = NULL;
	bool ret = Extract(resID);

	if( ret )
	{
		*pDLL = new BYTE[extractSize];
		ret   = *pDLL != NULL;

		if( ret )
			memcpy(*pDLL, extractData, extractSize);
	}

	ExtractClose();

	return ret;
}

// ----------------------------------------------------------------------------
bool eresource::Extract(UINT resID, ctstring& name, HANDLE* hFileMap)
{
	*hFileMap = NULL;
	bool ret  = Extract(resID);

	if( ret )
	{
/*		*hFileMap = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE | SEC_COMMIT, 0, extractSize+sizeof(int), name.c_str());

		if( *hFileMap )
		{
			BYTE* pData = (BYTE*)MapViewOfFile(*hFileMap, FILE_MAP_WRITE, 0, 0, 0);

			if( pData )
			{
				*(int*)pData = extractSize;
				memcpy(pData+sizeof(int), extractData, extractSize);
				UnmapViewOfFile(pData);
			}
		}*/
		LPCTSTR pName = name.size() ? name.c_str() : NULL;
		*hFileMap     = system::CreateInMemoryFile(pName, (const BYTE*)extractData, extractSize);
		ret           = *hFileMap != NULL;
	}

	ExtractClose();

	return ret;
}

// ----------------------------------------------------------------------------
bool eresource::Extract(UINT resID)
{
	HMODULE hModule  = GetModuleHandle(NULL);
	HRSRC   hResInfo = FindResource   (hModule, MAKEINTRESOURCE(resID), RT_RCDATA);
	HGLOBAL hResData = LoadResource   (hModule, hResInfo);
	DWORD   size     = SizeofResource (hModule, hResInfo);
	VOID*   data     = LockResource   (hResData);
	hExtract         = hResData;
	extractSize      = size;
	extractData      = data;
	return hResData != NULL && size != 0 && data != NULL;
}

// ----------------------------------------------------------------------------
void eresource::ExtractClose()
{
//	UnlockResource(hExtract);
	FreeResource(hExtract);
}

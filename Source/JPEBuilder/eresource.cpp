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
#include "eresource.h"
#include "version.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HGLOBAL eresource::hExtract;
DWORD   eresource::extractSize;
VOID*   eresource::extractData;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::Begin(ctstring& file, bool delResources)
{
	resPath = file;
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
	EnumResourceNames(hModule, RT_GROUP_ICON, ChgIconResourceEnum, (LONG)this);
	return foundIcon;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK eresource::ChgIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPTSTR name, LONG lParam)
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
		{
			pResource->foundIcon =
				pResource->PackData(pResource->iconID, RT_GROUP_ICON, data, size);
		}

//		UnlockResource(hResData);
		FreeResource(hResData);

		NEWHEADER* nh = (NEWHEADER*)data;
		RESDIR*    rd = (RESDIR*)((BYTE*)nh + sizeof(NEWHEADER));
		int        ni = nh->ResCount;
		int        fi = 0;
		int        id;

		if( ni )
		{
			// get rid of the launcher app's icons
			//   (in case the real app's icon group doesn't have #1 & #2 icons)
			pResource->PackData(1, RT_ICON, NULL, 0);
			pResource->PackData(2, RT_ICON, NULL, 0);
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

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::ChgVersionInfo(cwstring& infoName, cwstring& productName)
{
	DWORD stupidMS;
	DWORD size = GetFileVersionInfoSize((LPTSTR)resPath.c_str(), &stupidMS);
	BYTE* info = size ?  new BYTE[size] : NULL;
	bool  ret  = size && info;

	if( ret )
	{
		ret = false;

		if( GetFileVersionInfo((LPTSTR)resPath.c_str(), 0, size, info) )
		{
			LPWSTR  sfi;
			UINT    sfilen;
			wstring subBlock = L"\\StringFileInfo\\000004b0\\" + infoName;

			if( VerQueryValueW(info, (LPWSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
			{
				wcsncpy(sfi, productName.c_str(), sfilen-1);
				ret = PackData(VS_VERSION_INFO, RT_VERSION, info, size);
			}
		}
	}

	if( info ) delete [] info;

	return ret;
}

// ----------------------------------------------------------------------------
bool eresource::ChgProductName(cwstring& productName)
{
	return ChgVersionInfo(L"ProductName", productName);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::DelIcons(HMODULE hModule)
{
	iconID    = 0;
	foundIcon = false;
	EnumResourceNames(hModule, RT_ICON,       DelResourceEnum, (LONG)this);
	EnumResourceNames(hModule, RT_GROUP_ICON, DelResourceEnum, (LONG)this);
	return foundIcon;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK eresource::DelResourceEnum(HINSTANCE hModule, LPCTSTR type, LPTSTR name, LONG lParam)
{
	EnumResourceLanguages(hModule, type, name, DelResourceEnum, lParam);
	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK eresource::DelResourceEnum(HINSTANCE hModule, LPCTSTR type, LPCTSTR name, WORD langID, LONG lParam)
{
	eresource* pResource = (eresource*)lParam;
	UpdateResource(pResource->hUpdate, type, name, langID, NULL, 0);
	pResource->foundIcon = true;
	return TRUE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring eresource::GetInternalName()
{
	version fvi(resPath);
	return  fvi.GetInternalName();
}

// ----------------------------------------------------------------------------
tstring eresource::GetProductName()
{
	version fvi(resPath);
	return  fvi.GetProductName();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::PackFile(UINT resID, ctstring& path)
{
	bool   ret   = false;
	HANDLE hFile = CreateFile(path.c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if( hFile != INVALID_HANDLE_VALUE )
	{
		DWORD size  = GetFileSize(hFile, NULL);
		BYTE* bytes = new BYTE[size];
		DWORD read;

		if( ReadFile(hFile, bytes, size, &read, NULL) != FALSE )
			ret = PackData(resID, RT_RCDATA, bytes, size);

		delete [] bytes;

		CloseHandle(hFile);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::PackData(UINT resID, LPCTSTR type, void* data, UINT size)
{
	bool ret = false;

	if( hUpdate )
	{
		ret = UpdateResource(hUpdate, type, MAKEINTRESOURCE(resID),
							 MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US),
							 data, size) == TRUE;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::Extract(HMODULE hModule, UINT resID, ctstring& path, bool overwrite, bool& extracted)
{
	extracted = false;
	bool ret  = Extract(hModule, resID);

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
bool eresource::Extract(HMODULE hModule, UINT resID, bool overwrite, bool& extracted)
{
	extracted  = false;

	TCHAR path[MAX_PATH];
	bool  ret  = Extract(hModule, resID);
	int   lens = 0;

	if( ret )
	{
		_tcscpy(path, (LPCTSTR)extractData);

		lens          = _tcslen((LPCTSTR)extractData) + 1;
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

	ExtractClose();

	return ret;
}

// ----------------------------------------------------------------------------
int eresource::Extract(HMODULE hModule, UINT resID, BYTE** ppData)
{
	*ppData  = NULL;
	bool ret = Extract(hModule, resID);

	if( ret )
	{
		*ppData = new BYTE[extractSize];
		ret     = *ppData != NULL;

		if( ret )
			memcpy(*ppData, extractData, extractSize);
	}

	ExtractClose();

	return ret ? extractSize : 0;
}

// ----------------------------------------------------------------------------
bool eresource::Extract(HMODULE hModule, UINT resID, ctstring& name, HANDLE* hFileMap)
{
	*hFileMap = NULL;
	bool ret  = Extract(hModule, resID);

	if( ret )
	{
		*hFileMap = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE | SEC_COMMIT, 0, extractSize+sizeof(int), name.c_str());

		if( *hFileMap )
		{
			BYTE* pData = (BYTE*)MapViewOfFile(*hFileMap, FILE_MAP_WRITE, 0, 0, 0);

			if( pData )
			{
				*(int*)pData = extractSize;
				memcpy(pData+sizeof(int), extractData, extractSize);
				UnmapViewOfFile(pData);
			}
		}
	}

	ExtractClose();

	return ret;
}

// ----------------------------------------------------------------------------
bool eresource::Extract(HMODULE hModule, UINT resID)
{
	HRSRC   hResInfo = FindResource  (hModule, MAKEINTRESOURCE(resID), RT_RCDATA);
	HGLOBAL hResData = LoadResource  (hModule, hResInfo);
	DWORD   size     = SizeofResource(hModule, hResInfo);
	VOID*   data     = LockResource  (hResData);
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


// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::IsThere(HMODULE hModule, UINT resID, int& resSize)
{
	HRSRC  hResInfo  = FindResource  (hModule, MAKEINTRESOURCE(resID), RT_RCDATA);
	DWORD  size      = SizeofResource(hModule, hResInfo);
	bool   packed    = hResInfo && !size && GetLastError() == ERROR_NOACCESS;
	resSize          = packed ? -1 : (int)size;
	return hResInfo != NULL;
}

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


// --------------------------------------------------------------------
//
// eresource.cpp : Resource based storage and retrieval functions.
//
// --------------------------------------------------------------------

#include "eresource.h"

// --------------------------------------------------------------------
// --------------------------------------------------------------------
bool eresource::Begin(LPCTSTR file, bool delResources)
{
	_tcscpy(resPath, file);

	hUpdate = BeginUpdateResource(file, delResources ? TRUE : FALSE);
	return Valid();
}

// --------------------------------------------------------------------
bool eresource::End(bool discard)
{
	bool ret = false;

	if( hUpdate )
		ret  = EndUpdateResource(hUpdate, discard ? TRUE : FALSE) == TRUE;

	hUpdate  = 0;

	return ret;
}

// --------------------------------------------------------------------
// --------------------------------------------------------------------
bool eresource::PackData(UINT resID, LPCTSTR type, LPCVOID data, UINT size)
{
	bool ret = false;

	if( hUpdate )
	{
		WORD langID = MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US);
		ret = UpdateResource(hUpdate, type, MAKEINTRESOURCE(resID), langID, (LPVOID)data, size) == TRUE;
	}

	return ret;
}

// --------------------------------------------------------------------
// --------------------------------------------------------------------
bool eresource::PackFile(UINT resID, LPCTSTR path)
{
	bool   ret   = false;
	HANDLE hFile = CreateFile(path, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

	if( hFile   != INVALID_HANDLE_VALUE )
	{
		DWORD size  = GetFileSize(hFile, 0);
		BYTE* bytes = new BYTE[size];
		DWORD read;

		if( ReadFile(hFile, bytes, size, &read, 0) != FALSE )
			ret = PackData(resID, RT_RCDATA, bytes, size);

		delete [] bytes;

		CloseHandle(hFile);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::AddIcon(HMODULE hModule, UINT iconid, int modindx)
{
	iconID     = iconid;
	iconIndex  = modindx;
	enumIndex  = 0;
	foundIcon  = false;
	goodUpdate = false;

	EnumResourceNames(hModule, RT_GROUP_ICON, AddIconResourceEnum, (LONG)this);

	return foundIcon && goodUpdate;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK eresource::AddIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPTSTR name, LONG lParam)
{
	EnumResourceLanguages(hModule, type, name, AddIconResourceEnum, lParam);

//	only copy the 1st icon group and its icons
	eresource* pResource = (eresource*)lParam;

	return !pResource->foundIcon;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK eresource::AddIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPCTSTR name, WORD langID, LONG lParam)
{
	eresource* pResource = (eresource*)lParam;
	HRSRC      hResInfo  =  FindResourceEx(hModule, type, name, langID);
	HGLOBAL    hResData  =  LoadResource  (hModule, hResInfo);
	DWORD      sizeGroup =  SizeofResource(hModule, hResInfo);
	VOID*      dataGroup =  LockResource  (hResData);

	if( pResource && dataGroup && sizeGroup )
	{
		if( pResource->enumIndex < pResource->iconIndex )
		{
			pResource->enumIndex++;
			return TRUE;
		}

		pResource->foundIcon = true;

		BYTE*  buffGroup  = new BYTE[sizeGroup];
		memcpy(buffGroup, dataGroup, sizeGroup);

		dataGroup = buffGroup;

		NEWHEADER* nh = (NEWHEADER*)dataGroup;
		RESDIR*    rd = (RESDIR*)((BYTE*)nh + sizeof(NEWHEADER));
		int        ni =  nh->ResCount;
		int        i  =  0;

		while( i < ni )
		{
			if( rd[i].ResInfo.Icon.Width  < 16 || rd[i].ResInfo.Icon.Width  > 32 ||
				rd[i].ResInfo.Icon.Height < 16 || rd[i].ResInfo.Icon.Height > 32 )
			{
				int  j = i;
				for( int k = i+1; k < ni; k++, j++ )
					rd[j]  = rd[k];

				sizeGroup -= sizeof(RESDIR);
				nh->ResCount--;
				ni--;
			}
			else
			{
				LPCTSTR type     = RT_ICON;
				LPCTSTR name     = MAKEINTRESOURCE(rd[i].IconCursorId);
				WORD    langID   = MAKELANGID(LANG_NEUTRAL, SUBLANG_NEUTRAL);
				HRSRC   hResInfo = FindResourceEx(hModule, type, name, langID);
				HGLOBAL hResData = LoadResource  (hModule, hResInfo);
				DWORD   sizeIcon = SizeofResource(hModule, hResInfo);
				VOID*   dataIcon = LockResource  (hResData);

				if( dataIcon && sizeIcon )
					pResource->goodUpdate = UpdateResource(pResource->hUpdate, type, name, langID, dataIcon, sizeIcon) == TRUE;

//				UnlockResource(hResData);
				FreeResource(hResData);
				i++;
			}
		}

		pResource->goodUpdate =	UpdateResource(pResource->hUpdate, type, MAKEINTRESOURCE(pResource->iconID), langID, dataGroup, sizeGroup) == TRUE;

		delete [] buffGroup;
	}

//	UnlockResource(hResData);
	FreeResource(hResData);

	return pResource != 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::SetFileDescription(LPCWSTR description)
{
	return SetVersionInfo(L"FileDescription", description);
}

// ----------------------------------------------------------------------------
bool eresource::SetProductName(LPCWSTR productName)
{
	return SetVersionInfo(L"ProductName", productName);
}

// ----------------------------------------------------------------------------
bool eresource::SetVersionInfoBeg()
{
	DWORD  dummy;
	DWORD  size   = GetFileVersionInfoSize((LPTSTR)resPath, &dummy);
	BYTE*  info   = size ?  new BYTE[size] : 0;
	bool   ret    = size && info && GetFileVersionInfo((LPTSTR)resPath, 0, size, info);

	verInfo = ret ? info : 0;
	verSize = ret ? size : 0;

	if( !ret && info )
		delete [] info;

	return    ret;
}

// ----------------------------------------------------------------------------
bool eresource::SetVersionInfoEnd()
{
	if( verInfo )
		delete [] verInfo;

	bool ret = verInfo && verSize;

	verInfo  = 0;
	verSize  = 0;

	return ret;
}

// ----------------------------------------------------------------------------
bool eresource::SetVersionInfo(LPCWSTR infoName, LPCWSTR data)
{
	bool ret = false;

	if( verInfo && verSize )
	{
		LPWSTR  sfi;
		UINT    sfilen;
		wstring subBlock = L"\\StringFileInfo\\040904b0\\" + wstring(infoName);

		if( VerQueryValueW(verInfo, (LPWSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
		{
			wcsncpy(sfi, data, sfilen-1);
			ret = PackData(VS_VERSION_INFO, RT_VERSION, verInfo, verSize);
		}
	}

	return ret;
}

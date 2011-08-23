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
#include "string.h"

#pragma  comment(lib,    "version")
#if _MSC_VER == 1200
#pragma  comment(lib,    "delayimp")
#pragma  comment(linker, "/DELAYLOAD:version.dll")
#endif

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
	ChgEnd();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::ChgIcon(HMODULE hModule, UINT iconid, int modindx)
{
	iconID     = iconid;
	iconIndex  = modindx;
	enumIndex  = 0;
	foundIcon  = false;
	goodUpdate = false;
	EnumResourceNames(hModule, RT_GROUP_ICON, ChgIconResourceEnum, (LONG)this);
	return foundIcon && goodUpdate;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK eresource::ChgIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPTSTR name, LONG lParam)
{
	EnumResourceLanguages(hModule, type, name, ChgIconResourceEnum, lParam);
//	return FALSE; // only copy the 1st icon group and its icons
	eresource* pResource = (eresource*)lParam;
	return !pResource->foundIcon;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK eresource::ChgIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPCTSTR name, WORD langID, LONG lParam)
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

	return pResource != NULL;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::ChgVersionInfo(cwstring& infoName, cwstring& data)
{
	bool ret = verInfo != NULL && verSize != 0;

	if( ret )
	{
		ret = false;

		LPWSTR  sfi;
		UINT    sfilen;
		wstring subBlock = L"\\StringFileInfo\\000004b0\\" + infoName;

		if( VerQueryValueW(verInfo, (LPWSTR)subBlock.c_str(), (VOID**)&sfi, &sfilen) && sfi && sfilen )
		{
			wcsncpy(sfi, data.c_str(), sfilen-1);
			ret = PackData(VS_VERSION_INFO, RT_VERSION, verInfo, verSize);
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool eresource::ChgBeg()
{
	DWORD  stupidMS;
	DWORD  size = GetFileVersionInfoSize((LPTSTR)resPath.c_str(), &stupidMS);
	BYTE*  info = size ?  new BYTE[size] : NULL;
	bool   ret  = size && info && GetFileVersionInfo((LPTSTR)resPath.c_str(), 0, size, info);
	verInfo     = ret  ?  info :  NULL;
	verSize     = ret  ?  size :  0;
	return ret;
}

// ----------------------------------------------------------------------------
void eresource::ChgEnd()
{
	if( verInfo ) delete [] verInfo;
	verInfo = NULL;
	verSize = 0;
}

// ----------------------------------------------------------------------------
bool eresource::ChgDescription(cwstring& description)
{
	return ChgVersionInfo(L"FileDescription", description);
}

// ----------------------------------------------------------------------------
bool eresource::ChgProductName(cwstring& productName)
{
	return ChgVersionInfo(L"ProductName", productName);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool eresource::ChgManifest(castring& manifest)
{
	bool ret = false;

	if( hUpdate )
	{
		LPCTSTR type   =  MAKEINTRESOURCE(24);
		LPCTSTR name   =  MAKEINTRESOURCE(1);
		WORD    langID =  MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US);
		LPVOID  data   = (LPVOID)manifest.c_str();
		DWORD   size   =  manifest.size();

		ret            =  UpdateResource(hUpdate, type, name, langID, data, size) == TRUE;
	}

	return ret;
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
	pResource->foundIcon =  UpdateResource(pResource->hUpdate, type, name, langID, NULL, 0) == TRUE;
	return TRUE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring eresource::GetInternalName()
{
	version fvi(resPath);
	return  fvi.GetInternalName();
}

// ----------------------------------------------------------------------------
//astring eresource::GetManifest(HMODULE hModule)
tstring eresource::GetManifest(HMODULE hModule)
{
//	HMODULE hResMod  = hModule ? hModule : resPath.size() ? LoadLibrary(resPath.c_str()) : NULL;
	HMODULE hResMod  = hModule ? hModule : resPath.size() ? LoadLibraryEx(resPath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE) : NULL;
	HRSRC   hResInfo = hResMod ? FindResource  (hResMod, _T("#1"), _T("#24")) : NULL;
	HGLOBAL hResData = hResMod ? LoadResource  (hResMod, hResInfo) : NULL;
	DWORD   size     = hResMod ? SizeofResource(hResMod, hResInfo) : 0;
	LPCSTR  data     = (LPCSTR)(hResData ? LockResource (hResData) : NULL);
//	astring ret;
	tstring ret;

	if( data && size )
	{
//		tchar* str = new tchar[size+1];
		char*  str = new  char[size+1];
		memcpy(str, data, size);
		str[size]  = '\0';
//#ifdef _UNICODE
//		ret =     string::WCharToChar(str);
//#else
//		ret =     str;
//#endif
		ret =     string::totstr(str);
		delete [] str;
	}

//	UnlockResource(hResData);
	FreeResource(hResData);

	if( hResMod != hModule )
		FreeLibrary(hResMod);

	return ret;
}

// ----------------------------------------------------------------------------
wstring eresource::GetDescription()
{
	version fvi(resPath);
	return  fvi.GetFileDescription();
}

// ----------------------------------------------------------------------------
wstring eresource::GetProductName()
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
		WORD langID = MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US);
		ret = UpdateResource(hUpdate, type, MAKEINTRESOURCE(resID), langID, data, size) == TRUE;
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

	tchar path[MAX_PATH];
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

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
#ifndef _eresource_h_
#define _eresource_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class eresource
{
public:
	 eresource() { Init(); };
	 eresource(ctstring& name) { Init(); resPath = name; };
	 eresource(ctstring& name, bool delResources) { Init(); Begin(name, delResources); };
	~eresource() { End(false); };

	bool Valid() { return hUpdate != NULL; };

	bool Begin(ctstring& file, bool delResources);
	void End(bool discard);

	wstring GetInternalName();
//	astring GetManifest    (HMODULE hModule);
	tstring GetManifest    (HMODULE hModule);
	wstring GetProductName ();
	wstring GetDescription ();

	bool PackFile(UINT resID, ctstring& path);
	bool PackData(UINT resID, LPCTSTR   type, void* data, UINT size);

	bool ChgBeg();
	void ChgEnd();
	bool ChgDescription(cwstring& description);
	bool ChgProductName(cwstring& productName);
	bool ChgManifest   (castring& manifest);
	bool ChgIcon (HMODULE hModule, UINT iconid, int modindex=0);
	bool DelIcons(HMODULE hModule);

	static  bool Extract(HMODULE hModule, UINT resID, ctstring& path, bool overwrite, bool& extracted);
	static  bool Extract(HMODULE hModule, UINT resID,                 bool overwrite, bool& extracted);
	static  bool Extract(HMODULE hModule, UINT resID, ctstring& name, HANDLE* hFileMap);
	static  int  Extract(HMODULE hModule, UINT resID, BYTE**    ppData);

	static  bool IsThere(HMODULE hModule, UINT resID, int& resSize);

private:
	static  BOOL CALLBACK ChgIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPTSTR  name, LONG lParam);
	static  BOOL CALLBACK ChgIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPCTSTR name, WORD langID, LONG lParam);

	static  BOOL CALLBACK DelResourceEnum    (HINSTANCE hModule, LPCTSTR type, LPTSTR  name, LONG lParam);
	static  BOOL CALLBACK DelResourceEnum    (HINSTANCE hModule, LPCTSTR type, LPCTSTR name, WORD langID, LONG lParam);

	static  bool    Extract(HMODULE hModule, UINT resID);
	static  void    ExtractClose();

	static  HGLOBAL hExtract;
	static  DWORD   extractSize;
	static  VOID*   extractData;

	void    Init() { hUpdate = NULL; verInfo = NULL; verSize = 0; };
	bool    ChgVersionInfo(cwstring& infoName, cwstring& data);

	tstring resPath;
	HANDLE  hUpdate;
	BYTE*   verInfo;
	DWORD   verSize;
	UINT    iconID;
	int     iconIndex;
	int     enumIndex;
	bool    foundIcon;
	bool    goodUpdate;

	// ----------------------------------------------------------------------------
	#pragma pack(push, packkeep, 1) // need byte-aligned struct sizes

	struct NEWHEADER
	{
		WORD Reserved; 
		WORD ResType; 
		WORD ResCount; 
	};

	struct ICONRESDIR
	{
		BYTE Width;
		BYTE Height;
		BYTE ColorCount;
		BYTE reserved;
	};

	struct CURSORDIR
	{
		WORD Width;
		WORD Height;
	};

	struct RESDIR
	{
		union uResInfo
		{
			ICONRESDIR Icon;
			CURSORDIR  Cursor;
		} ResInfo;

		WORD  Planes;
		WORD  BitCount;
		DWORD BytesInRes;
		WORD  IconCursorId;
	};

	struct VS_VERSIONINFO
	{
		WORD             wLength;
		WORD             wValueLength;
		WORD             wType;
		WCHAR            szKey[1];
		WORD             Padding1[1];
		VS_FIXEDFILEINFO Value;
		WORD             Padding2[1];
		WORD             Children[1];
	};

	struct String
	{
		WORD  wLength;
		WORD  wValueLength;
		WORD  wType;
		WCHAR szKey[1];
		WORD  Padding[1];
		WORD  Value[1];
	};

	struct StringTable
	{
		WORD   wLength;
		WORD   wValueLength;
		WORD   wType;
		WCHAR  szKey[1];
		WORD   Padding[1];
		String Children[1];
	};

	struct StringFileInfo
	{
		WORD        wLength;
		WORD        wValueLength;
		WORD        wType;
		WCHAR       szKey[1];
		WORD        Padding[1];
		StringTable Children[1];
	};

	#pragma pack(pop, packkeep) // back to what it was before
};

#endif

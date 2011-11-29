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

#ifndef _eresource_h_
#define _eresource_h_

#include "frameWork.h"

// --------------------------------------------------------------------
class eresource
{
public:
	 eresource() { Init(); }
	 eresource(LPCTSTR name) { Init(); _tcscpy(resPath, name); }
	 eresource(LPCTSTR name, bool delResources) { Init(); Begin(name, delResources); }
	~eresource() { End(false); };

	bool Valid() { return hUpdate != 0; }

	bool Begin(LPCTSTR file, bool delResources=false);
	bool End(bool discard);

	bool PackData(UINT resID, LPCTSTR type, LPCVOID data, UINT size);
	bool PackFile(UINT resID, LPCTSTR path);

	bool AddIcon (HMODULE hModule, UINT iconid, int modindex=0);

	bool SetVersionInfoBeg();
	bool SetFileDescription(LPCWSTR description);
	bool SetProductName(LPCWSTR productName);
	bool SetVersionInfoEnd();

private:
	void    Init() { *resPath = _T('\0'); hUpdate = 0; }

	bool    SetVersionInfo(LPCWSTR infoName, LPCWSTR data);

	TCHAR   resPath[4096];
	HANDLE  hUpdate;

	// for version info changing

	BYTE*   verInfo;
	DWORD   verSize;

	// for icon changing

	static  BOOL CALLBACK AddIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPTSTR  name, LONG lParam);
	static  BOOL CALLBACK AddIconResourceEnum(HINSTANCE hModule, LPCTSTR type, LPCTSTR name, WORD langID, LONG lParam);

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

	#pragma pack(pop, packkeep) // back to what it was before
};

#endif

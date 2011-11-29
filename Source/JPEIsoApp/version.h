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
#ifndef _version_h_
#define _version_h_

#include "frameWork.h"

typedef stdmap<wstring, wstring>                  vervals;
typedef stdmap<wstring, wstring>::iterator        vervalIt;
typedef stdmap<wstring, wstring>::const_iterator cvervalIt;
typedef stdmap<wstring, wstring>::value_type      vervalVT;
#define cvervals                            const vervals

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class version
{
public:
	 version(LPCTSTR   resPath) { Create(resPath); }
	 version(ctstring& resPath) { Create(resPath.c_str()); }
	~version();

	static  void GetAllInfo(LPCTSTR   resPath, vervals& info);
	static  void GetAllInfo(ctstring& resPath, vervals& info) { GetAllInfo(resPath.c_str(), info); }

	void    GetFileInfo(wstrings& sffi);

	wstring GetComments();
	wstring GetCompanyName();
	wstring GetFileDescription();
	wstring GetFileVersion();
	wstring GetInternalName();
	wstring GetLegalCopyright();
	wstring GetLegalTrademarks();
	wstring GetOriginalFilename();
	wstring GetPrivateBuild();
	wstring GetProductName();
	wstring GetProductVersion();
	wstring GetSpecialBuild();

private:
	void    Create (LPCTSTR resPath);
	void    GetInfo(VS_FIXEDFILEINFO& ffi);
//	wstring GetInfo(cwstring&         infoName);
	wstring GetInfo(LPCWSTR           infoName);

	DWORD   size;
	BYTE*   info;
	bool    okay;
};

#endif

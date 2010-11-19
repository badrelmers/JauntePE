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
#ifndef __RegFile_h__
#define __RegFile_h__
#pragma once

#include "TxtFile.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class RegFile : public TxtFile
{
public:
	RegFile() { regType = 0; };

	void OpenFile(LPCTSTR file);
	void SaveFile(LPCTSTR file);

	void CombineLines();
	void ContinueLines();
	void ConvertLines(bool toString, bool onlyJPE);

private:
	tstring HexToString(LPCTSTR str);
	tstring StringToHex(LPCTSTR str);

	tstring HexToDword(LPCTSTR str);
	tstring DwordToHex(LPCTSTR str);

	tstring HexToDwdBE(LPCTSTR str);
	tstring DwdBEToHex(LPCTSTR str);

	tstring DwdToDwd10(LPCTSTR str);
	tstring Dwd10ToDwd(LPCTSTR str);

	tstring HexToMultiz(LPCTSTR str);
	tstring MultizToHex(LPCTSTR str);

	tstring HexToQword(LPCTSTR str);
	tstring QwordToHex(LPCTSTR str);

	tstring HexToChar(LPCTSTR str);
	tstring CharToHex(LPCTSTR str);

	int regType;
};

#endif

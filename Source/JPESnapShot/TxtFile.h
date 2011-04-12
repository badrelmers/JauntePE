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
#ifndef __TxtFile_h__
#define __TxtFile_h__
#pragma once

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class TxtFile
{
public:
	TxtFile();
	TxtFile(LPCTSTR path);
	void Init(LPCTSTR path);

	bool GetType();
	bool PutType();
	void SetType(bool ANSI, bool UTF8, bool Unicode) { ansi = ANSI; utf8 = UTF8; unicode = Unicode; };

	bool Load(LPCTSTR path, bool init=true);
	bool Load();

	bool Unload(LPCTSTR path);
	bool Unload();

	bool IsUnicode() { return unicode; };

private:
	void Init();

	bool     ansi;
	bool     utf8;
	bool     unicode;
	UINT     size;
	tstring  file;

public:
	tstrings lines;
};

#endif

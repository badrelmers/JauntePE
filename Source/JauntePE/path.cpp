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
#include "path.h"
#include <shlwapi.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring path::AbsToRelDir(ctstring& iniFile, ctstring& absDir)
{
	tchar  relpath[MAX_PATH] = _T("");
	if( !PathRelativePathTo(relpath, iniFile.c_str(), 0, absDir.c_str(), FILE_ATTRIBUTE_DIRECTORY) )
		_tcscpy(relpath, absDir.c_str());
	return relpath;
}

// ----------------------------------------------------------------------------
tstring path::AbsToRelFile(ctstring& iniFile, ctstring& absFile)
{
	tchar  relpath[MAX_PATH] = _T("");
	if( !PathRelativePathTo(relpath, iniFile.c_str(), 0, absFile.c_str(), 0) )
		_tcscpy(relpath, absFile.c_str());
	return relpath;
}

// ----------------------------------------------------------------------------
tstring path::RelPathToAbs(ctstring& absDir, ctstring& relPath)
{
	tchar* file;
	tchar  curdir[MAX_PATH], abspath[MAX_PATH] = _T("");

	GetCurrentDirectory(SIZEOF(curdir), curdir);
	SetCurrentDirectory(absDir.c_str());
	GetFullPathName(relPath.c_str(), SIZEOF(abspath), abspath, &file);
	SetCurrentDirectory(curdir);

	return abspath;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool path::Exists(ctstring& path)
{
	return Exists(path.c_str());
}

// ----------------------------------------------------------------------------
bool path::Exists(LPCTSTR path)
{
	const UINT   newmode = SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX;
	UINT         errmode = SetErrorMode(newmode);
	                       SetErrorMode(newmode | errmode);
	bool   ret = Attr(path) != 0xFFFFFFFF;
	SetErrorMode(errmode);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool path::IsApp(ctstring& path)
{
	return IsApp(path.c_str());
}

// ----------------------------------------------------------------------------
bool path::IsApp(LPCTSTR path)
{
	DWORD  type;
	return GetBinaryType(path, &type) && ((type == SCS_32BIT_BINARY) || (type == SCS_WOW_BINARY));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool path::IsDir(ctstring& path)
{
	return IsDir(path.c_str());
}

// ----------------------------------------------------------------------------
bool path::IsDir(LPCTSTR path)
{
	ulong   attrs  = Attr(path);
	return (attrs != 0xFFFFFFFF) && ((attrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
ulong path::Attr(ctstring& path)
{
	return Attr(path.c_str());
}

// ----------------------------------------------------------------------------
ulong path::Attr(LPCTSTR path)
{
	return GetFileAttributes(path);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
FILETIME path::Date(ctstring& path)
{
	return Date(path.c_str());
}

// ----------------------------------------------------------------------------
FILETIME path::Date(LPCTSTR path)
{
	FILETIME ret = { 0, 0 };

	WIN32_FILE_ATTRIBUTE_DATA wfad;

	if( GetFileAttributesEx(path, GetFileExInfoStandard, &wfad) )
		ret = wfad.ftLastWriteTime;

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int64 path::Size(ctstring& path)
{
	return Size(path.c_str());
}

// ----------------------------------------------------------------------------
int64 path::Size(LPCTSTR path)
{
	int64 ret = 0;

	WIN32_FILE_ATTRIBUTE_DATA wfad;

	if( GetFileAttributesEx(path, GetFileExInfoStandard, &wfad) &&
		(wfad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY )
	{
		ULARGE_INTEGER fsz;
		fsz.LowPart  = wfad.nFileSizeLow;
		fsz.HighPart = wfad.nFileSizeHigh;
		ret          = fsz.QuadPart;
	}

	return ret;
}

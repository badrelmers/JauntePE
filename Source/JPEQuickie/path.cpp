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
namespace path
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring AbsToRelDir(ctstring& iniFile, ctstring& absDir)
{
	tchar  relpath[MAX_PATH] = _T("");
	if( !PathRelativePathTo(relpath, iniFile.c_str(), 0, absDir.c_str(), FILE_ATTRIBUTE_DIRECTORY) )
		_tcscpy(relpath, absDir.c_str());
	return relpath;
}

// ----------------------------------------------------------------------------
tstring AbsToRelFile(ctstring& iniFile, ctstring& absFile)
{
	tchar  relpath[MAX_PATH] = _T("");
	if( !PathRelativePathTo(relpath, iniFile.c_str(), 0, absFile.c_str(), 0) )
		_tcscpy(relpath, absFile.c_str());
	return relpath;
}

// ----------------------------------------------------------------------------
tstring RelPathToAbs(ctstring& absDir, ctstring& relPath)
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
bool Exists(ctstring& path)
{
	return Exists(path.c_str());
}

// ----------------------------------------------------------------------------
bool Exists(LPCTSTR path)
{
	const UINT   newmode = SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX;
	UINT         errmode = SetErrorMode(newmode);
	                       SetErrorMode(newmode | errmode);
	bool   ret = GetFileAttributes(path) != 0xFFFFFFFF;
	SetErrorMode(errmode);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsApp(ctstring& path)
{
	return IsApp(path.c_str());
}

// ----------------------------------------------------------------------------
bool IsApp(LPCTSTR path)
{
	DWORD  type;
	return GetBinaryType(path, &type) && ((type == SCS_32BIT_BINARY) || (type == SCS_WOW_BINARY));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsDir(ctstring& path)
{
	return IsDir(path.c_str());
}

// ----------------------------------------------------------------------------
bool IsDir(LPCTSTR path)
{
	DWORD   attrs  = GetFileAttributes(path);
	return (attrs != 0xFFFFFFFF) && ((attrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int64 Size(ctstring& path)
{
	return Size(path.c_str());
}

// ----------------------------------------------------------------------------
int64 Size(LPCTSTR path)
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

}; // path namespace

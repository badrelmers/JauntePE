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
#include "string.h"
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
//	return GetBinaryType(path, &type) && ((type == SCS_32BIT_BINARY) || (type == SCS_WOW_BINARY));
/*#if defined(_WIN64)
	bool   ret = GetBinaryType(path, &type) && ((type == SCS_32BIT_BINARY) || (type == SCS_64BIT_BINARY));
#elif defined(_WIN32)
	bool   ret = GetBinaryType(path, &type) && ((type == SCS_32BIT_BINARY) || (type == SCS_WOW_BINARY));
#else
	bool   ret = false;
#endif*/
	bool ret = GetBinaryType(path, &type) && ((type == SCS_32BIT_BINARY) || (type == SCS_64BIT_BINARY));
	if( !ret )
	{
		tstring ext = string::split(path, false, false, false, true);
		ret = _tcsicmp(ext.c_str(), _T(".bat")) == 0 || _tcsicmp(ext.c_str(), _T(".cmd")) == 0;
	}

	return ret;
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
DWORD path::BinaryType(LPCTSTR path)
{
	DWORD type = SCS_UNK_BINARY;

	if( !GetBinaryType(path, &type) )
	{
		tstring pext = string::split(path, false, false, false, true);

		if( _tcsicmp(pext.c_str(), _T(".bat")) == 0 )
		{
			type = SCS_BAT_BINARY;
		}
		else
		if( _tcsicmp(pext.c_str(), _T(".cmd")) == 0 )
		{
			type = SCS_CMD_BINARY;
		}
		else
		{
			HANDLE hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);

			if( hFile && hFile != INVALID_HANDLE_VALUE )
			{
				#define stsizeof(s,m) sizeof(&(((s *)0)->m))

				IMAGE_NT_HEADERS ntHeader;
				BYTE             buffer[1024];
				DWORD            nread, addressPE;
				const DWORD      badptr   = 0xFFFFFFFF;
				const int        offsetPE = offsetof(IMAGE_DOS_HEADER, e_lfanew);
				const int        sizeofPE = stsizeof(IMAGE_DOS_HEADER, e_lfanew);
				const int        sizeofNT = sizeof(ntHeader);
				bool             ok       = true;

				if( ok ) ok = SetFilePointer(hFile, 0,          0, FILE_BEGIN)       != badptr;
				if( ok ) ok = ReadFile      (hFile, buffer,     2,        &nread, 0) == TRUE;
				if( ok ) ok = nread              == 2;
				if( ok ) ok = buffer[0]          =='M' && buffer[1] =='Z';
				if( ok ) ok = SetFilePointer(hFile, offsetPE,   0, FILE_BEGIN)       != badptr;
				if( ok ) ok = ReadFile      (hFile, &addressPE, sizeofPE, &nread, 0) == TRUE;
				if( ok ) ok = nread              == (DWORD)sizeofPE;
				if( ok ) ok = SetFilePointer(hFile, addressPE,  0, FILE_BEGIN)       != badptr;
				if( ok ) ok = ReadFile      (hFile, &ntHeader,  sizeofNT, &nread, 0) == TRUE;
				if( ok ) ok = nread              == (DWORD)sizeofNT;
				if( ok ) ok = ntHeader.Signature == IMAGE_NT_SIGNATURE;

				CloseHandle(hFile);

				if( ok )
				{
					bool dll = (ntHeader.FileHeader.Characteristics & IMAGE_FILE_DLL) == IMAGE_FILE_DLL;

					if( ntHeader.FileHeader.Machine )
					{
						switch( ntHeader.FileHeader.Machine )
						{
						case IMAGE_FILE_MACHINE_ALPHA64:
						case IMAGE_FILE_MACHINE_AMD64:
						case IMAGE_FILE_MACHINE_IA64:
							type = dll ? SCS_64BIT_BINARY_DLL : SCS_64BIT_BINARY;
							break;

						default:
							type = dll ? SCS_32BIT_BINARY_DLL : SCS_32BIT_BINARY;
							break;
						}
					}
				}
			}
		}
	}

	return type;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
FILETIME path::Date(ctstring& path, bool local)
{
	return Date(path.c_str(), local);
}

// ----------------------------------------------------------------------------
FILETIME path::Date(LPCTSTR path, bool local)
{
	FILETIME ret = { 0, 0 };

	WIN32_FILE_ATTRIBUTE_DATA wfad;

	if( GetFileAttributesEx(path, GetFileExInfoStandard, &wfad) )
	{
		ret = wfad.ftLastWriteTime;

		if( local )
		{
			FILETIME                                 lft;
			bool ok = FileTimeToLocalFileTime(&ret, &lft) == TRUE;
			ret     = ok ? lft : ret;
		}
	}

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

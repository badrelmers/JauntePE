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
#include "cabX.h"
#include "path.h"
#include "string.h"
#include "support.h"

#include <io.h>
#include <fdi.h>
#include <errno.h>
#include <fcntl.h>
#include <share.h>
#include <malloc.h>
#include <stdlib.h>
#include <sys/stat.h>

#pragma  comment(lib, "fdi")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace cabX
{
bool isvalid(LPCTSTR cab,               HFDI& hFDI, ERF& erf, FDICABINETINFO& ci);
bool isvalid(LPCBYTE data, size_t dasz, HFDI& hFDI, ERF& erf, FDICABINETINFO& ci);

tdcabCallback cabCallback = 0;

FNALLOC(alloc);
FNFREE (free);

// for cab file access
FNOPEN (dopen);
FNREAD (dread);
FNWRITE(dwrite);
FNSEEK (dseek);
FNFDINOTIFY(dnotify);
FNCLOSE(dclose);

// for cab-in-memory access
FNOPEN (mopen);
FNREAD (mread);
FNWRITE(mwrite);
FNSEEK (mseek);
FNFDINOTIFY(mnotify);
FNCLOSE(mclose);

astring     destDirA;
tstring     destDirT;
tstrings*   files;

// for cab-in-memory access
#define     MMAGIC      0x01020304
bool        mmode   =   false;
const void* mdata   =   0;
long        mdasz   =   0;
int         mhand[] = { 0, 0 }; // FDI functions only keep 2 open at a time max
long        mcpos[] = { 0, 0 };
long        mleft[] = { 0, 0 };
int         mmaxh   =   SIZEOF(mhand);

}; // namespace cabX

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool cab::IsValid(LPCTSTR cab, size_t& size, size_t& folders, size_t& files)
{
#ifdef __MINGW32__
	return false; // FDI library is not yet available for this project type
#else
	FDICABINETINFO ci;
	ERF            erf;
	HFDI           hFDI;
	bool           ret = cabX::isvalid(cab, hFDI, erf, ci);

	if( ret )
		FDIDestroy(hFDI);

	size    = ret ? ci.cbCabinet : 0;
	folders = ret ? ci.cFolders  : 0;
	files   = ret ? ci.cFiles    : 0;

	return ret;
#endif // __MINGW32__
}

// ----------------------------------------------------------------------------
bool cab::IsValid(LPCBYTE data, size_t dasz, size_t& size, size_t& folders, size_t& files)
{
#ifdef __MINGW32__
	return false; // FDI library is not yet available for this project type
#else
	static char         magic[] = { 'M', 'S', 'C', 'F' };
	static const size_t magsz   =   SIZEOF(magic);

	bool ret = dasz > magsz && memcmp(data, magic, magsz) == 0;

	if( ret )
	{
		FDICABINETINFO ci;
		ERF            erf;
		HFDI           hFDI;
		ret =          cabX::isvalid(data, dasz, hFDI, erf, ci);

		if( ret )
			FDIDestroy(hFDI);

		size    = ret ? ci.cbCabinet : 0;
		folders = ret ? ci.cFolders  : 0;
		files   = ret ? ci.cFiles    : 0;
	}

	return ret;
#endif // __MINGW32__
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool cab::ExtractToDirectory(HWND hWnd, LPCTSTR cab, LPCTSTR dir, tstrings& files, cabX::tdcabCallback cabCallback)
{
#ifdef __MINGW32__
	return false; // FDI library is not yet available for this project type
#else
	FDICABINETINFO ci;
	ERF            erf;
	HFDI           hFDI;
	tstring        dirt =  tstring(dir);
	tstring        path =  dirt + PATHSEP + cab;
	bool           ret  =  cabX::isvalid(path.c_str(), hFDI, erf, ci);

	if( ret )
	{
		astring caba      =  string::toastr(cab);
		astring dira      =  string::toastr(dir);

		cabX::cabCallback =  cabCallback;
		cabX::destDirA    =  dira + "\\";
		cabX::destDirT    =  dirt + PATHSEP;
		cabX::files       = &files;
		ret               =  FDICopy(hFDI, (char*)caba.c_str(), (char*)cabX::destDirA.c_str(), 0, cabX::dnotify, 0, (void*)hWnd) == TRUE;

		FDIDestroy(hFDI);
	}

	return ret;
#endif // __MINGW32__
}

// ----------------------------------------------------------------------------
bool cab::ExtractToDirectory(HWND hWnd, LPCBYTE data, size_t dasz, LPCTSTR dir, tstrings& files, cabX::tdcabCallback cabCallback)
{
#ifdef __MINGW32__
	return false; // FDI library is not yet available for this project type
#else
	FDICABINETINFO ci;
	ERF            erf;
	HFDI           hFDI;
	tstring        dirt   =  tstring(dir);
	bool           ret    =  cabX::isvalid(data, dasz, hFDI, erf, ci);

	if( ret )
	{
		astring dira      =  string::toastr(dir);

		cabX::cabCallback =  cabCallback;
		cabX::destDirA    =  dira + "\\";
		cabX::destDirT    =  dirt + PATHSEP;
		cabX::files       = &files;
		ret               =  FDICopy(hFDI, "dummy.cab", (char*)cabX::destDirA.c_str(), 0, cabX::mnotify, 0, (void*)hWnd) == TRUE;

		FDIDestroy(hFDI);
	}

	return ret;
#endif // __MINGW32__
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool cabX::isvalid(LPCTSTR cab, HFDI& hFDI, ERF& erf, FDICABINETINFO& ci)
{
#ifdef __MINGW32__
	return false; // FDI library is not yet available for this project type
#else
	mmode    = false;
	hFDI     = FDICreate(alloc, free, dopen, dread, dwrite, dclose, dseek, cpuUNKNOWN, &erf);
	bool ret = hFDI != 0;

	if( ret )
	{
		astring caba = string::toastr(cab);

		INT_PTR hFile  =  dopen((char*)caba.c_str(), _O_BINARY | _O_RDONLY | _O_SEQUENTIAL, 0);
		ret   = hFile != -1;

		if( ret )
			ret = FDIIsCabinet(hFDI, hFile, &ci) == TRUE;

		if( hFile != -1 )
			dclose(hFile);

		if( !ret )
			FDIDestroy(hFDI);
	}

	return ret;
#endif // __MINGW32__
}

// ----------------------------------------------------------------------------
bool cabX::isvalid(LPCBYTE data, size_t dasz, HFDI& hFDI, ERF& erf, FDICABINETINFO& ci)
{
#ifdef __MINGW32__
	return false; // FDI library is not yet available for this project type
#else
	mmode    = true;
	hFDI     = FDICreate(alloc, free, mopen, mread, mwrite, mclose, mseek, cpuUNKNOWN, &erf);
	bool ret = hFDI != 0;

	if( ret )
	{
		for( int mf = 0; mf < mmaxh; mf++ )
		{
			mhand[mf] = 0;
			mcpos[mf] = 0;
			mleft[mf] = 0;
		}

		mdata = data;
		mdasz = dasz;
		INT_PTR hFile  =  mopen("dummy.cab", _O_BINARY | _O_RDONLY | _O_SEQUENTIAL, 0);
		ret   = hFile != -1;

		if( ret )
			ret = FDIIsCabinet(hFDI, hFile, &ci) == TRUE;

		if( hFile != -1 )
			mclose(hFile);

		if( !ret )
			FDIDestroy(hFDI);
	}

	return ret;
#endif // __MINGW32__
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
FNALLOC(cabX::alloc)
{
	return ::malloc(cb);
}

// ----------------------------------------------------------------------------
FNFREE(cabX::free)
{
	::free(pv);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
FNOPEN(cabX::dopen)
{
	return ::_sopen(pszFile, oflag, _SH_DENYNO, pmode);
}

// ----------------------------------------------------------------------------
FNREAD(cabX::dread)
{
	return ::_read(hf, pv, cb);
}

// ----------------------------------------------------------------------------
FNWRITE(cabX::dwrite)
{
	return ::_write(hf, pv, cb);
}

// ----------------------------------------------------------------------------
FNCLOSE(cabX::dclose)
{
	return ::_close(hf);
}

// ----------------------------------------------------------------------------
FNSEEK(cabX::dseek)
{
	return ::_lseek(hf, dist, seektype);
}

// ----------------------------------------------------------------------------
FNFDINOTIFY(cabX::dnotify)
{
	INT_PTR ret = 0;

	switch( fdint )
	{
	case fdintCOPY_FILE:
		{
			size_t  colp        = tstring::npos;
			tstring file        = string::totstr(pfdin->psz1);
			tstring targetPathT = destDirT + file;

			if( (colp = file.find(_T(":"))) != tstring::npos )
				targetPathT     = destDirT + file.substr(0, colp) + PATHSEP + file;

			if( cabCallback && !cabCallback(true, file, targetPathT, pfdin->cb, pfdin->pv) )
			{
				ret = -1; // don't extract and quit
			}
			else
			{
				tstring targetDir   = string::split (targetPathT, true, true, false, false);
				astring targetPathA = string::toastr(targetPathT);

				main::CreateDirHierarchy(targetDir.c_str());

				if( path::Exists(targetDir) )
					ret = dopen((char*)targetPathA.c_str(), _O_BINARY | _O_CREAT | _O_WRONLY | _O_SEQUENTIAL, _S_IREAD | _S_IWRITE);
			}
		}
		break;

	case fdintCLOSE_FILE_INFO:
		{
			dclose(pfdin->hf);

			size_t  colp        = tstring::npos;
			tstring file        = string::totstr(pfdin->psz1);
			tstring targetPathT = destDirT + file;

			if( (colp = file.find(_T(":"))) != tstring::npos )
				targetPathT     = destDirT + file.substr(0, colp) + PATHSEP + file;

			HANDLE  hFile       = CreateFile(targetPathT.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

			if( hFile != INVALID_HANDLE_VALUE )
			{
				FILETIME dt;

				if( DosDateTimeToFileTime(pfdin->date, pfdin->time, &dt) )
				{
					FILETIME lft;

					if( LocalFileTimeToFileTime(&dt, &lft) )
						SetFileTime(hFile, &lft, &lft, &lft);
				}

				files->push_back(file);

				CloseHandle(hFile);
			}

			DWORD attrs = 0;

			if( (pfdin->attribs & _A_RDONLY) == _A_RDONLY ) attrs |= FILE_ATTRIBUTE_READONLY;
			if( (pfdin->attribs & _A_SYSTEM) == _A_SYSTEM ) attrs |= FILE_ATTRIBUTE_SYSTEM;
			if( (pfdin->attribs & _A_HIDDEN) == _A_HIDDEN ) attrs |= FILE_ATTRIBUTE_HIDDEN;
			if( (pfdin->attribs & _A_ARCH)   == _A_ARCH )   attrs |= FILE_ATTRIBUTE_ARCHIVE;

			SetFileAttributes(targetPathT.c_str(), attrs);

			if( cabCallback && !cabCallback(false, file, targetPathT, pfdin->cb, pfdin->pv) )
			{
				ret = -1; // quit
			}
			else
				ret =  TRUE;
		}
		break;

	case fdintNEXT_CABINET:
		{
			ret = pfdin->fdie == FDIERROR_WRONG_CABINET ? -1 : 0;
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
FNOPEN(cabX::mopen)
{
	if( (oflag & _O_CREAT) == _O_CREAT )
		return dopen(pszFile, oflag, pmode); // extracts go from memory to disk

	int  mf = 0;
	for( ; mf < mmaxh; mf++ )
	{
		if( mhand[mf] == 0 )
			break;
	}

	if( mf >= mmaxh )
	{
		errno = EMFILE;
		return -1;
	}

	mhand[mf] = MMAGIC + mf;
	mcpos[mf] = 0;
	mleft[mf] = mdasz;

	return mhand[mf];
}

// ----------------------------------------------------------------------------
FNREAD(cabX::mread)
{
	if( hf <   MMAGIC )
		return dread(hf, pv, cb);

	int  mf    = hf - MMAGIC;
	bool done  = mleft[mf] < 1;
	long used  = done  ? mleft[mf] : (cb < (UINT)mleft[mf] ? cb : mleft[mf]);

	if( used )
		memcpy(pv, (const unsigned char*)mdata+mcpos[mf], used);

	mcpos[mf] += used;
	mleft[mf] -= used;

	return used;
}

// ----------------------------------------------------------------------------
FNWRITE(cabX::mwrite)
{
	if( hf <   MMAGIC )
		return dwrite(hf, pv, cb);

	return cb;
}

// ----------------------------------------------------------------------------
FNCLOSE(cabX::mclose)
{
	if( hf <   MMAGIC )
		return dclose(hf);

	int mf = hf - MMAGIC;

	mhand[mf] = 0;
	mcpos[mf] = 0;
	mleft[mf] = 0;

	return 0;
}

// ----------------------------------------------------------------------------
FNSEEK(cabX::mseek)
{
	if( hf <   MMAGIC )
		return dseek(hf, dist, seektype);

	int mf = hf - MMAGIC;

	switch( seektype )
	{
	case SEEK_SET:  mcpos[mf]  = dist;         break;
	case SEEK_CUR:  mcpos[mf] += dist;         break;
	case SEEK_END:  mcpos[mf]  = mdasz + dist; break;
	default:        return -1;
	}

	mleft[mf] = mdasz - mcpos[mf];

	return mcpos[mf];
}

// ----------------------------------------------------------------------------
FNFDINOTIFY(cabX::mnotify)
{
	return dnotify(fdint, pfdin);
}

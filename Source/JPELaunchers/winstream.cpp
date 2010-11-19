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
#pragma  comment(lib, "ole32")

#include "winstream.h"
#include <stdio.h>
#include <io.h>

#include <zlib.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
winstream::winstream()
{
//	m_hMem = NULL;
	m_pSTR = NULL;
}

// ----------------------------------------------------------------------------
winstream::~winstream()
{
	Close(false);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
winstream* winstream::Open(LPCTSTR path, LPCTSTR mode, long maxsize)
{
	winstream* pStream = NULL;

	if( path && *path )
	{
		FILE* f = _tfopen(path, mode);

		if( f )
		{
			IStream* pSTR;
			long     flen   = _filelength(_fileno(f));
			long     size   = max(maxsize, flen);
			HGLOBAL  hMem   = GlobalAlloc(GMEM_MOVEABLE, size);
			LPVOID   pData  = GlobalLock (hMem);
			int      ret1   = fread(pData, 1, flen, f);
			int      ret2   = fclose(f);
			BOOL     okay1  = GlobalUnlock(hMem);
			HRESULT  res1   = CreateStreamOnHGlobal(hMem, TRUE, &pSTR);
			pStream         = new winstream();
//			pStream->m_hMem = hMem;
			pStream->m_pSTR = pSTR;
		}
	}

	return pStream;
}
/*
// ----------------------------------------------------------------------------
winstream* winstream::OpenZ(LPCTSTR path, LPCTSTR mode, long maxsize)
{
	winstream* pStream = NULL;

	if( path && *path )
	{
		FILE* f = _tfopen(path, mode);

		if( f )
		{
			IStream* pSTR;
			long     flen   = _filelength(fileno(f));
			long     size   = max(maxsize, flen);

			char     headr[8];
			uLong    dLen   = 0;
			int      ret1   = fread(headr, 8, 1, f);
			int      ret2   = fread(&dLen, 4, 1, f);
			flen            = flen - 8 - 4;
			size            = max(size, dLen);

			HGLOBAL  hMem   = GlobalAlloc(GMEM_MOVEABLE, size);
			LPVOID   pData  = GlobalLock (hMem);
			int      nRead  = fread(pData, 1, flen, f);

			BYTE*    pDest  = new BYTE[dLen];
			int      ret3   = uncompress(pDest, &dLen, (BYTE*)pData, flen);
			memcpy(pData, pDest, dLen);
			delete [] pDest;

			int      ret4   = fclose(f);
			BOOL     okay1  = GlobalUnlock(hMem);
			HRESULT  res1   = CreateStreamOnHGlobal(hMem, FALSE, &pSTR);
			pStream         = new winstream();
			pStream->m_hMem = hMem;
			pStream->m_pSTR = pSTR;
		}
	}

	return pStream;
}*/

// ----------------------------------------------------------------------------
void winstream::Close(bool _delete)
{
	if( m_pSTR )
		m_pSTR->Release();

//	if( m_hMem )
//		GlobalFree(m_hMem);

//	m_hMem = NULL;
	m_pSTR = NULL;

	if( _delete )
		delete this;
}

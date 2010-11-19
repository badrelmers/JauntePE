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
#pragma  comment(lib, "comctl32")
#pragma  comment(lib, "zlibmt")

#include "imageList.h"
#include "winstream.h"
#include <zlib.h>

#define FILEHDR "ILICONS"
#define ULINT    ULARGE_INTEGER

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
imageList::imageList()
{
	hImgLst = NULL;
}

// ----------------------------------------------------------------------------
imageList::~imageList()
{
	Delete();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool imageList::Create(int w, int h)
{
	Delete();
	hImgLst = ImageList_Create(w, h, ILC_COLOR32 | ILC_MASK, 0, 1);
	return hImgLst != NULL;
}

// ----------------------------------------------------------------------------
void imageList::Delete()
{
	if( hImgLst )
		ImageList_Destroy(hImgLst);

	hImgLst = NULL;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool imageList::Load(LPCTSTR path)
{
	winstream* pIS = winstream::Open(path, _T("rb"), 0);

	if( pIS )
	{
		HGLOBAL hMem  = NULL;
		HRESULT res1  = GetHGlobalFromStream(pIS->Interface(), &hMem);
		DWORD   size  = GlobalSize(hMem);
		LPVOID  pData = GlobalLock(hMem);
		LPCSTR  headr = (LPCSTR)pData;

		if( size > 12 && strncmp(headr, FILEHDR, 8) == 0 )
		{
			ULINT   uLen;
			uLong   dLen  = *((uLong*)((BYTE*)pData+8));
			uLen.QuadPart = dLen;
			BYTE*   pDest = new BYTE[dLen];
			int     ret1  = uncompress(pDest, &dLen, (BYTE*)pData+8+4, size-8-4);
			BOOL    okay1 = GlobalUnlock(hMem);
			HRESULT res2  = pIS->Interface()->SetSize(uLen);
			HRESULT res3  = GetHGlobalFromStream(pIS->Interface(), &hMem);
			LPVOID  pData = GlobalLock(hMem);
			memcpy (pData,  pDest, dLen);
			hImgLst = ImageList_Read(pIS->Interface());
			delete [] pDest;
		}

		BOOL okay2 = GlobalUnlock(hMem);
		pIS->Close(true);
	}

	return hImgLst != NULL;
}

// ----------------------------------------------------------------------------
void imageList::Unload(LPCTSTR path)
{
	winstream* pIS = winstream::Open(path, _T("wb"), 0);

	if( pIS )
	{
		bool okay = ImageList_Write(hImgLst, pIS->Interface()) == TRUE;

		if( okay )
		{
			HGLOBAL hMem  = NULL;
			HRESULT res1  = GetHGlobalFromStream(pIS->Interface(), &hMem);
			DWORD   size  = GlobalSize(hMem);
			LPVOID  pData = GlobalLock(hMem);
			uLong   dLen  = compressBound(size);
			BYTE*   pDest = new BYTE[dLen];
//			int     ret1  = compress (pDest, &dLen, (BYTE*)pData, size);
			int     ret1  = compress2(pDest, &dLen, (BYTE*)pData, size, 9);
			FILE*   f     = _tfopen(path, _T("wb"));
			LPCSTR  headr = FILEHDR;
			int     ret2  = fwrite(headr, 8,    1, f);
			int     ret3  = fwrite(&size, 4,    1, f);
			int     ret4  = fwrite(pDest, dLen, 1, f);
			int     ret5  = fclose(f);
			BOOL    okay1 = GlobalUnlock(hMem);

			delete [] pDest;
		}

		pIS->Close(true);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HICON imageList::Icon(int i) const
{
	return ImageList_GetIcon(hImgLst, i, ILD_NORMAL);
}

// ----------------------------------------------------------------------------
int imageList::IconSize() const
{
	int w, h;
	ImageList_GetIconSize(hImgLst, &w, &h);
	return w;
}

// ----------------------------------------------------------------------------
void imageList::Remove(int i)
{
	ImageList_Remove(hImgLst, i);
}

// ----------------------------------------------------------------------------
void imageList::RemoveAll()
{
	ImageList_Remove(hImgLst, -1);
}

// ----------------------------------------------------------------------------
int imageList::Append(HICON hIcon)
{
	return ImageList_ReplaceIcon(hImgLst, -1, hIcon);
}

// ----------------------------------------------------------------------------
int imageList::Replace(int i, HICON hIcon) const
{
	return ImageList_ReplaceIcon(hImgLst, i, hIcon);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void imageDrag::Begin(HWND hWnd, const imageList& il, int icon, int x, int y)
{
	int    w     = il.IconSize();
	HICON  hIcon = il.Icon(icon);
	DWORD  pos   = GetMessagePos();
	POINTS ps    = MAKEPOINTS(pos);
	POINT  cp    = { ps.x, ps.y };
	POINT  ip    = { x,    y    };

	Create(w, w);
	Append(hIcon);
	DestroyIcon(hIcon);
	ClientToScreen(hWnd, &ip);

	dragging = ImageList_BeginDrag(hIL(), 0, cp.x-ip.x, cp.y-ip.y) == TRUE;

	if( dragging )
	{
		ImageList_DragEnter(NULL, cp.x, cp.y);
		SetCapture(hWnd);
	}
}

// ----------------------------------------------------------------------------
void imageDrag::End()
{
	if( dragging )
	{
		dragging = false;
		ImageList_EndDrag();
		ImageList_DragLeave(NULL);
		ReleaseCapture();
		Delete();
	}
}

// ----------------------------------------------------------------------------
void imageDrag::Move (int x, int y) const
{
	if( dragging )
	{
		if( x == 65535 || y == 65535 )
		{
			DWORD  pos = GetMessagePos();
			POINTS ps  = MAKEPOINTS(pos);
			if( x == 65535 ) x = ps.x;
			if( y == 65535 ) y = ps.y;
		}

		ImageList_DragMove(x, y);
	}
}

// ----------------------------------------------------------------------------
void imageDrag::Show(bool show) const
{
	ImageList_DragShowNolock(show ? TRUE : FALSE);
}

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
#include "graphics.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HICON gfx::LoadIcon(LPCTSTR path, bool dib, int size)
{
	return (HICON)LoadImage(NULL, path, IMAGE_ICON, size, size, LR_LOADFROMFILE | (dib ? LR_CREATEDIBSECTION : LR_DEFAULTCOLOR));
}

// ----------------------------------------------------------------------------
HICON gfx::LoadIcon(HMODULE hModule, UINT resID, bool dib, int size)
{
	return (HICON)LoadImage(hModule, MAKEINTRESOURCE(resID), IMAGE_ICON, size, size, dib ? LR_CREATEDIBSECTION : LR_DEFAULTCOLOR);
}

// ----------------------------------------------------------------------------
HICON gfx::LoadIcon(HMODULE hModule, UINT rgbID, UINT alfID, int bkgndColorIndex)
{
	COLORREF rgbbg = GetSysColor(bkgndColorIndex);
	return LoadIcon(hModule, rgbID, alfID, rgbbg);
}

// ----------------------------------------------------------------------------
HICON gfx::LoadIcon(HMODULE hModule, UINT rgbID, UINT alfID, COLORREF rgbbg)
{
	HBITMAP hRGB = (HBITMAP)LoadImage(hModule, MAKEINTRESOURCE(rgbID), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
	HBITMAP hAlf = (HBITMAP)LoadImage(hModule, MAKEINTRESOURCE(alfID), IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR | LR_CREATEDIBSECTION);
	HICON   hIco =  NULL;

	if( hRGB && hAlf )
	{
		BITMAP   bmRGB, bmAlf;
		GetObject(hRGB, sizeof(bmRGB), &bmRGB);
		GetObject(hAlf, sizeof(bmAlf), &bmAlf);

		if( bmRGB.bmWidth     ==       bmAlf.bmWidth          &&
			bmRGB.bmHeight    ==       bmAlf.bmHeight         &&
			bmRGB.bmBitsPixel == 24 && bmAlf.bmBitsPixel == 8 &&
			bmRGB.bmPlanes    == 1  && bmAlf.bmPlanes    == 1 &&
			bmRGB.bmBits            && bmAlf.bmBits )
		{
			ICONINFO   ii;
			VOID*      pBits = NULL;
			int        bw    = bmRGB.bmWidth;
			int        bh    = bmRGB.bmHeight;
			UINT       redbg = (UINT)GetRValue(rgbbg);
			UINT       grnbg = (UINT)GetGValue(rgbbg);
			UINT       blubg = (UINT)GetBValue(rgbbg);
			BITMAPINFO bmi   = { sizeof(BITMAPINFOHEADER), bw, bh, 1, 24, BI_RGB, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

			ii.hbmColor = CreateDIBSection(NULL, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
			ii.hbmMask  = CreateBitmap(bw, bh, 1, 1, NULL);
			ii.fIcon    = TRUE;
			ii.xHotspot = 0;
			ii.yHotspot = 0;

			if( ii.hbmColor && ii.hbmMask )
			{
				BITMAP    bmCol;
				GetObject(ii.hbmColor, sizeof(bmCol), &bmCol);

				if( bmCol.bmBits )
				{
					UINT   o24,   alf;
					BYTE* pRGB = (BYTE*)bmRGB.bmBits - bmRGB.bmWidthBytes;
					BYTE* pAlf = (BYTE*)bmAlf.bmBits - bmAlf.bmWidthBytes;
					BYTE* pCol = (BYTE*)bmCol.bmBits - bmCol.bmWidthBytes;

					for( int y = 0; y < bh; y++ )
					{
						pRGB += bmRGB.bmWidthBytes;
						pAlf += bmAlf.bmWidthBytes;
						pCol += bmCol.bmWidthBytes;
						o24   = 0;

						for( int x = 0; x < bw; x++ )
						{
							alf  = (UINT)pAlf[x];
							pCol[o24+0] = (BYTE)((UINT)pRGB[o24+0]*alf/255) + (BYTE)(blubg*(255-alf)/255);
							pCol[o24+1] = (BYTE)((UINT)pRGB[o24+1]*alf/255) + (BYTE)(grnbg*(255-alf)/255);
							pCol[o24+2] = (BYTE)((UINT)pRGB[o24+2]*alf/255) + (BYTE)(redbg*(255-alf)/255);
							o24 += 3;
						}
					}

					HDC      hDC    = CreateCompatibleDC(NULL);
					HGDIOBJ  hDCBmp = SelectObject(hDC, ii.hbmMask);
					BitBlt  (hDC, 0, 0, bw, bh, NULL, 0, 0, BLACKNESS);
					SelectObject(hDC, hDCBmp);
					DeleteDC(hDC);

					hIco = CreateIconIndirect(&ii);
				}
			}

			if( ii.hbmColor ) DeleteObject(ii.hbmColor);
			if( ii.hbmMask )  DeleteObject(ii.hbmMask);
		}
	}

	if( hRGB ) DeleteObject(hRGB);
	if( hAlf ) DeleteObject(hAlf);

	return hIco;
}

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
#include "gdiPlus.h"
#include "winstream.h"

//#pragma comment(lib,    "gdiplus")
//#pragma comment(lib,    "delayimp")
//#pragma comment(linker, "/DELAYLOAD:gdiplus.dll")

ULONG_PTR gdiPlus::token;

// ----------------------------------------------------------------------------
void gdiPlus::Init()
{
	GdiplusStartupInput  si;
	GdiplusStartupOutput so;
	si.SuppressBackgroundThread = TRUE;
	GdiplusStartup(&token, &si, &so);
}

// ----------------------------------------------------------------------------
void gdiPlus::Stop()
{
	GdiplusShutdown(token);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
Bitmap* gdiPlus::ImageLoad(LPCTSTR file, HINSTANCE hInstance)
{
	Bitmap* clone  = NULL;
	winstream* str = winstream::Open(file);

	if( str )
	{
		Bitmap* bitmap = new Bitmap(str->Interface());

		if( bitmap->GetLastStatus() == Ok )
		{
			if( bitmap->GetPixelFormat() == PixelFormat32bppPARGB )
			{
				clone = bitmap;
			}
			else
			{
				clone = bitmap->Clone(0, 0, bitmap->GetWidth(), bitmap->GetHeight(), PixelFormat32bppPARGB);
			}
		}

		if( clone != bitmap ) delete bitmap;

		str->Close(true);
	}

	return clone;
}

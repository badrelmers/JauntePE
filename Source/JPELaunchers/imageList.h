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
#ifndef _imageList_h_
#define _imageList_h_

#include "frameWork.h"
#include <shlobj.h>

class imageList
{
public:
	 imageList();
	~imageList();

	bool  Create(int w, int h);
	void  Delete();

	bool  Load  (LPCTSTR path);
	void  Unload(LPCTSTR path);

	int   Append(HICON hIcon);
	int   Replace(int i, HICON hIcon) const;
	void  Remove(int i);
	void  RemoveAll();

	HICON Icon(int i) const;
	int   IconSize()  const;

	HIMAGELIST hIL() { return hImgLst; };

private:
	HIMAGELIST hImgLst;
};

class imageDrag : public imageList
{
public:
	imageDrag() { dragging = false; };

	void Begin(HWND hWnd, const imageList& il, int icon, int x, int y);
	void End  ();
	void Move (int x=65535, int y=65535) const;
	void Show (bool show) const;

	bool Dragging() { return dragging; };

private:
	bool dragging;
};

#endif

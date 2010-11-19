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
#ifndef _profile_h_
#define _profile_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class profile
{
public:
	 profile() { buffered = changed = false; };

	 profile(ctstring& path, bool bufIt) { Init(path, bufIt); };
	~profile() { Exit(); };

	void    Init(ctstring& path, bool bufIt);
	void    Exit();

	int     Get(ctstring& sect, ctstring& key, int       def);
	UINT    Get(ctstring& sect, ctstring& key, UINT      def);
	bool    Get(ctstring& sect, ctstring& key, bool      def);
	tstring Get(ctstring& sect, ctstring& key, ctstring& def);
	tstring Get(ctstring& sect);
	tstring Get();

	void    Set(ctstring& sect, ctstring& key, int       val);
	void    Set(ctstring& sect, ctstring& key, UINT      val);
	void    Set(ctstring& sect, ctstring& key, bool      val);
	void    Set(ctstring& sect, ctstring& key, ctstring& val);
	void    Set(ctstring& sect, ctstring& key);
	void    Set(ctstring& sect);

	bool    Changed()              { return     changed; };
	void    Changed(bool _changed) { changed = _changed; };

	tstring Path()               { return profpath; };
	void    Path(ctstring& path) { profpath = path; };

private:
	tstring profpath;

private:
	tstring   Get(LPCTSTR sect, LPCTSTR key, LPCTSTR def);
	void      Set(LPCTSTR sect, LPCTSTR key, LPCTSTR val);

	void      BufRead ();
	void      BufWrite();
	tstringIt BufLine (LPCTSTR sect, LPCTSTR key, bool& noSect, bool& noKey);

	bool      buffered;
	bool      changed;
	tstrings  lines;
};

#endif

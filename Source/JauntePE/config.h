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
#ifndef _config_h_
#define _config_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef stdmap<tstring, tstring>             keyvals;
typedef stdmap<tstring, tstring>::iterator   keyvalIt;
typedef stdmap<tstring, tstring>::value_type keyvalVT;

struct sectVal
{
	tstring key;
	tstring val;

	bool operator ==(const sectVal& p) const
	{
		return _tcsicmp(key.c_str(), p.key.c_str()) == 0;
	}
};

typedef array<sectVal>                  sectVals;
typedef array<sectVal>::iterator        sectValIt;
typedef array<sectVal>::const_iterator csectValIt;

struct sectData
{
	tstring  sect;
	sectVals data;

	bool operator ==(const sectData& p) const
	{
		return _tcsicmp(sect.c_str(), p.sect.c_str()) == 0;
	}
};

typedef array<sectData>                  iniData;
typedef array<sectData>::iterator        iniDataIt;
typedef array<sectData>::const_iterator ciniDataIt;

enum jkvType
{
	jkvBool = 0,
	jkvByte,
	jkvColor,
	jkvDword,
	jkvInt64,
	jkvTStr,
};

struct jpeKeyVal
{
	jkvType typ;
	LPCTSTR str;
	void*   val;
};

#endif

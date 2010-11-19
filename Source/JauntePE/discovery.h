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
#ifndef _discovery_h_
#define _discovery_h_

#include "frameWork.h"
#include "config.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace discovery
{

// ----------------------------------------------------------------------------
struct run
{
	DWORD   job;
	DWORD   pid;
	BYTE    stat;
	DWORD   load;
	DWORD   init;
	DWORD   start;
	DWORD   stop;
	tstring apppth;
	tstring dscini;
	tstring logini;
};

typedef array<run>                  job;
typedef array<run>::iterator        runIt;
typedef array<run>::const_iterator crunIt;

struct capture
{
	BYTE    type;   // 0=registry, 1=file system, 2=create process
	BYTE    action; // 0=create,   1=access,      2=modify, 3=delete
	bool    redir;  // true if was subsequently redirected
	tstring path;   // the object's path as passed (could be relative, wildcard, ...)
	tstring full;   // the full path of object's path as passed (filesystem only)
	tstring func;   // the api function called
	tstring call;   // the module that called the api function

	BYTE    valtyp; // value type (registry only)
	tstring valnam; // value name, if any - empty if key    (registry only)
	tstring valbef; // value before modify was made, if any (registry only)
	tstring valaft; // value after  modify was made, if any (registry only)

	int     folder;  // special folder # matched to, otherwise -1
	bool    include; // true  if user wants to explicitly include it
	                 // false if user wants to explicitly exclude it

	capture operator =(const capture& p) const
	{
		capture c;
		c.type    = p.type;
		c.action  = p.action;
		c.redir   = p.redir;
		c.path    = p.path;
		c.full    = p.full;
		c.func    = p.func;
		c.call    = p.call;
		c.valtyp  = p.valtyp;
		c.valnam  = p.valnam;
		c.valbef  = p.valbef;
		c.valaft  = p.valaft;
		c.folder  = p.folder;
		c.include = p.include;
		return  c;
	}

	bool operator ==(const capture& p) const
	{
		return  type   == p.type   &&
				action == p.action &&
			   (_tcsicmp(call.c_str(),   p.call.c_str())   == 0) &&
			   (_tcsicmp(func.c_str(),   p.func.c_str())   == 0) &&
			   (_tcsicmp(path.c_str(),   p.path.c_str())   == 0) &&
			   (_tcsicmp(valnam.c_str(), p.valnam.c_str()) == 0);
	}

	bool operator <(const capture& p) const
	{
		if( type   < p.type )   return true;
		if( type   > p.type )   return false;
		if( action < p.action ) return true;
		if( action > p.action ) return false;
		int ret;
		if( ret = _tcsicmp(call.c_str(),   p.call.c_str()) )   return ret < 0;
		if( ret = _tcsicmp(func.c_str(),   p.func.c_str()) )   return ret < 0;
		if( ret = _tcsicmp(path.c_str(),   p.path.c_str()) )   return ret < 0;
		if( ret = _tcsicmp(valnam.c_str(), p.valnam.c_str()) ) return ret < 0;
		return false;
	}

	void reset()
	{
		path    = full   = func   = call = _T("");
		type    = 0;
		action  = 1;
		redir   = false;
		valtyp  = 0;
		valnam  = valbef = valaft = _T("");
		folder  = -1;
		include = false;
	}
};

typedef array<capture>                  captures;
typedef array<capture>::iterator        captureIt;
typedef array<capture>::const_iterator ccaptureIt;

// ----------------------------------------------------------------------------
bool JobResults    (ctstring& qwikdir, LPCTSTR appname, job& runs, bool getExtra);
bool CheckDiscovery(ctstring& qwikdir, LPCTSTR appname, ctstrings& regexcs, ctstrings& wfsexcs, iniData& discv, captures& probs, bool exctemp);

}; // namespace discovery

#endif

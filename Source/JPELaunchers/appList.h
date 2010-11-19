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
#ifndef _appList_h_
#define _appList_h_

#include "frameWork.h"
#include "imageList.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct appOpts
{
	bool redMisc;  // redirect miscellaneous (inject child processes)
	bool redMSI;   // redirect MSI (stop MS Installer installs)
	bool redReg;   // redirect registry
	bool redFS;    // redirect file system
	bool appReg;   // app-specific registry
	bool appFS;    // app-specific file system
	BYTE memReg;   // in-memory registry (0=no, 1=partial, 2=full-text-write, 3=full-binary-write, 4=full-text-no write, 5=full-binary-no write)
	bool filReg;   // fill in registry hierarchy parentage
	bool runScr;   // run screensaver instead of opening its settings
	bool exeDir;   // run with executable's directory as the current directory
//	bool defCLE;   // use as default for command line execution
};

// ----------------------------------------------------------------------------
struct listApp
{
	tstring  name;       //
	tstring  path;       //
	tstring  parms;      //
	tstring  workdir;    //
	tstring  dllpaths;   //
	tstring  volume;     //
	tstring  serialno;   //
	tstring  plugins;    //
	appOpts  options;    //
	bool     noplugins;  //
	bool     logrun;     //
	bool     pipeonly;   // only used passed pipe data - ignore runtime ini data
	bool     injectonly; //
	bool     regMerge;   //
	bool     regIgnDel;  //
	bool     excAppDir;  //
	bool     wfsMerge;   //
	bool     stopMRU;    //
	bool     fakedrvs;   //
	bool     panelpin;   //
	int      groupIn;    //
	int      groupID;    //
	int      icon;       //

	int  SortID() { return sortID; };
	void SortID(int _sortID) { sortID = _sortID; };

private:
	int sortID; // arbitrary value used to sort other classes objects
};

#define clistApp             const listApp

typedef array<listApp>             listApps;
typedef array<listApp>::iterator   listAppIt;
typedef array<listApp>::citerator clistAppIt;

// ----------------------------------------------------------------------------
class appList : public array<listApp>
{
public:
	appList() { changed = false; ilread = true; };

	void        Load(LPCTSTR appName);
	void        Unload(LPCTSTR appName);

	int         Add(listApp& la, bool save=true, bool sortIt=true);
	void        Delete(int i, int group, bool inList);

	int         FindSort(int     sort, int group) const;
	int         FindName(LPCTSTR name, int group) const;
	int         FindPath(LPCTSTR path, int group) const;

	int         GetGrID(int i, int group) const;
	int         GetGrIn(       int group) const;
	tstring     GetName(int i, int group) const;
	tstring     GetPath(int i, int group) const;
	tstring     GetPath(int i, int group, tstring& vol, tstring& ser) const;
	int         GetSort(int i, int group) const;

	listAppIt   GetInfo(int i, int group,               bool usepin);
	bool        GetInfo(int i, int group,  listApp& la, bool usepin) const;
	int         SetInfo(int i, int group, clistApp& la, bool usepin, bool save, bool sortIt);

	int         SetIcon(LPCTSTR icoPath, int i, LPCTSTR vol, LPCTSTR ser);

	bool        Changed()              { return changed; };
	imageList*  AppIL(int i)           { return i == 0 || i == 1 ? &appIcons[i] : NULL; };

	void        RefreshIcons(LPCTSTR appName);

	static tstring  FindDriveLetter(LPCTSTR  path, LPCTSTR volp, LPCTSTR serp);
	static tstring& FindDriveLetter(tstring& path, LPCTSTR volp, LPCTSTR serp);

private:
	static bool listAppGreater(clistApp& s1, clistApp& s2);

	void        LoadIcons(LPCTSTR appName);
	void        UnloadIcons(LPCTSTR appName);
	imageList   appIcons[2]; // small, large

	bool        changed;
	bool        ilread;
};

#endif

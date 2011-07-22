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
#pragma  comment(lib, "shell32")

#include "appList.h"
#include "settings.h"
#include "system.h"
#include "string.h"

#define  DELIM   _T(";")
#define  EQUAL   _T("=")

static   LPCTSTR skeys[] =
{
	_T("Params"),
	_T("WorkDir"),
	_T("DLLPaths"),
	_T("Volume"),
	_T("SerialNo"),
	_T("Plugins")
};
static   LPCTSTR bkeys[] =
{
	_T("RedirMisc"),
	_T("RedirMSI"),
	_T("RedirRegistry"),
	_T("RedirFilesystem"),
	_T("AppRegistry"),
	_T("AppFilesystem"),
	_T("FillRegistry"),
	_T("RunScr"),
	_T("UseExeDir"),
//	_T("UseAsDefCLE"),
	_T("LogRun"),
	_T("PipeOnly"),
	_T("InjectOnly"),
	_T("RegMerge"),
	_T("RegIgnDel"),
	_T("ExcludeAppDir"),
	_T("StopMRU"),
	_T("FakeDrives")
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void appList::Load(LPCTSTR appName)
{
	listApp  la;
	tstrings lapps;
	tstring  ssct, sect, key, path;
	tstring* svals[] =
	{
		&la.parms,
		&la.workdir,
        &la.dllpaths,
		&la.volume,
		&la.serialno,
        &la.plugins
	};
	bool*    bvals[] =
	{
		&la.options.redMisc,
		&la.options.redMSI,
		&la.options.redReg,
		&la.options.redFS,
		&la.options.appReg,
		&la.options.appFS,
		&la.options.filReg,
		&la.options.runScr,
		&la.options.exeDir,
		//&la.options.defCLE,
		&la.logrun,
		&la.pipeonly,
		&la.injectonly,
		&la.regMerge,
		&la.regIgnDel,
		&la.excAppDir,
		&la.wfsMerge,
		&la.stopMRU,
		&la.fakedrvs
	};
	bool     bdefs[] =
	{
		true,
		true,
		settings::gUseReg,
		settings::gUseFS,
		settings::gAppReg,
		settings::gAppFS,
		settings::gFilReg,
		settings::gRunScr,
		settings::gExeDir,
		//false,
		false,
		false,
		false,
		false,
		false,
		false,
		false,
		false
	};

	tstring sects = settings::Get();
	size_t  begc  = 0, endc, eql;

	while( (endc = sects.find(DELIM, begc)) != tstring::npos )
	{
		ssct = sects.substr(begc, endc-begc);
		begc = endc + 1;

		if( (eql = ssct.find(EQUAL)) == tstring::npos ) continue;

		lapps.push_back(ssct);
	}

	int  icon = 0;
	for( tstringIt it = lapps.begin(); it != lapps.end(); ++it )
	{
		if( (eql = it->find(EQUAL)) == tstring::npos ) continue;

		sect     = *it;
		la.name  = it->substr(0, eql);
		la.path  = it->substr(eql+1);

		size_t   k;
		ctstring sdef = _T("");

		for( k = 0; k < SIZEOF(skeys); k++ )
			*svals[k] = settings::Get(sect, skeys[k], sdef);

		la.options.memReg = settings::Get(sect, _T("MemRegistry"), settings::gMemReg);

		for( k = 0; k < SIZEOF(bkeys); k++ )
			*bvals[k] = settings::Get(sect, bkeys[k], bdefs[k]);

		la.noplugins  = settings::Get(sect, _T("NoPlugins"),   false);
		la.panelpin   = settings::Get(sect, _T("PanelPinned"), false);

		la.groupIn    = settings::Get(sect, _T("GroupIn"), 0);
		la.groupID    = settings::Get(sect, _T("GroupID"), 0);

		la.icon       = icon;
		icon++;

		if( la.groupID )
		{
			la.options.redMisc = la.options.redMSI = la.options.redReg =
			la.options.redFS   = la.options.appReg = la.options.appFS  =
			la.options.memReg  = la.options.runScr = la.options.exeDir = false;
			la.options.filReg  = false;
//			la.options.defCLE  = false;
		}

		Add(la, false, false);
	}

	LoadIcons(appName); // before sorting to they're sort-order independent

	std::sort(begin(), end(), listAppGreater);

	changed = false;
}

// ----------------------------------------------------------------------------
void appList::Unload(LPCTSTR appName)
{
	UnloadIcons(appName);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static LPCTSTR tIL[] = { _T("_smallicos"), _T("_largeicos") };

// ----------------------------------------------------------------------------
void appList::LoadIcons(LPCTSTR appName)
{
	ilread = true;

	for( size_t il = 0; il < SIZEOF(tIL); il++ )
	{
		tstring pth = settings::IniDir() + _T("\\Data\\") + tstring(appName) + tIL[il] + _T(".ils");

		if( appIcons[il].Load(pth.c_str()) == false )
		{
			int w  = GetSystemMetrics(il == 0 ? SM_CXSMICON : SM_CXICON);
			appIcons[il].Create(w, w);
			ilread = false;
		}
	}

	if( !ilread )
	{
		appIcons[0].RemoveAll();
		appIcons[1].RemoveAll();

		for( listAppIt aIt = begin(); aIt != end(); ++aIt )
		{
			SetIcon(aIt->groupID > 0 ? 	_T(".\\Data\\group.ico") : aIt->path.c_str(),
					-1, aIt->volume.c_str(), aIt->serialno.c_str());
		}
	}
}

// ----------------------------------------------------------------------------
void appList::UnloadIcons(LPCTSTR appName)
{
	for( size_t il = 0; il < SIZEOF(tIL); il++ )
	{
		tstring pth = settings::IniDir() + _T("\\Data\\") + tstring(appName) + tIL[il] + _T(".ils");

		if( Changed() || !system::PathExists(pth) || !ilread )
		{
			appIcons[il].Unload(pth.c_str());
		}

		appIcons[il].Delete();
	}
}

// ----------------------------------------------------------------------------
void appList::RefreshIcons(LPCTSTR appName)
{
	for( size_t il = 0; il < SIZEOF(tIL); il++ )
	{
		tstring pth = settings::IniDir() + _T("\\Data\\") + tstring(appName) + tIL[il] + _T(".ils");
		DeleteFile(pth.c_str());
	}

	for( listAppIt aIt = begin(); aIt != end(); ++aIt )
	{
		SetIcon(aIt->groupID > 0 ? 	_T(".\\Data\\group.ico") : aIt->path.c_str(),
				aIt->icon, aIt->volume.c_str(), aIt->serialno.c_str());
	}
}

// ----------------------------------------------------------------------------
int appList::SetIcon(LPCTSTR icoPath, int i, LPCTSTR vol, LPCTSTR ser)
{
	tstring dpath = FindDriveLetter(icoPath, vol, ser);
	tstring path  = settings::GetFullPath(dpath);
	HICON   hIcoS = NULL;
	HICON   hIcoL = NULL;
	int     icon  = 0;

	if( system::PathExists(path.c_str()) )
	{
		bool okay = ExtractIconEx(path.c_str(), -1, NULL, NULL, 1) > 0;

		if( okay )
		{
			ExtractIconEx(path.c_str(), icon, &hIcoL, &hIcoS, 1);
		}
		else
		{
			SHFILEINFO sfi;
			SHGetFileInfo(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON);
			hIcoL = sfi.hIcon;
			SHGetFileInfo(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON);
			hIcoS = sfi.hIcon;
		}
	}

	icon = appIcons[0].Replace(i, hIcoS ? hIcoS : LoadIcon(NULL, IDI_APPLICATION));
	icon = appIcons[1].Replace(i, hIcoL ? hIcoL : LoadIcon(NULL, IDI_APPLICATION));

	DestroyIcon(hIcoS);
	DestroyIcon(hIcoL);

	return icon;
}

// ----------------------------------------------------------------------------
tstring appList::FindDriveLetter(LPCTSTR path, LPCTSTR volp, LPCTSTR serp)
{
	tstring dpath(path);
	return FindDriveLetter(dpath, volp, serp);
}

// ----------------------------------------------------------------------------
tstring& appList::FindDriveLetter(tstring& path, LPCTSTR volp, LPCTSTR serp)
{
	if( path[0] == _T('?') )
	{
		tstring vold, serd;
		TCHAR   drives[('Z'-'A')*4+1], *d = drives;

		GetLogicalDriveStrings(SIZEOF(drives), drives);

		while( *d )
		{
			bool fixed = system::VolumeInfo(*d, vold, serd);

			if( vold.size() && vold == volp &&
				serd.size() && serd == serp )
			{
				path[0] = *d;
				break;
			}

			d += lstrlen(d) + 1;
		}
	}

	return path;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int appList::Add(listApp& la, bool save, bool sortIt)
{
	int i = size();

	la.SortID(i + 1001);

	push_back(la);

	return SetInfo(i, la.groupIn, la, true, save, sortIt);
}

// ----------------------------------------------------------------------------
void appList::Delete(int i, int group, bool inList)
{
	listAppIt it;
	tstring   root, ssct;

	if( (it  = GetInfo(i, group, true)) != end() )
	{
		root = it->name + EQUAL + it->path;

		ssct = root;

#ifdef LAUNCHPAD
		settings::Set(ssct);
#endif
		if( inList )
		{
			appIcons[0].Remove(it->icon);
			appIcons[1].Remove(it->icon);
			erase(it);
		}

#ifdef LAUNCHPAD
		settings::Changed(true);
#endif
		changed = true;
	}
}

// ----------------------------------------------------------------------------
int appList::GetGrID(int i, int group) const
{
	int groupID = -1;

	if( i > -1 && i < (int)size() )
	{
		listApp   la;
		GetInfo(i, group, la, true);
		groupID = la.groupID;
	}

	return groupID;
}

// ----------------------------------------------------------------------------
int appList::GetGrIn(int group) const
{
	int groupIn = -1;

	for( int i = 0; i < (int)size(); i++ )
	{
		listApp la;
		GetInfo(i, -1, la, true);
		if( la.groupID == group )
		{
			groupIn = la.groupIn;
			break;
		}
	}

	return groupIn;
}

// ----------------------------------------------------------------------------
tstring appList::GetName(int i, int group) const
{
	tstring name = _T("");

	if( i > -1 && i < (int)size() )
	{
		listApp la;
		GetInfo(i, group, la, true);
		name =  la.name;
	}

	return name;
}

// ----------------------------------------------------------------------------
tstring appList::GetPath(int i, int group) const
{
	tstring path = _T("");

	if( i > -1 && i < (int)size() )
	{
		listApp la;
		GetInfo(i, group, la, true);
		path =  la.path;
	}

	return path;
}

// ----------------------------------------------------------------------------
tstring appList::GetPath(int i, int group, tstring& vol, tstring& ser) const
{
	tstring path = _T("");

	if( i > -1 && i < (int)size() )
	{
		listApp la;
		GetInfo(i, group, la, true);
		path =  la.path;
		vol  =  la.volume;
		ser  =  la.serialno;
	}

	return path;
}

// ----------------------------------------------------------------------------
int appList::GetSort(int i, int group) const
{
	int sortID = -1;

	if( i > -1 && i < (int)size() )
	{
		listApp  la;
		GetInfo(i, group, la, true);
		sortID = la.SortID();
	}

	return sortID;
}

// ----------------------------------------------------------------------------
listAppIt appList::GetInfo(int i, int group, bool usepin)
{
	int  j   = 0;
	bool inc = true;

	for( listAppIt aIt = begin(); aIt != end(); ++aIt )
	{
		#ifdef LAUNCHPAD
		inc = (usepin && settings::gShowPanel && aIt->panelpin) || !settings::gShowPanel || !usepin;
		#endif

		inc = inc && ((group == -1) || (group != -1 && aIt->groupIn == group));

		if( inc )
		{
			if( j == i ) return aIt;
			j++;
		}
	}

	return end();
}

// ----------------------------------------------------------------------------
bool appList::GetInfo(int i, int group, listApp& la, bool usepin) const
{
	int  j   = 0;
	bool inc = true;

	for( clistAppIt aIt = begin(); aIt != end(); ++aIt )
	{
		#ifdef LAUNCHPAD
		inc = (usepin && settings::gShowPanel && aIt->panelpin) || !settings::gShowPanel || !usepin;
		#endif

		inc = inc && ((group == -1) || (group != -1 && aIt->groupIn == group));

		if( inc )
		{
			if( j == i )
			{
				la = *aIt;
				return true;
			}

			j++;
		}
	}

	return false;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int appList::SetInfo(int i, int group, clistApp& la, bool usepin, bool save, bool sortIt)
{
	if( save )
	{
		listApp lao;

		if( GetInfo(i, group, lao, usepin) && !(la.name == lao.name && la.path == lao.path) )
		{
			Delete (i, group, false);
		}

		size_t    k;
		ctstring  sdef = _T("");
		tstring   sect = la.name + EQUAL + la.path;

#ifdef LAUNCHPAD
		ctstring* svals[] =
		{
			&la.parms,
			&la.workdir,
			&la.dllpaths,
			&la.volume,
			&la.serialno,
			&la.plugins
		};
		bool      bvals[] =
		{
			la.options.redMisc,
			la.options.redMSI,
			la.options.redReg,
			la.options.redFS,
			la.options.appReg,
			la.options.appFS,
			la.options.filReg,
			la.options.runScr,
			la.options.exeDir,
			//la.options.defCLE,
			la.logrun,
			la.pipeonly,
			la.injectonly,
			la.regMerge,
			la.regIgnDel,
			la.excAppDir,
			la.wfsMerge,
			la.stopMRU,
			la.fakedrvs
		};

		for( k = 0; k < SIZEOF(skeys); k++ )
		{
			if( *svals[k] == sdef ) settings::Set(sect, skeys[k]);
			else                    settings::Set(sect, skeys[k], *svals[k]);
		}

//		if( la.options.memReg == settings::gMemReg )
//			 settings::Set(sect, _T("MemRegistry"));
//		else settings::Set(sect, _T("MemRegistry"), la.options.memReg);
		settings::Set(sect, _T("MemRegistry"), la.options.memReg);

		for( k = 0; k < SIZEOF(bkeys); k++ )
			settings::Set(sect, bkeys[k], bvals[k]);

		if( !la.noplugins ) settings::Set(sect, _T("NoPlugins"));
		else                settings::Set(sect, _T("NoPlugins"),   la.noplugins);
		if( !la.panelpin  ) settings::Set(sect, _T("PanelPinned"));
		else                settings::Set(sect, _T("PanelPinned"), la.panelpin);

		if( !la.groupIn   ) settings::Set(sect, _T("GroupIn"));
		else                settings::Set(sect, _T("GroupIn"),     la.groupIn);
		if( !la.groupID   ) settings::Set(sect, _T("GroupID"));
		else                settings::Set(sect, _T("GroupID"),     la.groupID);

		if( la.groupID )
		{
			settings::Set(sect, _T("MemRegistry"));

			for( size_t k = 0; k < SIZEOF(bkeys); k++ )
				settings::Set(sect, bkeys[k]);
		}

		settings::Changed(true);
#endif
		changed = true;
	}

	listAppIt it = GetInfo(i, group, usepin);
	if( it != end() ) *it = la;

	if( sortIt )
		std::sort(begin(), end(), listAppGreater);

	return 	FindName(la.name.c_str(), group);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int appList::FindSort(int sort, int group) const
{
	listApp la;
	int     i = 0;

	while( GetInfo(i, group, la, true) )
	{
		if( la.SortID() == sort ) return i;
		i++;
	}

	return -1;
}

// ----------------------------------------------------------------------------
int appList::FindName(LPCTSTR name, int group) const
{
	listApp la;
	int     i = 0;

	while( GetInfo(i, group, la, true) )
	{
		if( la.name == name ) return i;
		i++;
	}

	return -1;
}

// ----------------------------------------------------------------------------
int appList::FindPath(LPCTSTR path, int group) const
{
	listApp la;
	int     i = 0;

	while( GetInfo(i, group, la, true) )
	{
		if( la.path == path ) return i;
		i++;
	}

	return -1;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool appList::listAppGreater(clistApp& s1, clistApp& s2)
{
	return _tcsicmp(s1.name.c_str(), s2.name.c_str()) <= 0;
}

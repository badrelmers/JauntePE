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
/*
#include "version.h"
#include "settings.h"
#include "system.h"

static LPCTSTR REGHEAD = _T("Windows Registry Editor Version 5.00");

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void version::UpdateAppIni()
{
}

// ----------------------------------------------------------------------------
void version::UpdateRegIni(LPCTSTR path, bool want)
{
*/
/*	FILE*  fp;
//	TCHAR  line[MAX_PATH], cur[MAX_PATH];
	TCHAR  line[MAX_PATH];
//	TCHAR  fpth[MAX_PATH], drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];
	TCHAR  drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];
//	LPTSTR file;

//	GetCurrentDirectory(SIZEOF(cur), cur);
//	SetCurrentDirectory(settings::Dir().c_str());
//	GetFullPathName(path, SIZEOF(fpth), fpth, &file);
	tstring fpth = settings::GetFullPath(path);
//	_tsplitpath(fpth, drv, dir, fnm, ext);
	_tsplitpath(fpth.c_str(), drv, dir, fnm, ext);

	tstring basPath = tstring(drv) + dir + fnm;
//	tstring rgiPath = basPath      + _T("_registry.ini");
//	tstring fsiPath = basPath      + _T("_filesystem.ini");
	tstring jpePath = basPath      + _T("_jauntePE.ini");
	tstring regPath = basPath      + _T("_registry.reg");

	if( want )
	{
//		if( !system::PathExists(rgiPath.c_str()) )
//		{
//			if( fp = _tfopen(rgiPath.c_str(), _T("w")) )
//				fclose(fp);
//		}
//
//		if( !system::PathExists(fsiPath.c_str()) )
//		{
//			if( fp = _tfopen(fsiPath.c_str(), _T("w")) )
//				fclose(fp);
//		}

		bool fnd = false;

		if( system::PathExists(regPath.c_str()) )
		{
			if( fp = _tfopen(regPath.c_str(), _T("r")) )
			{
				_fgetts(line, SIZEOF(line), fp);
				fclose(fp);

				if( _tcsncmp(line, REGHEAD, SIZEOF(REGHEAD)-1) == 0 )
					fnd = true;
			}
		}

		if( !fnd )
		{
			if( fp = _tfopen(regPath.c_str(), _T("w")) )
			{
				_fputts(REGHEAD, fp);
				_fputts(_T("\n\n"), fp);
				fclose(fp);
			}
		}
	}
	else
	{
//		_tremove(rgiPath.c_str());
//		_tremove(fsiPath.c_str());
		_tremove(jpePath.c_str());
		_tremove(regPath.c_str());
	}

//	SetCurrentDirectory(cur);*/
/*
}
*/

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
#ifndef _main_h_
#define _main_h_

#include "frameWork.h"
#include "support.h"
#include "config.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define CHILDDIR        _T("\\")
#define JPESHORT        _T("JPE")
#define JPEAPPNM        _T("JauntePE")
#define JPESHPTH         CHILDDIR _T("JPE")
#define JPEWNDPROC       JPEAPPNM _T("WndProc")

#define IDC_CONTENTS     32764
#define IDC_REGISTRY     32765
#define IDC_TOOLBAR      32766
#define IDC_STATUSBAR    32767

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct props
{
	props()
	{
		textMode = _T("Default");
		htmPath  = _T("");
		config   = _T("");
	};

	tstring   textMode; // mode for displaying text
	tstring   htmPath;  // app relative path to html viewer app
	tstring   config;   // default jpe launch/runtime config
#ifdef VER060
	tstring   locale;   // user's selected locale
	tstring   pkgpath;  // last package worked with
	tstrings  recents;  // previously opened packages list
#endif
};

struct runtime
{
	HMODULE   hModule;
	tstring   appname;
	tstring   apptitl;
	tstring   profIni;
	tstring   profile;
	tstring   dir;
#ifdef VER060
	tstring   wrkpath;   // current package's contents are worked on here
	tstring   wfscurr;   // current package's current portable file system contents navigation parent path
	HKEY      regckey;   // current package's current portable registry contents navigation parent path
	tstring   regcurr;   // current package's current portable registry contents navigation parent path
	bool      pkgchgd;   // current package's edited indicator
	bool      jpechgd;   // current package's edited indicator for JPE dir's contents
	int       pkgtype;   // current package's type (none, basic, sandbox, ...)
	int       pkgdata;   // current package's user data type (none, basic, sandbox, ...)
	int64     pkgsz64;   // current package's file system work storage used bytes
	tstring   pkgpath;   // current package being worked on
	tstring   pkgname;   // current package's folder name
	tstringsi launchs;   // current package's launchers list
	tstringsi deletes;   // launchers marked for deletion
	bool      regredi;   // current package's registry redirection indicator
	tstrings  regexck;   // current package's registry excludes key list
	tstrings  regexcv;   // current package's registry excludes val list
	tstrings  reginck;   // current package's registry includes key list
	tstrings  regincv;   // current package's registry includes val list
	tstrings  regignk;   // current package's registry ignores key list
	tstrings  regignv;   // current package's registry ignores val list
	bool      wfsredi;   // current package's file system redirection indicator
	tstrings  wfsexck;   // current package's file system excludes key list
	tstrings  wfsexcv;   // current package's file system excludes val list
	tstrings  wfsinck;   // current package's file system includes key list
	tstrings  wfsincv;   // current package's file system includes val list
	tstrings  wfsignk;   // current package's file system ignores key list
	tstrings  wfsignv;   // current package's file system ignores val list
	tstrings  wfspclk;   // current package's file system special folders key list
	tstrings  wfspclv;   // current package's file system special folders val list
	bool      appinst;   // true if user in a "select package apps to add from install" loop
	HFONT     hFntApps;  // second font used for the apps list view
	HFONT     hFntCfgs;  // second font used for the settings list view
	uint      cfRegDrop; // registered clipboard format id
#endif
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern props    gProps;
extern runtime  gRuntime;
extern tstrings gWndTxts;
extern keyvals  gStrings;
extern keyvals  gLocales;
extern keyvals  gHelpers;

#endif

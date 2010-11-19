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
#ifndef _settings_h_
#define _settings_h_

#include "frameWork.h"

#ifdef MINBUILD
#else
#include "profile.h"
#endif

//struct md5
//{
//	unsigned __int64 p1;
//	unsigned __int64 p2;
//};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class settings
{
public:
	static void     Init(ctstring& appName);

	static tstring  GetFullPath(ctstring& inpath);

	static tstring  GetRelDir (LPCTSTR dir);
	static tstring  GetRelPath(LPCTSTR path);

	static tstring  IniDir() { return iniDir; };
	static tstring  JPEDir() { return jpeDir; };

#ifdef MINBUILD
#else
	static void     Load();
#endif

#ifdef LAUNCHPAD
	static void     Save();
	static void     Exit();

	static tstring  ExeDrive()   { return exeDrive; };
	static bool     ExeOnUSB()   { return exeOnUSB; };
	static bool     HasChanged() { return sprofile.Changed(); };
#endif

#ifdef MINBUILD
#else
	static tstring  GetLocaleString(ctstring& sct, ctstring& key, ctstring& def);
	static tstring  GetMsg(ctstring& key);

#ifdef LAUNCHPAD
	static tstring  GetBtn(ctstring& key);
	static tstring  GetMnu(ctstring& key);
	static tstring  GetTip(ctstring& key);
#endif

	static BYTE     Get(ctstring& sect, ctstring& key, BYTE      def);
	static int      Get(ctstring& sect, ctstring& key, int       def);
	static UINT     Get(ctstring& sect, ctstring& key, UINT      def);
	static bool     Get(ctstring& sect, ctstring& key, bool      def);
	static tstring  Get(ctstring& sect, ctstring& key, ctstring& def);
	static tstring  Get(ctstring& sect);
	static tstring  Get();
#endif

#ifdef LAUNCHPAD
	static void     Set(ctstring& sect, ctstring& key, BYTE      val);
	static void     Set(ctstring& sect, ctstring& key, int       val);
	static void     Set(ctstring& sect, ctstring& key, UINT      val);
	static void     Set(ctstring& sect, ctstring& key, bool      val);
	static void     Set(ctstring& sect, ctstring& key, ctstring& val);
	static void     Set(ctstring& sect, ctstring& key);
	static void     Set(ctstring& sect);

	static void     Changed(bool changed) { gChanged = changed; };
#endif

	static bool     gWorkDir;

#ifdef LAUNCHPAD
	static int      gX, gY, gW, gH, gC;
	static bool     gRelPath;
	static bool     gShadow;
	static bool     gOneInst;
	static bool     gIcons;
	static bool     gSkin;
	static bool     gTray;
	static bool     gTrayPop;
	static bool     gUSBAware;
	static bool     gAutoClose;
	static bool     gSmallIcon;
	static bool     gShowIcon;
	static bool     gShowList;
	static bool     gShowSmall;
	static bool     gShowText;
	static bool     gShowReport;
	static bool     gShowMenu;
	static bool     gShowPanel;
	static bool     gShowScrl;
	static bool     gHideBtns;
	static bool     gEnhanced;
#endif

//#ifdef MINBUILD
//#else
	// these are the same as the runOpts variables and need to be changed over
	// to its use eventually
	static bool     gUseReg;
	static bool     gUseFS;
	static bool     gAppReg;
	static bool     gAppFS;
	static BYTE     gMemReg;
	static bool     gRegMerge;
	static bool     gRegIgnDel;
	static bool     gFilReg;
	static bool     gUseIcon;
	static bool     gModFrame;
	static bool     gFlashDisc;
	static bool     gIconDisc;
	static bool     gRunScr;
	static bool     gExeDir;
	static COLORREF gInnerCol;
	static COLORREF gOuterCol;
	static tstring  gRegPath;
	static tstring  gWFSPath;
	static tstring  gJPEPath;
	static tstring  gDLLPaths;
//#endif

private:
	static tstring  iniDir;
	static tstring  jpeDir;

#ifdef MINBUILD
#else
//	static tstring  GetLocaleString(ctstring& sct, ctstring& key, ctstring& def);
	static void     ConvertString(tstring& ret);

	static profile  slocale;
	static profile  sprofile;
	static LPCTSTR  sSect[];
	static LPCTSTR  sKeys[];
	static bool*    bKeys[];
#endif

#ifdef LAUNCHPAD
	static bool     gChanged;
	static TCHAR    exeDrive[4];
	static bool     exeOnUSB;

	static bool*    dKeys;
	static bool*    lKeys;

	static int      gXDef, gYDef, gWDef, gHDef, gCDef;
	static BYTE     gMemRegDef;
	static bool     gRegMergeDef;
	static bool     gRegIgnDelDef;
	static COLORREF gInnerColDef;
	static COLORREF gOuterColDef;
	static tstring  gRegPathDef;
	static tstring  gWFSPathDef;
	static tstring  gJPEPathDef;
	static tstring  gDLLPathsDef;

	static int      gXLod, gYLod, gWLod, gHLod, gCLod;
	static BYTE     gMemRegLod;
	static bool     gRegMergeLod;
	static bool     gRegIgnDelLod;
	static COLORREF gInnerColLod;
	static COLORREF gOuterColLod;
	static tstring  gRegPathLod;
	static tstring  gWFSPathLod;
	static tstring  gJPEPathLod;
	static tstring  gDLLPathsLod;
#endif

//	static void TestMD5();
//	static bool CalcMD5(ctstring& fname, md5& MD5, bool check=false);
};

#endif

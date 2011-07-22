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
#include "settings.h"
#include "system.h"
#include "string.h"
//#include "md5.h"

#ifdef LAUNCHPAD
//#include <shlwapi.h>
#include <shlobj.h>
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool     settings::gWorkDir   = true;

#ifdef LAUNCHPAD
int      settings::gX          = 65535;
int      settings::gY          = 65535;
int      settings::gW          = 320;
int      settings::gH          = 160;
int      settings::gC          = 65535;
bool     settings::gRelPath    = true;
bool     settings::gShadow     = true;
bool     settings::gOneInst    = false;
bool     settings::gIcons      = true;
bool     settings::gSkin       = false;
bool     settings::gTray       = false;
bool     settings::gTrayPop    = false;
bool     settings::gUSBAware   = true;
bool     settings::gAutoClose  = false;
bool     settings::gSmallIcon  = false;
bool     settings::gShowIcon   = true;
bool     settings::gShowList   = false;
bool     settings::gShowSmall  = false;
bool     settings::gShowText   = false;
bool     settings::gShowReport = false;
bool     settings::gShowMenu   = false;
bool     settings::gShowPanel  = false;
bool     settings::gShowScrl   = true;
bool     settings::gHideBtns   = false;
bool     settings::gEnhanced   = true;
#endif

//#ifdef MINBUILD
//#else
bool     settings::gUseReg    = false;
bool     settings::gUseFS     = false;
bool     settings::gAppReg    = false;
bool     settings::gAppFS     = false;
BYTE     settings::gMemReg    = 0;
bool     settings::gRegMerge  = false;
bool     settings::gRegIgnDel = false;
bool     settings::gFilReg    = false;
bool     settings::gUseIcon   = true;
bool     settings::gModFrame  = true;
bool     settings::gFlashDisc = true;
bool     settings::gIconDisc  = true;
COLORREF settings::gInnerCol  = RGB( 32, 32, 32);
COLORREF settings::gOuterCol  = RGB(255, 32, 32);
tstring  settings::gRegPath   = _T(".\\");
tstring  settings::gWFSPath   = _T(".\\");
tstring  settings::gJPEPath   = _T(".\\");
tstring  settings::gDLLPaths  = _T(".\\");
bool     settings::gRunScr    = true;
bool     settings::gExeDir    = true;
//#endif

tstring  settings::iniDir;
tstring  settings::jpeDir;

#ifdef MINBUILD
#else
profile  settings::slocale;
profile  settings::sprofile;
#endif

#ifdef LAUNCHPAD
bool     settings::gChanged = false;
TCHAR    settings::exeDrive[4];
bool     settings::exeOnUSB;
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void settings::Init(ctstring& appName)
{
//	TestMD5();

	TCHAR epath[MAX_PATH], edrv[_MAX_DRIVE], edir[_MAX_DIR];
	GetModuleFileName(NULL, epath, SIZEOF(epath));
	_tsplitpath(epath, edrv, edir, NULL, NULL);

	jpeDir = tstring(edrv) + edir;
	jpeDir = jpeDir.substr(0, jpeDir.size()-1);

#ifdef MINBUILD
	iniDir = appName;
#else
//	TCHAR   epath[MAX_PATH], edrv[_MAX_DRIVE], edir[_MAX_DIR];
	tstring eprofdir, eprofpth, eloclpth;
	LPCTSTR prfpfx = _T("\\");
	LPCTSTR locpfx = _T("\\Data\\");
	LPCTSTR prfefx = _T("_launchPad.ini");
	LPCTSTR locefx = _T("_locale.ini");

	#ifdef LAUNCHPAD
	GetModuleFileName(NULL, exeDrive, SIZEOF(exeDrive)-1);
	exeOnUSB = GetDriveType(exeDrive) == DRIVE_REMOVABLE;
	#endif

//	GetModuleFileName(NULL, epath, SIZEOF(epath));
//	_tsplitpath(epath, edrv, edir, NULL, NULL);

//	eprofdir = tstring(edrv) + edir;
//	eprofdir = eprofdir.substr(0, eprofdir.size()-1);
	eprofdir = jpeDir;
	eprofpth = eprofdir + tstring(prfpfx) + appName + prfefx;
	eloclpth = eprofdir + tstring(locpfx) + appName + locefx;

	#ifdef LAUNCHPAD
	TCHAR   wpath[MAX_PATH];
	tstring wprofdir, wprofpth, wloclpth;
	LPCTSTR wdsct = _T("General");
	LPCTSTR wdkey = _T("WorkDir");
	int     wddef = 65535;

	GetCurrentDirectory(SIZEOF(wpath), wpath);

	wprofdir = wpath;
	wprofpth = wprofdir + tstring(prfpfx) + appName + prfefx;
	wloclpth = wprofdir + tstring(locpfx) + appName + locefx;

	profile wini(wprofpth, false);
	profile eini(eprofpth, false);

	int  wwrk = wini.Get(wdsct, wdkey, wddef);
	int  ewrk = eini.Get(wdsct, wdkey, wddef);

	bool usew = (wwrk == 1) ||
				(wwrk == wddef && ewrk == wddef && gWorkDir) ||
				(wwrk == wddef && ewrk == 0);
	if( usew )
	{
		iniDir = wprofdir;
		sprofile.Init(wprofpth, true);
		slocale.Init (wloclpth, true);
	}
	else
	#endif // LAUNCHPAD
	{
		iniDir = eprofdir;
		sprofile.Init(eprofpth, true);
		slocale.Init (eloclpth, true);
	}
#endif // MINBUILD
}

#ifdef MINBUILD
#else
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPCTSTR settings::sSect[] =
{
	_T("General"),
	_T("Redirection"),
//	_T("Build"),
	_T("Launch"),
	NULL
};

LPCTSTR settings::sKeys[] =
{
	_T("WorkDir"),

#ifdef LAUNCHPAD
	_T("RelPath"),
	_T("Shadow"),
	_T("OneInstance"),
	_T("Icons"),
	_T("Skin"),
	_T("Tray"),
	_T("TrayPop"),
	_T("USBAware"),
	_T("AutoClose"),
	_T("SmallIco"),
	_T("ShowIcon"),
	_T("ShowList"),
	_T("ShowSmal"),
	_T("ShowText"),
	_T("ShowReport"),
	_T("ShowMenu"),
	_T("ShowPanel"),
	_T("ShowScroll"),
	_T("HideButtons"),
#endif
	_T(""),

	_T("RedirRegistry"),
	_T("RedirFileSystem"),
	_T("AppRegistry"),
	_T("AppFileSystem"),
	_T("FillRegistry"),
	_T("UseIcon"),
	_T("ModFrame"),
	_T("FlashDisco"),
	_T("IconDisco"),
	_T(""),

	_T("RunScr"),
	_T("UseExeDir"),
	_T(""),

	NULL
};

bool* settings::bKeys[] =
{
	&settings::gWorkDir,

#ifdef LAUNCHPAD
	&settings::gRelPath,
	&settings::gShadow,
    &settings::gOneInst,
	&settings::gIcons,
	&settings::gSkin,
    &settings::gTray,
	&settings::gTrayPop,
	&settings::gUSBAware,
	&settings::gAutoClose,
	&settings::gSmallIcon,
	&settings::gShowIcon,
	&settings::gShowList,
	&settings::gShowSmall,
	&settings::gShowText,
	&settings::gShowReport,
	&settings::gShowMenu,
	&settings::gShowPanel,
	&settings::gShowScrl,
	&settings::gHideBtns,
#endif
	NULL,

	&settings::gUseReg,
	&settings::gUseFS,
	&settings::gAppReg,
	&settings::gAppFS,
	&settings::gFilReg,
	&settings::gUseIcon,
	&settings::gModFrame,
	&settings::gFlashDisc,
	&settings::gIconDisc,
	NULL,

	&settings::gRunScr,
	&settings::gExeDir,
	NULL,

	NULL
};

#endif // !MINBUILD

#ifdef LAUNCHPAD
bool*    settings::dKeys = NULL;
bool*    settings::lKeys = NULL;
int      settings::gXDef;
int      settings::gYDef;
int      settings::gWDef;
int      settings::gHDef;
int      settings::gCDef;
BYTE     settings::gMemRegDef;
bool     settings::gRegMergeDef;
bool     settings::gRegIgnDelDef;
COLORREF settings::gInnerColDef;
COLORREF settings::gOuterColDef;
tstring  settings::gRegPathDef;
tstring  settings::gWFSPathDef;
tstring  settings::gJPEPathDef;
tstring  settings::gDLLPathsDef;

int      settings::gXLod;
int      settings::gYLod;
int      settings::gWLod;
int      settings::gHLod;
int      settings::gCLod;
BYTE     settings::gMemRegLod;
bool     settings::gRegMergeLod;
bool     settings::gRegIgnDelLod;
COLORREF settings::gInnerColLod;
COLORREF settings::gOuterColLod;
tstring  settings::gRegPathLod;
tstring  settings::gWFSPathLod;
tstring  settings::gJPEPathLod;
tstring  settings::gDLLPathsLod;
#endif

static LPCTSTR sWindow    = _T("Window");
static LPCTSTR sX         = _T("X");
static LPCTSTR sY         = _T("Y");
static LPCTSTR sW         = _T("W");
static LPCTSTR sH         = _T("H");
static LPCTSTR sC         = _T("C");
static LPCTSTR sMemReg    = _T("MemRegistry");
static LPCTSTR sRegMerge  = _T("RegMerge");
static LPCTSTR sRegIgnDel = _T("RegIgnDel");
static LPCTSTR sInnerCol  = _T("InnerColor");
static LPCTSTR sOuterCol  = _T("OuterColor");
static LPCTSTR sRegPath   = _T("RegistryPath");
static LPCTSTR sWFSPath   = _T("FileSystemPath");
static LPCTSTR sJPEPath   = _T("JPEPath");
static LPCTSTR sDLLPaths  = _T("DLLPaths");

#ifdef MINBUILD
#else
// ----------------------------------------------------------------------------
void settings::Load()
{
	int k = 0, s = 0;

#ifdef LAUNCHPAD
	dKeys = new bool[SIZEOF(bKeys)];
	lKeys = new bool[SIZEOF(bKeys)];
#endif

	while( sKeys[k] )
	{
		if( bKeys[k] )
		{
			#ifdef LAUNCHPAD
			 if( dKeys ) dKeys[k] = *bKeys[k];
			#endif

			*bKeys[k] = sprofile.Get(sSect[s], sKeys[k], *bKeys[k]);

			#ifdef LAUNCHPAD
			 if( lKeys ) lKeys[k] = *bKeys[k];
			#endif
		}
		else
			s++;

		k++;
	}

#ifdef LAUNCHPAD
	gXDef         = gX;
	gYDef         = gY;
	gWDef         = gW;
	gHDef         = gH;
	gCDef         = gC;
	gMemRegDef    = gMemReg;
	gRegMergeDef  = gRegMerge;
	gRegIgnDelDef = gRegIgnDel;
	gInnerColDef  = gInnerCol;
	gOuterColDef  = gOuterCol;
	gRegPathDef   = gRegPath;
	gWFSPathDef   = gWFSPath;
	gJPEPathDef   = gJPEPath;
	gDLLPathsDef  = gDLLPaths;

	gX            = sprofile.Get(sWindow, sX, gX);
	gY            = sprofile.Get(sWindow, sY, gY);
	gW            = sprofile.Get(sWindow, sW, gW);
	gH            = sprofile.Get(sWindow, sH, gH);
	gC            = sprofile.Get(sWindow, sC, gC);
#endif

	gMemReg       =           sprofile.Get(sSect[1], sMemReg,         gMemReg);
	gRegMerge     =           sprofile.Get(sSect[1], sRegMerge,       gRegMerge);
	gRegIgnDel    =           sprofile.Get(sSect[1], sRegIgnDel,      gRegIgnDel);
	gInnerCol     = (COLORREF)sprofile.Get(sSect[1], sInnerCol, (UINT)gInnerCol);
	gOuterCol     = (COLORREF)sprofile.Get(sSect[1], sOuterCol, (UINT)gOuterCol);
	gRegPath      =           sprofile.Get(sSect[1], sRegPath,        gRegPath);
	gWFSPath      =           sprofile.Get(sSect[1], sWFSPath,        gWFSPath);
	gJPEPath      =           sprofile.Get(sSect[2], sJPEPath,        gJPEPath);
	gDLLPaths     =           sprofile.Get(sSect[2], sDLLPaths,       gDLLPaths);

#ifdef LAUNCHPAD
	gXLod         = gX;
	gYLod         = gY;
	gWLod         = gW;
	gHLod         = gH;
	gCLod         = gC;
	gMemRegLod    = gMemReg;
	gRegMergeLod  = gRegMerge;
	gRegIgnDelLod = gRegIgnDel;
	gInnerColLod  = gInnerCol;
	gOuterColLod  = gOuterCol;
	gRegPathLod   = gRegPath;
	gWFSPathLod   = gWFSPath;
	gJPEPathLod   = gJPEPath;
	gDLLPathsLod  = gDLLPaths;
#endif

//#ifdef LAUNCHPAD
//	if( !gEnhanced ) gMemReg = 0;
//#endif
}

#ifdef LAUNCHPAD
// ----------------------------------------------------------------------------
void settings::Save()
{
	int k = 0;
	int s = 0;

	while( sKeys[k] )
	{
		if( bKeys[k] )
		{
			if( dKeys && *bKeys[k] == dKeys[k] )
				sprofile.Set(sSect[s], sKeys[k]);
			else
				sprofile.Set(sSect[s], sKeys[k], *bKeys[k]);
		}
		else
			s++;

		k++;
	}

	if( gX         == gXDef )         sprofile.Set(sWindow,  sX);
	else                              sprofile.Set(sWindow,  sX,         gX);
	if( gY         == gYDef )         sprofile.Set(sWindow,  sY);
	else                              sprofile.Set(sWindow,  sY,         gY);
	if( gW         == gWDef )         sprofile.Set(sWindow,  sW);
	else                              sprofile.Set(sWindow,  sW,         gW);
	if( gH         == gHDef )         sprofile.Set(sWindow,  sH);
	else                              sprofile.Set(sWindow,  sH,         gH);
	if( gC         == gCDef )         sprofile.Set(sWindow,  sC);
	else                              sprofile.Set(sWindow,  sC,         gC);
	if( gMemReg    == gMemRegDef )    sprofile.Set(sSect[1], sMemReg);
	else                              sprofile.Set(sSect[1], sMemReg,    gMemReg);
	if( gRegMerge  == gRegMergeDef )  sprofile.Set(sSect[1], sRegMerge);
	else                              sprofile.Set(sSect[1], sRegMerge,  gRegMerge);
	if( gRegIgnDel == gRegIgnDelDef ) sprofile.Set(sSect[1], sRegIgnDel);
	else                              sprofile.Set(sSect[1], sRegIgnDel, gRegIgnDel);
	if( gInnerCol  == gInnerColDef )  sprofile.Set(sSect[1], sInnerCol);
	else                              sprofile.Set(sSect[1], sInnerCol, (UINT)gInnerCol);
	if( gOuterCol  == gOuterColDef )  sprofile.Set(sSect[1], sOuterCol);
	else                              sprofile.Set(sSect[1], sOuterCol, (UINT)gOuterCol);
	if( gRegPath   == gRegPathDef )   sprofile.Set(sSect[1], sRegPath);
	else                              sprofile.Set(sSect[1], sRegPath,   gRegPath);
	if( gWFSPath   == gWFSPathDef )   sprofile.Set(sSect[1], sWFSPath);
	else                              sprofile.Set(sSect[1], sWFSPath,   gWFSPath);
	if( gJPEPath   == gJPEPathDef )   sprofile.Set(sSect[2], sJPEPath);
	else                              sprofile.Set(sSect[2], sJPEPath,   gJPEPath);
	if( gDLLPaths  == gDLLPathsDef )  sprofile.Set(sSect[2], sDLLPaths);
	else                              sprofile.Set(sSect[2], sDLLPaths,  gDLLPaths);

//	delete [] dKeys; // must keep these around since Save may be called multiple times

//	sprofile.Exit(); // delay saving to disk until the app closes
}

// ----------------------------------------------------------------------------
void settings::Exit()
{
	bool changed  = lKeys      == NULL          ||
					gX         != gXLod         ||
					gY         != gYLod         ||
					gW         != gWLod         ||
					gH         != gHLod         ||
					gC         != gCLod         ||
					gMemReg    != gMemRegLod    ||
					gRegMerge  != gRegMergeLod  ||
					gRegIgnDel != gRegIgnDelLod ||
					gInnerCol  != gInnerColLod  ||
					gOuterCol  != gOuterColLod  ||
					gRegPath   != gRegPathLod   ||
					gWFSPath   != gWFSPathLod   ||
					gJPEPath   != gJPEPathLod   ||
					gDLLPaths  != gDLLPathsLod  ||
					gChanged;

	if( !changed )
	{
		int k = 0, s = 0;

		while( sKeys[k] )
		{
			if( bKeys[k] )
			{
				changed = *bKeys[k] != lKeys[k];
				if( changed ) break;
			}
			else
				s++;

			k++;
		}
	}

	if( changed ) sprofile.Exit();
	else          sprofile.Changed(false);

	if( dKeys ) delete [] dKeys;
	if( lKeys ) delete [] lKeys;

	dKeys    = lKeys = NULL;
	gChanged = false;
}

#endif // LAUNCHPAD
#endif // !MINBUILD

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring settings::GetFullPath(ctstring& inpath)
{
/*	TCHAR* file;
	TCHAR  curdir[MAX_PATH], outpath[MAX_PATH] = _T("");

	GetCurrentDirectory(SIZEOF(curdir), curdir);

#ifdef LAUNCHPAD
	LPCTSTR w1path = _T("%Windows%\\");
	LPCTSTR w2path = _T("%System%\\");
	LPCTSTR w3path = _T("%ProgramFiles%\\");

	if( _tcsnicmp(inpath.c_str(), w3path, lstrlen(w3path)) == 0 )
	{
		TCHAR wdir[MAX_PATH];
		SHGetSpecialFolderPath(NULL, wdir, CSIDL_PROGRAM_FILES, FALSE);
		SetCurrentDirectory(wdir);
		GetFullPathName(inpath.c_str()+lstrlen(w3path), SIZEOF(outpath), outpath, &file);
	}
	else
	if( _tcsnicmp(inpath.c_str(), w2path, lstrlen(w2path)) == 0 )
	{
		TCHAR wdir[MAX_PATH];
		GetSystemDirectory(wdir, SIZEOF(wdir));
		SetCurrentDirectory(wdir);
		GetFullPathName(inpath.c_str()+lstrlen(w2path), SIZEOF(outpath), outpath, &file);
	}
	else
	if( _tcsnicmp(inpath.c_str(), w1path, lstrlen(w1path)) == 0 )
	{
		TCHAR wdir[MAX_PATH];
		GetWindowsDirectory(wdir, SIZEOF(wdir));
		SetCurrentDirectory(wdir);
		GetFullPathName(inpath.c_str()+lstrlen(w1path), SIZEOF(outpath), outpath, &file);
	}
	else
#endif
	{
		SetCurrentDirectory(IniDir().c_str());
		GetFullPathName(inpath.c_str(), SIZEOF(outpath), outpath, &file);
	}

	SetCurrentDirectory(curdir);

	return outpath;*/
	return system::PathDetokenize(inpath);
}

#ifdef MINBUILD
#else
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring settings::GetRelDir(LPCTSTR dir)
{
//	TCHAR   tmppath[MAX_PATH];
	tstring relPath = dir;

//	if( PathRelativePathTo(tmppath, settings::IniDir().c_str(), FILE_ATTRIBUTE_DIRECTORY, path, FILE_ATTRIBUTE_DIRECTORY) )
//		relPath =  tmppath;
	tstring tmppath = system::PathAbsToRel(settings::IniDir(), true, dir, true);

	if( tmppath.size() ) relPath = tmppath;

	if( relPath == _T(".") ) relPath =  _T(".\\");

	return relPath;
}

// ----------------------------------------------------------------------------
tstring settings::GetRelPath(LPCTSTR path)
{
//	TCHAR   tmppath[MAX_PATH];
	tstring relPath = path;

//	if( PathRelativePathTo(tmppath, settings::IniDir().c_str(), FILE_ATTRIBUTE_DIRECTORY, path, FILE_ATTRIBUTE_DIRECTORY) )
//		relPath =  tmppath;
	tstring tmppath = system::PathAbsToRel(settings::IniDir(), true, path, false);

	if( tmppath.size() ) relPath = tmppath;

	if( relPath == _T(".") ) relPath =  _T(".\\");

	return relPath;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring settings::GetMsg(ctstring& key)
{
	return GetLocaleString(_T("Messages"), key, key);
}

#ifdef LAUNCHPAD
// ----------------------------------------------------------------------------
tstring settings::GetBtn(ctstring& key)
{
	return GetLocaleString(_T("Buttons"), key, key);
}

// ----------------------------------------------------------------------------
tstring settings::GetMnu(ctstring& key)
{
	return GetLocaleString(_T("Menu Items"), key, key);
}

// ----------------------------------------------------------------------------
tstring settings::GetTip(ctstring& key)
{
	tstring str = key;
	int     div = str.rfind(_T("\\"));
	tstring sct = _T("Tooltips\\") + str.substr(0, div);
	tstring sky = str.substr(div+1);

	return GetLocaleString(sct, sky, key);
}
#endif

// ----------------------------------------------------------------------------
tstring settings::GetLocaleString(ctstring& sct, ctstring& key, ctstring& def)
{
	tstring ret = slocale.Get(sct, key, def);
	if( !ret.size() ) ret = def;

	ConvertString(ret);

	return ret;
}
// ----------------------------------------------------------------------------
void settings::ConvertString(tstring& ret)
{
	LPCTSTR stro[] = { _T("\\t"), _T("\\n") };
	LPCTSTR strn[] = { _T("\t"),  _T("\n")  };
	size_t  pos;

	for( size_t s = 0; s < SIZEOF(stro); s++ )
	{
		while( (pos = ret.find(stro[s])) != tstring::npos )
			ret.replace(pos, lstrlen(stro[s]), strn[s]);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BYTE settings::Get(ctstring& sect, ctstring& key, BYTE def)
{
	return (BYTE)sprofile.Get(sect, key, (int)def);
}

// ----------------------------------------------------------------------------
int settings::Get(ctstring& sect, ctstring& key, int def)
{
	return sprofile.Get(sect, key, def);
}

// ----------------------------------------------------------------------------
UINT settings::Get(ctstring& sect, ctstring& key, UINT def)
{
	return sprofile.Get(sect, key, def);
}

// ----------------------------------------------------------------------------
bool settings::Get(ctstring& sect, ctstring& key, bool def)
{
	return sprofile.Get(sect, key, def);
}

// ----------------------------------------------------------------------------
tstring settings::Get(ctstring& sect, ctstring& key, ctstring& def)
{
	return sprofile.Get(sect, key, def);
}

// ----------------------------------------------------------------------------
tstring settings::Get(ctstring& sect)
{
	return sprofile.Get(sect);
}

// ----------------------------------------------------------------------------
tstring settings::Get()
{
	return sprofile.Get();
}

#ifdef LAUNCHPAD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void settings::Set(ctstring& sect, ctstring& key, BYTE val)
{
	sprofile.Set(sect, key, (int)val);
}

// ----------------------------------------------------------------------------
void settings::Set(ctstring& sect, ctstring& key, int val)
{
	sprofile.Set(sect, key, val);
}

// ----------------------------------------------------------------------------
void settings::Set(ctstring& sect, ctstring& key, UINT val)
{
	sprofile.Set(sect, key, val);
}

// ----------------------------------------------------------------------------
void settings::Set(ctstring& sect, ctstring& key, bool val)
{
	sprofile.Set(sect, key, val);
}

// ----------------------------------------------------------------------------
void settings::Set(ctstring& sect, ctstring& key, ctstring& val)
{
	sprofile.Set(sect, key, val);
}

// ----------------------------------------------------------------------------
void settings::Set(ctstring& sect, ctstring& key)
{
	sprofile.Set(sect, key);
}

// ----------------------------------------------------------------------------
void settings::Set(ctstring& sect)
{
	sprofile.Set(sect);
}

#endif // LAUNCHPAD
#endif // !MINBUILD
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void settings::TestMD5()
{
	static md5 gMD5MCHD = { 0x369D077A89A03823, 0xDEBF94ED5E0DFCD1 }; // madCHook.dll md5
	static md5 gMD5JPED = { 0x6337D03DACFA1E9B, 0xC020909332E5A4CF }; // jauntePE.dll md5

	if( gEnhanced )
	{
		md5  MD5MD, MD5JD, MD5JE, MD5EE;
		bool mdok = CalcMD5(_T("madCHook.dll"),          MD5MD);
		bool jdok = CalcMD5(_T("jauntePE.dll"),          MD5JD);
		bool jeok = CalcMD5(_T("JauntePE_portable.exe"), MD5JE, true);
		bool eeok = CalcMD5(_T("JauntePE.exe"),          MD5EE, true);

		if( !mdok    || !jdok       || !jeok    || !eeok       ||
			MD5MD.p1 != gMD5MCHD.p1 || MD5MD.p2 != gMD5MCHD.p2 ||
			MD5JD.p1 != gMD5JPED.p1 || MD5JD.p2 != gMD5JPED.p2
		)
		{
			LPCTSTR msg  = _T("Something appears to be wrong. JauntePE will now terminate.");
			tstring msgs = settings::GetMsg(msg);
			system::MsgBox(true, msgs);
			ExitProcess(0);
		}
	}
}

// ----------------------------------------------------------------------------
bool settings::CalcMD5(ctstring& fname, md5& MD5, bool check)
{
	MD5.p1 = MD5.p2 = 0;

	bool  ret  = true;
	FILE* file = _tfopen(fname, _T("rb"));
	if(  !file ) return false;

	DWORD size;
	BYTE* buff;

	fseek (file, 0, SEEK_END);
	size = ftell(file);
	buff = new BYTE[size];
	fseek (file, 0, SEEK_SET);
	fread (buff, size, 1, file);
	fclose(file);

	md5_state_t state;
	md5_byte_t  digest[16], t;

	md5_init  (&state);
	md5_append(&state, (const md5_byte_t*)buff, check ? size-16 : size);
	md5_finish(&state, digest);

	if( check )
	{
	}
	else
	{
		for( int b = 0; b < 4; b++ )
		{
			t               = *(digest+0+b);
			*(digest+b)     = *(digest+0+7-b);
			*(digest+0+7-b) = t;
			t               = *(digest+8+b);
			*(digest+8+b)   = *(digest+8+7-b);
			*(digest+8+7-b) = t;
		}
	}

	MD5.p1 = *((unsigned __int64*)(digest+0));
	MD5.p2 = *((unsigned __int64*)(digest+8));

	if( check )
	{
		for( int b = 0; b < 16; b++ )
		{
			if( *(digest+b) != *(buff+size-16+b) )
			{
//				tstring msg = _T("calcd=*****");
//				TCHAR   hex[16*2+1];
//				for( b = 0; b < 16; b++ )
//					wsprintf(hex+b*2, _T("%02X"), digest[b]);
//				msg += hex;
//				msg += _T("*****\nbuffd=*****");
//				for( b = 0; b < 16; b++ )
//					wsprintf(hex+b*2, _T("%02X"), buff[size-16+b]);
//				msg += hex;
//				msg += _T("*****");
//				system::MsgBox(true, msg);
				ret = false;
				break;
			}
		}
	}

	delete [] buff;

	return ret;
}*/

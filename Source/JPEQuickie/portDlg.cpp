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
#include "portDlg.h"
#include "cfgsDlg.h"
#include "discDlg.h"
#include "instDlg.h"
#include "copyDlg.h"
#include "packDlg.h"
#include "eresource.h"
#include "resource.h"
#include "toolhelp.h"
#include "profile.h"
#include "version.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
#include "help.h"
#include "main.h"
#include "path.h"
#include "zip.h"

#include <regstr.h>
#include <shlwapi.h>
#include <shlobj.h>

namespace md5
{
tstring CalcMD5 (ctstring& path, bool  check);
};

namespace path
{
BYTE IsInstaller(ctstring& path, bool& wise);
BYTE IsInstaller(LPCTSTR   path, bool& wise);
};

enum runMode
{
	rmNormally = 0,
	rmOptimized,
	rmNoDiscv,
	rmDiscvLoad
};

#define  MAINRES3 113 // must be the same as was used to build the standalone exe
#define  CFGITEMS 10000

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CheckDiscovery(HWND hDlg, LPCTSTR appname, ctstrings& regexcs, ctstrings& wfsexcs, iniFiles& discv, job& runs, captures& probs, bool exctemp);
bool CheckPath(HWND hDlg, LPCTSTR pathf, tstring& apppath, int64& appsiz, vervals& appver, tstring& appmd5, bool& appzip, tstrings& appcfgs);
void CheckZips(tstring& path, LPCTSTR zdir, UINT& errID, bool& okay);
void ChgLauncher(ctstring& jpltopath, ctstring& appexpath, LPCTSTR  fnm);
bool GetConfigs(LPCTSTR pathf, tstrings& appcfgs);
bool LaunchJPL(HWND hDlg, ctstring& jpltopath, ctstring& appwkpath, ctstring& appcfg, BYTE installr, bool defcfg,   bool    promptme, tstring& apppath, tstring appexpath, LPCTSTR fnm, ctstrings& rexcs, ctstrings& rincs, ctstrings& fexcs, ctstrings& fincs, iniFiles& discv, job& runs, captures& probs, runMode runmode);
bool LaunchJPL(HWND hDlg, ctstring& jpltopath, ctstring& appwkpath, ctstring& appcfg, bool defcfg,   bool promptme, LPCTSTR fnm);
bool WatchrJPL(HWND hWnd, LPCTSTR fnm, HANDLE& hProcess, DWORD pid);
bool PackageUp(HWND hDlg, bool upxapps, ctstring& apppath);
void PackageUpDo(HWND hDlg, bool upxapps, ctstring& apppath, packDlgParms packParms, bool& okay);
void PackageUpOpt(LPCTSTR optSect, int type, iniFiles& discv, tstrings& hooks, tstrings& modls, tstrings& incls);
void PackageUpOpt(tstrings& hooks, tstrings& inits, tstrings& modls, tstrings& rincs, tstrings& fincs, tstrings& pincs, bool full, bool part, bool init, bool regTokens);
bool PackageUpRT(ctstring& to, bool bestrt, bool useNoA, bool useShl, bool useReg, bool useWFS, bool useDrv);
bool PickInstalled(HWND hDlg, tstring& apppath, tstring& appexpath);
bool PickInstalled(HWND hDlg, LPCTSTR fndpath, tstring& apppath, tstring& appexpath);
void RunPortable(HWND hDlg, tstring& apppath, int64& appsiz, vervals& appver, tstring& appmd5, bool& appzip, tstrings& appcfgs, iniFiles& discv, bool& goodPath, runMode runmode, ctstring& runcfg=_T(""));
void SetExplicits(const captures& probs, ctstrings& _rexcs, ctstrings& _rincs, ctstrings& _fexcs, ctstrings& _fincs);

extern void QwksDlgUpdateList();

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK PortDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool     goodPath  = false;
	static bool     okayd     = false;
	static BYTE     installr  = 2;
//	static BYTE     apponsys  = 2;
	static BYTE     apponsys  = 0; // turn off by default since may cause probs for newbies
	static bool     keepdata  = false;
	static bool     keepdiscv = false;
	static bool     appzip    = false;
	static int64    appsiz    = 0;
	static tstring  apppath, appmd5;
	static tstrings appcfgs;
	static vervals  appver;
	static iniFiles discv;

	BOOL   ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			okayd = false;
			ret   = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			SetDlgItemText  (hDlg, IDC_APPPATH,   main::LoadText(IDS_ERRNOSEL).c_str());
			dialog::BtnCheck(hDlg, IDC_INSTALLER, &installr);
			dialog::BtnCheck(hDlg, IDC_APPONSYS,  &apponsys);
			dialog::BtnCheck(hDlg, IDC_KEEPDATA,  &keepdata);
			dialog::BtnCheck(hDlg, IDC_KEEPDISCV, &keepdiscv);
			DragAcceptFiles (hDlg, TRUE);

			{
/*				HWND     hList =   GetDlgItem (hDlg, IDC_SELAPPLIST);
				LVCOLUMN lvc   = { LVCF_TEXT,  0, 0, _T("Path") };
				LVITEM   lvi   = { LVIF_TEXT,  0, 0, 0, 0, _T("C:\\myDownloads") };
				ListView_InsertColumn  (hList, 0, &lvc);
				ListView_InsertColumn  (hList, 0, &lvc);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_InsertItem    (hList,    &lvi);
				ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE_USEHEADER);
				ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT);
//				ListView_SetBkColor    (hList, RGB(255, 255, 255));
//				SetWindowLong(hList, GWL_STYLE, GetWindowLong(hList, GWL_STYLE) | WS_CLIPSIBLINGS);
*/
				if( !gAppDirs.size() )
				{
					EnableWindow(GetDlgItem(hDlg, IDC_SELAPPDROP), FALSE);
					ShowWindow  (GetDlgItem(hDlg, IDC_SELAPPDROP), SW_HIDE);
				}
			}

			LoadLibrary(_T("..\\Runtime\\unzip32.dll"));

//			if( gProps.reuseApp       &&
			if( gProps.lastApp.size() && path::Exists(gProps.lastApp) )
			{
				SendMessage(hDlg, WM_QUICKSEL, 0, 0);
			}
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_QUICKSEL:
		{
			tstring titl = (gProps.lastQwk.size() ? gProps.lastQwk : _T("<new>")) + _T(" - ") + gRuntime.apptitl;
			tstring path =  gProps.lastApp.c_str();

			SetWindowText(GetParent(hDlg), titl.c_str());

			if( goodPath = CheckPath(hDlg, path.c_str(), apppath, appsiz, appver, appmd5, appzip, appcfgs) )
			{
				dialog::BtnCheck(hDlg, IDC_KEEPDATA,  true);
				dialog::BtnCheck(hDlg, IDC_KEEPDISCV, true);
			}
			else
			{
				SetDlgItemText  (hDlg, IDC_APPPATH,   main::LoadText(IDS_ERRNOSEL).c_str());
				apppath = _T("");
				appmd5  = _T("");
				appsiz  = 0;
				appzip  = false;
				appver.clear();
			}
		}
		break;

	case WM_DROPFILES:
		{
			tchar pDrop[MAX_PATH];
			HDROP hDrop = (HDROP)wParam;
			int   nDrop =  DragQueryFile(hDrop, 0xFFFFFFFF, 0, 0);

			for( int d = 0; d < nDrop; d++ )
			{
				pDrop[0] = _T('\0');
				DragQueryFile(hDrop, d, pDrop, SIZEOF(pDrop));

				tchar ext[_MAX_EXT];
				string::split(pDrop, NULL, NULL, NULL, ext);

				if( _tcsicmp(ext, _T(".lnk")) == 0 )
				{
					tstring sDrop = pDrop;
					shell::GetLinkInfo(sDrop, &sDrop, NULL, NULL, NULL, NULL, NULL);
					_tcscpy(pDrop, sDrop.c_str());
				}

				goodPath = CheckPath(hDlg, pDrop, apppath, appsiz, appver, appmd5, appzip, appcfgs);
			}

			DragFinish(hDrop);
		}
		break;

	case WM_INITMENUPOPUP:
		{
			if( HIWORD(lParam) ) break; // window menu
			if( LOWORD(lParam) ) break; // only mucking with File menu for now

			size_t   i;
			tstrings cfgs;
			UINT     citem   =   CFGITEMS;
			HMENU    hMenu   =  (HMENU)wParam;
			UINT     state   =   apppath.size() ? MF_ENABLED : MF_GRAYED;
			UINT     enable  =   MF_BYCOMMAND | state;
			UINT     cflags  =   MF_STRING    | state;
			UINT     items[] = { ID_NO_RUNNING, IDC_PACKAGE, ID_RUN_NORMALLY, ID_RUN_OPTIMIZED, ID_NO_DISCOVERY, ID_FILE_RUN_DEFAULT };

			for( i = 0; i < SIZEOF(items); i++ )
				EnableMenuItem(hMenu, items[i], enable);

			if( apppath.size() )
				cfgs = appcfgs;
			else
				GetConfigs(apppath.c_str(), cfgs);

			hMenu = GetSubMenu(hMenu, 8);
			i     = citem;
			while(  DeleteMenu(hMenu, i++, MF_BYCOMMAND) );

			if( cfgs.size() )
			{
				for( size_t c = 0; c < cfgs.size(); c++ )
				{
					if( cfgs[c].size() )
					{
						if( cfgs[c].at(0) == _T('_') )
							cfgs[c]       =  _T("Generic") + cfgs[c];
						AppendMenu(hMenu, cflags, citem++,   cfgs[c].c_str());
					}
				}
			}
			else
				AppendMenu(hMenu, MF_STRING | MF_GRAYED, citem, _T("<empty>"));
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_INSTALLER:
					case IDC_APPONSYS:
					case IDC_KEEPDATA:
					case IDC_KEEPDISCV:
						{
							dialog::BtnCheck(hDlg, ctlID);
						}
						break;

					case IDC_SELAPP:
						{
							static LPCTSTR typs[] =
							{
								_T("Supported Files (*.exe, *.scr, *.zip)"),
								_T("Applications (*.exe)"),
								_T("Screen savers (*.scr)"),
								_T("Zip archives (*.zip)")
							};
							static LPCTSTR exts[] =
							{
								_T("*.exe;*.scr;*.zip"),
								_T("*.exe"),
								_T("*.scr"),
								_T("*.zip")
							};

							tstring ttl  = main::LoadText(IDS_SELECTAPP);
							tstring dir  = apppath.size() ? apppath : gRuntime.dir + _T("\\..");
							tstring fnm  = _T("");
							tstring path = main::GetOpenFile(hDlg, typs, exts, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true);

							if( path.size() )
							{
								goodPath = CheckPath(hDlg, path.c_str(), apppath, appsiz, appver, appmd5, appzip, appcfgs);
								dir      = string::split(path, true, true);

								if( std::find(gAppDirs.begin(), gAppDirs.end(), dir) == gAppDirs.end() )
								{
									gAppDirs.push_back(dir);
									std::sort  (gAppDirs.begin(), gAppDirs.end());
									std::unique(gAppDirs.begin(), gAppDirs.end());
								}
							}
						}
						break;

					case IDC_SELAPPDROP:
						{
/*							HWND hList    = GetDlgItem(hDlg, IDC_SELAPPLIST);
							BOOL listHide = IsWindowVisible (hList);
							BOOL listEnab = EnableWindow    (hList, !listHide);
							BOOL listShow = ShowWindow      (hList,  listHide ? SW_HIDE : SW_SHOW);
							if( !listHide ) BringWindowToTop(hList);
							if( !listHide ) SetFocus        (hList);
//							if( !listHide ) RedrawWindow    (hList,  NULL, NULL, RDW_ERASE | RDW_FRAME | RDW_INTERNALPAINT | RDW_INVALIDATE | RDW_UPDATENOW);
*/
							RECT  r;
							HMENU hPop = CreatePopupMenu();
							HWND  hBtn = GetDlgItem(hDlg, IDC_SELAPP);
							UINT  flgs = TPM_NONOTIFY | TPM_RETURNCMD;

							for( size_t p = 0; p < gAppDirs.size(); p++ )
								AppendMenu(hPop, MF_STRING, p+1, gAppDirs[p].c_str());

							GetWindowRect(hBtn, &r);

							int item = TrackPopupMenu(hPop, flgs, r.left, r.bottom, 0, hDlg, NULL);

							DestroyMenu(hPop);

							if( item )
							{
								tstring mrupath = gAppDirs[item-1];
								tstring savpath = apppath;
								apppath         = mrupath;

								SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDC_SELAPP, BN_CLICKED), (LPARAM)hBtn);

								if( apppath == mrupath )
									apppath =  savpath;

							}
						}
						break;

					case IDC_SELQUICKIE:
						{
							tstring appexpath = apppath;
							if( PickInstalled(hDlg, apppath, appexpath) )
							{
								tstring path  = apppath;
								goodPath = CheckPath(hDlg, path.c_str(), apppath, appsiz, appver, appmd5, appzip, appcfgs);
							}
						}
						break;

					case ID_RUN_NORMALLY:
						{
							RunPortable(hDlg, apppath, appsiz, appver, appmd5, appzip, appcfgs, discv, goodPath, rmNormally);
						}
						break;

					case ID_FILE_RUN_DEFAULT:
						{
							RunPortable(hDlg, apppath, appsiz, appver, appmd5, appzip, appcfgs, discv, goodPath, rmNormally, gProps.config);
						}
						break;

					case ID_NO_RUNNING:
						{
							RunPortable(hDlg, apppath, appsiz, appver, appmd5, appzip, appcfgs, discv, goodPath, rmDiscvLoad);

							if( discv.empty() )
							{
//								main::ErrorMsg(hDlg, NULL, IDS_ERRDISCV2);
								help::GetHelp(hDlg, IDC_BUILD, IDS_ERRDISCV2);
							}
						}
						break;

					case ID_RUN_OPTIMIZED:
					case ID_NO_DISCOVERY:
						{
//							main::ErrorMsg(hDlg, NULL, IDS_ERRNOIMPL);
							help::GetHelp(hDlg, IDC_BUILD, IDS_ERRNOIMPL);
						}
						break;

					case IDC_PACKAGE:
						{
							tstrings fnds;
							LPCTSTR  exts[] = { _T(".exe"), _T(".scr") };
							tstring  path   =   gRuntime.dir + main::QuickDir(true);
							bool     okay   =   main::FindFiles(path.c_str(), exts, SIZEOF(exts), false, fnds) &&
												path::IsDir(path+JPESHPTH) && apppath.size() > 0;
							if( okay )
							{
								PackageUp(hDlg, gProps.upxApps, apppath);
							}
							else
							{
//								main::ErrorMsg(hDlg, NULL, IDS_ERRNOPKG);
								help::GetHelp(hDlg, IDC_PACKAGE, IDS_ERRNOPKG);
							}
						}
						break;

					case IDOK:
					case IDCANCEL:
					case IDC_BUILD:
						{
							if( okayd == false )
							{
								okayd =  true;
								SendMessage(GetParent(hDlg), uMsg, wParam, lParam);

								if( ctlID == IDC_BUILD )
								{
									if( goodPath )
									{
										if( appzip )
											PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(ID_RUN_NORMALLY, 0), 0);
										else
										{
											RECT  r;
											HMENU hMenu = LoadMenu(GetModuleHandle(NULL), MAKEINTRESOURCE(IDR_POPUPS));
											HMENU hSub  = GetSubMenu(hMenu, 1);
											GetWindowRect (hCtl, &r);
											TrackPopupMenu(hSub, 0, r.left, r.bottom, 0, hDlg, NULL);
											DestroyMenu   (hMenu);
										}
									}
									else
									{
//										main::ErrorMsg(hDlg, NULL, IDS_ERRNOPATH);
										help::GetHelp(hDlg, IDC_BUILD, IDS_ERRNOPATH);
									}
								}

								okayd = false;
							}
						}
						break;

					default:
						{
							if( ctlID >= CFGITEMS )
							{
								size_t cfg = ctlID - CFGITEMS;

								if( (int)cfg >= 0 && cfg < appcfgs.size() )
									RunPortable(hDlg, apppath, appsiz, appver, appmd5, appzip, appcfgs, discv, goodPath, rmNormally, appcfgs[cfg]);
							}
						}
						break;
					}
				}
				break;
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CleanQuickie(HWND hDlg, bool setCursor);
void RunItPortable01(ctstring& apppath, LPCTSTR appfnm);
void RunItPortable02(LPCTSTR appfnm, ctstring& appname, int64 appsiz, cvervals& appver, ctstring& appmd5, ctstring& appcfg);
void RunItPortable03(ctstring& appexpath, ctstring& jpertpath, ctstring& inirtpath);
void RunItPortable04();
void RunItPortable05(LPCTSTR appfnm);
void RunItPortable06(iniFiles& discv, captures& capts);
bool RunItPortable07(HWND hDlg, bool promptme, LPCTSTR appdrv, LPCTSTR appdir, LPCTSTR appfnm, ctstring& qkjpepfdir, captures& capts);

// ----------------------------------------------------------------------------
void RunPortable(HWND hDlg, tstring& apppath, int64& appsiz, vervals& appver, tstring& appmd5, bool& appzip, tstrings& appcfgs, iniFiles& discv, bool& goodPath, runMode runmode, ctstring& runcfg)
{
	tstring appexpath = apppath;

	if( !path::Exists(appexpath) )
	{
		main::ErrorMsg(hDlg, NULL, IDS_ERRAPP, true);
//		promptme = !gProps.noPrompts;
		return;
	}

	tchar   appdrv[_MAX_DRIVE], appdir[_MAX_DIR], appfnm[_MAX_FNAME], appext[_MAX_EXT];
	string::split(appexpath, appdrv, appdir, appfnm, appext);

	tstring qkjpedir   = gRuntime.dir + main::QuickDir(true) + JPESHPTH;
	tstring qkjpepfdir = qkjpedir     + CHILDDIR + _T("ProgramFiles");
	BYTE    installr   = dialog::BtnCheck(hDlg, IDC_INSTALLER);
	BYTE    apponsys   = dialog::BtnCheck(hDlg, IDC_APPONSYS);
	bool    keepdata   = dialog::BtnCheck(hDlg, IDC_KEEPDATA);
	bool    keepdiscv  = dialog::BtnCheck(hDlg, IDC_KEEPDISCV);
	bool    quickapp   = _tcsnicmp(apppath.c_str(), qkjpepfdir.c_str(), qkjpepfdir.size()) == 0;
	bool    archived   = _tcsicmp(appext, _T(".zip")) == 0;
	bool    promptme   = !gProps.noPrompts;

	job      runs;
	captures probs;

	if( archived )
	{
		if( !keepdata && !CleanQuickie(hDlg, true) ) return;

//		installr = true;
		installr = 1;
		RunItPortable01(apppath, appfnm);
	}
	else
	{
		tstring appcfg    = runcfg.size()   ? runcfg : gProps.config;
		tstring appname   = tstring(appfnm) + appext;
		tstring jplfrpath = gRuntime.dir    + CHILDDIR + (JPESHORT _T("Portable.exe"));
		tstring jpltopath = gRuntime.dir    + main::QuickDir(true, true) + appname;
		tstring jpertpath = gProps.dllPath  + CHILDDIR + JPEDLLNM;
		tstring appwkpath = tstring(appdrv) + appdir;
		bool    shocfgs   = appcfgs.size()  > 0 && runmode != rmDiscvLoad && !runcfg.size();

		if( shocfgs && gProps.useDefault )
		{
			shocfgs =  false;
			size_t  c, n = appcfgs.size();

			for( c = 0; c < n; c++ )
			{
				if( appcfgs[c].size() && appcfgs[c][0] != _T('_') )
				{
					shocfgs = true;
					break;
				}
			}
		}

//		if( appcfgs.size() )
		if( shocfgs )
		{
			cfgsDlgParms  parms;
			parms.useD    = true;
			parms.cfgs    = appcfgs;
			HMODULE  hMod = GetModuleHandle(NULL);
			bool     okay = DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_CONFIGS), hDlg, CfgsDlgProc, (LPARAM)&parms) == IDOK;
			if(     !okay ) return;

			if( parms.cfgs.size() == 1 )
				appcfg    = parms.cfgs.front();
		}

		bool imadeconf = appcfg == gProps.config || appcfg.empty() || (appcfg.size() && appcfg[0] == _T('_'));

		if( runmode != rmDiscvLoad )
		{
			main::SetCursor(true);

			if( !keepdata && !CleanQuickie(hDlg, false) )
			{
				main::SetCursor(false);
				return;
			}

			if( !CopyFile(jplfrpath.c_str(), jpltopath.c_str(), FALSE) )
			{
				main::ErrorMsg(hDlg, NULL, IDS_ERRJPE, true);
				main::SetCursor(false);
				promptme = !gProps.noPrompts;
				return;
			}

			if( !path::Exists(jpltopath) )
			{
				main::ErrorMsg(hDlg, NULL, IDS_ERRJPE, true);
				main::SetCursor(false);
				promptme = !gProps.noPrompts;
				return;
			}

			ChgLauncher(jpltopath, appexpath, appfnm);

			tstring inifrpath = gRuntime.dir +  CONFGDIR  + appcfg + _T(".ini");
			tstring initopath = gRuntime.dir +  main::QuickDir(true, true) + appfnm + _T("_jauntePE.ini");
			tstring inirtpath = tstring(_T(".") CHILDDIR) + appfnm + _T("_jauntePE.ini");
//			bool    imadeconf = appcfg == gProps.config;
//			bool    imadeconf = appcfg == gProps.config || appcfg.empty() || (appcfg.size() && appcfg[0] == _T('_'));

			if( !CopyFile(inifrpath.c_str(), initopath.c_str(), FALSE) )
			{
				main::ErrorMsg(hDlg, NULL, IDS_ERRPDINI, true);
				main::SetCursor(false);
				promptme = !gProps.noPrompts;
				return;
			}

			profile::SetIni(initopath);

			if( imadeconf )
				RunItPortable02(appfnm, appname, appsiz, appver, appmd5, appcfg);

			RunItPortable03(appexpath, jpertpath, inirtpath);

			if( apponsys )
				RunItPortable04();

			if( keepdata && !keepdiscv )
				RunItPortable05(appfnm);

			main::SetCursor(false);
		}

		tstrings keys, rexcs, rincs, fexcs, fincs;

		// NEED TO NOT JUST TEST AGAINST EXCLUDES/INCLUDES,
		// SINCE MAY NOT SHOW PROBLEMS THAT GOT INTO THE REG/WFS

//		profile::ValGet(_T("RegistryExclude"),   keys, rexcs);
//		profile::ValGet(_T("RegistryInclude"),   keys, rincs);
//		profile::ValGet(_T("FilesystemExclude"), keys, fexcs);
//		profile::ValGet(_T("FilesystemInclude"), keys, fincs);

//		if( !LaunchJPL(hDlg, jpltopath, appwkpath, appcfg, installr, imadeconf, promptme, apppath, appexpath, appfnm, rexcs, rincs, fexcs, fincs, discv, runs, probs, mode) )
/*		if( LaunchJPL(hDlg, jpltopath, appwkpath, appcfg, installr, imadeconf, promptme, apppath, appexpath, appfnm, rexcs, rincs, fexcs, fincs, discv, runs, probs, runmode) )
		{
			// trigger the Quickies list's repopulation

			tchar   temp[MAX_PATH];
			tstring qdir = gRuntime.dir + QUICKDIR;
			if( GetTempFileName(qdir.c_str(), JPEAPPNM, 0, temp) )
				DeleteFile(temp);
		}
		else
			return;*/

		bool okay = LaunchJPL(hDlg, jpltopath, appwkpath, appcfg, installr, imadeconf, promptme, apppath, appexpath, appfnm, rexcs, rincs, fexcs, fincs, discv, runs, probs, runmode);
		if( !okay ) return;

		if( installr && gProps.delInsts )
		{
			tstring    initopath = gRuntime.dir +  main::QuickDir(true, true) + appfnm + _T("_jauntePE.ini");
			DeleteFile(jpltopath.c_str());
			DeleteFile(initopath.c_str());
			RunItPortable05(appfnm);
		}

		{
			// trigger the Quickies list's repopulation

			tchar   temp[MAX_PATH];
			tstring qdir = gRuntime.dir + QUICKDIR;

			if( GetTempFileName(qdir.c_str(), JPEAPPNM, 0, temp) )
				DeleteFile(temp);
		}
	}

	if( installr )
	{
		if( PickInstalled(hDlg, apppath, appexpath) )
		{
			tstring path = apppath;
			goodPath = CheckPath(hDlg, path.c_str(), apppath, appsiz, appver, appmd5, appzip, appcfgs);
		}

		return;
	}

	if( promptme )
	{
		if( quickapp )
		{
			if( main::ErrorMsg(hDlg, NULL, IDS_READYPKG, false, MB_YESNO | MB_ICONQUESTION) == IDYES )
			{
				PackageUp(hDlg, gProps.upxApps, apppath);
			}

			promptme = !gProps.noPrompts;
		}
		else
		{
			if( main::ErrorMsg(hDlg, NULL, IDS_READYAPP, false, MB_YESNO | MB_ICONQUESTION) == IDYES )
			{
				promptme = !gProps.noPrompts;

				main::SetCursor(true);

				tchar   prgdir[MAX_PATH];
				SHGetSpecialFolderPath(NULL, prgdir, CSIDL_PROGRAM_FILES, FALSE);
				bool    prgapp = _tcsnicmp(apppath.c_str(), prgdir, _tcslen(prgdir)) == 0;
				tstring newpath;

				if( prgapp )
				{
					// need to find the app's main Program Files dir and then
					// copy over all of its contents and sub-dirs

					CreateDirectory(qkjpepfdir.c_str(), NULL);
				}
				else
				{
					tstring qknewdir = qkjpepfdir + CHILDDIR + appfnm;
					newpath          = qknewdir   + CHILDDIR + appfnm + appext;

					CreateDirectory(qkjpepfdir.c_str(), NULL);
					CreateDirectory(qknewdir.c_str(),   NULL);

					CopyFile(apppath.c_str(), newpath.c_str(), FALSE);
				}

				// NOTE: NEED TO RUN THROUGH DISCOVERED WFS LIST HERE AND COPY ANY
				//       USED FILES AS WELL, EXCEPT FOR THOSE KNOWN TO BE PART OF
				//       THE SYSTEM, I.E., AN "EXCLUDE FROM PACKAGING" LIST
				//       SHOULD ALSO GIVE USER OPPORTUNITY TO NOT COPY FILES SO
				//       NON-MS WINDOWS SYSTEM FILES CAN BE ADDED TO THE
				//       "EXCLUDE FROM PACKAGING" LIST

				captures capts;
				RunItPortable06(discv, capts);

				if( capts.size() )
				{
					bool okay = RunItPortable07(hDlg, promptme, appdrv, appdir, appfnm, qkjpepfdir, capts);
					if( !okay ) newpath = _T(""); // user cancelled - don't pick Quickie app
				}

				if( newpath.size() )
				{
					PickInstalled(hDlg, newpath.c_str(), apppath, appexpath);
					tstring path = apppath;
					goodPath = CheckPath(hDlg, path.c_str(), apppath, appsiz, appver, appmd5, appzip, appcfgs);
				}
			}

			promptme = !gProps.noPrompts;
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CleanQuickie(HWND hDlg, bool setCursor)
{
	if( setCursor ) main::SetCursor(true);
	tstring path =  gRuntime.dir + main::QuickDir(true);
	bool    okay =  main::CleanDir(path.c_str());
	DWORD   errc =  GetLastError();
	if( setCursor ) main::SetCursor(false);
	SetLastError(errc);
	if(    !okay )  main::ErrorMsg(hDlg, NULL, IDS_ERRSCRUB, true);
//	promptme = !gProps.noPrompts;
	return  okay;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RunItPortable01(ctstring& apppath, LPCTSTR appfnm)
{
	tstring  jdir = gRuntime.dir + main::QuickDir(true) + JPESHPTH;
	tstring  pdir = jdir         + CHILDDIR + _T("ProgramFiles");
	tstring  zdir = pdir         + CHILDDIR + appfnm;
	tstrings fnds;

	CreateDirectory(jdir.c_str(), NULL);
	CreateDirectory(pdir.c_str(), NULL);
	CreateDirectory(zdir.c_str(), NULL);

	zip::UnZipToDirectory(apppath.c_str(), zdir.c_str(), true);

	main::FindFiles(zdir.c_str(), NULL, 0, false, fnds);

	if( fnds.size() == 1 && path::IsDir(fnds[0]) ) // archive had a root dir
	{
		tstring home = fnds[0].substr(fnds[0].rfind(CHILDDIR)+1);
		tstring to1  = pdir + CHILDDIR + JPESHORT + JPESHORT + JPESHORT;
		tstring from = to1  + CHILDDIR + home;
		tstring to2  = pdir + CHILDDIR + home;

		MoveFile(zdir.c_str(), to1.c_str()); // rename to a unique temp
		MoveFile(from.c_str(), to2.c_str()); // move into Program Files
		RemoveDirectory(to1.c_str());        // get rid of empty temp
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RunItPortable02(LPCTSTR appfnm, ctstring& appname, int64 appsiz, cvervals& appver, ctstring& appmd5, ctstring& appcfg)
{
	tchar      sizestr[16];
	_sntprintf(sizestr, SIZEOF(sizestr), _T("%I64i"), appsiz);
	tstring    cfg = appcfg.size() ? appcfg.substr(1) : _T("unknown");

	profile::ValOut(_T("Build"));
	profile::ValOut(_T("Description"),  tstring(appfnm) + _T(" portablization"));
	profile::ValOut(_T("Applications"), appfnm);
//	profile::ValOut(_T("Usage"),        _T("This configuration was auto-generated by ") + gRuntime.apptitl + _T("."));
	profile::ValOut(_T("Usage"),        _T("An application-specific configuration created from the ") + cfg + _T(" generic configuration."));
	profile::ValOut();

	profile::ValOut(_T("BuildApps"));
	profile::ValOut(_T("1"),            appname);
	profile::ValOut();

	profile::ValOut(_T("BuildVers\\") + appname + _T("\\1"));
	profile::ValOut(_T("FileSize"),     sizestr);

	for( cvervalIt vIt = appver.begin(); vIt != appver.end(); ++vIt )
	{
		if( vIt->second.size() )
			profile::ValOut(WCHARTOTCHAR(vIt->first), WCHARTOTCHAR(vIt->second));
	}

	profile::ValOut(_T("Checksum"),     appmd5);
	profile::ValOut();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RunItPortable03(ctstring& appexpath, ctstring& jpertpath, ctstring& inirtpath)
{
	profile::ValOut(_T("Launch"));
	profile::ValOut(_T("Path"),          appexpath);
	profile::ValOut(_T("JPERuntime"),    jpertpath);
	profile::ValOut(_T("JPERuntimeIni"), inirtpath);
	profile::ValOut(_T("JobIni"),        _T(".") JPESHDIR _T("%appname%_job.ini"));
	profile::ValOut();

	tstring  regTokens;
	profile::ValGet(_T("Redirection"),   _T("RegTokens"), regTokens);
	if( regTokens.size() == 0 )
		regTokens        =  gProps.regTokens;

	profile::ValOut(_T("Redirection"));
	profile::ValOut(_T("Logging"),       _T("1"));
	profile::ValOut(_T("LogFuncs"),      _T("1"));
	profile::ValOut(_T("LogPath"),       _T(".") JPESHDIR _T("%appname%%date%%time%%pid%.log"));
	profile::ValOut(_T("Discovery"),     _T("2"));
	profile::ValOut(_T("DiscoveryPath"), _T(".") JPESHDIR _T("%appname%%date%%time%%pid%_discovery.log"));
	profile::ValOut(_T("IdentMode"),     gProps.identMode);
	profile::ValOut(_T("UseIcon"),       gProps.useIcon);
	profile::ValOut(_T("ModFrame"),      gProps.modFrame);
	profile::ValOut(_T("FlashDisco"),    gProps.flashDisco);
	profile::ValOut(_T("IconDisco"),     gProps.iconDisco);
	profile::ValOut(_T("InnerColor"),    gProps.innerColor);
	profile::ValOut(_T("OuterColor"),    gProps.outerColor);
//	profile::ValOut(_T("RegTokens"),     gProps.regTokens);
	profile::ValOut(_T("RegTokens"),     regTokens);
	profile::ValOut(_T("ExcludeAppDir"), _T("0"));
	profile::ValOut();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RunItPortable04()
{
	// ignore system special folder's contents
	profile::ValOut(_T("FilesystemIgnore"));

	if( !profile::ValNbr() )
	{
		static int folders[] =
		{
			/*
//			26, // user app data
//			38, // program files
			22, // all user's start menu
			25, // all user's desktop
			31, // all user's favorites
			35, // all user's app data
			38, // program files
			40, // user profile
			45, // all user's templates
			46, // all user's documents
			*/

			38, // program files

			22, // all user's start menu
			25, // all user's desktop
			31, // all user's favorites
			35, // all user's app data
			45, // all user's templates
			46, // all user's documents

			0,  // user virtual desktop
			5,  // user documents
			12, // user virtual documents
			16, // user desktop
			26, // user app data
			28, // user local app data

			6,  // user favorites
			8,  // user recent
			9,  // user sendto
			11, // user start menu
			21, // user templates

			32, // user local inet cache
			33, // user inet cookies
			34  // user local inet history
		};

		tstring  nam, val;
		for( size_t f = 0; f < SIZEOF(folders); f++ )
		{
			nam = string::totstr((int)f+1);
			val = _T("%") + string::totstr(folders[f]) + _T("%\\*.*");
			profile::ValOut(nam, val);
		}

		profile::ValOut();
	}

/*	// ignore some of the system registry's contents
	// (need ability to allow user to add to this list)
	profile::ValOut(_T("RegistryIgnoreInclude"));
	profile::ValOut(_T("1"), _T("HKEY_CURRENT_USER\Software\\*.*"));
	profile::ValOut();
	profile::ValOut(_T("RegistryIgnoreExclude"));
	profile::ValOut(_T("1"), _T("HKEY_CURRENT_USER\Software\\Classes"));
	profile::ValOut(_T("2"), _T("HKEY_CURRENT_USER\Software\\Microsoft"));
	profile::ValOut(_T("3"), _T("HKEY_CURRENT_USER\Software\\ODBC"));
	profile::ValOut(_T("4"), _T("HKEY_CURRENT_USER\Software\\Policies"));
	profile::ValOut();*/
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RunItPortable05(LPCTSTR appfnm)
{
	tstring jobrtpath = gRuntime.dir + main::QuickDir(true) + JPESHDIR + appfnm + _T("_job.ini");
	LPCTSTR path      = jobrtpath.c_str();

	if( path::Exists(path) )
	{
		job  runs;
		bool okay = main::JobResults(main::QuickDir(), appfnm, runs, false);

		DeleteFile(path);

		if( okay )
		{
			for( runIt rIt = runs.begin(); rIt != runs.end(); ++rIt )
			{
				path   = rIt->dscini.c_str();
				if( path && *path && path::Exists(path) ) DeleteFile(path);
				path   = rIt->logini.c_str();
				if( path && *path && path::Exists(path) ) DeleteFile(path);
			}
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RunItPortable06(iniFiles& discv, captures& capts)
{
	capture    capt;
	tstring    key, val;
	ciniFileIt fIt = discv.begin(), feIt = discv.end();
	ciniDataIt dIt,  deIt;

	for( ; fIt != feIt; ++fIt )
	{
		dIt = fIt->begin(), deIt = fIt->end();

		for( ; dIt != deIt; ++dIt )
		{
			if( dIt->sect[0] < _T('0') || dIt->sect[0] > _T('9') ) continue;

			capt.reset();

			for( csectValIt vIt = dIt->data.begin(); vIt != dIt->data.end(); ++vIt )
			{
				key = vIt->key;
				val = vIt->val;

				if( key == _T("path")   ) capt.path   = val;
				if( key == _T("full")   ) capt.full   = val;
				if( key == _T("func")   ) capt.func   = val;
				if( key == _T("call")   ) capt.call   = val;
				if( key == _T("type")   ) capt.type   = _ttoi(val.c_str());
				if( key == _T("action") ) capt.action = _ttoi(val.c_str());
				if( key == _T("redir")  ) capt.redir  = val == _T("1");
			}

			capts.push_back(capt);
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool RunItPortable07(HWND hDlg, bool promptme, LPCTSTR appdrv, LPCTSTR appdir, LPCTSTR appfnm, ctstring& qkjpepfdir, captures& capts)
{
	captures copys;

	for( captureIt it = capts.begin(); it != capts.end(); ++it )
	{
//		if( it->type == 1 &&  it->func == funcs[f] && it->redir )
		if( it->type == 1 && !it->redir )
		{
			if( path::Exists(it->full) )
				copys.push_back(*it);
		}
	}

	main::SetCursor(false);

	HMODULE hMod = GetModuleHandle(NULL);
	bool    okay = DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_COPY), hDlg, CopyDlgProc, (LPARAM)&copys) == IDOK;

	if( okay )
	{
		captureIt beg = copys.begin();
		captureIt end = copys.end();

		for( captureIt cIt = beg; cIt != end; ++cIt )
		{
			if( !cIt->include )            continue;
			if( !path::Exists(cIt->full) ) continue;

			bool    dir  = path::IsDir(cIt->full);
			tstring msg  = dir ? _T("Copy this directory and all of its contents?\n\n") : _T("Copy this file?\n\n");
			msg         += cIt->full;

			if( !promptme || (promptme && main::ErrorMsg(hDlg, NULL, msg.c_str(), false, MB_YESNO) == IDYES) )
			{
				promptme  =  !gProps.noPrompts;

				if( dir )
				{
					tstring appwkpath   =  tstring(appdrv) + appdir;
					tstring dirwkpath   =  cIt->full;
					int     sa          =  appwkpath.size();
					int     sd          =  dirwkpath.size();
					if( appwkpath[sa-1] == _T('\\') )
						appwkpath       =  appwkpath.substr(0, sa-1);
					if( dirwkpath[sd-1] == _T('\\') )
						dirwkpath       =  dirwkpath.substr(0, sd-1);

//					if( stricmp(cIt->full.c_str(), appwkpath.c_str()) == 0 )
					if( _tcsicmp(dirwkpath.c_str(), appwkpath.c_str()) == 0 )
					{
						// this is the directory containing the app,
						// so it's treated as the app's Program Files dir

						main::SetCursor(true);
						tstring qknewdir = qkjpepfdir + CHILDDIR + appfnm;
//						main::CopyDir(cIt->full.c_str(), qknewdir.c_str());
						main::CopyDir(appwkpath.c_str(), qknewdir.c_str());
						main::SetCursor(false);
					}
					else
					{
						// determine if the dir is in a special dir that needs a redirected equivalent
						// if so,  create its redir'd equivalent
						// if not, where should it go? ask user
					}
				}
				else
				{
					// determine if the file is in a special dir that needs a redirected equivalent
					// if so,  create its redir'd equivalent
					// if not, where should it go? ask user
				}
			}

			promptme = !gProps.noPrompts;
		}
	}

	return okay;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CheckPath(HWND hDlg, LPCTSTR pathf, tstring& apppath, int64& appsiz, vervals& appver, tstring& appmd5, bool& appzip, tstrings& appcfgs)
{
	appcfgs.clear();

	if( !pathf || !(*pathf) ) return false;

	apppath       = pathf;
	appsiz        = 0;
	appver.clear();
	appmd5        = _T("");
	appzip        = false;

	tstring path  = pathf;
	tstring zdir  = gRuntime.dir + main::QuickDir(true, true) + _T("Zip");
	bool    okay  = path::Exists(path) && path::IsApp(path);
	bool    isZip = false;
	UINT    errID = 0;

	if( !okay )
	{
		tchar  ext[_MAX_EXT];
		string::split(path, NULL, NULL, NULL, ext);
		okay = isZip = _tcsicmp(ext, _T(".zip")) == 0 && zip::IsValid(path.c_str());
	}

	{
		tstring rpth = path::AbsToRelFile(gRuntime.profile, path);
//		main::SetDlgCtlPath(hDlg, IDC_APPPATH, path);
		main::SetDlgCtlPath(hDlg, IDC_APPPATH, rpth);
	}

	dialog::BtnCheck(hDlg, IDC_INSTALLER, (BYTE)2);
//	dialog::BtnCheck(hDlg, IDC_APPONSYS,  (BYTE)2);
	dialog::BtnCheck(hDlg, IDC_APPONSYS,  (BYTE)0); // turn off by default since may cause probs for newbies

	gProps.lastApp = path;

	if( okay )
	{
		appzip = isZip;

		if( !isZip )
		{
			appsiz = path::Size  (pathf);
			appmd5 = md5::CalcMD5(pathf, false);
			version::GetAllInfo  (pathf, appver);
		}

		GetConfigs(pathf, appcfgs);

		if( isZip )
			CheckZips(path, zdir.c_str(), errID, okay);

		if( okay )
		{
			bool isWise = false;
			BYTE instal = path::IsInstaller(path, isWise);

			if( !instal && isZip ) instal = 2;

			dialog::BtnCheck(hDlg, IDC_INSTALLER, instal);

			if( isWise )
				errID = IDS_ERRWISE;
			else
			{
				tchar   pth[MAX_PATH], dir[_MAX_DIR], fnm[MAX_PATH], ext[_MAX_EXT];
				bool    fnd = false;

				string::split(path, pth, dir, fnm, ext);
				_tcscat(pth, dir);
				_tcscat(fnm, ext);

				pth[_tcslen(pth)-1] = _T('\0'); // get rid of last slash

				gInstDirs.WaitDone();
				ctstringIt dbIt = gInstDirs.list.begin();
				ctstringIt deIt = gInstDirs.list.end();

				for( ctstringIt dIt = dbIt; dIt != deIt; ++dIt )
				{
					if( _tcsicmp(dIt->c_str(), pth) == 0 )
					{
						fnd = true;
						break;
					}
				}

				if( !fnd )
				{
					HKEY hKey = NULL;
					LONG size = 0;

					if( RegOpenKey(HKEY_LOCAL_MACHINE, REGSTR_PATH_APPPATHS, &hKey) == ERROR_SUCCESS )
					{
						if( RegQueryValue(hKey, fnm, NULL, &size) == ERROR_SUCCESS && size )
							fnd = true;

						RegCloseKey(hKey);
					}
				}

				if( fnd )
					dialog::BtnCheck(hDlg, IDC_APPONSYS, (BYTE)1);
			}
		}

		if( isZip )
		{
			main::SetCursor(true);
			okay = main::CleanDir(zdir.c_str());
			main::SetCursor(false);

			if( okay )
				RemoveDirectory(zdir.c_str());
		}
	}
	else
	{
		errID = IDS_ERRBIN32;
	}

//	main::SetDlgCtlMode(hDlg, IDC_BUILD, errID == 0);

	if( errID )
	{
		main::ErrorMsg(hDlg, NULL, errID);
//		promptme = !gProps.noPrompts;
	}

	return errID == 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CheckZips(tstring& path, LPCTSTR zdir, UINT& errID, bool& okay)
{
	main::SetCursor(true);

	CreateDirectory(zdir, NULL);
	okay = main::CleanDir(zdir);

	if( okay )
	{
		tstrings fnds;
		LPCTSTR  zips[] = { _T("*.exe"), _T("*.scr") };
		LPCTSTR  exts[] = { _T(".exe"),  _T(".scr")  };

		zip::UnZipToDirectory(path.c_str(), zdir, false, SIZEOF(zips), zips);

		if( main::FindFiles(zdir, exts, SIZEOF(exts), false, fnds) )
		{
			// TODO: need to handle multiple files case here
			//       probably isn't an installer if there is more than
			//       one executable file extracted

			path  = fnds[0];
		}
		else
		{
			errID = IDS_ERRBIN32;
			okay  = false;
		}
	}

	main::SetCursor(false);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ChgLauncher(ctstring& jpltopath, ctstring& appexpath, LPCTSTR fnm)
{
	eresource newres;
	bool      discard = false;
	bool      began   = newres.Begin(jpltopath, false);

	if( began )
	{
		version ver(appexpath);
		wstring wnm = TCHARTOWCHAR(fnm);
		wstring pro = ver.GetProductName();
//		wstring pnm = pro.size() ? pro : wnm;
		wstring dsc = ver.GetFileDescription();            // added since MS apps have app name in FD
		wstring nnm = pro.size() < dsc.size() ? pro : dsc; // and a PN of "MS Windows OS" rather than
		wstring pnm = nnm.size() ? nnm : wnm;              // than of app name
		wstring pno = newres.GetProductName();
		wstring pnn = pnm + L" Portable";

		if( !discard && pnn != pno )
		{
			bool okay = newres.ChgBeg();
			if(  okay )
			{
				bool oky1 = newres.ChgProductName(pnn);
				bool oky2 = newres.ChgDescription(pnn); // added since XP Explorer displays
				newres.ChgEnd();
			}
		}

		if( !discard )
		{
			HMODULE hModDel = LoadLibraryEx(jpltopath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
			HMODULE hModChg = LoadLibraryEx(appexpath.c_str(), NULL, LOAD_LIBRARY_AS_DATAFILE);
			bool    updOk1  = newres.DelIcons(hModDel);
			bool    updOk2  = newres.ChgIcon (hModChg, MAINRES3);
			discard         = !updOk1 || !updOk2;
			FreeLibrary(hModDel);
			FreeLibrary(hModChg);
		}

		newres.End(discard);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool GetConfigs(LPCTSTR pathf, tstrings& appcfgs)
{
	int64     fs;
	tstrings  cfgs, keys, vals, cfgs1, cfgs2;
	tstring   cs,   cn,   fv,   pv,    cfgp, sect;

	bool      isCfg = false;
	tstring   appn  = string::split(pathf, false, false, true, false);
	tstring   appf  = string::split(pathf, false, false, true, true);
	tstring   cfgm1 = _T("_*.ini");
	tstring   cfgm2 = appn.size() ? appn + cfgm1 : _T("");
	tstring   cfgd  = gRuntime.dir + CONFGPTH;
	bool      fndg  = cfgm1.size() ? main::FindFiles(cfgd.c_str(), cfgm1.c_str(), cfgs1) : false;
	bool      fndas = cfgm2.size() ? main::FindFiles(cfgd.c_str(), cfgm2.c_str(), cfgs2) : false;
	bool      found = fndg  || fndas;
	int64     appsz = found ?  path::Size(pathf) : 0;
	tstring   gcn, gfv, gpv;

	version   ver(found ? pathf : NULL);

	jpeKeyVal jkvs[] =
	{
		jkvTStr,  _T("Checksum"),       &cs,
		jkvTStr,  _T("CompanyName"),    &cn,
		jkvInt64, _T("FileSize"),       &fs,
		jkvTStr,  _T("FileVersion"),    &fv,
		jkvTStr,  _T("ProductVersion"), &pv
	};

	cfgs.insert(cfgs.end(), cfgs1.begin(), cfgs1.end());
	cfgs.insert(cfgs.end(), cfgs2.begin(), cfgs2.end());

	for( tstringIt cIt = cfgs.begin(); cIt != cfgs.end(); ++cIt )
	{
		cfgp = *cIt;
		keys.clear();
		vals.clear();
		main::GetIniSectVals(_T("BuildApps"), NULL, 0, cfgp.c_str(), keys, vals);

		if( keys.size() == 1 && _tcsicmp(keys.front().c_str(), _T("Config")) == 0 )
		{
			cfgp = cfgd + CHILDDIR + vals.front() + _T(".ini");
			keys.clear();
			vals.clear();
			main::GetIniSectVals(_T("BuildApps"), NULL, 0, cfgp.c_str(), keys, vals);
		}

		if( vals.size() == 0 )
		{
			tstring cfgfnm = string::split(cfgp.c_str(), false, false, true, false);
			appcfgs.push_back(cfgfnm);
		}

		for( tstringIt vIt = vals.begin(); vIt != vals.end(); ++vIt )
		{
			if( _tcsicmp(vIt->c_str(), appf.c_str()) == 0 )
			{
				for( int i = 1; ; i++ )
				{
					fs   = 0;
					cs   = cn = fv = pv = _T("");
					sect = _T("BuildVers\\") + *vIt + _T("\\") + string::totstr(i);
					main::GetIniSectVals(sect.c_str(), NULL, 0, cfgp.c_str(), jkvs, SIZEOF(jkvs));

					if( !cs.size() ) break;

					gcn = WCHARTOTCHAR(ver.GetCompanyName());
					gfv = WCHARTOTCHAR(ver.GetFileVersion());
					gpv = WCHARTOTCHAR(ver.GetProductVersion());

					isCfg     =  true;
					if( isCfg && fs )
						isCfg =  appsz == fs;
					if( isCfg && cn.size() )
						isCfg =  _tcsicmp(gcn.c_str(), cn.c_str()) == 0;
					if( isCfg && fv.size() )
						isCfg =  _tcsicmp(gfv.c_str(), fv.c_str()) == 0;
					if( isCfg && pv.size() )
						isCfg =  _tcsicmp(gpv.c_str(), pv.c_str()) == 0;
					if( isCfg && cs.size() )
						isCfg =  _tcsicmp(md5::CalcMD5(pathf, false).c_str(), cs.c_str()) == 0;
					if( isCfg )
					{
						tstring cfgfnm = string::split(cfgp.c_str(), false, false, true, false);
						appcfgs.push_back(cfgfnm);
						break;
					}
				}

				break;
			}
		}
	}

	return appcfgs.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool LaunchJPL(HWND hDlg, ctstring& jpltopath, ctstring& appwkpath, ctstring& appcfg, BYTE installr, bool defcfg, bool promptme, tstring& apppath, tstring appexpath, LPCTSTR fnm, ctstrings& rexcs, ctstrings& rincs, ctstrings& fexcs, ctstrings& fincs, iniFiles& discv, job& runs, captures& probs, runMode runmode)
{
	if( runmode != rmDiscvLoad )
	{
		bool ok1 = LaunchJPL(hDlg, jpltopath, appwkpath, appcfg, defcfg, promptme, fnm);
		if( !ok1 ) return false;

		bool ok2 = !promptme || (promptme && main::ErrorMsg(hDlg, NULL, IDS_LAUNCHOK, false, MB_YESNO | MB_ICONQUESTION) == IDYES);
		promptme = !gProps.noPrompts;
		if( !ok2 ) return false;
	}

	main::SetCursor(true);
	bool bad = CheckDiscovery(hDlg, fnm, rexcs, fexcs, discv, runs, probs, gProps.excTemp) && probs.size();
	main::SetCursor(false);

	if( bad )
	{
		HMODULE hMod = GetModuleHandle(NULL);
		bool    okay = DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_DISCOVER), hDlg, DiscDlgProc, (LPARAM)&probs) == IDOK;

		if( okay )
		{
			SetExplicits(probs, rexcs, rincs, fexcs, fincs);
			return LaunchJPL(hDlg, jpltopath, appwkpath, appcfg, installr, defcfg, promptme, apppath, appexpath, fnm, rexcs, rincs, fexcs, fincs, discv, runs, probs, runmode);
		}
	}

	return true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool LaunchJPL(HWND hDlg, ctstring& jpltopath, ctstring& appwkpath, ctstring& appcfg, bool defcfg, bool promptme, LPCTSTR fnm)
{
	if( promptme )
	{
		tchar     msg[1024];
		int       msgID = defcfg ? IDS_READYRUN1 : IDS_READYRUN2;
		tstring   fmt   = main::LoadText(msgID);
		tstring   cfg   = appcfg;

		if( cfg.empty() || (cfg.size() && cfg[0] == _T('_')) )
			cfg.erase(cfg.begin());

		_sntprintf(msg, SIZEOF(msg), fmt.c_str(), cfg.c_str());

		bool runit = main::ErrorMsg(hDlg, NULL, msg, false, MB_YESNO | MB_ICONQUESTION) == IDYES;
		promptme   = !gProps.noPrompts;
		if( !runit ) return false;
	}

	#ifdef _DEBUG
	bool skipapp = MessageBox(hDlg, _T("Skip running the application?"), gRuntime.appname.c_str(), MB_YESNO | MB_ICONQUESTION) == IDYES;
	#else
	bool skipapp = false;
	#endif

	STARTUPINFO         si;
	PROCESS_INFORMATION pi;

	ZeroMemory(&si, sizeof(si));
	ZeroMemory(&pi, sizeof(pi));

	BOOL ret = skipapp ? TRUE  : CreateProcess(jpltopath.c_str(), NULL, NULL, NULL, FALSE, NORMAL_PRIORITY_CLASS, NULL, appwkpath.c_str(), &si, &pi);
	bool err = skipapp ? false : ret == FALSE || pi.hProcess == NULL || pi.dwProcessId == 0;
	bool bad = false;

	if( pi.hThread )
		CloseHandle(pi.hThread);

	if( skipapp || (pi.hProcess && !err) )
	{
		if( !skipapp )
		{
			bool cand = !WatchrJPL(GetParent(hDlg), fnm, pi.hProcess, pi.dwProcessId);
		}
	}

	if( pi.hProcess )
		CloseHandle(pi.hProcess);

	if( err )
	{
		main::ErrorMsg(hDlg, NULL, IDS_LAUNCHERR);
		promptme = !gProps.noPrompts;
	}
	else
	{
		job runs;
		if( main::JobResults(main::QuickDir(), fnm, runs, false) )
		{
			for( runIt rIt = runs.begin(); rIt != runs.end(); ++rIt )
			{
				if( (rIt->stat != 3) || !rIt->stop )
				{
					main::ErrorMsg(hDlg, NULL, IDS_LAUNCHCRASH);
					promptme = !gProps.noPrompts;
					bad = true;
					break;
				}
			}
		}
	}

	return !err && !bad;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool WatchrJPL(DWORD& pid, HANDLE hProcess, bool getChild)
{
	bool waited  =  false;

	if( hProcess == NULL )
		hProcess =  OpenProcess(SYNCHRONIZE, FALSE, pid);

	if( hProcess )
	{
		WaitForSingleObject(hProcess, INFINITE);    // wait for the process to quit

		if( getChild )
			pid  =  toolhelp::GetChildProcess(pid); // get its child process's pid, if any

		CloseHandle(hProcess);

		hProcess =  NULL;
		waited   =  true;
	}
	else
	{
		if( getChild )
			pid  =  0;
	}

	return waited;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct watchDlgParms
{
	LPCTSTR fnm;
	DWORD   pid;
	HWND    hDlg;
	HWND    hList;
	int     nCols;
};

#define WM_GOODRUN WM_APP

// ----------------------------------------------------------------------------
tstring GetTime(const FILETIME& gt, bool local)
{
	FILETIME    lt;
	SYSTEMTIME  st;
	tchar       stim[1024];
	if( local ) FileTimeToLocalFileTime(&gt, &lt);
	else        lt = gt;
	FileTimeToSystemTime(&lt, &st);
	GetTimeFormat(LOCALE_USER_DEFAULT, 0, &st, NULL, stim, SIZEOF(stim));
	return     stim;
}

// ----------------------------------------------------------------------------
DWORD WINAPI WatcherThreadProc(LPVOID pParam)
{
	watchDlgParms* pWatch  =  (watchDlgParms*)pParam;
	LVITEM         lvi     = { LVIF_TEXT, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 0, 0, 0 };
	tstring        stats[] = { _T("Initializing"), _T("Starting"), _T("Running"), _T("Stopped") };
	bool           done    =   false;
	bool           first   =   true;

	int            fnmlen;
	bool           gots, same;
	job            runs, rsb4;
	runIt          rbIt, reIt, rIt;
	tstring        sfnm, sjob, spid, stat, start, exec;
	FILETIME       ct,   et,   kt,   ut;
	ULARGE_INTEGER qkt,  qut;
	tchar          txtbuf[1024];
	array<HANDLE>  hpids;
	HANDLE         hPID;

	while( !done )
	{
		done = true;
		gots = main::JobResults(main::QuickDir(), pWatch->fnm, runs, false);

		if( gots )
			first = false;
		else
		if( first )
		{
			run app;
			app.job    = 1;
			app.pid    = toolhelp::GetChildProcess(pWatch->pid);
			app.stat   = 1; // starting
			app.load   = 0;
			app.init   = 0;
			app.start  = 0;
			app.stop   = 0;
			app.dscini = tstring(pWatch->fnm) + _T(".exe");
			app.logini = _T("");
			runs.push_back(app);
		}

		same      = runs.size() == rsb4.size();
		rbIt      = runs.begin();
		reIt      = runs.end();
		lvi.iItem = 0;

		if( same )
		{
			runIt bIt = rsb4.begin();
			for(  rIt = rbIt; rIt != reIt; ++rIt, ++bIt )
			{
				same = rIt->job  == bIt->job  && rIt->pid   == bIt->pid   &&
					   rIt->stat == bIt->stat && rIt->load  == bIt->load  &&
					   rIt->init == bIt->init && rIt->start == bIt->start &&
					   rIt->stop == bIt->stop;
				if( !same ) break;
			}
		}

		hpids.clear();

		if( !same )
		{
			ListView_DeleteAllItems(pWatch->hList);
			rsb4 = runs;
		}

		for( rIt = rbIt; rIt != reIt; ++rIt )
		{
			if( (rIt->stat == 3) && rIt->stop ) continue;

			hPID = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_INFORMATION, FALSE, rIt->pid);
			if( !hPID ) continue;

			done = false;
			hpids.push_back(hPID);
			GetProcessTimes(hPID, &ct, &et, &kt, &ut);

			if( !same )
			{
				_sntprintf(txtbuf, SIZEOF(txtbuf), _T("yyyymmddhhmmss%d_discovery"), rIt->pid);

				fnmlen      = _tcslen(txtbuf);
				sfnm        =  string::split (rIt->dscini, false, false, true, false);
				sfnm        =  sfnm.substr(0, sfnm.size()-fnmlen);
				sjob        =  string::totstr((ulong)rIt->job);
				spid        =  string::totstr((ulong)rIt->pid);
				stat        =  stats[rIt->stat];
				start       =  GetTime(ct, true);
				lvi.pszText = (LPTSTR)sfnm.c_str();

				ListView_InsertItem (pWatch->hList, &lvi);
				ListView_SetItemText(pWatch->hList,  lvi.iItem, 1, (LPTSTR)sjob .c_str());
				ListView_SetItemText(pWatch->hList,  lvi.iItem, 2, (LPTSTR)spid .c_str());
				ListView_SetItemText(pWatch->hList,  lvi.iItem, 3, (LPTSTR)stat .c_str());
				ListView_SetItemText(pWatch->hList,  lvi.iItem, 4, (LPTSTR)start.c_str());
			}

			qkt.LowPart       =  kt.dwLowDateTime;
			qkt.HighPart      =  kt.dwHighDateTime;
			qut.LowPart       =  ut.dwLowDateTime;
			qut.HighPart      =  ut.dwHighDateTime;
			qkt.QuadPart     += qut.QuadPart;
			kt.dwLowDateTime  = qkt.LowPart;
			kt.dwHighDateTime = qkt.HighPart;
			exec              =  GetTime(kt, false);

			*txtbuf   = _T('\0');
			ListView_GetItemText(pWatch->hList, lvi.iItem, 5, txtbuf, SIZEOF(txtbuf));
			if( exec != txtbuf )
			ListView_SetItemText(pWatch->hList, lvi.iItem, 5, (LPTSTR)exec.c_str());
			lvi.iItem++;
		}

		if( !same )
		{
			if( ListView_GetItemCount(pWatch->hList) )
			{
				for( int c = 0; c < pWatch->nCols; c++ )
					ListView_SetColumnWidth(pWatch->hList, c, LVSCW_AUTOSIZE);
				ListView_SetColumnWidth(pWatch->hList, pWatch->nCols-1, LVSCW_AUTOSIZE_USEHEADER);
			}
		}

		if( !done )
		{
			if( hpids.size() )
			{
				int     npids = hpids.size();
				HANDLE* hPids = new HANDLE[npids];

				for( int p1 = 0; p1 < npids; p1++ )
					hPids[p1] = hpids[p1];

				int ipid = WaitForMultipleObjects(npids, hPids, FALSE, 1000);

				for( int p2 = 0; p2 < npids; p2++ )
					CloseHandle(hpids[p2]);

				delete [] hPids;

				if( ipid != WAIT_TIMEOUT )
					Sleep(250); // give the process time to update the job ini
			}
			else
			{
				if( first == false )
					done  =  true;
			}
		}
	}

//	EndDialog(pWatch->hDlg, IDOK);
	PostMessage(pWatch->hDlg, WM_GOODRUN, 0, 0);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK WatchDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HANDLE hThread = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			tstring        title  =  gRuntime.apptitl + main::GetWindowText(hDlg);
			watchDlgParms* pWatch = (watchDlgParms*)lParam;

			LPCTSTR  cols[] = { _T("Process"), _T("Job"),      _T("PID"),      _T("Status"),   _T("Start Time"), _T("CPU Time") };
			UINT     fmts[] = {  LVCFMT_LEFT,   LVCFMT_CENTER,  LVCFMT_CENTER,  LVCFMT_CENTER,  LVCFMT_CENTER,    LVCFMT_CENTER };
			LVCOLUMN lvc    = {  LVCF_TEXT, 0, 0, 0, 0, 0, 0, 0 };

			pWatch->hDlg  = hDlg;
			pWatch->hList = GetDlgItem(hDlg, IDC_LIST);
			pWatch->nCols = SIZEOF(cols);

			dialog::SetIcon(hDlg, IDI_MAIN);
			SetWindowText  (hDlg, title.c_str());

			for( size_t c1 = 0; c1 < SIZEOF(cols); c1++ )
			{
				lvc.fmt     = fmts[c1];
				lvc.pszText = (LPTSTR)cols[c1];
				ListView_InsertColumn(pWatch->hList, c1, &lvc);
			}

			DWORD     tid;
			hThread = CreateThread(NULL, 0, WatcherThreadProc, (LPVOID)lParam, 0, &tid);
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_GOODRUN:
		{
			SetWindowLong(GetDlgItem(hDlg, IDCANCEL), GWL_ID, IDOK);
			SetDlgItemText(hDlg, IDOK, _T("OK"));
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDOK:
					case IDCANCEL:
						{
							if( hThread )
							{
								TerminateThread(hThread, 0);
								CloseHandle(hThread);
							}

							EndDialog(hDlg, ctlID);
						}
						break;
					}
				}
				break;
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool WatchrJPL(HWND hWnd, LPCTSTR fnm, HANDLE& hProcess, DWORD pid)
{
	bool okay = false;
	if(  pid )  WatchrJPL(pid, hProcess, true); // wait for the launcher to quit
	if(  pid )  // non-zero pid is for the injected process
	{
		watchDlgParms parms = { fnm, pid, 0, 0, 0 };
		 okay = DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_WATCHER),
							   hWnd, WatchDlgProc, (LPARAM)&parms) == IDOK;
	}
	hProcess  = NULL;

	return okay;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace BlackWhite
{
// ----------------------------------------------------------------------------
bool BeginsWith(ctstring& str, ctstringIt& it)
{
	size_t strlen = str.size(), itlen = it->size();

	if( strlen >= itlen && _tcsnicmp(str.c_str(), it->c_str(), itlen) == 0 )
	{
		if( (strlen == itlen) || (strlen > itlen && str[itlen] == _T('\\')) )
			return true;
	}

	return false;
}

// ----------------------------------------------------------------------------
bool InList(ctstring& sect, bool begwith, const tstrings& list)
{
	bool       ret = false;
	ctstringIt bIt = list.begin(), eIt = list.end();

	if( begwith )
	{
		for( ctstringIt it = bIt; it != eIt; ++it )
		{
			if( BeginsWith(sect, it) )
			{
				ret = true;
				break;
			}
		}
	}
	else
	{
		ret = std::find(bIt, eIt, sect) != eIt;
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool IsBlack(ctstring& path, ctstrings& blackList, ctstrings& whiteList)
{
	bool   black =  blackList.size() == 1 && blackList[0] == _T("*");
	if(    black == false ) black = InList(path, true, blackList);
	if(    black )          black = InList(path, true, whiteList) == false;
	return black; // true if path is considered black
}

}; // namespace BlackWhite

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool PackageUp(HWND hDlg, bool upxapps, ctstring& apppath)
{
	packDlgParms packParms;
	packParms.type   = ptInvalid;
	packParms.name   = _T("");
	packParms.path   = _T("");
	packParms.inexe  = false;
	packParms.bestrt = false;
	packParms.optbeg = false;

	LPCTSTR  exts[] = { _T(".exe") };
	tstring  qdir   = gRuntime.dir + main::QuickDir(true);

	main::FindFiles(qdir.c_str(), exts, SIZEOF(exts), false, packParms.exes);

	if( packParms.exes.size() == 1 )
		packParms.name = string::split(*packParms.exes.begin(), false, false, true, false);

	HMODULE hMod = GetModuleHandle(NULL);
	bool    okay = DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_PACKAGEUP), hDlg, PackDlgProc, (LPARAM)&packParms) == IDOK;

	if( okay && packParms.type != ptInvalid && packParms.name.size() && packParms.path.size() )
	{
		PackageUpDo(hDlg, upxapps, apppath, packParms, okay);
	}

	return okay;
}

// ----------------------------------------------------------------------------
void PackageUpDo(HWND hDlg, bool upxapps, ctstring& apppath, packDlgParms packParms, bool& okay)
{
	main::SetCursor(true);

	if( packParms.path[packParms.path.size()-1] == _T('\\') )
		packParms.path[packParms.path.size()-1] =  _T('\0');

	if( !path::Exists(packParms.path) )
		CreateDirectory(packParms.path.c_str(), NULL);

	tstring from = gRuntime.dir   + main::QuickDir(true);
	tstring to   = packParms.path + CHILDDIR + packParms.name;

	if( !path::Exists(to.c_str()) )
		CreateDirectory(to.c_str(), NULL);

	ULARGE_INTEGER toAvail, toTotal, toFree, fromSize;

	if( GetDiskFreeSpaceEx(to.c_str(), &toAvail, &toTotal, &toFree) )
	{
		fromSize.QuadPart = main::SizeDir(from.c_str());

		if( fromSize.QuadPart >= toAvail.QuadPart )
		{
			main::ErrorMsg(hDlg, NULL, IDS_ERRFREESPACE);
//			promptme = !gProps.noPrompts;
			okay = false;
		}
	}

	if( okay )
		okay = main::CopyDir(from.c_str(), to.c_str());

//	if( okay && packParms.type != ptDiscovery )
//	if( okay && packParms.type <  ptDiscovery )
	if( okay && packParms.type != ptDiscovery && packParms.type != ptQuickies )
	{
		tstring dirtopath = to + JPESHPTH;
		bool    ok1       = main::CleanDir(dirtopath.c_str(), _T("*_job.ini"));
		bool    ok2       = main::CleanDir(dirtopath.c_str(), _T("*.log"));
		okay =  ok1 && ok2;
	}

	if( okay )
	{
		tstrings inis;
//		tchar    fnm[_MAX_FNAME], ext[_MAX_EXT], pth[MAX_PATH], exe[_MAX_FNAME];
		tchar    pth[MAX_PATH];
		LPCTSTR  exts[] = { _T(".ini") };
		bool     useReg =   false;
		bool     useWFS =   false;
		bool     useShl =   false;
		bool     useDrv =   false;
		bool     useNoA =   false;
		int      icnt   =   0;

		main::FindFiles(from.c_str(), exts, SIZEOF(exts), false, inis);

		for( tstringIt iIt = inis.begin(); iIt != inis.end(); ++iIt )
		{
			if( _tcsicmp(string::split(*iIt, false, false, true, true).c_str(), _T("Desktop.ini")) == 0 ) continue;

			GetPrivateProfileString(_T("Launch"), _T("Path"), _T(""), pth, SIZEOF(pth), iIt->c_str());
//			string::split(*iIt, NULL, NULL, fnm, ext);
//			tstring initopath = to + CHILDDIR + fnm + ext;
			tstring initopath = to + CHILDDIR + string::split(*iIt, false, false, true, true);

			if( packParms.type != ptQuickies )
			{
				tstring app       = pth;
				tstring rele1path = path::AbsToRelFile(*iIt,      app);
				tstring rele2path = path::AbsToRelFile(initopath, app);
				bool    relinpkgd = rele1path.substr(0, 2) == _T(".\\");
				tstring relexpath = relinpkgd ? rele1path : rele2path;
				tstring tokexpath = main::Tokenize(relexpath);

				if( tokexpath.size() && tokexpath[0] == _T('.') )
				{
					tstring fnm = string::split(pth, false, false, true, false);
					tokexpath   = main::Tokenize(tokexpath, fnm.c_str(), _T("%appname%"));
				}

	 			profile::SetIni(initopath);
				profile::ValOut(_T("Launch"));
				profile::ValOut(_T("Path"),          tokexpath);
				profile::ValOut(_T("JPERuntime"),    _T(".") JPESHDIR JPEDLLNM);
				profile::ValOut(_T("JPERuntimeIni"), _T(".") CHILDDIR _T("%appname%_jauntePE.ini"));
				profile::ValOut();

				profile::ValOut(_T("Redirection"));
				profile::ValOut(_T("Logging"),       _T("0"));
				profile::ValOut(_T("LogFuncs"),      _T("0"));
				profile::ValOut(_T("Discovery"),     _T("0"));
				profile::ValOut();
			}

//			if( packParms.type == ptFullOpt || packParms.type == ptPartOpt )
			if( packParms.type == ptFullOpt || packParms.type == ptPartOpt ||
//				packParms.type == ptInitOpt )
				packParms.optbeg )
			{
				job      runs;
				iniFiles discv;
				captures probs;
				tstrings keys, regexcs, regincs, wfsexcs, wfsincs, prgexcs, prgincs;
				tstring  regTokens = _T("0");
				tstring  appnm     = string::split(pth, false, false, true, false);

				// following was taken from elsewhere
				{
					// NEED TO NOT JUST TEST AGAINST EXCLUDES/INCLUDES,
					// SINCE MAY NOT SHOW PROBLEMS THAT GOT INTO THE REG/WFS

		 			profile::SetIni(initopath);
					profile::ValGet(_T("RegistryExclude"),    keys,     regexcs);
					profile::ValGet(_T("RegistryInclude"),    keys,     regincs);
					profile::ValGet(_T("FilesystemExclude"),  keys,     wfsexcs);
					profile::ValGet(_T("FilesystemInclude"),  keys,     wfsincs);
					profile::ValGet(_T("PortableRegExclude"), keys,     prgexcs);
					profile::ValGet(_T("PortableRegInclude"), keys,     prgincs);
					profile::ValGet(_T("Redirection"), _T("RegTokens"), regTokens);
				}

				CheckDiscovery(hDlg, appnm.c_str(), regexcs, wfsexcs, discv, runs, probs, gProps.excTemp);

				if( !discv.size() )
				{
//					main::ErrorMsg(hDlg, NULL, IDS_ERRDISCV1);
					tchar      msg[1024];
					tstring    fmt = main::LoadText(IDS_ERRDISCV1);
					tstring    fnm = string::split(pth, false, false, true, false);
					_sntprintf(msg, SIZEOF(msg), fmt.c_str(), fnm.c_str());
					main::ErrorMsg(hDlg, NULL, msg);
//					promptme = !gProps.noPrompts;
//					okay = false;
				}
				else
				{
					tstrings hooks, inits, modls, rincs, fincs, pincs;

					if( packParms.optbeg )
					{
						for( size_t r = 0; r < runs.size(); r++ )
						{
							inits.insert(inits.end(), runs[r].idlehks.begin(), runs[r].idlehks.end());
						}

						std::sort  (inits.begin(), inits.end());
						std::unique(inits.begin(), inits.end());
					}

//					if( packParms.type != ptInitOpt )
					if( packParms.type == ptPartOpt || packParms.type == ptFullOpt )
					{
						PackageUpOpt(_T("RegRedirs"), 0, discv, hooks, modls, rincs);
						PackageUpOpt(_T("WFSRedirs"), 1, discv, hooks, modls, fincs);
						PackageUpOpt(_T("PrcRedirs"), 2, discv, hooks, modls, pincs);
					}

//					if( packParms.type == ptPartOpt )
					if( packParms.type != ptFullOpt )
					{
						hooks.clear(); // only full optimization opts hooks and modules
						modls.clear();
					}

					if( rincs.size() && (prgexcs.size() || prgincs.size()) )
					{
						bool      include;
						bool      again = true;
						tstringIt rbIt  = rincs.begin(), reIt, rIt;

						while( again )
						{
							again = false;
							reIt  = rincs.end();

							for( rIt = rbIt; rIt != reIt; ++rIt )
							{
								include = BlackWhite::IsBlack(*rIt, regexcs, regincs) == false;

								if( include )
									include = BlackWhite::IsBlack(*rIt, prgexcs, prgincs) == false;

								if( !include )
								{
									rbIt  = rincs.erase(rIt);
									again = true;
									break;
								}
							}
						}
					}

					PackageUpOpt(hooks, inits, modls, rincs, fincs, pincs,
								 packParms.type   == ptFullOpt,
								 packParms.type   == ptPartOpt, packParms.optbeg,
								 regTokens.size() && regTokens  != _T("0"));
				}
			}

			if( packParms.bestrt )
			{
				tstring  reg1, reg2, wfs1, wfs2, shl, drv, noa;
				profile::ValGet(_T("Launch"),      _T("RedirReg"), reg1);
				profile::ValGet(_T("Registry"),    _T("Use"),      reg2);
				profile::ValGet(_T("Launch"),      _T("RedirWFS"), wfs1);
				profile::ValGet(_T("Filesystem"),  _T("Use"),      wfs2);
				profile::ValGet(_T("ShellUsage"),  _T("Use"),      shl);
				profile::ValGet(_T("CryptoDrive"), _T("Use"),      drv);
				profile::ValGet(_T("NoAnnoyers"),  _T("Use"),      noa);
				useReg = useReg || reg1 == _T("1") || reg2 == _T("1");
				useWFS = useWFS || wfs1 == _T("1") || wfs2 == _T("1");
				useShl = useShl || shl  == _T("1");
				useDrv = useDrv || drv  == _T("1");
				useNoA = useNoA || noa  == _T("1");
			}

			if( packParms.inexe && packParms.type != ptQuickies )
			{
				eresource newres;
				DWORD     sIni    = 0;
				bool      discard = false;
				BYTE*     pIni    = main::ReadFile(initopath, sIni);
				tstring   launchr = to +  CHILDDIR + string::split(apppath, false, false,  true, true);
				bool      began   = pIni  ?  newres.Begin(launchr, false) : false;
				discard           = began ? !newres.PackData(2, RT_RCDATA,  pIni,  sIni) : true;

				newres.End(discard);
				delete [] pIni;

				if( !discard )
					DeleteFile(initopath.c_str());
			}

			icnt++;
		}

		if( okay && packParms.type != ptQuickies )
			okay =  PackageUpRT(to, packParms.bestrt, useNoA, useShl, useReg, useWFS, useDrv);

		if( okay && icnt == 1 )
		{
			tstring dtopini = to + CHILDDIR  _T("Desktop.ini");
			tstring icofile = string::split(pth, false, false, true, true);

			profile::SetIni(dtopini);
			profile::ValOut(_T(".ShellClassInfo"));
			profile::ValOut(_T("IconFile"),  _T(".") CHILDDIR + icofile);
			profile::ValOut(_T("IconIndex"), _T("0"));
			profile::ValOut();

			SetFileAttributes(dtopini.c_str(), FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
			SetFileAttributes(to.c_str(), FILE_ATTRIBUTE_READONLY);
		}

		if( okay && upxapps )
		{
			tstrings exes;
			LPCTSTR  exts[] = { _T(".exe"), _T(".dll") };

			main::FindFiles(to.c_str(), exts, SIZEOF(exts), true, exes);

			for( tstringIt eIt = exes.begin(); eIt != exes.end(); ++eIt )
				main::RunUPX(eIt->c_str(), true);
		}
	}

	main::SetCursor(false);

	if( !gProps.noPrompts )
	{
		main::ErrorMsg(hDlg, NULL, okay ? IDS_MOVEPKGOK : IDS_MOVEPKGBAD);
//		promptme = !gProps.noPrompts;
	}

	if( okay )
		QwksDlgUpdateList();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool sameparent(ctstring& s1, ctstring& s2);

// ----------------------------------------------------------------------------
void PackageUpOpt(LPCTSTR optSect, int type, iniFiles& discv, tstrings& hooks, tstrings& modls, tstrings& incls)
{
	sectData  s;
	iniFileIt ifIt, ifbIt = discv.begin(), ifeIt = discv.end();

	for( ifIt = ifbIt; ifIt != ifeIt; ++ifIt )
	{
		iniDataIt sIt, bIt, dbIt = ifIt->begin(), deIt = ifIt->end();

		s.sect  =  optSect;
		sIt     =  std::find(dbIt, deIt, s);
		if( sIt == deIt ) continue;

		s.sect  =  _T("1");
		bIt     =  std::find(dbIt, deIt, s);
		if( bIt == deIt ) continue;

		tchar     nbr[16];
		tstring   key,  val,  typ = _itot(type, nbr, 10);
		sectValIt ibIt, ieIt, dIt,  pIt, tIt, fIt, cIt;
		sectValIt sbIt = sIt->data.begin(), seIt = sIt->data.end();
		iniDataIt iIt;
		sectVal   v;

		for( dIt = sbIt; dIt != seIt; ++dIt )
		{
			if( !dIt->val.size() || dIt->val == _T(" ") ) continue;

			incls.push_back(dIt->val);

			for( iIt = bIt; iIt != deIt; ++iIt )
			{
				ibIt         =  iIt->data.begin();
				ieIt         =  iIt->data.end();

				v.key        =  _T("path");
				pIt          =  std::find(ibIt, ieIt, v);
				if( pIt      == ieIt )     continue;
				if( pIt->val != dIt->val ) continue;

				v.key        =  _T("type");
				tIt          =  std::find(ibIt, ieIt, v);
				if( tIt      == ieIt )     continue;
				if( tIt->val != typ )      continue;

				v.key        =  _T("func");
				fIt          =  std::find(ibIt, ieIt, v);
				if( fIt      == ieIt )     continue;

				v.key        =  _T("call");
				cIt          =  std::find(ibIt, ieIt, v);
				if( cIt      == ieIt )     continue;

				if( fIt->val.size() && fIt->val != _T(" ") )
					hooks.push_back(fIt->val);
				if( cIt->val.size() && cIt->val != _T(" ") )
					modls.push_back(cIt->val);
			}
		}
	}
}

// ----------------------------------------------------------------------------
void PackageUpOpt(tstrings& hooks, tstrings& inits, tstrings& modls, tstrings& rincs, tstrings& fincs, tstrings& pincs, bool full, bool part, bool init, bool regTokens)
{
	if( full )
	{
		if( hooks.size() )
		{
			tstring   nbr;
			tstrings  newhks;
			tstringIt hIt, hbIt = hooks.begin(), heIt = hooks.end();

			for( hIt = hbIt; hIt != heIt; ++hIt )
			{
				if( hIt->size() && *hIt != _T(" ") )
				{
					int  lc = hIt->size() -   1;
					bool ac = hIt->at(lc) == _T('A');
					bool uc = hIt->at(lc) == _T('W');

					if( ac || uc )
					{
						tstring op = hIt->substr(0, lc) + (ac ? _T('W') : _T('A'));
						newhks.push_back(op);
					}
				}
			}

			for( hIt = newhks.begin(); hIt != newhks.end(); ++hIt )
				hooks.push_back(*hIt);

			hbIt = hooks.begin();
			heIt = hooks.end  ();
			std::sort(hbIt, heIt);
			heIt = std::unique(hbIt, heIt);

			profile::ValOut(_T("HookExclude"));
			profile::ValClr();
			profile::ValOut(_T("1"), _T("*"));
			profile::ValOut();

			profile::ValOut(_T("HookInclude"));
			profile::ValClr();

			int  h   = 1;
			for( hIt = hbIt; hIt != heIt; ++hIt )
			{
				nbr = string::totstr(h++);
				profile::ValOut(nbr, *hIt);
			}

			profile::ValOut();
		}

		if( modls.size() )
		{
			tstring   nbr;
			tstringIt mIt, mbIt = modls.begin(), meIt = modls.end();

			std::sort(mbIt, meIt);
			meIt = std::unique(mbIt, meIt);

			profile::ValOut(_T("ModuleExclude"));
			profile::ValClr();
			profile::ValOut(_T("1"), _T("*"));
			profile::ValOut();

			profile::ValOut(_T("ModuleInclude"));
			profile::ValClr();

			int  m   = 1;
			for( mIt = mbIt; mIt != meIt; ++mIt )
			{
				nbr = string::totstr(m++);
				profile::ValOut(nbr, *mIt);
			}

			profile::ValOut();
		}
	}

	if( init )
	{
		if( inits.size() )
		{
			tstring   nbr;
			tstrings  newhks;
			tstringIt iIt, ibIt = inits.begin(), ieIt = inits.end();

			for( iIt = ibIt; iIt != ieIt; ++iIt )
			{
				if( iIt->size() && *iIt != _T(" ") )
				{
					int  lc = iIt->size() -   1;
					bool ac = iIt->at(lc) == 'A';
					bool uc = iIt->at(lc) == 'W';

					if( ac || uc )
					{
						tstring op = iIt->substr(0, lc) + (ac ? _T('W') : _T('A'));
						newhks.push_back(op);
					}
				}
			}

			for( iIt = newhks.begin(); iIt != newhks.end(); ++iIt )
				inits.push_back(*iIt);

			ibIt = inits.begin();
			ieIt = inits.end  ();
			std::sort(ibIt, ieIt);
			ieIt = std::unique(ibIt, ieIt);

			profile::ValOut(_T("HookInitExclude"));
			profile::ValClr();
			profile::ValOut(_T("1"), _T("*"));
			profile::ValOut();

			profile::ValOut(_T("HookInitInclude"));
			profile::ValClr();

			int  i   = 1;
			for( iIt = ibIt; iIt != ieIt; ++iIt )
			{
				nbr = string::totstr(i++);
				profile::ValOut(nbr, *iIt);
			}

			profile::ValOut();
		}
	}

	if( full || part )
	{
		if( rincs.size() )
		{
			tstring   nbr;
			tstringIt rIt, rbIt = rincs.begin(), reIt = rincs.end();

			std::sort(rbIt, reIt);
			reIt = std::unique(rbIt, reIt, sameparent);

			profile::ValOut(_T("RegistryExclude"));
			profile::ValClr();
			profile::ValOut(_T("1"), _T("*"));
			profile::ValOut();

			profile::ValOut(_T("RegistryInclude"));
			profile::ValClr();

			int  r   = 1;
			for( rIt = rbIt; rIt != reIt; ++rIt )
			{
				nbr = string::totstr(r++);
				profile::ValOut(nbr, *rIt);
			}

			profile::ValOut();
		}
		else
		{
			profile::ValOut(_T("Launch"));
			profile::ValOut(_T("RedirReg"), _T("0"));
			profile::ValOut();
			profile::ValOut(_T("Registry"));
			profile::ValOut(_T("Use"), _T("0"));
			profile::ValOut();
		}

		if( fincs.size() )
		{
			tstring   nbr;
			tstringIt fIt, fbIt = fincs.begin(), feIt = fincs.end();

			std::sort(fbIt, feIt);
			feIt = std::unique(fbIt, feIt, sameparent);

			profile::ValOut(_T("FilesystemExclude"));
			profile::ValClr();
			profile::ValOut(_T("1"), _T("*"));
			profile::ValOut();

			profile::ValOut(_T("FilesystemInclude"));
			profile::ValClr();

			int  f   = 1;
			for( fIt = fbIt; fIt != feIt; ++fIt )
			{
				nbr  = string::totstr(f++);
				*fIt = main::PathToJPE(*fIt, _T(""));
				profile::ValOut(nbr, *fIt);
			}

			profile::ValOut();
		}
		else
		{
			profile::ValOut(_T("Launch"));
			profile::ValOut(_T("RedirWFS"), _T("0"));
			profile::ValOut();
			profile::ValOut(_T("Filesystem"));
			profile::ValOut(_T("Use"), _T("0"));
			profile::ValOut();

			if( regTokens )
			{
				profile::ValOut(_T("Redirection"));
				profile::ValOut(_T("RegTokens"), _T("0"));
				profile::ValOut();
			}
		}

		if( pincs.size() )
		{
			tstring   app, nbr;
			tstringIt pIt, pbIt = pincs.begin(), peIt = pincs.end();

			std::sort(pbIt, peIt);
			peIt = std::unique(pbIt, peIt);

			profile::ValOut(_T("ChildExclude"));
			profile::ValClr();
			profile::ValOut(_T("1"), _T("*"));
			profile::ValOut();

			profile::ValOut(_T("ChildInclude"));
			profile::ValClr();

			int  p   = 1;
			for( pIt = pbIt; pIt != peIt; ++pIt )
			{
				nbr = string::totstr(p++);
				app = string::split(*pIt, false, false, true, true);
				profile::ValOut(nbr, app);
			}

			profile::ValOut();
		}
		else
		{
			profile::ValOut(_T("Redirection"));
			profile::ValOut(_T("RedirMSI"),  _T("0"));
			profile::ValOut(_T("RedirMisc"), _T("0"));
			profile::ValOut();
		}
	}
}

// ----------------------------------------------------------------------------
bool sameparent(ctstring& s1, ctstring& s2)
{
	bool   ret = false;
	size_t l1  = s1.size();
	size_t l2  = s2.size();

	if( l2 >=  l1 && _tcsnicmp(s1.c_str(), s2.c_str(), l1) == 0 )
		ret = (l1 == l2) || (l2 > l1 && s2[l1] == '\\');

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool PackageUpRT(ctstring& to, bool bestrt, bool useNoA, bool useShl, bool useReg, bool useWFS, bool useDrv)
{
	tstring subpath;
	bool    okay      = true;
	tstring jprtfrdir = gProps.dllPath;
	tstring jprtfrdef = _T("def");
	tstring jprtfrtyp = jprtfrdef;
	size_t  siz       = jprtfrdir.size();

	if( bestrt && siz > 3 && jprtfrdir.substr(siz-3) == jprtfrdef )
	{
		subpath      =  jprtfrdir.substr(0, siz-3);
		bool useWid  = (gProps.identMode.size()      && gProps.identMode != _T("0")) &&
					   (gProps.flashDisco == _T("1") || gProps.iconDisco == _T("1")  ||
						gProps.modFrame   == _T("1") || gProps.useIcon   == _T("1"));

		if(  useWid ||  useNoA ||
			(useShl && (useReg || useWFS || useDrv)) ||
			(useDrv && (useReg || useWFS || useShl)) )
		{
			jprtfrtyp = _T("lrg");
		}
		else
		if( (useReg && useWFS) || (useReg && useShl) || (useWFS && useShl) )
		{
			jprtfrtyp = _T("min");
		}
		else
		if( useReg )
		{
			jprtfrtyp = _T("reg");
		}
		else
		if( useWFS )
		{
			jprtfrtyp = _T("wfs");
		}
		else
		if( useShl )
		{
			jprtfrtyp = _T("shl");
		}
		else
		if( useDrv )
		{
			jprtfrtyp = _T("drv");
		}

		if( jprtfrtyp != jprtfrdef )
			jprtfrdir  = subpath + jprtfrtyp;
	}

	tstring jprfrpath = jprtfrdir + CHILDDIR + JPEDLLNM;
	tstring jprtodir  = to        + JPESHDIR;
	tstring jprtopath = jprtodir  + JPEDLLNM;
	bool    gotrtpath = path::Exists(jprfrpath);

	if( !gotrtpath ) // didn't find the to-be-used runtime
	{
		if( !gotrtpath ) // see if it's in the distribution directory
		{
			jprtfrdir = gRuntime.dir + CHILDDIR + JPERTDEF + CHILDDIR + jprtfrtyp;
			jprfrpath = jprtfrdir    + CHILDDIR + JPEDLLNM;
			gotrtpath = path::Exists(jprfrpath);
		}

		if( !gotrtpath && subpath.size() ) // see if the "def" version is in the specified directory
		{
			jprtfrdir = subpath   + jprtfrdef;
			jprfrpath = jprtfrdir + CHILDDIR + JPEDLLNM;
			gotrtpath = path::Exists(jprfrpath);
		}

		if( !gotrtpath ) // see if the "def" version is in the distribution directory
		{
			jprtfrdir = gRuntime.dir + CHILDDIR + JPERTDEF + CHILDDIR + jprtfrdef;
			jprfrpath = jprtfrdir    + CHILDDIR + JPEDLLNM;
			gotrtpath = path::Exists(jprfrpath);
		}
	}

	if( !path::Exists(jprtodir) )
		CreateDirectory(jprtodir.c_str(), NULL);

	if( gotrtpath && !CopyFile(jprfrpath.c_str(), jprtopath.c_str(), FALSE) )
	{
//		main::ErrorMsg(hDlg, NULL, IDS_ERRJPE, true);
//		promptme = !gProps.noPrompts;
		okay = false;
	}

	return okay;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool PickInstalled(HWND hDlg, tstring& apppath, tstring& appexpath)
{
	tstrings exes, fnds;
	LPCTSTR  exts[] = { _T(".exe"), _T(".lnk"), _T(".scr") };
	tstring  path   =   gRuntime.dir + main::QuickDir(true) + JPESHPTH;

	main::SetCursor(true);
	bool fnd = main::FindFiles(path.c_str(), exts, SIZEOF(exts), true, fnds) && fnds.size();
	main::SetCursor(false);

	if( fnd )
	{
		HMODULE hMod = GetModuleHandle(NULL);
		bool    okay = DialogBoxParam(hMod, MAKEINTRESOURCE(IDD_INSTALLED), hDlg, InstDlgProc, (LPARAM)&fnds) == IDOK;

		if( okay && fnds.size() == 1 )
			return PickInstalled(hDlg, fnds[0].c_str(), apppath, appexpath);
	}
	else
	{
//		main::ErrorMsg(hDlg, NULL, IDS_NOPORTAPPS);
		help::GetHelp(hDlg, IDC_SELQUICKIE, IDS_NOPORTAPPS);
	}

	return false;
}

// ----------------------------------------------------------------------------
bool PickInstalled(HWND hDlg, LPCTSTR fndpath, tstring& apppath, tstring& appexpath)
{
	apppath   = fndpath;
	appexpath = fndpath;

	main  ::SetDlgCtlPath(hDlg, IDC_APPPATH,    fndpath);
	dialog::BtnCheck     (hDlg, IDC_INSTALLER, (BYTE)0);
	dialog::BtnCheck     (hDlg, IDC_KEEPDATA,   true);
	return true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetExplicits(const captures& probs, ctstrings& _rexcs, ctstrings& _rincs, ctstrings& _fexcs, ctstrings& _fincs)
{
	tstrings rexcs = _rexcs;
	tstrings rincs = _rincs;
	tstrings fexcs = _fexcs;
	tstrings fincs = _fincs;

	for( ccaptureIt pIt = probs.begin(); pIt != probs.end(); ++pIt )
	{
		if( pIt->include )
		{
			if( pIt->type == 0 )
			{
				if( std::find(rincs.begin(), rincs.end(), pIt->path) != rincs.end() )
					rincs.push_back(pIt->path);
			}
			else
			{
				if( std::find(fincs.begin(), fincs.end(), pIt->path) != fincs.end() )
					fincs.push_back(pIt->path);
			}
		}
		else
		{
			if( pIt->type == 0 )
			{
				if( std::find(rexcs.begin(), rexcs.end(), pIt->path) != rexcs.end() )
					rexcs.push_back(pIt->path);
			}
			else
			{
				if( std::find(fexcs.begin(), fexcs.end(), pIt->path) != fexcs.end() )
					fexcs.push_back(pIt->path);
			}
		}
	}

	LPCTSTR   sects[] = { _T("RegistryExclude"), _T("RegistryInclude"), _T("FilesystemExclude"), _T("FilesystemInclude") };
	tstrings* paths[] = { &rexcs, &rincs, &fexcs, &fincs };

	for( size_t s = 0; s < SIZEOF(sects); s++ )
	{
		profile::ValOut(sects[s]);

		for( size_t p = 0; p < paths[s]->size(); p++ )
		{
			profile::ValOut(string::totstr((ulong)p+1), paths[s]->at(p).c_str());
		}

		profile::ValOut();
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadDiscovery(BYTE* pBuff, DWORD fSize, ctstrings& regexcs, ctstrings& wfsexcs, iniData& discv, captures& warns);
bool CheckRegDiscv(HWND hDlg, LPCTSTR appname, ctstrings& excludes, const captures& _discvs, captures& _probs);
bool CheckWFSDiscv(HWND hDlg, LPCTSTR appname, ctstrings& excludes, const captures& _discvs, captures& _probs, bool exctemp);

// ----------------------------------------------------------------------------
bool CheckDiscovery(HWND hDlg, LPCTSTR appname, ctstrings& regexcs, ctstrings& wfsexcs, iniFiles& discv, job& runs, captures& probs, bool exctemp)
{
	discv.clear();
	runs.clear();
	probs.clear();

//	job  runs;
//	if( !main::JobResults(main::QuickDir(), appname, runs, false) ) return false;
	if( !main::JobResults(main::QuickDir(), appname, runs, true) ) return false;

	captures warns;

	for( runIt rIt = runs.begin(); rIt != runs.end(); ++rIt )
	{
		if( rIt->dscini.size() && rIt->stat == 3 )
		{
			DWORD sLog = 0;
			BYTE* pLog = main::ReadFile(rIt->dscini, sLog);

			if( pLog )
			{
				if( sLog )
				{
					iniData load;
					LoadDiscovery(pLog, sLog, regexcs, wfsexcs, load, warns);
					discv.push_back(load);
				}

				delete [] pLog;
			}
		}
	}

	if( !warns.size() ) return false;

	bool   badRegs =  CheckRegDiscv(hDlg, appname, regexcs, warns, probs);
	bool   badWFSs =  CheckWFSDiscv(hDlg, appname, wfsexcs, warns, probs, exctemp);

	return badRegs || badWFSs;
}

// ----------------------------------------------------------------------------
void LoadDiscovery(BYTE* pBuff, DWORD fSize, ctstrings& regexcs, ctstrings& wfsexcs, iniData& discv, captures& warns)
{
	iniData   bdscv;
	tstrings  wvals;
	sectValIt vIt, vbIt, veIt;
	iniDataIt dIt, dbIt, deIt;
	bool      fr = false, fw = false, f1 = false, r, w, o;
	size_t    d  = 0,     n1 = 0;

	main::GetIniSectsVals(pBuff, fSize, bdscv);

	dbIt = bdscv.begin();
	deIt = bdscv.end();

	for( dIt = dbIt; dIt != deIt; ++dIt, d++ )
	{
		r = dIt->sect == _T("RegWarns");
		w = dIt->sect == _T("WFSWarns");
		o = dIt->sect == _T("1");

		if( r || w || o )
		{
			if( r || w )
			{
				vbIt = dIt->data.begin();
				veIt = dIt->data.end();

				for( vIt = vbIt; vIt != veIt; ++vIt )
					wvals.push_back(vIt->val);
			}
			else
				n1 = d;

			fr = fr || r;
			fw = fw || w;
			f1 = f1 || o;

			if( fr && fw && f1 ) break;
		}
	}

	capture   capt;
	tstring   key, val;
	tstringIt wIt, wbIt = wvals.begin(), weIt = wvals.end();

	for( wIt = wbIt; wIt != weIt; ++wIt )
	{
		d = n1 + _ttoi(wIt->c_str()) - 1;
		if( (int)d < 0 || d >= bdscv.size() ) continue;

		capt.reset();

		vbIt = bdscv.at(d).data.begin();
		veIt = bdscv.at(d).data.end();

		for( vIt = vbIt; vIt != veIt; ++vIt )
		{
			key = vIt->key;
			val = vIt->val;

			if( key == _T("path")   ) capt.path   = val;
			if( key == _T("full")   ) capt.full   = val;
			if( key == _T("func")   ) capt.func   = val;
			if( key == _T("call")   ) capt.call   = val;
			if( key == _T("type")   ) capt.type   = _ttoi(val.c_str());
			if( key == _T("action") ) capt.action = _ttoi(val.c_str());
			if( key == _T("redir")  ) capt.redir  = val == _T("1");
			if( key == _T("valtyp") ) capt.valtyp = _ttoi(val.c_str());;
			if( key == _T("valnam") ) capt.valnam = val;
			if( key == _T("valbef") ) capt.valbef = val;
			if( key == _T("valaft") ) capt.valaft = val;
		}

		warns.push_back(capt);
	}

	for( dIt = dbIt; dIt != deIt; ++dIt, d++ )
	{
		discv.push_back(*dIt);
	}
}

// ----------------------------------------------------------------------------
bool CheckRegDiscv(HWND hDlg, LPCTSTR appname, ctstrings& excludes, const captures& _discvs, captures& _probs)
{
	// process system registry discovery entries

	captures probs, discvs;

	for( ccaptureIt dIt = _discvs.begin(); dIt != _discvs.end(); ++dIt )
	{
		if( dIt->type == 0 && !dIt->redir && dIt->action != 1 )
			probs.push_back(*dIt);
	}

	if( !probs.size() ) return false;

	bool xclude;
	int  xlen, plen;

	for( ccaptureIt pIt = probs.begin(); pIt != probs.end(); ++pIt )
	{
		xclude = false;
		plen   = pIt->path.size();

		for( ctstringIt xIt = excludes.begin(); xIt != excludes.end(); ++xIt )
		{
			xlen = xIt->size();

			if( _tcsnicmp(pIt->path.c_str(), xIt->c_str(), xlen) == 0 )
			{
				if( (plen == xlen) ||
					(plen >  xlen  && pIt->path[xlen] == _T('\\')) )
				{
					xclude = true;
					break;
				}
			}
		}

		if( !xclude )
			discvs.push_back(*pIt);
	}

	if( !discvs.size() ) return false;

	ccaptureIt bdIt = discvs.begin();
	ccaptureIt edIt = discvs.end();
	std::sort (bdIt,  edIt);
	edIt = std::unique(bdIt, edIt);

	for( ccaptureIt idIt = bdIt; idIt != edIt; ++idIt )
		_probs.push_back(*idIt);

	return true;
}

// ----------------------------------------------------------------------------
bool CheckWFSMatch(LPCTSTR mpth, int mlen, LPCTSTR dpth, int dlen)
{
	return (_tcsnicmp(dpth, mpth, mlen) == 0) &&
		((dlen == mlen) || (dlen > mlen && dpth[mlen] == _T('\\')));
}

// ----------------------------------------------------------------------------
bool CheckWFSDiscv(HWND hDlg, LPCTSTR appname, ctstrings& excludes, const captures& _discvs, captures& _probs, bool exctemp)
{
	// process file system discovery entries

	captures probs, discvs;

	int     dlen;
	LPCTSTR dstr;
	tchar   ltmp[MAX_PATH], stmp[MAX_PATH];
	GetTempPath     (SIZEOF(ltmp),        ltmp);
	GetShortPathName(ltmp,  stmp,  SIZEOF(stmp));
	GetLongPathName (stmp,  ltmp,  SIZEOF(ltmp));
	int  ltlen    = _tcslen(ltmp);
	int  stlen    = _tcslen(stmp);
	ltmp[ltlen-1] = _T('\0');
	stmp[stlen-1] = _T('\0');
	ltlen--;
	stlen--;

	for( ccaptureIt dIt = _discvs.begin(); dIt != _discvs.end(); ++dIt )
	{
		if( dIt->type == 1 && !dIt->redir && dIt->action != 1 )
		{
			dlen = dIt->path.size ();
			dstr = dIt->path.c_str();

			if( exctemp )
			{
				if( CheckWFSMatch(ltmp, ltlen, dstr, dlen) ) continue;
				if( CheckWFSMatch(stmp, stlen, dstr, dlen) ) continue;
			}

			probs.push_back(*dIt);
		}
	}

	if( !probs.size() ) return false;

	LPCTSTR pstr, xstr;
	bool    xclud, match;
	tchar   lfold[MAX_PATH], sfold[MAX_PATH];
	int     lflen, sflen, plen, xlen;

	for( int s = 0; s < 256; s++ )
	{
		*lfold = _T('\0');
		*sfold = _T('\0');
		SHGetSpecialFolderPath(NULL, lfold, s, FALSE);

		if( !(*lfold) ) continue;

		GetShortPathName(lfold, sfold, SIZEOF(sfold));
		lflen = _tcslen (lfold);
		sflen = _tcslen (sfold);

		for( captureIt pIt = probs.begin(); pIt != probs.end(); ++pIt )
		{
			xclud  = false;
			plen   = pIt->path.size ();
			pstr   = pIt->path.c_str();
			match  = CheckWFSMatch(lfold, lflen, pstr, plen) ||
					 CheckWFSMatch(sfold, sflen, pstr, plen);

			if( !match ) continue;

			for( ctstringIt xIt = excludes.begin(); xIt != excludes.end(); ++xIt )
			{
				xlen   = xIt->size ();
				xstr   = xIt->c_str();
				xclud  = CheckWFSMatch(xstr, xlen, pstr, plen);
				if( xclud ) break;
			}

			if( !xclud )
			{
				pIt->folder = s;
				discvs.push_back(*pIt);
			}
		}
	}

	if( !discvs.size() ) return false;

	for( ccaptureIt eIt = discvs.begin(); eIt != discvs.end(); ++eIt )
		_probs.push_back(*eIt);

	return true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace md5
{
#include "md5.h"

// ----------------------------------------------------------------------------
tstring CalcMD5(ctstring& path, bool check)
{
	tstring ret;
	FILE*   file = path.size() ? _tfopen(path.c_str(), _T("rb")) : NULL;
	if(    !file ) return ret;

	DWORD   size;
	BYTE*   buff;

	fseek (file, 0, SEEK_END);
	size = ftell(file);
	buff = new BYTE[size];
	fseek (file, 0, SEEK_SET);
	fread (buff, size, 1, file);
	fclose(file);

	md5_state_t state;
	md5_byte_t  digest[16];

	md5_init  (&state);
	md5_append(&state, (const md5_byte_t*)buff, check ? size-16 : size);
	md5_finish(&state, digest);

	tchar str[33];

	for( int b = 0; b < 16; b++ )
		_sntprintf(str+b*2, SIZEOF(str)-b*2, _T("%2.2X"), *(digest+b));

	ret = str;

	if( check )
	{
		for( int b = 0; b < 16; b++ )
		{
			if( *(digest+b) != *(buff+size-16+b) )
			{
				ret = _T("");
				break;
			}
		}
	}

	delete [] buff;

	return ret;
}

}; // md5 namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace path
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BYTE IsInstaller(ctstring& path, bool& wise)
{
	return IsInstaller(path.c_str(), wise);
}

// ----------------------------------------------------------------------------
BYTE IsInstaller(LPCTSTR path, bool& wise)
{
	BYTE ret = 0;
	wise     = false;

	if( IsApp(path) )
	{
		if( !ret )
		{
			keyvalIt it;
			tstring  key, val;
			version  ver(path);
			tstring  verkeys[] = {    _T("Comment"),     _T("FileDescription"),    _T("InternalName"),    _T("OriginalFilename") };
			wstring  vervals[] = { ver.GetComments(), ver.GetFileDescription(), ver.GetInternalName(), ver.GetOriginalFilename() };

			for( size_t v = 0; v < SIZEOF(verkeys); v++ )
			{
				for( int i = 0; i < 16; i++ )
				{
					key = verkeys[v] + string::totstr(i+1);

					if( (it = gIsInsts.find(key)) == gIsInsts.end() ) break;

					val = string::tstrlwr(WCHARTOTCHAR(vervals[v]));
					ret = _tcsstr(val.c_str(), it->second.c_str()) != NULL ? 1 : ret;
					if( ret ) break;
				}

				if( ret ) break;
			}
		}

		if( !ret )
		{
			eresource   res;
			HMODULE     mod = LoadLibraryEx(path, NULL, LOAD_LIBRARY_AS_DATAFILE);
			astring     man = string::astrlwr(res.GetManifest(mod));
			if( !ret )  ret = strstr(man.c_str(), "inno setup")              != NULL ? 1 : ret;
			if( !ret )  ret = strstr(man.c_str(), "nullsoft install system") != NULL ? 1 : ret;
			if( !ret )  ret = strstr(man.c_str(), "installshield")           != NULL ? 2 : ret;

			if( !ret )  // maybe a Wise installer?
			{
				int     siz = 0;
				bool    got = res.IsThere(mod, 101, siz);
				ret         = got && siz == 32 ? 2: ret;

//				if( ret )
				{
					HANDLE hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

					if( hFile != INVALID_HANDLE_VALUE )
					{
						DWORD fMaxS = 32768;
						DWORD fSize = GetFileSize(hFile, NULL);

						if( fSize > fMaxS )
						{
							DWORD nRead = 0;
							BYTE* pBuff = new BYTE[fMaxS];
							bool  rOkay = ReadFile(hFile, pBuff, fMaxS, &nRead, NULL) == TRUE;

							if( rOkay && nRead )
							{
								LPCSTR sWise = "WiseMain";
								int    l     = strlen(sWise) + 1;
								int    s     = 0;

								for( size_t b = 0; b < nRead; b++ )
								{
									if( pBuff[b] == sWise[s] )
									{
										if( ++s > l )
										{
											ret  = 1; // found it - it's a Wise installer
											wise = true;
											break;
										}
									}
									else
										s = 0; // reset back to beginning
								}
							}
						}

						CloseHandle(hFile);
					}
				}
			}

			FreeLibrary(mod);
		}

		if( !ret )
		{
			tstring    pth = string::tstrlwr(path);
			if( !ret ) ret = _tcsstr(pth.c_str(), _T("install")) != NULL ? 2 : ret;
			if( !ret ) ret = _tcsstr(pth.c_str(), _T("setup"))   != NULL ? 2 : ret;
		}
	}

	return ret;
}

}; // path namespace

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
#ifdef   LAUNCHPAD

#include "propsDlg.h"

#include <shlobj.h>
#include "settings.h"
#include "resource.h"
#include "listView.h"
#include "sstring.h"
#include "system.h"
#include "shell.h"

// ----------------------------------------------------------------------------
HINSTANCE propsDlg::ghInstance;
tray*     propsDlg::gpTray;
runOpts*  propsDlg::gpOpts;
profile*  propsDlg::gpIni;
listApp*  propsDlg::gpLA;

static    LPCTSTR enhancedMsg = _T(" (Disabled settings are still being tested)");

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//bool propsDlg::DoDialog(HINSTANCE hInstance, HWND hWnd, HICON hIcon, tray* pTray, runOpts* pOpts, profile* pIni, bool useMouse)
bool propsDlg::DoDialog(HINSTANCE hInstance, HWND hWnd, HICON hIcon, tray* pTray, runOpts* pOpts, profile* pIni, listApp* pLA)
{
	bool ret   = true;
	ghInstance = hInstance;
	gpTray     = pTray;
	gpOpts     = pOpts;
	gpIni      = pIni;
	gpLA       = pLA;

/*	if( settings::gSkin & gBkgnd )
	{
		HMENU    hMenu = CreatePopupMenu();
		int      app   = 1;
		tstrings apps;

//		for( int b = 0; b < SIZEOF(gOptions); b++ )
		for( int b = 0; b < gNumOpts; b++ )
		{
			if( gOptions[b].opts )
			{
				MENUITEMINFO mii = { sizeof(mii), MIIM_DATA, 0, 0, 0, 0, 0, 0, b, 0, 0 };
				AppendMenu(hMenu, MF_STRING, gOptions[b].id, settings::GetMsg(gOptions[b].ttl).c_str());
				CheckMenuItem(hMenu, gOptions[b].id, MF_BYCOMMAND | (*(gOptions[b].pBool) ? MF_CHECKED : MF_UNCHECKED));
				SetMenuItemInfo(hMenu, gOptions[b].id, FALSE, &mii);
			}
		}

		POINT p   = useMouse ? CursorPos() : ControlMid(hWnd, IDOPTS);
		int   cmd = TrackPopupMenu(hMenu, TPM_NONOTIFY | TPM_RETURNCMD, p.x, p.y, 0, hWnd, NULL);

		if( cmd )
		{
			MENUITEMINFO mii = { sizeof(mii), MIIM_DATA };
			GetMenuItemInfo(hMenu, cmd, FALSE, &mii);
			b = mii.dwItemData;
			*(gOptions[b].pBool) = !(*(gOptions[b].pBool));
		}

		DestroyMenu(hMenu);
		return ret;
	}*/

/*	bool tray   = settings::gTray;
	bool shadow = settings::gShadow;

	if( DialogBox(ghInstance, MAKEINTRESOURCE(IDD_SETTINGS1), hWnd, Settings1Proc) )
	{
		if( settings::gTray != tray )
		{
			SetTray(settings::gTray ? hWnd : NULL, hIcon);
			ShowWindow(hWnd, settings::gTray ? SW_HIDE : SW_RESTORE);
		}

		if( settings::gShadow != shadow )
		{
			DWORD style = CS_DBLCLKS;
			style      |= settings::gSkin & gBkgnd ? 0 : (gOnXPPlus && settings::gShadow ? CS_DROPSHADOW : 0);
			SetClassLong(hWnd, GCL_STYLE, style);
			SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
		}
	}*/

	dlgTab  regTab[] = { IDD_PROPSREGR, PropsRegrProc, _T("General"),    (LPARAM)NULL,
						 IDD_PROPSXCPT, PropsXcptProc, _T("Exceptions"), (LPARAM)0 };
	dlgTabs regTabs  = { _T("Registry"),    SIZEOF(regTab), regTab };

	dlgTab  wfsTab[] = { IDD_PROPSFSYS, PropsFSysProc, _T("General"),         (LPARAM)NULL,
						 IDD_PROPSXCPT, PropsXcptProc, _T("Exceptions"),      (LPARAM)1,
						 IDD_PROPSFSRN, PropsFSRNProc, _T("Special Folders"), (LPARAM)NULL,
						 IDD_PROPSFSCU, PropsFSCUProc, _T("Computers/Users"), (LPARAM)NULL };
	dlgTabs wfsTabs  = { _T("File System"), SIZEOF(wfsTab), wfsTab };

	WORD            ids[] = {         pLA ? IDD_PROPSAPPG : IDD_PROPSGENL,
							  pIni ? (pLA ? IDD_PROPSAPPE : IDD_PROPSLPAD) : 0,
							  pIni ?  IDD_PROPSEXEC                        : 0,
							          pLA ? IDD_PROPSAPPR                  : 0,
							          pLA ? IDD_PROPSPLGS                  : 0,
							  pIni ? (pLA ? 0             : IDD_PROPSIDEN) : 0,
							  pIni ?  IDD_PROPSTABS                        : 0,
							  pIni ?  IDD_PROPSTABS                        : 0,
							          pLA ? IDD_PROPSXCPT                  : 0,
							          pLA ? IDD_PROPSXCPT                  : 0,
							          pLA ? IDD_PROPSXCPT                  : 0,
							          pLA ? IDD_PROPSDRVS                  : 0,
									  pLA ? IDD_PROPSSHEL                  : 0
	};
	DLGPROC         dps[] = {         pLA ? PropsAppGProc : PropsGenlProc,
							          pLA ? PropsAppEProc : PropsLPadProc,
							          PropsExecProc,
									  PropsAppRProc,
									  pLA ? PropsPlgsProc : NULL,
							          pLA ? NULL          : PropsIdenProc,
							          PropsTabsProc,
									  PropsTabsProc,
									  pLA ? PropsXcptProc : NULL,
									  pLA ? PropsXcptProc : NULL,
									  pLA ? PropsXcptProc : NULL,
									  pLA ? PropsDrvsProc : NULL,
									  pLA ? PropsShelProc : NULL
	};
	LPARAM          lps[] = { (LPARAM)NULL,
							  (LPARAM)NULL,
							  (LPARAM)NULL,
							  (LPARAM)NULL,
							  (LPARAM)NULL,
							  (LPARAM)NULL,
							  (LPARAM)&regTabs,
							  (LPARAM)&wfsTabs,
							  (LPARAM)2,
							  (LPARAM)3,
							  (LPARAM)4,
							  (LPARAM)NULL,
							  (LPARAM)NULL
	};

	const int      npgs = SIZEOF(ids);
	PROPSHEETPAGE* psp  = new PROPSHEETPAGE[npgs];

	PROPSHEETPAGE  pspr; regTab[1].lParam = (LPARAM)&pspr; pspr.lParam = 0;
	PROPSHEETPAGE  pspf; wfsTab[1].lParam = (LPARAM)&pspf; pspf.lParam = 1;

	for( int p = 0; p < npgs; p++ )
	{
		ZeroMemory(&psp[p],  sizeof(psp[p]));
		psp[p].dwSize      = sizeof(psp[p]);
//		psp[p].dwFlags    |= PSP_HASHELP;
		psp[p].hInstance   = hInstance;
		psp[p].pszTemplate = MAKEINTRESOURCE(ids[p]);
		psp[p].pfnDlgProc  = dps[p];
		psp[p].lParam      = lps[p];

		if( ids[p] == IDD_PROPSTABS )
		{
			psp[p].dwFlags |= PSP_USETITLE;
			psp[p].pszTitle = ((dlgTabs*)psp[p].lParam)->title;
		}

		if( ids[p] == IDD_PROPSXCPT )
		{
			psp[p].dwFlags |= PSP_USETITLE;

			switch( psp[p].lParam )
			{
			case 2: psp[p].pszTitle = _T("Modules");    break;
			case 3: psp[p].pszTitle = _T("Hooks");      break;
			case 4: psp[p].pszTitle = _T("Child Apps"); break;
			}
		}
	}

	tstring tpart = settings::GetMsg(pLA ? _T("%s Item Properties") : _T("%s Settings"));
	tstring title = sstring::sprintf(tpart.c_str(), pLA ? pLA->name.c_str() : APPNAME);

	PROPSHEETHEADER psh =
	{
		sizeof(psh), PSH_NOAPPLYNOW | PSH_PROPSHEETPAGE | PSH_USEHICON,
//		sizeof(psh), PSH_NOAPPLYNOW | PSH_PROPSHEETPAGE | PSH_USEHICON | PSH_HASHELP,
//		sizeof(psh), PSH_NOAPPLYNOW | PSH_PROPSHEETPAGE | PSH_USEHICON | PSH_NOCONTEXTHELP,
		hWnd, NULL, hIcon, title.c_str(), npgs, 0, psp,
		NULL, NULL, NULL, NULL
	};

	ret = PropertySheet(&psh) > 0;

	if( gpTray )
		gpTray->SetPopup(NULL);

	KillHelp();

	delete [] psp;

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsAppGProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( gpTray )
				gpTray->SetPopup(GetParent(hDlg));

			SetDlgItemText(hDlg, IDC_NAME,     gpLA->name.c_str());
//			SetDlgItemText(hDlg, IDC_ICOPATH,  gpLA->icon.c_str());
			CheckDlgButton(hDlg, IDC_PANELPIN, gpLA->panelpin  ? BST_CHECKED : BST_UNCHECKED);

			DragAcceptFiles(hDlg, TRUE); // for the icon

			ShowLocale(hDlg, true);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDC_BROWSE:
				{
					LPTSTR file;
					TCHAR  drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT], path[MAX_PATH], curd[MAX_PATH];

					GetCurrentDirectory(SIZEOF(curd), curd);
					SetCurrentDirectory(settings::IniDir().c_str());
//					GetFullPathName(gpLA->icon.c_str(), SIZEOF(path), path, &file);
					GetFullPathName(gpLA->path.c_str(), SIZEOF(path), path, &file);

					_tsplitpath(path, drv, dir, fnm, ext);
					_tcscpy(path, drv);
					_tcscat(path, dir);

//					static  LPCTSTR eIDs[] = { _T("Executables"), _T("Links") };
//					static  LPCTSTR exes[] = { _T("exe"),         _T("lnk") };
					static  LPCTSTR eIDs[] = { _T("Applications"), _T("Libraries"), _T("Links"), _T("Icons") };
					static  LPCTSTR exes[] = { _T("exe"),          _T("dll"),       _T("lnk"),   _T("ico") };
					tstring spath = path;
					tstring sfile;

					spath = system::GetOpenFile(hDlg, eIDs, exes, SIZEOF(exes), _T("Select the desired icon file:"), false, spath, sfile, false);

					if( spath.size() )
					{
						_tcscpy(path, spath.c_str());

						if( settings::gRelPath )
						{
//							TCHAR tmppath[MAX_PATH];
//							if( PathRelativePathTo(tmppath, settings::IniDir().c_str(), FILE_ATTRIBUTE_DIRECTORY, spath.c_str(), 0) )
//								_tcscpy(path, tmppath);
							tstring tmppath = system::PathAbsToRel(settings::IniDir(), true, spath, false);
							if( tmppath.size() ) _tcscpy(path, tmppath.c_str());
						}

						SetDlgItemText(hDlg, IDC_ICOPATH, path);
					}

					SetCurrentDirectory(curd);
				}
				break;
			}
		}
		break;

	case WM_DROPFILES:
		{
			TCHAR path[MAX_PATH];

			HDROP hDrop = (HDROP)wParam;
			int   napps = DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);

			if( napps == 1 )
			{
				DragQueryFile(hDrop, 0, path, SIZEOF(path));

				if( settings::gRelPath )
				{
//					TCHAR tmppath[MAX_PATH];
//					if( PathRelativePathTo(tmppath, settings::IniDir().c_str(), FILE_ATTRIBUTE_DIRECTORY, path, 0) )
//						_tcscpy(path, tmppath);
					tstring tmppath = system::PathAbsToRel(settings::IniDir(), true, path, false);
					if( tmppath.size() ) _tcscpy(path, tmppath.c_str());
				}

				SetDlgItemText(hDlg, IDC_ICOPATH, path);
			}

			DragFinish(hDrop);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					gpLA->name     = sstring::GetDlgItemText(hDlg, IDC_NAME);
//					gpLA->icon     = sstring::GetDlgItemText(hDlg, IDC_ICOPATH);
					gpLA->panelpin = GetDlgItemChek(hDlg, IDC_PANELPIN);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsAppEProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool volchg = false;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( gpTray )
				gpTray->SetPopup(GetParent(hDlg));

			if( gpLA )
			{
				SetDlgItemText(hDlg, IDC_EXEPATH, gpLA->path.c_str());

				if( gpLA->volume.size() )
					SetDlgItemText(hDlg, IDC_VOLUME, gpLA->volume.c_str());

				if( gpLA->serialno.size() )
					SetDlgItemText(hDlg, IDC_SERIAL, gpLA->serialno.c_str());

				tstring  version;
				tstrings information;
				tstring  fpath = settings::GetFullPath(gpLA->path);

				system::ExeVerInfo(fpath, version, information);

				if( version.size() )
					SetDlgItemText(hDlg, IDC_VERSION,   version.c_str());

				if( information[viFileDescription].size() )
					SetDlgItemText(hDlg, IDC_DESC,      information[viFileDescription].c_str());

				if( information[viLegalCopyright].size() )
					SetDlgItemText(hDlg, IDC_COPYRIGHT, information[viLegalCopyright].c_str());
			}

			DragAcceptFiles(hDlg, TRUE);

			ShowLocale(hDlg);

			volchg = false;

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDC_BROWSE:
				{
					LPTSTR file;
					TCHAR  drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT], path[MAX_PATH], curd[MAX_PATH];

					GetCurrentDirectory(SIZEOF(curd), curd);
					SetCurrentDirectory(settings::IniDir().c_str());

					if( gpLA )
						GetFullPathName(gpLA->path.c_str(), SIZEOF(path), path, &file);

					_tsplitpath(path, drv, dir, fnm, ext);
					_tcscpy(path, drv);
					_tcscat(path, dir);

//					static  LPCTSTR eIDs[] = { _T("Executables"), _T("Links") };
//					static  LPCTSTR exes[] = { _T("exe"),         _T("lnk") };
					static  LPCTSTR eIDs[] = { _T("Applications"), _T("Shortcuts"), _T("Screen Savers"), _T("All Files") };
					static  LPCTSTR exes[] = { _T("exe"),          _T("lnk"),       _T("scr"),           _T("*") };
					tstring spath = path;
					tstring sfile;

					spath = system::GetOpenFile(hDlg, eIDs, exes, SIZEOF(exes), _T("Select the desired executable:"), false, spath, sfile, false);

					if( spath.size() )
					{
						_tcscpy(path, spath.c_str());

						if( settings::gRelPath )
						{
							tstring tmppath = system::PathAbsToRel(settings::IniDir(), true, spath, false);
							if( tmppath.size() ) _tcscpy(path, tmppath.c_str());
						}

						SetDlgItemText(hDlg, IDC_EXEPATH, path);

						if( path[0] == _T('?') )
						{
							tstring vol, ser;
							system::VolumeInfo(*path, vol, ser);
							SetDlgItemText(hDlg, IDC_VOLUME, vol.c_str());
							SetDlgItemText(hDlg, IDC_SERIAL, ser.c_str());
							volchg = true;
						}

//						bool scr = _tcsstr(path, _T("scr")) != NULL;
//						EnableWindow(GetDlgItem(hDlg, IDC_RUNSCR), scr ? TRUE    : FALSE);
//						ShowWindow  (GetDlgItem(hDlg, IDC_RUNSCR), scr ? SW_SHOW : SW_HIDE);
					}

					SetCurrentDirectory(curd);
				}
				break;
			}
		}
		break;

	case WM_DROPFILES:
		{
			TCHAR path[MAX_PATH];

			HDROP hDrop = (HDROP)wParam;
			int   napps = DragQueryFile(hDrop, 0xFFFFFFFF, NULL, 0);

			if( napps == 1 )
			{
				DragQueryFile(hDrop, 0, path, SIZEOF(path));

				if( settings::gRelPath )
				{
					tstring tmppath = system::PathAbsToRel(settings::IniDir(), true, path, false);
					if( tmppath.size() ) _tcscpy(path, tmppath.c_str());
				}

				SetDlgItemText(hDlg, IDC_ICOPATH, path);
				SetDlgItemText(hDlg, IDC_EXEPATH, path);

				if( path[0] == _T('?') )
				{
					tstring vol, ser;
					system::VolumeInfo(*path, vol, ser);
					SetDlgItemText(hDlg, IDC_VOLUME, vol.c_str());
					SetDlgItemText(hDlg, IDC_SERIAL, ser.c_str());
					volchg = true;
				}

//				bool scr = _tcsstr(path, _T("scr")) != NULL;
//				EnableWindow(GetDlgItem(hDlg, IDC_RUNSCR), scr ? TRUE    : FALSE);
//				ShowWindow  (GetDlgItem(hDlg, IDC_RUNSCR), scr ? SW_SHOW : SW_HIDE);
			}

			DragFinish(hDrop);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					if( gpLA )
					{
						gpLA->path = sstring::GetDlgItemText(hDlg, IDC_EXEPATH);

						if( volchg )
						{
							gpLA->volume   = sstring::GetDlgItemText(hDlg, IDC_VOLUME);
							gpLA->serialno = sstring::GetDlgItemText(hDlg, IDC_SERIAL);
						}
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsAppRProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( gpLA )
			{
				SetDlgItemText(hDlg, IDC_PARMS, gpLA->parms.c_str());
				SetDlgItemText(hDlg, IDC_START, gpLA->workdir.c_str());
			}

			static LPCTSTR runTypes[] = { _T("Hidden"), _T("Minimized"), _T("Maximized"), _T("Normal") };
			tstring sect              =   GetWndText(hDlg);

			for( size_t t = 0; t < SIZEOF(runTypes); t++ )
			{
				tstring text = settings::GetLocaleString(sect.c_str(), runTypes[t], runTypes[t]);
				SendDlgItemMessage(hDlg, IDC_RUNTYPE, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			static LPCTSTR runPriorities[] = { _T("Idle"), _T("Normal"), _T("High"), _T("Realtime") };

			for( size_t p = 0; p < SIZEOF(runPriorities); p++ )
			{
				tstring text = settings::GetLocaleString(sect.c_str(), runPriorities[p], runPriorities[p]);
				SendDlgItemMessage(hDlg, IDC_RUNPRIORITY, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			RECT r = system::WindowRect(GetDlgItem(hDlg, IDC_START));
			SendDlgItemMessage(hDlg, IDC_RUNTYPE,     CB_SETDROPPEDWIDTH, r.right-r.left,     0);
			SendDlgItemMessage(hDlg, IDC_RUNTYPE,     CB_SETCURSEL,       SIZEOF(runTypes)-1, 0);
			SendDlgItemMessage(hDlg, IDC_RUNPRIORITY, CB_SETDROPPEDWIDTH, r.right-r.left,     0);
			SendDlgItemMessage(hDlg, IDC_RUNPRIORITY, CB_SETCURSEL,       1,                  0);

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					if( gpLA )
					{
						gpLA->parms   = sstring::GetDlgItemText(hDlg, IDC_PARMS);
						gpLA->workdir = sstring::GetDlgItemText(hDlg, IDC_START);
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsGenlProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( gpTray )
				gpTray->SetPopup(GetParent(hDlg));

			CheckDlgButton(hDlg, IDC_RELPATHS, settings::gRelPath ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_SHADOW,   settings::gShadow  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_WORKDIR,  settings::gWorkDir ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_JPEDIR,  !settings::gWorkDir ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_ICONS,    settings::gIcons   ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_SKIN,     settings::gSkin    ? BST_CHECKED : BST_UNCHECKED);
//			SetDlgItemText(hDlg, IDC_DLLPATH,  settings::gDLLPaths.c_str());

/*			if( settings::gEnhanced )
			{
				UINT ids[] = { IDC_RELPATHS, IDC_SKIN, IDC_ICONS };

				for( int i = 0; i < SIZEOF(ids); i++ )
					EnableWindow(GetDlgItem(hDlg, ids[i]), TRUE);
			}
			else
			{
				tstring txt = sstring::GetDlgItemText(hDlg, IDC_LABEL) + enhancedMsg;
				SetDlgItemText(hDlg, IDC_LABEL, txt.c_str());
			}*/

			ShowLocale(hDlg, true);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					settings::gRelPath  = GetDlgItemChek(hDlg, IDC_RELPATHS);
					settings::gShadow   = GetDlgItemChek(hDlg, IDC_SHADOW);
					settings::gWorkDir  = GetDlgItemChek(hDlg, IDC_WORKDIR);
					settings::gIcons    = GetDlgItemChek(hDlg, IDC_ICONS);
					settings::gSkin     = GetDlgItemChek(hDlg, IDC_SKIN);
//					settings::gDLLPaths = sstring::GetDlgItemText(hDlg, IDC_DLLPATH);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsLPadProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			bool showIcons   =  settings::gShowIcon && !settings::gShowText;
			bool showText    = !settings::gShowIcon &&  settings::gShowText;
			bool showBoth    =  settings::gShowIcon &&  settings::gShowText;
			bool showCompact = !settings::gShowList && !settings::gShowSmall && !settings::gShowReport && !settings::gShowMenu && !settings::gShowPanel;

			CheckDlgButton(hDlg, IDC_ONEINSTANCE, settings::gOneInst    ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_TRAY,        settings::gTray       ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_TRAYPOP,     settings::gTrayPop    ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_USBAWARE,    settings::gUSBAware   ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_AUTOCLOSE,   settings::gAutoClose  ? BST_CHECKED : BST_UNCHECKED);

			CheckDlgButton(hDlg, IDC_SMALLSIZE,   settings::gSmallIcon  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_LARGE,      !settings::gSmallIcon  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_ICONS,       showIcons             ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_TEXT,        showText              ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_BOTH,        showBoth              ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_COMPACT,     showCompact           ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_LIST,        settings::gShowList   ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_SMALLSTYLE,  settings::gShowSmall  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_REPORT,      settings::gShowReport ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MENU,        settings::gShowMenu   ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_PANEL,       settings::gShowPanel  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_SCROLL,      settings::gShowScrl   ? BST_CHECKED : BST_UNCHECKED);

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					settings::gOneInst    = GetDlgItemChek(hDlg, IDC_ONEINSTANCE);
					settings::gTray       = GetDlgItemChek(hDlg, IDC_TRAY);
					settings::gTrayPop    = GetDlgItemChek(hDlg, IDC_TRAYPOP);
					settings::gUSBAware   = GetDlgItemChek(hDlg, IDC_USBAWARE);
					settings::gAutoClose  = GetDlgItemChek(hDlg, IDC_AUTOCLOSE);

					settings::gSmallIcon  = GetDlgItemChek(hDlg, IDC_SMALLSIZE);
					settings::gShowIcon   = GetDlgItemChek(hDlg, IDC_ICONS) ||
										    GetDlgItemChek(hDlg, IDC_BOTH);
					settings::gShowText   = GetDlgItemChek(hDlg, IDC_TEXT)  ||
										    GetDlgItemChek(hDlg, IDC_BOTH);
					settings::gShowList   = GetDlgItemChek(hDlg, IDC_LIST);
					settings::gShowSmall  = GetDlgItemChek(hDlg, IDC_SMALLSTYLE);
					settings::gShowReport = GetDlgItemChek(hDlg, IDC_REPORT);
					settings::gShowMenu   = GetDlgItemChek(hDlg, IDC_MENU);
					settings::gShowPanel  = GetDlgItemChek(hDlg, IDC_PANEL);
					settings::gShowScrl   = GetDlgItemChek(hDlg, IDC_SCROLL);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsPlgsProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static listView plugins;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( gpTray )
				gpTray->SetPopup(GetParent(hDlg));

			if( gpLA && gpOpts )
			{
				CheckDlgButton(hDlg, IDC_LAUNCHONLY,  gpLA->noplugins ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_NJECTCHILDS, gpOpts->useMisc ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_STOPMSI,     gpOpts->useMSI  ? BST_CHECKED : BST_UNCHECKED);
			}

			{
				plugins.Attach(GetDlgItem(hDlg, IDC_LIST));
				plugins.SetExtendedListViewStyle(LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);

				static LPCTSTR columns[] = { _T("Name"), _T("Description") };
				static bool    coldata[] = {     false,      false         };

				for( size_t c = 0; c < SIZEOF(columns); c++ )
				{
					LVCOLUMN lvc = { LVCF_TEXT, 0, 0, (LPTSTR)columns[c], 0, 0, 0, 0 };
					plugins.InsertColumn(c, lvc);
				}

				int    itm  =   0;
				LVITEM lvi  = { LVIF_TEXT, 0, 0, 0, 0, (LPTSTR)NULL, 0, 0, 0, 0, 0, 0, 0 };

				LPCTSTR plugs[] =
				{
					_T("Portablizer"), _T("Registry and file system portablizer"),
					_T("Identifying"), _T("Top-level window identification"),
					_T("Fake drives"), _T("Subst-like \"virtual\" drives usage"),
					_T("Shell usage"), _T("Prevent shell's \"recent files\" additions")
				};

				for( size_t p = 0; p < SIZEOF(plugs); p += 2 )
				{
					lvi.pszText = (LPTSTR)plugs[p];
					itm         = plugins.InsertItem(lvi);
					plugins.SetItemText(itm, 1, plugs[p+1]);
					coldata[0]  = true;
					coldata[1]  = true;
					plugins.SetCheckState(itm, true);
				}

/*				WIN32_FIND_DATA wfd;
				tstring         dirPath = settings::IniDir() + _T("\\Data\\Plugins\\");
				tstring         fffPath = dirPath            + _T("*.*");
				HANDLE          hFind   = FindFirstFile(fffPath.c_str(), &wfd);
				bool            okay    = hFind != INVALID_HANDLE_VALUE;

				while( okay )
				{
					if( *wfd.cFileName != _T('.') && (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
					{
						tstring  version;
						tstrings information;
						tstring  path   = dirPath + wfd.cFileName + _T("\\") + wfd.cFileName + _T(".dll");

						system::ExeVerInfo(path, version, information);

						if( version.size() )
						{
							TCHAR* ext  = _tcsstr(wfd.cFileName, _T("."));
							if(    ext )   *ext = _T('\0');
							LVITEM lvi  = { LVIF_TEXT, 0, 0, 0, 0, (LPTSTR)wfd.cFileName, 0, 0, NULL, 0 };
							int    itm  = plugins.InsertItem(lvi);
							plugins.SetItemText(itm, 1, information[viFileDescription].c_str());
							coldata[0]  = true;
							coldata[1]  = information[1].size() > 0;

							if( _tcsstr(gpLA->plugins.c_str(), wfd.cFileName) ||
								(!gpLA->plugins.size() && _tcscmp(wfd.cFileName, DLLNAME) == 0) )
								plugins.SetCheckState(itm, true);
						}
					}

					okay = FindNextFile(hFind, &wfd) == TRUE;
				}

				FindClose(hFind);*/

				for( size_t c = 0; c < SIZEOF(columns); c++ )
					plugins.SetColumnWidth(c, coldata[c] ? LVSCW_AUTOSIZE : LVSCW_AUTOSIZE_USEHEADER );
			}

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					if( gpLA && gpOpts )
					{
						gpLA->noplugins = GetDlgItemChek(hDlg, IDC_LAUNCHONLY);
						gpOpts->useMisc = GetDlgItemChek(hDlg, IDC_NJECTCHILDS);
						gpOpts->useMSI  = GetDlgItemChek(hDlg, IDC_STOPMSI);
						gpLA->plugins   = _T("");

/*						for( int p = 0; p < plugins.GetItemCount(); p++ )
						{
							if( plugins.GetCheckState(p) )
							{
								gpLA->plugins += gpLA->plugins.size() ? _T(";") : _T("");
								gpLA->plugins += plugins.GetItemText(p, 0);
							}
						}

						if( gpLA->plugins.size() == 0 ) gpLA->plugins = NOPLUGINS;
						if( gpLA->plugins == DLLNAME )  gpLA->plugins = _T("");*/
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsRegrProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			bool inmemory  = gpOpts->memReg >  0;
			bool partially = gpOpts->memReg == 1;
			bool fully     = gpOpts->memReg == 2 || gpOpts->memReg == 3;
			bool nowrite   = gpOpts->memReg == 4 || gpOpts->memReg == 5;
			bool binary    = gpOpts->memReg == 3 || gpOpts->memReg == 5;
			bool enablebin = inmemory && (fully  || nowrite);

			CheckDlgButton(hDlg, IDC_REDIRECT,   gpOpts->useReg    ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MEMREG,     gpOpts->memReg    ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MEMREG1,    partially         ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MEMREG2,    fully             ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MEMREG3,    nowrite           ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MERGEWSYS,  gpOpts->regMerge  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_FILLINREG,  gpOpts->filReg    ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_IGNDELETED, gpOpts->regIgnDel ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_COMMON,    !gpOpts->appReg    ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_APPONLY,    gpOpts->appReg    ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_REGTYPE,   !binary            ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_BINTYPE,    binary            ? BST_CHECKED : BST_UNCHECKED);

			sstring::SetDlgItemPath(hDlg, IDC_PATH, gpOpts->regPath);

			if( gpLA )
			{
				SetDlgItemText(hDlg, IDC_LABEL, _T("Item settings for portable registry use:"));
//				ShowWindow(GetDlgItem(hDlg, IDC_FILLINREG), SW_SHOW);
//				ShowWindow(GetDlgItem(hDlg, IDC_STORE),     SW_HIDE);
				ShowWindow  (GetDlgItem(hDlg, IDC_MERGEWSYS), SW_SHOW);
				EnableWindow(GetDlgItem(hDlg, IDC_MERGEWSYS), TRUE);
				CheckDlgButton(hDlg, IDC_MERGEWSYS,  gpLA->regMerge  ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_IGNDELETED, gpLA->regIgnDel ? BST_CHECKED : BST_UNCHECKED);
			}

			if( settings::gEnhanced )
			{
				UINT ids[] = { IDC_FILLINREG, IDC_MEMREG,  IDC_MEMREG1, IDC_MEMREG2, IDC_MEMREG3, IDC_BINTYPE, IDC_DIRLBL, IDC_PATH, IDC_BROWSE, IDC_STORE };
//				bool cds[] = { gpLA != NULL,  inmemory,    inmemory,    inmemory,    inmemory,    binary,      true,       true,     true,       gpLA == NULL };
//				bool cds[] = { false,         inmemory,    inmemory,    inmemory,    inmemory,    binary,      true,       true,     true,       gpLA == NULL };
				bool cds[] = { false,         inmemory,    inmemory,    inmemory,    inmemory,    enablebin,   false,      false,    false,      false };
//				UINT ids[] = { IDC_FILLINREG, IDC_MEMREG2, IDC_MEMREG3, IDC_BINTYPE, IDC_DIRLBL,  IDC_PATH,    IDC_BROWSE, IDC_STORE    };
//				bool cds[] = { gpLA != NULL,  inmemory,    inmemory,    binary,      true,        true,        true,       gpLA == NULL };

				for( size_t i = 0; i < SIZEOF(ids); i++ )
				{
					if( cds[i] )
						EnableWindow(GetDlgItem(hDlg, ids[i]), TRUE);
				}
			}
			else
			{
				tstring txt = sstring::GetDlgItemText(hDlg, IDC_LABEL) + enhancedMsg;
				SetDlgItemText(hDlg, IDC_LABEL, txt.c_str());
			}

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_MEMREG:
					case IDC_MEMREG1:
					case IDC_MEMREG2:
					case IDC_MEMREG3:
						{
							if( settings::gEnhanced )
							{
								bool memReg    =   GetDlgItemChek(hDlg, IDC_MEMREG);
								bool partially =   GetDlgItemChek(hDlg, IDC_MEMREG1);
								bool fully     =   GetDlgItemChek(hDlg, IDC_MEMREG2);
								bool nowrite   =   GetDlgItemChek(hDlg, IDC_MEMREG3);
								bool binary    =   memReg && (fully || nowrite);
								UINT ids[]     = { IDC_MEMREG1, IDC_MEMREG2, IDC_MEMREG3, IDC_BINTYPE };
								bool cds[]     = { memReg,      memReg,      memReg,      binary };

								for( size_t i  = 0; i < SIZEOF(ids); i++ )
								{
									EnableWindow(GetDlgItem(hDlg, ids[i]), cds[i] ? TRUE : FALSE);
									if( !memReg )
										CheckDlgButton(hDlg, ids[i], BST_UNCHECKED);
								}

								if( memReg )
								{
									if( !partially && !fully && !nowrite )
										CheckDlgButton(hDlg, IDC_MEMREG1, BST_CHECKED);

									if( !binary )
									{
										CheckDlgButton(hDlg, IDC_BINTYPE, BST_UNCHECKED);
										CheckDlgButton(hDlg, IDC_REGTYPE, BST_CHECKED);
									}
								}
								else
								{
									CheckDlgButton(hDlg, IDC_MEMREG1, BST_UNCHECKED);
									CheckDlgButton(hDlg, IDC_REGTYPE, BST_CHECKED);
								}
							}
						}
						break;

					case IDC_BROWSE:
						{
							TCHAR   folder[MAX_PATH];
							tstring path = settings::GetFullPath(sstring::GetDlgItemText(hDlg, IDC_PATH).c_str());

							if( shell::BrowseToFolder(hDlg, _T("Select the desired directory:"), path.c_str(), folder) )
							{
//								path = GetRelativeDir(folder);
								path = settings::GetRelDir(folder);
//								PathSetDlgItemPath(hDlg, IDC_PATH, path.c_str());
								sstring::SetDlgItemPath(hDlg, IDC_PATH, path);
							}
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					gpOpts->useReg    = GetDlgItemChek(hDlg, IDC_REDIRECT);
					gpOpts->memReg    = GetDlgItemChek(hDlg, IDC_MEMREG) ? 1 : 0;
					gpOpts->regMerge  = GetDlgItemChek(hDlg, IDC_MERGEWSYS);
					gpOpts->filReg    = GetDlgItemChek(hDlg, IDC_FILLINREG);
					gpOpts->regIgnDel = GetDlgItemChek(hDlg, IDC_IGNDELETED);
					gpOpts->appReg    = GetDlgItemChek(hDlg, IDC_APPONLY);
					gpOpts->regPath   = sstring::GetDlgItemText(hDlg, IDC_PATH);

//					if( !settings::gEnhanced )
//						gpOpts->memReg = 0;

					if( gpOpts->memReg )
					{
						if( GetDlgItemChek(hDlg, IDC_MEMREG2) )
							gpOpts->memReg = !GetDlgItemChek(hDlg, IDC_BINTYPE) ? 2 : 3;
						if( GetDlgItemChek(hDlg, IDC_MEMREG3) )
							gpOpts->memReg = !GetDlgItemChek(hDlg, IDC_BINTYPE) ? 4 : 5;
					}

					if( gpLA )
					{
						gpLA->regMerge  = GetDlgItemChek(hDlg, IDC_MERGEWSYS);
						gpLA->regIgnDel = GetDlgItemChek(hDlg, IDC_IGNDELETED);
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsFSysProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			CheckDlgButton(hDlg, IDC_REDIRECT,  gpOpts->useFS ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_COMMON,   !gpOpts->appFS ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_APPONLY,   gpOpts->appFS ? BST_CHECKED : BST_UNCHECKED);
//			PathSetDlgItemPath(hDlg, IDC_PATH,  gpOpts->wfsPath.c_str());
			sstring::SetDlgItemPath(hDlg, IDC_PATH, gpOpts->wfsPath);

			if( gpLA )
			{
				SetDlgItemText(hDlg, IDC_LABEL, _T("Item settings for portable file system use:"));
//				ShowWindow(GetDlgItem(hDlg, IDC_STORE), SW_HIDE);
				CheckDlgButton(hDlg, IDC_EXCAPPDIR, gpLA->excAppDir ? BST_CHECKED : BST_UNCHECKED);
			}

			if( settings::gEnhanced )
			{
/*				UINT ids[] = { IDC_DIRLBL, IDC_PATH, IDC_BROWSE, IDC_STORE };

				for( int i = 0; i < SIZEOF(ids); i++ )
					EnableWindow(GetDlgItem(hDlg, ids[i]), TRUE);*/
			}
			else
			{
				tstring txt = sstring::GetDlgItemText(hDlg, IDC_LABEL) + enhancedMsg;
				SetDlgItemText(hDlg, IDC_LABEL, txt.c_str());
			}

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_BROWSE:
						{
							TCHAR   folder[MAX_PATH];
							tstring path = settings::GetFullPath(sstring::GetDlgItemText(hDlg, IDC_PATH));

							if( shell::BrowseToFolder(hDlg, _T("Select the desired directory:"), path.c_str(), folder) )
							{
//								path = GetRelativeDir(folder);
								path = settings::GetRelDir(folder);
//								PathSetDlgItemPath(hDlg, IDC_PATH, path.c_str());
								sstring::SetDlgItemPath(hDlg, IDC_PATH, path);
							}
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					gpOpts->wfsPath = sstring::GetDlgItemText(hDlg, IDC_PATH);
					gpOpts->useFS   = GetDlgItemChek(hDlg, IDC_REDIRECT);
					gpOpts->appFS   = GetDlgItemChek(hDlg, IDC_APPONLY);

					if( gpLA )
						gpLA->excAppDir = GetDlgItemChek(hDlg, IDC_EXCAPPDIR);;
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsExecProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( gpOpts )
			{
				CheckDlgButton(hDlg, IDC_EXEDIR,   gpOpts->exeDir ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_RUNSCR,   gpOpts->runScr ? BST_CHECKED : BST_UNCHECKED);
//				CheckDlgButton(hDlg, IDC_USEASDEF, gpOpts->defCLE ? BST_CHECKED : BST_UNCHECKED);
			}

			if( gpLA )
			{
				SetDlgItemText(hDlg, IDC_LABEL, _T("Item execution information:"));

//				UINT ids[] = { IDC_INJECTONLY, IDC_PIPEONLY, IDC_LOGRUN, IDC_USEASDEF };
				UINT ids[] = { IDC_INJECTONLY, IDC_PIPEONLY, IDC_LOGRUN };

				for( size_t i = 0; i < SIZEOF(ids); i++ )
				{
					ShowWindow  (GetDlgItem(hDlg, ids[i]), SW_SHOW);
					EnableWindow(GetDlgItem(hDlg, ids[i]), TRUE);
				}

/*				if( settings::gEnhanced )
				{
					UINT ids[] = { IDC_USEASDEF };

					for( int i = 0; i < SIZEOF(ids); i++ )
						EnableWindow(GetDlgItem(hDlg, ids[i]), TRUE);
				}
				else
				{
					tstring txt = sstring::GetDlgItemText(hDlg, IDC_LABEL) + enhancedMsg;
					SetDlgItemText(hDlg, IDC_LABEL, txt.c_str());
				}*/

				CheckDlgButton(hDlg, IDC_INJECTONLY, gpLA->injectonly ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_PIPEONLY,   gpLA->pipeonly   ? BST_CHECKED : BST_UNCHECKED);
				CheckDlgButton(hDlg, IDC_LOGRUN,     gpLA->logrun     ? BST_CHECKED : BST_UNCHECKED);

				SetDlgItemText(hDlg, IDC_DLLPATH,    gpLA->dllpaths.c_str());
			}
			else
			{
				SetDlgItemText(hDlg, IDC_DLLPATH,    settings::gDLLPaths.c_str());
			}

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					if( gpOpts )
					{
						gpOpts->exeDir      =          GetDlgItemChek(hDlg, IDC_EXEDIR);
						gpOpts->runScr      =          GetDlgItemChek(hDlg, IDC_RUNSCR);
//						gpOpts->defCLE      =          GetDlgItemChek(hDlg, IDC_USEASDEF);
					}

					if( gpLA )
					{
						gpLA->injectonly    =          GetDlgItemChek(hDlg, IDC_INJECTONLY);
						gpLA->pipeonly      =          GetDlgItemChek(hDlg, IDC_PIPEONLY);
						gpLA->logrun        =          GetDlgItemChek(hDlg, IDC_LOGRUN) ? 1 : 0;
						gpLA->dllpaths      = sstring::GetDlgItemText(hDlg, IDC_DLLPATH);
					}
					else
					{
						settings::gDLLPaths = sstring::GetDlgItemText(hDlg, IDC_DLLPATH);
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsIdenProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static COLORREF color1,  color2;
	static HBRUSH   hBrush1, hBrush2;
	static COLORREF colors[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			color1  = gpOpts->innerCol;
			color2  = gpOpts->outerCol;
			hBrush1 = CreateSolidBrush(color1);
			hBrush2 = CreateSolidBrush(color2);

			CheckDlgButton(hDlg, IDC_USEICON,   gpOpts->useIcon   ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MODFRAME,  gpOpts->modFrame  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_FLASHDISC, gpOpts->flashDisc ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_ICONDISC,  gpOpts->iconDisc  ? BST_CHECKED : BST_UNCHECKED);

			if( gpLA )
				SetDlgItemText(hDlg, IDC_LABEL, _T("Item settings for portable identification:"));

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_CHANGE1:
					case IDC_CHANGE2:
						{
							bool     chgcol1 = LOWORD(wParam) == IDC_CHANGE1;
							COLORREF color   = chgcol1 ? color1 : color2;
							CHOOSECOLOR cc   = { sizeof(cc), hDlg, NULL, color, colors, CC_ANYCOLOR | CC_FULLOPEN | CC_RGBINIT, 0, NULL, NULL };

							if( ChooseColor(&cc) )
							{
								if( chgcol1 )
								{
									DeleteObject(hBrush1);
									color1  = cc.rgbResult;
									hBrush1 = CreateSolidBrush(color1);
									InvalidateRect(GetDlgItem(hDlg, IDC_COLOR1), NULL, TRUE);
								}
								else
								{
									DeleteObject(hBrush2);
									color2  = cc.rgbResult;
									hBrush2 = CreateSolidBrush(color2);
									InvalidateRect(GetDlgItem(hDlg, IDC_COLOR2), NULL, TRUE);
								}
							}
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_CTLCOLORSTATIC:
		{
			if( (HWND)lParam == GetDlgItem(hDlg, IDC_COLOR1) ) return (BOOL)hBrush1;
			if( (HWND)lParam == GetDlgItem(hDlg, IDC_COLOR2) ) return (BOOL)hBrush2;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					DeleteObject(hBrush1);
					DeleteObject(hBrush2);
					hBrush1 = NULL;
					hBrush2 = NULL;

					gpOpts->useIcon   = GetDlgItemChek(hDlg, IDC_USEICON);
					gpOpts->modFrame  = GetDlgItemChek(hDlg, IDC_MODFRAME);
					gpOpts->flashDisc = GetDlgItemChek(hDlg, IDC_FLASHDISC);
					gpOpts->iconDisc  = GetDlgItemChek(hDlg, IDC_ICONDISC);
					gpOpts->innerCol  = color1;
					gpOpts->outerCol  = color2;
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsDrvsProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstring baseSect = _T("CryptoDrive");

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			LPCTSTR types [] = { _T("Removable"), _T("Fixed") };
			LPCTSTR crypts[] = { _T("None"),      _T("Simple XOR"), _T("RCA RS4"), _T("Rijndael") };

			for( size_t t = 0; t < SIZEOF(types);   t++ )
			SendDlgItemMessage(hDlg, IDC_TYPE,   CB_ADDSTRING, 0, (LPARAM)types [t]);

			for( size_t c = 0; c < SIZEOF(crypts);  c++ )
			SendDlgItemMessage(hDlg, IDC_CRYPTO, CB_ADDSTRING, 0, (LPARAM)crypts[c]);

			bool useDrvs = gpIni ? gpIni->Get(baseSect, _T("Use"), gpOpts->fakeDrvs) : gpOpts->fakeDrvs;
			CheckDlgButton(hDlg, IDC_REDIRECT, useDrvs ? BST_CHECKED : BST_UNCHECKED);

			if( gpIni )
			{
				tstring mpty = _T("");
				tstring base = gpIni->Get(baseSect, _T("Path"), mpty);

				SetDlgItemText(hDlg, IDC_BASE, base.c_str());

				if( base.size() )
				{
					LPTSTR drive  = _T("C");

					for( drive[0] = _T('A'); drive[0] <= _T('Z'); drive[0]++ )
					{
						tstring sect  = baseSect + drive;
						tstring serno = gpIni->Get(sect.c_str(), _T("Serial#"), mpty);

						if( serno.size() )
						{
							SendDlgItemMessage(hDlg, IDC_LIST, LB_ADDSTRING, 0, (LPARAM)drive);
						}
					}
				}
			}

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case CBN_SELCHANGE:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_LIST:
						{
							TCHAR   drv[3] = _T("");
							int     d      =
							SendDlgItemMessage (hDlg,  IDC_LIST,     LB_GETCURSEL,  0,      0);
							SendDlgItemMessage (hDlg,  IDC_LIST,     LB_GETTEXT,    d,     (LPARAM)drv);

							tstring mpty   = _T("");
							tstring drive  =    baseSect + tstring(drv);
							int     type   =    gpIni->Get(drive, _T("DriveType"), (int)0)  - 2;
							int     crypt  =    gpIni->Get(drive, _T("CryptType"), (int)0);
							tstring path   =    gpIni->Get(drive, _T("Path"),       tstring(drv));
							tstring serial =    gpIni->Get(drive, _T("Serial#"),    mpty);
							tstring volume =    gpIni->Get(drive, _T("Volume"),     mpty);
							tstring passwd =    gpIni->Get(drive, _T("Password"),   mpty);

							SendDlgItemMessage (hDlg,  IDC_TYPE,     CB_SETCURSEL,  type,   0);
							SendDlgItemMessage (hDlg,  IDC_CRYPTO,   CB_SETCURSEL,  crypt,  0);
							SetDlgItemText     (hDlg,  IDC_PATH,     path.c_str());
							SetDlgItemText     (hDlg,  IDC_SERIALNO, serial.c_str());
							SetDlgItemText     (hDlg,  IDC_VOLUME,   volume.c_str());
							SetDlgItemText     (hDlg,  IDC_PASSWORD, passwd.c_str());
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsShelProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			bool stopMRU = gpOpts->stopMRU;

			if( gpLA )
				stopMRU  = gpLA->stopMRU;

//			if( gpIni )
//				stopMRU  = gpIni->Get(_T("ShellUsage"), _T("PreventMRU"), gpOpts->stopMRU));

			CheckDlgButton(hDlg, IDC_REDIRECT,   stopMRU ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_PREVENTMRU, stopMRU ? BST_CHECKED : BST_UNCHECKED);

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					gpOpts->stopMRU   = GetDlgItemChek(hDlg, IDC_PREVENTMRU);

					if( gpLA )
						gpLA->stopMRU = GetDlgItemChek(hDlg, IDC_PREVENTMRU);

//					if( gpIni )
//						gpIni->Set(_T("ShellUsage"), _T("PreventMRU"), gpOpts->stopMRU);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsTabsProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			RECT           cr;
			PROPSHEETPAGE* pPage     = (PROPSHEETPAGE*)lParam;
			dlgTabs*       pTabs     = (dlgTabs*)pPage->lParam;
			HWND           hTabs     = GetDlgItem(hDlg, IDC_TABS);
			HWND           hChild    = GetDlgItem(hDlg, IDC_CHILD);
			HINSTANCE      hInstance = GetModuleHandle(NULL);
			TCHAR          title[80] = _T("");
			int            nTabs     = 2, t;

			GetWindowRect(hChild, &cr);
			MapWindowPoints(NULL, hDlg, (POINT*)&cr, 2);
			cr.right -= cr.left; cr.bottom -= cr.top;

			if( (pPage->dwFlags & PSP_USETITLE) == PSP_USETITLE )
				SetWindowText(hDlg, pPage->pszTitle);

			for( t = 0; t < pTabs->nTabs; t++ )
			{
				HWND   hTab = CreateDialogParam(hInstance, MAKEINTRESOURCE(pTabs->pTabs[t].id), hDlg, pTabs->pTabs[t].proc, pTabs->pTabs[t].lParam);
				TCITEM tci  = { TCIF_TEXT | TCIF_PARAM, 0, 0, title, 0, -1, (LPARAM)hTab };

/*				if( pTabs->pTabs[t].title )
					tci.pszText = (LPTSTR)pTabs->pTabs[t].title;
				else
					GetWindowText(hTab, title, SIZEOF(title));*/
				if( pTabs->pTabs[t].title )
				{
					tci.pszText = (LPTSTR)pTabs->pTabs[t].title;
					SetWindowText(hTab, tci.pszText);
				}
				GetWindowText(hTab, title, SIZEOF(title));

				SendDlgItemMessage(hDlg, IDC_TABS, TCM_INSERTITEM, t, (LPARAM)&tci);

				DWORD style = GetWindowLong(hTab, GWL_STYLE);
				style      &= ~(WS_CAPTION);
				style      &= ~(WS_POPUP);
				style      |=   WS_CHILD;
				SetWindowLong(hTab, GWL_STYLE, style);
				SetParent    (hTab, hDlg);
				SetWindowPos (hTab, hTabs, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
				MoveWindow(hTab, cr.left, cr.top, cr.right, cr.bottom, FALSE);
				ShowWindow(hTab, t == 0 ? SW_SHOW : SW_HIDE);
			}

			GetWindowText (hDlg,  title, SIZEOF(title));
			ShowLocaleTabs(hTabs, title);
			ShowLocale    (hDlg,  true);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			NMHDR* pNMH = (NMHDR*)lParam;

			switch( pNMH->code )
			{
			case TCN_SELCHANGE:
				{
					TCITEM tci   = { TCIF_PARAM, 0, 0, 0, 0, 0, 0 };
					int    tab   = TabCtrl_GetCurSel(pNMH->hwndFrom);
					int    nTabs = TabCtrl_GetItemCount(pNMH->hwndFrom);

					for( int t = 0; t < nTabs; t++ )
					{
						TabCtrl_GetItem(pNMH->hwndFrom, t, &tci);
						ShowWindow((HWND)tci.lParam, t == tab ? SW_SHOW : SW_HIDE);
					}
				}
				break;

			case PSN_APPLY:
				{
					TCITEM tci   = { TCIF_PARAM, 0, 0, 0, 0, 0, 0 };
					HWND   hTabs = GetDlgItem(hDlg, IDC_TABS);
					int    nTabs = TabCtrl_GetItemCount(hTabs);

					for( int t = 0; t < nTabs; t++ )
					{
						TabCtrl_GetItem(hTabs, t, &tci);
						SendMessage((HWND)tci.lParam, uMsg, wParam, lParam);
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct pathParms
{
	tstring path;
	int     type;
};

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsXcptProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	#define REGKEYS APPNAME _T("REGKEYS")
	#define CHANGES APPNAME _T("CHANGES")

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			PROPSHEETPAGE* pPage   = (PROPSHEETPAGE*)lParam;
			int            lsttype = pPage->lParam;
			HWND           hTabs   = GetDlgItem(hDlg, IDC_TABS);
			tstring        sect, title;

			if( (pPage->dwFlags & PSP_USETITLE) == PSP_USETITLE )
				SetWindowText(hDlg, pPage->pszTitle);

			switch( lsttype )
			{
			case 0: sect = _T("Registry");   title = sect;              break;
			case 1: sect = _T("Filesystem"); title = _T("File System"); break;
			case 2: sect = _T("Module");     title = _T("Modules");     break;
			case 3: sect = _T("Hook");       title = _T("Hooks");       break;
			case 4: sect = _T("Child");      title = _T("Children");    break;
			}

			tstring excsect = sect + _T("Exclude");
			tstring incsect = sect + _T("Include");
			tstring ignsect = sect + _T("Ignore");

			GetIniList(excsect, hDlg, IDC_EXCLUDES, lsttype);
			GetIniList(incsect, hDlg, IDC_INCLUDES, lsttype);
			GetIniList(ignsect, hDlg, IDC_IGNORES,  lsttype);

			SetProp(hDlg, REGKEYS, (HANDLE)lsttype);
			SetProp(hDlg, CHANGES, (HANDLE)FALSE);

			TCITEM tci  = { TCIF_TEXT, 0, 0, 0, 0, -1, 0 };
			tci.pszText =  _T("Excludes");
			SendMessage(hTabs, TCM_INSERTITEM, 0, (LPARAM)&tci);
			tci.pszText =  _T("Includes");
			SendMessage(hTabs, TCM_INSERTITEM, 1, (LPARAM)&tci);

			if( lsttype <   2 )
			{
			tci.pszText =  _T("Ignores");
			SendMessage(hTabs, TCM_INSERTITEM, 2, (LPARAM)&tci);
			}

			if( lsttype >= 2 )
			{
				RECT pr, cr;
				GetWindowRect(hDlg,  &pr);
				GetWindowRect(hTabs, &cr);
				int pw  = pr.right  - pr.left;
				int ph  = pr.bottom - pr.top;
				int cw  = cr.right  - cr.left;
				int ch  = cr.bottom - cr.top;
				int wm  = pw - cw;
				int hm  = ph - ch;
				int gw  = 7;  //  7 dialog box units diff (why dbu instead of pixels?)
				int gh  = 31; // 22 dialog box units diff (why doesn't 22 work?)

				if( wm != gw || hm != gh )
				{
					RECT mr = { 0, 0, 7, 22 }; // diff of dialog boxes in dialog box units
					MapDialogRect(hDlg, &mr);  // convert to pixels diff
					int  dw = mr.right;
					int  dh = mr.bottom;

					cw  = pw + dw;
					ch  = ph + gh;
					MapWindowPoints(NULL, hDlg, (POINT*)&cr, 2);
					MoveWindow(hTabs, cr.left, cr.top+2, cw, ch, FALSE);

					UINT lst[] = { IDC_EXCLUDES, IDC_INCLUDES, IDC_IGNORES };
					UINT btn[] = { IDC_EXCADD,   IDC_INCADD,   IDC_IGNADD,
								   IDC_EXCMOD,   IDC_INCMOD,   IDC_IGNMOD,
								   IDC_EXCDEL,   IDC_INCDEL,   IDC_IGNDEL };

					for( size_t l = 0; l < SIZEOF(lst); l++ )
					{
						GetWindowRect(GetDlgItem(hDlg, lst[l]), &cr);
						MapWindowPoints(NULL, hDlg, (POINT*)&cr, 2);
						MoveWindow(GetDlgItem(hDlg, lst[l]), cr.left, cr.top, cr.right-cr.left+dw, cr.bottom-cr.top+dh, FALSE);
					}

					for( size_t b = 0; b < SIZEOF(btn); b++ )
					{
						GetWindowRect(GetDlgItem(hDlg, btn[b]), &cr);
						MapWindowPoints(NULL, hDlg, (POINT*)&cr, 2);
						MoveWindow(GetDlgItem(hDlg, btn[b]), cr.left, cr.top+dh, cr.right-cr.left, cr.bottom-cr.top, FALSE);
					}
				}
			}

			if( lsttype < 2 )
			{
				TCHAR   text[80] = _T("");
				GetWindowText(hDlg, text, SIZEOF(text));
				title = title + _T("\\") + text;
			}

			ShowLocaleTabs(hTabs, title.c_str());
			ShowLocale    (hDlg,  true);

			return TRUE;
		}
		break;

	case WM_DESTROY:
		{
			RemoveProp(hDlg, REGKEYS);
			RemoveProp(hDlg, CHANGES);
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_EXCADD:
					case IDC_INCADD:
					case IDC_IGNADD:
						{
							DLGPROC   proc = NULL;
							UINT      iDlg = 0, iList = 0, iMod = 0, iDel = 0;
							pathParms parms;

							parms.type   = LOWORD(wParam);
							bool modify  = true;
							int  tab     = TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS));

							switch( tab )
							{
							case 0: iList = IDC_EXCLUDES; iMod = IDC_EXCMOD; iDel= IDC_EXCDEL; break;
							case 1: iList = IDC_INCLUDES; iMod = IDC_INCMOD; iDel= IDC_INCDEL; break;
							case 2: iList = IDC_IGNORES;  iMod = IDC_IGNMOD; iDel= IDC_IGNDEL; break;
							}

							HWND hList   = GetDlgItem(hDlg, iList);
							int  lsttype = (BOOL)GetProp(hDlg, REGKEYS);

							switch( lsttype )
							{
							case 0: iDlg = IDD_ADDREGPATH; proc = PropsRegPProc; break;
							case 1: iDlg = IDD_ADDWFSPATH; proc = PropsWFSPProc; break;
							case 2: iDlg = IDD_ADDMODPATH; proc = PropsModPProc; break;
							case 3: iDlg = IDD_ADDHOKPATH; proc = PropsHokPProc; break;
							case 4: iDlg = IDD_ADDAPPPATH; proc = PropsAppPProc; break;
							}

							bool okay = DialogBoxParam(ghInstance, MAKEINTRESOURCE(iDlg), hDlg, proc, (LPARAM)&parms) == IDOK;

							if( okay )
							{
								switch( lsttype )
								{
								case 0: SetIniRegKey(parms.path); break;
								case 1:
									{
										modify     = parms.path.substr(parms.path.find(_T('?')), 2) == _T("?1");
										parms.path = parms.path.substr(0, parms.path.find(_T('?')));
									}
									break;
								}

								int item =  SendMessage(hList, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)parms.path.c_str());
								if( item == LB_ERR )
									item =  SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)parms.path.c_str());

								SendMessage(hList, LB_SETSEL,      FALSE, -1);
								SendMessage(hList, LB_SETITEMDATA, item, (LPARAM)modify);
								SendMessage(hList, LB_SETSEL,      TRUE,  item);
								EnableWindow(GetDlgItem(hDlg, iMod), modify);
								EnableWindow(GetDlgItem(hDlg, iDel), TRUE);
								SetProp(hDlg, CHANGES, (HANDLE)TRUE);
							}
						}
						break;

					case IDC_EXCMOD:
					case IDC_INCMOD:
					case IDC_IGNMOD:
						{
							DLGPROC   proc = NULL;
							UINT      iDlg = 0, iList = 0;
							pathParms parms;

							TCHAR lpath[MAX_PATH] = _T("");
							int   tab = TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS));

							switch( tab )
							{
							case 0: iList = IDC_EXCLUDES; break;
							case 1: iList = IDC_INCLUDES; break;
							case 2: iList = IDC_IGNORES;  break;
							}

							HWND hList   = GetDlgItem(hDlg, iList);
							int  lsttype = (BOOL)GetProp(hDlg, REGKEYS);
							int* sels    = new int[1];

							SendMessage(hList, LB_GETSELITEMS, 1,       (LPARAM)sels);
							SendMessage(hList, LB_GETTEXT,     sels[0], (LPARAM)lpath);

							parms.type   = LOWORD(wParam);
							parms.path   = lpath;

							switch( lsttype )
							{
							case 0: iDlg = IDD_ADDREGPATH; proc = PropsRegPProc; break;
							case 1: iDlg = IDD_ADDWFSPATH; proc = PropsWFSPProc; break;
							case 2: iDlg = IDD_ADDMODPATH; proc = PropsModPProc; break;
							case 3: iDlg = IDD_ADDHOKPATH; proc = PropsHokPProc; break;
							case 4: iDlg = IDD_ADDAPPPATH; proc = PropsAppPProc; break;
							}

							bool okay = DialogBoxParam(ghInstance, MAKEINTRESOURCE(iDlg), hDlg, proc, (LPARAM)&parms) == IDOK;

							if( okay )
							{
								switch( lsttype )
								{
								case 0: SetIniRegKey(parms.path); break;
								case 1: parms.path = parms.path.substr(0, parms.path.find(_T('?'))); break;
								}

								SendMessage(hList, LB_DELETESTRING, sels[0], 0);

								int item = SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)parms.path.c_str());

								SendMessage(hList, LB_SETSEL,      FALSE, -1);
								SendMessage(hList, LB_SETITEMDATA, item, (LPARAM)true);
								SendMessage(hList, LB_SETSEL,      TRUE,  item);
								SetProp(hDlg, CHANGES, (HANDLE)TRUE);
							}

							delete [] sels;
						}
						break;

					case IDC_EXCDEL:
					case IDC_INCDEL:
					case IDC_IGNDEL:
						{
							UINT iList = 0, iMod = 0;
							int  tab   = TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS));

							switch( tab )
							{
							case 0: iList = IDC_EXCLUDES; iMod = IDC_EXCMOD; break;
							case 1: iList = IDC_INCLUDES; iMod = IDC_INCMOD; break;
							case 2: iList = IDC_IGNORES;  iMod = IDC_IGNMOD; break;
							}

							HWND hList  = GetDlgItem(hDlg, iList);
							int  numSel = SendMessage(hList, LB_GETSELCOUNT, 0, 0);
							int* sels   = new int[numSel];

							SendMessage(hList, LB_GETSELITEMS, numSel, (LPARAM)sels);

							for( int s  = numSel-1; s >=0; s-- )
								SendMessage(hList, LB_DELETESTRING, sels[s], 0);

							SetProp(hDlg, CHANGES, (HANDLE)TRUE);
							EnableWindow((HWND)lParam, FALSE);
							EnableWindow(GetDlgItem(hDlg, iMod), FALSE);
							delete [] sels;
						}
						break;
					}
				}
				break;

			case LBN_SELCHANGE:
				{
					bool modify = false;
					int  numSel = SendMessage((HWND)lParam, LB_GETSELCOUNT, 0, 0);

					if( numSel == 1 )
					{
						int* sels = new int[numSel];
						SendMessage((HWND)lParam, LB_GETSELITEMS, numSel, (LPARAM)sels);
						modify    = SendMessage((HWND)lParam, LB_GETITEMDATA, sels[0], 0) == TRUE;
						delete [] sels;
					}

					UINT    mid = 0, did = 0;
					switch( LOWORD(wParam) )
					{
					case IDC_EXCLUDES: mid = IDC_EXCMOD; did = IDC_EXCDEL; break;
					case IDC_INCLUDES: mid = IDC_INCMOD; did = IDC_INCDEL; break;
					case IDC_IGNORES:  mid = IDC_IGNMOD; did = IDC_IGNDEL; break;
					}

					EnableWindow(GetDlgItem(hDlg, mid), numSel == 1 &&
														modify      ?  TRUE : FALSE);
					EnableWindow(GetDlgItem(hDlg, did), numSel >  0 ?  TRUE : FALSE);
				}
				break;

			case LBN_DBLCLK:
				{
					int numSel =  SendMessage((HWND)lParam, LB_GETSELCOUNT, 0, 0);
					if( numSel == 1 )
					{
						int* sels   = new int[numSel];
						SendMessage((HWND)lParam, LB_GETSELITEMS, numSel, (LPARAM)sels);
						bool modify = SendMessage((HWND)lParam, LB_GETITEMDATA, sels[0], 0) == TRUE;
						delete [] sels;

						if( modify )
						{
							UINT    iBtn = 0;
							switch( LOWORD(wParam) )
							{
							case IDC_EXCLUDES: iBtn = IDC_EXCMOD; break;
							case IDC_INCLUDES: iBtn = IDC_INCMOD; break;
							case IDC_IGNORES:  iBtn = IDC_IGNMOD; break;
							}

							HWND hBtn = GetDlgItem(hDlg, iBtn);
							PostMessage(hDlg, uMsg, MAKEWPARAM(iBtn, BN_CLICKED), (LPARAM)hBtn);
						}
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			NMHDR* pNMH = (NMHDR*)lParam;

			switch( pNMH->code )
			{
			case TCN_SELCHANGE:
				{
					UINT  excids[] = { IDC_EXCLBL, IDC_EXCLUDES, IDC_EXCADD, IDC_EXCMOD, IDC_EXCDEL };
					UINT  incids[] = { IDC_INCLBL, IDC_INCLUDES, IDC_INCADD, IDC_INCMOD, IDC_INCDEL };
					UINT  ignids[] = { IDC_IGNLBL, IDC_IGNORES,  IDC_IGNADD, IDC_IGNMOD, IDC_IGNDEL };
					int   tab      =   TabCtrl_GetCurSel(pNMH->hwndFrom);
					UINT* ids      =   NULL;

/*					{
						TCHAR  ttl[80];
						TCITEM tci;
						tci.mask = TCIF_TEXT;
						tci.pszText = ttl;
						tci.cchTextMax = sizeof(ttl);
						TabCtrl_GetItem(pNMH->hwndFrom, tab, &tci);
						tstring msg = tstring(_T("Tab change to ")) + ttl + _T("\n");
						OutputDebugString(msg.c_str());
					}*/

					switch( tab )
					{
					case 0: ids = excids; break;
					case 1: ids = incids; break;
					case 2: ids = ignids; break;
					}

					HWND hChild = GetWindow(hDlg, GW_CHILD);

					while( hChild )
					{
						if( hChild != GetDlgItem(hDlg, IDC_TABS) )
						{
							BOOL show = FALSE;

							for( size_t i = 0; i < SIZEOF(excids); i++ )
							{
								if( hChild == GetDlgItem(hDlg, ids[i]) )
								{
									show = TRUE;
									break;
								}
							}

							ShowWindow(hChild, show ? SW_SHOW : SW_HIDE);
						}

						hChild = GetWindow(hChild, GW_HWNDNEXT);
					}
				}
				break;

			case PSN_APPLY:
				{
					bool changes = (BOOL)GetProp(hDlg, CHANGES) == TRUE;
					int  lsttype = (BOOL)GetProp(hDlg, REGKEYS);

					if( changes )
					{
						tstring sect;

						switch( lsttype )
						{
						case 0: sect = _T("Registry");   break;
						case 1: sect = _T("Filesystem"); break;
						case 2: sect = _T("Module");     break;
						case 3: sect = _T("Hook");       break;
						case 4: sect = _T("Child");      break;
						}

						tstring excsect = sect + _T("Exclude");
						tstring incsect = sect + _T("Include");
						tstring ignsect = sect + _T("Ignore");

						SetIniList(excsect, hDlg, IDC_EXCLUDES, lsttype);
						SetIniList(incsect, hDlg, IDC_INCLUDES, lsttype);
						SetIniList(ignsect, hDlg, IDC_IGNORES,  lsttype);
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}
/*
// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsFSSFProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			{
				tstring key, name;
				int     maxk = 0;
				int     maxn = 0;
				int     tabs = 0;
				HWND    hLst = GetDlgItem(hDlg, IDC_FOLDERS);
				HDC     hDC  = GetDC(hLst);

				for( int f = 0; f < 256; f++ )
				{
					key  = sstring::Number(f);
					name = gpIni ? gpIni->Get(_T("SpecialFolders"), key.c_str(), _T("")) : _T("");

					if( name.size() )
					{
						{
							LPMALLOC     pMalloc = NULL;
							LPITEMIDLIST pIDL    = NULL;

							SHGetMalloc(&pMalloc);
							SHGetSpecialFolderLocation(NULL, f, &pIDL);
							key = _T("<not used>");

							if( pIDL )
							{
								SHFILEINFO     sfi;
								SHGetFileInfo((LPCTSTR)pIDL, 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME | SHGFI_PIDL);
								pMalloc->Free(pIDL);
								if( *sfi.szDisplayName )
									key = sfi.szDisplayName;
							}

							pMalloc->Release();
						}

						tstring line = key + _T("\t") + name;
						SendMessage(hLst, LB_ADDSTRING, 0, (LPARAM)line.c_str());
						maxk = max(maxk, LOWORD(GetTabbedTextExtent(hDC, key.c_str(),  key.size(),  0, NULL)));
						maxn = max(maxn, LOWORD(GetTabbedTextExtent(hDC, name.c_str(), name.size(), 0, NULL)));
					}
				}

				tabs = (maxk*4)/LOWORD(GetDialogBaseUnits());
				if( maxk || maxn ) SendMessage(hLst, LB_SETHORIZONTALEXTENT, maxk+maxn, 0);
				SendMessage(hLst, LB_SETTABSTOPS, 1, (LPARAM)&tabs);
				ReleaseDC(hLst, hDC);
			}

			{
				tstring ssct;
				tstring sects = gpIni ? gpIni->Get(NULL, NULL, _T("")) : _T("");
				int     begc  = 0, endc;
				#define DELIM _T(';')
				#define BEGNM  15

				int     maxw = 0;
				HWND    hLst = GetDlgItem(hDlg, IDC_COMPUSER);
				HDC     hDC  = GetDC(hLst);

				while( (endc = sects.find(DELIM, begc)) != tstring::npos )
				{
					ssct = sects.substr(begc, endc-begc);
					begc = endc + 1;

					if( ssct.substr(0, BEGNM) == _T("SpecialFolders=") )
					{
						SendMessage(hLst, LB_ADDSTRING, 0, (LPARAM)ssct.c_str()+BEGNM);
						maxw = max(maxw, LOWORD(GetTabbedTextExtent(hDC, ssct.c_str()+BEGNM, ssct.size()-BEGNM, 0, NULL)));
					}
				}

				if( maxw ) SendMessage(hLst, LB_SETHORIZONTALEXTENT, maxw, 0);
				ReleaseDC(hLst, hDC);
			}

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_CHANGE1:
						{
							tstring paths;
							TCHAR   path[MAX_PATH] = _T("");
							HWND    hList = GetDlgItem(hDlg, IDC_FOLDERS);
							int*    sels  = new int[1];
							SendMessage(hList, LB_GETSELITEMS, 1,       (LPARAM)sels);
							SendMessage(hList, LB_GETTEXT,     sels[0], (LPARAM)path);
							TCHAR*  tabl  = _tcsstr(path, _T("\t"));
							tstring name  = path;
							name          = name.substr(0, tabl-path+1);
							_tcscpy(path, tabl+1);

							if( DialogBoxParam(ghInstance, MAKEINTRESOURCE(IDD_ADDRSFPATH), hDlg, PropsRSFPProc, (LPARAM)path) == IDOK )
							{
								paths    =  name + path;
								SendMessage(hList, LB_DELETESTRING, sels[0], 0);
								int item =  SendMessage(hList, LB_INSERTSTRING, sels[0], (LPARAM)paths.c_str());
								SendMessage(hList, LB_SETSEL, FALSE, -1);
								SendMessage(hList, LB_SETSEL, TRUE,  item);
							}

							delete [] sels;
						}
						break;

					case IDC_CHANGE2:
						{
						}
						break;
					}
				}
				break;

			case LBN_SELCHANGE:
				{
					int  numSel = SendMessage((HWND)lParam, LB_GETSELCOUNT, 0, 0);
					UINT uBtn   = LOWORD(wParam) == IDC_FOLDERS ? IDC_CHANGE1 : IDC_CHANGE2;
					HWND hBtn   = GetDlgItem(hDlg, uBtn);
					if( uBtn == IDC_CHANGE1 )
					EnableWindow(hBtn, numSel == 1 ? TRUE : FALSE);
				}
				break;

			case LBN_DBLCLK:
				{
					int numSel =  SendMessage((HWND)lParam, LB_GETSELCOUNT, 0, 0);
					if( numSel == 1 )
					{
						UINT uBtn = LOWORD(wParam) == IDC_FOLDERS ? IDC_CHANGE1 : IDC_CHANGE2;
						HWND hBtn = GetDlgItem(hDlg, uBtn);
						PostMessage(hDlg, uMsg, MAKEWPARAM(uBtn, BN_CLICKED), (LPARAM)hBtn);
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					HWND    hLst = GetDlgItem(hDlg, IDC_FOLDERS);
					int     nLst = SendMessage(hLst, LB_GETCOUNT, 0, 0);
					TCHAR   path[MAX_PATH], *newn;
					tstring name, key;

					for( int f = 0; f < nLst; f++ )
					{
						SendMessage(hLst, LB_GETTEXT, f, (LPARAM)path);
						newn = _tcsstr(path, _T("\t")) + 1;
						key  = sstring::Number(f);
						name = gpIni ? gpIni->Get(_T("SpecialFolders"), key, _T("")) : _T("");
						if( gpIni && _tcscmp(name.c_str(), newn) != 0 )
							gpIni->Set(_T("SpecialFolders"), key, newn);
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}*/

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsFSRNProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			{
				tstring key, name;
				int     maxk = 0;
				int     maxn = 0;
				int     tabs = 0;
				HWND    hLst = GetDlgItem(hDlg, IDC_FOLDERS);
				HDC     hDC  = GetDC(hLst);

				for( int f = 0; f < 256; f++ )
				{
					key  = sstring::Number(f);
					name = gpIni ? gpIni->Get(_T("SpecialFolders"), key, tstring(_T(""))) : _T("");

					if( name.size() )
					{
						{
							LPMALLOC     pMalloc = NULL;
							LPITEMIDLIST pIDL    = NULL;

							SHGetMalloc(&pMalloc);
							SHGetSpecialFolderLocation(NULL, f, &pIDL);
							key = _T("<not used>");

							if( pIDL )
							{
								SHFILEINFO     sfi;
								SHGetFileInfo((LPCTSTR)pIDL, 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME | SHGFI_PIDL);
								pMalloc->Free(pIDL);
								if( *sfi.szDisplayName )
									key = sfi.szDisplayName;
							}

							pMalloc->Release();
						}

						tstring line = key + _T("\t") + name;
						SendMessage(hLst, LB_ADDSTRING, 0, (LPARAM)line.c_str());
						maxk = max(maxk, LOWORD(GetTabbedTextExtent(hDC, key.c_str(),  key.size(),  0, NULL)));
						maxn = max(maxn, LOWORD(GetTabbedTextExtent(hDC, name.c_str(), name.size(), 0, NULL)));
					}
				}

				tabs = (maxk*4)/LOWORD(GetDialogBaseUnits());
				if( maxk || maxn ) SendMessage(hLst, LB_SETHORIZONTALEXTENT, maxk+maxn, 0);
				SendMessage(hLst, LB_SETTABSTOPS, 1, (LPARAM)&tabs);
				ReleaseDC(hLst, hDC);
			}

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_CHANGE1:
						{
							tstring paths;
							TCHAR   path[MAX_PATH] = _T("");
							HWND    hList = GetDlgItem(hDlg, IDC_FOLDERS);
							int*    sels  = new int[1];
							SendMessage(hList, LB_GETSELITEMS, 1,       (LPARAM)sels);
							SendMessage(hList, LB_GETTEXT,     sels[0], (LPARAM)path);
							TCHAR*  tabl  = _tcsstr(path, _T("\t"));
							tstring name  = path;
							name          = name.substr(0, tabl-path+1);
							_tcscpy(path, tabl+1);

							if( DialogBoxParam(ghInstance, MAKEINTRESOURCE(IDD_ADDRSFPATH), hDlg, PropsRSFPProc, (LPARAM)path) == IDOK )
							{
								paths    =  name + path;
								SendMessage(hList, LB_DELETESTRING, sels[0], 0);
								int item =  SendMessage(hList, LB_INSERTSTRING, sels[0], (LPARAM)paths.c_str());
								SendMessage(hList, LB_SETSEL, FALSE, -1);
								SendMessage(hList, LB_SETSEL, TRUE,  item);
							}

							delete [] sels;
						}
						break;
					}
				}
				break;

			case LBN_SELCHANGE:
				{
					int  numSel = SendMessage((HWND)lParam, LB_GETSELCOUNT, 0, 0);
					UINT uBtn   = IDC_CHANGE1;
					HWND hBtn   = GetDlgItem(hDlg, uBtn);
					if(  uBtn  == IDC_CHANGE1 )
					EnableWindow(hBtn, numSel == 1 ? TRUE : FALSE);
				}
				break;

			case LBN_DBLCLK:
				{
					int numSel =  SendMessage((HWND)lParam, LB_GETSELCOUNT, 0, 0);
					if( numSel == 1 )
					{
						UINT uBtn = IDC_CHANGE1;
						HWND hBtn = GetDlgItem(hDlg, uBtn);
						PostMessage(hDlg, uMsg, MAKEWPARAM(uBtn, BN_CLICKED), (LPARAM)hBtn);
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
					HWND    hLst = GetDlgItem(hDlg, IDC_FOLDERS);
					int     nLst = SendMessage(hLst, LB_GETCOUNT, 0, 0);
					TCHAR   path[MAX_PATH], *newn;
					tstring name, key;

					for( int f = 0; f < nLst; f++ )
					{
						SendMessage(hLst, LB_GETTEXT, f, (LPARAM)path);
						newn = _tcsstr(path, _T("\t")) + 1;
						key  = sstring::Number(f);
						name = gpIni ? gpIni->Get(_T("SpecialFolders"), key, tstring(_T(""))) : _T("");
						if( gpIni && _tcscmp(name.c_str(), newn) != 0 )
							gpIni->Set(_T("SpecialFolders"), key, tstring(newn));
					}
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsFSCUProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			{
				tstring ssct;
				tstring sects = gpIni ? gpIni->Get() : _T("");
				size_t  begc  = 0, endc;
				#define DELIM _T(';')
				#define BEGNM  15

				size_t  maxw = 0;
				HWND    hLst = GetDlgItem(hDlg, IDC_COMPUSER);
				HDC     hDC  = GetDC(hLst);

				while( (endc = sects.find(DELIM, begc)) != tstring::npos )
				{
					ssct = sects.substr(begc, endc-begc);
					begc = endc + 1;

					if( ssct.substr(0, BEGNM) == _T("SpecialFolders=") )
					{
						SendMessage(hLst, LB_ADDSTRING, 0, (LPARAM)ssct.c_str()+BEGNM);
						maxw = max(maxw, LOWORD(GetTabbedTextExtent(hDC, ssct.c_str()+BEGNM, ssct.size()-BEGNM, 0, NULL)));
					}
				}

				if( maxw ) SendMessage(hLst, LB_SETHORIZONTALEXTENT, maxw, 0);
				ReleaseDC(hLst, hDC);
			}

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_CHANGE2:
						{
						}
						break;
					}
				}
				break;

			case LBN_SELCHANGE:
				{
					int  numSel = SendMessage((HWND)lParam, LB_GETSELCOUNT, 0, 0);
					UINT uBtn   = IDC_CHANGE2;
					HWND hBtn   = GetDlgItem(hDlg, uBtn);
					if(  uBtn  == IDC_CHANGE1 )
					EnableWindow(hBtn, numSel == 1 ? TRUE : FALSE);
				}
				break;

			case LBN_DBLCLK:
				{
					int numSel =  SendMessage((HWND)lParam, LB_GETSELCOUNT, 0, 0);
					if( numSel == 1 )
					{
						UINT uBtn = IDC_CHANGE2;
						HWND hBtn = GetDlgItem(hDlg, uBtn);
						PostMessage(hDlg, uMsg, MAKEWPARAM(uBtn, BN_CLICKED), (LPARAM)hBtn);
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_APPLY:
				{
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
pathParms* SetDlgInit(HWND hDlg, LPARAM lParam)
{
	TCHAR      ttl[MAX_PATH];
	pathParms* parms = (pathParms*)lParam;
	bool       mod   =  parms->path.size() && parms->path != _T(" ");
	bool       exc   =  parms->type == IDC_EXCADD || parms->type == IDC_EXCMOD;

	SetDlgItemText(hDlg, IDC_PATH, parms->path.c_str());
	GetWindowText (hDlg, ttl,      SIZEOF(ttl));

	tstring    ttls  =  tstring(mod ? _T("Modify ") : _T("Add ")) + ttl;

	SetWindowText(hDlg, ttls.c_str());
	EnableWindow (GetDlgItem(hDlg, IDOK),      mod ? TRUE    : FALSE);
	ShowWindow   (GetDlgItem(hDlg, IDC_LABEL), exc ? SW_SHOW : SW_HIDE);

	dialog::ShowLocale(hDlg);

	return parms;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsAppPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pathParms* parms;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms = SetDlgInit(hDlg, lParam);
			return  TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDOK:
						{
							parms->path = sstring::GetDlgItemText(hDlg, IDC_PATH);
						}
						// drop through to close down the dialog

					case IDCANCEL:
						{
							EndDialog(hDlg, wParam);
						}
						break;
					}
				}
				break;

			case EN_UPDATE:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_PATH:
						{
							tstring text = sstring::GetDlgItemText(hDlg, IDC_PATH);
							EnableWindow(GetDlgItem(hDlg, IDOK), (text.size() && text[0] != _T(' ')) ? TRUE : FALSE);
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, true);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsHokPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pathParms* parms;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms = SetDlgInit(hDlg, lParam);

			static LPCTSTR names[] =
			{
				_T("RegCloseKey"),                    _T("RegConnectRegistryA"),            _T("RegCreateKeyA"),
				_T("RegCreateKeyExA"),                _T("RegDeleteKeyA"),                  _T("RegDeleteValueA"),
				_T("RegEnumKeyA"),                    _T("RegEnumKeyExA"),                  _T("RegEnumValueA"),
				_T("RegFlushKey"),                    _T("RegLoadKeyA"),                    _T("RegNotifyChangeKeyValue"),
				_T("RegOpenKeyA"),                    _T("RegOpenKeyExA"),                  _T("RegQueryInfoKeyA"),
				_T("RegQueryMultipleValuesA"),        _T("RegQueryValueA"),                 _T("RegQueryValueExA"),
				_T("RegReplaceKeyA"),                 _T("RegRestoreKeyA"),                 _T("RegSaveKeyA"),
				_T("RegSetValueA"),                   _T("RegSetValueExA"),                 _T("RegUnLoadKeyA"),
				_T("RegConnectRegistryW"),            _T("RegCreateKeyW"),                  _T("RegCreateKeyExW"),
				_T("RegDeleteKeyW"),                  _T("RegDeleteValueW"),                _T("RegEnumKeyW"),
				_T("RegEnumKeyExW"),                  _T("RegEnumValueW"),                  _T("RegGetKeySecurity"),
				_T("RegLoadKeyW"),                    _T("RegOpenKeyW"),                    _T("RegOpenKeyExW"),
				_T("RegQueryInfoKeyW"),               _T("RegQueryMultipleValuesW"),        _T("RegQueryValueW"),
				_T("RegQueryValueExW"),               _T("RegReplaceKeyW"),                 _T("RegRestoreKeyW"),
				_T("RegSaveKeyW"),                    _T("RegSetKeySecurity"),              _T("RegSetValueW"),
				_T("RegSetValueExW"),                 _T("RegUnLoadKeyW"),
				_T("ShellExecuteA"),                  _T("ShellExecuteExA"),                _T("SHFileOperationA"),
				_T("SHGetFileInfoA"),                 _T("SHGetPathFromIDListA"),           _T("SHGetSpecialFolderPathA"),
				_T("GetExpandedNameA"),               _T("LZOpenFileA"),                    _T("GetFileVersionInfoA"),
				_T("SetEnvironmentVariableA"),        _T("_lopen"),                         _T("_lcreat"),
				_T("CopyFileA"),                      _T("CreateDirectoryA"),               _T("CreateDirectoryExA"),
				_T("CreateFileA"),                    _T("DeleteFileA"),                    _T("FindFirstChangeNotificationA"),
				_T("FindFirstFileA"),                 _T("GetCurrentDirectoryA"),           _T("GetDiskFreeSpaceExA"),
				_T("GetFileAttributesA"),             _T("GetFileAttributesExA"),           _T("GetFullPathNameA"),
				_T("GetLongPathNameA"),               _T("GetModuleFileNameA"),             _T("GetShortPathNameA"),
				_T("LoadLibraryA"),                   _T("LoadLibraryExA"),                 _T("MoveFileA"),
				_T("OpenFile"),                       _T("RemoveDirectoryA"),               _T("SearchPathA"),
				_T("SetCurrentDirectoryA"),           _T("SetFileAttributesA"),             _T("GetPrivateProfileIntA"),
				_T("GetPrivateProfileSectionA"),      _T("GetPrivateProfileSectionNamesA"), _T("GetPrivateProfileStringA"),
				_T("GetPrivateProfileStructA"),       _T("WritePrivateProfileSectionA"),    _T("WritePrivateProfileStringA"),
				_T("WritePrivateProfileStructA"),     _T("GetProfileIntA"),                 _T("GetProfileSectionA"),
				_T("GetProfileStringA"),              _T("WriteProfileSectionA"),           _T("WriteProfileStringA"),
				_T("ShellExecuteW"),                  _T("ShellExecuteExW"),                _T("SHFileOperationW"),
				_T("SHGetFileInfoW"),                 _T("SHGetFolderPathA"),               _T("SHGetFolderPathW"),
				_T("SHGetPathFromIDListW"),           _T("SHGetSpecialFolderPathW"),        _T("GetExpandedNameW"),
				_T("LZOpenFileW"),                    _T("GetFileVersionInfoW"),            _T("DecryptFileA"),
				_T("DecryptFileW"),                   _T("EncryptFileA"),                   _T("EncryptFileW"),
				_T("SetEnvironmentVariableW"),        _T("CopyFileW"),                      _T("CopyFileExA"),
				_T("CopyFileExW"),                    _T("CreateDirectoryW"),               _T("CreateDirectoryExW"),
				_T("CreateFileW"),                    _T("CreateHardLinkA"),                _T("CreateHardLinkW"),
				_T("DeleteFileW"),                    _T("FindFirstChangeNotificationW"),   _T("FindFirstFileW"),
				_T("FindFirstFileExA"),               _T("FindFirstFileExW"),               _T("GetBinaryTypeA"),
				_T("GetBinaryTypeW"),                 _T("GetCompressedFileSizeA"),         _T("GetCompressedFileSizeW"),
				_T("GetCurrentDirectoryW"),           _T("GetDiskFreeSpaceExW"),            _T("GetFileAttributesW"),
				_T("GetFileAttributesExW"),           _T("GetFileSecurityA"),               _T("GetFileSecurityW"),
				_T("GetFullPathNameW"),               _T("GetLongPathNameW"),               _T("GetModuleFileNameW"),
				_T("GetShortPathNameW"),              _T("LoadLibraryW"),                   _T("LoadLibraryExW"),
				_T("MoveFileW"),                      _T("MoveFileExA"),                    _T("MoveFileExW"),
				_T("MoveFileWithProgressA"),          _T("MoveFileWithProgressW"),          _T("RemoveDirectoryW"),
				_T("ReplaceFileA"),                   _T("ReplaceFileW"),                   _T("SearchPathW"),
				_T("SetCurrentDirectoryW"),           _T("SetFileAttributesW"),             _T("SetFileSecurityA"),
				_T("SetFileSecurityW"),               _T("GetPrivateProfileIntW"),          _T("GetPrivateProfileSectionW"),
				_T("GetPrivateProfileSectionNamesW"), _T("GetPrivateProfileStringW"),       _T("GetPrivateProfileStructW"),
				_T("WritePrivateProfileSectionW"),    _T("WritePrivateProfileStringW"),     _T("WritePrivateProfileStructW"),
				_T("GetProfileIntW"),                 _T("GetProfileSectionW"),             _T("GetProfileStringW"),
				_T("WriteProfileSectionW"),           _T("WriteProfileStringW")
			};
			for( size_t f = 0; f < SIZEOF(names); f++ )
				SendDlgItemMessage(hDlg, IDC_PATH, CB_ADDSTRING, 0, (LPARAM)names[f]);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDOK:
						{
							parms->path = sstring::GetDlgItemText(hDlg, IDC_PATH);
						}
						// drop through to close down the dialog

					case IDCANCEL:
						{
							EndDialog(hDlg, wParam);
						}
						break;
					}
				}
				break;

			case EN_UPDATE:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_PATH:
						{
							tstring text = sstring::GetDlgItemText(hDlg, IDC_PATH);
							EnableWindow(GetDlgItem(hDlg, IDOK), (text.size() && text[0] != _T(' ')) ? TRUE : FALSE);
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, true);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsModPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pathParms* parms;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms = SetDlgInit(hDlg, lParam);
			return  TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDOK:
						{
							parms->path = sstring::GetDlgItemText(hDlg, IDC_PATH);
						}
						// drop through to close down the dialog

					case IDCANCEL:
						{
							EndDialog(hDlg, wParam);
						}
						break;
					}
				}
				break;

			case EN_UPDATE:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_PATH:
						{
							tstring text = sstring::GetDlgItemText(hDlg, IDC_PATH);
							EnableWindow(GetDlgItem(hDlg, IDOK), (text.size() && text[0] != _T(' ')) ? TRUE : FALSE);
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, true);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsRegPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pathParms* parms;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms = SetDlgInit(hDlg, lParam);
			return  TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDOK:
						{
							parms->path = sstring::GetDlgItemText(hDlg, IDC_PATH);
						}
						// drop through to close down the dialog

					case IDCANCEL:
						{
							EndDialog(hDlg, wParam);
						}
						break;
					}
				}
				break;

			case EN_UPDATE:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_PATH:
						{
							tstring text = sstring::GetDlgItemText(hDlg, IDC_PATH);
							EnableWindow(GetDlgItem(hDlg, IDOK), (text.size() && text[0] != _T(' ')) ? TRUE : FALSE);
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, true);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsWFSPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pathParms* parms;
	static bool       spcl;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			parms    = SetDlgInit(hDlg, lParam);
			bool mod = parms->path.size() && parms->path != _T(" ");

			EnableWindow(GetDlgItem(hDlg, IDC_LABEL2), mod ? FALSE : TRUE);
			EnableWindow(GetDlgItem(hDlg, IDC_LIST),   mod ? FALSE : TRUE);

			if( !mod )
			{
				for( int f = 0; f < 256; f++ )
				{
					tstring folder = sstring::Number(f);

					if( !SetIniFolder(folder) && folder[0] != _T('<') )
					{
						if( SendDlgItemMessage(hDlg, IDC_LIST, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)folder.c_str()) == CB_ERR )
							SendDlgItemMessage(hDlg, IDC_LIST, CB_ADDSTRING,       (WPARAM) 0, (LPARAM)folder.c_str());
					}
				}
			}

			spcl = false;

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_BROWSE:
						{
							TCHAR   folder[MAX_PATH];
							tstring path = settings::GetFullPath(sstring::GetDlgItemText(hDlg, IDC_PATH));

							if( shell::BrowseToFolder(hDlg, _T("Select the desired directory:"), path.c_str(), folder) )
							{
								if( GetDlgItemChek(hDlg, IDC_RELPATHS) )
								{
//									path = GetRelativeDir(folder);
									path = settings::GetRelDir(folder);
									_tcscpy(folder, path.c_str());
								}

//								PathSetDlgItemPath(hDlg, IDC_PATH, folder);
								sstring::SetDlgItemPath(hDlg, IDC_PATH, folder);
								spcl = false;
							}
						}
						break;

					case IDOK:
						{
							parms->path  = sstring::GetDlgItemText(hDlg, IDC_PATH);
							parms->path += spcl ? _T("?0") : _T("?1");
						}
						// drop through to close down the dialog

					case IDCANCEL:
						{
							EndDialog(hDlg, wParam);
						}
						break;
					}
				}
				break;

			case EN_UPDATE:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_PATH:
						{
							tstring text = sstring::GetDlgItemText(hDlg, IDC_PATH);
							EnableWindow(GetDlgItem(hDlg, IDOK), (text.size() && text[0] != _T(' ')) ? TRUE : FALSE);
						}
						break;
					}
				}
				break;

			case CBN_SELENDOK:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_LIST:
						{
							tstring text = sstring::GetDlgItemText(hDlg, IDC_LIST);
							SetDlgItemText(hDlg, IDC_PATH, text.c_str());
							spcl = true;
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, true);
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK propsDlg::PropsRSFPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static LPTSTR path;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			path = (LPTSTR)lParam;
			::SetDlgItemText(hDlg, IDC_PATH, path);

			EnableWindow(GetDlgItem(hDlg, IDOK), (*path && *path != _T(' ')) ? TRUE : FALSE);

			ShowLocale(hDlg);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					switch( LOWORD(wParam) )
					{
					case IDOK:
						{
							::GetDlgItemText(hDlg, IDC_PATH, path, MAX_PATH);
						}
						// drop through to close down the dialog

					case IDCANCEL:
						{
							EndDialog(hDlg, wParam);
						}
						break;
					}
				}
				break;

			case EN_UPDATE:
				{
					switch( LOWORD(wParam) )
					{
					case IDC_PATH:
						{
							tstring text = sstring::GetDlgItemText(hDlg, IDC_PATH);
							EnableWindow(GetDlgItem(hDlg, IDOK), (text.size() && text[0] != _T(' ')) ? TRUE : FALSE);
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case TTN_POP:
				{
					KillHelp();
				}
				break;
			}
		}
		break;

	case WM_HELP:
		{
			ShowHelp(hDlg, lParam, false);
		}
		break;
	}

	return FALSE;
}
/*
// ----------------------------------------------------------------------------
tstring propsDlg::GetRelativeDir(LPCTSTR path)
{
//	TCHAR   tmppath[MAX_PATH];
	tstring relPath = path;

//	if( PathRelativePathTo(tmppath, settings::IniDir().c_str(), FILE_ATTRIBUTE_DIRECTORY, path, FILE_ATTRIBUTE_DIRECTORY) )
//		relPath = tmppath;
	tstring tmppath = system::PathAbsToRel(settings::IniDir(), true, path, true);

	if( tmppath.size() )     relPath = tmppath;
	if( relPath == _T(".") ) relPath =  _T(".\\");

	return relPath;
}*/

// ----------------------------------------------------------------------------
int propsDlg::GetIniList(ctstring& sect, HWND hDlg, UINT id, int lsttype)
{
	int     i;
	tstring key, path;

	int     maxw = 0;
	tstring sdef = _T("");
	HWND    hLst = GetDlgItem(hDlg, id);
	HDC     hDC  = GetDC(hLst);
	bool    mod  = false;
	int     p    = 1;

	while( true )
	{
		key  = sstring::Number(p);
		path = gpIni ? gpIni->Get(sect, key, sdef) : sdef;
		if( !path.size() ) break;

		switch( lsttype )
		{
		case 0: mod = SetIniRegKey(path); break; // registry
		case 1: mod = SetIniFolder(path); break; // file system
		case 2: mod = true;               break; // modules
		case 3: mod = false;              break; // hooks
		case 4: mod = true;               break; // child apps
		}

		i =
		SendMessage(hLst, LB_ADDSTRING,   0, (LPARAM)path.c_str());
		SendMessage(hLst, LB_SETITEMDATA, i, (LPARAM)mod);
		maxw = max(maxw, LOWORD(GetTabbedTextExtent(hDC, path.c_str(), path.size(), 0, NULL)));
		p++;
	}

	if( maxw ) SendMessage(hLst, LB_SETHORIZONTALEXTENT, maxw, 0);
	ReleaseDC(hLst, hDC);

	return p-1;
}

// ----------------------------------------------------------------------------
void propsDlg::SetIniList(ctstring& sect, HWND hDlg, UINT id, int lsttype)
{
	tstrings olds;
	TCHAR    path[MAX_PATH];
	tstring  key, old, spath;

	tstring  sdef = _T("");
	HWND     hLst = GetDlgItem(hDlg, id);
	int      nLst = SendMessage(hLst, LB_GETCOUNT, 0, 0);
	int      oLst = 0;

	while( true )
	{
		key = sstring::Number(oLst+1);
		old = gpIni ? gpIni->Get(sect, key, sdef) : sdef;
		if( !old.size() ) break;
		olds.push_back(old);
		oLst++;
	}

	for( int p = 0; p < nLst; p++ )
	{
		key   = sstring::Number(p+1);
		SendMessage(hLst, LB_GETTEXT, p, (LPARAM)path);
		spath = path;

		switch( lsttype )
		{
		case 0: GetIniRegKey(spath); break;
		case 1: GetIniFolder(spath); break;
		}

		if( gpIni && (p >= oLst || spath != olds[p]) )
			gpIni->Set(sect, key, spath);
	}

	while( nLst++ < oLst )
	{
		key = sstring::Number(nLst);
		if( gpIni ) gpIni->Set(sect, key);
	}
}

// ----------------------------------------------------------------------------
bool propsDlg::SetIniFolder(tstring& path)
{
	if( _tcsspn(path.c_str(), _T("0123456789")) == path.size() )
	{
		TCHAR dir[MAX_PATH];
		int   folder = _ttoi(path.c_str());

		SHGetSpecialFolderPath(NULL, dir, folder, FALSE);
		path = *dir ? dir : _T("<unknown>");

		if(  !(*dir) )
		{
			SHFILEINFO   sfi;
			LPMALLOC     pMalloc = NULL;
			LPITEMIDLIST pIDL    = NULL;

			SHGetSpecialFolderLocation(NULL, folder, &pIDL);

			if( pIDL )
			{
				if( SHGetFileInfo((LPCTSTR)pIDL, 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME | SHGFI_PIDL) )
					path = _T("<") + tstring(sfi.szDisplayName) + _T(">");

				SHGetMalloc(&pMalloc);

				if( pMalloc )
				{
					pMalloc->Free(pIDL);
					pMalloc->Release();
				}
			}
		}
		return false; // can't modify special folder paths
	}

	return true;
}

// ----------------------------------------------------------------------------
bool propsDlg::SetIniRegKey(tstring& path)
{
	static LPCTSTR hkcr  = _T("HKEY_CLASSES_ROOT");
	static LPCTSTR hkcu  = _T("HKEY_CURRENT_USER");
	static LPCTSTR hklm  = _T("HKEY_LOCAL_MACHINE");
	static LPCTSTR hkus  = _T("HKEY_USERS");
	static LPCTSTR hkcc  = _T("HKEY_CURRENT_CONFIG");
//	static LPCTSTR hkcuc = _T("HKEY_CURRENT_USER_CLASSES");
	int    hkcrl  = lstrlen(hkcr);
	int    hkcul  = lstrlen(hkcu);
	int    hklml  = lstrlen(hklm);
	int    hkusl  = lstrlen(hkus);
	int    hkccl  = lstrlen(hkcc);
//	int    hkcucl = lstrlen(hkcuc);

		 if( path.substr(0, hkcrl)  == hkcr )  path = _T("HKCR") + path.substr(hkcrl);
//	else if( path.substr(0, hkcucl) == hkcuc ) path = _T("HKCR") + path.substr(hkcucl);
	else if( path.substr(0, hkcul)  == hkcu )  path = _T("HKCU") + path.substr(hkcul);
	else if( path.substr(0, hklml)  == hklm )  path = _T("HKLM") + path.substr(hklml);
	else if( path.substr(0, hkusl)  == hkus )  path = _T("HKU")  + path.substr(hkusl);
	else if( path.substr(0, hkccl)  == hkcc )  path = _T("HKCC") + path.substr(hkccl);

	return true;
}

// ----------------------------------------------------------------------------
void propsDlg::GetIniFolder(tstring& path)
{
	TCHAR dir[MAX_PATH];

	for( int f = 0; f < 256; f++ )
	{
		SHGetSpecialFolderPath(NULL, dir, f, FALSE);

		if( *dir && path == dir )
		{
			path = sstring::Number(f);
			break;
		}
	}
}

// ----------------------------------------------------------------------------
void propsDlg::GetIniRegKey(tstring& path)
{
	static LPCTSTR hkcr = _T("HKEY_CLASSES_ROOT");
	static LPCTSTR hkcu = _T("HKEY_CURRENT_USER");
	static LPCTSTR hklm = _T("HKEY_LOCAL_MACHINE");
	static LPCTSTR hkus = _T("HKEY_USERS");
	static LPCTSTR hkcc = _T("HKEY_CURRENT_CONFIG");

		 if( path.substr(0, 4) == _T("HKCR") ) path = hkcr + path.substr(4);
	else if( path.substr(0, 4) == _T("HKCU") ) path = hkcu + path.substr(4);
	else if( path.substr(0, 4) == _T("HKLM") ) path = hklm + path.substr(4);
	else if( path.substr(0, 3) == _T("HKU")  ) path = hkus + path.substr(3);
	else if( path.substr(0, 4) == _T("HKCC") ) path = hkcc + path.substr(4);
}

#endif // LAUNCHPAD

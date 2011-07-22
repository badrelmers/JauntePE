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
#include "buildWiz.h"

#include <shlobj.h>
//#include <shlwapi.h>
#include "settings.h"
#include "resource.h"
#include "sstring.h"
#include "system.h"
#include "shell.h"

// ----------------------------------------------------------------------------
tray*   buildWiz::gpTray;
tstring buildWiz::bpAppPath;
tstring buildWiz::bpPorDir;
tstring buildWiz::bpJPEDir;
bool    buildWiz::bpUseMisc;
bool    buildWiz::bpUseMSI;
bool    buildWiz::bpUseReg;
bool    buildWiz::bpMemReg1;
bool    buildWiz::bpUseFS;
bool    buildWiz::bpRegFillIn;
bool    buildWiz::bpUseIcon;
bool    buildWiz::bpStoreExe;
bool    buildWiz::bpStoreFiles;
bool    buildWiz::bpCopyApp;
bool    buildWiz::bpRenmApp;
bool    buildWiz::bpCopyJPE;
bool    buildWiz::bpDiscov1;
bool    buildWiz::bpLogRun;
bool    buildWiz::bpJustLaunch;
bool    buildWiz::bpJustNjct;
bool    buildWiz::bpJustPipe;
bool    buildWiz::bpRegMerge;
bool    buildWiz::bpRegIgnDel;
bool    buildWiz::bpExcAppDir;
bool    buildWiz::bpWFSMerge;
bool    buildWiz::bpStopMRU;
bool    buildWiz::bpDrvFakes;
BYTE    buildWiz::bpMemReg;
BYTE    buildWiz::bpDiscover;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool buildWiz::DoWizard(HINSTANCE hInstance, HWND hWnd, HICON hIcon, tray* pTray, bool useMouse, listApp* pLA)
{
	bool ret = false;

/*	if( settings::gSkin & gBkgnd )
	{
		HMENU    hMenu = CreatePopupMenu();
		int      app   = 1;
		tstrings apps;

//		for( int b = 0; b < SIZEOF(gOptions); b++ )
		for( int b = 0; b < gNumOpts; b++ )
		{
			if( gOptions[b].build )
			{
				MENUITEMINFO mii = { sizeof(mii), MIIM_DATA, 0, 0, 0, 0, 0, 0, b, 0, 0 };
				AppendMenu(hMenu, MF_STRING, gOptions[b].id, settings::GetMsg(gOptions[b].ttl).c_str());
				CheckMenuItem(hMenu, gOptions[b].id, MF_BYCOMMAND | (*(gOptions[b].pBool) ? MF_CHECKED : MF_UNCHECKED));
				SetMenuItemInfo(hMenu, gOptions[b].id, FALSE, &mii);
			}
		}

		POINT p   = useMouse ? CursorPos() : ControlMid(hWnd, IDBUILD);
		int   cmd = TrackPopupMenu(hMenu, TPM_NONOTIFY | TPM_RETURNCMD, p.x, p.y, 0, hWnd, NULL);

		if( cmd )
		{
			MENUITEMINFO mii = { sizeof(mii), MIIM_DATA };
			GetMenuItemInfo(hMenu, cmd, FALSE, &mii);
			b = mii.dwItemData;
			*(gOptions[b].pBool) = !(*(gOptions[b].pBool));
		}

		DestroyMenu(hMenu);
	}
	else*/
	{
		WORD            ids[] = { IDD_BUILDWIZ1, IDD_BUILDWIZ2, IDD_BUILDWIZ3,
								  IDD_BUILDWIZ4, IDD_BUILDWIZ5, IDD_BUILDWIZ6,
								  IDD_BUILDWIZ7, IDD_BUILDWIZ8, IDD_BUILDWIZ9 };
		DLGPROC         dps[] = { Dialog1Proc,   Dialog2Proc,   Dialog3Proc,
								  Dialog4Proc,   Dialog5Proc,   Dialog6Proc,
								  Dialog7Proc,   Dialog8Proc,   Dialog9Proc };
		int             npgs  =   SIZEOF(ids);
		PROPSHEETPAGE*  psp   =   new PROPSHEETPAGE[npgs];
		LPCTSTR         ttl   =  _T("Build Portable");

		for( int p = 0; p < npgs; p++ )
		{
			ZeroMemory(&psp[p],     sizeof(psp[p]));
			psp[p].dwSize         = sizeof(psp[p]);
			psp[p].dwFlags        = PSP_PREMATURE | PSP_USEHEADERTITLE;
			psp[p].hInstance      = hInstance;
			psp[p].pszTemplate    = MAKEINTRESOURCE(ids[p]);
			psp[p].pszHeaderTitle = ttl;
			psp[p].pfnDlgProc     = dps[p];
			psp[p].lParam         = (LPARAM)NULL;
		}

		PROPSHEETHEADER psh =
		{
//			sizeof(psh), PSH_PROPSHEETPAGE | PSH_USEHICON | PSH_WIZARD | PSH_WIZARD97 | PSH_WIZARDHASFINISH,
//			sizeof(psh), PSH_PROPSHEETPAGE | PSH_USEHICON | PSH_WIZARD,
//			sizeof(psh), PSH_PROPSHEETPAGE | PSH_USEHICON | PSH_WIZARD | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH | PSH_HASHELP,
			sizeof(psh), PSH_PROPSHEETPAGE | PSH_USEHICON | PSH_WIZARD | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
			hWnd, NULL, hIcon, ttl, npgs, 0, psp,
			NULL, NULL, NULL, NULL
		};

		bpAppPath    = settings::IniDir();
		bpPorDir     = settings::IniDir();
		bpJPEDir     = settings::IniDir();
		bpUseMisc    = true;
		bpUseMSI     = true;
		bpUseReg     = settings::gUseReg && settings::gAppReg;
		bpMemReg1    = settings::gMemReg >  0;
		bpUseFS      = settings::gUseFS  && settings::gAppFS;
		bpRegFillIn  = false;
//		bpUseIcon    = settings::gUseIcon;
		bpUseIcon    = false;
		bpStoreExe   = false;
		bpStoreFiles = false;
		bpCopyApp    = false;
		bpRenmApp    = false;
		bpCopyJPE    = false;

		bpDiscov1    = false;
		bpLogRun     = false;
		bpJustLaunch = false;
		bpJustNjct   = false;
		bpJustPipe   = false;
		bpRegMerge   = false;
		bpRegIgnDel  = false;
		bpExcAppDir  = false;
		bpWFSMerge   = false;
		bpStopMRU    = false;
		bpDrvFakes   = false;
		bpMemReg     = settings::gMemReg;
		bpDiscover   = 0;

		if( pLA )
		{
			bpAppPath    = settings::GetFullPath(pLA->path);
			bpPorDir     = settings::GetFullPath(system::PathDir(pLA->path));
//			bpJPEDir     = ?;
			bpUseMisc    = pLA->options.redMisc;
			bpUseMSI     = pLA->options.redMSI;
			bpUseReg     = pLA->options.redReg && pLA->options.appReg;
			bpMemReg1    = pLA->options.memReg >  0;
			bpUseFS      = pLA->options.redFS  && pLA->options.appFS;
			bpRegFillIn  = pLA->options.filReg;
//			bpUseIcon    = pLA->options.useIcon;
//			bpStoreExe   = ?;
//			bpStoreFiles = ?;
//			bpCopyApp    = ?;
//			bpRenmApp    = ?;
//			bpCopyJPE    = ?;
//			bpDiscov1    = ?;
			bpLogRun     = pLA->logrun;
			bpJustLaunch = pLA->noplugins;
			bpJustNjct   = pLA->injectonly;
			bpJustPipe   = pLA->pipeonly;
			bpRegMerge   = pLA->regMerge;
			bpRegIgnDel  = pLA->regIgnDel;
			bpExcAppDir  = pLA->excAppDir;
			bpWFSMerge   = pLA->wfsMerge;
			bpStopMRU    = pLA->stopMRU;
			bpDrvFakes   = pLA->fakedrvs;
			bpMemReg     = pLA->options.memReg;
//			bpDiscover   = ?;
		}

		gpTray = pTray;

		ret = PropertySheet(&psh) > 0;

		if( gpTray )
			gpTray->SetPopup(NULL);

		KillHelp();

		delete [] psp;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK buildWiz::Dialog1Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( gpTray )
				gpTray->SetPopup(GetParent(hDlg));

//			PathSetDlgItemPath(hDlg, IDC_PATH, bpAppPath.c_str());
//			sstring::SetDlgItemPath(hDlg, IDC_PATH, bpAppPath);
			tstring relPath = settings::GetRelPath(bpAppPath.c_str());
			sstring::SetDlgItemPath(hDlg, IDC_PATH, relPath);
			SetVolumeInfo(hDlg, bpAppPath.c_str());

			PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_DISABLEDFINISH);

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
//					LPCTSTR eIDs[] = { _T("Applications"), _T("Shortcuts"), _T("Screen Savers"), _T("Windows Installer Packages"), _T("All Files") };
//					LPCTSTR exes[] = { _T("exe"), _T("lnk"), _T("scr"), _T("msi"), _T("*") };
//					LPCTSTR eIDs[] = { _T("Applications"), _T("Shortcuts"), _T("Screen Savers") };
//					LPCTSTR exes[] = { _T("exe"), _T("lnk"), _T("scr") };
					LPCTSTR eIDs[] = { _T("Applications"), _T("Shortcuts"), _T("Screen Savers"), _T("All Files") };
					LPCTSTR exes[] = { _T("exe"), _T("lnk"), _T("scr"), _T("*") };
					tstring spath  =   system::PathDir(bpAppPath);
					tstring sfile;

					spath = system::GetOpenFile(hDlg, eIDs, exes, SIZEOF(eIDs), _T("Select the desired executable:"), false, spath, sfile, false);

					if( spath.size() )
					{
						SetVolumeInfo(hDlg, spath.c_str());
//						PathSetDlgItemPath(hDlg, IDC_PATH, spath.c_str());
//						sstring::SetDlgItemPath(hDlg, IDC_PATH, spath);
						tstring relPath = settings::GetRelPath(spath.c_str());
						sstring::SetDlgItemPath(hDlg, IDC_PATH, relPath);
						bool next = system::PathIsExecutable(spath);
						PropSheet_SetWizButtons(GetParent(hDlg), next ? PSWIZB_NEXT | PSWIZB_FINISH : PSWIZB_DISABLEDFINISH);
						bpAppPath = spath;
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
			case PSN_SETACTIVE:
				{
					bool next = system::PathIsExecutable(bpAppPath);
					PropSheet_SetWizButtons(GetParent(hDlg), next ? PSWIZB_NEXT | PSWIZB_FINISH : PSWIZB_DISABLEDFINISH);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZFINISH:
				{
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					PostMessage(hDlg, WM_APP, 1, 1);
					return TRUE;
				}
				break;
			}
		}
		break;

	case WM_APP:
		{
			if( wParam == 1 && lParam == 1 )
				PropSheet_SetCurSelByID(GetParent(hDlg), IDD_BUILDWIZ9);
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
BOOL CALLBACK buildWiz::Dialog2Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			CheckDlgButton(hDlg, IDC_COPYAPPEXE, bpCopyApp ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_RENAME,     bpRenmApp ? BST_CHECKED : BST_UNCHECKED);

//			PathSetDlgItemPath(hDlg, IDC_PATH, bpPorDir.c_str());
//			sstring::SetDlgItemPath(hDlg, IDC_PATH, bpPorDir);
			tstring relPath = settings::GetRelDir(bpPorDir.c_str());
			sstring::SetDlgItemPath(hDlg, IDC_PATH, relPath);
			SetVolumeInfo(hDlg, bpPorDir.c_str());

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
					TCHAR   folder[MAX_PATH];
					LPCTSTR start = bpPorDir.c_str();
					bool    okay  = shell::BrowseToFolder(hDlg, _T("Select the desired directory:"), start, folder);

					if( okay )
					{
						SetVolumeInfo(hDlg, folder);
//						PathSetDlgItemPath(hDlg, IDC_PATH, folder);
						sstring::SetDlgItemPath(hDlg, IDC_PATH, folder);
						PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_BACK | PSWIZB_NEXT);
						bpPorDir = folder;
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
			case PSN_SETACTIVE:
				{
					if( bpPorDir == settings::IniDir() && bpAppPath != settings::IniDir() )
					{
						bpPorDir =  system::PathDir(bpAppPath);
//						PathSetDlgItemPath(hDlg, IDC_PATH, bpPorDir.c_str());
						sstring::SetDlgItemPath(hDlg, IDC_PATH, bpPorDir);
					}

					PropSheet_SetWizButtons(GetParent(hDlg), bpPorDir.size() ? PSWIZB_BACK | PSWIZB_NEXT : PSWIZB_BACK);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZNEXT:
			case PSN_WIZFINISH:
				{
					bpCopyApp = IsDlgButtonChecked(hDlg, IDC_COPYAPPEXE) == BST_CHECKED;
					bpRenmApp = IsDlgButtonChecked(hDlg, IDC_RENAME)     == BST_CHECKED;

					if( pSHN->hdr.code == (UINT)PSN_WIZFINISH )
					{
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						PostMessage(hDlg, WM_APP, 1, 1);
						return TRUE;
					}
				}
				break;
			}
		}
		break;

	case WM_APP:
		{
			if( wParam == 1 && lParam == 1 )
				PropSheet_SetCurSelByID(GetParent(hDlg), IDD_BUILDWIZ9);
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
BOOL CALLBACK buildWiz::Dialog3Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			CheckDlgButton(hDlg, IDC_USECURRENT, true      ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_COPYJPERT,  bpCopyJPE ? BST_CHECKED : BST_UNCHECKED);

//			PathSetDlgItemPath(hDlg, IDC_PATH, bpJPEDir.c_str());
//			sstring::SetDlgItemPath(hDlg, IDC_PATH, bpJPEDir);
			tstring relPath = settings::GetRelDir(bpJPEDir.c_str());
			sstring::SetDlgItemPath(hDlg, IDC_PATH, relPath);
			SetVolumeInfo(hDlg, bpJPEDir.c_str());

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
					TCHAR   folder[MAX_PATH];
					LPCTSTR start = bpJPEDir.c_str();
					bool    okay  = shell::BrowseToFolder(hDlg, _T("Select the desired directory:"), start, folder);

					if( okay )
					{
						SetVolumeInfo(hDlg, folder);
//						PathSetDlgItemPath(hDlg, IDC_PATH, folder);
//						sstring::SetDlgItemPath(hDlg, IDC_PATH, folder);
						tstring relPath = settings::GetRelDir(folder);
						sstring::SetDlgItemPath(hDlg, IDC_PATH, relPath);
						PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_BACK | PSWIZB_NEXT);
						bpJPEDir = folder;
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
			case PSN_SETACTIVE:
				{
					if( bpJPEDir == settings::IniDir() && bpPorDir != settings::IniDir() )
					{
						bpJPEDir =  bpPorDir;
//						PathSetDlgItemPath(hDlg, IDC_PATH, bpJPEDir.c_str());
//						sstring::SetDlgItemPath(hDlg, IDC_PATH, bpJPEDir);
						tstring relPath = settings::GetRelDir(bpJPEDir.c_str());
						sstring::SetDlgItemPath(hDlg, IDC_PATH, relPath);
					}

					PropSheet_SetWizButtons(GetParent(hDlg), bpJPEDir.size() ? PSWIZB_BACK | PSWIZB_NEXT : PSWIZB_BACK);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZNEXT:
			case PSN_WIZFINISH:
				{
					bpCopyJPE = IsDlgButtonChecked(hDlg, IDC_COPYJPERT) == BST_CHECKED;

					if( pSHN->hdr.code == (UINT)PSN_WIZFINISH )
					{
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						PostMessage(hDlg, WM_APP, 1, 1);
						return TRUE;
					}
				}
				break;
			}
		}
		break;

	case WM_APP:
		{
			if( wParam == 1 && lParam == 1 )
				PropSheet_SetCurSelByID(GetParent(hDlg), IDD_BUILDWIZ9);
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
BOOL CALLBACK buildWiz::Dialog4Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			bool inmemory  = bpMemReg >  0;
			bool binary    = bpMemReg == 3 || bpMemReg == 5;
			bool partially = bpMemReg == 1;
			bool fully     = bpMemReg == 2 || bpMemReg == 3;
			bool nowrite   = bpMemReg == 4 || bpMemReg == 5;

			CheckOption   (hDlg, bpUseReg);
			CheckDlgButton(hDlg, IDD_BUILDWIZ4_1, inmemory  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_BINTYPE,     binary    ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MEMREG1,     partially ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MEMREG2,     fully     ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MEMREG3,     nowrite   ? BST_CHECKED : BST_UNCHECKED);

			EnableWindow(GetDlgItem(hDlg, IDC_BINTYPE), inmemory ? TRUE : FALSE);
			EnableWindow(GetDlgItem(hDlg, IDC_MEMREG1), inmemory ? TRUE : FALSE);
			EnableWindow(GetDlgItem(hDlg, IDC_MEMREG2), inmemory ? TRUE : FALSE);
			EnableWindow(GetDlgItem(hDlg, IDC_MEMREG3), inmemory ? TRUE : FALSE);

			ShowLocale(hDlg, true);

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) != BN_CLICKED ) break;

			switch( LOWORD(wParam) )
			{
			case IDD_BUILDWIZ4_1:
				{
					bool inmemory  = IsDlgButtonChecked(hDlg, IDD_BUILDWIZ4_1) == BST_CHECKED;
					bool partially = inmemory;
					bool fully     = false;
					bool nowrite   = false;

					CheckDlgButton(hDlg, IDC_MEMREG1, partially ? BST_CHECKED : BST_UNCHECKED);
					CheckDlgButton(hDlg, IDC_MEMREG2, fully     ? BST_CHECKED : BST_UNCHECKED);
					CheckDlgButton(hDlg, IDC_MEMREG3, nowrite   ? BST_CHECKED : BST_UNCHECKED);

					EnableWindow(GetDlgItem(hDlg, IDC_BINTYPE), inmemory ? TRUE : FALSE);
					EnableWindow(GetDlgItem(hDlg, IDC_MEMREG1), inmemory ? TRUE : FALSE);
					EnableWindow(GetDlgItem(hDlg, IDC_MEMREG2), inmemory ? TRUE : FALSE);
					EnableWindow(GetDlgItem(hDlg, IDC_MEMREG3), inmemory ? TRUE : FALSE);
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
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZNEXT:
			case PSN_WIZFINISH:
				{
					bpUseReg = IsDlgButtonChecked(hDlg, IDC_OPTIONYES)   == BST_CHECKED;
					bpMemReg = IsDlgButtonChecked(hDlg, IDD_BUILDWIZ4_1) == BST_CHECKED ? 1 : 0;

					if( bpMemReg )
					{
						bool binary    = IsDlgButtonChecked(hDlg, IDC_BINTYPE) == BST_CHECKED;
						bool partially = IsDlgButtonChecked(hDlg, IDC_MEMREG1) == BST_CHECKED;
						bool fully     = IsDlgButtonChecked(hDlg, IDC_MEMREG2) == BST_CHECKED;
						bool nowrite   = IsDlgButtonChecked(hDlg, IDC_MEMREG3) == BST_CHECKED;

						if( fully )   bpMemReg = !binary ? 2 : 3;
						if( nowrite ) bpMemReg = !binary ? 4 : 5;
					}

					if( pSHN->hdr.code == (UINT)PSN_WIZFINISH )
					{
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						PostMessage(hDlg, WM_APP, 1, 1);
						return TRUE;
					}
				}
				break;
			}
		}
		break;

	case WM_APP:
		{
			if( wParam == 1 && lParam == 1 )
				PropSheet_SetCurSelByID(GetParent(hDlg), IDD_BUILDWIZ9);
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
BOOL CALLBACK buildWiz::Dialog5Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			CheckOption(hDlg, bpUseFS);

			ShowLocale(hDlg, true);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZNEXT:
			case PSN_WIZFINISH:
				{
					bpUseFS = IsDlgButtonChecked(hDlg, IDC_OPTIONYES) == BST_CHECKED;

					if( pSHN->hdr.code == (UINT)PSN_WIZFINISH )
					{
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						PostMessage(hDlg, WM_APP, 1, 1);
						return TRUE;
					}
				}
				break;
			}
		}
		break;

	case WM_APP:
		{
			if( wParam == 1 && lParam == 1 )
				PropSheet_SetCurSelByID(GetParent(hDlg), IDD_BUILDWIZ9);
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
BOOL CALLBACK buildWiz::Dialog6Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			CheckOption(hDlg, bpUseIcon);

			ShowLocale(hDlg, true);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZNEXT:
			case PSN_WIZFINISH:
				{
					bpUseIcon = IsDlgButtonChecked(hDlg, IDC_OPTIONYES) == BST_CHECKED;

					if( pSHN->hdr.code == (UINT)PSN_WIZFINISH )
					{
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						PostMessage(hDlg, WM_APP, 1, 1);
						return TRUE;
					}
				}
				break;
			}
		}
		break;

	case WM_APP:
		{
			if( wParam == 1 && lParam == 1 )
				PropSheet_SetCurSelByID(GetParent(hDlg), IDD_BUILDWIZ9);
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
BOOL CALLBACK buildWiz::Dialog7Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			CheckOption(hDlg, bpStoreExe);

			ShowLocale(hDlg, true);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZNEXT:
			case PSN_WIZFINISH:
				{
					bpStoreExe = IsDlgButtonChecked(hDlg, IDC_OPTIONYES) == BST_CHECKED;

					if( pSHN->hdr.code == (UINT)PSN_WIZFINISH )
					{
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						PostMessage(hDlg, WM_APP, 1, 1);
						return TRUE;
					}
				}
				break;
			}
		}
		break;

	case WM_APP:
		{
			if( wParam == 1 && lParam == 1 )
				PropSheet_SetCurSelByID(GetParent(hDlg), IDD_BUILDWIZ9);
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
BOOL CALLBACK buildWiz::Dialog8Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			CheckOption(hDlg, bpStoreFiles);

			ShowLocale(hDlg, true);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZNEXT:
			case PSN_WIZFINISH:
				{
					bpStoreFiles = IsDlgButtonChecked(hDlg, IDC_OPTIONYES) == BST_CHECKED;

					if( pSHN->hdr.code == (UINT)PSN_WIZFINISH )
					{
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						PostMessage(hDlg, WM_APP, 1, 1);
						return TRUE;
					}
				}
				break;
			}
		}
		break;

	case WM_APP:
		{
			if( wParam == 1 && lParam == 1 )
				PropSheet_SetCurSelByID(GetParent(hDlg), IDD_BUILDWIZ9);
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
BOOL CALLBACK buildWiz::Dialog9Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	struct bldWizItem
	{
		bool*   flag;
		LPCTSTR desc;
	};

	static bldWizItem gBuildItems[] =
	{
		&bpLogRun,     _T("Log run information to file"),
		&bpDiscov1,    _T("Run in discovery usage mode"),
		&bpJustPipe,   _T("Ignore any JPE runtime ini overriding settings"),
		&bpRenmApp,    _T("Rename the application executable to prevent accidental execution"),
		&bpCopyApp,    _T("Copy the application executable to the Portable Directory (if necessary)"),
		&bpCopyJPE,    _T("Copy the JauntePE runtime to the chosen JPE Runtime Dir (if necessary)"),
		&bpUseReg,     _T("Have the portablized application redirect any registry modifications"),
		&bpMemReg1,    _T("Have the portablized application keep the portable registry in memory"),
		&bpRegFillIn,  _T("Have the portablized application fill in the portable registry hierarchy"),
		&bpRegMerge,   _T("Merge portable registry browsing request results with the system registry"),
		&bpRegIgnDel,  _T("Ignore system registry keys for just-deleted portable registry keys"),
		&bpUseFS,      _T("Have the portablized application redirect any special directory modifications"),
		&bpExcAppDir,  _T("Automatically exclude the application directory hierarchy from redirection"),
		&bpWFSMerge,   _T("Merge portable file system browsing request results with the system file system"),
		&bpUseIcon,    _T("Apply the application's executable's icon to the portable launch exe"),
		&bpStoreExe,   _T("Stuff the application's executable file into the portable launch exe"),
		&bpStoreFiles, _T("Stuff the portable registry and file system files into the portable launch exe"),
		&bpJustNjct,   _T("Don't launch (only inject into currently running processes of the app)"),
		&bpJustLaunch, _T("Launch only (no plugins are attached)"),
		&bpUseMisc,    _T("Apply plugins to child processes"),
		&bpUseMSI,     _T("Prevent MS Installer installs")
	};

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			LVCOLUMN lvc  = { 0, 0, 0, 0, 0, 0, 0, 0 };
			LVITEM   lvi  = { LVIF_TEXT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			HWND     hLst =   GetDlgItem(hDlg, IDC_LIST);

			ListView_InsertColumn(hLst, 0, &lvc);
			ListView_SetExtendedListViewStyle(hLst, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);

			for( size_t i = 0; i < SIZEOF(gBuildItems); i++ )
			{
				lvi.iItem   = i;
				lvi.pszText = (LPTSTR)gBuildItems[i].desc;
				ListView_InsertItem(hLst, &lvi);
			}

			ShowLocale(hDlg, true);

			return TRUE;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(GetParent(hDlg), PSWIZB_BACK | PSWIZB_FINISH);

					tstring relPath;
					relPath = settings::GetRelPath(bpAppPath.c_str());
					sstring::SetDlgItemPath(hDlg,  IDD_BUILDWIZ1, relPath);
					relPath = settings::GetRelDir (bpPorDir.c_str());
					sstring::SetDlgItemPath(hDlg,  IDD_BUILDWIZ2, relPath);
					relPath = settings::GetRelDir (bpJPEDir.c_str());
					sstring::SetDlgItemPath(hDlg,  IDD_BUILDWIZ3, relPath);

					HWND hLst = GetDlgItem(hDlg, IDC_LIST);

					for( size_t i = 0; i < SIZEOF(gBuildItems); i++ )
						ListView_SetCheckState(hLst, i, *gBuildItems[i].flag ? TRUE : FALSE);

					ListView_SetColumnWidth(hLst, 0, LVSCW_AUTOSIZE);
				}
				break;

			case TTN_POP:
				{
					KillHelp();
				}
				break;

			case PSN_WIZFINISH:
				{
					HWND hLst = GetDlgItem(hDlg, IDC_LIST);

					for( size_t i = 0; i < SIZEOF(gBuildItems); i++ )
						*gBuildItems[i].flag = ListView_GetCheckState(hLst, i) == TRUE;

					if( bpMemReg  > 0 && !bpMemReg1 )
						bpMemReg  = 0;
					else
					if( bpMemReg == 0 &&  bpMemReg1 )
						bpMemReg  = 1;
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
void buildWiz::CheckOption(HWND hDlg, bool option)
{
	CheckDlgButton(hDlg, IDC_OPTIONYES, option ? BST_CHECKED : BST_UNCHECKED);
	CheckDlgButton(hDlg, IDC_OPTIONNO, !option ? BST_CHECKED : BST_UNCHECKED);
}

// ----------------------------------------------------------------------------
void buildWiz::SetVolumeInfo(HWND hDlg, LPCTSTR path)
{
	tstring vol, ser;
	system::VolumeInfo(*path, vol, ser);
	SetDlgItemText(hDlg, IDC_VOLUME, vol.c_str());
	SetDlgItemText(hDlg, IDC_SERIAL, ser.c_str());
}

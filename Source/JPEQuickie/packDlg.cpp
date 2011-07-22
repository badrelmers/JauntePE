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
#include "packDlg.h"
#include "resource.h"
#include "dialog.h"
#include "string.h"
#include "help.h"

#include <shlobj.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void EnableOK(HWND hDlg)
{
	tchar name[MAX_PATH] = _T("");
	tchar path[MAX_PATH] = _T("");

	GetDlgItemText(hDlg, IDC_PKGNAME, name, SIZEOF(name));
	GetDlgItemText(hDlg, IDC_PKGPATH, path, SIZEOF(path));

	int  nlen = _tcslen  (name);
	int  noka = _tcscspn (name, _T("\\/:*?\"<>|"));
	bool ltzs =  nlen && (name[0] == _T(' ') || name[nlen-1] == _T(' '));
	bool okap =  tstring (path)   !=  main::LoadText(IDS_ERRNOSEL);
	BOOL okay = *name && *path    && (noka == nlen) && !ltzs && okap;

	EnableWindow(GetDlgItem(hDlg, IDOK), okay);

/*	if( IsDlgButtonChecked(hDlg, IDC_QUICKIES) == BST_CHECKED )
	{
		tstring qwiksdir = gRuntime.dir  + QWIKSPTH;
		if( *name ) qwiksdir += CHILDDIR + tstring(name);
		SetDlgItemText(hDlg, IDC_PKGPATH, qwiksdir.c_str());
	}*/
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK PackDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstring       pkgpath;
	static packDlgParms* parms = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pkgpath       = _T("");
			parms         = (packDlgParms*)lParam;
			tstring pkgnm = parms && parms->name.size() ? parms->name : _T("");
			tstring title = gRuntime.apptitl + main::GetWindowText(hDlg);
			tstring name;

			dialog::SetIcon (hDlg, IDI_MAIN);
			SetWindowText   (hDlg, title.c_str());
			SetDlgItemText  (hDlg, IDC_PKGNAME, pkgnm.c_str());
			CheckRadioButton(hDlg, IDC_NORMAL,  IDC_DISCOVERY, IDC_NORMAL);

			dialog::BtnCheck(hDlg, IDC_UPXAPPS,   &gProps.upxApps);
			dialog::BtnCheck(hDlg, IDC_INITOPT,   &gProps.optStartup);
			dialog::BtnCheck(hDlg, IDC_INEXECFG,  &gProps.storeCfg);
			dialog::BtnCheck(hDlg, IDC_BESTFITRT, &gProps.bestFit);

			for( tstringIt eIt = parms->exes.begin(); eIt != parms->exes.end(); ++eIt )
			{
				name = string::split(*eIt, false, false, true, false);
				SendDlgItemMessage(hDlg, IDC_PKGNAME, CB_ADDSTRING, 0, (LPARAM)name.c_str());
			}

			if( !gPkgDirs.size() )
			{
				EnableWindow(GetDlgItem(hDlg, IDC_BROWSEDROP), FALSE);
				ShowWindow  (GetDlgItem(hDlg, IDC_BROWSEDROP), SW_HIDE);
			}

			ret = FALSE;
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
//			case EN_CHANGE:
			case CBN_EDITCHANGE:
			case CBN_SELENDOK:
				{
					switch( ctlID )
					{
					case IDC_PKGNAME:
						{
							if( msgID == CBN_SELENDOK )
							{
								int i  = SendDlgItemMessage(hDlg, IDC_PKGNAME, CB_GETCURSEL, 0, 0);
								if( i != CB_ERR )
								{
									tchar name[MAX_PATH] = _T("");
									SendDlgItemMessage(hDlg, IDC_PKGNAME, CB_GETLBTEXT, i, (LPARAM)name);
									SetDlgItemText(hDlg, IDC_PKGNAME, name);
								}
							}

							EnableOK(hDlg);
						}
						break;
					}
				}
				break;

			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDC_UPXAPPS:
					case IDC_INITOPT:
					case IDC_INEXECFG:
					case IDC_BESTFITRT:
						{
							dialog::BtnCheck(hDlg, ctlID);
						}
						break;

					case IDC_QUICKIES:
						{
							tchar   name[MAX_PATH] = _T("");
							GetDlgItemText(hDlg, IDC_PKGNAME, name, SIZEOF(name));

							tstring qwiksdir = gRuntime.dir + QWIKSPTH;
							BOOL    quickies = IsDlgButtonChecked(hDlg, IDC_QUICKIES) == BST_CHECKED;
							tstring path     = quickies ? qwiksdir : main::LoadText(IDS_ERRNOSEL);

							SetDlgItemText(hDlg, IDC_PKGPATH, path.c_str());

							static UINT ctlIDs[] = { IDC_BROWSE, IDC_NORMAL, IDC_FULLOPT, IDC_PARTOPT, IDC_DISCOVERY, IDC_UPXAPPS, IDC_INITOPT, IDC_INEXECFG, IDC_BESTFITRT };

							for( size_t c = 0; c < SIZEOF(ctlIDs); c++ )
							{
								EnableWindow(GetDlgItem(hDlg, ctlIDs[c]), !quickies);
							}

							EnableOK(hDlg);
						}
						break;

					case IDC_BROWSE:
						{
							tchar        path[MAX_PATH] = _T("");
							LPITEMIDLIST pIDL           = NULL;
							tstring      prompt         = main::LoadText(IDS_BROWSEPKG);
							bool         okay           = false;

							SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, &pIDL);

//							okay = main::BrowseToFolder(hDlg, prompt.c_str(), (LPCTSTR)pIDL, path);
							okay = main::BrowseToFolder(hDlg, prompt.c_str(), pkgpath.size() ? pkgpath.c_str() : (LPCTSTR)pIDL, path);

							IMalloc*     pMalloc;
							SHGetMalloc(&pMalloc);
							pMalloc->Free(pIDL);
							pMalloc->Release();

							if( okay && *path )
							{
								SetDlgItemText(hDlg, IDC_PKGPATH, path);

								tstring dir = string::split(path, true, true);

								if( std::find(gPkgDirs.begin(), gPkgDirs.end(), dir) == gPkgDirs.end() )
								{
									gPkgDirs.push_back(dir);
									std::sort  (gPkgDirs.begin(), gPkgDirs.end());
									std::unique(gPkgDirs.begin(), gPkgDirs.end());
								}
							}

							EnableOK(hDlg);
						}
						break;

					case IDC_BROWSEDROP:
						{
							RECT  r;
							HMENU hPop = CreatePopupMenu();
							HWND  hBtn = GetDlgItem(hDlg, IDC_BROWSE);
							UINT  flgs = TPM_NONOTIFY | TPM_RETURNCMD;

							for( size_t p = 0; p < gPkgDirs.size(); p++ )
								AppendMenu(hPop, MF_STRING, p+1, gPkgDirs[p].c_str());

							GetWindowRect(hBtn, &r);

							int item = TrackPopupMenu(hPop, flgs, r.left, r.bottom, 0, hDlg, NULL);

							DestroyMenu(hPop);

							if( item )
							{
								tstring mrupath = gPkgDirs[item-1];
								tstring savpath = pkgpath;
								pkgpath         = mrupath;

								SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDC_BROWSE, BN_CLICKED), (LPARAM)hBtn);

								if( pkgpath == mrupath )
									pkgpath =  savpath;

							}
						}
						break;

					case IDOK:
						{
							if( !gProps.noPrompts )
							{
								bool optimize = IsDlgButtonChecked(hDlg, IDC_FULLOPT) == BST_CHECKED ||
												IsDlgButtonChecked(hDlg, IDC_PARTOPT) == BST_CHECKED ||
												IsDlgButtonChecked(hDlg, IDC_INITOPT) == BST_CHECKED;
								if( optimize )
								{
									if( main::ErrorMsg(hDlg, NULL, IDS_OPTWARNING, false, MB_YESNO | MB_ICONQUESTION) != IDYES )
										break;
								}
							}

							if( parms )
							{
								tchar name[MAX_PATH], path[MAX_PATH];
								GetDlgItemText(hDlg, IDC_PKGNAME, name, SIZEOF(name));
								GetDlgItemText(hDlg, IDC_PKGPATH, path, SIZEOF(path));

								parms->name   = name;
								parms->path   = path;
								parms->type   = IsDlgButtonChecked(hDlg, IDC_NORMAL)    == BST_CHECKED ? ptNormal    : parms->type;
								parms->type   = IsDlgButtonChecked(hDlg, IDC_FULLOPT)   == BST_CHECKED ? ptFullOpt   : parms->type;
								parms->type   = IsDlgButtonChecked(hDlg, IDC_PARTOPT)   == BST_CHECKED ? ptPartOpt   : parms->type;
//								parms->type   = IsDlgButtonChecked(hDlg, IDC_INITOPT)   == BST_CHECKED ? ptInitOpt   : parms->type;
								parms->type   = IsDlgButtonChecked(hDlg, IDC_DISCOVERY) == BST_CHECKED ? ptDiscovery : parms->type;
								parms->type   = IsDlgButtonChecked(hDlg, IDC_QUICKIES)  == BST_CHECKED ? ptQuickies  : parms->type;
								parms->inexe  = IsDlgButtonChecked(hDlg, IDC_INEXECFG)  == BST_CHECKED;
								parms->bestrt = IsDlgButtonChecked(hDlg, IDC_BESTFITRT) == BST_CHECKED;
								parms->optbeg = IsDlgButtonChecked(hDlg, IDC_INITOPT)   == BST_CHECKED;
							}
						}
						// fall thru to call EndDialog

					case IDCANCEL:
						{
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

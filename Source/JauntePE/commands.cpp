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
#include "main.h"
#include "path.h"
#include "about.h"
#include "shell.h"
#include "msgDlg.h"
#include "string.h"
#include "version.h"
#include "pkgEdit.h"
#include "pkgMake.h"
#include "registry.h"
#include "resource.h"
#include "treeView.h"
#include "prefsEdit.h"
#include "launchEdit.h"

#include <afxres.h>
#include <shlobj.h>
#include <shlwapi.h>
#include "commctrlx.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL MainCommand(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl)
{
	BOOL ret = FALSE;

	switch( ctrlID )
	{
	case  ID_APP_ABOUT:
//	case IDC_APP_ABOUT:
		{
//			about::Init(gRuntime.hModule, hDlg, (void*)BasicDlgProc);
			about::Init(gRuntime.hModule, hDlg, (void*)BasicDlgProc, gRuntime.hFont);
			about::Popup();
		}
		break;

//	case IDCANCEL:
	case ID_APP_EXIT:
		{
			if( !ClearWork(hDlg, true, true) ) break;

//			EndDialog(hDlg, IDOK);
			DestroyWindow(hDlg);
		}
		break;

	case  ID_FILE_NEW:
	case IDC_FILE_NEW:
		{
			if( !SavePkgPrompted(hDlg, gRuntime.wrkpath) ) break;

			pkgApp  papp;
			pkgData pdata;
			pkgDocs pdocs;
			pkgFnts pfont;

			pkgMake::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

			if( pkgMake::PopupNewAll(pdata, papp, pdocs, pfont, _T("New Portable Package Wizard")) )
			{
				if( pdata.appDataIsoCmd )
					NewPkg(hDlg, false,  pdata.appDataIsoCmd, pdata.appDataIgnCmd, pdata.usrDataIsoCmd, pdata.usrDataIgnCmd, false, pdata.name.c_str());

				if( papp.type && papp.path.size() )
					AddApp(hDlg, papp.type, papp.path.c_str());

				if( pdocs.paths.size() )
					AddDocs(hDlg, pdocs.paths);

				if( pfont.paths.size() )
					AddFonts(hDlg, pfont.paths);
			}
		}
		break;

	case  ID_FILE_OPEN:
	case IDC_FILE_OPEN:
	case  ID_FILE_OPEN_DIRECT:
	case  ID_FILE_OPEN_SYNCHD:
		{
			bool dsynchd =  ctrlID == ID_FILE_OPEN_SYNCHD;
			bool inplace =  ctrlID == ID_FILE_OPEN_DIRECT;

			if( dsynchd && !gProps.noshowFODS )
			{
				tstring msg = main::LoadText(_T("Opening a package for synchronized saving use is new functionality, has not been fully tested, and may be buggy.\n\nDo you wish to continue ?"));

				if( msgDlg::Show(hDlg, msg, JPEAPPNM, MB_YESNO | MB_SETFOREGROUND | MB_ICONQUESTION, gRuntime.hFntMsgs, 0, &gProps.noshowFODS) != IDYES )
					break;
			}
			else
			if( inplace && !gProps.noshowFOIP )
			{
				tstring msg = main::LoadText(_T("Directly opening a package for in-place editing and use is new functionality, has not been fully tested, and may be buggy.\n\nDo you wish to continue ?"));

				if( msgDlg::Show(hDlg, msg, JPEAPPNM, MB_YESNO | MB_SETFOREGROUND | MB_ICONQUESTION, gRuntime.hFntMsgs, 0, &gProps.noshowFOIP) != IDYES )
					break;
			}

			tstring path;
//			tstring init =  gRuntime.pkgpath.size() ? gRuntime.pkgpath +  PATHSEP + _T("..") : _T("");
			tstring init =  gRuntime.pkgpath.size() ? gRuntime.pkgpath : _T("");
			tstring titl = _T("Browse to and select the ") JPEAPPNM _T(" 0.6.0 or newer package folder to open:");
			bool    gotp =  main::BrowseToFolder(hDlg, titl.c_str(), init.c_str(), false, true, path);

			if( gotp )
				OpnPkg(hDlg, path, dsynchd, inplace);
		}
		break;

	case  ID_FILE_ADD_APP:
	case IDC_FILE_ADD_APP:
		{
			pkgApp papp;

			pkgMake::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

			if( pkgMake::PopupAddApp(papp, _T("Add App to Package Wizard")) )
			{
				if( papp.type && papp.path.size() )
					AddApp(hDlg, papp.type, papp.path.c_str());
			}
			else
			{
				gRuntime.appinst = false;
			}
		}
		break;

	case  ID_FILE_RUN_APP:
	case IDC_FILE_RUN_APP:
		{
			int item  =  ListView_GetNextItem(GetDlgItem(hDlg, IDC_APPS), (WPARAM)-1, LVNI_FOCUSED | LVNI_SELECTED);
			if( item != -1 )
			{
				RunApp(hDlg, hDlg, item, _T(""));
			}
		}
		break;

	case ID_FILE_SAVE:
		{
			if( gRuntime.pkgpath.empty() )
			{
				SavePkgAs(hDlg, gRuntime.wrkpath);;
			}
			else
			if( SavePkg(hDlg, gRuntime.wrkpath, gRuntime.pkgpath, true, gRuntime.jpechgd) )
			{
				GetPkgsSize(hDlg, false);
				SetAppsList(hDlg, gRuntime.pkgpath.c_str());
				SetCfgsList(hDlg);
				SetTitle   (hDlg, false, false);
			}
		}
		break;

	case ID_FILE_SAVE_AS:
		{
			SavePkgAs(hDlg, gRuntime.wrkpath);
		}
		break;

	case IDC_EDIT_ADD:
		{
			pkgApp  papp;
			pkgDocs pdocs;
			pkgFnts pfont;

			pkgMake::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

			if( pkgMake::PopupAddAll(papp, pdocs, pfont, _T("Add to Package Wizard")) )
			{
				if( papp.type && papp.path.size() )
					AddApp(hDlg, papp.type, papp.path.c_str());

				if( pdocs.paths.size() )
					AddDocs(hDlg, pdocs.paths);

				if( pfont.paths.size() )
					AddFonts(hDlg, pfont.paths);
			}
			else
			{
				gRuntime.appinst = false;
			}
		}
		break;

	case ID_EDIT_ADDDOC:
		{
			pkgDocs pdocs;

			pkgMake::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

			if( pkgMake::PopupAddDoc(pdocs, _T("Add Documents to Package Wizard")) )
			{
				if( pdocs.paths.size() )
					AddDocs(hDlg, pdocs.paths);
			}
		}
		break;

	case ID_EDIT_ADDFONT:
		{
			pkgFnts pfont;

			pkgMake::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

			if( pkgMake::PopupAddFont(pfont, _T("Add Fonts to Package Wizard")) )
			{
				if( pfont.paths.size() )
					AddFonts(hDlg, pfont.paths);
			}
		}
		break;

	case ID_EDIT_COPY:
		{
			HWND hTabs  = GetDlgItem(hDlg, IDC_TABS);
			HWND hData  = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr  = GetDlgItem(hDlg, IDC_REGISTRY);

			if( TabCtrl_GetCurSel(hTabs) == TABCONTENTS )
			{
				tstring   path;
				tstrings  paths;
				tchar     text[1024];
				uint      pbytes =  0;
				int       item   = -1;

				while( (item = ListView_GetNextItem(hData, item, LVNI_SELECTED)) != -1 )
				{
					*text = _T('\0');
					ListView_GetItemText(hData, item, 0, text, SIZEOF(text));

					if( *text && _tcscmp(text, GOBACKLABEL) != 0 )
					{
						path = ContentsDirGet() + PATHSEP + text;

						if( path::Exists(path) )
						{
							paths.push_back(path);
							pbytes += (path.size()+1)*sizeof(tchar);
						}
					}
				}

				if( !paths.size() )        break;
				if( !OpenClipboard(hDlg) ) break;
				if( !EmptyClipboard() )
				{
					CloseClipboard();
					break;
				}

				uint    flags   =  GMEM_MOVEABLE | GMEM_DDESHARE;
				uint    mbytes  =  sizeof(DROPFILES)+pbytes+sizeof(tchar);
				HGLOBAL hGlobal =  GlobalAlloc(flags, mbytes);
				BYTE*   pData   = (BYTE*)GlobalLock(hGlobal);

				if( hGlobal )
				{
					if( pData )
					{
						FillMemory(pData, mbytes, 0);

						DROPFILES* pDF = (DROPFILES*)pData;
						pDF->pFiles    =  sizeof(DROPFILES);
						pDF->pt.x      =  0;
						pDF->pt.y      =  0;
						pDF->fNC       =  TRUE;
#ifdef _UNICODE
						pDF->fWide     =  TRUE;
#else
						pDF->fWide     =  FALSE;
#endif
						BYTE* pPath    =  pData + pDF->pFiles;

						for( size_t p  =  0; p < paths.size(); p++ )
						{
							pbytes =  (paths[p].size()+1)*sizeof(tchar);
							CopyMemory(pPath, paths[p].c_str(), pbytes);
							pPath +=   pbytes;
						}
					}

					GlobalUnlock(hGlobal);
					SetClipboardData(CF_HDROP, hGlobal);
				}

				CloseClipboard();
			}
			else
			if( TabCtrl_GetCurSel(hTabs) == TABREGISTRY )
			{
				tstrings  paths;
				jpeRegKey reg, sub;
				tchar     text[1024];
				tstring   path,  hcursz;
				HKEY      hcur   =   NULL;
				tstring   delim  =  _T("\\\\");
				tstring   curr   =   ContentsRegGet(hcur, hcursz);
				tstring   jpereg =   gRuntime.wrkpath + JPESHPTH2 + _T("jauntePE.reg");
				uint      pbytes =  (jpereg.size()+1)*sizeof(tchar);
				LVITEM    lvi    = { LVIF_PARAM | LVIF_TEXT, -1, 0, 0, 0, text, SIZEOF(text), 0, -1, 0, 0, 0, 0 };

				if( !PkgRegInit() ) break;

				if( reg.Open(hcur, curr.c_str()) != ERROR_SUCCESS )
				{
					PkgRegDeInit();
					break;
				}

				paths.push_back(jpereg);

				while( (lvi.iItem = ListView_GetNextItem(hRegr, lvi.iItem, LVNI_SELECTED)) != -1 )
				{
					path  = _T("");
					*text = _T('\0');

					if( ListView_GetItem(hRegr, &lvi) && *text && _tcscmp(text, GOBACKLABEL) != 0 )
					{
						if( lvi.lParam == 0 && sub.Open(reg.Key(), text) == ERROR_SUCCESS )
						{
							sub.Close();
							path = text;
						}
						else
						if( lvi.lParam == 1 && reg.QueryValueEx(text, NULL, NULL, NULL, NULL) == ERROR_SUCCESS )
						{
							path = text;
						}
					}

					if( path.size() )
					{
						path = string::totstr((int)lvi.lParam) + delim + hcursz + delim + curr + delim + path;
						paths.push_back(path);
						pbytes += (path.size()+1)*sizeof(tchar);
					}
				}

				reg.Close();

				PkgRegDeInit();

				if(  paths.size() < 2 )    break;
				if( !OpenClipboard(hDlg) ) break;
				if( !EmptyClipboard() )
				{
					CloseClipboard();
					break;
				}

				uint    flags   =  GMEM_MOVEABLE | GMEM_DDESHARE;
				uint    mbytes  =  sizeof(DROPREGS)+pbytes+sizeof(tchar);
				HGLOBAL hGlobal =  GlobalAlloc(flags, mbytes);
				BYTE*   pData   = (BYTE*)GlobalLock(hGlobal);

				if( hGlobal )
				{
					if( pData )
					{
						FillMemory(pData, mbytes, 0);

						DROPREGS* pDF = (DROPREGS*)pData;
						pDF->pPaths   =  sizeof(DROPREGS);
#ifdef _UNICODE
						pDF->ucPaths  =  TRUE;
#else
						pDF->ucPaths  =  FALSE;
#endif
						BYTE* pPath   =  pData + pDF->pPaths;

						for( size_t p =  0; p < paths.size(); p++ )
						{
							pbytes =  (paths[p].size()+1)*sizeof(tchar);
							CopyMemory(pPath, paths[p].c_str(), pbytes);
							pPath +=   pbytes;
						}
					}

					GlobalUnlock(hGlobal);
					SetClipboardData(gRuntime.cfRegDrop, hGlobal);
				}

				CloseClipboard();
			}
		}
		break;

	case ID_EDIT_CPY_LAUNCHER:
		{
			HWND hApps =  GetDlgItem(hDlg, IDC_APPS);
			int  item  =  ListView_GetNextItem(hApps, (WPARAM)-1, LVNI_FOCUSED | LVNI_SELECTED);
			if(  item == -1 ) break;

			LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0 };

			if( !ListView_GetItem(hApps, &lvi) ) break;

			size_t launcher  = lvi.lParam & ~LVFF_FANCY_MASK;
			if(    launcher >= gRuntime.launchs.size() ) break;

			if( path::Exists(gRuntime.launchs[launcher]) )
			{
				int     numb = 0;
				tstring name = string::split(gRuntime.launchs[launcher], false, false, true,  false);
				tstring fext = string::split(gRuntime.launchs[launcher], false, false, false, true);
				tstring post,  newp;

				pkgLauncher                                lcfg;
				GetLauncherCfg(gRuntime.launchs[launcher], lcfg);

				do
				{
					post = _T(" (") + string::totstr(++numb) + _T(")");
					newp = gRuntime.wrkpath + PATHSEP + name + post + fext;
				}
				while( path::Exists(newp) );

				lcfg.name += post;

				SetLauncherCfg(hDlg, newp, lcfg, newp);

				SetAppsList(hDlg);
				SelApp     (hDlg, newp);
				SetCfgsList(hDlg, TABLAUNCHER);
				SetTitle   (hDlg, true, false);
			}
		}
		break;

	case ID_EDIT_DEL_LAUNCHER:
		{
			bool okay  = false;
			HWND hApps = GetDlgItem(hDlg, IDC_APPS);
			int  item  = ListView_GetNextItem(hApps, (WPARAM)-1, LVNI_SELECTED);

			while( item != -1 )
			{
				LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0 };

				if( ListView_GetItem(hApps, &lvi) )
				{
					size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;
					if(    launcher < gRuntime.launchs.size() )
					{
						if( path::Exists(gRuntime.launchs[launcher]) )
						{
							gRuntime.deletes.push_back(gRuntime.launchs[launcher]);
							okay = true;
						}
					}
				}

				item = ListView_GetNextItem(hApps, (WPARAM)item, LVNI_SELECTED);
			}

			if( okay )
			{
				SetAppsList(hDlg);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, true, false);
			}
		}
		break;

	case ID_EDIT_DELETE:
		{
			bool okay   = false;
			HWND hFocus = GetFocus();
			HWND hApps  = GetDlgItem(hDlg, IDC_APPS);
			HWND hTabs  = GetDlgItem(hDlg, IDC_TABS);
			HWND hData  = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr  = GetDlgItem(hDlg, IDC_REGISTRY);

			if( hFocus == hApps )
			{
				PostMessage(hDlg, WM_COMMAND, ID_EDIT_DEL_LAUNCHER, 0);
			}
			else
			if( hFocus == hData && TabCtrl_GetCurSel(hTabs) == TABCONTENTS )
			{
				tstring path;
				tchar   text[1024];
				int     item = -1;

				while( (item =  ListView_GetNextItem(hData, item, LVNI_SELECTED)) != -1 )
				{
					*text = _T('\0');
					ListView_GetItemText(hData, item, 0, text, SIZEOF(text));

					if( *text && _tcscmp(text, GOBACKLABEL) != 0 )
					{
						path = ContentsDirGet() + PATHSEP + text;

						if( path::Exists(path) )
						{
							if( path::IsDir(path) )
							{
								if( main::CleanDir(hDlg, path.c_str(), _T("*.*"), false, true) )
								{
									RemoveDirectory(path.c_str());
									okay = true;
								}
							}
							else
							{
								okay |= (DeleteFile(path.c_str()) == TRUE);
							}
						}
					}
				}
			}
			else
			if( hFocus == hRegr && TabCtrl_GetCurSel(hTabs) == TABREGISTRY )
			{
				jpeRegKey reg;
				tstring   hcursz;
				HKEY      hcur   = NULL;
				tstring   curr   = ContentsRegGet(hcur,  hcursz);
				tstring   jpereg = gRuntime.wrkpath  +   JPESHPTH2 + _T("jauntePE.reg");
				bool      root   = hcur == 0 && curr == _T("");

				if(  root )                 break;
				if( !path::Exists(jpereg) ) break;
				if( !PkgRegInit() )         break;

				bool    iskey;
				tstring path;
				tchar   text[1024];
				LVITEM  lvi  = { LVIF_PARAM | LVIF_TEXT, -1, 0, 0, 0, text, SIZEOF(text), -1, 0, 0, 0, 0, 0 };

				while( (lvi.iItem = ListView_GetNextItem(hRegr, lvi.iItem, LVNI_SELECTED)) != -1 )
				{
					*text = _T('\0');

					if( ListView_GetItem(hRegr, &lvi) && *text && _tcscmp(text, GOBACKLABEL) != 0 )
					{
						iskey = lvi.lParam == 0;
						path  = curr;
						path += path.size() && iskey ? PATHSEP : _T("");
						path += iskey                ? text    : _T("");

						if( iskey )
						{
							if( reg.Open(hcur, NULL) == ERROR_SUCCESS )
							{
								okay = reg.DeleteSubKeyTree(path.c_str());
								reg.Close();
							}
						}
						else
						{
							if( reg.Open(hcur, path.c_str()) == ERROR_SUCCESS )
							{
								if( reg.QueryValueEx(text, NULL, NULL, NULL, NULL) == ERROR_SUCCESS )
									okay = reg.DeleteValue(text) == ERROR_SUCCESS;

								reg.Close();
							}
						}
					}
				}

				PkgRegDeInit();

				if( okay )
					jpeRegKey::Dump(false);
			}

			if( okay )
			{
				GetPkgsSize(hDlg, false);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, true);
			}
		}
		break;

	case ID_EDIT_LAUNCH_PREFS:
		{
			HWND hApps =  GetDlgItem(hDlg, IDC_APPS);
			int  item  =  ListView_GetNextItem(hApps, (WPARAM)-1, LVNI_FOCUSED | LVNI_SELECTED);
			if(  item == -1 ) break;

			LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0 };

			if( !ListView_GetItem(hApps, &lvi) ) break;

			size_t launcher  = lvi.lParam & ~LVFF_FANCY_MASK;
			if(    launcher >= gRuntime.launchs.size() ) break;

			if( path::Exists(gRuntime.launchs[launcher]) )
			{
				launchEdit::prefs prefsold;
				prefsold.lpath =  gRuntime.launchs[launcher];
				prefsold.ipath =  prefsold.lpath;
				prefsold.iindx =  0;

				GetLauncherCfg(prefsold.lpath, prefsold.launcher);

				launchEdit::prefs prefsnew = prefsold;

//				launchEdit::Init(gRuntime.hModule, hDlg, (void*)BasicDlgProc);
				launchEdit::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

				if( launchEdit::Popup(&prefsnew) )
				{
					if( prefsnew != prefsold )
					{
//						bool lchg = prefsnew.launcher.lexe.size() && prefsnew.launcher.lexe != prefsold.launcher.lexe;
						bool lchg = prefsnew.launcher != prefsold.launcher;
						bool ichg = prefsnew.ipath    != prefsold.ipath || prefsnew.iindx != prefsold.iindx;

						if( lchg || ichg )
						{
							tstringi launcho = gRuntime.launchs[launcher];
							tstringi launchn = gRuntime.wrkpath + PATHSEP + prefsnew.launcher.lexe;
							launchn         += string::split(launcho, false, false, false, true);
							bool     newf    = path::Exists (launcho) && !path::Exists(launchn);
							bool     same    = launcho ==    launchn;

							if( newf || same )
							{
								if( newf )
								{
									gRuntime.deletes.push_back(launcho);
									CopyFile(launcho.c_str(),  launchn.c_str(), FALSE);
								}
								else
									MoveFile(launcho.c_str(),  launchn.c_str());

								gRuntime.launchs[launcher] = launchn;
							}
						}

						tstring lpath = gRuntime.launchs[launcher];

						if( lchg )
							SetLauncherCfg(hDlg, gRuntime.launchs[launcher], prefsnew.launcher, lpath);

						if( ichg )
						{
							tstring opath = lpath + _T(".old");
							tstring npath = lpath + _T(".new");

							CopyFile(lpath.c_str(), npath.c_str(), FALSE);
							ChgLauncherIcon(lpath, npath, prefsnew.ipath, prefsnew.iindx);

							MoveFile(lpath.c_str(), opath.c_str());
							MoveFile(npath.c_str(), lpath.c_str());
							DeleteFile(opath.c_str());
						}

						SetAppsList(hDlg);
						SelApp     (hDlg, lpath);
						SetCfgsList(hDlg, TABLAUNCHER);
						SetTitle   (hDlg, true, false);
					}
				}
			}
		}
		break;

	case ID_EDIT_MERGE:
	case ID_EDIT_REDIRECT:
		{
			bool    data   =  true;
			HWND    hFocus =  GetFocus();
			HWND    hData  =  GetDlgItem(hDlg, IDC_CONTENTS);
			HWND    hRegr  =  GetDlgItem(hDlg, IDC_REGISTRY);
			HWND    hList  =  NULL;
			LPCTSTR prefx  =  NULL;
			int     sfn    = -1;

			if( hFocus == hData && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS )
			{
				data   =  true;
				hList  =  hData;
				prefx  = _T("Filesystem");
			}
			else
			if( hFocus == hRegr && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABREGISTRY )
			{
				data   =  false;
				hList  =  hRegr;
				prefx  = _T("Registry");
			}

			if( hList )
			{
				int  item  =  ListView_GetNextItem(hList, (WPARAM)-1, LVNI_SELECTED);
				if(  item == -1 ) break;

				tchar                                text[1024] = _T("");
				ListView_GetItemText(hList, item, 0, text, SIZEOF(text));

				if( data )
				{
					LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
					if( !ListView_GetItem(hList, &lvi) || lvi.lParam == -1 ) break;
					sfn = lvi.lParam;
				}

				tstring   hcursz, tfp, key;
				HKEY      hcur  = NULL;
				bool      redir = ctrlID == ID_EDIT_REDIRECT;
//				tstring   cfgp  = gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
				tstring   curr  = data   ?  ContentsDirGet()   :  ContentsRegGet(hcur, hcursz);
				tstring   path  = curr   +  PATHSEP + text;
//				tstring   sfp   = data   ?  main::GetJPESpecialFolderSystSubf(path)                 : path;
				tstring   sfp   = data   ?  shell::GetSpecialFolderPath(sfn)                        : path;
				bool      erase = data   ? (redir ? !pkgEdit::IsPathIncluded(sfp, gRuntime.package) : !pkgEdit::IsPathMerged(sfp, gRuntime.package)) : (redir ? !IsKeyIncluded(path)     : !IsKeyMerged(path));
				tstrings& paths = data   ? (redir ? gRuntime.package.wfsincv                        : gRuntime.package.wfsignv)                      : (redir ? gRuntime.package.regincv : gRuntime.package.regignv);
//				tstring   sect  = redir  ? _T("Include") : _T("Ignore");

/*				sect = prefx + sect;

				if( erase )
				{
					tstringIt it  = paths.begin();

					for( size_t i = 0; i < paths.size(); i++, it++ )
					{
						if( _tcsicmp(paths[i].c_str(), sfp.c_str()) == 0 )
						{
							paths.erase(it);
							break;
						}
					}
				}
				else
				{
					paths.push_back(sfp);
				}

				for( size_t i = 0; i < paths.size()+1; i++ )
				{
					key = string::totstr((int)(i+1));
//					WritePrivateProfile(sect.c_str(), key.c_str(), (LPCTSTR)NULL, cfgp);
				}

				for( size_t i = 0; i < paths.size(); i++ )
				{
					key = string::totstr((int)(i+1));
					tfp = main::GetSpecialFolderPathTokenize(paths[i]);
//					WritePrivateProfile(sect.c_str(), key.c_str(), tfp, cfgp);
				}*/

				if( data && redir && sfn != -1 )
				{
					pkgcfg  package = gRuntime.package;
					tstring sfnstr  = string::totstr(sfn);

					pkgEdit::SetSpecialsPortability(package, sfnstr, sfp, erase);
					PkgCfgUpdate(gRuntime.pkgname,  package);
				}

				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
			}
		}
		break;

	case ID_EDIT_NEW_CDRV:
		{
			tstring dir = gRuntime.wrkpath + JPESHPTH2 + _T("CDrive");

			CreateDirectory(dir.c_str(), NULL);

			SetCfgsList(hDlg);
			SetTitle(hDlg, true);
		}
		break;

	case ID_EDIT_NEW_COMMON:
		{
			tstring dir = gRuntime.wrkpath + JPESHPTH2 + main::GetJPESpecialFolder(CSIDL_COMMON_STARTMENU);
			dir         = dir.substr(0, dir.find_last_of(PATHSEP));
			main::CreateDirHierarchy(dir.c_str());
			SetCfgsList(hDlg);
			SetTitle(hDlg, true);
		}
		break;

	case ID_EDIT_NEW_DTOP:
	case ID_EDIT_NEW_FONTS:
	case ID_EDIT_NEW_MYDOCS:
	case ID_EDIT_NEW_PRGFILES:
	case ID_EDIT_NEW_SYST:
	case ID_EDIT_NEW_WIND:
		{
			int sfn = -1;

			switch( ctrlID )
			{
//			case ID_EDIT_NEW_DTOP:     sfn = CSIDL_DESKTOP;       break;
			case ID_EDIT_NEW_DTOP:     sfn = CSIDL_DESKTOPDIRECTORY; break;
			case ID_EDIT_NEW_FONTS:    sfn = CSIDL_FONTS;         break;
			case ID_EDIT_NEW_MYDOCS:   sfn = CSIDL_PERSONAL;      break;
			case ID_EDIT_NEW_PRGFILES: sfn = CSIDL_PROGRAM_FILES; break;
			case ID_EDIT_NEW_SYST:     sfn = CSIDL_SYSTEM;        break;
			case ID_EDIT_NEW_WIND:     sfn = CSIDL_WINDOWS;       break;
			}

			if( sfn >= 0 )
			{
				main::CreateJPEDirHierarchy(sfn);
				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
			}
		}
		break;

	case ID_EDIT_NEW_HKCR:
	case ID_EDIT_NEW_HKCC:
	case ID_EDIT_NEW_HKCU:
	case ID_EDIT_NEW_HKLM:
	case ID_EDIT_NEW_HKU:
		{
			if( !PkgRegInit() ) break;

			HKEY hKey = NULL;

			switch( ctrlID )
			{
			case ID_EDIT_NEW_HKCR: hKey = HKEY_CLASSES_ROOT;   break;
			case ID_EDIT_NEW_HKCC: hKey = HKEY_CURRENT_CONFIG; break;
			case ID_EDIT_NEW_HKCU: hKey = HKEY_CURRENT_USER;   break;
			case ID_EDIT_NEW_HKLM: hKey = HKEY_LOCAL_MACHINE;  break;
			case ID_EDIT_NEW_HKU:  hKey = HKEY_USERS;          break;
			}

			jpeRegKey reg;
			bool      okay = true;
			tstring   dumy = JPEAPPNM _T("DummyKey");
			LPCTSTR   dusz = dumy.c_str();
			okay           = okay && reg.Create(hKey, dusz) == ERROR_SUCCESS;
			okay           = okay && reg.Close()            == ERROR_SUCCESS;
			okay           = okay && reg.Open(hKey, NULL)   == ERROR_SUCCESS;
			okay           = okay && reg.DeleteSubKey(dusz) == ERROR_SUCCESS;
			okay           = okay && reg.Close()            == ERROR_SUCCESS;
			PkgRegDeInit();
			okay           = okay && jpeRegKey::Dump(true);

			if( okay )
			{
				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
			}
		}
		break;

	case ID_EDIT_NEW_FOLDER:
		{
			tstring curr = ContentsDirGet();
			bool    root = curr == (gRuntime.wrkpath + JPESHPTH);

			if( root )
			{
				ErrorMsg(hDlg,
					_T("Adding to the portable file system root is not allowed.\n\n")
					_T("Left click on the appropriate folder icon to browse into it first.\n")
					_T("If the appropriate folder does not yet exist, right click to add it."),
					_T(""));
			}
			else
			{
				int     nbr   = 1;
				tstring newf  = main::LoadText(_T("New Folder"));
				tstring name  = newf;
				HWND    hData = GetDlgItem(hDlg, IDC_CONTENTS);
				tstring base  = curr + PATHSEP;
				tstring dir   = base + name;

//				while( !CreateDirectory(dir.c_str(), NULL) )
				while( path::Exists(dir) )
				{
					name = newf + _T(" (") + string::totstr(nbr++) + _T(")");
					dir  = base + name;
				}

				main::CreateDirHierarchy(dir.c_str()); // in case current is a virtual folder

				SetCfgsList(hDlg);
				SetTitle(hDlg, true);

				LVFINDINFO fi    = { LVFI_STRING, name.c_str(), 0, 0, 0, 0 };
				int        item  =   ListView_FindItem(hData, -1, &fi);
//				if(        item !=  -1 )
//						   PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hData);
				if(        item !=  -1 )
						   RenameLVItem(hDlg, hData, item);
			}
		}
		break;

	case ID_EDIT_NEW_KEY:
	case ID_EDIT_NEW_BINARY:
	case ID_EDIT_NEW_DWORD:
	case ID_EDIT_NEW_STRING:
	case ID_EDIT_NEW_ESTRING:
	case ID_EDIT_NEW_MSTRING:
		{
			tstring hcursz;
			HKEY    hcur = NULL;
			tstring curr = ContentsRegGet(hcur, hcursz);
			bool    root = hcur == 0 && curr == _T("");

			if( root )
			{
				ErrorMsg(hDlg,
					_T("Adding to the portable registry root is not allowed.\n\n")
					_T("Left click on the appropriate key icon to browse into it first.\n")
					_T("If the appropriate key does not yet exist, right click to add it."),
					_T(""));
			}
			else
			{
				DWORD type = (DWORD)-1;

				switch( ctrlID )
				{
				case ID_EDIT_NEW_KEY:     type = 0;             break;
				case ID_EDIT_NEW_BINARY:  type = REG_BINARY;    break;
				case ID_EDIT_NEW_DWORD:   type = REG_DWORD;     break;
				case ID_EDIT_NEW_STRING:  type = REG_SZ;        break;
				case ID_EDIT_NEW_ESTRING: type = REG_EXPAND_SZ; break;
				case ID_EDIT_NEW_MSTRING: type = REG_MULTI_SZ;  break;
				}

				if( type == (DWORD)-1 ) break;

				jpeRegKey reg1, reg2;
				bool      okay   = false;
				LPCTSTR   label  = type == 0 ? _T("New Key") : _T("New Value");
				tstring   newobj = main::LoadText(label);
				tstring   jpereg = gRuntime.wrkpath + JPESHPTH2 + _T("jauntePE.reg");

				if( !path::Exists(jpereg) ) break;
				if( !PkgRegInit() )         break;

				if( reg1.Open(hcur, curr.c_str() ) != ERROR_SUCCESS )
				{
					PkgRegDeInit();
					break;
				}

				if( type == 0 )
				{
					if( reg2.Create(reg1.Key(), newobj.c_str()) == ERROR_SUCCESS )
					{
						reg2.Close();
						okay = true;
					}
				}
				else
				{
					DWORD  regdw =  0;
					tchar* regsz = _T("\0\0");
					BYTE*  data  =  NULL;
					DWORD  szdt  =  0;

					switch( type )
					{
					case REG_SZ:        data = (BYTE*) regsz; szdt = sizeof(tchar);   break;
					case REG_BINARY:    data = (BYTE*)&regdw; szdt = 0;               break;
					case REG_DWORD:     data = (BYTE*)&regdw; szdt = sizeof(regdw);   break;
					case REG_EXPAND_SZ: data = (BYTE*) regsz; szdt = sizeof(tchar);   break;
					case REG_MULTI_SZ:  data = (BYTE*) regsz; szdt = sizeof(tchar)*2; break;
					}

					if( reg1.SetValueEx(newobj.c_str(), 0, type, data, szdt) == ERROR_SUCCESS )
					{
						okay = true;
					}
				}

				reg1.Close();

				PkgRegDeInit();

				if( okay )
				{
					jpeRegKey::Dump(false);
					SetCfgsList(hDlg);
					SetTitle(hDlg, true);

					HWND       hRegr =   GetDlgItem(hDlg, IDC_REGISTRY);
					LVFINDINFO fi    = { LVFI_STRING, newobj.c_str(), 0, 0, 0, 0 };
					int        item  =   ListView_FindItem(hRegr, -1, &fi);
					if(        item !=  -1 )
							   RenameLVItem(hDlg, hRegr, item);
				}
			}
		}
		break;

	case ID_EDIT_PASTE:
		{
			HWND hFocus = GetFocus();
			HWND hApps  = GetDlgItem(hDlg, IDC_APPS);
			HWND hData  = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr  = GetDlgItem(hDlg, IDC_REGISTRY);

			if( hFocus == hApps )
			{
				int item  =  ListView_GetNextItem(hApps, (WPARAM)-1, LVNI_SELECTED);
				if( item != -1 )
				{
					if( OpenClipboard(hDlg) )
					{
						HDROP hDrop = (HDROP)GetClipboardData(CF_HDROP);

						if( hDrop )
						{
							RunApp(hDlg, hDlg, item, hDrop);

							CloseClipboard();
							break;
						}
					}
				}
			}
			else
			if( hFocus == hData && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS )
			{
				if( OpenClipboard(hDlg) )
				{
					HDROP hDrop = (HDROP)GetClipboardData(CF_HDROP);

					if( hDrop )
					{
						if( !CopyDroppedFiles(hData, hDrop) )
						{
						}
					}

					CloseClipboard();
				}
			}
			else
			if( hFocus == hRegr && TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABREGISTRY )
			{
				tstring hcursz;
				HKEY    hcur = NULL;
				tstring curr = ContentsRegGet(hcur, hcursz);
				bool    root = hcur == 0 && curr == _T("");

				if( root )
				{
					ErrorMsg(hDlg,
						_T("Pasting to the portable registry root is not allowed.\n\n")
						_T("Left click on the appropriate key icon to browse into it first.\n")
						_T("If the appropriate key does not yet exist, right click to add it."),
						_T(""));
					break;
				}

				if( !PkgRegInit() ) break;

				if( !OpenClipboard(hDlg) )
				{
					PkgRegDeInit();
					break;
				}

				HANDLE hDrop = GetClipboardData(gRuntime.cfRegDrop);
				PVOID  pDrop = GlobalLock(hDrop);

				if( !pDrop )
				{
					CloseClipboard();
					PkgRegDeInit();
					break;
				}

				static HKEY    hKeys[] = {     HKEY_CLASSES_ROOT,       HKEY_CURRENT_CONFIG,       HKEY_CURRENT_USER,       HKEY_LOCAL_MACHINE,       HKEY_USERS   };
//				static LPCTSTR keyps[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_CONFIG"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS") };

				bool      okay     =  true;
				DROPREGS* pDropReg = (DROPREGS*)pDrop;
				LPCTSTR   pFiles   = (LPCTSTR)((BYTE*)pDropReg + pDropReg->pPaths);

				pFiles += _tcslen(pFiles) + 1; // ignore portable reg path for now

//				path = string::totstr(lvi.lParam) + delim + hcursz + delim + curr + delim + name;
//				          11111111112222222222333333333344444444445555555555
//				012345678901234567890123456789012345678901234567890123456789
//				0\\HKEY_CURRENT_USER\\Software\Microsoft\\CurrentVersion

				BYTE*     data;
				HKEY      frhKey;
				bool      frvalue;
				DWORD     type,   szdt;
				jpeRegKey regfr,  regto;
				tstring   delim   = _T("\\\\"), frpath, frhcursz, frcurr, frname, tocurr;
				size_t    delimsz =  delim.size(), delim1, delim2, delim3;

				while( *pFiles && okay )
				{
					frpath   = pFiles;
					delim1   = frpath.find  (delim,          0);
					delim2   = frpath.find  (delim,          delim1+delimsz);
					delim3   = frpath.find  (delim,          delim2+delimsz);
					frvalue  = frpath.substr(0,              delim1) == _T("1");
					frhcursz = frpath.substr(delim1+delimsz, delim2-delim1-delimsz);
					frcurr   = frpath.substr(delim2+delimsz, delim3-delim2-delimsz);
					frname   = frpath.substr(delim3+delimsz);
					frhKey   = NULL;

					for( size_t k = 0; k < SIZEOF(hKeys); k++ )
					{
//						if( frhcursz == keyps[k] )
						if( frhcursz == main::GetJPERegKeyName(hKeys[k], false, false) )
						{
							frhKey   =  hKeys[k];
							break;
						}
					}

					if( frhKey &&  frvalue )
					{
						type   = 0;
						data   = NULL;
						szdt   = 0;
						okay   = okay && regfr.Open(frhKey, frcurr.c_str()) == ERROR_SUCCESS;
						okay   = okay && regto.Open(hcur,   curr.c_str())   == ERROR_SUCCESS;
						okay   = okay && regfr.QueryValueEx(frname.c_str(), 0, &type, data, &szdt) == ERROR_SUCCESS;
						okay   = okay && (data = new BYTE[szdt+1]) != NULL;
						okay   = okay && regfr.QueryValueEx(frname.c_str(), 0, &type, data, &szdt) == ERROR_SUCCESS;
						okay   = okay && regto.SetValueEx  (frname.c_str(), 0,  type, data,  szdt) == ERROR_SUCCESS;
						okay   = okay && regfr.Close() == ERROR_SUCCESS;
						okay   = okay && regto.Close() == ERROR_SUCCESS;
						if( data ) delete [] data;
					}
					else
					if( frhKey && !frvalue )
					{
						frcurr = frcurr.size() ? frcurr + PATHSEP + frname : frname;
						tocurr = curr.size()   ? curr   + PATHSEP + frname : frname;
						okay   = okay && regfr.Open  (frhKey, frcurr.c_str()) == ERROR_SUCCESS;
						okay   = okay && regto.Create(hcur,   tocurr.c_str()) == ERROR_SUCCESS;
						okay   = okay && regfr.CopyTo(regto);
						okay   = okay && regfr.Close() == ERROR_SUCCESS;
						okay   = okay && regto.Close() == ERROR_SUCCESS;
					}

					pFiles += frpath.size() + 1;
				}

				GlobalUnlock(hDrop);

				PkgRegDeInit();

				if( okay )
				{
					jpeRegKey::Dump(false);

					SetCfgsList(hDlg);
					SetTitle(hDlg, true);

//					HWND       hRegr =   GetDlgItem(hDlg, IDC_REGISTRY);
//					LVFINDINFO fi    = { LVFI_STRING, newobj.c_str() };
//					int        item  =   ListView_FindItem(hRegr, -1, &fi);
//					if(        item !=  -1 )
//						   PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hRegr);
				}
			}

			CloseClipboard();
		}
		break;

	case ID_EDIT_PKG_PREFS:
		{
			tstring cfgpath = gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");
			int     curcfg  = GetPrivateProfileInt(_T("Package"), _T("Vers"), -1, cfgpath.c_str());

			if( curcfg != CURPACKAGVERS )
			{
				tstring  msg = _T("The Package Settings Special folders list's storage and ")
							   _T("merge indicators are invalid if the package is not using ")
							   _T("the current version configuration.\n\n")
							   _T("Use Edit->Upgrade Package to upgrade the package's ")
							   _T("configuration so that it is current.");

				ErrorMsg(hDlg, msg.c_str(), _T(""));
				break;
			}

			{
/*#ifdef _DEBUG
				static bool noWarn =  false;
				static LPCTSTR msg = _T("Package editing is undergoing a major overhaul, so it is not available except in DEBUG builds.\n\nEven in DEBUG builds, you should expect things to go wrong and for the package configuration (internal data and file) to be trashed.\n\nDo you wish to continue?");
				if( !noWarn && msgDlg::Show(hDlg, msg, JPEAPPNM, MB_YESNO | MB_SETFOREGROUND | MB_ICONQUESTION, gRuntime.hFntMsgs, 0, &noWarn) != IDYES ) break;
#else
				static LPCTSTR msg = _T("Package editing is undergoing a major overhaul, so it is not available except in DEBUG builds.");
				ErrorMsg(hDlg, msg,  _T(""));
				break;
#endif*/
			}

			pkgEdit::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, WM_APP_SHOWADV, gProps.useadvs, gRuntime.hFont);

			tstring pkgname = gRuntime.pkgname;
			pkgcfg  package = gRuntime.package;

			if( pkgEdit::Popup(pkgname, package) )
			{
				if( PkgCfgUpdate(pkgname, package) )
				{
					LoadCfgWFS();
					SetCfgsList(hDlg);
					SetTitle(hDlg, true);
				}
			}
		}
		break;

	case ID_EDIT_REFRESH:
		{
			if( !gRuntime.norefresh )
				SetCfgsList(hDlg);

			gRuntime.norefresh = false; // force refresh usage back on
		}
		break;

	case ID_EDIT_RELTOROOT:
	case ID_EDIT_RELOUTREL:
	case ID_EDIT_RELOUTABS:
		{
			HWND hTabs  = GetDlgItem(hDlg, IDC_TABS);
			HWND hData  = GetDlgItem(hDlg, IDC_CONTENTS);

			if( TabCtrl_GetCurSel(hTabs) != TABCONTENTS ) break;
			if( ListView_GetSelectedCount(hData) == 0 )   break;
#ifdef _DEBUG
			if( ctrlID != ID_EDIT_RELTOROOT )
#endif
			{
				ErrorMsg(hDlg, _T("The selected feature is not yet available."), _T(""));
				break;
			}
#ifdef _DEBUG
			size_t   pos;
			tstrings paths;
			tstring  name, path;
			tchar    text[1024];
			LVITEM   lvi  = { LVIF_TEXT | LVIF_PARAM, -1, 0, 0, 0, text, SIZEOF(text), 0, 0, 0, 0, 0, 0 };

			while( (lvi.iItem = ListView_GetNextItem(hData, lvi.iItem, LVNI_SELECTED)) != -1 )
			{
				*text = _T('\0');

				if( !ListView_GetItem(hData, &lvi) ) continue;

				name  = text;

				if( lvi.lParam != -1 )
				{
					name = main::GetJPESpecialFolder(lvi.lParam);
					pos  = name.rfind(PATHSEP);

					if( pos != tstring::npos )
						name = name.substr(pos+1);
				}

				path = ContentsDirGet() + PATHSEP + name;

				if( name == GOBACKLABEL ) continue;
				if( !path::Exists(path) ) continue;
				if( !path::IsDir (path) ) continue;

				if( lvi.lParam != -1 )
				{
					// path is a special folder

					tstring frdpath = path;
					tstring subname = string::split(path, false, false, true, false);
					tstring sfspath = tstring(_T("..")) + PATHSEP   +  subname;
					tstring todpath = gRuntime.wrkpath  + PATHSEP   +  subname;
					tstring cfgpath = gRuntime.wrkpath  + JPESHPTH2 + _T("JauntePE_jauntePE.ini");

					if( !path::Exists(todpath) )
					{
						if( MoveFile(frdpath.c_str(), todpath.c_str()) )
						{
							int     sfn   = (int)lvi.lParam;
							tstring sfnsz = string::totstr(sfn);

							WritePrivateProfile(_T("SpecialFolders"), sfnsz.c_str(), sfspath, cfgpath);

							tstring    subpath;
							array<int> subsfns;
							tstrings   subdirs = main::GetJPESpecialFolderSubs(sfn, false, subsfns, 0, true, false, false);

							for( size_t s = 0; s < subdirs.size(); s++ )
							{
								subpath = sfspath + PATHSEP + subdirs[s];
								sfnsz   = string::totstr(subsfns[s]);
								WritePrivateProfile(_T("SpecialFolders"), sfnsz.c_str(), subpath, cfgpath);
							}
						}
						else
							ErrorMsg(hDlg, _T("An error occurred during relocation of the folder."), _T(""));
					}
				}
				else
					ErrorMsg(hDlg, _T("The selected feature is not yet available."), _T(""));
			}
#endif
		}
		break;

	case ID_EDIT_REN_LAUNCHER:
		{
			HWND hApps  =  GetDlgItem(hDlg, IDC_APPS);
			int  item   =  ListView_GetNextItem(hApps, (WPARAM)-1, LVNI_FOCUSED | LVNI_SELECTED);
			if(  item  != -1 )
				 ListView_EditLabel(hApps, item);
		}
		break;

	case ID_EDIT_RENAME:
		{
			HWND hFocus = GetFocus();
			HWND hTabs  = GetDlgItem(hDlg, IDC_TABS);
			HWND hData  = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr  = GetDlgItem(hDlg, IDC_REGISTRY);

			if( hFocus == hData && TabCtrl_GetCurSel(hTabs) == TABCONTENTS )
			{
				if( ListView_GetSelectedCount(hData) != 1 ) break;

				int item =   ListView_GetNextItem(hData, (WPARAM)-1, LVNI_SELECTED);
				if( item == -1 ) break;

				tchar  text[1024] =  _T("");
				LVITEM lvi        = { LVIF_PARAM | LVIF_TEXT, item, 0, 0, 0, text, SIZEOF(text), -1, 0, 0, 0, 0, 0 };

				if( !ListView_GetItem(hData, &lvi) )  break;
				if( !text[0] )                        break;
				if( _tcscmp(text, GOBACKLABEL) == 0 ) break;

				tstring path = ContentsDirGet() + PATHSEP + text;

				if( path::Exists(path) && lvi.lParam == -1 )
				   PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hData);
				else
					ErrorMsg  (hDlg, _T("Special folders cannot be renamed."), _T(""));
			}
			else
			if( hFocus == hRegr && TabCtrl_GetCurSel(hTabs) == TABREGISTRY )
			{
				if( ListView_GetSelectedCount(hRegr) != 1 ) break;

				int item =   ListView_GetNextItem(hRegr, (WPARAM)-1, LVNI_SELECTED);
				if( item == -1 ) break;

				tchar  text[1024] =  _T("");
				LVITEM lvi        = { LVIF_PARAM | LVIF_TEXT, item, 0, 0, 0, text, SIZEOF(text), -1, 0, 0, 0, 0, 0 };

				if( !ListView_GetItem(hRegr, &lvi) )  break;
				if( !text[0] )                        break;
				if( _tcscmp(text, GOBACKLABEL) == 0 ) break;

				jpeRegKey reg;
				tstring   hcursz;
				HKEY      hcur   = NULL;
				bool      iskey  = lvi.lParam ==  0;
				tstring   curr   = ContentsRegGet(hcur, hcursz);
				tstring   path   = curr;
				path            += path.size() && iskey ?   PATHSEP   : _T("");
				path            += iskey                ?   text      : _T("");
				tstring   jpereg = gRuntime.wrkpath     +   JPESHPTH2 + _T("jauntePE.reg");
				bool      root   = hcur == 0 && curr    == _T("");

				if( root )                  break;
				if( !path::Exists(jpereg) ) break;
				if( !PkgRegInit() )         break;

				if( reg.Open(hcur, path.c_str()) != ERROR_SUCCESS )
				{
					PkgRegDeInit();
					break;
				}

				if( iskey || (!iskey && reg.QueryValueEx(text, NULL, NULL, NULL, NULL) == ERROR_SUCCESS) )
				{
					PostMessage(hDlg, WM_APP_LVRENAME, item, (LPARAM)hRegr);
				}

				reg.Close();

				PkgRegDeInit();
			}
		}
		break;

	case ID_EDIT_SELECT_ALL:
		{
			HWND hFocus = GetFocus();
			HWND hApps  = GetDlgItem(hDlg, IDC_APPS);
			HWND hTabs  = GetDlgItem(hDlg, IDC_TABS);
			HWND hData  = GetDlgItem(hDlg, IDC_CONTENTS);
			HWND hRegr  = GetDlgItem(hDlg, IDC_REGISTRY);

			if( hFocus == hApps )
			{
				ListView_SetItemState(hFocus, (WPARAM)-1, LVIS_SELECTED, LVIS_SELECTED);
				ListView_SetItemState(hFocus,  0,         LVIS_FOCUSED,  LVIS_FOCUSED);
			}
			else
			if( hFocus == hData && TabCtrl_GetCurSel(hTabs) == TABCONTENTS )
			{
				tstring   curr = ContentsDirGet();
				bool      root = curr == (gRuntime.wrkpath + JPESHPTH);

				if( !root )
				{
					ListView_SetItemState(hFocus, (WPARAM)-1, LVIS_SELECTED, LVIS_SELECTED);
					ListView_SetItemState(hFocus,  0,         0,             LVIS_SELECTED);
					ListView_SetItemState(hFocus,  1,         LVIS_FOCUSED,  LVIS_FOCUSED);
				}
			}
			else
			if( hFocus == hRegr && TabCtrl_GetCurSel(hTabs) == TABREGISTRY )
			{
				tstring   hcursz;
				HKEY      hcur = NULL;
				tstring   curr = ContentsRegGet(hcur,  hcursz);
				bool      root = hcur == 0 && curr == _T("");

				if( !root )
				{
					ListView_SetItemState(hFocus, (WPARAM)-1, LVIS_SELECTED, LVIS_SELECTED);
					ListView_SetItemState(hFocus,  0,         0,             LVIS_SELECTED);
					ListView_SetItemState(hFocus,  1,         LVIS_FOCUSED,  LVIS_FOCUSED);
				}
			}
		}
		break;

	case ID_EDIT_SET_DEF:
	case ID_EDIT_SET_DEF2:
		{
			HWND hData =  GetDlgItem(hDlg, IDC_CONTENTS);
			int  item  =  ListView_GetNextItem(hData, (WPARAM)-1, LVNI_SELECTED);
			if(  item == -1 ) break;

			tchar                                text[1024] = _T("");
			ListView_GetItemText(hData, item, 0, text, SIZEOF(text));
			if( !text[0] ) break;

			tstring path, exeregp;
			bool    isapp = ctrlID == ID_EDIT_SET_DEF;

			if(  isapp && !GetAppInPkg   (hDlg, path) ) break;
			if( !isapp && !GetAppLauncher(hDlg, path) ) break;

			if( !isapp )
			{
				pkgLauncher          cfg;
				GetLauncherCfg(path, cfg);

//				tstring ldir    = string::split(path, true, true);
				tstring ldir    = gRuntime.wrkpath;
				path            = path::RelPathToAbs(ldir, cfg.apath);
			}

//			if( isapp )
//			{
//				tstring sfp     = main::GetJPESpecialFolderPath(path);
//				tstring jpesfp  = gRuntime.wrkpath + JPESHPTH2 + sfp;
//				tstring pathend = path.substr(jpesfp.size());
//				int     sfpn    = main::GetJPESpecialFolderName(sfp);
				tstring subf;
				int     sfn = main::GetJPESpecialFolder(path, subf);

//				exeregp = _T("\"%JPE") + string::totstr(sfpn) + _T("L%") + pathend + _T("\" \"%1\"");
				exeregp = _T("\"%JPE") + string::totstr(sfn) + _T("L%") + subf + _T("\" \"%1\"");
//			}

			if( exeregp.empty() ) break;

			tstring docext   =  string::split(text, false, false, false, true);
			docext           =  docext.size() > 1 ? docext.substr(1) : _T("");
			tstring docfile  =  docext + _T("file");
			tstring docdesc  =  docext + _T(" Document");
			tstring jpereg   =  gRuntime.wrkpath + JPESHPTH2 + _T("jauntePE.reg");
			tstring jpecfg   =  gRuntime.wrkpath + JPESHPTH2 + _T("JauntePE_jauntePE.ini");

			if( !IsRuntimeOkay(hDlg) ) break;

			jpeRegKey reg;

			if( !PkgRegInit() )
			{
				ErrorMsg(hDlg, _T("Unable to initialize the portable registry."), _T(""));
				break;
			}

			bool    okayc    =  true;
			bool    okays    =  true;
			tstring hkcrkey1 = _T(".")   +  docext;
			tstring hkcrkey2 =  docext   + _T("file");
			tstring hkcrkey3 =  hkcrkey2 + _T("\\shell\\open\\command");
			tstring hkcukey1 = _T("HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\.") + docext;

			okayc = okayc && reg.Create(HKEY_CLASSES_ROOT, hkcrkey1.c_str()) == ERROR_SUCCESS;
			okays = okayc && reg.SetValue(NULL, REG_SZ, docfile.c_str(), docfile.size()*sizeof(tchar)) == ERROR_SUCCESS;
			okayc = okayc && reg.Close() == ERROR_SUCCESS;
			okayc = okayc && reg.Create(HKEY_CLASSES_ROOT, hkcrkey2.c_str()) == ERROR_SUCCESS;
			okays = okayc && reg.SetValue(NULL, REG_SZ, docdesc.c_str(), docdesc.size()*sizeof(tchar)) == ERROR_SUCCESS;
			okayc = okayc && reg.Close() == ERROR_SUCCESS;
			okayc = okayc && reg.Create(HKEY_CLASSES_ROOT, hkcrkey3.c_str()) == ERROR_SUCCESS;
			okays = okayc && reg.SetValue(NULL, REG_SZ, exeregp.c_str(), exeregp.size()*sizeof(tchar)) == ERROR_SUCCESS;
			okayc = okayc && reg.Close() == ERROR_SUCCESS;

			PkgRegDeInit();

			if( okayc && okays )
			{
				jpeRegKey::Dump(false);

				WritePrivateProfile(_T("RegistryInclude"), _T("88"), hkcrkey1, jpecfg);
				WritePrivateProfile(_T("RegistryInclude"), _T("89"), hkcukey1, jpecfg);

				WritePrivateProfile(_T("RegistryIgnore"),  _T("88"), hkcrkey1, jpecfg);
				WritePrivateProfile(_T("RegistryIgnore"),  _T("89"), hkcukey1, jpecfg);

				if( GetPrivateProfileInt(_T("Registry"), _T("Use"), -1, jpecfg.c_str()) != 1 )
				{
					ErrorMsg(hDlg, _T("The package does not include portable registry storage.\n\n")
								   _T("Which means the portable app you chose to use as the doc ")
								   _T("type's default app will not be used except via ") JPEAPPNM
								   _T("'s Package Contents tab."), _T(""));
				}

				GetPkgsSize(hDlg, false);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, true);
			}
			else
			{
				ErrorMsg(hDlg, _T("Unable to complete the request due to a portable registry error."), _T(""));
				SetCfgsList(hDlg);
			}
		}
		break;

	case ID_EDIT_SETTINGS:
		{
			props p = gProps;

			prefsEdit::Init(gRuntime.hModule, hDlg, (void*)PropSheetProc, (void*)WizardDlgProc, (void*)BasicDlgProc, gRuntime.hFont);

			if( prefsEdit::Popup() )
			{
				MainUpdateLocale (hDlg);
				SetListViewStyles(hDlg);

//				if( p.cnttree != gProps.cnttree )
				if( p.cnttree != gProps.cnttree || p.cntvirt != gProps.cntvirt )
				{
//					if( gProps.cnttree )
					{
						NMHDR nmh = { GetDlgItem(hDlg, IDC_TABS), IDC_TABS, TCN_SELCHANGE };
						PostMessage(hDlg, WM_NOTIFY, IDC_TABS, (LPARAM)&nmh);
					}
//					else
//					{
//					}
				}
			}
		}
		break;

	case ID_EDIT_UPGRADERT:
		{
			pkgLauncher lcfg;
			tstring     apth, fpth, lpth;
			tstring     curDir       = ContentsDirGet();
			int         logtype      = gRuntime.package.logtype;
			tstring     dlltype      = logtype == 2 ? _T("dbg") : (logtype == 1 ? _T("log") : _T("min"));
			tstring     jpeDir       = gRuntime.wrkpath +  JPESHPTH2;
			tstring     jplCurPath   = gRuntime.dir     +  PATHSEP + _T("Toolbox") + PATHSEP +  JPERUNNM32;
			tstring     dllCurDir    = gRuntime.dir     +  PATHSEP + _T("Runtime") + PATHSEP + _T("jauntePE") + PATHSEP + dlltype + PATHSEP;
			tstring     dllCurPath32 = dllCurDir        +  JPEDLLNM32;
			tstring     dllCurPath64 = dllCurDir        +  JPEDLLNM64;
			tstring     cfgNewPath   = jpeDir           + _T("JauntePE_jauntePE.ini");
			tstring     dllNewPath32 = jpeDir           +  JPEDLLNM32;
			tstring     dllNewPath64 = jpeDir           +  JPEDLLNM64;
			tstring     regCurPath   = jpeDir           + _T("jauntePE.reg");
			int         curcfg       = GetPrivateProfileInt(_T("Package"), _T("Vers"), -1, cfgNewPath.c_str());
			LPCTSTR     jpthsz       = jpeDir.c_str();
			size_t      jpthlen      = jpeDir.size();
			bool        installer    = false;
			bool        packaged     = false;
			bool        changed      = false;
			bool        regokay      = IsRuntimeOkay();
			bool        need32       = path::Exists(dllNewPath32);
			bool        need64       = path::Exists(dllNewPath64);

			main::SetCursor(true);
			main::SetStatusText(hDlg, main::LoadText(_T("Upgrading...")));

			bool bits32ok = !need32 || (need32 && CopyFile(dllCurPath32.c_str(), dllNewPath32.c_str(), FALSE));
			bool bits64ok = !need64 || (need64 && CopyFile(dllCurPath64.c_str(), dllNewPath64.c_str(), FALSE));

			if( bits32ok && bits64ok )
			{
				changed = true;

				if( !regokay )
				{
					jpeRegKey reg;

					if( PkgRegInit() )
					{
						PkgRegDeInit();
						jpeRegKey::Dump(true);
					}
				}

				if( curcfg != CURPACKAGVERS )
				{
					tstring path;
					pkgcfg  package = gRuntime.package;

					gContents.Lock();
					NewWorkSetup(0, 0, 0, 0);
					SetWFSCurr(curDir);
					LoadCfgWFS();
					gContents.Unlock();

					WritePrivateProfile(_T("RegistryExclude"), package.regexck, package.regexcv, cfgNewPath);
					WritePrivateProfile(_T("RegistryInclude"), package.reginck, package.regincv, cfgNewPath);
					WritePrivateProfile(_T("RegistryIgnore"),  package.regignk, package.regignv, cfgNewPath);

					if( curcfg == 1 && package.wfsexcv.size() == 1 && package.wfsexcv[0] == _T("*") )
					{
						// skip excs and incs since they'll conflict with new method
					}
					else
					{
						for( size_t i = 0; i < package.wfsexck.size(); i++ )
						{
							path = main::GetSpecialFolderPathTokenize(package.wfsexcv[i]);
							WritePrivateProfile(_T("FilesystemExclude"), package.wfsexck[i].c_str(), path, cfgNewPath);
						}

						for( size_t i = 0; i < package.wfsinck.size(); i++ )
						{
							path = main::GetSpecialFolderPathTokenize(package.wfsincv[i]);
							WritePrivateProfile(_T("FilesystemInclude"), package.wfsinck[i].c_str(), path, cfgNewPath);
						}
					}

					for( size_t i = 0; i < package.wfsignk.size(); i++ )
					{
						path = main::GetSpecialFolderPathTokenize(package.wfsignv[i]);
						WritePrivateProfile(_T("FilesystemIgnore"), package.wfsignk[i].c_str(), path, cfgNewPath);
					}

					WritePrivateProfile(_T("SpecialFolders"), package.wfspclk, package.wfspclv, cfgNewPath);
				}

				version cver(jplCurPath);
				wstring cbld = cver.GetSpecialBuild(), lbld;

				for( size_t l = 0; l < gRuntime.launchs.size(); l++ )
				{
					version lver(gRuntime.launchs[l]);
					lbld =  lver.GetSpecialBuild();

//					if( !GetLauncherCfg(gRuntime.launchs[l], type, vers, apth) )
					if( !GetLauncherCfg(gRuntime.launchs[l], lcfg) || (lbld != cbld)  )
					{
						apth = lcfg.apath;
						fpth = main::Detokenize(apth);
						fpth = path::RelPathToAbs(gRuntime.wrkpath, fpth);

						if( path::IsApp(fpth) )
						{
//							installer = type == 0;
//							packaged  = fpth.size() > jpthlen &&
//									   _tcsnicmp(fpth.substr(0, jpthlen).c_str(), jpthsz, jpthlen) == 0;

//							AddLauncher(hDlg, fpth.c_str(), installer, packaged, false, lpth);
							SetLauncherCfg(hDlg, gRuntime.launchs[l], lcfg, lpth);
						}
					}
				}

				main::SetStatusText(hDlg);
				main::SetCursor();

				GetPkgsSize(hDlg, false);
				SetCfgsList(hDlg);
				SetTitle   (hDlg, changed, changed);
			}
			else
			{
			}
		}
		break;

	case IDC_NEW:
	case IDC_VIEW:
		{
			RECT                                            br;
			SendMessage(hCtrl, TB_GETRECT, ctrlID, (LPARAM)&br);
			MapWindowPoints(hCtrl, NULL, (POINT*)&br, 2);

			bool  pfs        =  TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS;
			HMENU hMenu      =  LoadMenu(gRuntime.hModule, MAKEINTRESOURCE(IDR_POPUP));
			int   subMenu    = -1;
			int   subsubMenu = -1;

			switch( ctrlID )
			{
			case IDC_NEW:
				{
					subMenu    = pfs ? POPUPPFSNEW  : POPUPREGNEW;
				}
				break;

			case IDC_VIEW:
				{
					subMenu    = pfs ? POPUPPFSROOT : POPUPREGROOT;
					subsubMenu = 0;
				}
				break;
			}

			if( subMenu > -1 )
			{
				HMENU hPopup = GetSubMenu(hMenu, subMenu);

				if( subsubMenu > -1 )
					hPopup     =  GetSubMenu(hPopup, subsubMenu);

				if( hPopup )
				{
					main::LoadText(hPopup);

					if( ctrlID == IDC_VIEW )
					{
						uint type = pfs ? gProps.pfsview : gProps.regview;

						CheckMenuItem(hPopup, ID_VIEW_LVDETAILS, MF_BYCOMMAND | (type == 0 ? MF_CHECKED : MF_UNCHECKED));
						CheckMenuItem(hPopup, ID_VIEW_LVDETREE,  MF_BYCOMMAND | (type == 1 ? MF_CHECKED : MF_UNCHECKED));
						CheckMenuItem(hPopup, ID_VIEW_LVLRGICO,  MF_BYCOMMAND | (type == 2 ? MF_CHECKED : MF_UNCHECKED));
						CheckMenuItem(hPopup, ID_VIEW_LVSMLICO,  MF_BYCOMMAND | (type == 3 ? MF_CHECKED : MF_UNCHECKED));
						CheckMenuItem(hPopup, ID_VIEW_LVLIST,    MF_BYCOMMAND | (type == 4 ? MF_CHECKED : MF_UNCHECKED));
					}

//					SetFocus(GetDlgItem(hDlg, pfs ? IDC_CONTENTS : IDC_REGISTRY));
					TrackPopupMenu(hPopup, 0, br.left, br.bottom, 0, hDlg, 0);
				}
			}

			DestroyMenu(hMenu);
		}
		break;

	case ID_VIEW_LVDETAILS:
	case ID_VIEW_LVDETREE:
	case ID_VIEW_LVLRGICO:
	case ID_VIEW_LVSMLICO:
	case ID_VIEW_LVLIST:
		{
			HWND hTabs = GetDlgItem(hDlg, IDC_TABS);
			bool ispfs = TabCtrl_GetCurSel(hTabs) == TABCONTENTS;
			bool isreg = TabCtrl_GetCurSel(hTabs) == TABREGISTRY;

			if( ispfs || isreg )
			{
				if( ispfs )
					SetFocus(GetDlgItem(hDlg, IDC_CONTENTS));
				if( isreg )
					SetFocus(GetDlgItem(hDlg, IDC_REGISTRY));

				SetCfgsView(hDlg, false, ispfs, ctrlID);
				SetCfgsList(hDlg);
			}
		}
		break;

	case IDC_ADD_FONT:
		{
			tstrings           paths;
			if( GetFonts(hDlg, paths) )
				AddFonts(hDlg, paths);
		}
		break;

	case IDC_IMPORT_DATA:
		{
			tstrings          paths;
			if( GetDocs(hDlg, paths) )
				AddDocs(hDlg, paths);
		}
		break;

	case IDC_IMPORT_DATADIR:
		{
			tstrings             paths;
			if( GetDocDirs(hDlg, paths) )
				AddDocDirs(hDlg, paths);
		}
		break;

	case IDC_LAUNCHPKG:
		{
			HWND hCtrl =  GetDlgItem(hDlg, IDC_CONTENTS);
			int  item  =  ListView_GetNextItem(hCtrl, (WPARAM)-1, LVNI_SELECTED);
			if(  item != -1 )
			{
				tchar                                text[1024] = _T("");
				ListView_GetItemText(hCtrl, item, 0, text, SIZEOF(text));

				tstring path = ContentsDirGet() + PATHSEP + text;

				if( path::IsApp(path) )
				{
					tstring                                         lpath;
					if( AddLauncher(hDlg, path, false, true, false, lpath) )
						SelApp(hDlg, lpath);
				}
			}
		}
		break;

	case IDC_CONTLIST:
		{
			if( cmdID == CBN_SELENDOK )
			{
				HWND      hTree = GetDlgItem (hDlg,  IDC_CONTTREE);
				int       item  = SendMessage(hCtrl, CB_GETCURSEL, 0, 0);
				if(      !hTree )          break;
				if(       item == CB_ERR ) break;
				tstring   cpath = main::GetWndText(hCtrl);
				tstring   rfld  = main::LoadText(_T("<Root Folder>"));
				tstring   rkey  = main::LoadText(_T("<Root Key>"));
				HTREEITEM hItem = NULL;

				if( cpath == rfld || cpath == rkey )
				{
					hItem =  TreeView_GetRoot(hTree);
				}
				else
				{
					int       data  = SendMessage(hCtrl, CB_GETITEMDATA, item, 0);
					bool      pfs   = TabCtrl_GetCurSel(GetDlgItem(hDlg, IDC_TABS)) == TABCONTENTS;
					bool      sfuse = data  != -1 &&  pfs;
					bool      rkuse = data  != -1 && !pfs;
					bool      dtuse = sfuse ||  rkuse;
					tstring   sfll  = sfuse ?   shell::GetSpecialFolder(data, false) : _T("");
					tstring   rkll  = rkuse ?   main ::GetJPERegKeyName((HKEY)data)  : _T("");
					size_t    sflen = sfuse ?   min(sfll.size()+1, cpath.size())     :  0;
					size_t    rklen = rkuse ?   min(rkll.size()+1, cpath.size())     :  0;
					cpath           = sfuse ?   cpath.substr(sflen)                  :  cpath;
					cpath           = rkuse ?   cpath.substr(rklen)                  :  cpath;
					HTREEITEM hRoot = dtuse ?   treeView::FindItem(hTree, data)      :  TreeView_GetRoot(hTree);

					if( dtuse && hRoot && cpath.empty() )
					{
						hItem =  hRoot;
						hRoot =  NULL;
					}

					if( hRoot )
						hItem =  treeView::FindItem(hTree, cpath, hRoot);

				}

				if( hItem )
				{
					bool   cnttree = gProps.cnttree;
					gProps.cnttree = true;
					TreeView_SelectItem(hTree, hItem);
					gProps.cnttree = cnttree;
				}
			}
		}
		break;

	default:
		{
			if( ctrlID >= IDC_PACKAGE_1 )
			{
				if( ctrlID - IDC_PACKAGE_1 < gProps.recents.size() )
					PostMessage(hDlg, WM_APP_COMMAND, IDC_FILE_OPEN, ctrlID);
			}
		}
		break;
	}

	return ret;
}

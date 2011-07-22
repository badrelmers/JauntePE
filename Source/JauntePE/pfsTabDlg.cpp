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
#include "shell.h"
#include "string.h"
#include "pkgEdit.h"
#include "registry.h"
#include "resource.h"
#include "treeView.h"
#include "commctrlx.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL MainNotifyContents(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	BOOL    ret  = FALSE;
	tstring curr = ContentsDirGet();
	bool    root = curr == (gRuntime.wrkpath + _T("\\JPE"));

	switch( cmdID )
	{
	case LVN_ITEMACTIVATE:
		{
			KillTimer(hDlg, 0);

			LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

			int item  =  ListView_GetNextItem(hCtrl, (WPARAM)-1, LVNI_SELECTED);
			if( item == -1 ) break;

			tchar  text[1024] =  _T("");
			LVITEM lvi        = { LVIF_TEXT | LVIF_PARAM, item, 0, 0, 0, text, SIZEOF(text), 0, -1, 0, 0, 0, 0 };

			if( !ListView_GetItem(hCtrl, &lvi) ) break;
			if( !text[0] )                       break;

			tstring name    =  text;

			if( lvi.lParam != -1 )
			{
				name        =  main::GetJPESpecialFolder(lvi.lParam);
//				size_t pos  =  name.find(_T("\\"));
				size_t pos  =  name.rfind(_T("\\"));

				if( pos    !=  tstring::npos )
					name    =  name.substr(pos+1);
			}

			tstring path    =  curr + _T("\\") + name;

			if( name == GOBACKLABEL )
			{
				HWND      hTree = GetDlgItem(hDlg, IDC_CONTTREE);
				HTREEITEM hItem = TreeView_GetSelection(hTree);
				HTREEITEM hIPar = TreeView_GetParent(hTree, hItem);

				if( hTree && hItem && hIPar )
				{
					bool   cnttree = gProps.cnttree;
					gProps.cnttree = true;
					TreeView_SelectItem(hTree, hIPar);
					gProps.cnttree = cnttree;
				}
				else
				{
					path =   curr + _T("\\..");

					tchar                             curr[1024];
					GetCurrentDirectory(SIZEOF(curr), curr);
					SetCurrentDirectory(path.c_str());
					GetCurrentDirectory(SIZEOF(text), text);
					SetCurrentDirectory(curr);

					SetWFSCurr (text);
					SetCfgsList(hDlg, TABCONTENTS);
				}

				break;
			}

//			if( !path::Exists(path) )
//			{
//				SetCfgsList(hDlg, TABCONTENTS);
//				break;
//			}

//			if( path::IsDir(path) )
			if( path::IsDir(path) || lvi.lParam != -1 )
			{
				HWND      hTree = GetDlgItem(hDlg, IDC_CONTTREE);
				HTREEITEM hItem = TreeView_GetSelection(hTree);
				HTREEITEM hISub = treeView::FindItem(hTree, text, hItem);

				if( hTree && hItem && hISub )
				{
					bool   cnttree = gProps.cnttree;
					gProps.cnttree = true;
					TreeView_SelectItem(hTree, hISub);
					gProps.cnttree = cnttree;
				}
				else
				{
					HWND hPick  = GetDlgItem (hDlg,  IDC_CONTLIST);
					int  item   = SendMessage(hPick, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)text);

					if( item   != CB_ERR )
					{
						SendMessage(hPick, CB_SETCURSEL, item, 0);
						SendMessage(hDlg,  WM_COMMAND,   MAKEWPARAM(IDC_CONTLIST, CBN_SELENDOK), (LPARAM)hPick);
					}
					else
					{
						SetWFSCurr (path);
						SetCfgsList(hDlg, TABCONTENTS);
					}
				}

				break;
			}

			if( path::IsApp(path) )
			{
				tstring    file = string::split(path, false, false, true, true);
				tstringi   lpth = gRuntime.wrkpath + _T("\\") + file;
				tstringiIt it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);

				if( it  == gRuntime.launchs.end() )
				{
					lpth = gRuntime.pkgpath + _T("\\") + file;
					it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);
				}

				if( it  != gRuntime.launchs.end() )
				{
					int item  =  SelApp(hDlg, *it);
					if( item != -1 )
						RunApp(hDlg, hDlg, item, _T(""));
				}
				else
				{
					tstring msg = _T("There is no launcher for this app.\n\nRight click to add one.\n\nWould you like one added now.");

					if( ErrorMsg(hDlg, msg, _T(""), MB_YESNO | MB_ICONQUESTION) == IDYES )
						PostMessage(hDlg, WM_COMMAND, IDC_LAUNCHPKG, 0);
				}

				break;
			}

			if( !path::Exists(path) )
			{
				SetCfgsList(hDlg, TABCONTENTS);
				break;
			}

			// find the associated portable app path for the non-executable file, if any

			LONG    valsiz;
			tstring docext, hkey;
			bool    gotapp, gotext, gotval, okayo, okayq;

			tchar   val[1024] = _T("");
			tstring jpereg    =  gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");
			docext            =  string::split(text, false, false, false, true);

			if( !IsRuntimeOkay(hDlg) ) break;

			jpeRegKey reg;

			if( !PkgRegInit() )
			{
				ErrorMsg(hDlg, _T("Unable to initialize the portable registry."), _T(""));
				break;
			}

			while( true )
			{
				gotapp = false;
				gotext = false;
				gotval = false;
				hkey   = docext + _T("\\shell\\open\\command");
				valsiz = SIZEOF(val);
				okayo  = reg.Open(HKEY_CLASSES_ROOT, hkey.c_str())   == ERROR_SUCCESS;
				okayq  = okayo && reg.QueryValue(NULL, val, &valsiz) == ERROR_SUCCESS;
				okayo  = okayo && reg.Close()                        == ERROR_SUCCESS;

				if( okayo && okayq )
				{
					gotapp = true;
					gotval = true;
				}
				else
				{
					hkey   = docext;
					valsiz = SIZEOF(val);
					okayo  = reg.Open(HKEY_CLASSES_ROOT, hkey.c_str())   == ERROR_SUCCESS;
					okayq  = okayo && reg.QueryValue(NULL, val, &valsiz) == ERROR_SUCCESS;
					okayo  = okayo && reg.Close()                        == ERROR_SUCCESS;

					if( okayo && okayq )
					{
						gotext = true;
						gotval = true;
					}
				}

				if( gotval )
				{
					if( valsiz && *val )
						docext =   val;
					else
						gotapp =   gotext = gotval = false;
				}

				if( gotapp )
				{
					tstring app = docext;
					size_t  beg = app.find(_T("%JPE"));
					size_t  end = app.find(_T("L%"));

					if( beg != tstring::npos && end != tstring::npos && end == beg+6 )
					{
						int spn = _ttoi(app.c_str()+beg+4);
						app     = gRuntime.wrkpath + _T("\\JPE\\") + main::GetJPESpecialFolder(spn) + app.substr(end+2);
					}

					beg = app.find(_T("%1"));

					if( beg != tstring::npos )
					{
						app.replace(beg, 3, _T(""));
					}

					while( (beg = app.find(_T("\""))) != tstring::npos )
						app.replace(beg, 1, _T(""));

					tstring    file = string::split(app, false, false, true, true);
					file            = string::strip(file);
					tstringi   lpth = gRuntime.wrkpath + _T("\\") + file;
					tstringiIt it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);

					if( it  == gRuntime.launchs.end() )
					{
						lpth = gRuntime.pkgpath + _T("\\") + file;
						it   = std::find(gRuntime.launchs.begin(), gRuntime.launchs.end(), lpth);
					}

					if( it  != gRuntime.launchs.end() )
					{
						path = _T("\"") + main::GetJPESpecialFolderSystSubf(path) + _T("\"");

						int item  =  SelApp(hDlg, *it);
						if( item != -1 )
							RunApp(hDlg, hDlg, item, path);
					}

					break;
				}
				else
				if( gotext )
				{
					// continue looping, looking for the entry with the shell open command
				}
				else
					break;
			}

			PkgRegDeInit();

			if( !gotapp )
			{
				tstring  msg = _T("There is no in-package app associated with this doc type.\n\nRight click to select one.\n\nWould you like to select one now?");

				if( ErrorMsg(hDlg, msg, _T(""), MB_YESNO | MB_ICONQUESTION) == IDYES )
					PostMessage(hDlg, WM_COMMAND, ID_EDIT_SET_DEF, 0);
			}
		}
		break;

	case LVN_BEGINLABELEDIT:
		{
			tchar         text[1024] = _T("");
			NMLVDISPINFO* pDI        = (NMLVDISPINFO*)pNMH;

			ListView_GetItemText(hCtrl, pDI->item.iItem, 0, text, SIZEOF(text));

			if( *text )
			{
				tstring name  = text;
				HWND    hEdit = ListView_GetEditControl(hCtrl);
				if(     hEdit )
						SendMessage(hEdit, EM_SETLIMITTEXT, 50, 0);
			}
		}
		break;

	case LVN_ENDLABELEDIT:
		{
			tchar         oldName[1024];
			NMLVDISPINFO* pDI =  (NMLVDISPINFO*)pNMH;
			LVITEM        lvi = { LVIF_TEXT, pDI->item.iItem, 0, 0, 0, oldName, SIZEOF(oldName), 0, 0, 0, 0, 0, 0 };

			if( !pDI->item.pszText )             break;
			if( !pDI->item.pszText[0] )          break;
			if( !ListView_GetItem(hCtrl, &lvi) ) break;

			tstring wfsCurr = ContentsDirGet();
			tstring newName = string::strip(pDI->item.pszText);
			tstring oldPath = wfsCurr + _T("\\") + oldName;
			tstring newPath = wfsCurr + _T("\\") + newName;

			if( path::Exists(newPath) && _tcsicmp(newPath.c_str(), oldPath.c_str()) != 0 ) break;

			MoveFile(oldPath.c_str(), newPath.c_str());

//			if( path::IsDir(newPath) )
				SetCfgsList(hDlg);
//			else
//				SetCfgsList(hDlg, -1, false, false, false);

			SetTitle(hDlg, true);
			SelPFS(hDlg, lvi.iItem);

			ret = TRUE;
		}
		break;

	case LVN_KEYDOWN:
//	case NM_CHAR:
		{
			NMLVKEYDOWN* pKD = (NMLVKEYDOWN*)pNMH;
//			NMCHAR* pNMC = (NMCHAR*)pNMH;

			switch( pKD->wVKey )
//			switch( pNMC->ch )
			{
			case VK_APPS:
				{
					int         item =   ListView_GetNextItem(hCtrl, (WPARAM)-1, LVNI_SELECTED);
					NMLISTVIEW  lv   = { hCtrl, ctrlID, NM_RCLICK, item, 0, 0, 0, 0, 0, 0, 0 };

					SendMessage(hDlg, WM_NOTIFY, lv.hdr.idFrom, (LPARAM)&lv);
				}
				break;

/*			case VK_RETURN:
				{
					int item  =  ListView_GetNextItem(hCtrl, (WPARAM)-1, LVNI_SELECTED);
					if( item == -1 ) break;

					NMITEMACTIVATE ia = { hCtrl, ctrlID, LVN_ITEMACTIVATE, item, 0, 0, 0, 0, 0, 0, 0, 0 };

					SendMessage(hDlg, WM_NOTIFY, ia.hdr.idFrom, (LPARAM)&ia);
				}
				break;*/
			}
		}
		break;

	case NM_RCLICK:
		{
			NMLISTVIEW* pLV     = (NMLISTVIEW*)pNMH;
			int         submenu = -1;
			bool        redird  =  true;
			bool        merged  =  true;

			if( pLV->iItem == -1 )
			{
				submenu = POPUPPFSROOT;
			}
			else
			{
//				tchar                                      text[1024] = _T("");
//				ListView_GetItemText(hCtrl, pLV->iItem, 0, text, SIZEOF(text));

				tchar  text[1024] =  _T("");
				LVITEM lvi        = { LVIF_TEXT | LVIF_PARAM, pLV->iItem, 0, 0, 0, text, SIZEOF(text), 0, -1, 0, 0, 0, 0 };

				if( !ListView_GetItem(hCtrl, &lvi) ) break;
				if( !text[0] )                       break;

//				tstring path = ContentsDirGet() + _T("\\") + text;
//				tstring sfp  = main::GetJPESpecialFolderSystSubf(path);

				tstring name    =  text;

				if( lvi.lParam != -1 )
				{
					name        =  main::GetJPESpecialFolder(lvi.lParam);
//					size_t pos  =  name.find(_T("\\"));
					size_t pos  =  name.rfind(_T("\\"));

					if( pos    !=  tstring::npos )
						name    =  name.substr(pos+1);
				}

				tstring path    =  curr + _T("\\") + name;
				tstring sfp     =  main::GetJPESpecialFolderSystSubf(path);

				redird = pkgEdit::IsPathIncluded(sfp);
				merged = pkgEdit::IsPathMerged(sfp);

				if( path::IsApp(path) )
				{
					submenu = POPUPPFSAPP;
				}
				else
				if( path::IsDir(path) )
				{
//					submenu = tstring(text) != GOBACKLABEL ? POPUPPFSDIR : submenu;
					submenu = tstring(name) != GOBACKLABEL ? POPUPPFSDIR : submenu;
				}
				else
				{
					submenu = POPUPPFSDOC;
				}
			}

			if( submenu >= 0 )
			{
				HMENU hMenu  = LoadMenu(gRuntime.hModule, MAKEINTRESOURCE(IDR_POPUP));
				HMENU hPopup = GetSubMenu(hMenu, submenu);

				if( hPopup )
				{
					CheckMenuItem  (hPopup, ID_EDIT_REDIRECT,  MF_BYCOMMAND | (redird ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_EDIT_MERGE,     MF_BYCOMMAND | (merged ? MF_CHECKED : MF_UNCHECKED));

					CheckMenuItem  (hPopup, ID_VIEW_LVDETAILS, MF_BYCOMMAND | (gProps.pfstype == 0 ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_VIEW_LVDETREE,  MF_BYCOMMAND | (gProps.pfstype == 1 ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_VIEW_LVLRGICO,  MF_BYCOMMAND | (gProps.pfstype == 2 ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_VIEW_LVSMLICO,  MF_BYCOMMAND | (gProps.pfstype == 3 ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_VIEW_LVLIST,    MF_BYCOMMAND | (gProps.pfstype == 4 ? MF_CHECKED : MF_UNCHECKED));

//					EnableMenuItem (hPopup, ID_EDIT_REDIRECT,  MF_BYCOMMAND |  MF_GRAYED);
//					EnableMenuItem (hPopup, ID_EDIT_MERGE,     MF_BYCOMMAND |  MF_GRAYED);

					MapWindowPoints(hCtrl,  NULL, (POINT*)&pLV->ptAction, 2);

					main::LoadText (hPopup);
					TrackPopupMenu (hPopup, 0, pLV->ptAction.x, pLV->ptAction.y, 0, hDlg, 0);
				}

				DestroyMenu(hMenu);
			}
		}
		break;

	case NM_RETURN:
		{
			int item  =  ListView_GetNextItem(hCtrl, (WPARAM)-1, LVNI_SELECTED);
			if( item == -1 ) break;

			NMITEMACTIVATE ia = { hCtrl, ctrlID, LVN_ITEMACTIVATE, item, 0, 0, 0, 0, 0, 0, 0, 0 };
			SendMessage(hDlg, WM_NOTIFY, ia.hdr.idFrom, (LPARAM)&ia);
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int CALLBACK SortCfgsList(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

// ----------------------------------------------------------------------------
void SetCfgsListContents(HWND hDlg, HWND hData, bool updpaths)
{
	SHFILEINFO sfi;
	tstring    lvtext;
	int        idx,   ovi;
	bool       dir,   merged, included;
	tstrings   sdirs, files,  paths, names;
	tstring    path,  sfp,    size,  date, attr;

#ifdef SHGFI_ADDOVERLAYS
    uint       gfif    =   SHGFI_ICON | SHGFI_LARGEICON | SHGFI_ADDOVERLAYS;
#else
    uint       gfif    =   SHGFI_ICON | SHGFI_LARGEICON;
#endif
	uint       mask    =   LVIF_TEXT  | LVIF_IMAGE | LVIF_PARAM | LVIF_STATE;
	LVITEM     lvi     = { mask, -1,  0, 0, 0, 0,  0, NUMOVLAYS-1, 0, 0, 0, 0, 0 };
	HIMAGELIST hILDatL =   ListView_GetImageList(hData, LVSIL_NORMAL);
	HIMAGELIST hILDatS =   ListView_GetImageList(hData, LVSIL_SMALL);
	tstring    jpedir  =   gRuntime.wrkpath + _T("\\JPE");
	tstring    curr    =   ContentsDirGet();
	int        sfn     =   main::GetJPESpecialFolder(curr, true);
	bool       root    =   curr ==  jpedir;

	if( !root )
		sdirs.push_back(GOBACKLABEL);

	if( updpaths )
		SetContentPaths(hDlg, GetDlgItem(hDlg, IDC_CONTTREE), GetDlgItem(hDlg, IDC_CONTLIST), true);

	main::FindFiles(curr.c_str(), _T("*.*"), sdirs, true,  false, true);
	main::FindFiles(curr.c_str(), _T("*.*"), files, false, true,  true);

	if( gProps.cntvirt && (root || (!root && sfn != -1)) )
	{
		array<int> subsfns;
		tstrings   subnams,  subdirs = main::GetJPESpecialFolderSubs(sfn, true, subsfns, &subnams, false);

		for( size_t sd = 0; sd < subdirs.size(); sd++ )
		{
			if( std::find(sdirs.begin(), sdirs.end(), subdirs[sd]) == sdirs.end() )
			{
				for( size_t s = 0; s < gRuntime.wfspclk.size(); s++ )
				{
					if( _ttoi(gRuntime.wfspclk[s].c_str()) == subsfns[sd] )
					{
						path = path::RelPathToAbs(gRuntime.wrkpath + _T("\\JPE"), gRuntime.wfspclv[s]);

						if(!path::IsDir(path) )
						{
							path = path::RelPathToAbs(gRuntime.pkgpath + _T("\\JPE"), gRuntime.wfspclv[s]);

							if(!path::IsDir(path) )
								path = subdirs[sd];
						}

						subdirs[sd] = path;
						break;
					}
				}

				sdirs.push_back(subdirs[sd]);
			}
		}
	}

	paths.reserve(sdirs.size()+files.size());
	names.reserve(sdirs.size()+files.size());

	for( tstringIt dIt = sdirs.begin(); dIt != sdirs.end(); ++dIt )
		paths.push_back(*dIt);

	for( tstringIt fIt = files.begin(); fIt != files.end(); ++fIt )
		paths.push_back(*fIt);

	int minIco = NUMOVLAYS + max(paths.size(), 1);
	ImageList_SetImageCount(hILDatL, minIco);
	ImageList_SetImageCount(hILDatS, minIco);

	size_t nn = 0, p  = 0;

	for( tstringIt it = paths.begin(); it != paths.end(); ++it, p++ )
	{
		path      = *it;
		sfi.hIcon =  0;
		sfn       = -1;

		if( path == GOBACKLABEL )
		{
			SHGetFileInfo(gRuntime.wrkpath.c_str(), 0, &sfi, sizeof(sfi), gfif);
			lvi.state = INDEXTOOVERLAYMASK(OVLGOBACK);
			dir       = true;
		}
		else
		{
//			dir = path::IsDir(path);
			dir = p  <   sdirs.size();
			if( root && !dir ) continue;

			if( string::split(path, false, false, false, true) == _T(".lnk") )
			{
				tstring exep, wdir, icop, jpep;
				tchar   exef[1024] = _T("");
				int     icon       = -1;

				shell::GetLinkInfo(path, &exep, &wdir, NULL, NULL, &icop, &icon);

				if( !icop.size() && exep.size() && wdir.size() )
				{
					int sfne  =  shell::GetSpecialFolder(exep, exep);
					if( sfne != -1 )
					{
						jpep  =  main::GetJPESpecialFolder(sfne);
						exep  =  jpedir + _T("\\") + jpep + exep;
					}

					int sfnd  =  shell::GetSpecialFolder(wdir, wdir);
					if( sfnd != -1 )
					{
						jpep  =  main::GetJPESpecialFolder(sfnd);
						wdir  =  jpedir + _T("\\") + jpep + wdir;
					}

					if( path::IsApp(exep) && path::IsDir(wdir) )
					{
						FindExecutable(exep.c_str(), wdir.c_str(), exef);
						icop  =  exef;
						icon  =  0;
					}
				}

				if( icop.size() && icon != -1 )
				{
					icop = main::GetJPESpecialFolderSystSubf(icop);

					if( path::Exists(icop) )
					{
						sfi.hIcon = ExtractIcon(gRuntime.hModule, icop.c_str(), icon);
					}
					else
					{
						SHGetFileInfo(path.c_str(), 0, &sfi, sizeof(sfi), gfif);
					}
				}
				else
				{
					SHGetFileInfo(path.c_str(), 0, &sfi, sizeof(sfi), gfif);
				}
			}
			else
			{
				if( !SHGetFileInfo(path.c_str(), 0, &sfi,  sizeof(sfi), gfif) )
				{
					SHGetFileInfo(_T("dir"), FILE_ATTRIBUTE_DIRECTORY, &sfi, sizeof(sfi), gfif | SHGFI_USEFILEATTRIBUTES);
					ImageList_ReplaceIcon(hILDatL, lvi.iImage+1, sfi.hIcon);
					DestroyIcon(sfi.hIcon);

					sfi.hIcon = ImageList_GetIcon(hILDatL, lvi.iImage+1, ILD_BLEND50 | ILD_TRANSPARENT);
				}
			}

			sfp       =  main::GetJPESpecialFolderSystSubf(path);
			merged    =  pkgEdit::IsPathMerged(sfp);
			included  =  pkgEdit::IsPathIncluded(sfp);
			ovi       =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);
			lvi.state =  INDEXTOOVERLAYMASK(ovi);

			if( dir  && (sfn = main::GetJPESpecialFolder(path, true)) != -1 )
			{
				path  =  shell::GetSpecialFolder(sfn, false);
				path  =  path.size() ? main::LoadText(path) : *it;
			}
		}

		ImageList_ReplaceIcon(hILDatL, lvi.iImage+1, sfi.hIcon);
		ImageList_ReplaceIcon(hILDatS, lvi.iImage+1, sfi.hIcon);

		lvi.iItem++;
		lvi.iImage++;
		lvi.stateMask =  LVIS_OVERLAYMASK;
		lvtext        =  string::split(path, false, false, true, true);
		lvi.pszText   = (LPTSTR)lvtext.c_str();
//		lvi.lParam    =  sfn;
		lvi.lParam    = ((LPARAM)sfn & 0xFF) | (dir ? (LPARAM)1 << 8 : (LPARAM)0) | ((LPARAM)nn++ << 16);

		idx           =  ListView_InsertItem(hData, &lvi);

		names.push_back(lvtext);

		if( !SHGetFileInfo(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_TYPENAME) && dir )
		{
			if( path != GOBACKLABEL )
				_tcscpy(sfi.szTypeName, _T("Virtual Folder"));
		}

		ListView_SetItemText(hData, idx, 1,  sfi.szTypeName);

		if( !dir )
		{
			size = string::tosize(path::Size(path));
			date = string::todate(path::Date(path));
			attr = string::toattr(path::Attr(path));

			ListView_SetItemText(hData, idx, 2, (LPTSTR)size.c_str());
			ListView_SetItemText(hData, idx, 3, (LPTSTR)date.c_str());
			ListView_SetItemText(hData, idx, 4, (LPTSTR)attr.c_str());
		}

		if( sfi.hIcon )
			DestroyIcon(sfi.hIcon);
	}

	{
		ListView_SortItems(hData, SortCfgsList, (LPARAM)&names);

		LVITEM lvi = { LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
		int    ni  =   ListView_GetItemCount(hData);

		for( lvi.iItem = 0; lvi.iItem < ni; lvi.iItem++ )
		{
			ListView_GetItem(hData, &lvi);
			lvi.lParam = (LPARAM)(lvi.lParam & 0xFF);
			lvi.lParam =  lvi.lParam == 255 ? -1 : lvi.lParam;
			ListView_SetItem(hData, &lvi);
		}
	}

	if( gProps.cnttree && lvi.iImage == NUMOVLAYS-1 )
	{
		SHGetFileInfo(_T("dir"), FILE_ATTRIBUTE_DIRECTORY, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON | SHGFI_USEFILEATTRIBUTES);
		ImageList_ReplaceIcon(hILDatL, lvi.iImage+1, sfi.hIcon);
		ImageList_ReplaceIcon(hILDatS, lvi.iImage+1, sfi.hIcon);
		DestroyIcon(sfi.hIcon);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int CALLBACK SortCfgsList(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	tstrings* pNames =  (tstrings*)lParamSort;
	bool      dir1   = ((lParam1 >>  8) & 0xFF) == 1;
	bool      dir2   = ((lParam2 >>  8) & 0xFF) == 1;
	int       p1     =   lParam1 >> 16;
	int       p2     =   lParam2 >> 16;

	if(  pNames->at(p1) == GOBACKLABEL ) return -1;
	if(  pNames->at(p2) == GOBACKLABEL ) return  1;
	if(  dir1 && !dir2 )                 return -1;
	if( !dir1 &&  dir2 )                 return  1;

	return _tcsicmp(pNames->at(p1).c_str(), pNames->at(p2).c_str());
}

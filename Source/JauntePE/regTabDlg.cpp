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
#include "string.h"
#include "regEdit.h"
#include "resource.h"
#include "treeView.h"
#include <commctrl.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL MainNotifyRegistry(HWND hDlg, UINT cmdID, UINT ctrlID, HWND hCtrl, LPNMHDR pNMH)
{
	tstring hcursz;
	HKEY    hcur = 0;
	BOOL    ret  = FALSE;
	tstring curr = ContentsRegGet(hcur, hcursz);
	bool    root = hcur == 0 && curr == _T("");

	switch( cmdID )
	{
	case LVN_ITEMACTIVATE:
		{
			KillTimer(hDlg, 0);

			LPNMITEMACTIVATE pNMIA = (LPNMITEMACTIVATE)pNMH;

			int item  =  ListView_GetNextItem(hCtrl, -1, LVNI_SELECTED);
			if( item == -1 ) break;

			tchar  text[1024] =  _T("");
			LVITEM lvi        = { LVIF_TEXT | LVIF_PARAM, item, 0, 0, 0, text, SIZEOF(text), 0, -1 };

			if( !ListView_GetItem(hCtrl, &lvi) ) break;
			if( !text[0] )                       break;

			tstring name = text;

			if( root )
			{
				HWND      hTree = GetDlgItem(hDlg, IDC_CONTTREE);
				HTREEITEM hItem = TreeView_GetRoot(hTree);
				HTREEITEM hISub = treeView::FindItem(hTree, name, hItem);

				if( hTree && hItem && hISub )
				{
					bool   cnttree = gProps.cnttree;
					gProps.cnttree = true;
					TreeView_SelectItem(hTree, hISub);
					gProps.cnttree = cnttree;
				}
				else
				{
					switch( item )
					{
					case 0: hcur = HKEY_CLASSES_ROOT;   break;
					case 1: hcur = HKEY_CURRENT_CONFIG; break;
					case 2: hcur = HKEY_CURRENT_USER;   break;
					case 3: hcur = HKEY_LOCAL_MACHINE;  break;
					case 4: hcur = HKEY_USERS;          break;
					}

					SetRegCurr (hcur, curr);
					SetCfgsList(hDlg, TABREGISTRY);
				}
				break;
			}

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
					if( curr.size() )
					{
						size_t pos =  curr.find_last_of(_T("\\"));
						curr = pos == tstring::npos ? _T("") : curr.substr(0, pos);
					}
					else
						hcur = 0;

					SetRegCurr (hcur, curr);
					SetCfgsList(hDlg, TABREGISTRY);
				}
				break;
			}

			if( !lvi.lParam ) // key selection
			{
				if( curr.size() )
					curr += _T("\\");
				curr += name;

				HWND      hTree = GetDlgItem(hDlg, IDC_CONTTREE);
				HTREEITEM hItem = TreeView_GetSelection(hTree);
				HTREEITEM hISub = treeView::FindItem(hTree, name, hItem);

				if( hTree && hItem && hISub )
				{
					bool   cnttree = gProps.cnttree;
					gProps.cnttree = true;
					TreeView_SelectItem(hTree, hISub);
					gProps.cnttree = cnttree;
				}
				else
				{
					SetRegCurr (hcur, curr);
					SetCfgsList(hDlg, TABREGISTRY);
				}
				break;
			}

			tstring label  =  name;
			bool    defval = (lvi.lParam & LVREG_DEFAULT) == LVREG_DEFAULT;

			if( defval )
			{
				lvi.lParam &= ~(LVREG_DEFAULT);
				name        = _T("");
			}

			jpeRegKey reg;
			tstring   jpereg = gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");
			bool      okay   = jpeRegKey::Init(jpereg.c_str());
			bool      update = false;

			if( okay )
			{
				ctstring title1 = main::LoadText(_T("Edit String Value"));
				ctstring title2 = main::LoadText(_T("Edit Expanded String Value"));

				regEdit::Init(gRuntime.hModule, hDlg, title1, title2, BasicDlgProc);

				okay = regEdit::Popup(reg, hcur, curr, name, label, lvi.lParam-1, update);
			}

			if( okay )
			{
				if( update )
				{
					gRuntime.norefresh = true; // ignore next contents refresh
					SetCfgsList(hDlg, -1, false, true);
					SetTitle(hDlg, true);
				}
			}
			else
			{
				ErrorMsg(hDlg, JPEAPPNM _T(" was unable to process your request.\n\nA portable registry related error occurred."), _T(""));
			}
		}
		break;

/*	case LVN_BEGINLABELEDIT:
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
		break;*/

	case LVN_ENDLABELEDIT:
		{
			tchar         oldName[1024];
			NMLVDISPINFO* pDI =  (NMLVDISPINFO*)pNMH;
			LVITEM        lvi = { LVIF_TEXT | LVIF_PARAM, pDI->item.iItem, 0, 0, 0, oldName, SIZEOF(oldName), 0, -1 };

			if( !pDI->item.pszText )             break;
			if( !pDI->item.pszText[0] )          break;
			if( !ListView_GetItem(hCtrl, &lvi) ) break;

			HKEY      hcur;
			jpeRegKey regPar, regOld, regNew, regSub;
			tstring   hcursz;
			bool      okay    = true;
			bool      iskey   = lvi.lParam == 0;
			tstring   regCurr = ContentsRegGet(hcur, hcursz);
			tstring   newName = string::strip(pDI->item.pszText);
			tstring   jpereg  = gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");

			if( !path::Exists(jpereg) )            break;
			if( !jpeRegKey::Init(jpereg.c_str()) ) break;

			if( iskey )
			{
				tstring preKey = regCurr.size() ? regCurr + _T("\\") : _T("");
				tstring oldKey = preKey + oldName;
				tstring newKey = preKey + newName;

				if( regNew.Open(hcur, newKey.c_str()) == ERROR_SUCCESS )
				{
					regNew.Close();
					ErrorMsg(hDlg, _T("The specified name already exists."), _T(""));
					break;
				}

				if( regOld.Open(hcur, oldKey.c_str()) != ERROR_SUCCESS )
					break;

				if( regPar.Open(hcur, NULL)           != ERROR_SUCCESS )
				{
					regOld.Close();
					break;
				}

				if( regNew.Create(hcur, newKey.c_str()) != ERROR_SUCCESS )
				{
					regPar.Close();
					regOld.Close();
					break;
				}

				okay = okay && regOld.CopyTo(regNew);

				regOld.Close();
				regNew.Close();

				if( okay )
					okay = regPar.DeleteSubKeyTree(oldKey.c_str());

				regPar.Close();
			}
			else
			{
				if( regPar.Open(hcur, regCurr.c_str()) != ERROR_SUCCESS ) break;

				DWORD szdt = 0, type;
				BYTE* data = NULL;

				if( okay = (regPar.QueryValueEx(newName.c_str(), NULL, &type, data, &type) == ERROR_SUCCESS) )
					okay =  false;
				else
				if( okay = (regPar.QueryValueEx(oldName, NULL, &type, data, &szdt) == ERROR_SUCCESS) )
				{
					data =  new BYTE[szdt+1];

					if( okay = (regPar.QueryValueEx(oldName, NULL, &type, data, &szdt) == ERROR_SUCCESS) )
					{
						if( okay = (regPar.SetValueEx (newName.c_str(), NULL, type, data, szdt) == ERROR_SUCCESS) )
							okay =  regPar.DeleteValue(oldName) == ERROR_SUCCESS;
					}

					delete [] data;
				}

				regPar.Close();
			}

			if( okay )
			{
				jpeRegKey::Dump();

				SetCfgsList(hDlg);
				SetTitle(hDlg, true);
				SelReg(hDlg, lvi.iItem);

				ret = TRUE;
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
				submenu = POPUPREGROOT;
			}
			else
			{
				tchar  text[1024] =  _T("");
				LVITEM lvi        = { LVIF_TEXT | LVIF_PARAM, pLV->iItem, 0, 0, 0, text, SIZEOF(text), 0, -1 };

				if( !ListView_GetItem(hCtrl, &lvi) ) break;

				tstring name = text;

				if( name.size() && name != GOBACKLABEL )
				{
					tstring path = hcursz + _T("\\") + curr + _T("\\") + name;
					redird       = IsKeyIncluded(path);
					merged       = IsKeyMerged(path);

					if( !lvi.lParam )
					{
						submenu = POPUPREGKEY;
					}
					else
					{
						submenu = POPUPREGVAL;
					}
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

					CheckMenuItem  (hPopup, ID_VIEW_LVDETAILS, MF_BYCOMMAND | (gProps.regtype == 0 ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_VIEW_LVDETREE,  MF_BYCOMMAND | (gProps.regtype == 1 ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_VIEW_LVLRGICO,  MF_BYCOMMAND | (gProps.regtype == 2 ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_VIEW_LVSMLICO,  MF_BYCOMMAND | (gProps.regtype == 3 ? MF_CHECKED : MF_UNCHECKED));
					CheckMenuItem  (hPopup, ID_VIEW_LVLIST,    MF_BYCOMMAND | (gProps.regtype == 4 ? MF_CHECKED : MF_UNCHECKED));

					EnableMenuItem (hPopup, ID_EDIT_REDIRECT,  MF_BYCOMMAND |  MF_GRAYED);
					EnableMenuItem (hPopup, ID_EDIT_MERGE,     MF_BYCOMMAND |  MF_GRAYED);

					MapWindowPoints(hCtrl,  NULL, (POINT*)&pLV->ptAction, 2);

					main::LoadText (hPopup);
					TrackPopupMenu (hPopup, 0, pLV->ptAction.x, pLV->ptAction.y, 0, hDlg, 0);
				}

				DestroyMenu(hMenu);
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetCfgsListRegistry(HWND hDlg, HWND hRegr, bool updpaths, bool updonly)
{
	tstring lvtext;
	LVITEM  lvi    = { LVIF_TEXT | LVIF_PARAM, -1, 0 };
	tstring jpereg =   gRuntime.wrkpath + _T("\\JPE\\jauntePE.reg");

	tchar curText[1024] = _T("");
	int   curItem       =  ListView_GetNextItem(hRegr, -1, LVNI_SELECTED);
	
	ListView_GetItemText(hRegr, curItem, 0, curText, SIZEOF(curText));

	if( !updonly && updpaths )
		SetContentPaths(hDlg, GetDlgItem(hDlg, IDC_CONTTREE), GetDlgItem(hDlg, IDC_CONTLIST), false);

	if( !path::Exists(jpereg) ) return;

	jpeRegKey reg;
	HKEY      hKey;
	int       idx,    ovi;
	tstring   hcursz, keyp;
	bool      merged, included;
	tstring   curr =  ContentsRegGet(hKey, hcursz);

	lvi.mask       =  LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM | LVIF_STATE;
	lvi.stateMask  =  LVIS_OVERLAYMASK;
	lvi.iItem      = -1;

	if( !jpeRegKey::Init(jpereg.c_str()) ) return;

	if( !hKey && !curr.size() )
	{
		static HKEY    hKeys[] = {     HKEY_CLASSES_ROOT,       HKEY_CURRENT_CONFIG,       HKEY_CURRENT_USER,       HKEY_LOCAL_MACHINE,       HKEY_USERS   };
//		static LPCTSTR keyps[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_CONFIG"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS") };
//		static LPCTSTR names[] = { _T("Classes Root"),      _T("Current Config"),      _T("Current User"),      _T("Local Machine"),      _T("Users")      };

		for( int k = 0; k < SIZEOF(hKeys); k++ )
		{
			keyp        =  main::GetJPERegKeyName(hKeys[k], false, false);
//			merged      =  IsKeyMerged  (keyps[k]);
//			included    =  IsKeyIncluded(keyps[k]);
			merged      =  IsKeyMerged  (keyp);
			included    =  IsKeyIncluded(keyp);
			ovi         =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);

			lvi.iItem++;
			lvi.iImage  =  NUMOVLAYS;
//			lvtext      =  main::LoadText(names[k]);
			lvtext      =  main::GetJPERegKeyName(hKeys[k]);
			lvi.pszText = (LPTSTR)lvtext.c_str();
			lvi.state   =  INDEXTOOVERLAYMASK(ovi);
			lvi.lParam  =  0; // mark as a key
			idx         =  ListView_InsertItem(hRegr, &lvi);

			ListView_SetItemText(hRegr, idx, 1, _T(""));
			ListView_SetItemText(hRegr, idx, 2, _T(""));

			reg.Close();
		}

		return;
	}

	if( reg.Open(hKey, curr.c_str()) != ERROR_SUCCESS ) return;

	if( !updonly )
	{
		lvi.iItem++;
		lvi.iImage  = NUMOVLAYS;
		lvi.pszText = GOBACKLABEL;
		lvi.state   = INDEXTOOVERLAYMASK(1);
		lvi.lParam  = 0; // mark as a key
		idx         = ListView_InsertItem(hRegr, &lvi);

		ListView_SetItemText(hRegr, idx, 1, _T(""));
		ListView_SetItemText(hRegr, idx, 2, _T(""));
	}

	bool      chop;
	BYTE*     data;
	tstringsi names;
	tchar     name[MAX_PATH];
	tstring   path,  tstr, dstr;
	tstring   badv = main::LoadText(_T("< value missing >"));
	tstringi  defv = tstringi(main::LoadText(_T("<Default>")));
	tstring   mpty = main::LoadText(_T("< value not set >"));
	DWORD     sznm = SIZEOF(name), szdt = 0, type;
	size_t    k    = 0, v = 0;

	if( !updonly )
	{
		while( reg.Enum(k++, name, sznm) == ERROR_SUCCESS )
		{
			if( name[0] && sznm )
				names.push_back(tstringi(name));
			name[0] = _T('\0');
		}

		std::sort(names.begin(), names.end());

		for( k = 0; k < names.size(); k++ )
		{
			path        =  hcursz + _T("\\") + curr + _T("\\") + names[k];
			merged      =  IsKeyMerged  (path);
			included    =  IsKeyIncluded(path);
			ovi         =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);

			lvi.iItem++;
			lvi.iImage  =  NUMOVLAYS;
			lvi.pszText = (LPTSTR)names[k].c_str();
			lvi.state   =  INDEXTOOVERLAYMASK(ovi);
			lvi.lParam  =  0; // mark as a key
			idx         =  ListView_InsertItem(hRegr, &lvi);

			ListView_SetItemText(hRegr, idx, 1, _T(""));
			ListView_SetItemText(hRegr, idx, 2, _T(""));
		}

		while( reg.EnumValue(v++, name, &sznm, NULL, NULL, NULL, NULL) == ERROR_SUCCESS )
		{
			names.push_back(tstringi(name));

			name[0] = _T('\0');
			sznm    =  SIZEOF(name);
		}

		std::sort(names.begin(), names.end());
	}
	else
	{
		if( curText    == defv )
			curText[0] = _T('\0');

		names.push_back(tstringi(curText));
	}

	tstring regsz       = main::LoadText(_T("String"));
	tstring regexpandsz = main::LoadText(_T("Expanded String"));
	tstring regbinary   = main::LoadText(_T("Binary"));
	tstring regdword    = main::LoadText(_T("DWORD (32 bit)"));
	tstring regmultisz  = main::LoadText(_T("Multi-Strings"));
	tstring regunknown  = main::LoadText(_T("Unknown"));

	for( v = 0; v < names.size(); v++ )
	{
		if( reg.QueryValueEx(names[v].c_str(), NULL, &type, NULL, &szdt) != ERROR_SUCCESS ) continue;

		path        =  hcursz + _T("\\") + curr + _T("\\") + names[v];
		merged      =  IsKeyMerged  (path);
		included    =  IsKeyIncluded(path);
		ovi         =  merged ? (included ? OVLMERGEDINC : OVLMERGEDEXC) : (included ? OVLINCLUDED : OVLEXCLUDED);

		lvi.iItem++;
		lvi.iImage  =  type + NUMOVLAYS + 1;
		lvi.pszText = (LPTSTR)names[v].c_str();
		lvi.state   =  INDEXTOOVERLAYMASK(ovi);
		lvi.lParam  =  type + 1; // mark as a value

		if( names[v].empty() )
		{
			lvi.pszText = (LPTSTR)defv.c_str();
			lvi.lParam |=  LVREG_DEFAULT;
		}

		if( updonly )
			idx = curItem;
		else
			idx = ListView_InsertItem(hRegr, &lvi);

		switch( type )
		{
		case REG_SZ:        tstr = regsz;       break;
		case REG_EXPAND_SZ: tstr = regexpandsz; break;
		case REG_BINARY:    tstr = regbinary;   break;
		case REG_DWORD:     tstr = regdword;    break;
		case REG_MULTI_SZ:  tstr = regmultisz;  break;
		default:            tstr = regunknown;  break;
		}

		if( szdt )
		{
			data = new BYTE[szdt+1];

			if( reg.QueryValueEx(names[v].c_str(), NULL, NULL, data, &szdt) == ERROR_SUCCESS )
			{
				chop = szdt > 50 && type == REG_BINARY;
				szdt = chop ? 50 :  szdt;

				switch( type )
				{
				case REG_SZ:        dstr = (LPCTSTR)data;                        break;
				case REG_EXPAND_SZ: dstr = (LPCTSTR)data;                        break;
				case REG_BINARY:    dstr =  string::tohext(data, szdt, _T(' ')); break;
				case REG_DWORD:     dstr =  string::totstr(*((ulong*)data));     break;
				case REG_MULTI_SZ:  dstr = _T("");                               break;
				default:            dstr = _T("");                               break;
				}

				if( chop )
					dstr += _T("...");
				else
				if( dstr.empty() && names[v].empty() )
					dstr = mpty;
			}
			else
			{
				dstr = badv;
			}

			delete [] data;
		}
		else
		if( names[v].empty() )
		{
			dstr = mpty;
		}

		ListView_SetItemText(hRegr, idx, 1, (LPTSTR)tstr.c_str());
		ListView_SetItemText(hRegr, idx, 2, (LPTSTR)dstr.c_str());

		tstr = _T("");
		dstr = _T("");
		szdt =  0;
	}

	reg.Close();
}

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
#pragma  comment(lib, "advapi32")

#include "discoverWiz.h"
#include "settings.h"
#include "resource.h"
#include "sstring.h"
#include "system.h"
#include "app.h"

#define MODFACT 65536

// ----------------------------------------------------------------------------
HINSTANCE discoverWiz::ghInstance;
tray*     discoverWiz::gpTray;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool discoverWiz::DoWizardBeg(HINSTANCE hInstance, HWND hWnd, tray* pTray)
{
	ghInstance = hInstance;
	gpTray     = pTray;

	bool ret   = DialogBox(ghInstance, MAKEINTRESOURCE(IDD_DISCVWIZ0), hWnd, Dialog0Proc) == IDOK;

	if( gpTray )
		gpTray->SetPopup(NULL);

	return ret;
}

// ----------------------------------------------------------------------------
bool discoverWiz::DoWizardEnd(HINSTANCE hInstance, HWND hWnd, tray* pTray)
{
	ghInstance = hInstance;
	gpTray     = pTray;

	bool ret   = DialogBox(ghInstance, MAKEINTRESOURCE(IDD_DISCVWIZ1), hWnd, Dialog1Proc) == IDOK;

	if( gpTray )
		gpTray->SetPopup(NULL);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK discoverWiz::Dialog0Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDOK:
			case IDCANCEL:
				{
					if( HIWORD(wParam) != BN_CLICKED ) break;

					if( gpTray )
						gpTray->SetPopup(NULL);

					EndDialog(hDlg, wParam);
				}
				break;
			}
		}
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK discoverWiz::Dialog1Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstrings  list;
	static tstrings  addl;
	static tstringIt liste;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( gpTray )
				gpTray->SetPopup(hDlg);

			tstring  path   = settings::IniDir() + _T("\\") + DLLNAME + _T("_discovery.ini");
			profile  ini(path, true);

			ctstring sdef   =   _T("");
			HWND     hLst   =    GetDlgItem(hDlg, IDC_LIST);
			LPCTSTR  sect[] = { _T("RegCreate"), _T("RegOpen"), _T("RegModify"), _T("RegDelete") };
			tstring  sel    =    ini.Get(_T("RegModules"), _T("*"), sdef);
			int      m      =    0;
			int      k      =    0;
			tstring  num, mod, key;

			list.clear();
			addl.clear();

			SendDlgItemMessage(hDlg, IDC_MODULE, CB_ADDSTRING, 0, (LPARAM)sdef.c_str());

			while( true )
			{
				num = sstring::Number(m);
				mod = ini.Get(_T("RegModules"), num, sdef);
				if( !mod.size() ) break;
				SendDlgItemMessage(hDlg, IDC_MODULE, CB_ADDSTRING, 0, (LPARAM)mod.c_str());
				m++;

				for( size_t s = 0; s < SIZEOF(sect); s++ )
				{
					tstring section = tstring(sect[s]) + _T("\\") + mod;
					tstring type    = _T("(") + sstring::Number(m) + _T(",") + sstring::Number(s+1) + _T(")");

					k = 0;
					while( true )
					{
						num = sstring::Number(k);
						key = ini.Get(section, num, sdef);
						if( !key.size() ) break;

						SetIniRegKey(key);
						list.push_back(type+key);
						k++;
					}
				}
			}

			liste = list.end();

			SendDlgItemMessage(hDlg, IDC_ALL, BM_SETCHECK, BST_CHECKED, 0);
			SendDlgItemMessage(hDlg, IDC_MODULE, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)sel.c_str());
			SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDC_ALL, BN_CLICKED), (LPARAM)GetDlgItem(hDlg, IDC_ALL));

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDC_FILTER:
				{
					if( HIWORD(wParam) == EN_UPDATE )
						Dlg1BuildList(hDlg, list, liste, addl);
				}
				break;

			case IDC_MODULE:
				{
					if( HIWORD(wParam) == CBN_SELENDOK )
						Dlg1BuildList(hDlg, list, liste, addl);
				}
				break;

			case IDC_CREATED:
			case IDC_OPENED:
			case IDC_CHANGED:
			case IDC_DELETED:
			case IDC_ALL:
				{
					if( HIWORD(wParam) == BN_CLICKED )
						Dlg1BuildList(hDlg, list, liste, addl);
				}
				break;

			case IDC_ADD:
				{
					if( HIWORD(wParam) != BN_CLICKED ) break;

					HWND    hLst = GetDlgItem (hDlg, IDC_LIST);
					int     max  = SendMessage(hLst, LB_GETCOUNT, 0, 0);
					int*    sel  = new int[max];
					int     num  = SendMessage(hLst, LB_GETSELITEMS, max, (LPARAM)sel);
					tstring key, type;
					int     k;

					if( num <= max )
					{
						for( k = 0; k < num; k++ )
						{
							key   = GetListItem(hLst, sel[k], &type);
							liste = std::remove(list.begin(), liste, type+key);
							tstringIt it = list.begin();
							addl.push_back(key);

							while( it != liste )
							{
								int off = it->find(_T(')')) + 1;
								if( it->find(key, off) != tstring::npos )
								{
									liste = std::remove(list.begin(), liste, *it);
									it = list.begin();
								}
								else
									++it;
							}
						}

						for( k = num-1; k >= 0; k-- )
							SendMessage(hLst, LB_DELETESTRING, sel[k], 0);

						for( tstringIt it = addl.begin(); it != addl.end(); ++it )
						{
							while( (k = SendMessage(hLst, LB_FINDSTRING, (WPARAM)-1, (LPARAM)(it->c_str()))) != LB_ERR )
							{
								SendMessage(hLst, LB_DELETESTRING, k, 0);
							}
						}
					}

					delete [] sel;
				}
				break;

			case IDC_REMOVE:
				{
					if( HIWORD(wParam) != BN_CLICKED ) break;

					HWND    hLst = GetDlgItem (hDlg, IDC_LIST);
					int     max  = SendMessage(hLst, LB_GETCOUNT, 0, 0);
					int*    sel  = new int[max];
					int     num  = SendMessage(hLst, LB_GETSELITEMS, max, (LPARAM)sel);
					tstring key, type;
					int     k;

					if( num <= max )
					{
						for( k = 0; k < num; k++ )
						{
							key   = GetListItem(hLst, sel[k], &type);
							liste = std::remove(list.begin(), liste, type+key);
						}

						for( k = num-1; k >= 0; k-- )
							SendMessage(hLst, LB_DELETESTRING, sel[k], 0);
					}

					delete [] sel;
				}
				break;

			case IDC_COPY:
				{
					if( HIWORD(wParam) != BN_CLICKED ) break;

					if( DialogBoxParam(ghInstance, MAKEINTRESOURCE(IDD_DISCVWIZ2),
									   hDlg, Dialog2Proc, (LPARAM)&addl) == IDOK )
					{
						LPCTSTR msg  =
							_T("The selected registry key data has been successfully ")
							_T("copied to the ") DLLNAME _T("_registry.reg file. You ")
							_T("may rename this file and use it as the basis of your ")
							_T("application-specific portable registry, or you may copy ")
							_T("and paste the key data from it into the common portable ")
							_T("registry.");

						tstring msgs = settings::GetMsg(msg);
						system::MsgBox(false, msgs, NULL, MB_OK, hDlg);
						PostMessage(hDlg, WM_COMMAND, IDOK, 0);
					}
				}
				break;

			case IDOK:
			case IDCANCEL:
				{
					if( HIWORD(wParam) != BN_CLICKED ) break;

					if( gpTray )
						gpTray->SetPopup(NULL);

					EndDialog(hDlg, wParam);
					addl.clear();
					list.clear();
				}
				break;
			}
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
void discoverWiz::Dlg1BuildList(HWND hDlg, const tstrings& list, const tstringIt& liste, const tstrings& addl)
{
	size_t  maxw   = 0;
	HWND    hLst   = GetDlgItem(hDlg, IDC_LIST);
	HDC     hDC    = GetDC(hLst);
	tstring filter = sstring::GetDlgItemText(hDlg, IDC_FILTER);
	size_t  module = SendDlgItemMessage(hDlg, IDC_MODULE, CB_GETCURSEL, 0, 0);
	size_t  type   = IsDlgButtonChecked(hDlg, IDC_CREATED) == BST_CHECKED ? 1 : 0;
	type           = IsDlgButtonChecked(hDlg, IDC_OPENED)  == BST_CHECKED ? 2 : type;
	type           = IsDlgButtonChecked(hDlg, IDC_CHANGED) == BST_CHECKED ? 3 : type;
	type           = IsDlgButtonChecked(hDlg, IDC_DELETED) == BST_CHECKED ? 4 : type;

	SendMessage(hLst, LB_RESETCONTENT, 0, 0);

	for( ctstringIt lit = list.begin(); lit != liste; ++lit )
	{
		size_t  lmod = _ttoi(lit->c_str()+1);
		size_t  ltyp = _ttoi(lit->c_str()+lit->find(_T(','))+1);
		size_t  lkey = lit->find(_T(')'))+1;
		tstring key  = lit->substr(lkey);

		if( module > 0 && lmod != module ) continue;
		if( type   > 0 && ltyp != type   ) continue;
		if( filter.size() && (size_t)sstring::Find(key, filter) == tstring::npos ) continue;
		if( SendMessage(hLst, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)key.c_str()) != LB_ERR ) continue;
		if( sstring::Find(addl, key) ) continue;

		int i = SendMessage(hLst, LB_ADDSTRING, 0, (LPARAM)key.c_str());
		maxw  = max(maxw, LOWORD(GetTabbedTextExtent(hDC, key.c_str(), key.size(), 0, NULL)));
		SendMessage(hLst, LB_SETITEMDATA, i, MODFACT*lmod+ltyp);
	}

	if( maxw ) SendMessage(hLst, LB_SETHORIZONTALEXTENT, maxw, 0);

	ReleaseDC(hLst, hDC);
}

// ----------------------------------------------------------------------------
tstring discoverWiz::GetListItem(HWND hLst, int item, tstring* type)
{
	int     len = SendMessage(hLst, LB_GETTEXTLEN, item, 0) + 1;
	TCHAR*  txt = new TCHAR[len];

	SendMessage(hLst, LB_GETTEXT, item, (LPARAM)txt);
	tstring str = txt;
	delete  []  txt;

	if( type )
	{
		int t  = SendMessage(hLst, LB_GETITEMDATA, item, 0);
		*type  = _T("(") + sstring::Number(t/MODFACT);
		*type += _T(",") + sstring::Number(t%MODFACT) + _T(")");
	}

	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK discoverWiz::Dialog2Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstrings* list;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( list = (tstrings*)lParam )
			{
				int  maxw = 0;
				HWND hLst = GetDlgItem(hDlg, IDC_LIST);
				HDC  hDC  = GetDC(hLst);

				for( tstringIt it = list->begin(); it != list->end(); ++it )
				{
					SendMessage(hLst, LB_ADDSTRING, 0, (LPARAM)it->c_str());
					maxw = max(maxw, LOWORD(GetTabbedTextExtent(hDC, it->c_str(), it->size(), 0, NULL)));
				}

				if( maxw ) SendMessage(hLst, LB_SETHORIZONTALEXTENT, maxw, 0);
				ReleaseDC(hLst, hDC);
			}

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDOK:
				{
					HKEY    pKey;
					LPCTSTR REGHEAD = _T("Windows Registry Editor Version 5.00");
					tstring regPath = settings::IniDir() + _T("\\") + DLLNAME + _T("_discovery.reg");
					FILE*   fp      = _tfopen(regPath.c_str(), _T("w"));

					if( fp )
					{
						_fputts(REGHEAD, fp);
						_fputts(_T("\n\n"), fp);
						fclose(fp);
					}

					profile ini(regPath.c_str(), true);
					tstring skey, sect;

					for( tstringIt it = list->begin(); it != list->end(); ++it )
					{
						skey = it->substr(0, 4);

						if( skey == _T("HKCR") )
						{
							skey =  _T("HKEY_CLASSES_ROOT");
							pKey =  HKEY_CLASSES_ROOT;
							*it  =  it->substr(5);
						}
						else if( skey == _T("HKCU") )
						{
							skey = _T("HKEY_CURRENT_USER");
							pKey = HKEY_CURRENT_USER;
							*it  =  it->substr(5);
						}
						else if( skey == _T("HKLM") )
						{
							skey = _T("HKEY_LOCAL_MACHINE");
							pKey = HKEY_LOCAL_MACHINE;
							*it  =  it->substr(5);
						}
						else if( skey == _T("HKU\\") )
						{
							skey = _T("HKEY_USERS");
							pKey = HKEY_USERS;
							*it  =  it->substr(4);
						}
						else if( skey == _T("HKCC") )
						{
							skey = _T("HKEY_CURRENT_CONFIG");
							pKey = HKEY_CURRENT_CONFIG;
							*it  =  it->substr(5);
						}
						else
							continue; // bad key name - can't retrieve from registry

						RegKeyExtract(pKey, skey.c_str(), it->c_str(), ini);
					}
				}

			case IDCANCEL:
				{
					EndDialog(hDlg, wParam);
				}
				break;
			}
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
void discoverWiz::GetIniRegKey(tstring& path)
{
	LPCTSTR hkcr = _T("HKEY_CLASSES_ROOT");
	LPCTSTR hkcu = _T("HKEY_CURRENT_USER");
	LPCTSTR hklm = _T("HKEY_LOCAL_MACHINE");
	LPCTSTR hkus = _T("HKEY_USERS");
	LPCTSTR hkcc = _T("HKEY_CURRENT_CONFIG");

		 if( path.substr(0, 4) == _T("HKCR") ) path = hkcr + path.substr(4);
	else if( path.substr(0, 4) == _T("HKCU") ) path = hkcu + path.substr(4);
	else if( path.substr(0, 4) == _T("HKLM") ) path = hklm + path.substr(4);
	else if( path.substr(0, 3) == _T("HKU")  ) path = hkus + path.substr(3);
	else if( path.substr(0, 4) == _T("HKCC") ) path = hkcc + path.substr(4);
}

// ----------------------------------------------------------------------------
bool discoverWiz::SetIniRegKey(tstring& path)
{
	LPCTSTR hkcr   = _T("HKEY_CLASSES_ROOT");
	LPCTSTR hkcu   = _T("HKEY_CURRENT_USER");
	LPCTSTR hklm   = _T("HKEY_LOCAL_MACHINE");
	LPCTSTR hkus   = _T("HKEY_USERS");
	LPCTSTR hkcc   = _T("HKEY_CURRENT_CONFIG");
//	LPCTSTR hkcuc  = _T("HKEY_CURRENT_USER_CLASSES");
	int     hkcrl  = lstrlen(hkcr);
	int     hkcul  = lstrlen(hkcu);
	int     hklml  = lstrlen(hklm);
	int     hkusl  = lstrlen(hkus);
	int     hkccl  = lstrlen(hkcc);
//	int     hkcucl = lstrlen(hkcuc);

		 if( path.substr(0, hkcrl)  == hkcr )  path = _T("HKCR") + path.substr(hkcrl);
//	else if( path.substr(0, hkcucl) == hkcuc ) path = _T("HKCR") + path.substr(hkcucl);
	else if( path.substr(0, hkcul)  == hkcu )  path = _T("HKCU") + path.substr(hkcul);
	else if( path.substr(0, hklml)  == hklm )  path = _T("HKLM") + path.substr(hklml);
	else if( path.substr(0, hkusl)  == hkus )  path = _T("HKU")  + path.substr(hkusl);
	else if( path.substr(0, hkccl)  == hkcc )  path = _T("HKCC") + path.substr(hkccl);

	return true;
}

// ----------------------------------------------------------------------------
void discoverWiz::RegKeyExtract(HKEY pKey, LPCTSTR skey, LPCTSTR subKey, profile& ini)
{
	HKEY hKey = NULL;
	RegOpenKey(pKey, subKey, &hKey);
	if( !hKey ) return;

	DWORD   numSubKeys, maxSubKeyLen, numValues, maxValNamLen, maxValDatLen, type, nmsz, dtsz;
	tstring sect = tstring(skey) + _T("\\") + subKey;
	ini.Set(sect, _T("@"), tstring(_T("hex(1):00,00")));

	TCHAR cname[1024];
	DWORD csize  = SIZEOF(cname);
	RegQueryInfoKey(hKey, cname, &csize, NULL, &numSubKeys, &maxSubKeyLen, NULL, &numValues, &maxValNamLen, &maxValDatLen, NULL, NULL);

	if( csize & *cname )
	{
		ini.Set(sect, _T("!"), tstring(cname));
	}

	if( numValues )
	{
		TCHAR   hex[8];
		TCHAR*  name = new TCHAR[maxValNamLen+2];
		BYTE*   data = new BYTE [maxValDatLen+2];
		tstring skey, valu;

		for( size_t v = 0; v < numValues; v++ )
		{
			nmsz = maxValNamLen+1;
			dtsz = maxValDatLen+1;
			valu = _T("hex(0):");
			RegEnumValue(hKey, v, name, &nmsz, NULL, &type, data, &dtsz);
			skey = *name ? _T("\"") + tstring(name) + _T("\"") : _T("@");
			valu.at(4) += (int)type;

			for( size_t b = 0; b < dtsz; b++ )
			{
				if( b ) valu += _T(",");
				if( type == REG_SZ || type == REG_EXPAND_SZ || type == REG_MULTI_SZ )
					_sntprintf(hex, SIZEOF(hex), _T("%2.2x,00"), data[b]);
				else
					_sntprintf(hex, SIZEOF(hex), _T("%2.2x"), data[b]);
				valu += hex;
			}

			ini.Set(sect, skey, valu);
		}

		delete [] data;
		delete [] name;
	}

	if( numSubKeys )
	{
		TCHAR* name = new TCHAR[maxSubKeyLen+2];

		for( size_t s = 0; s < numSubKeys; s++ )
		{
			RegEnumKey(hKey, s, name, maxSubKeyLen+1);
			RegKeyExtract(hKey, sect.c_str(), name, ini);
		}

		delete [] name;
	}

	RegCloseKey(hKey);
}

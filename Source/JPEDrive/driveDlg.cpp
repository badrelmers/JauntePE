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
#include "driveDlg.h"
#include "resource.h"
#include "afxres.h"
#include <commctrl.h>
#include "string.h"
#include "help.h"
#include "main.h"
#include "path.h"

// ----------------------------------------------------------------------------
bool drvOpenCfg (HWND hDlg, LPCTSTR empty, tstring& path, tstring& iniPath);
void drvResetDlg(HWND hDlg, LPCTSTR empty);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK DriveDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstring iniPath;
	static LPCTSTR empty = _T("<none selected>");

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			LPCTSTR types[] = {  NULL,       NULL,              _T("Removable"),        _T("Fixed"), NULL, NULL, _T("RAM") };
			LPCTSTR cryps[] = { _T("None"), _T("Simple (XOR)"), _T("Better (RCA RS4)"), _T("Best (Rijndael)") };

			for( int t = 0; t < SIZEOF(types); t++ )
			{
				if( types[t] )
				{
					int i =
					SendDlgItemMessage(hDlg, IDC_TYPE, CB_ADDSTRING,   0, (LPARAM)types[t]);
					SendDlgItemMessage(hDlg, IDC_TYPE, CB_SETITEMDATA, i,  t);
				}
			}

			for( int c = 0; c < SIZEOF(cryps); c++ )
				SendDlgItemMessage(hDlg, IDC_CRYPT, CB_ADDSTRING, 0, (LPARAM)cryps[c]);

//			SendDlgItemMessage(hDlg, IDC_TYPE,  CB_SELECTSTRING, -1, (LPARAM)types[0]);
//			SendDlgItemMessage(hDlg, IDC_CRYPT, CB_SELECTSTRING, -1, (LPARAM)cryps[0]);

			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
			drvResetDlg      (hDlg, empty);
			DragAcceptFiles  (hDlg, TRUE);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_DROPFILES:
		{
			HDROP hDrop = (HDROP)wParam;

			if( DragQueryFile (hDrop, 0xFFFFFFFF, 0, 0) == 1 )
			{
				tchar          pDrop[MAX_PATH] = _T("");
				DragQueryFile (hDrop, 0, pDrop, SIZEOF(pDrop));
				tstring path = pDrop;
				bool    okay = drvOpenCfg(hDlg, empty, path, iniPath);
			}

			DragFinish(hDrop);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			if( hCtl  == NULL && (msgID == 0 || msgID == 1) )
				msgID =  BN_CLICKED;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case ID_FILE_OPEN:
						{
//							tstring typs[] = { main::LoadText(parms.idTyps) };
							tstring typs[] = { _T("Launcher files (*.exe, *_jauntePE.ini)"), _T("Launchers (*.exe)"), _T("Launcher configs (*_jauntePE.ini)") };
//							tstring exts[] = { main::LoadText(parms.idExts) };
							tstring exts[] = { _T("*.exe;*_jauntePE.ini"), _T("*.exe"), _T("*_jauntePE.ini") };
							LPCTSTR ptyp[] = { typs[0].c_str(), typs[1].c_str(), typs[2].c_str() };
							LPCTSTR pext[] = { exts[0].c_str(), exts[1].c_str(), exts[2].c_str() };
//							tstring ttl    =   main::LoadText(parms.idTitl);
							tstring ttl    =   _T("Select the JauntePE launcher to work with");
//							tstring cdir   =   curPath.path;
							tstring cdir   =   _T("");
							cdir           =   main::Detokenize  (cdir, gRuntime.profile.c_str());
							cdir           =   path::RelPathToAbs(gRuntime.dir, cdir);
//							tstring dir    =   curPath.path.size() ? cdir : gRuntime.dir + _T("\\..");
							tstring dir    =   gRuntime.dir + _T("\\..");
							tstring fnm    =  _T("");
							tstring path   =   main::GetOpenFile(hDlg, ptyp, pext, SIZEOF(exts), ttl.c_str(), false, dir, fnm, true);
							bool    okay   =   drvOpenCfg(hDlg, empty, path, iniPath);
						}
						break;

					case IDC_SELBASE:
						{
							if( !iniPath.size() ) break;

							tchar   folder[MAX_PATH];
							tstring idir = string::split(iniPath, true, true);
							tstring bdir = main::GetDlgCtlText(hDlg, IDC_BASE);
							tstring fdir = path::RelPathToAbs (idir, bdir);
							tstring ttl  = _T("Select the directory to be used as the base for the configuration's fake drives:");
							bool    okay = main::BrowseToFolder(hDlg, ttl.c_str(), fdir.c_str(), folder);
							if(    !okay ) break;
							bdir         = path::AbsToRelDir(idir, folder);
							if( bdir[bdir.size()-1] == _T('.') ) bdir += _T("\\");
							main::SetDlgCtlPath(hDlg, IDC_BASE,  bdir);
						}
						break;

					case IDC_SELPATH:
						{
							if( !iniPath.size() ) break;

							tchar   folder[MAX_PATH];
							tstring idir = string::split(iniPath, true, true);
							tstring bdir = main::GetDlgCtlText(hDlg, IDC_BASE);
							tstring pdir = main::GetDlgCtlText(hDlg, IDC_PATH);
							tstring fdir = path::RelPathToAbs (idir, bdir);
							tstring fake = path::RelPathToAbs (fdir, pdir);
							tstring ttl  = _T("Select the directory to be used as the fake drive's storage directory:");
							bool    okay = main::BrowseToFolder(hDlg, ttl.c_str(), fake.c_str(), folder);
							if(    !okay ) break;
							pdir         = path::AbsToRelDir(fdir, folder);
							if( pdir[pdir.size()-1] == _T('.') ) pdir += _T("\\");
							main::SetDlgCtlPath(hDlg, IDC_PATH,  pdir);
						}
						break;

					case IDC_UPDATE:
						{
							if( !iniPath.size() ) break;

							int      r, c, e;
							int      type, cryp;
							bool     idla, susp, virt, read;
							tstring  base, driv, volu, snbr, pwrd, path, name, size;
							tchar    text[16];

							LPCTSTR  sectb   = _T("CryptoDrive");
							LPTSTR   sectd   = _T("CryptoDrive?");
							LPCTSTR  cfgPath =    iniPath.c_str();

							UINT     rbids[] = { IDC_IDLEALL, IDC_SUSPEND, IDC_VIRTUAL,      IDC_VIRTRO     };
							bool*    rbvas[] = {    &idla,       &susp,       &virt,            &read       };
							LPCTSTR  rbscs[] = {     sectb,       sectd,       sectd,            sectd      };
							LPCTSTR  rbkys[] = { _T("Use"),   _T("Use"),   _T("Virtualize"), _T("ReadOnly") };

							UINT     cbids[] = { IDC_TYPE,        IDC_CRYPT       };
							int*     cbvas[] = {    &type,           &cryp        };
							LPCTSTR  cbscs[] = {     sectd,           sectd       };
							LPCTSTR  cbkys[] = { _T("DriveType"), _T("CryptType") };

							UINT     edids[] = { IDC_BASE,    IDC_DRIVE,   IDC_VOLUME,   IDC_SERIALNO,  IDC_PASSWORD,   IDC_PATH,   IDC_VIRTNAME, IDC_VIRTSIZE };
							tstring* edvas[] = {    &base,       &driv,       &volu,        &snbr,         &pwrd,          &path,      &name,        &size     };
							LPCTSTR  edscs[] = {     sectb,       NULL,        sectd,        sectd,         sectd,          sectd,      NULL,         sectd    };
							LPCTSTR  edkys[] = { _T("Path"),      NULL,    _T("Volume"), _T("Serial#"), _T("Password"), _T("Path"),     NULL,     _T("Size")   };

							for( r = 0; r < SIZEOF(rbids); r++ )
								*rbvas[r] = IsDlgButtonChecked (hDlg, rbids[r]) == BST_CHECKED;

							for( c = 0; c < SIZEOF(cbids); c++ )
								*cbvas[c] = SendDlgItemMessage (hDlg, cbids[c], CB_GETCURSEL, 0, 0);

							for( e = 0; e < SIZEOF(edids); e++ )
								*edvas[e] = main::GetDlgCtlText(hDlg, edids[e]);

							bool good = driv[0] >= _T('A') && driv[0] <= _T('Z') && type && snbr.size() && volu.size();
							if( !good ) break;

							type      = SendDlgItemMessage(hDlg, IDC_TYPE, CB_GETITEMDATA, type, 0);

							sectd[_tcslen(sectd)-1] =  driv[0];
							idla                    = !idla;
							susp                    = !susp;
							base                    =  base != empty ? base : _T("");
							path                    =  path != empty ? path : _T("");
							path                   +=  path.size()   ? name : _T("");

//							tchar use[2] = _T("");
//							GetPrivateProfileString(rbscs[1], rbkys[1], _T(""), use, SIZEOF(use), cfgPath);
//
//							if(  *use )
//							{
//								tstring msg = _T("The fake drive letter is already in use.");
//								main::ErrorMsg(hDlg, NULL, msg.c_str(), false, MB_OK | MB_ICONERROR);
//								break;
//							}

//							fakeDirEx fake;
//							tstring   idir  = string::split(iniPath, true, true);
//							tstring   fdir  = path::RelPathToAbs (idir, base);
//							tstring   pfake = path::RelPathToAbs (fdir, path);
//							wstring   wfake = string::CharToWChar(pfake);
//							wstring   wdir  = string::CharToWChar(tstring(driv) + _T(":\\"));
//
//							bool okay = MakeFake(hDlg, wfake, fake, wdir, L"*.*");
//							if( !okay ) break;

							for( r = 0; r < SIZEOF(rbids); r++ )
							{
								if( rbscs[r] && rbkys[r] )
									WritePrivateProfileString(rbscs[r], rbkys[r], *rbvas[r] ? _T("1") : _T("0"), cfgPath);
							}

							for( c = 0; c < SIZEOF(cbids); c++ )
							{
								if( cbscs[c] && cbkys[c] )
								{
									LPCTSTR cstr = *cbvas[c] != CB_ERR ? _itot(*cbvas[c], text, 10) : NULL;
									WritePrivateProfileString(cbscs[c], cbkys[c], cstr, cfgPath);
								}
							}

							for( e = 0; e < SIZEOF(edids); e++ )
							{
								if( edscs[e] && edkys[e] )
								{
									LPCTSTR estr = edvas[e]->size() ? edvas[e]->c_str() : NULL;
									WritePrivateProfileString(edscs[e], edkys[e], estr, cfgPath);
								}
							}
						}
						break;

					case ID_EDIT_NEW:
						{
							if( !iniPath.size() ) break;

							int      r, c, e;
							int      type, cryp;
							bool     idla, susp, virt, read;
							tstring  base, driv, volu, snbr, pwrd, path, name, size;
//							tchar    text[16];

							LPCTSTR  sectb   = _T("CryptoDrive");
							LPTSTR   sectd   = _T("CryptoDrive?");
							LPCTSTR  cfgPath =    iniPath.c_str();

							UINT     rbids[] = { IDC_IDLEALL, IDC_SUSPEND, IDC_VIRTUAL,      IDC_VIRTRO     };
							bool*    rbvas[] = {    &idla,       &susp,       &virt,            &read       };
							LPCTSTR  rbscs[] = {     sectb,       sectd,       sectd,            sectd      };
							LPCTSTR  rbkys[] = { _T("Use"),   _T("Use"),   _T("Virtualize"), _T("ReadOnly") };

							UINT     cbids[] = { IDC_TYPE,        IDC_CRYPT       };
							int*     cbvas[] = {    &type,           &cryp        };
							LPCTSTR  cbscs[] = {     sectd,           sectd       };
							LPCTSTR  cbkys[] = { _T("DriveType"), _T("CryptType") };

							UINT     edids[] = { IDC_BASE,    IDC_DRIVE,   IDC_VOLUME,   IDC_SERIALNO,  IDC_PASSWORD,   IDC_PATH,   IDC_VIRTNAME, IDC_VIRTSIZE };
							tstring* edvas[] = {    &base,       &driv,       &volu,        &snbr,         &pwrd,          &path,      &name,        &size     };
							LPCTSTR  edscs[] = {     sectb,       NULL,        sectd,        sectd,         sectd,          sectd,      NULL,         sectd    };
							LPCTSTR  edkys[] = { _T("Path"),      NULL,    _T("Volume"), _T("Serial#"), _T("Password"), _T("Path"),     NULL,     _T("Size")   };

							for( r = 0; r < SIZEOF(rbids); r++ )
								*rbvas[r] = IsDlgButtonChecked (hDlg, rbids[r]) == BST_CHECKED;

							for( c = 0; c < SIZEOF(cbids); c++ )
								*cbvas[c] = SendDlgItemMessage (hDlg, cbids[c], CB_GETCURSEL, 0, 0);

							for( e = 0; e < SIZEOF(edids); e++ )
								*edvas[e] = main::GetDlgCtlText(hDlg, edids[e]);

							bool good = driv[0] >= _T('A') && driv[0] <= _T('Z') && type && snbr.size() && volu.size();
							if( !good ) break;

							type      = SendDlgItemMessage(hDlg, IDC_TYPE, CB_GETITEMDATA, type, 0);

							sectd[_tcslen(sectd)-1] =  driv[0];
							idla                    = !idla;
							susp                    = !susp;
							base                    =  base != empty ? base : _T("");
							path                    =  path != empty ? path : _T("");
							path                   +=  path.size()   ? name : _T("");

//							tchar use[2] = _T("");
//							GetPrivateProfileString(rbscs[1], rbkys[1], _T(""), use, SIZEOF(use), cfgPath);
//
//							if(  *use )
//							{
//								tstring msg = _T("The fake drive letter is already in use.");
//								main::ErrorMsg(hDlg, NULL, msg.c_str(), false, MB_OK | MB_ICONERROR);
//								break;
//							}

							fakeDirEx fake;
							tstring   idir  = string::split(iniPath, true, true);
							tstring   fdir  = path::RelPathToAbs (idir, base);
							tstring   pfake = path::RelPathToAbs (fdir, path);
#ifdef _UNICODE
							wstring   wfake = pfake;
							wstring   wdir  = tstring(driv) + _T(":\\");
#else
							wstring   wfake = string::CharToWChar(pfake);
							wstring   wdir  = string::CharToWChar(tstring(driv) + _T(":\\"));
#endif
							if( cryp && !pwrd.size() )
							{
#ifdef _UNICODE
								astring apwrd;
								astring avolu = string::WCharToChar(volu);
								astring adriv = string::WCharToChar(driv);

								if( !pwd::GetPassword(&apwrd, avolu, adriv[0]) ) break;

								pwrd =  string::CharToWChar(apwrd);
#else
								if( !pwd::GetPassword(&pwrd, volu, driv[0]) ) break;
#endif
							}

							fake.Init(cryp, (LPBYTE)pwrd.c_str(), pwrd.size(), virt);

							bool okay = MakeFake(hDlg, wfake, fake, wdir, L"*.*");
							if( !okay ) break;

/*							for( r = 0; r < SIZEOF(rbids); r++ )
							{
								if( rbscs[r] && rbkys[r] )
									WritePrivateProfileString(rbscs[r], rbkys[r], *rbvas[r] ? _T("1") : _T("0"), cfgPath);
							}

							for( c = 0; c < SIZEOF(cbids); c++ )
							{
								if( cbscs[c] && cbkys[c] )
								{
									LPCTSTR cstr = *cbvas[c] != CB_ERR ? _itot(*cbvas[c], text, 10) : NULL;
									WritePrivateProfileString(cbscs[c], cbkys[c], cstr, cfgPath);
								}
							}

							for( e = 0; e < SIZEOF(edids); e++ )
							{
								if( edscs[e] && edkys[e] )
								{
									LPCTSTR estr = edvas[e]->size() ? edvas[e]->c_str() : NULL;
									WritePrivateProfileString(edscs[e], edkys[e], estr, cfgPath);
								}
							}*/
						}
						break;

					case ID_EDIT_CONTENTS:
						{
							if( !iniPath.size() ) break;

							int i =  SendDlgItemMessage(hDlg, IDC_DRIVE, CB_GETCURSEL, 0, 0);
							if( i == CB_ERR ) break;

							TCHAR dstr[2] = _T("");
							SendDlgItemMessage(hDlg, IDC_DRIVE, CB_GETLBTEXT, i, (LPARAM)dstr);

							if( !dstr[0] ) break;

							fakeDirEx fake;
							bool      virt  = IsDlgButtonChecked(hDlg, IDC_VIRTUAL) == BST_CHECKED;
							tstring   idir  = string::split(iniPath, true, true);
							tstring   bdir  = main::GetDlgCtlText(hDlg, IDC_BASE);
							tstring   pdir  = main::GetDlgCtlText(hDlg, IDC_PATH);
							tstring   fdir  = path::RelPathToAbs (idir, bdir);
							tstring   pfake = path::RelPathToAbs (fdir, pdir) + (virt ? main::GetDlgCtlText(hDlg, IDC_VIRTNAME) : _T(""));
#ifdef _UNICODE
							wstring   wfake = pfake;
#else
							wstring   wfake = string::CharToWChar(pfake);
#endif
							if( !path::Exists(pfake) )
							{
								tstring msg = virt ? _T("The fake drive's virtual file is missing.") : _T("The fake drive's directory is missing.");
								main::ErrorMsg(hDlg, NULL, msg.c_str(), false, MB_OK | MB_ICONWARNING);
								break;
							}

							int       cryp = SendDlgItemMessage (hDlg, IDC_CRYPT, CB_GETCURSEL, 0, 0);
							tstring   pwrd = main::GetDlgCtlText(hDlg, IDC_PASSWORD);
							fake.Init(cryp, (LPBYTE)pwrd.c_str(), pwrd.size(), virt);

							if( virt )
							{
#ifdef _UNICODE
								wstring drive = wstring(dstr) + L":";
#else
								wstring drive = string::CharToWChar(dstr) + L":";
#endif
								if( !ChekFake(hDlg, wfake, fake, drive, L"*.*") )
									main::ErrorMsg(hDlg, NULL, _T("The fake drive's virtual file is invalid."), false, MB_OK | MB_ICONWARNING);
							}
							else
							{
								if( !ChekDir(hDlg, fake, wfake, L"*.*") )
									main::ErrorMsg(hDlg, NULL, _T("The fake drive is empty."), false, MB_OK | MB_ICONINFORMATION);
							}
						}
						break;

					case ID_EDIT_COMPRESS:
						{
							if( !iniPath.size() ) break;
						}
						break;

					case ID_EDIT_TEST:
						{
							if( !iniPath.size() ) break;
						}
						break;

					case ID_EDIT_UNDO:
						{
							if( !iniPath.size() ) break;
						}
						break;

					case ID_EDIT_REMOVE:
						{
							if( !iniPath.size() ) break;
						}
						break;

					case ID_EDIT_CUT:
						{
							if( !iniPath.size() ) break;
						}
						break;
					}
				}
				break;

			case CBN_SELCHANGE:
				{
					int i =  SendDlgItemMessage(hDlg, ctlID, CB_GETCURSEL, 0, 0);
					if( i == CB_ERR ) break;

					switch( ctlID )
					{
					case IDC_DRIVE:
						{
							TCHAR dstr[2] = _T("");
							SendDlgItemMessage(hDlg, ctlID, CB_GETLBTEXT, i, (LPARAM)dstr);

							if( !dstr[0] ) break;

							tstring path,  pwrd, snbr, volu, name, size;
							tstring sect = tstring(_T("CryptoDrive")) + dstr;
							bool    use  = false;
							bool    virt = false;
							bool    read = true;
							DWORD   dtyp = 0;
							DWORD   ctyp = 0;

							jpeKeyVal jkvds[] =
							{
								jkvBool,  _T("Use"),        &use,
								jkvTStr,  _T("Path"),       &path,
								jkvDword, _T("DriveType"),  &dtyp,
								jkvDword, _T("CryptType"),  &ctyp,
								jkvTStr,  _T("Password"),   &pwrd,
								jkvTStr,  _T("Serial#"),    &snbr,
								jkvTStr,  _T("Volume"),     &volu,
								jkvBool,  _T("Virtualize"), &virt,
								jkvBool,  _T("ReadOnly"),   &read,
								jkvTStr,  _T("Size"),       &size
							};

							main::GetIniSectVals(sect.c_str(), NULL, 0, iniPath.c_str(), jkvds, SIZEOF(jkvds));

							bool good = dtyp && snbr.size() && volu.size();

							if( dtyp == 6 )
							{
								virt =  true;
								read =  false;
							}

							if( virt == false )
								read =  false;

							if( virt )
							{
								size =  size.size() ? size : _T("2048");
								name =  string::split(path, false, false, true,  true);
								path =  string::split(path, true,  true,  false, false);
							}

							if( dtyp == 6 )
							{
								if( path.size() ==  0 )
									path        =  _T("<in-memory only>");
							}

							int  ntyp  = SendDlgItemMessage(hDlg, IDC_TYPE, CB_GETCOUNT, 0, 0);
							for( int t = 0; t < ntyp; t++ )
							{
								if( SendDlgItemMessage(hDlg, IDC_TYPE, CB_GETITEMDATA, t, 0) == (int)dtyp )
								{
									dtyp = t;
									break;
								}
							}

							SendDlgItemMessage(hDlg, IDC_CRYPT,    CB_SETCURSEL, ctyp, 0);
							SetDlgItemText    (hDlg, IDC_PASSWORD, pwrd.c_str());
							SetDlgItemText    (hDlg, IDC_SERIALNO, snbr.c_str());
							CheckDlgButton    (hDlg, IDC_SUSPEND,  use  ? BST_UNCHECKED : BST_CHECKED);
							SendDlgItemMessage(hDlg, IDC_TYPE,     CB_SETCURSEL, dtyp, 0);
							SetDlgItemText    (hDlg, IDC_VOLUME,   volu.c_str());
							SetDlgItemText    (hDlg, IDC_PATH,     path.c_str());
							SetDlgItemText    (hDlg, IDC_VIRTNAME, name.c_str());
							CheckDlgButton    (hDlg, IDC_VIRTRO,   read ? BST_CHECKED   : BST_UNCHECKED);
							SetDlgItemText    (hDlg, IDC_VIRTSIZE, size.c_str());
							CheckDlgButton    (hDlg, IDC_VIRTUAL,  virt ? BST_CHECKED   : BST_UNCHECKED);

//							EnableWindow(GetDlgItem(hDlg, IDC_PASSWORD), ctyp ? TRUE : FALSE);
//							EnableWindow(GetDlgItem(hDlg, IDC_VIRTNAME), virt ? TRUE : FALSE);
//							EnableWindow(GetDlgItem(hDlg, IDC_VIRTRO),   virt ? TRUE : FALSE);
//							EnableWindow(GetDlgItem(hDlg, IDC_VIRTSIZE), virt ? TRUE : FALSE);
//							EnableWindow(GetDlgItem(hDlg, IDC_VSSPIN),   virt ? TRUE : FALSE);
						}
						break;

					case IDC_TYPE:
						{
						}
						break;

					case IDC_CRYPT:
						{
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
bool drvOpenCfg(HWND hDlg, LPCTSTR empty, tstring& path, tstring& iniPath)
{
	tstring jpesfx = _T("_jauntePE.ini");

	if( path.size()        == 0 )     return false;
	if( path::Exists(path) == false ) return false;

	if( path::IsApp(path) )
	{
		path = string::split(path, true, true, true, false) + jpesfx;
		if( path::Exists(path) ==  false ) return false;
	}

	// try and verify that the given file is indeed a JauntePE config file
	{
		tstrings sects;
		bool     found   =    false;
		LPCTSTR  goods[] = { _T("Launch"), _T("Redirection"), _T("CryptoDrive"), _T("Registry"), _T("Filesystem"), _T("ShellUsage"), _T("NoAnnoyers") };

		main::GetIniSects(NULL, 0, path.c_str(), sects);

		for( tstringIt sIt = sects.begin(); sIt != sects.end(); ++sIt )
		{
			for( int g = 0; g < SIZEOF(goods); g++ )
			{
				if( _tcsicmp(sIt->c_str(), goods[g]) == 0 )
				{
					found = true;
					break;
				}
			}

			if( found ) break;
		}

		if( !found ) return false;
	}

	drvResetDlg(hDlg, empty);

	iniPath        = path;
	tstring inifnm = string::split(iniPath, false, false, true, true);
//	tstring inifnm = path::AbsPathToRel(gRuntime.dir, path);
	tstring cfgttl = inifnm.substr(0, inifnm.size()-jpesfx.size());
	tstring title  = gRuntime.apptitl + _T(" - [") + cfgttl + _T("]");

	SetWindowText(GetParent (hDlg), title.c_str());
	SetFocus     (GetDlgItem(hDlg,  ID_FILE_OPEN));

	DWORD   type;
	bool    frst, good, use;
	tstring suse, snbr, volu;

	jpeKeyVal jkvbs[] =
	{
		jkvTStr, _T("Use"),  &suse,
		jkvTStr, _T("Path"), &path
	};
	jpeKeyVal jkvds[] =
	{
		jkvBool,  _T("Use"),       &use,
		jkvDword, _T("DriveType"), &type,
		jkvTStr,  _T("Serial#"),   &snbr,
		jkvTStr,  _T("Volume"),    &volu
	};

	frst         =  true;
	use          =  false;
	path         =  empty;
	LPTSTR  dstr = _T("A");
	tstring base = _T("CryptoDrive"), sect;

	main::GetIniSectVals(base.c_str(), NULL, 0, iniPath.c_str(), jkvbs, SIZEOF(jkvbs));
	use = suse == _T("1") || !suse.size();
	CheckDlgButton(hDlg, IDC_IDLEALL, use ? BST_UNCHECKED : BST_CHECKED);
	main::SetDlgCtlPath(hDlg, IDC_BASE, path);

	for( dstr[0] = _T('A'); dstr[0] <= _T('Z'); dstr[0]++ )
	{
		sect = base + dstr;
		good = use  = false;
		type = 0;
		path = snbr = volu = _T("");

		main::GetIniSectVals(sect.c_str(), NULL, 0, iniPath.c_str(), jkvds, SIZEOF(jkvds));

		good = type && snbr.size() && volu.size();
		if( !good ) continue;

		SendDlgItemMessage(hDlg, IDC_DRIVE, CB_ADDSTRING,    0, (LPARAM)dstr);
		if( !frst ) continue;

		frst = false;
		SendDlgItemMessage(hDlg, IDC_DRIVE, CB_SELECTSTRING, 0, (LPARAM)dstr);
	}

	if( !frst )
		SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDC_DRIVE, CBN_SELCHANGE), (LPARAM)GetDlgItem(hDlg, IDC_DRIVE));

	return true;
}

// ----------------------------------------------------------------------------
void drvResetDlg(HWND hDlg, LPCTSTR empty)
{
	UINT edids[] = { IDC_VOLUME,  IDC_SERIALNO, IDC_PASSWORD, IDC_VIRTNAME };
	UINT rbids[] = { IDC_IDLEALL, IDC_SUSPEND,  IDC_VIRTUAL,  IDC_VIRTRO };

	for( int e = 0; e < SIZEOF(edids);  e++ )
		SetDlgItemText(hDlg, edids[e], _T(""));

	for( int r = 0; r < SIZEOF(rbids);  r++ )
		CheckDlgButton(hDlg, rbids[r],  BST_UNCHECKED);

	SendDlgItemMessage(hDlg, IDC_DRIVE,     CB_RESETCONTENT, 0, 0);
	SendDlgItemMessage(hDlg, IDC_TYPE,      CB_SETCURSEL,   -1, 0);
	SendDlgItemMessage(hDlg, IDC_CRYPT,     CB_SETCURSEL,   -1, 0);
	SetDlgItemText    (hDlg, IDC_BASE,      empty);
	SetDlgItemText    (hDlg, IDC_PATH,      empty);
	SetDlgItemText    (hDlg, IDC_VIRTSIZE, _T("0"));
}

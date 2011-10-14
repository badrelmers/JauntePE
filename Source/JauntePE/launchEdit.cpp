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
#include "launchEdit.h"
#include "resource.h"
#include "dialog.h"
#include "string.h"
#include "path.h"
#include "main.h"

#include <shlobj.h>
#include <shlwapi.h>
#include "commctrlx.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace launchEdit
{

BOOL CALLBACK GeneralDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK StartupDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK PrePostDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef BOOL (CALLBACK *tdBasicDlgProc) (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
typedef int  (CALLBACK *tdPropSheetProc)(HWND hDlg, UINT uMsg, LPARAM lParam);
typedef BOOL (CALLBACK *tdWizardDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE         ghModule        = NULL;
HWND            ghDlg           = NULL;
tdBasicDlgProc  gpBasicDlgProc  = NULL;
tdPropSheetProc gpPropSheetProc = NULL;
tdWizardDlgProc gpWizardDlgProc = NULL;
HFONT           ghFont          = NULL;
prefs*          gpPrefs         = NULL;

}; // namespace launchEdit

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void launchEdit::Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc, HFONT hFont)
{
	ghModule        =  hModule;
	ghDlg           =  hDlg;
	gpBasicDlgProc  = (tdBasicDlgProc) BasicDlgProc;
	gpPropSheetProc = (tdPropSheetProc)PropSheetProc;
	gpWizardDlgProc = (tdWizardDlgProc)WizardDlgProc;
	ghFont          =  hFont;
}

// ----------------------------------------------------------------------------
bool launchEdit::Popup(prefs* newPrefs)
{
	static uint     idds[] = { IDD_LAUNCH_PREFS, IDD_LAUNCH_PREFS1, IDD_LAUNCH_PREFS2 };
	static DLGPROC  prcs[] = { GeneralDlgProc,   StartupDlgProc,    PrePostDlgProc };
	LPCDLGTEMPLATE  tmps[] = { NULL,             NULL,              NULL };

	gpPrefs = newPrefs;

	tstring         title  =   main::LoadText(_T("Launcher Settings"));
	LPCTSTR         ttls   =   title.c_str();
	const int       npgs   =  (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		tmps[p] = dlg::Load(ghModule, idds[p], ghFont);

		memset(&psp[p], 0,   sizeof(psp[0]));
		psp[p].dwSize      = sizeof(psp[0]);
		psp[p].dwFlags     = PSP_PREMATURE | PSP_USECALLBACK;
		psp[p].dwFlags    |= tmps[p] ? PSP_DLGINDIRECT : 0;
		psp[p].hInstance   = ghModule;

		if( tmps[p] )
			psp[p].pResource   = tmps[p];
		else
			psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);

		psp[p].pfnDlgProc  = prcs[p];
	}

	memset(&psh, 0,   sizeof(psh));
	psh.dwSize      = sizeof(psh);
	psh.dwFlags     = PSH_PROPSHEETPAGE | PSH_NOAPPLYNOW | PSH_USECALLBACK;
	psh.hwndParent  = ghDlg;
	psh.hInstance   = ghModule;
	psh.pszCaption  = ttls;
	psh.nPages      = npgs;
	psh.ppsp        = psp;
	psh.pfnCallback = gpPropSheetProc;

	bool ret = PropertySheet(&psh) > 0;

	for( int p = 0; p < npgs; p++ )
	{
		if( tmps[p] )
			GlobalFree((HGLOBAL)tmps[p]);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK launchEdit::GeneralDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstring icoPath;
	static int     icoIndx;
	static HICON   hIcon;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			if( gpPrefs )
			{
				SetDlgItemPath(hDlg, IDC_NAME,    gpPrefs->launcher.name.c_str());
				SetDlgItemPath(hDlg, IDC_EXENAME, gpPrefs->launcher.lexe.c_str());
				SetDlgItemPath(hDlg, IDC_PATH,    gpPrefs->launcher.apath.c_str());

				icoPath = gpPrefs->ipath;
				icoIndx = gpPrefs->iindx;
				hIcon   = ExtractIcon(gRuntime.hModule, icoPath.c_str(), icoIndx);

				SendDlgItemMessage(hDlg, IDC_LICON, STM_SETICON, (WPARAM)hIcon, 0);
			}

			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 50, 0);
		}
		break;

	case WM_DESTROY:
		{
			if( hIcon )
				DestroyIcon(hIcon);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && gpPrefs )
			{
				gpPrefs->launcher.name = dlg::GetCtlTxt(hDlg, IDC_NAME);
				gpPrefs->launcher.lexe = dlg::GetCtlTxt(hDlg, IDC_EXENAME);
				gpPrefs->ipath         = icoPath;
				gpPrefs->iindx         = icoIndx;
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				typedef int (__stdcall *tdPickIconDlg)(HWND hWnd, LPWSTR path, UINT pathLen, int* pIndex);

				HMODULE       hDLL         =  LoadLibrary(_T("shell32.dll"));
				tdPickIconDlg pPickIconDlg = (tdPickIconDlg)GetProcAddress(hDLL, "PickIconDlg");

				if( pPickIconDlg )
				{
					int     indx       =  icoIndx;
					wchar   path[4096] = L"";
					wstring icop       = string::towstr(icoPath);

					wcscpy(path, icop.c_str());

					if( pPickIconDlg(hDlg, path, SIZEOF(path), &indx) )
					{
						if( hIcon )
							DestroyIcon(hIcon);

						icoPath = string::totstr(path);
						icoIndx = indx;
						hIcon   = ExtractIcon(gRuntime.hModule, icoPath.c_str(), icoIndx);

						SendDlgItemMessage(hDlg, IDC_LICON, STM_SETICON, (WPARAM)hIcon, 0);
					}
				}
				else
					ErrorMsg(hDlg, _T("This functionality is not yet available."), _T(""), MB_OK | MB_ICONINFORMATION);

				FreeLibrary(hDLL);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_CONFIGURE )
			{
				#ifdef _DEBUG
				if( gpPrefs )
				{
					bool    okay = true;
					tstring name = string::split(gpPrefs->launcher.apath, false, false, true, false);
					tstring cfgp = gRuntime.wrkpath + JPESHPTH2 + name + _T("_jauntePE.ini");

					if( !path::Exists(cfgp) )
					{
						tstring msg = _T("This will create an app specific JauntePE runtime configuration for any ") + name + _T(" app run within this package.\n\nContinue?");

						if( ErrorMsg(hDlg, msg, _T(""), MB_YESNO | MB_ICONQUESTION) == IDYES )
						{
							tstring pkgp = gRuntime.wrkpath + JPESHPTH2 + JPEAPPNM + _T("_jauntePE.ini");
							okay         = CopyFile(pkgp.c_str(), cfgp.c_str(), FALSE) == TRUE;
						}
						else
							okay = false;
					}

					if( okay )
					{
						// TODO: use pkgEdit's functionality to edit this config
						ErrorMsg(hDlg, _T("Editing of app specific JauntePE runtime configurations is not yet available."), _T(""), MB_OK | MB_ICONINFORMATION);
					}
				}
				#else
				ErrorMsg(hDlg, _T("This functionality is not yet available."), _T(""), MB_OK | MB_ICONINFORMATION);
				#endif
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_REMOVE )
			{
				#ifdef _DEBUG
				if( gpPrefs )
				{
					tstring name =  string::split(gpPrefs->launcher.apath, false, false, true, false);
					tstring cfgp =  gRuntime.wrkpath + JPESHPTH2 + name + _T("_jauntePE.ini");
					bool    okay =  path::Exists(cfgp);
					uint    mtyp =  MB_OK | MB_ICONINFORMATION;
					LPCTSTR msg1 = _T("The JauntePE runtime configuration specific to this app has been removed.");
					LPCTSTR msg2 = _T("There is no JauntePE runtime configuration specific to this app to be removed.");
					tstring msg  =  okay ? msg1 : msg2;

					if( okay )
					{
						if( !DeleteFile(cfgp.c_str()) )
						{
							msg  = _T("The JauntePE runtime configuration specific to this app could not be removed.");
							mtyp =  MB_OK | MB_ICONWARNING;
						}
					}

					ErrorMsg(hDlg, msg, _T(""), mtyp);
				}
				#else
				ErrorMsg(hDlg, _T("This functionality is not yet available."), _T(""), MB_OK | MB_ICONINFORMATION);
				#endif
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK launchEdit::StartupDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			static  LPCTSTR monis[] = { _T("No Waiting"), _T("Wait for App"), _T("Wait for All Apps") };
			static  LPCTSTR prios[] = { _T("Normal"),     _T("Idle"),         _T("High"),      _T("Realtime")  };
			static  LPCTSTR types[] = { _T("Normal"),     _T("Hidden"),       _T("Minimized"), _T("Maximized") };
			tstring text;

			dlg::Init(hDlg);

			for( size_t m = 0; m < SIZEOF(monis); m++ )
			{
				text = main::LoadText(monis[m]);
				SendDlgItemMessage(hDlg, IDC_MONITOR, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			SendDlgItemMessage(hDlg, IDC_MONITOR, CB_SETCURSEL, 0, 0);

			for( size_t p = 0; p < SIZEOF(prios); p++ )
			{
				text = main::LoadText(prios[p]);
				SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_SETCURSEL, 0, 0);

			for( size_t t = 0; t < SIZEOF(types); t++ )
			{
				text = main::LoadText(types[t]);
				SendDlgItemMessage(hDlg, IDC_TYPE, CB_ADDSTRING, 0, (LPARAM)text.c_str());
			}

			SendDlgItemMessage(hDlg, IDC_TYPE, CB_SETCURSEL, 0, 0);

			if( gpPrefs )
			{
				dlg::SetCtlTxt(hDlg, IDC_PARAMS, gpPrefs->launcher.parms);
				dlg::SetCtlTxt(hDlg, IDC_RTPATH, gpPrefs->launcher.paths);

				SendDlgItemMessage(hDlg, IDC_MONITOR,  CB_SETCURSEL, gpPrefs->launcher.monitor,  0);
				SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_SETCURSEL, gpPrefs->launcher.priority, 0);
				SendDlgItemMessage(hDlg, IDC_TYPE,     CB_SETCURSEL, gpPrefs->launcher.wtype,    0);
				SendDlgItemMessage(hDlg, IDC_EXEDIR,   BM_SETCHECK,  gpPrefs->launcher.exedir    ? BST_CHECKED : BST_UNCHECKED, 0);
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && gpPrefs )
			{
				gpPrefs->launcher.parms    = dlg::GetCtlTxt(hDlg, IDC_PARAMS);
				gpPrefs->launcher.paths    = dlg::GetCtlTxt(hDlg, IDC_RTPATH);

				gpPrefs->launcher.monitor  = SendDlgItemMessage(hDlg, IDC_MONITOR,  CB_GETCURSEL, 0, 0);
				gpPrefs->launcher.priority = SendDlgItemMessage(hDlg, IDC_PRIORITY, CB_GETCURSEL, 0, 0);
				gpPrefs->launcher.wtype    = SendDlgItemMessage(hDlg, IDC_TYPE,     CB_GETCURSEL, 0, 0);
				gpPrefs->launcher.exedir   = SendDlgItemMessage(hDlg, IDC_EXEDIR,   BM_GETCHECK,  0, 0) == BST_CHECKED;
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK launchEdit::PrePostDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			SetDlgItemPath(hDlg, IDC_PATH1, gpPrefs->launcher.prepath.c_str());
			SetDlgItemPath(hDlg, IDC_PATH2, gpPrefs->launcher.postpath.c_str());
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && gpPrefs )
			{
				gpPrefs->launcher.prepath  = dlg::GetCtlTxt(hDlg, IDC_PATH1);
				gpPrefs->launcher.postpath = dlg::GetCtlTxt(hDlg, IDC_PATH2);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE1 && gpPrefs )
			{
				tstringi              path;
				if( GetAppInPkg(hDlg, path) )
				{
					tstringi apth = gpPrefs->launcher.apath;
					tstring  jped = gRuntime.wrkpath + JPESHPTH;
					path          = path::AbsToRelDir(jped, path);

					if( path != apth )
						SetDlgItemPath(hDlg, IDC_PATH1, path.c_str());
				}
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE2 && gpPrefs )
			{
				tstringi              path;
				if( GetAppInPkg(hDlg, path) )
				{
					tstringi apth = gpPrefs->launcher.apath;
					tstring  jped = gRuntime.wrkpath + JPESHPTH;
					path          = path::AbsToRelDir(jped, path);

					if( path != apth )
						SetDlgItemPath(hDlg, IDC_PATH2, path.c_str());
				}
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

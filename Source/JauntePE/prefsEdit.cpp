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
#include "prefsEdit.h"
#include "resource.h"
#include "graphics.h"
#include "dialog.h"
#include "locale.h"
#include "string.h"
#include "path.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace prefsEdit
{

BOOL CALLBACK GeneralDlgProc   (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK LocaleDlgProc    (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK MakeLocaleDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef BOOL (CALLBACK *tdBasicDlgProc) (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
typedef int  (CALLBACK *tdPropSheetProc)(HWND hDlg, UINT uMsg, LPARAM lParam);
typedef BOOL (CALLBACK *tdWizardDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE         ghModule        = NULL;
HWND            ghDlg           = NULL;
tdBasicDlgProc  gpBasicDlgProc  = NULL;
tdPropSheetProc gpPropSheetProc = NULL;
tdWizardDlgProc gpWizardDlgProc = NULL;
HFONT           ghFont          = NULL;

}; // namespace prefsEdit

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void prefsEdit::Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc, HFONT hFont)
{
	ghModule        =  hModule;
	ghDlg           =  hDlg;
	gpBasicDlgProc  = (tdBasicDlgProc) BasicDlgProc;
	gpPropSheetProc = (tdPropSheetProc)PropSheetProc;
	gpWizardDlgProc = (tdWizardDlgProc)WizardDlgProc;
	ghFont          =  hFont;
}

// ----------------------------------------------------------------------------
bool prefsEdit::Popup()
{
/*	DWORD   size  = sizeof(PROPSHEETPAGE);
	DWORD   flags = PSP_PREMATURE;
	tstring title = main::LoadText(JPEAPPNM _T(" Settings"));
	LPCTSTR ttls  = title.c_str();

	PROPSHEETPAGE psp[] =
	{
		size, flags, ghModule, MAKEINTRESOURCE(IDD_PREFS_GENERAL),  NULL,
		NULL, GeneralDlgProc, (LPARAM)NULL, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_PREFS_LOCALE),   NULL,
		NULL, LocaleDlgProc,  (LPARAM)NULL, NULL, NULL, NULL, NULL, NULL,
	};

	PROPSHEETHEADER psh =
	{
		sizeof(PROPSHEETHEADER), PSH_PROPSHEETPAGE | PSH_NOAPPLYNOW | PSH_USECALLBACK,
		ghDlg, ghModule, NULL, ttls, SIZEOF(psp), 0, psp, gpPropSheetProc, NULL, NULL
	};*/

	static uint    idds[] = { IDD_PREFS_GENERAL, IDD_PREFS_LOCALE };
	static DLGPROC prcs[] = { GeneralDlgProc,    LocaleDlgProc };
	static LPARAM  prms[] = { (LPARAM)NULL,      (LPARAM)NULL };
	LPCDLGTEMPLATE tmps[] = { NULL,              NULL };

	tstring         title  = JPEAPPNM _T(" Settings");
	tstring         text   = main::LoadText(title);
	LPCTSTR         ttls   = text.c_str();
	const int       npgs   = (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		tmps[p] = dlg::Load(ghModule, idds[p], ghFont);

		memset(&psp[p], 0,   sizeof(psp[0]));
		psp[p].dwSize      = sizeof(psp[0]);
		psp[p].dwFlags     = PSP_PREMATURE;
		psp[p].dwFlags    |= tmps[p] ? PSP_DLGINDIRECT : 0;
		psp[p].hInstance   = ghModule;

		if( tmps[p] )
			psp[p].pResource   = tmps[p];
		else
			psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);

		psp[p].pfnDlgProc  = prcs[p];
		psp[p].lParam      = prms[p];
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
BOOL CALLBACK prefsEdit::GeneralDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HICON hAIcon = 0;

	switch(uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			hAIcon = gfx::LoadIcon(gRuntime.hModule, IDI_PKGEDTADV, false, 16);

			SendDlgItemMessage(hDlg, IDC_AICON, STM_SETICON, (WPARAM)hAIcon, 0);

			CheckDlgButton(hDlg, IDC_ONECLICK, gProps.oneclick ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_CNTTREE,  gProps.cnttree  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_CNTVIRT,  gProps.cntvirt  ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_USEADVS,  gProps.useadvs  ? BST_CHECKED : BST_UNCHECKED);
		}
		break;

	case WM_DESTROY:
		{
			if( hAIcon )
			{
				DestroyIcon(hAIcon);
				hAIcon = 0;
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

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				gProps.oneclick = IsDlgButtonChecked(hDlg, IDC_ONECLICK) == BST_CHECKED;
				gProps.cnttree  = IsDlgButtonChecked(hDlg, IDC_CNTTREE)  == BST_CHECKED;
				gProps.cntvirt  = IsDlgButtonChecked(hDlg, IDC_CNTVIRT)  == BST_CHECKED;
				gProps.useadvs  = IsDlgButtonChecked(hDlg, IDC_USEADVS)  == BST_CHECKED;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK prefsEdit::LocaleDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static const DWORD USRLANG1 = 0x0200;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			SendMessage(hDlg, WM_APP, 0, (LPARAM)gProps.locale.c_str());

#ifdef _DEBUG
			LANGID  langID = MAKELANGID(LANG_SPANISH, SUBLANG_SPANISH);
			tstring locale = locale::GetLocale(langID);
			tstring lang   = locale::GetLanguage(langID, false, true, true);
#else
			tstring locale = locale::GetLocale();
			tstring lang   = locale::GetLanguage(false, true, true);
#endif
			dlg::SetCtlTxt(hDlg, IDC_LANGUAGE, lang);
			dlg::SetCtlTxt(hDlg, IDC_LOCALE,   locale);

			tstring locdir     = gRuntime.dir + PATHSEP + _T("Toolbox") +  PATHSEP + _T("Locales");
			tstring localePath = locdir       + PATHSEP +  locale       + _T(".cfg");

			if( !path::Exists(localePath) )
				ShowWindow(GetDlgItem(hDlg, IDC_TEXT1), SW_SHOW);
		}
		break;

	case WM_APP:
		{
			int      item;
			LANGID   langID;
			tstrings paths;
			tstring  locale,   lang;
			int      maxw   =  0;
			HWND     hCB    =  GetDlgItem(hDlg, IDC_LOCALES);
			HDC      hDC    =  GetDC(hCB);
			tstring  locaUS = _T("en-US");
			LANGID   langUS =  locale::GetLangID(locaUS.c_str());
			tstring  locdir =  gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + _T("Locales");
			HFONT    hFont  = (HFONT)SendMessage(hCB, WM_GETFONT, 0, 0);
			HGDIOBJ  hFontO =  SelectObject(hDC, hFont);

			SendDlgItemMessage(hDlg, IDC_LOCALES, CB_RESETCONTENT, 0, 0);

			main::FindFiles(locdir.c_str(), _T("*.cfg"), paths);

			std::sort(paths.begin(), paths.end());

			for( size_t p = 0; p < paths.size(); p++ )
			{
				locale = string::split(paths[p], false, false, true, false);
				langID = locale::GetLangID(locale);

				if( langID != langUS || (langID == langUS && locale == locaUS) )
				{
					lang    = langID ? locale::GetLanguage(langID, false, true, true) : locale;
					item    = SendDlgItemMessage(hDlg, IDC_LOCALES, CB_ADDSTRING, 0, (LPARAM)lang.c_str());
					maxw    = max(maxw, (int)(GetTabbedTextExtent(hDC, lang.c_str(), lang.size(), 0, NULL) & 0xFFFF));

					if( item != CB_ERR )
					{
						SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETITEMDATA, item, langID ? langID : USRLANG1+p);

						if( locale == (LPCTSTR)lParam )
							SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETCURSEL, item, 0);
					}
				}
			}

			maxw  += GetSystemMetrics(SM_CXEDGE)*2;
			SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETDROPPEDWIDTH, maxw, 0);
			SelectObject(hDC, hFontO);
			ReleaseDC(hCB, hDC);
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)PSN_APPLY )
				SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), 0);
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
			{
				int     item   =         SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETCURSEL,   0,    0);
				LANGID  langID = (LANGID)SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETITEMDATA, item, 0);
				tstring locale = locale::GetLocale(langID);

				if( locale == _T("-") )
				{
					if( langID >= USRLANG1 )
					{
						tstrings paths;
						size_t   p      =  langID - USRLANG1;
						tstring  locdir =  gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + _T("Locales");

						main::FindFiles(locdir.c_str(), _T("*.cfg"), paths);
						std::sort(paths.begin(), paths.end());

						if( p < paths.size() )
						{
							locale = string::split(paths[p], false, false, true, false);
						}
						else
							locale = gProps.locale;
					}
					else
						locale = gProps.locale;
				}

				if( gProps.locale != locale )
				{
					gProps.locale  = locale;
				}
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_CREATE )
			{
				tstring locale;

//				if( DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_PREFS_CREATE_LOCALE), hDlg, MakeLocaleDlgProc, (LPARAM)&locale) == IDOK )
				if( dlg::CreateModal(gRuntime.hModule, hDlg, IDD_PREFS_CREATE_LOCALE, MakeLocaleDlgProc, (LPARAM)&locale, gRuntime.hFont) == IDOK )
				{
					if( locale.size() )
						SendMessage(hDlg, WM_APP, 0, (LPARAM)locale.c_str());
				}
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK prefsEdit::MakeLocaleDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static const DWORD USRLANG1 = 0x0200;
	static tstring*    pLocale  = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			pLocale = (tstring*)lParam;

			int      item;
			LANGID   langID;
			tstring  locale,    lang;
			int      maxw    =  0;
			HWND     hCB     =  GetDlgItem(hDlg, IDC_LOCALES);
			HDC      hDC     =  GetDC(hCB);
			tstring  locaUS  = _T("en-US");
			LANGID   langUS  =  locale::GetLangID(locaUS.c_str());
			tstring  locdir  =  gRuntime.dir + PATHSEP + _T("Toolbox") + PATHSEP + _T("Locales");
			HFONT    hFont   = (HFONT)SendMessage(hCB, WM_GETFONT, 0, 0);
			HGDIOBJ  hFontO  =  SelectObject(hDC, hFont);
			tstrings locales =  locale::GetLocaleStrings();

			for( size_t p = 0; p < locales.size(); p++ )
			{
				locale = locales[p];
				langID = locale::GetLangID(locale);

				if( langID != langUS || (langID == langUS && locale == locaUS) )
				{
					lang    = langID ? locale::GetLanguage(langID, false, true, true) : locale;
					item    = SendDlgItemMessage(hDlg, IDC_LOCALES, CB_ADDSTRING, 0, (LPARAM)lang.c_str());
					maxw    = max(maxw, (int)(GetTabbedTextExtent(hDC, lang.c_str(), lang.size(), 0, NULL) & 0xFFFF));

					if( item != CB_ERR )
					{
						SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETITEMDATA, item, langID ? langID : USRLANG1+p);

						if( locale == gProps.locale )
							SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETCURSEL, item, 0);
					}
				}
			}

			maxw += GetSystemMetrics(SM_CXEDGE)*4;
			SendDlgItemMessage(hDlg, IDC_LOCALES, CB_SETDROPPEDWIDTH, maxw, 0);
			SelectObject(hDC, hFontO);
			ReleaseDC(hCB, hDC);

			if( OpenClipboard(hDlg) )
			{
				if( EmptyClipboard() )
				{
					static LPCTSTR locale = _T("http://jauntepe.sourceforge.net/files/en-US.txt");

					uint    flags   =  GMEM_MOVEABLE  | GMEM_DDESHARE;
					uint    mbytes  = (_tcslen(locale) + 1)*sizeof(tchar);
					HGLOBAL hGlobal =  GlobalAlloc(flags, mbytes);
					BYTE*   pData   = (BYTE*)GlobalLock(hGlobal);

					if( hGlobal && pData )
					{
						CopyMemory(pData, locale, mbytes);
						GlobalUnlock(hGlobal);
#ifdef _UNICODE
						SetClipboardData(CF_UNICODETEXT, hGlobal);
#else
						SetClipboardData(CF_TEXT, hGlobal);
#endif
					}
				}

				CloseClipboard();
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) != BN_CLICKED || LOWORD(wParam) != IDOK ) break;

			wParam         = MAKEWPARAM(BN_CLICKED, IDCANCEL);
			int     item   =         SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETCURSEL,   0,    0);
			LANGID  langID = (LANGID)SendDlgItemMessage(hDlg, IDC_LOCALES, CB_GETITEMDATA, item, 0);
			tstring locale = locale::GetLocale(langID);

			if( locale.empty() && langID >= USRLANG1 )
				locale = main::GetDlgCtlText(hDlg, IDC_LOCALES);

			if( !locale.size() )       break;
			if( !OpenClipboard(hDlg) ) break;

#ifdef _UNICODE
			HANDLE  hGlobal =  GetClipboardData(CF_UNICODETEXT);
#else
			HANDLE  hGlobal =  GetClipboardData(CF_TEXT);
#endif
			if(    !hGlobal )  break;

			tstring ldpath  =  gRuntime.dir    +  PATHSEP + _T("Toolbox") + PATHSEP + _T("Locales") + PATHSEP;
			tstring enpath  =  ldpath          + _T("en-US.cfg");
			tstring nupath  =  ldpath + locale + _T(".cfg");
			LPCTSTR pData   = (LPCTSTR)GlobalLock(hGlobal);
			DWORD   sData   =  GlobalSize(hGlobal);
			DWORD   ensize  = (DWORD)path::Size(enpath);
			DWORD   nusize  = _tcslen(pData);

//			if( !pData || !sData   || !ensize || !nusize || nusize*sizeof(tchar) > sData ||
//				nusize <  ensize/2 || nusize  >  ensize*2 )
			if( !pData || !sData   || !ensize || !nusize )
			{
//				ErrorMsg(hDlg, _T("Unable to access the clipboard text."), _T(""));
				GlobalUnlock(hGlobal);
				break;
			}

			HWND hMain = GetParent(GetParent(hDlg));

			main::SetCursor(true);
			main::SetStatusText(hMain, main::LoadText(_T("Creating new locale...")));

			HANDLE  hNuFile =  CreateFile(nupath.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
			bool    okay    =  hNuFile != INVALID_HANDLE_VALUE;

			if( okay )
			{
				DWORD bytes =  nusize*sizeof(tchar), writ = 0;
				WriteFile(hNuFile, pData, bytes, &writ, NULL);
				okay = writ == bytes;
			}

			GlobalUnlock(hGlobal);
			CloseHandle(hNuFile);

			if( !okay )
			{
				main::SetStatusText(hMain);
				main::SetCursor();

//				ErrorMsg(hDlg, _T("Error writing the clipboard text to the locale file."), _T(""));

				break;
			}

			LPCTSTR  ensect,  enkey,  nuval;
			tstrings ensects, enkeys, envals, nusects, nukeys, nuvals;

			main::GetIniSects(NULL, 0, enpath.c_str(), ensects);
			main::GetIniSects(NULL, 0, nupath.c_str(), nusects);

			if( !(okay = nusects == ensects) )
			{
				main::SetStatusText(hMain);
				main::SetCursor();

//				ErrorMsg(hDlg, _T("The clipboard text doesn't have the correct section headers in it."), _T(""));

				break;
			}

			for( size_t s = 0; s < ensects.size(); s++ )
			{
				ensect = ensects[s].c_str();

				enkeys.clear();
				envals.clear();
				nukeys.clear();
				nuvals.clear();

				main::GetIniSectVals(ensect, NULL, 0, enpath.c_str(), enkeys, envals, true);
				main::GetIniSectVals(ensect, NULL, 0, nupath.c_str(), nukeys, nuvals, true);

				if( envals.size() != enkeys.size() || nukeys.size() != enkeys.size() ||
					nuvals.size() != enkeys.size() )
				{
					okay = false;
					break;
				}

				WritePrivateProfile(ensect, (LPCTSTR)NULL, (LPCTSTR)NULL, nupath);

				for( size_t k = 0; k < enkeys.size(); k++ )
				{
					enkey = enkeys[k].c_str();
					nuval = nuvals[k].size() ? nuvals[k].c_str() :  nukeys[k].c_str();
					WritePrivateProfile(ensect, enkey, nuval, nupath);
				}
			}

			main::SetStatusText(hMain);
			main::SetCursor();

			if( okay )
			{
				wParam = MAKEWPARAM(IDOK, BN_CLICKED);

				if(  pLocale )
					*pLocale = locale;
			}
			else
			{
//				ErrorMsg(hDlg, _T("The clipboard text doesn't have the correct number of strings in it."), _T(""));
			}
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

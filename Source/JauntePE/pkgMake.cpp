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
#include "pkgMake.h"
#include "commctrlx.h"
#include "resource.h"
#include "dialog.h"
#include "string.h"
#include "shell.h"
#include "path.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace pkgMake
{

BOOL CALLBACK AddBeg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp9DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp7DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp8DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddAp31DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddApp6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddDat1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddDat2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddDat3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK AddFnt1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

BOOL CALLBACK NewPkg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK NewPkg6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef BOOL (CALLBACK *tdBasicDlgProc) (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
typedef int  (CALLBACK *tdPropSheetProc)(HWND hDlg, UINT uMsg, LPARAM lParam);
typedef BOOL (CALLBACK *tdWizardDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE         ghModule        = NULL;
HWND            ghDlg           = NULL;
tdBasicDlgProc  gpBasicDlgProc  = NULL;
tdPropSheetProc gpPropSheetProc = NULL;
tdWizardDlgProc gpWizardDlgProc = NULL;

}; // namespace pkgMake

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void pkgMake::Init(HMODULE hModule, HWND hDlg, void* PropSheetProc, void* WizardDlgProc, void* BasicDlgProc)
{
	ghModule        =  hModule;
	ghDlg           =  hDlg;
	gpBasicDlgProc  = (tdBasicDlgProc) BasicDlgProc;
	gpPropSheetProc = (tdPropSheetProc)PropSheetProc;
	gpWizardDlgProc = (tdWizardDlgProc)WizardDlgProc;
}

// ----------------------------------------------------------------------------
bool pkgMake::PopupNewAll(pkgData& pdata, pkgApp& papp, pkgDocs& pdocs, pkgFnts& pfont, LPCTSTR title)
{
	pdata.prevPage      = 0;
	pdata.appDataIsoCmd = 0;
	pdata.appDataIgnCmd = 0;
	pdata.usrDataIsoCmd = 0;
	pdata.usrDataIgnCmd = 0;
	pdata.name          = gRuntime.pkgname;
	papp.type           = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;

//	DWORD   size  = sizeof(PROPSHEETPAGE);
//	DWORD   flags = PSP_PREMATURE | PSP_USETITLE;
//	tstring text  = main::LoadText(title);
//	LPCTSTR ttls  = text.c_str();

	switch( gRuntime.pkgtype )
	{
	case 0: pdata.appDataIsoCmd = IDC_NONE;     pdata.appDataIgnCmd = IDC_NONE;    break;
	case 1: pdata.appDataIsoCmd = IDC_BASIC;    pdata.appDataIgnCmd = IDC_NONE;    break;
	case 2: pdata.appDataIsoCmd = IDC_BASIC;    pdata.appDataIgnCmd = IDC_SANDBOX; break;
	case 3: pdata.appDataIsoCmd = IDC_SANDBOX;  pdata.appDataIgnCmd = IDC_NONE;    break;
	case 4: pdata.appDataIsoCmd = IDC_SANDBOX;  pdata.appDataIgnCmd = IDC_SANDBOX; break;
	case 5: pdata.appDataIsoCmd = IDC_USERPROF; pdata.appDataIgnCmd = IDC_NONE;    break;
	case 6: pdata.appDataIsoCmd = IDC_ALLUSERS; pdata.appDataIgnCmd = IDC_NONE;    break;
	case 7: pdata.appDataIsoCmd = IDC_CDRIVE;   pdata.appDataIgnCmd = IDC_NONE;    break;
	}

	switch( gRuntime.pkgdata )
	{
	case 0: pdata.usrDataIsoCmd = IDC_NONE;     pdata.usrDataIgnCmd = IDC_NONE;    break;
	case 1: pdata.usrDataIsoCmd = IDC_BASIC;    pdata.usrDataIgnCmd = IDC_NONE;    break;
	case 2: pdata.usrDataIsoCmd = IDC_BASIC;    pdata.usrDataIgnCmd = IDC_SANDBOX; break;
	case 3: pdata.usrDataIsoCmd = IDC_SANDBOX;  pdata.usrDataIgnCmd = IDC_NONE;    break;
	case 4: pdata.usrDataIsoCmd = IDC_SANDBOX;  pdata.usrDataIgnCmd = IDC_SANDBOX; break;
	}

/*	PROPSHEETPAGE psp[] =
	{
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG1), NULL,
		ttls, NewPkg1DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG2), NULL,
		ttls, NewPkg2DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
//		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG3), NULL,
//		ttls, NewPkg3DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG5), NULL,
		ttls, NewPkg5DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG6), NULL,
		ttls, NewPkg6DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_NEW_PKG4), NULL,
		ttls, NewPkg4DlgProc, (LPARAM)&pdata, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD),      NULL,
		ttls, AddBeg1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
		ttls, AddApp1DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
		ttls, AddApp2DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP9), NULL,
		ttls, AddApp9DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP7), NULL,
		ttls, AddApp7DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP8), NULL,
		ttls, AddApp8DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
		ttls, AddApp3DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
		ttls, AddApp4DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
		ttls, AddApp5DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
		ttls, AddApp6DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT1), NULL,
		ttls, AddDat1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT2), NULL,
		ttls, AddDat2DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT3), NULL,
		ttls, AddDat3DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
		ttls, AddFnt1DlgProc, (LPARAM)&pfont, NULL, NULL, NULL, NULL, NULL,
	};

	PROPSHEETHEADER psh =
	{
		sizeof(PROPSHEETHEADER),
		PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
		ghDlg, ghModule, NULL, ttls, SIZEOF(psp), 0, psp, gpPropSheetProc, NULL, NULL
	};*/

	static uint idds[] =
	{
		IDD_MAIN_NEW_PKG1, IDD_MAIN_NEW_PKG2, /*IDD_MAIN_NEW_PKG3,*/ IDD_MAIN_NEW_PKG5,
		IDD_MAIN_NEW_PKG6, IDD_MAIN_NEW_PKG4,   IDD_MAIN_ADD,        IDD_MAIN_ADD_APP1,
		IDD_MAIN_ADD_APP2, IDD_MAIN_ADD_APP9,   IDD_MAIN_ADD_APP7,   IDD_MAIN_ADD_APP8,
		IDD_MAIN_ADD_APP3, IDD_MAIN_ADD_APP4,   IDD_MAIN_ADD_APP5,   IDD_MAIN_ADD_APP6,
		IDD_MAIN_ADD_DAT1, IDD_MAIN_ADD_DAT2,   IDD_MAIN_ADD_DAT3,   IDD_MAIN_ADD_FNT1
	};
	static DLGPROC prcs[] =
	{
		NewPkg1DlgProc,    NewPkg2DlgProc,    /*NewPkg3DlgProc,*/    NewPkg5DlgProc,
		NewPkg6DlgProc,    NewPkg4DlgProc,      AddBeg1DlgProc,      AddApp1DlgProc,
		AddApp2DlgProc,    AddApp9DlgProc,      AddApp7DlgProc,      AddApp8DlgProc,
		AddApp3DlgProc,    AddApp4DlgProc,      AddApp5DlgProc,      AddApp6DlgProc,
		AddDat1DlgProc,    AddDat2DlgProc,      AddDat3DlgProc,      AddFnt1DlgProc
	};
	static LPARAM prms[] =
	{
		(LPARAM)&pdata,    (LPARAM)&pdata,    /*(LPARAM)&pdata,*/    (LPARAM)&pdata,
		(LPARAM)&pdata,    (LPARAM)&pdata,      (LPARAM)NULL,        (LPARAM)&papp,
		(LPARAM)&papp,     (LPARAM)&papp,       (LPARAM)&papp,       (LPARAM)&papp,
		(LPARAM)&papp,     (LPARAM)&papp,       (LPARAM)&papp,       (LPARAM)&papp,
		(LPARAM)NULL,      (LPARAM)&pdocs,      (LPARAM)&pdocs,      (LPARAM)&pfont
	};

	tstring         text   = main::LoadText(title);
	LPCTSTR         ttls   = text.c_str();
	const int       npgs   = (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		memset(&psp[p], 0,   sizeof(psp[0]));
		psp[p].dwSize      = sizeof(psp[0]);
		psp[p].dwFlags     = PSP_PREMATURE | PSP_USETITLE;
		psp[p].hInstance   = ghModule;
		psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);
		psp[p].pszTitle    = ttls;
		psp[p].pfnDlgProc  = prcs[p];
		psp[p].lParam      = prms[p];
	}

	memset(&psh, 0,   sizeof(psh));
	psh.dwSize      = sizeof(psh);
	psh.dwFlags     = PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH;
	psh.hwndParent  = ghDlg;
	psh.hInstance   = ghModule;
	psh.pszCaption  = ttls;
	psh.nPages      = npgs;
	psh.ppsp        = psp;
	psh.pfnCallback = gpPropSheetProc;
	psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

	return PropertySheet(&psh) > 0;
}

// ----------------------------------------------------------------------------
bool pkgMake::PopupAddAll(pkgApp& papp, pkgDocs& pdocs, pkgFnts& pfont, LPCTSTR title)
{
	papp.type     = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;
/*	DWORD   size  = sizeof(PROPSHEETPAGE);
	DWORD   flags = PSP_PREMATURE | PSP_USETITLE;
	tstring text  = main::LoadText(title);
	LPCTSTR ttls  = text.c_str();

	PROPSHEETPAGE psp[] =
	{
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD),      NULL,
		ttls, AddBeg1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
		ttls, AddApp1DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
		ttls, AddApp2DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP9), NULL,
		ttls, AddApp9DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP7), NULL,
		ttls, AddApp7DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP8), NULL,
		ttls, AddApp8DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
		ttls, AddApp3DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
		ttls, AddApp4DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
		ttls, AddApp5DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
		ttls, AddApp6DlgProc, (LPARAM)&papp,  NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT1), NULL,
		ttls, AddDat1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT2), NULL,
		ttls, AddDat2DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT3), NULL,
		ttls, AddDat3DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
		ttls, AddFnt1DlgProc, (LPARAM)&pfont, NULL, NULL, NULL, NULL, NULL,
	};

	PROPSHEETHEADER psh =
	{
		sizeof(PROPSHEETHEADER),
		PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
		ghDlg, ghModule, NULL, ttls, SIZEOF(psp), 0, psp, gpPropSheetProc, NULL, NULL
	};*/

	static uint idds[] =
	{
		IDD_MAIN_ADD,      IDD_MAIN_ADD_APP1, IDD_MAIN_ADD_APP2, IDD_MAIN_ADD_APP9,
		IDD_MAIN_ADD_APP7, IDD_MAIN_ADD_APP8, IDD_MAIN_ADD_APP3, IDD_MAIN_ADD_APP4,
		IDD_MAIN_ADD_APP5, IDD_MAIN_ADD_APP6, IDD_MAIN_ADD_DAT1, IDD_MAIN_ADD_DAT2,
		IDD_MAIN_ADD_DAT3, IDD_MAIN_ADD_FNT1
	};
	static DLGPROC prcs[] =
	{
		AddBeg1DlgProc,    AddApp1DlgProc,    AddApp2DlgProc,    AddApp9DlgProc,
		AddApp7DlgProc,    AddApp8DlgProc,    AddApp3DlgProc,    AddApp4DlgProc,
		AddApp5DlgProc,    AddApp6DlgProc,    AddDat1DlgProc,    AddDat2DlgProc,
		AddDat3DlgProc,    AddFnt1DlgProc
	};
	static LPARAM prms[] =
	{
		(LPARAM)NULL,      (LPARAM)&papp,     (LPARAM)&papp,     (LPARAM)&papp,
		(LPARAM)&papp,     (LPARAM)&papp,     (LPARAM)&papp,     (LPARAM)&papp,
		(LPARAM)&papp,     (LPARAM)&papp,     (LPARAM)NULL,      (LPARAM)&pdocs,
		(LPARAM)&pdocs,    (LPARAM)&pfont
	};

	tstring         text   = main::LoadText(title);
	LPCTSTR         ttls   = text.c_str();
	const int       npgs   = (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		memset(&psp[p], 0,   sizeof(psp[0]));
		psp[p].dwSize      = sizeof(psp[0]);
		psp[p].dwFlags     = PSP_PREMATURE | PSP_USETITLE;
		psp[p].hInstance   = ghModule;
		psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);
		psp[p].pszTitle    = ttls;
		psp[p].pfnDlgProc  = prcs[p];
		psp[p].lParam      = prms[p];
	}

	memset(&psh, 0,   sizeof(psh));
	psh.dwSize      = sizeof(psh);
	psh.dwFlags     = PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH;
	psh.hwndParent  = ghDlg;
	psh.hInstance   = ghModule;
	psh.pszCaption  = ttls;
	psh.nPages      = npgs;
	psh.ppsp        = psp;
	psh.pfnCallback = gpPropSheetProc;
	psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

	return PropertySheet(&psh) > 0;
}

// ----------------------------------------------------------------------------
bool pkgMake::PopupAddApp(pkgApp& papp, LPCTSTR title)
{
	papp.type     = gRuntime.appinst ? IDC_LAUNCHPKG : IDC_INSTALL;
/*	DWORD   size  = sizeof(PROPSHEETPAGE);
	DWORD   flags = PSP_PREMATURE | PSP_USETITLE;
	tstring text  = main::LoadText(title);
	LPCTSTR ttls  = text.c_str();

	PROPSHEETPAGE psp[] =
	{
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP1), NULL,
		ttls, AddApp1DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP2), NULL,
		ttls, AddApp2DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP9), NULL,
		ttls, AddApp9DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP7), NULL,
		ttls, AddApp7DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP8), NULL,
		ttls, AddApp8DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3), NULL,
		ttls, AddApp3DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP4), NULL,
		ttls, AddApp4DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP5), NULL,
		ttls, AddApp5DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP6), NULL,
		ttls, AddApp6DlgProc, (LPARAM)&papp, NULL, NULL, NULL, NULL, NULL,
	};

	PROPSHEETHEADER psh =
	{
		sizeof(PROPSHEETHEADER),
		PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
		ghDlg, ghModule, NULL, ttls, SIZEOF(psp), 0, psp, gpPropSheetProc, NULL, NULL
	};*/

	static uint idds[] =
	{
		IDD_MAIN_ADD_APP1, IDD_MAIN_ADD_APP2, IDD_MAIN_ADD_APP9, IDD_MAIN_ADD_APP7,
		IDD_MAIN_ADD_APP8, IDD_MAIN_ADD_APP3, IDD_MAIN_ADD_APP4, IDD_MAIN_ADD_APP5,
		IDD_MAIN_ADD_APP6
	};
	static DLGPROC prcs[] =
	{
		AddApp1DlgProc,    AddApp2DlgProc,    AddApp9DlgProc,    AddApp7DlgProc,
		AddApp8DlgProc,    AddApp3DlgProc,    AddApp4DlgProc,    AddApp5DlgProc,
		AddApp6DlgProc
	};
	static LPARAM prms[] =
	{
		(LPARAM)&papp,     (LPARAM)&papp,     (LPARAM)&papp,     (LPARAM)&papp,
		(LPARAM)&papp,     (LPARAM)&papp,     (LPARAM)&papp,     (LPARAM)&papp,
		(LPARAM)&papp
 	};

	tstring         text   = main::LoadText(title);
	LPCTSTR         ttls   = text.c_str();
	const int       npgs   = (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		memset(&psp[p], 0,   sizeof(psp[0]));
		psp[p].dwSize      = sizeof(psp[0]);
		psp[p].dwFlags     = PSP_PREMATURE | PSP_USETITLE;
		psp[p].hInstance   = ghModule;
		psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);
		psp[p].pszTitle    = ttls;
		psp[p].pfnDlgProc  = prcs[p];
		psp[p].lParam      = prms[p];
	}

	memset(&psh, 0,   sizeof(psh));
	psh.dwSize      = sizeof(psh);
	psh.dwFlags     = PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH;
	psh.hwndParent  = ghDlg;
	psh.hInstance   = ghModule;
	psh.pszCaption  = ttls;
	psh.nPages      = npgs;
	psh.ppsp        = psp;
	psh.pfnCallback = gpPropSheetProc;
	psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

	return PropertySheet(&psh) > 0;
}

// ----------------------------------------------------------------------------
bool pkgMake::PopupAddDoc(pkgDocs& pdocs, LPCTSTR title)
{
/*	DWORD   size  = sizeof(PROPSHEETPAGE);
	DWORD   flags = PSP_PREMATURE | PSP_USETITLE;
	tstring text  = main::LoadText(title);
	LPCTSTR ttls  = text.c_str();

	PROPSHEETPAGE psp[] =
	{
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT1), NULL,
		ttls, AddDat1DlgProc,  NULL,          NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT2), NULL,
		ttls, AddDat2DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_DAT3), NULL,
		ttls, AddDat3DlgProc, (LPARAM)&pdocs, NULL, NULL, NULL, NULL, NULL,
	};

	PROPSHEETHEADER psh =
	{
		sizeof(PROPSHEETHEADER),
		PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
		ghDlg, ghModule, NULL, ttls, SIZEOF(psp), 0, psp, gpPropSheetProc, NULL, NULL
	};*/

	static uint    idds[] = { IDD_MAIN_ADD_DAT1, IDD_MAIN_ADD_DAT2, IDD_MAIN_ADD_DAT3 };
	static DLGPROC prcs[] = { AddDat1DlgProc,    AddDat2DlgProc,    AddDat3DlgProc };
	static LPARAM  prms[] =	{ (LPARAM)NULL,      (LPARAM)&pdocs,    (LPARAM)&pdocs };

	tstring         text   = main::LoadText(title);
	LPCTSTR         ttls   = text.c_str();
	const int       npgs   = (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		memset(&psp[p], 0,   sizeof(psp[0]));
		psp[p].dwSize      = sizeof(psp[0]);
		psp[p].dwFlags     = PSP_PREMATURE | PSP_USETITLE;
		psp[p].hInstance   = ghModule;
		psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);
		psp[p].pszTitle    = ttls;
		psp[p].pfnDlgProc  = prcs[p];
		psp[p].lParam      = prms[p];
	}

	memset(&psh, 0,   sizeof(psh));
	psh.dwSize      = sizeof(psh);
	psh.dwFlags     = PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH;
	psh.hwndParent  = ghDlg;
	psh.hInstance   = ghModule;
	psh.pszCaption  = ttls;
	psh.nPages      = npgs;
	psh.ppsp        = psp;
	psh.pfnCallback = gpPropSheetProc;
	psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

	return PropertySheet(&psh) > 0;
}

// ----------------------------------------------------------------------------
bool pkgMake::PopupAddFont(pkgFnts& pfont, LPCTSTR title)
{
/*	DWORD   size  = sizeof(PROPSHEETPAGE);
	DWORD   flags = PSP_PREMATURE | PSP_USETITLE;
	tstring text  = main::LoadText(title);
	LPCTSTR ttls  = text.c_str();

	PROPSHEETPAGE psp[] =
	{
		size, flags, ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_FNT1), NULL,
		ttls, AddFnt1DlgProc, (LPARAM)&pfont, NULL, NULL, NULL, NULL, NULL,
	};

	PROPSHEETHEADER psh =
	{
		sizeof(PROPSHEETHEADER),
		PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH,
		ghDlg, ghModule, NULL, ttls, SIZEOF(psp), 0, psp, gpPropSheetProc, NULL, NULL
	};*/

	static uint    idds[] = { IDD_MAIN_ADD_FNT1 };
	static DLGPROC prcs[] = { AddFnt1DlgProc };
	static LPARAM  prms[] = { (LPARAM)&pfont };

	tstring         text   = main::LoadText(title);
	LPCTSTR         ttls   = text.c_str();
	const int       npgs   = (int)SIZEOF(idds);
	PROPSHEETPAGE   psp[npgs];
	PROPSHEETHEADER psh;

	for( int p = 0; p < npgs; p++ )
	{
		memset(&psp[p], 0,   sizeof(psp[0]));
		psp[p].dwSize      = sizeof(psp[0]);
		psp[p].dwFlags     = PSP_PREMATURE | PSP_USETITLE;
		psp[p].hInstance   = ghModule;
		psp[p].pszTemplate = MAKEINTRESOURCE(idds[p]);
		psp[p].pszTitle    = ttls;
		psp[p].pfnDlgProc  = prcs[p];
		psp[p].lParam      = prms[p];
	}

	memset(&psh, 0,   sizeof(psh));
	psh.dwSize      = sizeof(psh);
	psh.dwFlags     = PSH_PROPSHEETPAGE | PSH_USECALLBACK | PSH_WIZARD_LITE | PSH_WIZARDCONTEXTHELP | PSH_WIZARDHASFINISH;
	psh.hwndParent  = ghDlg;
	psh.hInstance   = ghModule;
	psh.pszCaption  = ttls;
	psh.nPages      = npgs;
	psh.ppsp        = psp;
	psh.pfnCallback = gpPropSheetProc;
	psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);
	psh.pszbmHeader = MAKEINTRESOURCE(IDB_WIZHEAD);

	return PropertySheet(&psh) > 0;
}

// ----------------------------------------------------------------------------
bool pkgMake::PopupSelApp(tstrings& exes)
{
	return DialogBoxParam(ghModule, MAKEINTRESOURCE(IDD_MAIN_ADD_APP3_1), ghDlg, AddAp31DlgProc, (LPARAM)&exes) == IDOK;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::NewPkg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_NEW;

			// set a "reasonable" length limit
			SendDlgItemMessage(hDlg, IDC_NAME, EM_SETLIMITTEXT, 32, 0);

			if( pData )
			{
				dlg::SetCtlTxt(hDlg, IDC_NAME, pData->name);
			}
		}
		break;

	case WM_COMMAND:
		{
			if( pData && LOWORD(wParam) == IDC_NAME )
			{
				switch( HIWORD(wParam) )
				{
				case EN_UPDATE:
				case EN_CHANGE:
					{
						HWND   hName = GetDlgItem(hDlg, LOWORD(wParam));
						if(   !hName ) break;

						tstring name = main::GetWndText(hName);

						if( HIWORD(wParam) == EN_UPDATE )
						{
							size_t  pos;
							tstring bads = _T("\\/:*?\"<>|");
							tstring nbef = name;

							while( (pos  = name.find_first_of(bads)) != tstring::npos )
								name.replace(pos, 1, _T(""));

							if( name != nbef )
							{
								DWORD beg, end;
								SendDlgItemMessage(hDlg, LOWORD(wParam), EM_GETSEL, (WPARAM)&beg, (LPARAM)&end);
								dlg::SetCtlTxt    (hDlg, LOWORD(wParam), name);
								SendDlgItemMessage(hDlg, LOWORD(wParam), EM_SETSEL, (WPARAM) beg-1, (LPARAM) end-1);
							}
						}
						else
							pData->name = name;
					}
					break;
				}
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
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_NEXT);
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::NewPkg2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData     = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam    =  IDI_NEW;

//			int cmdID =  pData && pData->appDataIsoCmd ? pData->appDataIsoCmd : IDC_STANDARD;
			int cmdID =  IDC_STANDARD;

			CheckDlgButton(hDlg, cmdID, BST_CHECKED);

			if( pData )
				pData->appDataIsoCmd = cmdID;
		}
		break;

	case WM_COMMAND:
		{
			if( pData && HIWORD(wParam) == BN_CLICKED )
				pData->appDataIsoCmd = LOWORD(wParam);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZNEXT:
				{
					int idd = 0;

					if( IsDlgButtonChecked(hDlg, IDC_DEFAULT)  == BST_CHECKED )
						idd = IDD_MAIN_NEW_PKG4;
					else
					if( IsDlgButtonChecked(hDlg, IDC_STANDARD) == BST_CHECKED )
					{
						idd = IDD_MAIN_NEW_PKG5;

						if( pData )
							pData->appDataIsoCmd = IDC_BASIC;
					}
					else
					if( IsDlgButtonChecked(hDlg, IDC_USERPROF) == BST_CHECKED )
						idd = IDD_MAIN_NEW_PKG4;
					else
					if( IsDlgButtonChecked(hDlg, IDC_ALLUSERS) == BST_CHECKED )
						idd = IDD_MAIN_NEW_PKG4;
					else
					if( IsDlgButtonChecked(hDlg, IDC_CDRIVE)   == BST_CHECKED )
						idd = IDD_MAIN_NEW_PKG4;

					if( idd )
					{
						if( pData )
							pData->prevPage = IDD_MAIN_NEW_PKG2;

						PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::NewPkg5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMIN, FALSE, 0);
			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMAX, FALSE, 4);
		}
		break;

	case WM_HSCROLL:
		{
			int level = SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_GETPOS, 0, 0);

			if( pData )
			{
				switch( level )
				{
				case 0:  pData->appDataIsoCmd = IDC_NONE;    pData->appDataIgnCmd = IDC_NONE;    break;
				case 1:  pData->appDataIsoCmd = IDC_BASIC;   pData->appDataIgnCmd = IDC_NONE;    break;
				case 2:  pData->appDataIsoCmd = IDC_BASIC;   pData->appDataIgnCmd = IDC_SANDBOX; break;
				case 3:  pData->appDataIsoCmd = IDC_SANDBOX; pData->appDataIgnCmd = IDC_NONE;    break;
				case 4:  pData->appDataIsoCmd = IDC_SANDBOX; pData->appDataIgnCmd = IDC_SANDBOX; break;
				default: pData->appDataIsoCmd = IDC_DEFAULT; pData->appDataIgnCmd = IDC_DEFAULT; break;
				}
			}

			tstring type  = _T("Unknown");
			tstring text  = main::LoadText(_T("The isolation level has not been specified yet."));
			tstring textd = main::LoadText(_T("Most changes are stored portably."));
			tstring text0 = main::LoadText(_T("No changes are stored portably."));
			tstring text1 = main::LoadText(_T("App Data, Program Files, System, and Windows changes are stored portably."));
			tstring text2 = main::LoadText(_T("Almost all changes are stored portably."));
			tstring text3 = main::LoadText(_T("All system folder's contents are visible."));
			tstring text4 = main::LoadText(_T("The Program Files system folder's contents are not visible."));

			switch( level )
			{
			case -1: type = _T("Default");    text = text  + _T(" ") + textd; break;
			case  0: type = _T("None");       text = text0 + _T(" ") + text3; break;
			case  1: type = _T("Basic");      text = text1 + _T(" ") + text3; break;
			case  2: type = _T("Basic Plus"); text = text1 + _T(" ") + text4; break;
			case  3: type = _T("Restricted"); text = text2 + _T(" ") + text3; break;
			case  4: type = _T("Sandbox");    text = text2 + _T(" ") + text4; break;
			}

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);

			type = main::LoadText(type);

			dlg::SetCtlTxt(hDlg, IDC_TYPE,  type);
			dlg::SetCtlTxt(hDlg, IDC_TEXT1, text);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);

					int isoID =  pData && pData->appDataIsoCmd ? pData->appDataIsoCmd : IDC_BASIC;
					int ignID =  pData && pData->appDataIgnCmd ? pData->appDataIgnCmd : IDC_NONE;
					int level = -1;

					if( pData )
					{
						pData->appDataIsoCmd = isoID;
						pData->appDataIgnCmd = ignID;
					}

					switch( pData->appDataIsoCmd )
					{
					case IDC_NONE:    level = 0; break;
					case IDC_BASIC:   level = 1; break;
					case IDC_SANDBOX: level = 3; break;
					}

					if( level >= 0 && pData->appDataIgnCmd == IDC_SANDBOX )
						level++;

					SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);
					SendMessage(hDlg, WM_HSCROLL, 0, 0);
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::NewPkg6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMIN, FALSE, 0);
			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETRANGEMAX, FALSE, 4);
		}
		break;

	case WM_HSCROLL:
		{
			int level = SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_GETPOS, 0, 0);

			if( pData )
			{
				switch( level )
				{
				case 0:  pData->usrDataIsoCmd = IDC_NONE;    pData->usrDataIgnCmd = IDC_NONE;    break;
				case 1:  pData->usrDataIsoCmd = IDC_BASIC;   pData->usrDataIgnCmd = IDC_NONE;    break;
				case 2:  pData->usrDataIsoCmd = IDC_BASIC;   pData->usrDataIgnCmd = IDC_SANDBOX; break;
				case 3:  pData->usrDataIsoCmd = IDC_SANDBOX; pData->usrDataIgnCmd = IDC_NONE;    break;
				case 4:  pData->usrDataIsoCmd = IDC_SANDBOX; pData->usrDataIgnCmd = IDC_SANDBOX; break;
				default: pData->usrDataIsoCmd = IDC_DEFAULT; pData->usrDataIgnCmd = IDC_DEFAULT; break;
				}
			}

			tstring type  = _T("Unknown");
			tstring text  = main::LoadText(_T("The isolation level has not been specified yet."));
			tstring textd = main::LoadText(_T("Most changes are stored portably."));
			tstring text0 = main::LoadText(_T("No changes are stored portably."));
			tstring text1 = main::LoadText(_T("Documents changes are stored portably."));
			tstring text2 = main::LoadText(_T("Almost all changes are stored portably."));
			tstring text3 = main::LoadText(_T("All system folder's contents are visible."));
			tstring text4 = main::LoadText(_T("The Documents system folder's contents are not visible."));

			switch( level )
			{
			case -1: type = _T("Default");    text = text  + _T(" ") + textd; break;
			case  0: type = _T("None");       text = text0 + _T(" ") + text3; break;
			case  1: type = _T("Basic");      text = text1 + _T(" ") + text3; break;
			case  2: type = _T("Basic Plus"); text = text1 + _T(" ") + text4; break;
			case  3: type = _T("Restricted"); text = text2 + _T(" ") + text3; break;
			case  4: type = _T("Sandbox");    text = text2 + _T(" ") + text4; break;
			}

			SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);

			type = main::LoadText(type);

			dlg::SetCtlTxt(hDlg, IDC_TYPE,  type);
			dlg::SetCtlTxt(hDlg, IDC_TEXT1, text);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);

					int isoID =  pData && pData->usrDataIsoCmd ? pData->usrDataIsoCmd : IDC_NONE;
					int ignID =  pData && pData->usrDataIgnCmd ? pData->usrDataIgnCmd : IDC_NONE;
					int level = -1;

					if( pData )
					{
						pData->usrDataIsoCmd = isoID;
						pData->usrDataIgnCmd = ignID;
					}

					switch( pData->usrDataIsoCmd )
					{
					case IDC_NONE:    level = 0; break;
					case IDC_BASIC:   level = 1; break;
					case IDC_SANDBOX: level = 3; break;
					}

					if( level >= 0 && pData->usrDataIgnCmd == IDC_SANDBOX )
						level++;

					SendDlgItemMessage(hDlg, IDC_LEVEL, TBM_SETPOS, TRUE, level);
					SendMessage(hDlg, WM_HSCROLL, 0, 0);
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
						pData->prevPage = IDD_MAIN_NEW_PKG6;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}
/*
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::NewPkg3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData     = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam    =  IDI_NEW;

			int cmdID =  pData && pData->usrDataIsoCmd ? pData->usrDataIsoCmd : IDC_NONE;

			CheckDlgButton(hDlg, cmdID, BST_CHECKED);

			if( pData )
				pData->usrDataIsoCmd = cmdID;
		}
		break;

	case WM_COMMAND:
		{
			if( pData && HIWORD(wParam) == BN_CLICKED )
				pData->usrDataIsoCmd = LOWORD(wParam);
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}*/

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::NewPkg4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgData* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgData*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_NEW;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
					if( !pData ) break;

					tstring text1    = _T("");
					tstring text2    = _T("");
					tstring text3    = _T("");
					tstring text4    = _T("");
					tstring prefx    = _T("o ");
					tstring unknown  = _T("Nothing specified");
					tstring name     =  pData->name.size() ? pData->name : unknown;
					tstring pkgLevel =  unknown;
					tstring appLevel =  unknown;
					tstring usrLevel =  unknown;
					tstring usrStore =  unknown;
					bool    appign   =  pData->appDataIgnCmd == IDC_SANDBOX;
					bool    usrign   =  pData->usrDataIgnCmd == IDC_SANDBOX;
					bool    standard =  pData->appDataIsoCmd == IDC_NONE  ||
										pData->appDataIsoCmd == IDC_BASIC ||
										pData->appDataIsoCmd == IDC_SANDBOX;

					if( standard )
					{
						pkgLevel = _T("Standard");

						switch( pData->appDataIsoCmd )
						{
						case IDC_NONE:    appLevel = appign ? _T("None")       : _T("None");       break;
						case IDC_BASIC:   appLevel = appign ? _T("Basic Plus") : _T("Basic");      break;
						case IDC_SANDBOX: appLevel = appign ? _T("Sandbox")    : _T("Restricted"); break;
						}

						switch( pData->usrDataIsoCmd )
						{
						case IDC_NONE:    usrLevel = usrign ? _T("None")       : _T("None");       break;
						case IDC_BASIC:   usrLevel = usrign ? _T("Basic Plus") : _T("Basic");      break;
						case IDC_SANDBOX: usrLevel = usrign ? _T("Sandbox")    : _T("Restricted"); break;
						}

						if( appLevel != unknown )
							appLevel  = _T("\"") + appLevel + _T("\"");

						if( usrLevel != unknown )
							usrLevel  = _T("\"") + usrLevel + _T("\"");

						text3 = appLevel + _T(" for its app isolation method");
						text4 = usrLevel + _T(" for its user data isolation method");
					}
					else
					{
						switch( pData->appDataIsoCmd )
						{
						case IDC_DEFAULT:  pkgLevel = _T("Default");            break;
						case IDC_USERPROF: pkgLevel = _T("User Profile");       break;
						case IDC_ALLUSERS: pkgLevel = _T("All Users Profiles"); break;
						case IDC_CDRIVE:   pkgLevel = _T("C Drive");            break;
						}

						switch( pData->appDataIsoCmd )
						{
						case IDC_DEFAULT:  text3 = _T("Non-system app data is stored portably"); break;
						case IDC_USERPROF: text3 = _T("Most app data is stored portably, regardless of type"); break;
						case IDC_ALLUSERS: text3 = _T("Most app data is stored portably, regardless of type or user"); break;
						case IDC_CDRIVE:   text3 = _T("All C: drive app data is stored portably"); break;
						}

						switch( pData->appDataIsoCmd )
						{
						case IDC_DEFAULT:  text4 = _T("Non-system user data is stored portably"); break;
						case IDC_USERPROF: text4 = _T("Most user data is stored portably, regardless of type"); break;
						case IDC_ALLUSERS: text4 = _T("Most user data is stored portably, regardless of type or user"); break;
						case IDC_CDRIVE:   text4 = _T("All C: drive user data is stored portably"); break;
						}
					}

					if( name != unknown )
						name  = _T("\"") + name  + _T("\"");

					if( pkgLevel != unknown )
						pkgLevel  = _T("\"") + pkgLevel  + _T("\"");

					text1 = prefx + name     + _T(" for its name");
					text2 = prefx + pkgLevel + _T(" for its package portability");
					text3 = prefx + text3;
					text4 = prefx + text4;

					dlg::SetCtlTxt(hDlg, IDC_TEXT1, text1);
					dlg::SetCtlTxt(hDlg, IDC_TEXT2, text2);
					dlg::SetCtlTxt(hDlg, IDC_TEXT3, text3);
					dlg::SetCtlTxt(hDlg, IDC_TEXT4, text4);
				}
				break;


			case PSN_WIZBACK:
				{
					if( pData )
					{
						PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, pData->prevPage);
						SetWindowLong(hDlg, DWL_MSGRESULT, -1);
						return TRUE;
					}
				}
				break;

			case PSN_WIZNEXT:
				{
					NewPkg(GetParent(pSHN->hdr.hwndFrom), false, pData->appDataIsoCmd, pData->appDataIgnCmd, pData->usrDataIsoCmd, pData->usrDataIgnCmd, false, pData->name.c_str());

					// reset so the wizard's parent doesn't try to recreate the new package

					if( pData )
					{
						pData->appDataIsoCmd =  0;
						pData->name          = _T("");
					}
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddBeg1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			wParam = IDI_INSTALL;
			CheckDlgButton(hDlg, IDC_ADD_APP, BST_CHECKED);
		}
		break;

	case WM_COMMAND:
		{
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_NEXT);
				}
				break;

			case PSN_WIZNEXT:
				{
					int idd = 0;

					if( IsDlgButtonChecked(hDlg, IDC_ADD_APP)  == BST_CHECKED )
						idd = IDD_MAIN_ADD_APP1;
					else
					if( IsDlgButtonChecked(hDlg, IDC_ADD_DATA) == BST_CHECKED )
						idd = IDD_MAIN_ADD_DAT1;
					else
					if( IsDlgButtonChecked(hDlg, IDC_ADD_FONT) == BST_CHECKED )
						idd = IDD_MAIN_ADD_FNT1;

					if( idd )
						PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;

			UINT cmdID = pData && pData->type ? pData->type : IDC_INSTALL;

			CheckDlgButton(hDlg, cmdID, BST_CHECKED);

			if( pData )
				pData->type = cmdID;
		}
		break;

	case WM_COMMAND:
		{
			if( pData && HIWORD(wParam) == BN_CLICKED )
			{
				if( LOWORD(wParam) != pData->type )
					pData->path = _T(""); // clear app path if app type is changed

				pData->type = LOWORD(wParam);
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
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						int idd = 0;

						switch( pData->type )
						{
						case IDC_INSTALL:   idd = IDD_MAIN_ADD_APP2; break;
						case IDC_IMPORT:    idd = IDD_MAIN_ADD_APP9; break;
						case IDC_LAUNCHPKG: idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHSYS: idd = IDD_MAIN_ADD_APP4; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				bool    iszip, ismsi;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetAppInstall(hDlg, path, iszip, ismsi) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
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
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					// nothing to do since the page indexed previous to this one is the
					// one that needs to be this page's "Back" page
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							tstring ext   =  string::split(pData->path, false, false, false, true);
							bool    iszip = _tcsicmp(ext.c_str(), _T(".zip")) == 0;

							if( iszip )
							{
								if( ExtractZip(pSHN->hdr.hwndFrom, pData->path) )
								{
									pData->path = _T("");
									PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP6);
								}
							}
							else
							{
								HWND hMain = GetParent(pSHN->hdr.hwndFrom);

								tstring                                                 lpath;
								if( AddLauncher(hMain, pData->path, true, false, false, lpath) )
								{
									pData->path = _T("");
									SelApp(hMain, lpath);
									PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
								}
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp9DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( pData && HIWORD(wParam) == BN_CLICKED )
			{
				if( LOWORD(wParam) != pData->type )
					pData->path = _T(""); // clear app path if app type is changed

				pData->type = LOWORD(wParam);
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
					UINT cmdID = pData && pData->type == IDC_IMPORT_DIR ? pData->type : IDC_IMPORT_APP;

					CheckDlgButton(hDlg, cmdID, BST_CHECKED);

					if( pData )
						pData->type = cmdID;

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZBACK:
				{
					if( pData )
						pData->type = IDC_IMPORT;

					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						int idd = 0;

						switch( pData->type )
						{
						case IDC_IMPORT_APP: idd = IDD_MAIN_ADD_APP7; break;
						case IDC_IMPORT_DIR: idd = IDD_MAIN_ADD_APP8; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp7DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetAppOutPkg(hDlg, path) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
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
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP9);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							HWND hMain = GetParent(pSHN->hdr.hwndFrom);

							if( AddApp(hMain, IDC_IMPORT_APP, pData->path.c_str()) )
							{
								pData->path = _T("");
								PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp8DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetDirOutPkg(hDlg, path) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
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
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP9);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							HWND hMain = GetParent(pSHN->hdr.hwndFrom);

							if( AddApp(hMain, IDC_IMPORT_DIR, pData->path.c_str()) )
							{
								pData->path = _T("");
								PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetAppInPkg(hDlg, path) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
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
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							HWND hMain = GetParent(pSHN->hdr.hwndFrom);

							tstring                                                 lpath;
							if( AddLauncher(hMain, pData->path, false, true, false, lpath) )
							{
								pData->path = _T("");
								SelApp(hMain, lpath);
								PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddAp31DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static tstrings* pExes = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			HWND     hList =   GetDlgItem(hDlg, IDC_LIST);
			tstring  lvc1n =   main::LoadText(_T("Name"));
			tstring  lvc2n =   main::LoadText(_T("Type"));
			tstring  lvc3n =   main::LoadText(_T("Root Folder"));
			tstring  lvc4n =   main::LoadText(_T("App Folder"));
			LVCOLUMN lvc1  = { LVCF_TEXT | LVCF_WIDTH, 0, 100, (LPTSTR)lvc1n.c_str(), 0, 0, 0, 0 };
			LVCOLUMN lvc2  = { LVCF_TEXT | LVCF_WIDTH, 0, 100, (LPTSTR)lvc2n.c_str(), 0, 0, 0, 0 };
			LVCOLUMN lvc3  = { LVCF_TEXT | LVCF_WIDTH, 0, 100, (LPTSTR)lvc3n.c_str(), 0, 0, 0, 0 };
			LVCOLUMN lvc4  = { LVCF_TEXT | LVCF_WIDTH, 0, 100, (LPTSTR)lvc4n.c_str(), 0, 0, 0, 0 };

			pExes = (tstrings*)lParam;

			if( pExes && pExes->size() )
			{
				SHFILEINFO sfi;
				UINT       color = main::IsXPPlus() ? ILC_COLOR32 : ILC_COLOR24;
				HIMAGELIST hIL   = ImageList_Create(16, 16, color | ILC_MASK, 0, 1);
				HIMAGELIST hILo  = ListView_SetImageList(hList, hIL, LVSIL_SMALL);
				if(        hILo )  ImageList_Destroy(hILo);

				ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT);
				ListView_InsertColumn(hList, 0, &lvc1);
				ListView_InsertColumn(hList, 1, &lvc2);
				ListView_InsertColumn(hList, 2, &lvc3);
				ListView_InsertColumn(hList, 3, &lvc4);

				shell::StartLinks();

				int     ico;
				HICON   hIcon;
				tstring pth, dir, fnm, ext, exe, jpe;

				for( size_t e = 0; e < pExes->size(); e++ )
				{
					ico   = -1;
					hIcon =  NULL;
					pth   =  pExes->at(e);
//					dir   =  string::split(pth, true,  true,  false, false);
					dir   =  string::split(pth, false, true,  false, false);
					fnm   =  string::split(pth, false, false, true,  false);
					ext   =  string::split(pth, false, false, false, true);

					if( _tcsicmp(ext.c_str(), _T(".bat")) == 0 )
					{
						SHGetFileInfo(pth.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON);
						ext   = main::LoadText(_T("Batch Script"));
						hIcon = sfi.hIcon;
					}
					else
					if( _tcsicmp(ext.c_str(), _T(".cmd")) == 0 )
					{
						SHGetFileInfo(pth.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON);
						ext   = main::LoadText(_T("Command Script"));
						hIcon = sfi.hIcon;
					}
					else
					if( _tcsicmp(ext.c_str(), _T(".exe")) == 0 )
					{
						if( !path::IsApp(pth) ) continue;

						SHGetFileInfo(pth.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON);
						ext   = main::LoadText(_T("App"));
						hIcon = sfi.hIcon;
					}
					else
					if( _tcsicmp(ext.c_str(), _T(".lnk")) == 0 )
					{
						shell::GetLinkInfo(pth, &exe);

						int spn =   shell::GetSpecialFolder(exe, exe);
						if( spn == -1 ) continue;

						jpe = main::GetJPESpecialFolder(spn);
						exe = gRuntime.wrkpath + _T("\\JPE\\") + jpe + exe;

						if( !path::IsApp(exe) ) continue;

						SHGetFileInfo(exe.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON);
						ext   = main::LoadText(_T("Shortcut"));
						hIcon = sfi.hIcon;

						pExes->at(e) = exe;
					}
					else
					if( _tcsicmp(ext.c_str(), _T(".scr")) == 0 )
					{
						if( !path::IsApp(pth) ) continue;

						SHGetFileInfo(pth.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_SMALLICON);
						ext   = main::LoadText(_T("Screensaver"));
						hIcon = sfi.hIcon;
					}
					else
						continue;

					if( hIcon   ==  NULL )
						hIcon   =   LoadIcon(NULL, IDI_APPLICATION);

					ico         =   ImageList_AddIcon(hIL, hIcon);
					tstring loc =   main::GetJPESpecialFolderSyst(pth);
					LVITEM  lvi = { LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM, e, 0, 0, 0, (LPTSTR)fnm.c_str(), 0, ico, e, 0, 0, 0, 0 };
					int     idx =   ListView_InsertItem(hList, &lvi);

					DestroyIcon(hIcon);

					size_t sp, dl  =   dir.size() - 1;
					if( dir.at(dl) == _T('\\') )
						dir.resize(dl);
					if( (sp = dir.find_last_of(_T('\\'))) != tstring::npos && sp < dl-1 )
						dir = dir.substr(sp+1);

					ListView_SetItemText(hList, idx, 1, (LPTSTR)ext.c_str());
					ListView_SetItemText(hList, idx, 2, (LPTSTR)loc.c_str());
					ListView_SetItemText(hList, idx, 3, (LPTSTR)dir.c_str());
				}

				shell::StopLinks();

				ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE);
				ListView_SetColumnWidth(hList, 1, LVSCW_AUTOSIZE);
				ListView_SetColumnWidth(hList, 2, LVSCW_AUTOSIZE);
				ListView_SetColumnWidth(hList, 3, LVSCW_AUTOSIZE_USEHEADER);
			}
			else
			{
			}
		}
		break;

	case WM_COMMAND:
		{
			if( pExes )
			{
				tstring path;

				if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK )
				{
					HWND hList =  GetDlgItem(hDlg, IDC_LIST);
					int  item  =  ListView_GetNextItem(hList, (WPARAM)-1, LVNI_ALL | LVNI_SELECTED);
					if(  item != -1 )
					{
						LVITEM lvi = { LVIF_PARAM, item, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

						if( ListView_GetItem(hList, &lvi) )
						{
							size_t launcher = lvi.lParam & ~LVFF_FANCY_MASK;
							path   =   pExes->at(launcher);
						}
					}
				}

				pExes->clear();

				if( path.size() )
					pExes->push_back(path);
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;
			if(    !pNMH || pNMH->idFrom != IDC_LIST ) break;
			if(     pNMH->code != LVN_ITEMACTIVATE && pNMH->code != LVN_ITEMCHANGED ) break;

			bool okay = ListView_GetSelectedCount(pNMH->hwndFrom) > 0;
			HWND hOK  = GetDlgItem(hDlg, IDOK);

			EnableWindow(hOK, okay);

			if( okay && pNMH->code == LVN_ITEMACTIVATE )
				PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), (LPARAM)hOK);
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp4DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstring path;
				DWORD   flags  =  PSWIZB_BACK;

				if( GetAppOutPkg(hDlg, path) )
				{
					if( pData )
						pData->path = path;

					SetDlgItemPath(hDlg, IDC_PATH, path.c_str());
					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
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
					DWORD   flags =  PSWIZB_BACK;
					LPCTSTR path  = _T("?");

					if( pData && pData->path.size() )
					{
						if( path::IsApp(path = pData->path.c_str()) )
							flags  |= PSWIZB_NEXT;
					}

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
					dlg::SetCtlTxt(hDlg, IDC_PATH, path);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						if( pData->path.size() && pData->path != _T("?") )
						{
							HWND hMain = GetParent(pSHN->hdr.hwndFrom);

							tstring                                                  lpath;
							if( AddLauncher(hMain, pData->path, false, false, false, lpath) )
							{
								pData->path = _T("");
								SelApp(hMain, lpath);
								PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_APP5);
							}
						}
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp5DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);

					if( pData )
					{
						bool install = pData->type == IDC_INSTALL;

						ShowWindow(GetDlgItem(hDlg, IDC_INSTALL_NOTE), install ? SW_SHOW : SW_HIDE);

						if( install )
						{
							dlg::SetCtlTxt(hDlg, IDC_PATH1, _T("Program Files"));
							dlg::SetCtlTxt(hDlg, IDC_PATH2, _T(""));
							dlg::SetCtlTxt(hDlg, IDC_PATH3, _T(""));
						}
						else
						{
							dlg::SetCtlTxt(hDlg, IDC_PATH1, _T(""));
							dlg::SetCtlTxt(hDlg, IDC_PATH2, _T(""));
							dlg::SetCtlTxt(hDlg, IDC_PATH3, _T(""));
						}
					}
				}
				break;

			case PSN_WIZBACK:
				{
					if( pData )
					{
						int idd = 0;

						switch( pData->type )
						{
						case IDC_INSTALL:   idd = IDD_MAIN_ADD_APP2; break;
						case IDC_IMPORT:    idd = IDD_MAIN_ADD_APP9; break;
						case IDC_LAUNCHPKG: idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHSYS: idd = IDD_MAIN_ADD_APP4; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					HWND hMain =  GetParent(pSHN->hdr.hwndFrom);
					if( !hMain )  break;

					HWND hApps =  GetDlgItem(hMain, IDC_APPS);
					int  item  =  ListView_GetNextItem(hApps, (WPARAM)-1, LVNI_SELECTED);
					if(  item != -1 )
						 RunApp(hMain, hDlg, item, _T(""));
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddApp6DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgApp* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgApp*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam =  IDI_INSTALL;
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZBACK:
				{
					if( pData )
					{
						int idd = 0;

						switch( pData->type )
						{
						case IDC_INSTALL:   idd = IDD_MAIN_ADD_APP2; break;
						case IDC_IMPORT:    idd = IDD_MAIN_ADD_APP9; break;
						case IDC_LAUNCHPKG: idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHSYS: idd = IDD_MAIN_ADD_APP4; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData )
					{
						int idd = 0;

						if( pData && pData->type == IDC_INSTALL )
							pData->type = IDC_LAUNCHPKG; // switch to in-pkg launchers

						switch( pData->type )
						{
						case IDC_INSTALL:   idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHPKG: idd = IDD_MAIN_ADD_APP3; break;
						case IDC_LAUNCHSYS: idd = IDD_MAIN_ADD_APP4; break;
						}

						if( idd )
							PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);
					}

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddDat1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			wParam = IDI_INSTALL;
			CheckDlgButton(hDlg, IDC_IMPORT_DATA, BST_CHECKED);
		}
		break;

	case WM_COMMAND:
		{
		}
		break;

	case WM_NOTIFY:
		{
			LPPSHNOTIFY pSHN = (LPPSHNOTIFY)lParam;

			switch( pSHN->hdr.code )
			{
			case PSN_SETACTIVE:
				{
					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, PSWIZB_BACK | PSWIZB_NEXT);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					int idd = 0;

					if( IsDlgButtonChecked(hDlg, IDC_IMPORT_DATA)    == BST_CHECKED )
						idd = IDD_MAIN_ADD_DAT2;
					else
					if( IsDlgButtonChecked(hDlg, IDC_IMPORT_DATADIR) == BST_CHECKED )
						idd = IDD_MAIN_ADD_DAT3;

					if( idd )
						PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, idd);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddDat2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgDocs* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgDocs*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam = IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstrings paths;
				DWORD    flags  = PSWIZB_BACK;

				if( GetDocs(hDlg, paths) )
				{
					for( size_t p = 0; p < paths.size(); p++ )
					{
						if( SendDlgItemMessage(hDlg, IDC_PATHS, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)paths[p].c_str()) == LB_ERR )
						{
							SendDlgItemMessage(hDlg, IDC_PATHS, LB_ADDSTRING,        0,         (LPARAM)paths[p].c_str());

							if( pData )
								pData->paths.push_back(paths[p]);
						}
					}

					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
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
					int   nlist = SendDlgItemMessage(hDlg, IDC_PATHS, LB_GETCOUNT, 0, 0);
					bool  okay  = nlist != LB_ERR && nlist > 0;
					DWORD flags = PSWIZB_BACK | (okay ? PSWIZB_NEXT : 0);

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_DAT1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData && pData->paths.size() )
					{
						AddDocs(GetParent(pSHN->hdr.hwndFrom), pData->paths);
						SendDlgItemMessage(hDlg, IDC_PATHS, LB_RESETCONTENT, 0, 0);
						pData->paths.clear();
					}

					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddDat3DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgDocs* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgDocs*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam = IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstrings paths;
				DWORD    flags  = PSWIZB_BACK;

				if( GetDocDirs(hDlg, paths) )
				{
					for( size_t p = 0; p < paths.size(); p++ )
					{
						if( SendDlgItemMessage(hDlg, IDC_PATHS, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)paths[p].c_str()) == LB_ERR )
						{
							SendDlgItemMessage(hDlg, IDC_PATHS, LB_ADDSTRING,        0,         (LPARAM)paths[p].c_str());

							if( pData )
								pData->paths.push_back(paths[p]);
						}
					}

					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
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
					int   nlist = SendDlgItemMessage(hDlg, IDC_PATHS, LB_GETCOUNT, 0, 0);
					bool  okay  = nlist != LB_ERR && nlist > 0;
					DWORD flags = PSWIZB_BACK | (okay ? PSWIZB_NEXT : 0);

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD_DAT1);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData && pData->paths.size() )
					{
						AddDocDirs(GetParent(pSHN->hdr.hwndFrom), pData->paths);
						SendDlgItemMessage(hDlg, IDC_PATHS, LB_RESETCONTENT, 0, 0);
						pData->paths.clear();
					}

					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK pkgMake::AddFnt1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static pkgFnts* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			pData  = (pkgFnts*)(((PROPSHEETPAGE*)lParam)->lParam);
			wParam = IDI_INSTALL;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_BROWSE )
			{
				tstrings paths;
				DWORD    flags  = PSWIZB_BACK;

				if( GetFonts(hDlg, paths) )
				{
					for( size_t p = 0; p < paths.size(); p++ )
					{
						if( SendDlgItemMessage(hDlg, IDC_PATHS, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)paths[p].c_str()) == LB_ERR )
						{
							SendDlgItemMessage(hDlg, IDC_PATHS, LB_ADDSTRING,        0,         (LPARAM)paths[p].c_str());

							if( pData )
								pData->paths.push_back(paths[p]);
						}
					}

					flags |= PSWIZB_NEXT;
				}

				PropSheet_SetWizButtons(GetParent(hDlg), flags);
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
					int   nlist = SendDlgItemMessage(hDlg, IDC_PATHS, LB_GETCOUNT, 0, 0);
					bool  okay  = nlist != LB_ERR && nlist > 0;
					DWORD flags = PSWIZB_BACK | (okay ? PSWIZB_NEXT : 0);

					PropSheet_SetWizButtons(pSHN->hdr.hwndFrom, flags);
				}
				break;

			case PSN_WIZBACK:
				{
					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);
					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;

			case PSN_WIZNEXT:
				{
					if( pData && pData->paths.size() )
					{
						AddFonts(GetParent(pSHN->hdr.hwndFrom), pData->paths);
						SendDlgItemMessage(hDlg, IDC_PATHS, LB_RESETCONTENT, 0, 0);
						pData->paths.clear();
					}

					PropSheet_SetCurSelByID(pSHN->hdr.hwndFrom, IDD_MAIN_ADD);

					SetWindowLong(hDlg, DWL_MSGRESULT, -1);
					return TRUE;
				}
				break;
			}
		}
		break;
	}

	return gpWizardDlgProc ? gpWizardDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

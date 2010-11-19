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
#include "persDlg.h"
#include "resource.h"
#include "help.h"
#include "main.h"
#include "path.h"

struct persParms
{
	LPARAM lParam;
};

BOOL CALLBACK Per1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK Per2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK PersDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND hCats[2];

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			HMODULE hMod   =   GetModuleHandle(NULL);
			HWND    hChild =   GetDlgItem(hDlg, IDC_CHILD);
			UINT    cats[] = { IDS_PERSONL1, IDS_PERSONL2 };
			UINT    dlgs[] = { IDD_PERSONL1, IDD_PERSONL2 };
			DLGPROC prcs[] = { Per1DlgProc,  Per2DlgProc  };
			int     curc   =   0;

			persParms parms[] =
			{
				0,
				0,
			};

			for( int c = 0; c < SIZEOF(hCats); c++ )
			{
				parms[c].lParam = (LPARAM)hChild;
				SendDlgItemMessage(hDlg, IDC_CATEGORY, CB_ADDSTRING, 0, (LPARAM)main::LoadText(cats[c]).c_str());
				hCats[c] = CreateDialogParam(hMod, MAKEINTRESOURCE(dlgs[c]), hDlg, prcs[c], c ? (LPARAM)&parms[c] : (LPARAM)hChild);
			}

			SendDlgItemMessage(hDlg, IDC_CATEGORY, CB_SELECTSTRING, -1, (LPARAM)main::LoadText(cats[curc]).c_str());

			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			ShowWindow(hCats[curc], SW_SHOWNORMAL);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case CBN_SELCHANGE:
				{
					switch( ctlID )
					{
					case IDC_CATEGORY:
						{
							int i  = SendDlgItemMessage(hDlg, ctlID, CB_GETCURSEL, 0, 0);
							if( i == CB_ERR ) break;

							ShowWindow(hCats[i], SW_SHOWNORMAL);

							for( int c = 0; c < SIZEOF(hCats); c++ )
							{
								if( c != i )
									ShowWindow(hCats[c], SW_HIDE);
							}
						}
						break;
					}
				}
				break;

			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDOK:
					case IDCANCEL:
						{
							for( int c = 0; c < SIZEOF(hCats); c++ )
							{
								SendMessage(hCats[c], uMsg, wParam, lParam);
							}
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
BOOL CALLBACK Per1DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static COLORREF color1,  color2;
	static HBRUSH   hBrush1, hBrush2;
	static COLORREF colors[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			CheckDlgButton(hDlg, IDC_MODE0,      gProps.identMode == 0 ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MODE1,      gProps.identMode == 1 ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MODE2,      gProps.identMode == 2 ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MODE3,      gProps.identMode == 3 ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_USEICON,    gProps.useIcon        ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MODFRAME,   gProps.modFrame       ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_FLASHDISCO, gProps.flashDisco     ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_ICONDISCO,  gProps.iconDisco      ? BST_CHECKED : BST_UNCHECKED);

			color1  = gProps.innerColor;
			color2  = gProps.outerColor;
			hBrush1 = CreateSolidBrush(color1);
			hBrush2 = CreateSolidBrush(color2);
		}
		break;

	case WM_HELP:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			UINT ctlID = LOWORD(wParam);
			UINT msgID = HIWORD(wParam);
			HWND hCtl  = (HWND) lParam;

			switch( msgID )
			{
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDCANCEL:
					case IDOK:
						{
							DeleteObject(hBrush1);
							DeleteObject(hBrush2);
							hBrush1 = NULL;
							hBrush2 = NULL;

							gProps.identMode  = IsDlgButtonChecked(hDlg, IDC_MODE0)      == BST_CHECKED ? 0 : gProps.identMode;
							gProps.identMode  = IsDlgButtonChecked(hDlg, IDC_MODE1)      == BST_CHECKED ? 1 : gProps.identMode;
							gProps.identMode  = IsDlgButtonChecked(hDlg, IDC_MODE2)      == BST_CHECKED ? 2 : gProps.identMode;
							gProps.identMode  = IsDlgButtonChecked(hDlg, IDC_MODE3)      == BST_CHECKED ? 3 : gProps.identMode;
							gProps.useIcon    = IsDlgButtonChecked(hDlg, IDC_USEICON)    == BST_CHECKED;
							gProps.modFrame   = IsDlgButtonChecked(hDlg, IDC_MODFRAME)   == BST_CHECKED;
							gProps.flashDisco = IsDlgButtonChecked(hDlg, IDC_FLASHDISCO) == BST_CHECKED;
							gProps.iconDisco  = IsDlgButtonChecked(hDlg, IDC_ICONDISCO)  == BST_CHECKED;
							gProps.innerColor = color1;
							gProps.outerColor = color2;
						}
						break;

					case IDC_SELINNER:
					case IDC_SELOUTER:
						{
							bool     chgcol1 =   ctlID   == IDC_SELINNER;
							COLORREF color   =   chgcol1 ?  color1 : color2;
							CHOOSECOLOR cc   = { sizeof(cc), hDlg, NULL, color, colors, CC_ANYCOLOR | CC_FULLOPEN | CC_RGBINIT, 0, NULL, NULL };

							if( ChooseColor(&cc) )
							{
								if( chgcol1 )
								{
									DeleteObject(hBrush1);
									color1  = cc.rgbResult;
									hBrush1 = CreateSolidBrush(color1);
									InvalidateRect(GetDlgItem(hDlg, IDC_INNERCOL), NULL, TRUE);
								}
								else
								{
									DeleteObject(hBrush2);
									color2  = cc.rgbResult;
									hBrush2 = CreateSolidBrush(color2);
									InvalidateRect(GetDlgItem(hDlg, IDC_OUTERCOL), NULL, TRUE);
								}
							}
						}
						break;
					}
				}
				break;
			}
		}
		break;

	case WM_CTLCOLORSTATIC:
		{
			COLORREF color [] = { color1,       color2       };
			HBRUSH   hBrush[] = { hBrush1,      hBrush2      };
			UINT     id    [] = { IDC_INNERCOL, IDC_OUTERCOL };

			for( int i = 0; i < SIZEOF(id); i++ )
			{
				if( (HWND)lParam == GetDlgItem(hDlg, id[i]) )
				{
					SetTextColor((HDC)wParam, color[i]);
					SetBkColor  ((HDC)wParam, color[i]);
					return (BOOL)hBrush[i];
				}
			}
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK Per2DlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			ret = ChldDlgProc(hDlg, uMsg, wParam, lParam);

			CheckDlgButton(hDlg, IDC_MODE0, gProps.regTokens == 0 ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MODE1, gProps.regTokens == 1 ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MODE2, gProps.regTokens == 2 ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hDlg, IDC_MODE3, gProps.regTokens == 3 ? BST_CHECKED : BST_UNCHECKED);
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
			case BN_CLICKED:
				{
					switch( ctlID )
					{
					case IDCANCEL:
					case IDOK:
						{
							gProps.regTokens = IsDlgButtonChecked(hDlg, IDC_MODE0) == BST_CHECKED ? 0 : gProps.regTokens;
							gProps.regTokens = IsDlgButtonChecked(hDlg, IDC_MODE1) == BST_CHECKED ? 1 : gProps.regTokens;
							gProps.regTokens = IsDlgButtonChecked(hDlg, IDC_MODE2) == BST_CHECKED ? 2 : gProps.regTokens;
							gProps.regTokens = IsDlgButtonChecked(hDlg, IDC_MODE3) == BST_CHECKED ? 3 : gProps.regTokens;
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

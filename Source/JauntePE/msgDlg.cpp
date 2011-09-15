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
#include "msgDlg.h"
#include "resource.h"
#include "support.h"
#include "dialog.h"
#include "help.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace msgDlg
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK MsgBoxProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

tstring gText;
tstring gCaption;
UINT    gType;
tstring gCheck;
bool*   gChecked;
HBRUSH  gDlgBrush;
HBRUSH  gFrmBrush;

struct msgBtns
{
	UINT    id;
	HWND    hCtl;
	UINT    type;
	LPCTSTR text;
};

}; // msgDlg

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int msgDlg::Show(HWND hWnd, ctstring& text, ctstring& caption, UINT type, HFONT hFont, ctstring* check, bool* checked)
{
	return Show(hWnd, text.c_str(), caption.c_str(), type, hFont, check ? check->c_str() : NULL, checked);
}

// ----------------------------------------------------------------------------
int msgDlg::Show(HWND hWnd, LPCTSTR text, LPCTSTR caption, UINT type, HFONT hFont, LPCTSTR check, bool* checked)
{
//	return MessageBox(hWnd, text, caption, type);

	gText     =  text;
	gCaption  =  caption;
	gType     =  type;
	gCheck    =  check ? check : _T("");
	gChecked  =  checked;
	gDlgBrush =  CreateSolidBrush(RGB(255, 255, 255));
	gFrmBrush =  CreateSolidBrush(RGB(240, 240, 240));

//	int ret   =  DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_MSGBOX), hWnd, MsgBoxProc, 0);
	int ret   =  dlg::CreateModal(GetModuleHandle(NULL), hWnd, IDD_MSGBOX, MsgBoxProc, 0, hFont);

	DeleteObject(gDlgBrush);
	DeleteObject(gFrmBrush);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK msgDlg::MsgBoxProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			SetWindowText (hDlg, gCaption.c_str());
			SetDlgItemText(hDlg, IDC_MSGTXT, gText.c_str());

			{
				RECT    oldr, newr,  newf;
				HWND    hCtl    =  GetDlgItem(hDlg, IDC_MSGTXT);
				HDC     hDC     =  GetDC(hCtl);
				HFONT   hFont   = (HFONT)SendMessage(hCtl, WM_GETFONT, 0, 0);
				HGDIOBJ hDCFont =  SelectObject(hDC, hFont);

				GetClientRect(hCtl, &oldr);
				GetClientRect(hCtl, &newr);

				DrawText(hDC, gText.c_str(), -1, &newr, DT_CALCRECT | DT_LEFT | DT_NOPREFIX | DT_TOP | DT_WORDBREAK);

				SelectObject(hDC, hFont);
				ReleaseDC(hCtl, hDC);

				int diffh = newr.bottom - oldr.bottom;

				SetWindowPos(hCtl, NULL, 0, 0, oldr.right, newr.bottom, SWP_NOMOVE | SWP_NOZORDER);

				if( (gType & MB_SETFOREGROUND) == MB_SETFOREGROUND )
					SetForegroundWindow(hDlg);

				static UINT ctls[] = { IDC_DONTSHOW, IDC_BUTTON1, IDC_BUTTON2, IDC_BUTTON3, IDC_BUTTON4 };

				for( size_t c = 0; c < SIZEOF(ctls); c++ )
				{
					hCtl = GetDlgItem(hDlg, ctls[c]);
					GetWindowRect(hCtl, &newr);
					MapWindowPoints(NULL, hDlg, (POINT*)&newr, 2);
					SetWindowPos (hCtl, NULL, newr.left, newr.top+diffh, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

					if( ctls[c] == IDC_BUTTON1 )
						newf.top = newr.top + diffh - 12;
				}

				GetWindowRect(hDlg, &newr);
				SetWindowPos (hDlg, NULL, newr.left, newr.top-diffh/2, newr.right-newr.left, newr.bottom-newr.top+diffh, SWP_NOZORDER);

				hCtl = GetDlgItem(hDlg, IDC_MSGFRAME);
				newf.left   = 0;
				newf.right  = newr.right  - newr.left + 8;
				newf.bottom = newr.bottom - newr.top  + 8;
				SetWindowPos (hCtl, NULL, newf.left, newf.top, newf.right-newf.left, newf.bottom-newf.top, SWP_NOZORDER);
			}

			{
				HMENU hMenu = GetSystemMenu(hDlg, FALSE);
				SetMenuDefaultItem(hMenu, SC_MOVE,  MF_BYCOMMAND);
				DeleteMenu        (hMenu, SC_CLOSE, MF_BYCOMMAND);
			}

			{
				LPCTSTR i  = IDI_INFORMATION;
				if( (gType & MB_ICONHAND)        == MB_ICONHAND )        i = IDI_HAND;
				if( (gType & MB_ICONQUESTION)    == MB_ICONQUESTION )    i = IDI_QUESTION;
				if( (gType & MB_ICONEXCLAMATION) == MB_ICONEXCLAMATION ) i = IDI_EXCLAMATION;
				if( (gType & MB_ICONASTERISK)    == MB_ICONASTERISK )    i = IDI_ASTERISK;

				SendMessage(GetDlgItem(hDlg, IDC_MSGICON), STM_SETICON, (WPARAM)LoadIcon(NULL, i), 0);
			}

			if( gCheck.size() )
				SetDlgItemText(hDlg, IDC_DONTSHOW, gCheck.c_str());

			if( gChecked )
				CheckDlgButton(hDlg, IDC_DONTSHOW, *gChecked ? BST_CHECKED : BST_UNCHECKED);

			UINT    uBtns[] = { IDC_BUTTON1, IDC_BUTTON2, IDC_BUTTON3, IDC_BUTTON4 };
			int     numb    =   0;
			msgBtns btns [] =
			{
				IDABORT,  NULL, MB_ABORTRETRYIGNORE, _T("&Abort"),
				IDRETRY,  NULL, MB_ABORTRETRYIGNORE, _T("&Retry"),
				IDIGNORE, NULL, MB_ABORTRETRYIGNORE, _T("&Ignore"),
				IDOK,     NULL, MB_OK,               _T("OK"),
				IDOK,     NULL, MB_OKCANCEL,         _T("OK"),
				IDCANCEL, NULL, MB_OKCANCEL,         _T("Cancel"),
				IDCANCEL, NULL, MB_RETRYCANCEL,      _T("Cancel"),
				IDCANCEL, NULL, MB_YESNOCANCEL,      _T("Cancel"),
				IDYES,    NULL, MB_YESNO,            _T("&Yes"),
				IDYES,    NULL, MB_YESNOCANCEL,      _T("&Yes"),
				IDNO,     NULL, MB_YESNO,            _T("&No"),
				IDNO,     NULL, MB_YESNOCANCEL,      _T("&No")
			};

			size_t  b;
			tstring text;

			for( b = 0; b < SIZEOF(btns); b++ )
			{
				if( (gType &0xF) == btns[b].type )
					btns[b].hCtl =  GetDlgItem(hDlg, uBtns[numb++]);
			}

			b =  0;
			if( (gType & MB_DEFBUTTON2) == MB_DEFBUTTON2 ) b = 1;
			if( (gType & MB_DEFBUTTON3) == MB_DEFBUTTON3 ) b = 2;
			if( (gType & MB_DEFBUTTON4) == MB_DEFBUTTON4 ) b = 3;

			for( size_t c = 0; c < SIZEOF(btns); c++ )
			{
				if( btns[c].hCtl )
				{
					text = main::LoadText(btns[c].text);
					SetWindowText(btns[c].hCtl, text.c_str());
					SetWindowLong(btns[c].hCtl, GWL_ID, btns[c].id);
					EnableWindow (btns[c].hCtl, TRUE);
					ShowWindow   (btns[c].hCtl, SW_SHOW);

					if( !b )
					{
						SetWindowLong(btns[c].hCtl, GWL_STYLE,
						GetWindowLong(btns[c].hCtl, GWL_STYLE) | BS_DEFPUSHBUTTON);
						SetFocus(btns[c].hCtl);
					}

					b--;
				}
			}
		}
		break;

	case WM_CTLCOLORDLG:
		{
			ret = (BOOL)gDlgBrush;
		}
		break;

	case WM_CTLCOLORSTATIC:
		{
			HDC          hDC   = (HDC) wParam;
			HWND         hCtrl = (HWND)lParam;
			uint         ctlID =  GetDlgCtrlID(hCtrl);
			ret = (BOOL)(ctlID == IDC_MSGFRAME ? gFrmBrush : gDlgBrush);

			SetTextColor(hDC, RGB(0, 0, 0));
			SetBkMode   (hDC, TRANSPARENT);
		}
		break;

	case WM_HELP:
		{
			ret = help::GetHelp(hDlg, uMsg, wParam, lParam);
		}
		break;

	case WM_COMMAND:
		{
			switch( HIWORD(wParam) )
			{
			case BN_CLICKED:
				{
					if( LOWORD(wParam) != IDC_DONTSHOW )
					{
						if(  gChecked )
							*gChecked   = IsDlgButtonChecked(hDlg, IDC_DONTSHOW) == BST_CHECKED;

						EndDialog(hDlg, LOWORD(wParam));
					}
				}
				break;
			}
		}
		break;
	}

	return ret;
}

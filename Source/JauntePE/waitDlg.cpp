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
#include "waitDlg.h"
#include "dialog.h"
#include "main.h"

#include "resource.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace waitDlg
{

BOOL CALLBACK dlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

DLGPROC                usrDlgProc;
LPTHREAD_START_ROUTINE usrThdFunc;

};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool waitDlg::Begin(HWND hWnd, DLGPROC dlgProc, LPTHREAD_START_ROUTINE thdFunc, LPVOID lParam)
{
	usrDlgProc = dlgProc;
	usrThdFunc = thdFunc;

//	return DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_WAIT), hWnd, dlgProc, (LPARAM)lParam) == IDOK;
//	return dlg::CreateModal(gRuntime.hModule, hWnd, IDD_WAIT, waitDlg::dlgProc, (LPARAM)lParam, gRuntime.hFont) == IDOK;
	return dlg::CreateModal(gRuntime.hModule, hWnd, IDD_WAIT, waitDlg::dlgProc, (LPARAM)lParam, gRuntime.hFntMsgs) == IDOK;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK waitDlg::dlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			usrDlgProc(hDlg, uMsg, wParam, lParam);

			ShowWindow(hDlg, SW_HIDE);
			SetWindowLong(hDlg, GWL_USERDATA, (LONG)lParam);
			SetForegroundWindow(GetParent(hDlg));

			DWORD  tid, ec;
			HANDLE hThread = CreateThread(0, 0, usrThdFunc, (LPVOID)lParam, 0, &tid);

			SetThreadPriority(hThread, THREAD_PRIORITY_HIGHEST);

			Sleep(1000); // don't display anything if done after one second

			bool okay =  hThread &&  GetExitCodeThread(hThread, &ec);
			bool actv =  okay    &&  ec   ==  STILL_ACTIVE;
			bool done =  okay    &&  ec   ==  0;
			bool stop = !okay    && !actv && !done;

			CloseHandle(hThread);

			if( stop )
			{
#ifdef _DEBUGRUN
				DestroyWindow(hDlg);
#else
				EndDialog(hDlg, IDCANCEL);
#endif
			}
			else
			if( done )
			{
#ifdef _DEBUGRUN
				DestroyWindow(hDlg);
#else
				EndDialog(hDlg, IDOK);
#endif
			}
			else
			{
				dlg::Init (hDlg);
				usrDlgProc(hDlg, WM_WAITINIT, wParam, lParam);
				ShowWindow(hDlg, SW_SHOW);
			}

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED )
			{
				switch( LOWORD(wParam) )
				{
				case IDOK:
				case IDCANCEL:
					{
#ifdef _DEBUGRUN
						DestroyWindow(hDlg);
#else
						EndDialog(hDlg, LOWORD(wParam));
#endif
						usrDlgProc(hDlg, uMsg, wParam, lParam);
					}
					break;
				}
			}
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPARAM waitDlg::GetInitParam(HWND hDlg)
{
	return (LPARAM)GetWindowLong(hDlg, GWL_USERDATA);
}

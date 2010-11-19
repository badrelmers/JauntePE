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
#include "tray.h"
#include "shell.h"

// ----------------------------------------------------------------------------
tray::tray()
{
	m_hIcon         = NULL;
	m_hMenu         = NULL;
	m_hWndMain      = NULL;
	m_hWndPopup     = NULL;
	m_uID           = 0;
	m_uCallbackMsg  = 0;
	m_uDummyMsg     = 0;
	m_uDefaultID    = (UINT)-1;
	m_uExitID       = 0;
	m_szTooltip[0]  = 0;
	m_trackingMenu  = false;
	m_showOnClick   = true;
}

// ----------------------------------------------------------------------------
void tray::SetIcon(HICON hIcon)
{
	m_hIcon = hIcon;
}

// ----------------------------------------------------------------------------
void tray::SetID(UINT uID)
{
	m_uID = uID;
}

// ----------------------------------------------------------------------------
void tray::SetIconID(UINT uID)
{
	SetID  (uID);
	SetIcon((HICON)LoadImage(GetModuleHandle(NULL), MAKEINTRESOURCE(uID), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR));
}

// ----------------------------------------------------------------------------
void tray::SetMenu(HMENU hMenu, UINT uDefaultID, UINT uExitID)
{
	m_hMenu      = hMenu;
	m_uDefaultID = uDefaultID;
	m_uExitID    = uExitID;
}

// ----------------------------------------------------------------------------
void tray::SetMenu(UINT uID, UINT uDefaultID, UINT uExitID)
{
	m_hMenu      = LoadMenu(GetModuleHandle(NULL), MAKEINTRESOURCE(uID));
	m_uDefaultID = uDefaultID;
	m_uExitID    = uExitID;
}

// ----------------------------------------------------------------------------
void tray::SetMsg(UINT uCallback, UINT uDummy)
{
	m_uCallbackMsg = uCallback;
	m_uDummyMsg    = uDummy;
}

// ----------------------------------------------------------------------------
void tray::SetPopup(HWND hWndPopup)
{
	m_hWndPopup = hWndPopup;
}

// ----------------------------------------------------------------------------
void tray::SetTip(LPCTSTR szTooltip)
{
	lstrcpyn(m_szTooltip, szTooltip, lstrlen(szTooltip)+1);
}

// ----------------------------------------------------------------------------
void tray::SetWnd(HWND hWndMain, HWND hWndPopup, bool showOnClick)
{
	m_hWndMain    = hWndMain;
	m_hWndPopup   = hWndPopup;
	m_showOnClick = showOnClick;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void tray::AddIcon()
{
	Message(NIM_ADD);
}

// ----------------------------------------------------------------------------
void tray::ModIcon()
{
	Message(NIM_MODIFY);
}

// ----------------------------------------------------------------------------
void tray::DelIcon()
{
	Message(NIM_DELETE);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void tray::Message(UINT uMsg)
{
	NOTIFYICONDATA nid;

	lstrcpyn(nid.szTip, m_szTooltip, SIZEOF(nid.szTip));
	nid.hIcon = m_hIcon;

	switch( uMsg )
	{
		case NIM_ADD:
			nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
			break;

		case NIM_MODIFY:
			nid.uFlags = NIF_ICON | NIF_TIP;
			break;

		case NIM_DELETE:
			nid.uFlags = 0;
			break;

		default:
			return;
	}

	nid.uID				 = m_uID;
	nid.cbSize			 = sizeof(NOTIFYICONDATA);
	nid.hWnd			 = m_hWndMain;
	nid.uCallbackMessage = m_uCallbackMsg;

	shell::NotifyIcon(uMsg, &nid);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void tray::Callback(WPARAM wParam, LPARAM lParam)
{
	if( (UINT)wParam != (UINT)m_uID ) return;
	if( m_trackingMenu ) return;

	switch( (UINT)lParam )
	{
		case WM_LBUTTONDOWN:
			{
				if( m_hWndPopup )
				{
					if( m_showOnClick )
						ShowWindow(m_hWndPopup, SW_RESTORE);
					SetForegroundWindow(m_hWndPopup);
//					SwitchToThisWindow(m_hWndPopup, TRUE);
					PostMessage(m_hWndMain, m_uDummyMsg, 0, 0);
				}
				else
				{
					if( m_uDefaultID && m_hMenu )
					{
						if( m_showOnClick )
							ShowWindow(m_hWndMain, SW_RESTORE);
						SetForegroundWindow(m_hWndMain);
//						SwitchToThisWindow(m_hWndMain, TRUE);
						PostMessage(m_hWndMain, WM_COMMAND, MAKEWPARAM(m_uDefaultID, 0), (LPARAM)NULL);
						PostMessage(m_hWndMain, m_uDummyMsg, 0, 0);
					}
				}
			}
			break;

		case WM_RBUTTONDOWN:
			{
				if( m_hWndPopup && !m_uExitID )
				{
//					ShowWindow(m_hWndPopup, SW_RESTORE);
					SetForegroundWindow(m_hWndPopup);
//					SwitchToThisWindow(m_hWndPopup, TRUE);
					PostMessage(m_hWndMain, m_uDummyMsg, 0, 0);
				}
				else
				{
					if( m_hWndMain && m_hMenu )
					{
						POINT p;
						GetCursorPos(&p);
						m_trackingMenu = true;

						HMENU hSubMenu = GetSubMenu(m_hMenu, 0);
						if(  !hSubMenu ) hSubMenu = m_hMenu;

//						ShowWindow(m_hWndMain, SW_RESTORE);
						SetForegroundWindow(m_hWndMain);
//						SwitchToThisWindow(m_hWndMain, TRUE);
						SetMenuDefaultItem(hSubMenu, m_uDefaultID, FALSE);

						if( m_hWndPopup && m_uExitID )
						{
							int n = GetMenuItemCount(hSubMenu);

							for( int i = 0; i < n; i++ )
							{
								bool enable = GetMenuItemID(hSubMenu, i) == m_uExitID;
								EnableMenuItem(hSubMenu, i, MF_BYPOSITION | (enable ? MF_ENABLED : MF_GRAYED));
							}
						}

						TrackPopupMenu(hSubMenu, TPM_RIGHTBUTTON,
									   p.x, p.y, 0, m_hWndMain, NULL);

						PostMessage(m_hWndMain, m_uDummyMsg, 0, 0);
						m_trackingMenu = false;
					}
				}
			}
			break;

		default:
			break;
	}
}

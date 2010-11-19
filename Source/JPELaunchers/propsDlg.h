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
#ifndef _propsDlg_h_
#define _propsDlg_h_

#include "frameWork.h"
#include "profile.h"
#include "appList.h"
#include "dialog.h"
#include "tray.h"
#include "app.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class propsDlg : public dialog
{
public:

//	static bool DoDialog(HINSTANCE hInstance, HWND hWnd, HICON hIcon, tray* pTray, runOpts* pOpts, profile* pIni, bool useMouse);
	static bool DoDialog(HINSTANCE hInstance, HWND hWnd, HICON hIcon, tray* pTray, runOpts* pOpts, profile* pIni, listApp* pLA);

private:

	struct dlgTab
	{
		UINT    id;
		DLGPROC proc;
		LPCTSTR title;
		LPARAM  lParam;
	};

	struct dlgTabs
	{
		LPCTSTR title;
		int     nTabs;
		dlgTab* pTabs;
	};

	static BOOL CALLBACK PropsAppGProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsAppEProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsAppRProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsGenlProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsLPadProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsPlgsProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsRegrProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsXcptProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsFSysProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
//	static BOOL CALLBACK PropsFSSFProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsFSRNProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsFSCUProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsExecProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsIdenProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsDrvsProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsShelProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsAppPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsHokPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsModPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsRegPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsWFSPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsRSFPProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK PropsTabsProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

//	static tstring GetRelativeDir(LPCTSTR path);

	static int     GetIniList  (ctstring& sect, HWND hDlg, UINT id, int lsttype);
	static bool    SetIniFolder( tstring& path);
	static bool    SetIniRegKey( tstring& path);

	static void    SetIniList  (ctstring& sect, HWND hDlg, UINT id, int lsttype);
	static void    GetIniFolder( tstring& path);
	static void    GetIniRegKey( tstring& path);

	static HINSTANCE ghInstance;
	static tray*     gpTray;
	static runOpts*  gpOpts;
	static profile*  gpIni;
	static listApp*  gpLA;
};

#endif

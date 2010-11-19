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
#ifndef _buildWiz_h_
#define _buildWiz_h_

#include "frameWork.h"
#include "appList.h"
#include "dialog.h"
#include "tray.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class buildWiz : public dialog
{
public:

	static bool DoWizard(HINSTANCE hInstance, HWND hWnd, HICON hIcon, tray* pTray, bool useMouse, listApp* pLA=NULL);

	static tstring bpAppPath;
	static tstring bpPorDir;
	static tstring bpJPEDir;
	static bool    bpUseMisc;
	static bool    bpUseMSI;
	static bool    bpUseReg;
	static bool    bpMemReg1;
	static bool    bpUseFS;
	static bool    bpRegFillIn;
	static bool    bpUseIcon;
	static bool    bpStoreExe;
	static bool    bpStoreFiles;
	static bool    bpCopyApp;
	static bool    bpRenmApp;
	static bool    bpCopyJPE;
	static bool    bpDiscov1;
	static bool    bpLogRun;
	static bool    bpJustLaunch;
	static bool    bpJustNjct;
	static bool    bpJustPipe;
	static bool    bpRegMerge;
	static bool    bpRegIgnDel;
	static bool    bpExcAppDir;
	static bool    bpWFSMerge;
	static bool    bpStopMRU;
	static bool    bpDrvFakes;
	static BYTE    bpMemReg;
	static BYTE    bpDiscover;

private:
	static BOOL CALLBACK Dialog1Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog2Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog3Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog4Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog5Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog6Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog7Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog8Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static BOOL CALLBACK Dialog9Proc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

	static void  CheckOption(HWND hDlg, bool option);
	static void  SetVolumeInfo(HWND hDlg, LPCTSTR path);

	static tray* gpTray;
};

#endif

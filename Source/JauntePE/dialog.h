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
#ifndef _dialog_h_
#define _dialog_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dlg
{

void     Init(HMODULE hModule, ctstring& appname);

int            CreateModal(HINSTANCE hMod, HWND hPar, uint dlgID, DLGPROC proc, LPARAM param, HFONT hFontToUse);
LPCDLGTEMPLATE Load(HINSTANCE hMod, uint dlgID, HFONT hFontToUse);

void     Init(HWND hDlg);
void     Quit(HWND hDlg, int thread);

void     BtnCheck   (HWND hDlg, UINT ctrl,  bool* check);
void     BtnCheck   (HWND hDlg, UINT ctrl,  BYTE* check);
bool     BtnCheck   (HWND hDlg, UINT ctrl);
RECT     CtlPos     (HWND hDlg, UINT ctrl);
tstrings GetCtlLines(HWND hDlg, UINT ctrl);
tstring  GetCtlTxt  (HWND hDlg, UINT ctrl);
void     SetCtlTxt  (HWND hDlg, UINT ctrl,  LPCTSTR   text);
void     SetCtlTxt  (HWND hDlg, UINT ctrl,  ctstring& text);
void     SetIcon    (HWND hDlg, UINT icoID, int thread);
void     SndClick   (HWND hDlg, UINT ctrl);

};

#endif

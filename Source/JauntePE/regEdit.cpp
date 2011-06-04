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
#include "regEdit.h"
#include "hexEdit.h"
#include "dialog.h"
#include "string.h"
#include "resource.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace regEdit
{

// ----------------------------------------------------------------------------
struct parmBinary
{
	tstring name;
	bytes   data;
};

// ----------------------------------------------------------------------------
struct parmDWORD
{
	tstring name;
	DWORD   data;
};
// ----------------------------------------------------------------------------
struct parmMultiSz
{
	tstring  name;
	tstrings data;
};

// ----------------------------------------------------------------------------
struct parmString
{
	ulong   type;
	tstring name;
	tstring data;
};

// ----------------------------------------------------------------------------
BOOL CALLBACK BinaryDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK DWORDDlgProc  (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK MultiSzDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK StringDlgProc (HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef BOOL (CALLBACK *tdBasicDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE        ghModule                  =  NULL;
HWND           ghDlg                     =  NULL;
tstring        gEditStringTitle          = _T("Edit String Value");
tstring        gEditExpandedStringTitle  = _T("Edit Expanded String Value");
tdBasicDlgProc gpBasicDlgProc            =  NULL;

}; // namespace regEdit

/*
#define REG_NONE                       ( 0) // No value type
#define REG_SZ                         ( 1) // Unicode nul terminated string
#define REG_EXPAND_SZ                  ( 2) // Unicode nul terminated string
                                            // (with environment variable references)
#define REG_BINARY                     ( 3) // Free form binary
#define REG_DWORD                      ( 4) // 32-bit number
#define REG_DWORD_LITTLE_ENDIAN        ( 4) // 32-bit number (same as REG_DWORD)
#define REG_DWORD_BIG_ENDIAN           ( 5) // 32-bit number
#define REG_LINK                       ( 6) // Symbolic Link (unicode)
#define REG_MULTI_SZ                   ( 7) // Multiple Unicode strings
#define REG_RESOURCE_LIST              ( 8) // Resource list in the resource map
#define REG_FULL_RESOURCE_DESCRIPTOR   ( 9) // Resource list in the hardware description
#define REG_RESOURCE_REQUIREMENTS_LIST (10) //
#define REG_QWORD                      (11) // 64-bit number
#define REG_QWORD_LITTLE_ENDIAN        (11) // 64-bit number (same as REG_QWORD)
*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void regEdit::Init(HMODULE hModule, HWND hDlg, ctstring& editStringTitle, ctstring& editExpandedStringTitle, void* BasicDlgProc)
{
	ghModule                 =  hModule;
	ghDlg                    =  hDlg;
	gEditStringTitle         =  editStringTitle;
	gEditExpandedStringTitle =  editExpandedStringTitle;
	gpBasicDlgProc           = (tdBasicDlgProc)BasicDlgProc;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool regEdit::Popup(regKey& reg, HKEY hcur, ctstring& curr, ctstring& name, ctstring& label, DWORD type, bool& update)
{
	DWORD szdt = 0;
	BYTE* data = NULL;
	bool  okay = true;

	update = false;

	okay   = okay && reg.Open(hcur, curr.c_str()) == ERROR_SUCCESS;
	okay   = okay && reg.QueryValueEx(name.c_str(), 0, NULL, NULL, &szdt) == ERROR_SUCCESS;
	okay   = okay && (data = new BYTE[szdt]) != NULL;
	okay   = okay && reg.QueryValueEx(name.c_str(), 0, NULL, data, &szdt) == ERROR_SUCCESS;

	if( okay && (type == REG_SZ || type == REG_EXPAND_SZ) )
	{
		parmString  dat;
		dat.type =  type;
		dat.name =  label;
		dat.data = (LPCTSTR)data;

		if( DialogBoxParam(ghModule, MAKEINTRESOURCE(IDD_EDIT_STRING), ghDlg, StringDlgProc, (LPARAM)&dat) == IDOK )
		{
			if( dat.data != (LPCTSTR)data )
			{
				if( reg.SetValueEx(name.c_str(), 0, type, (BYTE*)dat.data.c_str(), (dat.data.size()+1)*sizeof(tchar)) == ERROR_SUCCESS )
					update = true;
			}
		}
	}
	else
	if( okay && type == REG_DWORD )
	{
		parmDWORD   dat;
		dat.name =  label;
		dat.data = *((DWORD*)data);

		if( DialogBoxParam(ghModule, MAKEINTRESOURCE(IDD_EDIT_DWORD), ghDlg, DWORDDlgProc, (LPARAM)&dat) == IDOK )
		{
			if( dat.data != *(DWORD*)data )
			{
				if( reg.SetValueEx(name.c_str(), 0, type, (BYTE*)&dat.data, sizeof(DWORD)) == ERROR_SUCCESS )
					update = true;
			}
		}
	}
	else
	if( okay && type == REG_MULTI_SZ )
	{
		parmMultiSz dat;
		size_t      cnt =  0;
		LPCTSTR     str = (LPCTSTR)data;
		dat.name        =  label;

		while( *str )
		{
			dat.data.push_back(str);
			str += _tcslen(str) + 1;
			cnt++;
		}

		if( DialogBoxParam(ghModule, MAKEINTRESOURCE(IDD_EDIT_MULTISZ), ghDlg, MultiSzDlgProc, (LPARAM)&dat) == IDOK )
		{
			bool chgd = dat.data.size() != cnt;

			if( !chgd )
			{
				str = (LPCTSTR)data;

				for( tstringIt it = dat.data.begin(); it != dat.data.end(); ++it )
				{
					if( _tcscmp(it->c_str(), str) )
					{
						chgd = true;
						break;
					}

					str += _tcslen(str) + 1;
				}
			}

			if( chgd )
			{
				size_t nchrs = 1;

				for( tstringIt it = dat.data.begin(); it != dat.data.end(); ++it )
					nchrs   += it->size() + 1;

				tchar* ndat = new tchar[nchrs];
				size_t size = nchrs*sizeof(tchar);

				FillMemory(ndat, size, 0);

				nchrs = 0;
				for( tstringIt it = dat.data.begin(); it != dat.data.end(); ++it )
				{
					CopyMemory(&ndat[nchrs], it->c_str(), (it->size()+1)*sizeof(tchar));
					nchrs += it->size() + 1;
				}

				if( reg.SetValueEx(name.c_str(), 0, type, (BYTE*)ndat, size) == ERROR_SUCCESS )
					update = true;

				delete [] ndat;
			}
		}
	}
	else
	if( okay && type == REG_BINARY )
	{
		parmBinary dat;
		BYTE*      buf = data;
		dat.name       = label;

		for( size_t b = 0; b < szdt; b++ )
			dat.data.push_back(data[b]);

		if( DialogBoxParam(ghModule, MAKEINTRESOURCE(IDD_EDIT_BINARY), ghDlg, BinaryDlgProc, (LPARAM)&dat) == IDOK )
		{
			bool chgd = dat.data.size() != szdt;

			if( !chgd )
			{
				for( size_t b = 0; b < szdt; b++ )
				{
					if( chgd = dat.data[b] != data[b] )
						break;
				}
			}

			if( chgd )
			{
				size_t size = dat.data.size();
				BYTE*  ndat = new BYTE[size+1];
				BYTE*  buf  = ndat;

				for( size_t b = 0; b < size; b++ )
					ndat[b] = dat.data[b];

				if( reg.SetValueEx(name.c_str(), 0, type, (BYTE*)ndat, size) == ERROR_SUCCESS )
					update = true;

				delete [] ndat;
			}
		}
	}

	if( data )
		delete [] data;

	if( okay )
	{
		if( okay = (reg.Close() == ERROR_SUCCESS) )
		{
			jpeRegKey::DeInit();

			if( update && !jpeRegKey::Dump(false) )
				okay   =   false;
		}
	}

	return okay;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK regEdit::BinaryDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static hexEdit              hedit;
	static tstring              data;
	static regEdit::parmBinary* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			data.clear();
			dlg::Init(hDlg);
			pData = (regEdit::parmBinary*)lParam;

			if( pData )
			{
				dlg::SetCtlTxt(hDlg, IDC_NAME, pData->name);

				data = string::tohext(pData->data, _T(','));

				bool okay = hedit.Init(hDlg, IDC_DATA, IDC_DATA, &data, true, false, _T(','));
			}
		}
		break;

	case WM_DESTROY:
		{
			data.clear();
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pData )
			{
				hedit.GetData();
				pData->data = string::fromhext(data, 1);
			}
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK regEdit::DWORDDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static regEdit::parmDWORD* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			const ulong maxnbr = 4294967295;
			ctstring    maxstr = string::totstr(maxnbr);

			SendDlgItemMessage(hDlg, IDC_DATA, EM_SETLIMITTEXT, maxstr.size(), 0);

			pData = (regEdit::parmDWORD*)lParam;

			if( pData )
			{
//				SetDlgItemText  (hDlg, IDC_NAME, pData->name.c_str());
				dlg::SetCtlTxt  (hDlg, IDC_NAME, pData->name);
				SetDlgItemInt   (hDlg, IDC_DATA, pData->data, FALSE);
				CheckRadioButton(hDlg, IDC_HEX,  IDC_DECIMAL, IDC_DECIMAL);
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pData )
			{
//				tchar                          data[16];
//				GetDlgItemText(hDlg, IDC_DATA, data, SIZEOF(data));
				tstring data = dlg::GetCtlTxt(hDlg, IDC_DATA);

				if( IsDlgButtonChecked(hDlg, IDC_HEX) == BST_CHECKED )
				{
					ulong                             valu;
					_stscanf(data.c_str(), _T("%X"), &valu);
					pData->data =                     valu;
				}
				else
				{
					pData->data =  _ttol(data.c_str());
				}
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_HEX )
			{
//				tchar                          dect[16], hext[16];
//				GetDlgItemText(hDlg, IDC_DATA, dect, SIZEOF(dect));
//				_stprintf(hext, _T("%X"),     _ttol(dect));
//				SetDlgItemText(hDlg, IDC_DATA, hext);
				tchar     hext[16];
				tstring   dect = dlg::GetCtlTxt(hDlg, IDC_DATA);
				_stprintf(hext, _T("%X"), _ttol(dect.c_str()));
				dlg::SetCtlTxt(hDlg, IDC_DATA,  hext);
			}
			else
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDC_DECIMAL )
			{
//				ulong valu;
//				tchar                          hext[16], dect[16];
//				GetDlgItemText(hDlg, IDC_DATA, hext, SIZEOF(hext));
//				_stscanf (hext, _T("%X"),     &valu);
//				_stprintf(dect, _T("%lu"),     valu);
//				SetDlgItemText(hDlg, IDC_DATA, dect);
				ulong     valu;
				tchar     dect[16];
				tstring   hext = dlg::GetCtlTxt(hDlg, IDC_DATA);
				_stscanf (hext.c_str(), _T("%X"), &valu);
				_stprintf(dect,         _T("%lu"), valu);
				dlg::SetCtlTxt(hDlg, IDC_DATA,     dect);
			}
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK regEdit::MultiSzDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static regEdit::parmMultiSz* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);
			pData = (regEdit::parmMultiSz*)lParam;

			if( pData )
			{
				dlg::SetCtlTxt(hDlg, IDC_NAME, pData->name);

				tstring data;

				for( tstringIt it = pData->data.begin(); it != pData->data.end(); ++it )
					data += *it + _T("\r\n");

				dlg::SetCtlTxt(hDlg, IDC_DATA, data);
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pData )
			{
				pData->data = dlg::GetCtlLines(hDlg, IDC_DATA);
			}
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK regEdit::StringDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static regEdit::parmString* pData = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);
			pData = (regEdit::parmString*)lParam;

			if( pData )
			{
//				SetDlgItemText(hDlg, IDC_NAME, pData->name.c_str());
//				SetDlgItemText(hDlg, IDC_DATA, pData->data.c_str());
				dlg::SetCtlTxt(hDlg, IDC_NAME, pData->name);
				dlg::SetCtlTxt(hDlg, IDC_DATA, pData->data);

				if( pData->type == REG_SZ )
					SetWindowText(hDlg, gEditStringTitle.c_str());
				else
				if( pData->type == REG_EXPAND_SZ )
					SetWindowText(hDlg, gEditExpandedStringTitle.c_str());
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pData )
			{
//				tchar                          data[1024];
//				GetDlgItemText(hDlg, IDC_DATA, data, SIZEOF(data));
//				pData->data = data;
				pData->data = dlg::GetCtlTxt(hDlg, IDC_DATA);
			}
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

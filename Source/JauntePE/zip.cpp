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
#include "zip.h"
#include "structs.h"

#include "main.h"
#include "string.h"
#include "dialog.h"
#include "waitDlg.h"
#include "resource.h"
#include <commctrl.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef int (WINAPI *tdWiz_SingleEntryUnzip)(int ifnc, char** ifnv, int xfnc, char** xfnv, LPDCL pDCL, LPUSERFUNCTIONS pUserFuncs);
typedef int (WINAPI *tdWiz_Validate)(LPCSTR archive, int AllCodes);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace zipX
{

// ----------------------------------------------------------------------------
HWND        dbdlg;            // handle for the extraction progress dialog box
tstring     dbtitle;          // title of the "to be installed" zip
const bool* dbxtrqt;          // extraction cancellation indicator
int64       dbxtrsz, dbzipok; // extracted file size counters
int         dbxtrfc, dbzipfd; // extracted files counters
size_t      dbxtrtb;          // extracted time counter

// ----------------------------------------------------------------------------
struct extractParms
{
	HWND    hMain;
	HWND    hMsg;
	tstring zip;
	tstring dir;
	bool    expDir;
	int     numInFiles;
	LPCSTR* inFiles;
	int     numExFiles;
	LPCSTR* exFiles;
	bool    quit;
	int     rc;
};

}; // namespace zipX

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool zip::IsValid(LPCTSTR zip)
{
	HMODULE hDLL = LoadLibrary(_T("unzip32.dll"));
	if(    !hDLL ) return false;

	tdWiz_Validate Wiz_Validate = (tdWiz_Validate)GetProcAddress(hDLL, "Wiz_Validate");
	if(           !Wiz_Validate )  return false;

	#ifdef _UNICODE
	astring tz =  string::WCharToChar(zip);
	int     rc =  Wiz_Validate(tz.c_str(), FALSE);
	#else
	int     rc =  Wiz_Validate(zip, FALSE);
	#endif

	return  rc == 1;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool zip::UnZipToDirectory(HWND hWnd, LPCTSTR zip, LPCTSTR dir, bool expDir, int numInFiles, LPCSTR* inFiles, int numExFiles, LPCSTR* exFiles)
{
	zipX::extractParms parms;

	parms.hMain      = hWnd;
	parms.hMsg       = 0;
	parms.zip        = zip;
	parms.dir        = dir;
	parms.expDir     = expDir;
	parms.numInFiles = numInFiles;
	parms.inFiles    = inFiles;
	parms.numExFiles = numExFiles;
	parms.exFiles    = exFiles;
	parms.quit       = false;
	parms.rc         = 0;

	return waitDlg::Begin(hWnd, ExtractDlgProc, ExtractFunc, &parms);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK zip::ExtractDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			zipX::extractParms* pParms = (zipX::extractParms*)lParam;

			if( pParms )
				pParms->hMsg = hDlg;

			zipX::dbdlg = hDlg;

			return TRUE;
		}
		break;

	case WM_WAITINIT:
		{
			tchar   txt1[1024], txt2[1024], txt3[1024];

			tstring fmt1 = main::GetWndText(hDlg);
			tstring fmt2 = dlg ::GetCtlTxt (hDlg, IDC_TEXT1);
			tstring fmt3 = dlg ::GetCtlTxt (hDlg, IDC_TEXT2);
			tstring titl = main::LoadText(_T("Zip Install"));
			tstring actn = main::LoadText(_T("Zip installation"));
			tstring step = main::LoadText(_T("Opening Zip..."));

			_sntprintf(txt1, SIZEOF(txt1), fmt1.c_str(), titl.c_str());
			_sntprintf(txt2, SIZEOF(txt2), fmt2.c_str(), actn.c_str());
			_sntprintf(txt3, SIZEOF(txt3), fmt3.c_str(), actn.c_str(), actn.c_str());

			if( zipX::dbtitle.empty() )
				zipX::dbtitle = txt1;

			SetWindowText  (hDlg, zipX::dbtitle.c_str());
			dlg ::SetCtlTxt(hDlg, IDC_TEXT1, txt2);
			dlg ::SetCtlTxt(hDlg, IDC_TEXT2, txt3);
			dlg ::SetCtlTxt(hDlg, IDC_TEXT3, step);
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
						zipX::extractParms* pParms = (zipX::extractParms*)waitDlg::GetInitParam(hDlg);

						if( pParms )
							pParms->quit = true;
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
DWORD WINAPI zip::ExtractFunc(LPVOID pParam)
{
	CoInitialize(0);

	DWORD               rc     =  pParam != NULL ? 0 : 1;
	zipX::extractParms* pParms = (zipX::extractParms*)pParam;

	if( pParms )
	{
		if( !Extract(pParms->hMain, pParms->hMsg, pParms->zip.c_str(), pParms->dir.c_str(), pParms->expDir, pParms->numInFiles, pParms->inFiles, pParms->numExFiles, pParms->exFiles, pParms->quit) )
		{
			if( IsWindowVisible(pParms->hMsg) )
			{
				Sleep(1000);
				EndDialog(pParms->hMsg, IDCANCEL);
			}

			if( pParms->rc == 1 )
				ErrorMsg(pParms->hMain, _T("The extraction failed to start."), _T(""));

			rc = pParms->rc;
		}
		else
		if( IsWindowVisible(pParms->hMsg) )
		{
			Sleep(1000);
			EndDialog(pParms->hMsg, IDOK);
		}
	}

	dlg::Quit(pParms->hMain, 1);

	CoUninitialize();
	return rc;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool zip::Extract(HWND hDlg, HWND hMsg, LPCTSTR zip, LPCTSTR dir, bool expDir, int numInFiles, LPCSTR* inFiles, int numExFiles, LPCSTR* exFiles, const bool& quit)
{
	HMODULE hDLL = LoadLibrary(_T("unzip32.dll"));
	if(    !hDLL ) return false;

	tdWiz_SingleEntryUnzip Wiz_SingleEntryUnzip = (tdWiz_SingleEntryUnzip)GetProcAddress(hDLL, "Wiz_SingleEntryUnzip");
	if(                   !Wiz_SingleEntryUnzip )  return false;

	if( IsWindowVisible(hMsg) )
	{
		tstring             msg = main::LoadText(_T("Extracting files from the zip..."));
		dlg::SetCtlTxt    (hMsg,  IDC_TEXT3, msg.c_str());
		SendDlgItemMessage(hMsg,  IDC_PBAR,  PBM_SETPOS,     0, 0);
		SendDlgItemMessage(hMsg,  IDC_PBAR,  PBM_SETRANGE32, 0, 100);
	}

	zipX::dbxtrqt = &quit;
	zipX::dbxtrsz = zipX::dbzipok = 0;
	zipX::dbxtrfc = zipX::dbzipfd = 0;
	zipX::dbxtrtb = GetTickCount();

	DCL           dcl;
	USERFUNCTIONS ufs;
#ifdef _UNICODE
	astring       tz      = string::WCharToChar(zip);
	astring       td      = string::WCharToChar(dir);
	LPSTR         Zip     = (LPSTR) tz.c_str();
	LPSTR         Dir     = (LPSTR) td.c_str();
#else
	LPSTR         Zip     = (LPSTR) zip;
	LPSTR         Dir     = (LPSTR) dir;
#endif
	char**        InFiles = (char**)inFiles;
	char**        ExFiles = (char**)exFiles;

	ZeroMemory(&dcl, sizeof(dcl));
	ZeroMemory(&ufs, sizeof(ufs));

	dcl.ExtractOnlyNewer       = 0; // extract all, not just newer
	dcl.SpaceToUnderscore      = 0; // don't convert spaces in filenames to underscores
	dcl.PromptToOverwrite      = 0; // don't prompt on overwrite
	dcl.fQuiet                 = 2; // no messages output
	dcl.nZIflag                = 1; // get zip info
	dcl.lpszZipFN              = Zip;
	ufs.password               = Password;
	ufs.print                  = DisplayBuf;
	ufs.replace                = ReplaceVal;
	ufs.SendApplicationMessage = SendAppMsg;

	// get # files and total uncompressed size

	int rc1 = Wiz_SingleEntryUnzip(numInFiles, InFiles, numExFiles, ExFiles, &dcl, &ufs);

	dcl.fQuiet         = 2;              // no messages output
	dcl.nvflag         = 0;              // no verbose comments
	dcl.ndflag         = expDir ? 1 : 0; // 0 == do not recreate directory structure
	dcl.nZIflag        = 0;              // no zip info
	dcl.C_flag         = 1;              // case-insensitive filename-against-wildcards testing
	dcl.lpszExtractDir = Dir;            //
	ufs.ServCallBk     = ServiceCB;      //

	// extract contents

	int rc2 = Wiz_SingleEntryUnzip(numInFiles, InFiles, numExFiles, ExFiles, &dcl, &ufs);

	if( IsWindowVisible(hMsg) )
	{
		LPCTSTR endMsg = quit ? _T("Extraction cancelled.") : _T("Done extracting.");
		tstring msg    = main::LoadText(endMsg);
		dlg::SetCtlTxt(hMsg, IDC_TEXT3, msg.c_str());
	}

	return rc2 == 0 && !quit;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int  WINAPI zip::DisplayBuf(LPSTR buf, unsigned long size)
{
	static LPCSTR str = "  uncompressed size:";

	if( size && strncmp(buf, str, SIZEOF(str)) == 0 )
	{
		LPCSTR nbr  = strpbrk(buf + SIZEOF(str) + 1, "0123456789");
		int                 fsiz = 0;
		sscanf(nbr, " %d", &fsiz);
		zipX::dbxtrsz +=    fsiz;
		zipX::dbxtrfc++;
	}

	return (unsigned int)size;
}

// ----------------------------------------------------------------------------
int  WINAPI zip::ReplaceVal(LPSTR filename)
{
	return 1;
}
// ----------------------------------------------------------------------------
int  WINAPI zip::Password(LPSTR p, int n, LPCSTR m, LPCSTR name)
{
	return 1;
}

// ----------------------------------------------------------------------------
void WINAPI zip::SendAppMsg(unsigned long ucsize, unsigned long csiz, unsigned cfactor,
							unsigned mo, unsigned dy, unsigned yr, unsigned hh, unsigned mm,
							char c, LPSTR filename, LPSTR methbuf, unsigned long crc, char fCrypt)
{
}

// ----------------------------------------------------------------------------
int WINAPI zip::ServiceCB(LPCSTR filename, unsigned long osiz)
{
	zipX::dbzipfd++;
	zipX::dbzipok += osiz;

	bool quit = zipX::dbxtrqt != 0 ? *zipX::dbxtrqt : false;

	if( zipX::dbdlg && IsWindowVisible(zipX::dbdlg) && !quit )
	{
		size_t tc;
		bool   show = (tc = GetTickCount()) - zipX::dbxtrtb > 500; // every 1/2 sec

		if( show || zipX::dbzipfd >= zipX::dbxtrfc ) // show on beat or if done
		{
			zipX::dbxtrtb       =  tc;
			const int64 alldone =  100;
			int64       pdone64 = (zipX::dbzipok*alldone)/zipX::dbxtrsz;
			size_t      pdone   = (size_t)min(alldone, pdone64);

			SendDlgItemMessage(zipX::dbdlg, IDC_PBAR, PBM_SETPOS, pdone, 0);

			tstring file  =  string::split(string::totstr(filename), false, false, true, true);
			tstring text3 = _T("Extracting ") + file + _T(" (") + string::totstr(zipX::dbzipfd) + _T(" of ") + string::totstr(zipX::dbxtrfc) + _T(") from the zip...");

			dlg::SetCtlTxt(zipX::dbdlg, IDC_TEXT3, text3.c_str());
		}
	}

	return quit ? 1 : 0;
}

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
#define  WINVER        0x0501
#define _WIN32_WINNT   0x0501
#define _WIN32_WINDOWS 0x0501
#define _WINNT
#define _WIN32_IE      0x0600

#pragma  warning(disable:4251)
#pragma  warning(disable:4530)
#pragma  warning(disable:4786)

#define _CRT_SECURE_NO_WARNINGS       //
//#define _CRT_NON_CONFORMING_SWPRINTFS //

#include <windows.h>
#include <shlobj.h>
#include <tchar.h>
#include <stdio.h>

// workaround for VC++ 6.0 "var scope in for statement" non-standard behavior

#if _MSC_VER == 1200
#define for if(0);else for
#endif

#include "resource.h"

#pragma  comment(lib, "comctl32")
#pragma  comment(lib, "comdlg32")
#pragma  comment(lib, "shell32")

#ifndef ListView_SetCheckState
	#define ListView_SetCheckState(hList, i, fCheck) \
		ListView_SetItemState(hList, i, INDEXTOSTATEIMAGEMASK((fCheck)+1), LVIS_STATEIMAGEMASK)
#endif

#define  SIZEOF(a) (sizeof(a)/sizeof(a[0]))
#define  MAXFOLDS   96
#define  MAXTOKNS   96

struct sfold
{
	int   fold;
	TCHAR lpth[MAX_PATH];
	TCHAR spth[MAX_PATH];
};

struct token
{
	TCHAR sect[MAX_PATH];
	TCHAR name[MAX_PATH];
	TCHAR valu[MAX_PATH];
	TCHAR tokn[MAX_PATH];
	TCHAR hext[MAX_PATH*3+8];
	bool  okay;
};

struct tokens
{
	token* pTokens;
	int    nTokens;
};

void  GetSpecials(sfold* pFolds);
int   IsTokenizable(const sfold* pFolds, LPCTSTR data, LPTSTR valu, LPTSTR tokn, size_t tlen, LPTSTR hext, size_t hlen);
void  GetUserSelects(token* pTokns, int nTokns);

BYTE*  ReadFile(LPCTSTR path, DWORD& size);
LPTSTR GetIniData(LPCTSTR path, LPCTSTR sect=NULL);
LPTSTR GetIniData(BYTE* bytes, DWORD nbyts, LPCTSTR sect=NULL);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR  cmdLine, int showCmd)
#elif _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR  cmdLine, int showCmd)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR cmdLine, int showCmd)
#endif
{
	InitCommonControls(); // gotta have this now for XP message boxes

	TCHAR        regp[MAX_PATH] = _T("");
	OPENFILENAME ofn =
	{
		sizeof(ofn), NULL, NULL,
		_T("JauntePE .regs (*.reg)\0*.reg\0\0\0"),
		NULL, 0, 0, regp, SIZEOF(regp), NULL, 0, NULL,
		_T("JPE Tokenizer - Open a JPE .reg file"),
		OFN_ENABLESIZING | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST | OFN_DONTADDTORECENT,
		0, 0, NULL, 0, NULL, NULL, 0, 0, 0
	};

	if( !GetOpenFileName(&ofn) ) return 1;
	if( !(*regp) )               return 2;

	int         nPaths = 0;
	token       gPaths[MAXTOKNS];
	sfold       gFolds[MAXFOLDS];
	GetSpecials(gFolds);

	int     fold;
//	DWORD   nbyts;
	LPTSTR  hbeg, data;
	TCHAR   name[MAX_PATH], valu[MAX_PATH], tokn[MAX_PATH], hext[MAX_PATH*3+8];
	size_t  tlen   =  SIZEOF(tokn);
	size_t  hlen   =  SIZEOF(hext);
	TCHAR   hex1[] = _T("=hex(1):");
	LPTSTR  sects  = GetIniData(regp);
//	BYTE*   bytes  = ReadFile  (regp,  nbyts);
//	LPSTR   sects  = GetIniData(bytes, nbyts);
	TCHAR*  sect   = sects;
	TCHAR*  parms  = NULL;
	TCHAR*  parm;

	int    nsects  = 0;
	while( *sect )
	{
		sect += _tcslen(sect) + 1;
		nsects++;
	}
	sect = sects;

	while( *sect )
	{
		parms = GetIniData(regp,  sect);
//		parms = GetIniData(bytes, nbyts, sect);
		parm  = parms;

		while( *parm )
		{
			if( hbeg  = _tcsstr(parm, hex1) )
			{
				fold  = -1;
				data  =  hbeg + SIZEOF(hex1) - 1;
				*name = _T('\0');
				*valu = _T('\0');
				*tokn = _T('\0');

				if( (fold = IsTokenizable(gFolds, data, valu, tokn, tlen, hext, hlen)) != -1 )
				{
					_tcsncpy (name, parm, hbeg-parm);
					name[hbeg-parm] = _T('\0');

					if( nPaths < MAXTOKNS )
					{
						_tcscpy(gPaths[nPaths].sect, sect);
						_tcscpy(gPaths[nPaths].name, name);
						_tcscpy(gPaths[nPaths].valu, valu);
						_tcscpy(gPaths[nPaths].tokn, tokn);
						_tcscpy(gPaths[nPaths].hext, hext);
						gPaths[nPaths].okay = false; // make user select it
						nPaths++;
					}
				}
			}

			parm += _tcslen(parm) + 1;
		}

		sect += _tcslen(sect) + 1;
		delete [] parms;
		parms = NULL;
	}

	if( parms )
		delete [] parms;
	if( sects )
		delete [] sects;
//	if( bytes )
//		delete [] bytes;

	if( nPaths )
	{
		GetUserSelects(gPaths, nPaths);

		bool okay  = false;
		for( int p = 0; p < nPaths; p++ )
		{
			if( okay = gPaths[p].okay )
				break;
		}

		if( okay && OpenClipboard(NULL) )
		{
			TCHAR    back[MAX_PATH];
			_tcscpy (back, regp);
			_tcscat (back, _T(".bak"));
			CopyFile(regp, back, TRUE);

			int   l = 1;
//			TCHAR data[32767] = _T("[RegistryTokenInclude]\r\n");
			TCHAR data[32767] = _T("[Redirection]\r\nRegTokens=2\r\n\r\n[RegistryTokenExclude]\r\n1=*\r\n\r\n[RegistryTokenInclude]\r\n");

			for( int p = 0; p < nPaths; p++ )
			{
				if( gPaths[p].okay )
				{
//					_sntprintf(data+_tcslen(data), SIZEOF(data)-_tcslen(data), _T("; tokenizes to and from %s\r\n"), gPaths[p].tokn);
					_sntprintf(data+_tcslen(data), SIZEOF(data)-_tcslen(data), _T("%d=%s\\%s\r\n"), l++, gPaths[p].sect, gPaths[p].name);
					WritePrivateProfileString(gPaths[p].sect, gPaths[p].name, gPaths[p].hext, regp);
				}
			}

			DWORD   size  = _tcslen(data) + 1;
			HGLOBAL hData = GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, size);
			LPVOID  pData = GlobalLock (hData);

			memcpy (pData, data, size);
			GlobalUnlock(hData);

			EmptyClipboard();
			SetClipboardData(CF_TEXT, hData);
			CloseClipboard();

			MessageBox(NULL,
				   _T("The file system paths you selected have been tokenized in the opened .reg.\n")
				   _T("A backup of the .reg has also been made and saved with a .bak file extension.\n\n")
				   _T("The new config lines you need to add to any JPE configs that make use of the\n")
				   _T("opened .reg have been put onto the clipboard for you to \"paste\" as needed."),
				   _T("JPE Tokenizer"),
					   MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
		}
	}
	else
	{
		MessageBox(NULL,
			   _T("No tokenizable file system paths were found in the .reg."),
			   _T("JPE Tokenizer"),
				   MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
	}

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int GetSpecialsSort(const void* f1, const void* f2)
{
	sfold* p1 = (sfold*)f1;
	sfold* p2 = (sfold*)f2;

	return _tcsicmp(p2->lpth, p1->lpth); // reverse order sort
}

// ----------------------------------------------------------------------------
void GetSpecials(sfold* pFolds)
{
	for( int f = 0; f < MAXFOLDS; f++ )
	{
		 pFolds[f].fold =  f;
		*pFolds[f].lpth = _T('\0');
		*pFolds[f].spth = _T('\0');

		SHGetSpecialFolderPath(NULL, pFolds[f].lpth, f, FALSE);

		if( pFolds[f].lpth )
			GetShortPathName(pFolds[f].lpth, pFolds[f].spth, MAX_PATH);
	}

	qsort(pFolds, MAXFOLDS, sizeof(sfold), GetSpecialsSort);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CharToHex(LPCTSTR chr, LPTSTR hex, size_t hlen);
void HexToChar(LPCTSTR hex, LPTSTR chr);
/*
// ----------------------------------------------------------------------------
int IsTokenizable(const sfold* pFolds, LPCTSTR data, LPTSTR valu, LPTSTR tokn, size_t tlen, LPTSTR hext, size_t hlen)
{
	int ret = -1;

	if( data && *data && _tcslen(data) < MAX_PATH*3 ) // possible path
	{
		TCHAR           path[MAX_PATH] = _T("");
		HexToChar(data, path);
		_tcscpy  (valu, path);

		int     fl   = 0;
		int     pl   = _tcslen(path);
		LPCTSTR frmt = _T("%%JPE%02d%c%%%s");

		for( int f = 0; f < MAXFOLDS; f++ )
		{
			if( !pFolds[f].lpth[0] ) continue;

			if( (fl = _tcslen(pFolds[f].lpth)) <= pl && _tcsnicmp(pFolds[f].lpth, path, fl) == 0 )
			{
				if( (fl == pl) || (fl < pl && path[fl] == _T('\\')) )
				{
					_sntprintf(tokn, tlen, frmt, pFolds[f].fold, _T('L'), path+fl);
					CharToHex (tokn, hext, hlen);
					ret = f;
					break;
				}
			}

			if( (fl = _tcslen(pFolds[f].spth)) <= pl && _tcsnicmp(pFolds[f].spth, path, fl) == 0 )
			{
				if( (fl == pl) || (fl < pl && path[fl] == _T('\\')) )
				{
					_sntprintf(tokn, tlen, frmt, pFolds[f].fold, _T('S'), path+fl);
					CharToHex (tokn, hext, hlen);
					ret = f;
					break;
				}
			}
		}
	}

	return ret;
}*/

// ----------------------------------------------------------------------------
int IsTokenizable(const sfold* pFolds, LPCTSTR data, LPTSTR valu, LPTSTR tokn, size_t tlen, LPTSTR hext, size_t hlen)
{
	int ret = -1;

	if( data && *data && _tcslen(data) < MAX_PATH*3 ) // possible path
	{
		LPTSTR          pbeg = NULL;
		TCHAR           lpth[MAX_PATH];
		TCHAR           lfld[MAX_PATH];
		TCHAR           path[MAX_PATH] = _T("");
		HexToChar(data, path);
		_tcscpy  (valu, path);
		_tcscpy  (lpth, path);
		_tcslwr  (lpth);

		int     fl   = 0;
		int     pl   = _tcslen(path);
		LPCTSTR frmt = _T("%%JPE%02d%c%%%s");
		LPCTSTR fmt1 = _T("%%JPE%02d%c%%%s");
		LPCTSTR fmt2 = _T("%s%%JPE%02d%c%%%s");

		for( int f = 0; f < MAXFOLDS; f++ )
		{
			if( !pFolds[f].lpth[0] ) continue;

			_tcscpy(lfld, pFolds[f].lpth);
			_tcslwr(lfld);

//			if( (fl = _tcslen(pFolds[f].lpth)) <= pl && _tcsnicmp(pFolds[f].lpth, path, fl) == 0 )
			if( pbeg = _tcsstr(lpth, lfld) )
			{
//				if( (fl == pl) || (fl < pl && path[fl] == _T('\\')) )
				fl = _tcslen(pFolds[f].lpth);
				if( *(pbeg+fl) == _T('\0') || *(pbeg+fl) == _T('\\') )
				{
//					_sntprintf(tokn, tlen, frmt, pFolds[f].fold, _T('L'), path+fl);
					if( pbeg == lpth )
						_sntprintf(tokn, tlen, fmt1,       pFolds[f].fold, _T('L'), path+fl);
					else
					{
						path[pbeg-lpth] = _T('\0');
						_sntprintf(tokn, tlen, fmt2, path, pFolds[f].fold, _T('L'), path+(pbeg-lpth)+fl);
					}
					CharToHex(tokn, hext, hlen);
					ret = f;
					break;
				}
			}

			if( (fl = _tcslen(pFolds[f].spth)) <= pl && _tcsnicmp(pFolds[f].spth, path, fl) == 0 )
			{
				if( (fl == pl) || (fl < pl && path[fl] == _T('\\')) )
				{
					_sntprintf(tokn, tlen, frmt, pFolds[f].fold, _T('S'), path+fl);
					CharToHex (tokn, hext, hlen);
					ret = f;
					break;
				}
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CharToHex(LPCTSTR chr, LPTSTR hex, size_t hlen)
{
	_tcscpy(hex, _T("hex(1):"));

	LPCTSTR beg  = chr;
	while( *chr )
	{
		if( chr != beg )
		{
			#ifdef _UNICODE
			_tcscat(hex+_tcslen(hex), _T(","));
			#else
			_tcscat(hex+_tcslen(hex), _T(",00,"));
			#endif
		}

		_sntprintf (hex+_tcslen(hex), hlen-_tcslen(hex), _T("%02X"), (int)*chr);
		chr++;
	}

	#ifdef _UNICODE
	_tcscat(hex+_tcslen(hex), _T(",00,00"));
	#else
	_tcscat(hex+_tcslen(hex), _T(",00,00,00"));
	#endif
}

// ----------------------------------------------------------------------------
void HexToChar(LPCTSTR hex, LPTSTR chr)
{
	BYTE* b = (BYTE*)chr;
	int   c;

	hex--;          // back up one since incrementing within loop

	while( *hex )
	{
		hex++;      // skip over comma and point to byte's hex value
		_stscanf(hex, _T("%X"), &c);
		*b     = c;
		*(b+1) = 0;

		#ifdef _UNICODE
		*(b+2) = 0;
		hex   += 2; // point to next comma or end of string
		#else
		hex   += 5; // point to next comma or end of string
		#endif

		b++;
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK RegPathsProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
void GetUserSelects(token* pTokns, int nTokns)
{
	tokens param = { pTokns, nTokns };
	DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_REGPATHS), NULL, RegPathsProc, (LPARAM)&param);
}

// ----------------------------------------------------------------------------
BOOL CALLBACK RegPathsProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static HWND    hList = NULL;
	static tokens* pToks = NULL;

	BOOL ret = FALSE;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			hList =  GetDlgItem(hDlg, IDC_LIST);
			pToks = (tokens*)lParam;
			ret   =  TRUE;

			LVCOLUMN lvc    = {  LVCF_TEXT, 0, 0, 0, 0, 0, 0, 0 };
			LVITEM   lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			LPCTSTR  cols[] = { _T("Stored Path"), _T("Tokenized Path"), _T("Name"), _T("Registry Key") };

			for( size_t c = 0; c < SIZEOF(cols); c++ )
			{
				lvc.pszText = (LPTSTR)cols[c];
				ListView_InsertColumn(hList, c, &lvc);
			}

			for( int t = 0; t < pToks->nTokens; t++ )
			{
				lvi.iItem   = t;
				lvi.lParam  = t;
				lvi.pszText = pToks->pTokens[t].valu;
				lvi.iItem   =
				ListView_InsertItem   (hList, &lvi);
				ListView_SetItemText  (hList,  lvi.iItem, 1, pToks->pTokens[t].tokn);
				ListView_SetItemText  (hList,  lvi.iItem, 2, pToks->pTokens[t].name);
				ListView_SetItemText  (hList,  lvi.iItem, 3, pToks->pTokens[t].sect);
				ListView_SetCheckState(hList,  lvi.iItem,    pToks->pTokens[t].okay ? TRUE : FALSE);
			}

			ListView_SetExtendedListViewStyle(hList, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT);

			ListView_SetColumnWidth(hList, 0, LVSCW_AUTOSIZE);
			ListView_SetColumnWidth(hList, 1, LVSCW_AUTOSIZE);
			ListView_SetColumnWidth(hList, 2, LVSCW_AUTOSIZE);
			ListView_SetColumnWidth(hList, 3, LVSCW_AUTOSIZE_USEHEADER);
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDOK:
				{
					LVITEM lvi    = {  LVIF_TEXT | LVIF_PARAM, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
					int    nItems =    ListView_GetItemCount(hList);
					int    t;

					for( int i = 0; i < nItems; i++ )
					{
						lvi.iItem = i;
						ListView_GetItem(hList, &lvi);
						t         = lvi.lParam;
						pToks->pTokens[t].okay = ListView_GetCheckState(hList, i) == TRUE;
					}
				}
				// drop through to have EndDialog called

			case IDCANCEL:
				{
					EndDialog(hDlg, LOWORD(wParam));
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
BYTE* ReadFile(LPCTSTR path, DWORD& size)
{
	size = 0;

	HANDLE hFile =  CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	if(    hFile == INVALID_HANDLE_VALUE ) return NULL;

	DWORD fSize = GetFileSize(hFile, NULL);
	if(  !fSize ) return NULL;

	DWORD nRead = 0;
	BYTE* pBuff = new BYTE[fSize];
	bool  rOkay = ::ReadFile(hFile, pBuff, fSize, &nRead, NULL) == TRUE;

	CloseHandle(hFile);

	if( !rOkay || !nRead || (nRead != fSize) )
	{
		delete [] pBuff;
		return NULL;
	}

	size = fSize;
	return pBuff;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPTSTR GetIniData(LPCTSTR path, LPCTSTR sect)
{
	DWORD  size = 1024, chrs;
	LPTSTR data = NULL;

	while( true )
	{
		data = new TCHAR[size];

		if( sect )
			chrs  = GetPrivateProfileSection(sect, data, size, path);
		else
			chrs  = GetPrivateProfileSectionNames (data, size, path);

		if( chrs != size-2 ) break;

		delete [] data;
		size <<= 1;
	}

	return data;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD GetPrivateProfileSection     (LPCTSTR sect, LPTSTR ret, DWORD size, BYTE* pData, DWORD nData);
DWORD GetPrivateProfileSectionNames(              LPTSTR ret, DWORD size, BYTE* pData, DWORD nData);

// ----------------------------------------------------------------------------
LPTSTR GetIniData(BYTE* bytes, DWORD nbyts, LPCTSTR sect)
{
	DWORD  size = 1024, chrs;
	LPTSTR data = NULL;

	while( true )
	{
		data = new TCHAR[size];

		if( sect )
			chrs  = GetPrivateProfileSection(sect, data, size, bytes, nbyts);
		else
			chrs  = GetPrivateProfileSectionNames (data, size, bytes, nbyts);

		if( chrs != size-2 ) break;

		delete [] data;
		size <<= 1;
	}

	return data;
}

// ----------------------------------------------------------------------------
DWORD GetPrivateProfileSection(LPCTSTR sect, LPTSTR ret, DWORD size, BYTE* pData, DWORD nData)
{
	if( !sect || !ret || !size || !pData || !nData ) return 0;
	return 0;
}

// ----------------------------------------------------------------------------
DWORD GetPrivateProfileSectionNames(LPTSTR ret, DWORD size, BYTE* pData, DWORD nData)
{
	if( !ret || !size || !pData || !nData ) return 0;

	LPTSTR beg  = ret;
	DWORD  eob  = size - 2;
	LPTSTR pCur = (LPTSTR)pData;
	LPTSTR pEnd = (LPTSTR)pData + nData;

	while( pCur < pEnd )
	{
		if( *pCur == _T('[') )
		{
			LPTSTR  pSect = pCur;
			while( *pCur != _T(']') && pCur < pEnd )
					pCur++;

			if(  pCur >= pEnd )    break;
			if( *pCur != _T(']') ) break;

			DWORD slen = pCur - pSect;
			if( slen > size ) return eob;

			memcpy(ret, pSect+1, (slen-1)*sizeof(TCHAR));
			ret[slen-1] = _T('\0');
			ret        += slen;
			size       -= slen;
			pCur++;
		}
		else
		{
			while( *pCur != _T('\r') && *pCur != _T('\n') && pCur < pEnd )
					pCur++;

			if(  pCur >= pEnd ) break;
			if( *pCur == _T('\r') && *(pCur+1) == _T('\n') )
				 pCur++;
			pCur++;
		}
	}

	if( ret != beg )
	{
		if( size )
		{
			*ret = _T('\0');
			 ret++;
			size--;
		}
		else
			return eob;
	}

	return (DWORD)(ret - beg);
}

/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GetIniSects(BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings& sects)
{
	tstrings dummy;
	GetIniSectVals(NULL, pIni, nIni, iniPath, sects, dummy);
}*/
/*
// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, keyvals& kvs)
{
	kvs.clear();

	tstrings keys, vals;
	GetIniSectVals(sect, pIni, nIni, iniPath, keys, vals);

	tstringIt kIt = keys.begin();
	tstringIt vIt = vals.begin();

	for( ; kIt != keys.end(); ++kIt, ++vIt )
		kvs.insert(keyvalVT(*kIt, *vIt));
}*/
/*
// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, jpeKeyVal* jkvs, int njkvs)
{
	tstrings                                  keys, vals;
	GetIniSectVals(sect, pIni, nIni, iniPath, keys, vals);

	tstringIt kbIt = keys.begin();
	tstringIt keIt = keys.end();
	tstringIt vbIt = vals.begin();

	for( tstringIt kIt = kbIt, vIt = vbIt; kIt != keIt; ++kIt, ++vIt )
	{
		for( int s = 0; s < njkvs; s++ )
		{
			if( _tcsicmp(kIt->c_str(), jkvs[s].str) ) continue;

			switch( jkvs[s].typ )
			{
			case jkvBool:  *((bool*)    jkvs[s].val) =                   *vIt == _T("1");          break;
			case jkvByte:  *((BYTE*)    jkvs[s].val) = (BYTE)    _ttoi   (vIt->c_str());           break;
			case jkvColor: *((COLORREF*)jkvs[s].val) = (COLORREF)_tcstoul(vIt->c_str(), NULL, 10); break;
			case jkvDword: *((DWORD*)   jkvs[s].val) = (DWORD)   _tcstoul(vIt->c_str(), NULL, 10); break;
			case jkvInt64: *((int64*)   jkvs[s].val) = (int64)   _ttoi64 (vIt->c_str());           break;
			case jkvTStr:  *((tstring*) jkvs[s].val) =                   *vIt;                     break;
			}

			break;
		}
	}
}*/
/*
// ----------------------------------------------------------------------------
void GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings& keys, tstrings& vals)
{
	if( pIni && nIni )
	{
		BYTE* pData = pIni;
		LPSTR text  = NULL;
		int   size  = 0;

		if( pData )
		{
			size =  nIni;
			text = (LPSTR)(new BYTE[size]);
			memcpy (text,  pData, size);
		}

		if( text && size )
		{
			if( sect )
			{
				#ifdef _UNICODE
				astring asect = WCharToChar(sect);
				#else
				astring asect = sect;
				#endif
				int     slen  = asect.size();
				int     e     = size - slen - 2;
				bool    fnd   = false;
				int     b;

				for( b = 0; b < size; b++ )
				{
					if( text[b] < ' ' )
						text[b] = '\0';
				}

				for( b = 0; b < e; b++ )
				{
					if( text[b] == '[' )
					{
						if( !b || (b && text[b-1] != ';') )
						{
							fnd = true;
							for( int s = 0; s < slen; s++ )
							{
								if( text[b+1+s] != asect[s] )
								{
									fnd = false;
									break;
								}
							}

							if( fnd )
							{
								if( text[b+1+slen] != ']' )
									fnd = false;
								else
									break;
							}
						}
					}
				}

				if( fnd )
				{
					int   l;
					LPSTR eq;
					l  =  strlen(text+b);
					b +=  l + 2;
					e  =  size;

					while( b < e )
					{
						l = strlen(text+b);
						if( text[b] == '[' ) break;
						if( text[b] != ';' && (eq = strchr(text+b, '=')) )
						{
							*eq = '\0';

							#ifdef _UNICODE
							keys.push_back(CharToWChar(text+b));
							vals.push_back(CharToWChar(eq  +1));
							#else
							keys.push_back(text+b);
							vals.push_back(eq  +1);
							#endif
						}

						b += l + 2;
					}
				}
			}
			else
			{
				for( int b = 0; b < size; b++ )
				{
					if( text[b] < ' ' )
						text[b] = '\0';
				}

				b = 0;
				tstring  line;
				tstrings lines;
				int      s;

				while( b < size )
				{
					#ifdef _UNICODE
					line = CharToWChar(text+b);
					#else
					line = text+b;
					#endif
					if( line.size() )
						lines.push_back(line);
					b += line.size() + 1;
				}

				for( tstringIt lIt = lines.begin(); lIt != lines.end(); ++lIt )
				{
					s = lIt->size();

					if( s            >   2      &&
						lIt->at(0)   == _T('[') &&
						lIt->at(s-1) == _T(']') )
					{
						keys.push_back(lIt->substr(1, s-2));
					}
				}
			}

			delete [] text;
		}

		return;
	}

	DWORD  size = 4096, res;
	tchar* data = NULL;

	while( true )
	{
		data  = new tchar[size];
		res   = sect ? GetPrivateProfileSection(sect, data, size, iniPath)
					 : GetPrivateProfileSectionNames (data, size, iniPath);
		if( res <  size-2 ) break;
		delete  [] data;
		size *= 2;
	}

	int    s;
	tchar *e, *v, *k = data;

	// from VC win64 tchar.h
	#define _strspnp(_cpc1, _cpc2) ((*((_cpc1)+strspn(_cpc1,_cpc2))) ? ((_cpc1)+strspn(_cpc1,_cpc2)) : NULL)

	while( *k )
	{
		s = _tcslen(k);

		if( sect )
		{
			if( (e = _tcschr(k, _T('='))) && (v = _tcsspnp(e+1, _T(" \t"))) && *v )
			{
				*e = _T('\0');
				keys.push_back(k);
				vals.push_back(v);
			}
		}
		else
		{
			keys.push_back(k);
		}

		k += s + 1;
	}

	delete [] data;
}*/
/*
// ----------------------------------------------------------------------------
void GetIniSects(BYTE* pIni, int nIni, tstrings& keys)
{
	if( !pIni || !nIni ) return;

	LPSTR  text = (LPSTR)(new BYTE[nIni]);
	memcpy(text, pIni, nIni);

	for( int b = 0; b < nIni; b++ )
	{
		if( text[b] < ' ' )
			text[b] = '\0';
	}

	tstring  line;
	tstrings lines;
	int      s;

	b = 0;
	while( b < nIni )
	{
		#ifdef _UNICODE
		line = CharToWChar(text+b);
		#else
		line = text+b;
		#endif
		if( line.size() )
			lines.push_back(line);
		b   += line.size() + 1;
	}

	for( tstringIt lIt = lines.begin(); lIt != lines.end(); ++lIt )
	{
		s = lIt->size();

		if( s            >   2      &&
			lIt->at(0)   == _T('[') &&
			lIt->at(s-1) == _T(']') )
		{
			keys.push_back(lIt->substr(1, s-2));
		}
	}

	delete [] text;
}*/
/*
// ----------------------------------------------------------------------------
void GetIniSectsVals(BYTE* pIni, int nIni, iniData& data)
{
	if( !pIni || !nIni ) return;

	LPSTR  text = (LPSTR)(new BYTE[nIni]);
	memcpy(text, pIni, nIni);

	for( int p = 0; p < nIni; p++ )
	{
		if( text[p] < ' ' )
			text[p] = '\0';
	}

	array<LPSTR> lines;
	int          s;

	p = 0;
	while( p < nIni )
	{
		s  = _tcslen(text+p);
		if( s ) lines.push_back(text+p);
		p += s + 1;
	}

	LPSTR    b, e;
	sectData datum;
	sectVal  keyval;
	tstring  line;

	for( array<LPSTR>::iterator lIt = lines.begin(); lIt != lines.end(); ++lIt )
	{
		b = *lIt;
		s = _tcslen(b);

		if( (s > 2) && (b[0] == _T('[')) && (b[s-1] == _T(']')) )
		{
			if( datum.sect.size() )
				data.push_back(datum);

			b[s-1]     = _T('\0');
			datum.sect = b+1;
			datum.data.clear();
		}
		else
		{
			e = NULL;

			if( (s > 2) && (b[0] != _T(';')) && ((e = strrchr(b, _T('='))) != NULL) )
			{
				*e         = _T('\0');
				keyval.key = b;
				keyval.val = e+1;
				datum.data.push_back(keyval);
			}
		}
	}

	if( datum.sect.size() )
		data.push_back(datum);

	delete [] text;
}*/

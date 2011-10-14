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
#include "main.h"
#include "support.h"
#include "resource.h"
#include "string.h"
#include "shell.h"
#include "path.h"

#include <shlobj.h>
#include <shlwapi.h>
#include <uxtheme.h>
#include "commctrlx.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace main
{

static int CALLBACK BrowseToFolderCB(HWND hWnd, UINT uMsg, LPARAM lParam, LPARAM pData);

struct BTFData
{
	tstring start;
	bool    jpepkg;
};

tstrings gMnuItms;

} // main namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::BrowseToFolder(HWND hWnd, LPCTSTR prompt, LPCTSTR start, bool create, bool jpepkg, tstring& path)
{
	BTFData dataCB;
	tchar   displayName[MAX_PATH];

	dataCB.start  = start;
	dataCB.jpepkg = jpepkg;

	UINT          flags  =   BIF_NEWDIALOGSTYLE | BIF_RETURNFSANCESTORS | BIF_RETURNONLYFSDIRS;
#ifdef  BIF_NONEWFOLDERBUTTON
	if( jpepkg )  flags |=   BIF_NONEWFOLDERBUTTON;
	if( !create ) flags |=   BIF_NONEWFOLDERBUTTON;
#endif
	tstring       ttlstr =   LoadText(prompt);
	BROWSEINFO    bi     = { hWnd, NULL, displayName, ttlstr.c_str(), flags, BrowseToFolderCB, (LPARAM)&dataCB, 0 };
	bool          ret    =   false;
	LPITEMIDLIST  pIDL   =   SHBrowseForFolder(&bi);

	if( pIDL )
	{
		tchar                     folder[4096] = _T("");
		SHGetPathFromIDList(pIDL, folder);
		path = folder;

		IMalloc*     pMalloc;
		SHGetMalloc(&pMalloc);
		pMalloc->Free(pIDL);
		pMalloc->Release();

		ret = true;
	}

	return ret;
}

// ----------------------------------------------------------------------------
static int CALLBACK main::BrowseToFolderCB(HWND hWnd, UINT uMsg, LPARAM lParam, LPARAM pData)
{
	BTFData* pBTFData = (BTFData*)pData;

	switch( uMsg )
	{
	case BFFM_INITIALIZED:
	case BFFM_SELCHANGED:
		{
			if( uMsg == BFFM_INITIALIZED && pBTFData )
			{
				bool okpath = pBTFData->start.size() && pBTFData->start[0] > _T(' ');

				// form own path since shell can't handle embedded relative paths

				if( okpath )
				{
					tchar                                           path[1024],  *file;
					GetFullPathName(pBTFData->start.c_str(), SIZEOF(path), path, &file);

					SendMessage(hWnd, BFFM_SETSELECTION, TRUE,  (LPARAM)path);
				}
				else
					SendMessage(hWnd, BFFM_SETSELECTION, FALSE, (LPARAM)pBTFData->start.c_str());
			}

			bool okay = true;

			if( pBTFData && pBTFData->jpepkg )
			{
				tstrings     jpes;
				tchar        path[MAX_PATH] = _T("");
				LPITEMIDLIST pIDL = (LPITEMIDLIST)lParam;

				okay = SHGetPathFromIDList(pIDL, path) == TRUE;
				okay = okay && _tcsicmp (path, gRuntime.wrkpath.c_str()) != 0;
				okay = okay && FindFiles(path, JPESHORT, jpes) && jpes.size() == 1 &&
					  (GetFileAttributes(jpes.front().c_str()) &  FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;

				if( okay )
				{
					jpes.clear();

					_tcscat(path, PATHSEP JPESHORT);

					okay = FindFiles(path, _T("JauntePE_jauntePE.ini"), jpes) && jpes.size() == 1 &&
						   (int)GetPrivateProfileInt(_T("Package"), _T("Type"), -2, jpes.front().c_str()) != -2;
				}

/*				if( okay )
				{
					okay = false;

					 tstring inam;
					ctstring jpeTag = JPEAPPNM _T(" Portable");

					if( FindFiles(path, _T("*.exe"), jpes) )
					{
						for( tstringIt it = jpes.begin(); it != jpes.end(); ++it )
						{
							version ver(*it);
							inam =  string::totstr(ver.GetInternalName());

							if( inam.compare(0, jpeTag.size(), jpeTag) == 0 )
							{
								okay = true;
								break;
							}
						}
					}
				}*/
			}

			SendMessage(hWnd, BFFM_ENABLEOK, 0, okay ? TRUE : FALSE);
		}
		break;
	}

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void main::CreateDirHierarchy(LPCTSTR path)
{
	tstring dir;
	tstring sdp = path;
	size_t  beg = 0, end;

	while( (end = sdp.find_first_of(PATHSEP, beg)) != tstring::npos )
	{
		dir = sdp.substr(0, end);
		CreateDirectory(dir.c_str(), NULL);
		beg = end + 1;
	}

	CreateDirectory(path, NULL);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void main::CreateJPEDirHierarchy(int folder)
{
	if( folder >= 0 )
	{
		tstring sub = GetJPESpecialFolder(folder);

		if( sub.size() )
		{
			tstring dir = gRuntime.wrkpath + JPESHPTH2;
			tstring pfd = dir + sub;
			size_t  beg = dir.size();
			size_t  end;

			if( beg < pfd.size() )
			{
				while( (end = pfd.find_first_of(PATHSEP, beg)) != tstring::npos )
				{
					dir += pfd.substr(beg, end-beg+1);
					CreateDirectory(dir.c_str(), NULL);
					beg  = end + 1;
				}

				CreateDirectory(pfd.c_str(), NULL);
			}
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetDlgCtlText(HWND hDlg, int ctlID)
{
	return GetWndText(GetDlgItem(hDlg, ctlID));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::IsAppThemed()
{
	return IsXPPlus() && ::IsAppThemed();
}

// ----------------------------------------------------------------------------
bool main::IsNTBased()
{
	OSVERSIONINFO vi = { sizeof(vi), 0, 0, 0, 0, 0 };
	GetVersionEx(&vi);
	return vi.dwPlatformId == VER_PLATFORM_WIN32_NT;
}

// ----------------------------------------------------------------------------
bool main::Is2KPlus()
{
	OSVERSIONINFO vi = { sizeof(vi), 0, 0, 0, 0, 0 };
	GetVersionEx(&vi);
	return (vi.dwMajorVersion >= 5);
}

// ----------------------------------------------------------------------------
bool main::IsXPPlus()
{
	OSVERSIONINFO vi = { sizeof(vi), 0, 0, 0, 0, 0 };
	GetVersionEx(&vi);
	return (vi.dwMajorVersion >  5) ||
		   (vi.dwMajorVersion == 5  && vi.dwMinorVersion > 0);
}

// ----------------------------------------------------------------------------
bool main::IsVistaPlus()
{
	OSVERSIONINFO vi = { sizeof(vi), 0, 0, 0, 0, 0 };
	GetVersionEx(&vi);
	return (vi.dwMajorVersion >= 6);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::Detokenize(ctstring& str, LPCTSTR app)
{
	return TokDetokEnize(str, app, false);
}

// ----------------------------------------------------------------------------
tstring main::Tokenize(ctstring& str, LPCTSTR app)
{
	return TokDetokEnize(str, app, true);
}

// ----------------------------------------------------------------------------
tstring main::TokDetokEnize(ctstring& str, LPCTSTR app, bool tokenize)
{
	tchar prg[ MAX_PATH],  sys[ MAX_PATH], win[ MAX_PATH];
	tchar drv[_MAX_DRIVE], dir[_MAX_DIR],  fnm[_MAX_FNAME], adir[MAX_PATH];

	tstring ret = str;

	if( app )
	{
		string::split(app, drv, dir, fnm, NULL);
		_sntprintf(adir, SIZEOF(adir), _T("%s%s"), drv, dir);
		adir[_tcslen(adir)-1] = _T('\0'); // get rid of trailing slash
	}

	SHGetSpecialFolderPath(NULL, prg, CSIDL_PROGRAM_FILES, FALSE);
	GetSystemDirectory (sys, SIZEOF(sys));
	GetWindowsDirectory(win, SIZEOF(win));

//	LPCTSTR  tokens[] = { _T("%ProgramFiles%"), _T("%System%"), _T("%Windows%"), _T("%appdrive%"), _T("%appdir%"), _T("%appname%") };
//	LPCTSTR  values[] = { prg,                  sys,            win,             drv,              adir,           fnm };
	LPCTSTR  tokens[] = { _T("%ProgramFiles%"), _T("%System%"), _T("%Windows%") };
	LPCTSTR  values[] = { prg,                  sys,            win };
	int      numtok   =   SIZEOF(tokens) - (app ? 0 : 3);
	LPCTSTR* fnds     =   tokenize ? values : tokens;
	LPCTSTR* reps     =   tokenize ? tokens : values;

	for( size_t t = 0; t < SIZEOF(tokens); t++ )
		ret = Tokenize(ret, fnds[t], reps[t]);

	return ret;
}

// ----------------------------------------------------------------------------
tstring main::Tokenize(ctstring& str, LPCTSTR fnd, LPCTSTR rep)
{
	tstring ret = str;

	if( ret.size() && fnd && *fnd && rep )
	{
		size_t  l =  tstring::npos;
		size_t  n = _tcslen (fnd);
		while( (l =  ret.find(fnd)) != tstring::npos )
			ret.replace(l, n, rep);
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void main::GetIniSects(BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings& sects)
{
	tstrings dummy;
	GetIniSectVals(NULL, pIni, nIni, iniPath, sects, dummy);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetIniSectVal(LPCTSTR sect, LPCTSTR key, BYTE* pIni, int nIni)
{
	tstring  ret;
	tstrings keys, vals;

	GetIniSectVals(sect, pIni, nIni, NULL, keys, vals);

	for( size_t k = 0; k < keys.size(); k++ )
	{
		if( _tcsicmp(keys[k].c_str(), key) == 0 )
		{
			ret = vals[k];
			break;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
void main::GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, keyvals& kvs)
{
	kvs.clear();

	tstrings keys, vals;
	GetIniSectVals(sect, pIni, nIni, iniPath, keys, vals);

	tstringIt kIt = keys.begin();
	tstringIt vIt = vals.begin();

	for( ; kIt != keys.end(); ++kIt, ++vIt )
		kvs.insert(keyvalVT(*kIt, *vIt));
}

// ----------------------------------------------------------------------------
void main::GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, jpeKeyVal* jkvs, int njkvs)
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
}

// ----------------------------------------------------------------------------
void main::GetIniSectVals(LPCTSTR sect, BYTE* pIni, int nIni, LPCTSTR iniPath, tstrings& keys, tstrings& vals, bool all)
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
				astring asect = string::WCharToChar(sect);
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
							keys.push_back(string::CharToWChar(text+b));
							vals.push_back(string::CharToWChar(eq  +1));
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
				int  b;
				for( b = 0; b < size; b++ )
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
					line = string::CharToWChar(text+b);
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
	#ifndef _strspnp
	#define _strspnp(_cpc1, _cpc2) ((*((_cpc1)+strspn(_cpc1,_cpc2))) ? ((_cpc1)+strspn(_cpc1,_cpc2)) : NULL)
	#endif

	while( *k )
	{
		s = _tcslen(k);

		if( sect )
		{
//			if( (e = _tcschr(k, _T('='))) && (v = _tcsspnp(e+1, _T(" \t"))) && *v )
			if( e = _tcschr(k, _T('=')) )
			{
				if( (all && (v = e+1)) || (!all && (v = _tcsspnp(e+1, _T(" \t"))) && *v) )
				{
					*e = _T('\0');
					keys.push_back(k);
					vals.push_back(v);
				}
			}
		}
		else
		{
			keys.push_back(k);
		}

		k += s + 1;
	}

	delete [] data;
}

// ----------------------------------------------------------------------------
void main::GetIniSects(BYTE* pIni, int nIni, tstrings& keys)
{
	if( !pIni || !nIni ) return;

	LPSTR  text = (LPSTR)(new BYTE[nIni]);
	memcpy(text, pIni, nIni);

	int  b;
	for( b = 0; b < nIni; b++ )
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
		line = string::CharToWChar(text+b);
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
}

// ----------------------------------------------------------------------------
void main::GetIniSectsVals(BYTE* pIni, int nIni, iniData& data)
{
	if( !pIni || !nIni ) return;

	LPTSTR text = (LPTSTR)(new tchar[nIni]);
	memcpy(text, pIni, nIni*sizeof(tchar));

	int  p;
	for( p = 0; p < nIni; p++ )
	{
		if( text[p] < _T(' ') )
			text[p] = _T('\0');
	}

	array<LPTSTR> lines;
	int           s;

	p = 0;
	while( p < nIni )
	{
		s  = _tcslen(text+p);
		if( s ) lines.push_back(text+p);
		p += s + 1;
	}

	LPTSTR   b, e;
	sectData datum;
	sectVal  keyval;
	tstring  line;

	for( array<LPTSTR>::iterator lIt = lines.begin(); lIt != lines.end(); ++lIt )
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

			if( (s > 2) && (b[0] != _T(';')) && ((e = _tcsrchr(b, _T('='))) != NULL) )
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
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetJPERegKeyName(HKEY hKey, bool friendly, bool abbrev)
{
	static HKEY    hKeys[] = {     HKEY_CLASSES_ROOT,       HKEY_CURRENT_CONFIG,       HKEY_CURRENT_USER,       HKEY_LOCAL_MACHINE,       HKEY_USERS   };
	static LPCTSTR keyls[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_CONFIG"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS") };
	static LPCTSTR keyfs[] = { _T("Classes Root"),      _T("Current Config"),      _T("Current User"),      _T("Local Machine"),      _T("Users")      };
	static LPCTSTR keyss[] = { _T("HKCR"),              _T("HKCC"),                _T("HKCU"),              _T("HKLM"),               _T("HKU")        };

	tstring ret;

	for( size_t k = 0; k < SIZEOF(hKeys); k++ )
	{
		if( hKey == hKeys[k] )
		{
			ret   = friendly ? keyfs[k]            : (abbrev ? keyss[k] : keyls[k]);
			ret   = friendly ? main::LoadText(ret) : ret;
			break;
		}
	}

	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetJPESpecialFolder(int folder, bool retvirt)
{
	// default redirected special folder relative paths
	// taken from jauntePE dll's portaWFS::SetWFSA function

#define USENEWSFMAPPING
#ifdef  USENEWSFMAPPING
	static LPCTSTR relPaths[] =
	{
		_T("CDrive\\Users\\User\\Desktop"),                           // 00  0
		_T("Internet"),                                               // 01  1
		_T("CDrive\\Users\\User\\StartMenu\\Programs"),               // 02  2
		_T("Computer\\Controls"),                                     // 03  3
		_T("Computer\\Printers"),                                     // 04  4
		_T("CDrive\\Users\\User\\Documents"),                         // 05  5
		_T("CDrive\\Users\\User\\Favorites"),                         // 06  6
		_T("CDrive\\Users\\User\\StartMenu\\Programs\\Startup"),      // 07  7
		_T("CDrive\\Users\\User\\Recent"),                            // 08  8
		_T("CDrive\\Users\\User\\SendTo"),                            // 09  9
		_T("CDrive\\Users\\User\\Desktop\\RecycleBin"),               // 0a 10
		_T("CDrive\\Users\\User\\StartMenu"),                         // 0b 11
		_T("CDrive\\Users\\User\\Documents"),                         // 0c 12
		_T("CDrive\\Users\\User\\Documents\\Music"),                  // 0d 13
		_T("CDrive\\Users\\User\\Documents\\Video"),                  // 0e 14
		_T("Unknown"),                                                // 0f 15
		_T("CDrive\\Users\\User\\Desktop"),                           // 10 16
		_T("Drives"),                                                 // 11 17
		_T("Network"),                                                // 12 18
		_T("CDrive\\Users\\User\\NetHood"),                           // 13 19
		_T("CDrive\\Windows\\Fonts"),                                 // 14 20
		_T("CDrive\\Users\\User\\Templates"),                         // 15 21
		_T("CDrive\\Users\\Common\\StartMenu"),                       // 16 22
		_T("CDrive\\Users\\Common\\StartMenu\\Programs"),             // 17 23
		_T("CDrive\\Users\\Common\\StartMenu\\Programs\\Startup"),    // 18 24
		_T("CDrive\\Users\\Common\\Desktop"),                         // 19 25
		_T("CDrive\\Users\\User\\AppData"),                           // 1a 26
		_T("CDrive\\Users\\User\\PrintHood"),                         // 1b 27
		_T("CDrive\\Users\\User\\Local\\AppData"),                    // 1c 28
		_T("CDrive\\Users\\Alt\\Startup"),                            // 1d 29
		_T("CDrive\\Users\\Common\\Alt\\Startup"),                    // 1e 30
		_T("CDrive\\Users\\Common\\Favorites"),                       // 1f 31
		_T("CDrive\\Users\\User\\Local\\INetCache"),                  // 20 32
		_T("CDrive\\Users\\User\\Cookies"),                           // 21 33
		_T("CDrive\\Users\\User\\Local\\History"),                    // 22 34
		_T("CDrive\\Users\\Common\\AppData"),                         // 23 35
		_T("CDrive\\Windows"),                                        // 24 36
		_T("CDrive\\Windows\\System"),                                // 25 37
		_T("CDrive\\ProgramFiles"),                                   // 26 38
		_T("CDrive\\Users\\User\\Documents\\Pictures"),               // 27 39
		_T("CDrive\\Users\\User"),                                    // 28 40
		_T("CDrive\\Windows\\System"),                                // 29 41
		_T("CDrive\\ProgramFiles"),                                   // 2a 42
		_T("CDrive\\ProgramFiles\\Common"),                           // 2b 43
		_T("CDrive\\ProgramFiles\\Common"),                           // 2c 44
		_T("CDrive\\Users\\Common\\Templates"),                       // 2d 45
		_T("CDrive\\Users\\Common\\Documents"),                       // 2e 46
		_T("CDrive\\Users\\Common\\StartMenu\\Programs\\AdminTools"), // 2f 47
		_T("CDrive\\Users\\User\\StartMenu\\Programs\\AdminTools"),   // 30 48
		_T("Connections"),                                            // 31 49
		_T("Unknown"),                                                // 32 50
		_T("Unknown"),                                                // 33 51
		_T("Unknown"),                                                // 34 52
		_T("CDrive\\Users\\Common\\Documents\\Music"),                // 35 53
		_T("CDrive\\Users\\Common\\Documents\\Pictures"),             // 36 54
		_T("CDrive\\Users\\Common\\Documents\\Video"),                // 37 55
		_T("CDrive\\Windows\\Resources"),                             // 38 56
		_T("CDrive\\Users\\User\\Local\\Resources"),                  // 39 57
		_T("CDrive\\Users\\Common\\OEM"),                             // 3a 58
		_T("CDrive\\Users\\User\\Local\\AppData\\CDBurnArea"),        // 3b 59
		_T("Unknown"),                                                // 3c 60
		_T("ComputersNearMe"),                                        // 3d 61
		_T("CDrive\\Users")                                           // 3e 62
	};
#else // USENEWSFMAPPING
	static LPCTSTR relPaths[] =
	{
		_T("User\\Desktop"),                            // 00  0
		_T("Internet"),                                 // 01  1
		_T("User\\StartMenu\\Programs"),                // 02  2
		_T("Computer\\Controls"),                       // 03  3
		_T("Computer\\Printers"),                       // 04  4
		_T("User\\Documents"),                          // 05  5
		_T("User\\Favorites"),                          // 06  6
		_T("User\\StartMenu\\Programs\\Startup"),       // 07  7
		_T("User\\Recent"),                             // 08  8
		_T("User\\SendTo"),                             // 09  9
		_T("Desktop\\RecycleBin"),                      // 0a 10
		_T("User\\StartMenu"),                          // 0b 11
		_T("User\\Documents"),                          // 0c 12
		_T("User\\Documents\\Music"),                   // 0d 13
		_T("User\\Documents\\Video"),                   // 0e 14
		_T("Unknown"),                                  // 0f 15
		_T("User\\Desktop"),                            // 10 16
		_T("Drives"),                                   // 11 17
		_T("Network"),                                  // 12 18
		_T("User\\NetHood"),                            // 13 19
		_T("Windows\\Fonts"),                           // 14 20
		_T("User\\Templates"),                          // 15 21
		_T("Common\\StartMenu"),                        // 16 22
		_T("Common\\StartMenu\\Programs"),              // 17 23
		_T("Common\\StartMenu\\Programs\\Startup"),     // 18 24
		_T("Common\\Desktop"),                          // 19 25
		_T("User\\AppData"),                            // 1a 26
		_T("User\\PrintHood"),                          // 1b 27
		_T("User\\Local\\AppData"),                     // 1c 28
		_T("Alt\\Startup"),                             // 1d 29
		_T("Common\\Alt\\Startup"),                     // 1e 30
		_T("Common\\Favorites"),                        // 1f 31
		_T("User\\Local\\INetCache"),                   // 20 32
		_T("User\\Cookies"),                            // 21 33
		_T("User\\Local\\History"),                     // 22 34
		_T("Common\\AppData"),                          // 23 35
		_T("Windows"),                                  // 24 36
		_T("Windows\\System"),                          // 25 37
		_T("ProgramFiles"),                             // 26 38
		_T("User\\Documents\\Pictures"),                // 27 39
		_T("User"),                                     // 28 40
		_T("Windows\\System"),                          // 29 41
		_T("ProgramFiles"),                             // 2a 42
		_T("ProgramFiles\\Common"),                     // 2b 43
		_T("ProgramFiles\\Common"),                     // 2c 44
		_T("Common\\Templates"),                        // 2d 45
		_T("Common\\Documents"),                        // 2e 46
		_T("Common\\StartMenu\\Programs\\AdminTools"),  // 2f 47
		_T("User\\StartMenu\\Programs\\AdminTools"),    // 30 48
		_T("Connections"),                              // 31 49
		_T("Unknown"),                                  // 32 50
		_T("Unknown"),                                  // 33 51
		_T("Unknown"),                                  // 34 52
		_T("Common\\Documents\\Music"),                 // 35 53
		_T("Common\\Documents\\Pictures"),              // 36 54
		_T("Common\\Documents\\Video"),                 // 37 55
		_T("Windows\\Resources"),                       // 38 56
		_T("User\\Local\\Resources"),                   // 39 57
		_T("Common\\OEM"),                              // 3a 58
		_T("User\\Local\\AppData\\CDBurnArea"),         // 3b 59
		_T("Unknown"),                                  // 3c 60
		_T("ComputersNearMe"),                          // 3d 61
		_T("")                                          // 3e 62
	};
#endif // USENEWSFMAPPING
//	static int virts[] = { 1, 3, 4, 10, 17, 18, 49, 61 };
	static int virts[] = { 1, 3, 4, 10, 12, 15, 17, 18, 49, 50, 51, 52, 57, 58, 60, 61 };

	tstring ret;

	if( folder >= 0 && folder < (int)SIZEOF(relPaths) )
	{
		ret     = relPaths[folder];

		if( !retvirt )
		{
			for( size_t v = 0; v < SIZEOF(virts); v++ )
			{
				if( virts[v] == folder )
				{
					ret = _T("");
					break;
				}
			}
		}
	}

	return  ret;
}

// ----------------------------------------------------------------------------
int main::GetJPESpecialFolder(ctstring& path, bool exact)
{
	int     ret  = -1;
	tstring jpep =  gRuntime.wrkpath + JPESHPTH2;

	if( _tcsnicmp(path.c_str(), jpep.c_str(), jpep.size()) == 0 )
	{
		tstring fold;
		size_t  size, len = 0;

		jpep = path.substr(jpep.size());

		for( int f = 0; f < 256; f++ )
		{
			fold = GetJPESpecialFolder(f);
			size = fold.size();

			if( size && _tcsnicmp(jpep.c_str(), fold.c_str(), size) == 0 )
			{
				if( size > len )
				{
					if( exact )
					{
						if( size == jpep.size() )
						{
							ret  =  f;
							break;
						}
					}
					else
					{
						len = size;
						ret = f;
					}
				}
			}
		}
	}

	ret = shell::GetSpecialFolderGood(ret);

	return ret;
}

// ----------------------------------------------------------------------------
int main::GetJPESpecialFolder(ctstring& path, tstring& subf)
{
	int fold  =  GetJPESpecialFolder(path);
	if( fold != -1 )
	{
		tstring  jpep = gRuntime.wrkpath + JPESHPTH2;
		tstring  spcl = GetJPESpecialFolder(fold);
		subf          = path.substr(jpep.size()+spcl.size());
	}

	return fold;
}

// ----------------------------------------------------------------------------
int main::GetJPESpecialFolderName(ctstring& name)
{
	int ret = -1;

	for( int f = 0; f < 256; f++ )
	{
		if( GetJPESpecialFolder(f) == name )
		{
			ret = f;
			break;
		}
	}

	ret = shell::GetSpecialFolderGood(ret);

	return ret;
}

// ----------------------------------------------------------------------------
tstring main::GetJPESpecialFolderPath(ctstring& path)
{
	tstring fold;
	tstring retp = path;
	tstring jpep = gRuntime.wrkpath + JPESHPTH2;

	if( _tcsnicmp(path.c_str(), jpep.c_str(), jpep.size()) == 0 )
	{
		tstring fold;
		size_t  size, len = 0;

		jpep = path.substr(jpep.size());

		for( int f = 0; f < 256; f++ )
		{
			fold = GetJPESpecialFolder(f);
			size = fold.size();

			if( size && _tcsnicmp(jpep.c_str(), fold.c_str(), size) == 0 )
			{
				if( size > len )
				{
					len  = size;
					retp = fold;
				}
			}
		}
	}

	return retp;
}

// ----------------------------------------------------------------------------
tstrings main::GetJPESpecialFolderSubs(int folder, bool full, array<int>& sfns, tstrings* names, bool abbrev, bool getall, bool virts)
{
	tstrings rets;
	tstring  fold, name, ret;
	tstring  spath = GetJPESpecialFolder(folder);
	tstring  fpath = gRuntime.wrkpath + JPESHPTH + (spath.size() ? PATHSEP + spath : _T(""));
	size_t   ssize = spath.size(), size, next;

	for( int f = 0; f < 256; f++ )
	{
		fold = GetJPESpecialFolder(f, virts);
		size = fold.size();

		if( size > ssize && (!ssize || _tcsnicmp(spath.c_str(), fold.c_str(), ssize) == 0) )
		{
			name = ssize ? fold.substr(ssize+1) : fold;
			next = name.find(PATHSEP);

			if( next != tstring::npos && getall )
			{
				name  = name.substr(0, next);
				next  = name.find(PATHSEP);
			}

			if( next == tstring::npos )
			{
				ret  =  full ? fpath + PATHSEP : _T("");
				ret +=  name;

				if( std::find(rets.begin(), rets.end(), ret) == rets.end() )
				{
					rets.push_back(ret);
					sfns.push_back(f);

					if( names )
						names->push_back(shell::GetSpecialFolder(f, abbrev));
				}
			}
		}
	}

	return rets;
}

// ----------------------------------------------------------------------------
tstring main::GetJPESpecialFolderSyst(ctstring& path, bool exact, bool abbrev, int* spcl, tstring* subf)
{
	tstring fold;
	tstring retp = path;
	tstring jpep = gRuntime.wrkpath + JPESHPTH2;

	if( spcl ) *spcl = -1;
	if( subf ) *subf = _T("");

	if( _tcsnicmp(path.c_str(), jpep.c_str(), jpep.size()) == 0 )
	{
		tstring fold;
		size_t  size, len = 0;

		jpep = path.substr(jpep.size());

		for( int f = 0; f < 256; f++ )
		{
			fold = GetJPESpecialFolder(f);
			size = fold.size();

			if( exact )
			{
				if( size && _tcsicmp(jpep.c_str(), fold.c_str()) == 0 )
				{
					if( size > len )
					{
						len  = size;
						retp = main::LoadText(shell::GetSpecialFolder(f, abbrev));

						if(  spcl )
							*spcl = f;
					}
				}
			}
			else
			{
				if( size && _tcsnicmp(jpep.c_str(), fold.c_str(), size) == 0 )
				{
					if( size > len )
					{
						len  = size;
						retp = main::LoadText(shell::GetSpecialFolder(f, abbrev));

						if(  spcl )
							*spcl = f;
						if(  subf )
							*subf = jpep.substr(fold.size());
					}
				}
			}
		}
	}

	return retp;
}

// ----------------------------------------------------------------------------
tstring main::GetJPESpecialFolderSystSubf(ctstring& path, tstring* tpath)
{
	tstring retp = path, subf;
	int     fold = GetJPESpecialFolder(path, subf);

	if( fold != -1 )
	{
		tstring spcl = shell::GetSpecialFolderPath(fold);

		if( spcl.size() )
			retp = spcl + subf;

		if( tpath )
		{
			*tpath = string::totstr(fold);

			if( subf.size() )
				*tpath = _T("%") + *tpath + _T("%") + subf;
		}
	}
	else
	{
		tstring jpep = gRuntime.wrkpath + JPESHPTH2;

		if( _tcsnicmp(path.c_str(), jpep.c_str(), jpep.size()) == 0 )
		{
			subf           = path.substr(jpep.size());
			size_t    slen = subf.size(), vlen;
			tstringIt kit  = gRuntime.package.wfspclk.begin();
			tstringIt vit  = gRuntime.package.wfspclv.begin();

			for( ; kit != gRuntime.package.wfspclk.end(); ++kit, ++vit )
			{
				vlen = vit->size();

				if( slen >= vlen )
				{
					if( _tcsnicmp(subf.c_str(), vit->c_str(), vlen) == 0 )
					{
						if( slen == vlen )
							retp = *kit;
						else
						if( slen >  vlen && subf[vlen] == PATHSEPC )
							retp = *kit + subf.substr(vlen+1);

						break;
					}
				}
			}
		}
	}

	return retp;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetSpecialFolderPathDetokenize(ctstring& path, bool syspath)
{
	tstring ret = path, token;

	if( path.size() )
	{
		tchar                                 exp[4096];
		ExpandEnvironmentStrings(ret.c_str(), exp, SIZEOF(exp));
		ret = exp;
		if( ret != path )
			bool breakit = true;

		for( size_t s = 0; s < 256; s++ )
		{
			token = string::totstr((int)s);

			if( path == token )
			{
				if( syspath )
					ret = shell::GetSpecialFolderPath(s);
				else
					ret = shell::GetSpecialFolder(s, false);
				break;
			}
			else
			if( path[0] == _T('%') )
			{
				token = _T("%") + token + _T("%");

				if( _tcsnicmp(path.c_str(), token.c_str(), token.size()) == 0 )
				{
					if( syspath )
						ret = shell::GetSpecialFolderPath(s);
					else
						ret = shell::GetSpecialFolder(s, false);

					ret += path.substr(token.size());
					break;
				}
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring main::GetSpecialFolderPathTokenize(ctstring& path)
{
	tstring sfp;
	size_t  slen;

	tstring ret  = path;
	size_t  plen = path.size();

	if( plen )
	{
		for( size_t s = 0; s < 256; s++ )
		{
			sfp  = shell::GetSpecialFolderPath(s);
			slen = sfp.size();

			if( slen && plen >= slen && _tcsnicmp(path.c_str(), sfp.c_str(), slen) == 0 )
			{
				ret = string::totstr((int)s);

				if( plen >  slen )
					ret  = _T("%") + ret + _T("%") + path.substr(slen);

				break;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
void main::GetSpecialFolderPaths(tstrings& paths)
{
	for( size_t p = 0; p < paths.size(); p++ )
		paths[p]  = GetSpecialFolderPathDetokenize(paths[p]);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT CALLBACK GOFNHookProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( uMsg == WM_INITDIALOG )
	{
		HWND hCtrl;

		if(  hCtrl = GetDlgItem(GetParent(hDlg), cmb2) ) // dropdown combobox for path hierarchy
			 EnableWindow(hCtrl, FALSE);

		hCtrl = NULL;
		while( hCtrl = FindWindowEx(GetParent(hDlg), hCtrl, _T("ToolbarWindow32"), NULL) )
			 EnableWindow(hCtrl, FALSE);
	}

	return 1;
}

// ----------------------------------------------------------------------------
tstring main::GetOpenFile(HWND hWnd, LPCTSTR* typs, LPCTSTR* exts, int numExt, LPCTSTR title, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly, bool jpeOnly)
{
    size_t       len;
	OPENFILENAME ofn;
	#define      FSIZE          MAX_PATH*100
	tchar*       file         = new tchar[FSIZE];
	tchar*       fileName     = new tchar[FSIZE];
	LPCTSTR      filterToken  = _T("@");
	tchar        filter[1024] = _T("");
	tstring      path         = _T("");

	*file       = _T('\0');
	*fileName   = _T('\0');
	fileNameStr = _T("");

	for( int e = 0; e < numExt; e++ )
	{
	    len = _tcslen(filter);
		_sntprintf(filter+len, SIZEOF(filter)-len, _T("%s%s%s%s%s"),
				   main::LoadText(typs[e]).c_str(), filterToken, exts[e], filterToken,
				   e == numExt-1 ? filterToken : _T(""));
	}

	LPTSTR  f  =  filter;

	while( *f )
	{
		if( *f == filterToken[0] )
			*f = _T('\0');
		f++;
	}

	ZeroMemory(&ofn, sizeof(ofn));

	tstring ttlstr      = main::LoadText(title);

//#ifdef _WIN2K
//	ofn.lStructSize     = OSVersion() >= osWin2K ? sizeof(ofn) : OPENFILENAME_SIZE_VERSION_400;
//	ofn.lStructSize     = OPENFILENAME_SIZE_VERSION_400;
//#else
	ofn.lStructSize     = sizeof(ofn);
//#endif

	ofn.hwndOwner       = hWnd;
	ofn.lpstrFilter     = filter;
	ofn.lpstrFile       = file;
	ofn.nMaxFile        = FSIZE;
	ofn.lpstrFileTitle  = fileName;
	ofn.nMaxFileTitle   = FSIZE;
	ofn.lpstrInitialDir = initialDir.size() ? initialDir.c_str()   : NULL;
	ofn.lpstrTitle      = ttlstr.c_str();

//	ofn.Flags           = OFN_ENABLEHOOK    | OFN_ENABLESIZING     | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	ofn.Flags           = OFN_ENABLESIZING  | OFN_EXPLORER         | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	ofn.Flags          |= multiple          ? OFN_ALLOWMULTISELECT : 0;
#ifdef _WIN2K
	ofn.Flags          |= OFN_DONTADDTORECENT;
#endif

//	ofn.lpfnHook        = GetFNHookProc;
	ofn.lpfnHook        = NULL;

	if( jpeOnly )
	{
		ofn.Flags      |= OFN_ENABLEHOOK;
		ofn.lpfnHook    = GOFNHookProc;
	}

	if( readOnly )
		ofn.Flags |= OFN_HIDEREADONLY;

	if( ofn.lpstrInitialDir == NULL )
	{
		tchar                        dtopPath[MAX_PATH];
//		SHGetSpecialFolderPath(NULL, dtopPath, CSIDL_DESKTOP, FALSE);
		SHGetSpecialFolderPath(NULL, dtopPath, CSIDL_DESKTOPDIRECTORY, FALSE);

		initialDir          = dtopPath;
		ofn.lpstrInitialDir = initialDir.c_str();
	}

	if( GetOpenFileName(&ofn) )
	{
		tchar curDir[MAX_PATH];
		GetCurrentDirectory(SIZEOF(curDir), curDir);

		if( multiple )
		{
			path     = _T("");
			tchar* p =  file + _tcslen(file) + 1;

			if( !(*p) )
			{
				path =  tstring(_T("\"")) + file + _T("\"");
			}
			else
			{
				while( *p )
				{
					if( path.size() ) path += _T(" ");

					path +=  tstring(_T("\"")) + file + PATHSEP + p + _T("\"");
					p    += _tcslen(p) + 1;
				}
			}
		}
		else
			path = file;

		initialDir  = curDir;
		fileNameStr = fileName;
	}

	delete [] file;
	delete [] fileName;

	return tstring(path);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT CALLBACK GSFNHookProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( uMsg == WM_INITDIALOG )
	{
		HWND hCtrl;

		if(  hCtrl = GetDlgItem(GetParent(hDlg), cmb1) ) // "Save as type:" combo box
			 EnableWindow(hCtrl, FALSE);

		if(  hCtrl = GetDlgItem(GetParent(hDlg), stc3) ) // "File name:" static control
			 SetWindowText(hCtrl, _T("Folder name:"));
	}

	return 1;
}

// ----------------------------------------------------------------------------
tstring main::GetSaveFile(HWND hWnd, LPCTSTR* typs, LPCTSTR* exts, int numExt, LPCTSTR title, bool multiple, tstring& initialDir, tstring& fileNameStr, bool readOnly)
{
    size_t       len;
	OPENFILENAME ofn;
	#define      FSIZE          MAX_PATH*100
	tchar*       file         = new tchar[FSIZE];
	tchar*       fileName     = new tchar[FSIZE];
	LPCTSTR      filterToken  = _T("@");
	tchar        filter[1024] = _T("");
	tstring      path         = _T("");

	_tcscpy(file, fileNameStr.c_str());

//	*file       = _T('\0');
	*fileName   = _T('\0');
	fileNameStr = _T("");

	for( int e = 0; e < numExt; e++ )
	{
	    len = _tcslen(filter);
		_sntprintf(filter+len, SIZEOF(filter)-len, _T("%s%s%s%s%s"),
				   typs[e], filterToken, exts[e], filterToken,
				   e == numExt-1 ? filterToken : _T(""));
	}

	LPTSTR  f  =  filter;

	while( *f )
	{
		if( *f == filterToken[0] )
			*f = _T('\0');
		f++;
	}

	ZeroMemory(&ofn, sizeof(ofn));

	tstring ttlstr      = main::LoadText(title);

//#ifdef _WIN2K
//	ofn.lStructSize     = OSVersion() >= osWin2K ? sizeof(ofn) : OPENFILENAME_SIZE_VERSION_400;
//	ofn.lStructSize     = OPENFILENAME_SIZE_VERSION_400;
//#else
	ofn.lStructSize     = sizeof(ofn);
//#endif

	ofn.hwndOwner       = hWnd;
	ofn.lpstrFilter     = filter;
	ofn.lpstrFile       = file;
	ofn.nMaxFile        = FSIZE;
	ofn.lpstrFileTitle  = fileName;
	ofn.nMaxFileTitle   = FSIZE;
	ofn.lpstrInitialDir = initialDir.size() ? initialDir.c_str()   : NULL;
	ofn.lpstrTitle      = ttlstr.c_str();

//	ofn.Flags           = OFN_ENABLEHOOK    | OFN_ENABLESIZING     | OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
//	ofn.Flags           = OFN_ENABLESIZING  | OFN_EXPLORER         | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST;
	ofn.Flags           = OFN_ENABLESIZING  | OFN_EXPLORER         | OFN_NOCHANGEDIR;
	ofn.Flags          |= multiple          ? OFN_ALLOWMULTISELECT : 0;
#ifdef _WIN2K
	ofn.Flags          |= OFN_DONTADDTORECENT;
#endif

//	ofn.lpfnHook        = GetFNHookProc;
	ofn.lpfnHook        = NULL;

	ofn.Flags          |= OFN_ENABLEHOOK;
	ofn.lpfnHook        = GSFNHookProc;

	if( readOnly )
		ofn.Flags |= OFN_HIDEREADONLY;

	if( ofn.lpstrInitialDir == NULL )
	{
		tchar                        dtopPath[MAX_PATH];
//		SHGetSpecialFolderPath(NULL, dtopPath, CSIDL_DESKTOP, FALSE);
		SHGetSpecialFolderPath(NULL, dtopPath, CSIDL_DESKTOPDIRECTORY, FALSE);

		initialDir          = dtopPath;
		ofn.lpstrInitialDir = initialDir.c_str();
	}

	if( GetSaveFileName(&ofn) )
	{
		tchar curDir[MAX_PATH];
		GetCurrentDirectory(SIZEOF(curDir), curDir);

		if( multiple )
		{
			path     = _T("");
			tchar* p =  file + _tcslen(file) + 1;

			if( !(*p) )
			{
				path =  file;
			}
			else
			{
				while( *p )
				{
					if( path.size() ) path += _T(" ");

					path +=  tstring(_T("\"")) + file + PATHSEP + p + _T("\"");
					p    += _tcslen(p) + 1;
				}
			}
		}
		else
			path = file;

		initialDir  = curDir;
		fileNameStr = fileName;
	}

	delete [] file;
	delete [] fileName;

	return tstring(path);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::GetWndText(HWND hWnd)
{
	int     size = GetWindowTextLength(hWnd);
	tchar*  text = new tchar[size+2];
	tstring str;

	if( GetWindowText(hWnd, text, size+1) ) str = text;
	delete [] text;

	return str;
}

// ----------------------------------------------------------------------------
void main::SetWndText(HWND hWnd)
{
	tstring sProp = gRuntime.appname + _T("WndTxt");
	int     index = (int)GetProp(hWnd, sProp.c_str());
	tstring text;

	if( index )
	{
		text  = gWndTxts[index-1];
	}
	else
	{
		text  = GetWndText(hWnd);
		index = gWndTxts.size() + 1;
		SetProp(hWnd, sProp.c_str(), (HANDLE)index);
		gWndTxts.push_back(text);
	}

	if( text.size() )
	{
		text = LoadText(text);
		::SetWindowText(hWnd, text.c_str());
	}
}

// ----------------------------------------------------------------------------
void main::SetWndText(HWND hWnd, LPCTSTR text)
{
	tstring sProp = gRuntime.appname + _T("WndTxt");
	int     index = (int)GetProp(hWnd, sProp.c_str());

	if( index )
		gWndTxts[index-1] = text;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring main::ConvText(ctstring& txt, ctstring* sis, ctstring* sos, int cnt)
{
	tstring ret = txt;

	for( int s = 0; s < cnt; s++ )
	{
		size_t  i = tstring::npos;
		while( (i = ret.find(sis[s])) != tstring::npos )
			ret.replace(i, sis[s].size(), sos[s]);
	}

	return ret;
}

// ----------------------------------------------------------------------------
tstring main::LoadText(LPCTSTR txt)
{
	static ctstring  sis[] = { _T("\\n"), _T("\\N"), _T("\\r"), _T("\\R") };
	static ctstring  sos[] = { _T("\n"),  _T("\n"),  _T("\r"),  _T("\r")  };
	static const int cnt   =   SIZEOF(sis);

	tstring  ret = ConvText(txt, sos, sis, cnt);
	keyvalIt it  = gLocales.find(ret);

	if( it != gLocales.end() )
		ret = it->second;

	return ConvText(ret, sis, sos, cnt);
}

// ----------------------------------------------------------------------------
tstring main::LoadText(ctstring& txt)
{
	return LoadText(txt.c_str());
}

// ----------------------------------------------------------------------------
tstring main::LoadText(UINT tid)
{
	tstring  ret;
//	tstring  nbr = string::totstr((ulong)tid);
	tstring  nbr = string::totstr((int)tid);
	keyvalIt it  = gStrings.find (nbr);

	if( it != gStrings.end() )
		ret = it->second;
	else
	{
		const int len = 32767;
		tchar*    str = new tchar[len+1];
		*str          = _T('\0');
		bool      ok1 = LoadString(gRuntime.hModule, tid, str, len) > 0;
		ret           = str;
		delete []       str;
	}

	return LoadText(ret);
}

// ----------------------------------------------------------------------------
void main::LoadText(HMENU hMenu)
{
	size_t  tab;
	tstring str, key;
	tchar   txt[1024];

	int          n   =   GetMenuItemCount(hMenu);
	MENUITEMINFO mii = { sizeof(mii), MIIM_DATA | MIIM_ID | MIIM_TYPE, 0, 0, 0, NULL, NULL, NULL, 0, txt, SIZEOF(txt), 0 };

	for( int i = 0; i < n; i++ )
	{
		mii.dwTypeData = txt;
		mii.cch        = SIZEOF(txt);

		if( !GetMenuItemInfo(hMenu, i, TRUE, &mii) || !mii.cch ) continue;
		if( mii.wID >= IDC_PACKAGE_1 && mii.wID < IDC_PACKAGE_1+gProps.recents.size() ) continue;

		if( mii.dwItemData )
		{
			_tcscpy(txt, gMnuItms[mii.dwItemData-1].c_str());
		}
		else
		{
			gMnuItms.push_back(txt);
			mii.dwItemData = gMnuItms.size();
		}

		str = txt;
		tab = str.find(_T("\t"));

		if( tab == tstring::npos )
			str =  LoadText(str);
		else
		{
			key =  str.substr(tab);
			str =  str.substr(0, tab);
//			str =  LoadText(str) + _T("\t") + key;
			str =  LoadText(str) + key;
		}

		_tcscpy(txt, str.c_str());

		SetMenuItemInfo(hMenu, i, TRUE, &mii);

		if( GetSubMenu(hMenu, i) )
			LoadText(GetSubMenu(hMenu, i));
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::CleanDir(HWND hDlg, LPCTSTR path, LPCTSTR match, bool showWait, bool showUI)
{
	tchar   from[MAX_PATH+1];
	_tcscpy(from, path);
	_tcscat(from, PATHSEP);
	_tcscat(from, match);
	from[_tcslen(from)+1] = _T('\0');
	SHFILEOPSTRUCT fo = { hDlg, FO_DELETE, from, NULL, 0, 0, 0, 0 };
	return shell::FileOps(fo, showWait, showUI);
}

// ----------------------------------------------------------------------------
bool main::CopyDir(HWND hDlg, LPCTSTR _from, LPCTSTR _to, bool showWait, bool showUI)
{
	tchar   from[MAX_PATH+1], to[MAX_PATH+1];
	_tcscpy(from, _from);
	_tcscat(from,  PATHSEP  _T("*.*"));
	_tcscpy(to,   _to);
	from[_tcslen(from)+1] = _T('\0');
	to  [_tcslen(to)  +1] = _T('\0');
	SHFILEOPSTRUCT fo = { hDlg, FO_COPY, from, to, 0, 0, 0, 0 };
	return shell::FileOps(fo, showWait, showUI);
}

// ----------------------------------------------------------------------------
bool main::MoveDir(HWND hDlg, LPCTSTR _from, LPCTSTR _to, bool showWait, bool showUI)
{
	tchar   from[MAX_PATH+1], to[MAX_PATH+1];
	_tcscpy(from, _from);
	_tcscat(from,  PATHSEP  _T("*.*"));
	_tcscpy(to,   _to);
	from[_tcslen(from)+1] = _T('\0');
	to  [_tcslen(to)  +1] = _T('\0');
	SHFILEOPSTRUCT fo = { hDlg, FO_MOVE, from, to, 0, 0, 0, 0 };
	return shell::FileOps(fo, showWait, showUI);
}

// ----------------------------------------------------------------------------
int64 main::SizeDir(LPCTSTR path)
{
	tstrings files;
	int64    tsize = 0;

	if( FindFiles(path, NULL, 0, true, files) )
	{
		tstringIt fbIt = files.begin();
		tstringIt feIt = files.end();

		for( tstringIt fIt = fbIt; fIt != feIt; ++fIt )
		{
			tsize += path::Size(*fIt);
		}
	}

	return tsize;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::FindFiles(LPCTSTR dirpath, LPCTSTR filter, tstrings& fndpaths, bool dirs, bool files, bool sorted, bool fndsubs, bool names)
{
	WIN32_FIND_DATA wfd;
	bool            isdir;
	tstring         fulpath;
	tstring         dirp  = dirpath;
	tstring         mask  = dirp  +  PATHSEP + filter;
	HANDLE          hFind = FindFirstFile(mask.c_str(), &wfd);
	bool            okay  = hFind != INVALID_HANDLE_VALUE;

	while( okay )
	{
#ifdef _DEBUG
//		if( wfd.cFileName[0] != _T('.') )
		if( _tcscmp (wfd.cFileName, _T(".")) && _tcscmp(wfd.cFileName, _T("..")) && _tcscmp(wfd.cFileName, _T(".svn")) )
#else
		if( _tcscmp (wfd.cFileName, _T(".")) && _tcscmp(wfd.cFileName, _T("..")) )
#endif
		{
			isdir = (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;

			if( (dirs && isdir) || (files && !isdir) )
			{
				fulpath = dirp + PATHSEP + wfd.cFileName;
				fndpaths.push_back(names ? wfd.cFileName : fulpath);

				if( fndsubs )
				{
					if( (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
						FindFiles(fulpath.c_str(), filter, fndpaths, dirs, files, sorted, fndsubs);
				}
			}
		}

		okay = FindNextFile(hFind, &wfd) == TRUE;
	}

	if( hFind != INVALID_HANDLE_VALUE ) FindClose(hFind);

	if( sorted )
		std::sort(fndpaths.begin(), fndpaths.end());

	return fndpaths.size() > 0;
}

// ----------------------------------------------------------------------------
bool main::FindFiles(LPCTSTR dirpath, LPCTSTR exts[], int nexts, bool fndsubs, tstrings& fndpaths)
{
	WIN32_FIND_DATA wfd;
	tstring         fulpath;
	tchar           ext[_MAX_EXT];
	tstring         dirp  = dirpath;
	tstring         mask  = dirp + PATHSEP + _T("*.*");
	HANDLE          hFind = FindFirstFile(mask.c_str(), &wfd);
	bool            okay  = hFind != INVALID_HANDLE_VALUE;

	while( okay )
	{
#ifdef _DEBUG
//		if( wfd.cFileName[0] != _T('.') )
		if( _tcscmp(wfd.cFileName, _T(".")) && _tcscmp(wfd.cFileName, _T("..")) && _tcscmp(wfd.cFileName, _T(".svn")) )
#else
		if( _tcscmp(wfd.cFileName, _T(".")) && _tcscmp(wfd.cFileName, _T("..")) )
#endif
		{
			fulpath = dirp + PATHSEP + wfd.cFileName;

			if( !exts || !nexts )
			{
				fndpaths.push_back(fulpath);
			}
			else
			{
				string::split(fulpath, NULL, NULL, NULL, ext);

				for( int e = 0; e < nexts; e++ )
				{
					if( _tcsicmp(ext, exts[e]) == 0 )
					{
						fndpaths.push_back(fulpath);
						break;
					}
				}
			}

			if( fndsubs )
			{
				if( (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
					FindFiles(fulpath.c_str(), exts, nexts, fndsubs, fndpaths);
			}
		}

		okay = FindNextFile(hFind, &wfd) == TRUE;
	}

	if( hFind != INVALID_HANDLE_VALUE ) FindClose(hFind);

	return fndpaths.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool main::PathsList(ctstring& pathsQuoted, tstrings& paths)
{
	tstring path, newf;
	size_t  b = 0; // double quote to start off the first path

	while( b < pathsQuoted.size() )
	{
		size_t e =  pathsQuoted.find(_T('\"'), b+1); // double quote to end the current path
		if(    e == tstring::npos ) break;

		path = e > b+1 ? pathsQuoted.substr(b+1, e-b-1) : _T("");

		if( path.size() && path::Exists(path) )
		{
			paths.push_back(path);
		}

		b = e + 2; // point to the next path's starting double quote
	}

	return paths.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BYTE* main::ReadFile(ctstring& path, DWORD& size)
{
	size = 0;
	if( !path::Exists(path) ) return NULL;

	HANDLE hFile = NULL;
	int    tryit = 4;

	while( --tryit )
	{
		hFile = CreateFile(path.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
		if( hFile != INVALID_HANDLE_VALUE ) break;
	}

	if( hFile  == INVALID_HANDLE_VALUE ) return NULL;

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
tstring main::QuickDir(bool predir, bool postdir)
{
//	tstring       ret = gProps.lastQwk.size() ? tstring(QWIKSDNM)+PATHSEP+gProps.lastQwk : QUICKDNM;
	tstring       ret = _T("Quickie");
	if( predir  ) ret = PATHSEP + ret;
	if( postdir ) ret = ret + PATHSEP;
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void main::SetCursor(bool wait, bool hand)
{
//	if( (hand || (!wait && !hand)) && GetCursor() == LoadCursor(NULL, IDC_WAIT) )
//	{
//		// leave the wait cursor alone until the app turns it off
//	}
//	else
//	{
//		wait = true; hand = false;
		LPCTSTR type = wait ? IDC_WAIT : (hand ? IDC_HAND : IDC_ARROW);
		::SetCursor(LoadCursor(NULL, type));
//	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void main::SetStatusText(HWND hDlg, ctstring& text)
{
	SetStatusText(hDlg, text.c_str());
}

// ----------------------------------------------------------------------------
void main::SetStatusText(HWND hDlg, LPCTSTR text)
{
	tstring stat = text && *text ? text : main::LoadText(_T("Ready"));
	SendDlgItemMessage(hDlg, IDC_STATUSBAR, SB_SETTEXT, 0, (LPARAM)stat.c_str());
}

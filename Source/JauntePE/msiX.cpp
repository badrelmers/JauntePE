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
#include "msiX.h"
#include "cabX.h"
#include "main.h"
#include "dialog.h"
#include "string.h"
#include "resource.h"

#ifdef   _DEBUG
#define  _DEBUGNFO
//#define  _DEBUGRUN
#endif

// to support using the Wine MSI and FDI headers and libs that are needed
// for the mingw32 version include with C::B 10.05

#ifdef __MINGW32__
#ifndef  WINELIB_NAME_AW
#ifdef  _UNICODE
#define  WINELIB_NAME_AW(func) func##W
#else
#define  WINELIB_NAME_AW(func) func##A
#endif
#endif
#endif

#include <shlobj.h>
#include <commctrl.h>
#include <msiquery.h>

#ifndef LPCBYTE
#define LPCBYTE const BYTE*
#endif

#pragma  comment(lib,    "msi")
#if _MSC_VER == 1200
#pragma  comment(lib,    "delayimp")
#pragma  comment(linker, "/DELAYLOAD:msi.dll")
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace msiX
{
class   dbase;
class   view;
class   record;
struct  media;
struct  folder;
struct  file;
struct  extractParms;

// ----------------------------------------------------------------------------
tstring defaultDir(dbase& db);
bool    expandCAB(HWND hMsg, LPCTSTR dir, LPCTSTR file, LPCBYTE data, size_t dasz, const array<msiX::folder>& dbdirs, const array<msiX::file>& dbfiles, tstrings& files);
bool    cabCallback(bool open, ctstring& file, ctstring& path, size_t size, void* pv);
tstring getDirFullPath(dbase& db, LPCTSTR dir);
int     getDirFullPaths(dbase& db, ctstring& product, array<msiX::folder>& dirs);
tstring getDirPropertyPath(ctstring& dir, ctstring& product, bool& stop);
tstring getFileComponent(dbase& db, tstring& file, int seq);
bool    getFileDirectoryInfo(HWND hMsg, dbase& db, ctstring& product, array<msiX::folder>& dbdirs, array<msiX::file>& dbfiles);
bool    getMediaCabinetInfo (HWND hMsg, dbase& db, array<msiX::media>& dbcabs, int& maxSeq);
tstring getProperty(dbase& db, ctstring& name);
tstring getValue(dbase& db, ctstring& gettbl, ctstring& getcol, ctstring& keycol, ctstring& keyval);

// ----------------------------------------------------------------------------
tstring     dbtitle;          // title of the "to be installed" product
const bool* dbxtrqt;          // extraction cancellation indicator
int64       dbxtrsz, dbcabok; // extracted file size counters
int         dbxtrfc, dbcabfd; // extracted files counters
size_t      dbxtrtb;          // extracted time counter

#define     SOURCEDIR _T("SourceDir")
#define     TARGETDIR _T("TARGETDIR")

// ----------------------------------------------------------------------------
class dbase
{
public:
	 dbase() { hDBase = 0; }
	~dbase() { close(); }

	dbase(ctstring& msi) { open(msi); }
	dbase(LPCTSTR   msi) { open(msi); }

	bool open () const        { return hDBase != 0; }
	bool open (ctstring& msi) { return open(msi.c_str()); }
	bool open (LPCTSTR   msi) { return MsiOpenDatabase(msi, MSIDBOPEN_READONLY, &hDBase) == ERROR_SUCCESS; }
	void close()              { if( hDBase ) MsiCloseHandle(hDBase); hDBase = 0; }

private:
	friend class view;

	MSIHANDLE handle() const  { return hDBase; }
	MSIHANDLE hDBase;
};

// ----------------------------------------------------------------------------
class view
{
public:
	 view(dbase& db) { hDBase = db.handle(); hView = 0; }
	~view()          { close(); }

	bool open(tstring& sql) { return open(sql.c_str()); }
	bool open(LPCTSTR  sql)
	{
		bool ret       = MsiDatabaseOpenView(hDBase, sql, &hView) == ERROR_SUCCESS;
		if(  ret ) ret = MsiViewExecute(hView, 0) == ERROR_SUCCESS;
		return     ret;
	}

	void close()
	{
		if( hView )
		{
			MsiViewClose(hView);
			MsiCloseHandle(hView);
			hView = 0;
		}
	}

private:
	friend class record;

	MSIHANDLE hDBase, hView;
	MSIHANDLE handle() const { return hView; }
};

// ----------------------------------------------------------------------------
class record
{
public:
	 record(view& v) { hView = v.handle(); hRecord = 0; }
	~record()        { hView = 0;          hRecord = 0; }

	bool fetch()
	{
		return MsiViewFetch(hView, &hRecord) == ERROR_SUCCESS;
	}

	bool get(int column, tstring& str) const
	{
		str        = _T("");
		DWORD size =  0;
		bool  ret  =  get(column, 0, size);

		if( ret && size )
		{
			size       += 1;
			TCHAR* data = new TCHAR[size];
			ret         = get(column, data, size);
			str         = data;
			delete []     data;
		}

		return ret;
	}

	bool get(int column, int& integer) const
	{
		integer = MsiRecordGetInteger(hRecord, column);
		return integer != MSI_NULL_INTEGER;
	}

	bool get(int column, LPTSTR data, DWORD& size) const
	{
		return MsiRecordGetString(hRecord, column, data, &size) == ERROR_SUCCESS;
	}

	bool path(int column, tstring& path) const
	{
		size_t vb  = tstring::npos;
		bool   ret = get(column, path);

		if( ret && path.size() && (vb = path.find(_T('|'))) != tstring::npos )
			path = path.substr(vb+1);

		return ret;
	}

	bool read(int column, void* data, DWORD& size) const
	{
		return MsiRecordReadStream(hRecord, column, (char*)data, &size) == ERROR_SUCCESS;
	}

	bool stream(int column, LPBYTE& data, int& size) const
	{
		data = 0;
		size = 0;

		DWORD bufs = 1024*1024*8;
		BYTE* bufr = new BYTE[bufs];
		DWORD bufm = bufs;

		while( read(column, bufr, bufm) )
		{
			if( bufm )
			{
				data  = (LPBYTE)(data ? realloc(data, size+bufm) : malloc(bufm));

				memcpy(data+size, bufr, bufm);

				size +=  bufm;

				if( bufm < bufs )
					break;

				bufm = bufs;
			}
		}

		delete [] bufr;

		return data != 0 && size != 0;
	}

private:
	MSIHANDLE hView, hRecord;
};

// ----------------------------------------------------------------------------
struct media
{
	 media() { data = 0; size = 0; refs = 1; }
	~media() { if( --refs == 0 && data ) free(data); }

	media(const media& m)
	{
		lastSeq = m.lastSeq;
		cab     = m.cab;
		data    = m.data;
		size    = m.size;
		refs++;
	}

	int     lastSeq;
	tstring cab;
	BYTE*   data;
	int     size;
	int     refs;
};

// ----------------------------------------------------------------------------
struct folder
{
	bool operator<(const folder& p) const
	{
//		return _tcsicmp(key.c_str(), p.key.c_str()) < 0;
		return key < p.key;
	}

	tstring key;  // matched to by other tables
	tstring path; // "target" relative path of default names
	tstring def;  // default name to use
};

// ----------------------------------------------------------------------------
struct file
{
	tstring name;
	int     size;
	int     folder; // index into folder array - -1 if no match found
};

// ----------------------------------------------------------------------------
struct extractParms
{
	HWND    hMain;
	HWND    hMsg;
	tstring msi;
	tstring dir;
	bool    quit;
	int     rc;
};

}; // namespace msiX

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msi::IsValid(LPCTSTR msi)
{
	MSIHANDLE hDBase =  0;
	bool      opened =  MsiOpenDatabase(msi, MSIDBOPEN_READONLY, &hDBase) == ERROR_SUCCESS;
	bool      closed =  MsiCloseHandle(hDBase) == ERROR_SUCCESS;
	return    opened && closed;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msi::InstallToDirectory(HWND hWnd, LPCTSTR msi, LPCTSTR dir)
{
	msiX::extractParms parms;

	parms.hMain = hWnd;
	parms.hMsg  = 0;
	parms.msi   = msi;
	parms.dir   = dir;
	parms.quit  = false;
	parms.rc    = 0;

	return DialogBoxParam(gRuntime.hModule, MAKEINTRESOURCE(IDD_WAIT), hWnd, ExtractDlgProc, (LPARAM)&parms) == IDOK;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK msi::ExtractDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			msiX::extractParms* pParms = (msiX::extractParms*)lParam;

			ShowWindow(hDlg, SW_HIDE);
			SetWindowLong(hDlg, GWL_USERDATA, (LONG)pParms);
			SetForegroundWindow(GetParent(hDlg));

			if( pParms )
			{
				DWORD  tid, ec;
				pParms->hMsg   = hDlg;
				HANDLE hThread = CreateThread(0, 0, ExtractFunc, (LPVOID)lParam, 0, &tid);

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
					dlg::Init(hDlg);

					tchar   txt1[1024], txt2[1024], txt3[1024];

					tstring fmt1 = main::GetWndText(hDlg);
					tstring fmt2 = dlg ::GetCtlTxt (hDlg, IDC_TEXT1);
					tstring fmt3 = dlg ::GetCtlTxt (hDlg, IDC_TEXT2);
					tstring titl = main::LoadText(_T("MSI Install"));
					tstring actn = main::LoadText(_T("MSI installation"));
					tstring step = main::LoadText(_T("Opening database..."));

					_sntprintf(txt1, SIZEOF(txt1), fmt1.c_str(), titl.c_str());
					_sntprintf(txt2, SIZEOF(txt2), fmt2.c_str(), actn.c_str());
					_sntprintf(txt3, SIZEOF(txt3), fmt3.c_str(), actn.c_str(), actn.c_str());

					if( msiX::dbtitle.empty() )
						msiX::dbtitle = txt1;

					SetWindowText(hDlg, msiX::dbtitle.c_str());
					dlg ::SetCtlTxt (hDlg, IDC_TEXT1, txt2);
					dlg ::SetCtlTxt (hDlg, IDC_TEXT2, txt3);
					dlg ::SetCtlTxt (hDlg, IDC_TEXT3, step);

					ShowWindow(hDlg, SW_SHOW);
				}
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
						msiX::extractParms* pParms = (msiX::extractParms*)GetWindowLong(hDlg, GWL_USERDATA);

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
DWORD WINAPI msi::ExtractFunc(LPVOID pParam)
{
	DWORD               rc     =  pParam != NULL ? 0 : 1;
	msiX::extractParms* pParms = (msiX::extractParms*)pParam;

	if( pParms )
	{
		tstring msi = pParms->msi;
		tstring dir = pParms->dir;

		if( !Extract(pParms->hMain, pParms->hMsg, msi.c_str(), dir.c_str(), pParms->quit) )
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

	return rc;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msi::Extract(HWND hDlg, HWND hMsg, LPCTSTR msi, LPCTSTR dir, const bool& quit)
{
	msiX::dbase         db(msi);
	array<msiX::media>  dbcabs;
	array<msiX::folder> dbdirs;
	array<msiX::file>   dbfiles;
	int                 maxSeq  = 1;
	tstring             product = main::LoadText(_T("DirUnknown"));
	bool                ret     = false;

	dbcabs.reserve(4);

	msiX::dbxtrqt = &quit;
	msiX::dbxtrsz = msiX::dbcabok = 0;
	msiX::dbxtrfc = msiX::dbcabfd = 0;
	msiX::dbxtrtb = GetTickCount();

	if( !db.open() )
		return ret;

	if( !quit )
	{
		tstring value = msiX::getProperty(db, _T("ProductName"));

		if( value.size() )
		{
			product = value;

			if( !quit )
			{
				tchar   text[1024];
				tstring prefix = _T(" for %s");
				tstring format =  main::LoadText((IsWindowVisible(hMsg) ? main::GetWndText(hMsg) : JPEAPPNM _T(" - %s")) + prefix);
				tstring title  =  main::LoadText(_T("MSI Install"));

				size_t  pos = 0, cnt = 0;;
				while( (pos = format.find(_T("%s"), pos)) != tstring::npos )
				{
					cnt++;
					pos++;
				}

				if( cnt == 1 )
					_sntprintf (text, SIZEOF(text), format.c_str(), product.c_str());
				else
					_sntprintf (text, SIZEOF(text), format.c_str(), title.c_str(), product.c_str());

				msiX::dbtitle = text;

				if( cnt == 1 && IsWindowVisible(hMsg) )
					SetWindowText(hMsg, msiX::dbtitle.c_str());
			}
		}
	}

	if( !quit )
	{
		if( ret = msiX::getMediaCabinetInfo(hMsg, db, dbcabs, maxSeq) )
			dbfiles.reserve(maxSeq);
	}

	if( ret && !quit )
	{
		ret =  msiX::getDirFullPaths(db, product, dbdirs) > 0;

#ifdef _DEBUGNFO
		tstring msg, key, pth, def;
		for( size_t d = 0; d < dbdirs.size(); d++ )
		{
			key = dbdirs[d].key.empty()  ? _T("?") : dbdirs[d].key;
			pth = dbdirs[d].path.empty() ? _T("?") : dbdirs[d].path;
			def = dbdirs[d].def.empty()  ? _T("?") : dbdirs[d].def;
			msg += key + _T("\t") + pth + _T("\t") + def + _T("\n");
		}
		MessageBox(hMsg, msg.c_str(), _T("DBase Dirs"), MB_OK);
		bool breakit = true;
#endif
	}

	if( ret && !quit )
	{
		ret =  msiX::getFileDirectoryInfo(hMsg, db, product, dbdirs, dbfiles);

#ifdef _DEBUGNFO
		tstring msg;
		for( size_t f = 0; f < dbfiles.size(); f++ )
		{
			if( dbfiles[f].folder == -1 )
				msg += dbfiles[f].name + _T("\n");
			else
				msg += dbdirs[dbfiles[f].folder].path + _T("\\") + dbfiles[f].name + _T("\n");
		}
		MessageBox(hMsg, msg.c_str(), _T("DBase Files"), MB_OK);
		bool breakit = true;
#endif
	}

	tstrings xfs; // the extracted-from-cab files in extracted-sequence order
	tstring  tdir = dir, text3;

	xfs.reserve(maxSeq);

	if( ret && !quit )
	{
		if( IsWindowVisible(hMsg) )
		{
			tstring             msg = main::LoadText(_T("Extracting files from the cabs..."));
			dlg::SetCtlTxt    (hMsg,  IDC_TEXT3, msg.c_str());
			SendDlgItemMessage(hMsg,  IDC_PBAR,  PBM_SETPOS,     0, 0);
			SendDlgItemMessage(hMsg,  IDC_PBAR,  PBM_SETRANGE32, 0, 100);
		}

		for( size_t c = 0; c < dbcabs.size(); c++ )
		{
			if( ret && !quit )
				ret =  msiX::expandCAB(hMsg, dir, dbcabs[c].cab.c_str(), dbcabs[c].data, dbcabs[c].size, dbdirs, dbfiles, xfs);
		}
#ifdef _DEBUGNFO
		bool breakit = true;
#endif
	}

/*	if( ret && !quit )
	{
		tstring name,  comp, sql, sub, frf, tof;
		tstring par  = tdir + _T("\\");
//		tstring subd = string::split(msi, false, false, true, false);

		tstrings                        files;
		main::FindFiles(dir, _T("*.*"), files, false, true, false, false, true);

		if( files.size() == xfs.size() && xfs.size() && !quit )
		{
			if( IsWindowVisible(hMsg) )
			{
				tstring             msg = main::LoadText(_T("Renaming and moving the extracted files..."));
				dlg::SetCtlTxt    (hMsg,  IDC_TEXT3, msg.c_str());
				SendDlgItemMessage(hMsg,  IDC_PBAR,  PBM_SETRANGE32, 0, xfs.size());
			}

			for( size_t x = 0; x < xfs.size(); x++ )
			{
				if( quit ) break;

				if( IsWindowVisible(hMsg) )
					SendDlgItemMessage(hMsg, IDC_PBAR, PBM_SETPOS, x+1, 0);

				comp = msiX::getFileComponent(db, name, x+1);

				if( name.size() && name != xfs[x] )
				{
					frf = dir + (_T("\\") + xfs[x]);
					tof = dir + (_T("\\") + name);
					MoveFile(frf.c_str(), tof.c_str());
				}
				else
					name = xfs[x];

				if( comp.size() )
				{
					msiX::view cv(db);
					sql = _T("SELECT * FROM Component WHERE Component = '") + comp + _T("'");

					if( cv.open(sql) )
					{
						msiX::record cr(cv);

						if( cr.fetch() )
						{
							if( cr.get(3, sub) )
							{
								sub = msiX::getDirFullPath(db, sub.c_str());

								if( sub.empty() )
								{
//									sub = subd;
									sub = product;
								}

								sub = par + sub;
								frf = dir + (_T("\\") + name);
								tof = sub + (_T("\\") + name);

								main::CreateDirHierarchy(sub.c_str());
								MoveFile(frf.c_str(), tof.c_str());
							}
						}
					}
				}
			}
		}
	}*/

	if( ret && !quit )
	{
		tstrings                        files;
		main::FindFiles(dir, _T("*.*"), files, false, true, false, false, true);

		if( files.size() && !quit )
		{
			if( IsWindowVisible(hMsg) )
			{
				tstring             msg = main::LoadText(_T("Moving unprocessed files to C:\\") + product + _T("..."));
				dlg::SetCtlTxt    (hMsg,  IDC_TEXT3, msg.c_str());
				SendDlgItemMessage(hMsg,  IDC_PBAR,  PBM_SETRANGE32, 0, files.size());
			}

			tstring frf,  tof;
			tstring tod = tdir + _T("\\CDrive\\") + product;

			CreateDirectory(tod.c_str(), 0);

			for( size_t f = 0; f < files.size(); f++ )
			{
				if( quit ) break;

				if( IsWindowVisible(hMsg) )
					SendDlgItemMessage(hMsg, IDC_PBAR, PBM_SETPOS, f+1, 0);

				frf = tdir + _T("\\") + files[f];
				tof = tod  + _T("\\") + files[f];
				MoveFile(frf.c_str(), tof.c_str());
			}
		}
	}

	if( IsWindowVisible(hMsg) )
	{
		LPCTSTR endMsg = quit ? _T("Extraction cancelled.") : _T("Done extracting.");
		tstring msg    = main::LoadText(endMsg);
		dlg::SetCtlTxt(hMsg, IDC_TEXT3, msg.c_str());
	}

	return ret && !quit;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::defaultDir(dbase& db)
{
	tstring ret;
	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static       bool                 cb_dbask;
static       int                  cb_dbaskcnt;
static       int                  cb_dbaskask;
static const TCHAR*               cb_dbdir;
static const array<msiX::folder>* cb_dbdirs;
static const array<msiX::file>*   cb_dbfiles;

// ----------------------------------------------------------------------------
bool msiX::expandCAB(HWND hMsg, LPCTSTR dir, LPCTSTR file, LPCBYTE data, size_t dasz, const array<msiX::folder>& dbdirs, const array<msiX::file>& dbfiles, tstrings& files)
{
	cb_dbask    =  true;
	cb_dbaskcnt =  0;
	cb_dbaskask =  5;
	cb_dbdir    =  dir;
	cb_dbdirs   = &dbdirs;
	cb_dbfiles  = &dbfiles;

	if( IsWindowVisible(hMsg) )
	{
		tstring text3 = _T("Extracting the ") + tstring(file) + _T(" cab's files...");
		dlg::SetCtlTxt(hMsg, IDC_TEXT3, text3.c_str());
	}

	return cab::ExtractToDirectory(hMsg, data, dasz, dir, files, cabCallback);
}

// ----------------------------------------------------------------------------
bool msiX::cabCallback(bool open, ctstring& file, ctstring& path, size_t size, void* pv)
{
	if( open )
	{
		dbcabfd++;
		dbcabok += size;
	}

	bool quit = msiX::dbxtrqt != 0 ? *msiX::dbxtrqt : false;

	if( pv && IsWindowVisible((HWND)pv) && !quit )
	{
		size_t tc;
		bool   show = (tc = GetTickCount()) - dbxtrtb > 500; // every 1/2 sec

		if( show || dbcabfd >= dbxtrfc ) // show on beat or if done
		{
			dbxtrtb             =  tc;
			const int64 alldone =  100;
			int64       pdone64 = (dbcabok*alldone)/dbxtrsz;
			size_t      pdone   = (size_t)min(alldone, pdone64);

			SendDlgItemMessage((HWND)pv, IDC_PBAR, PBM_SETPOS, pdone, 0);

			tstring action = open ? _T("Extracting ") : _T("Extracted ");
			tstring text3  = action + file + _T(" (") + string::totstr(dbcabfd) + _T(" of ") + string::totstr(dbxtrfc) + _T(") from the cab...");

			dlg::SetCtlTxt((HWND)pv, IDC_TEXT3, text3.c_str());
		}
	}

	if( !open && !quit )
	{
		int     dbd =  cb_dbfiles->at(dbcabfd-1).folder;
		tstring frf =  file;
		tstring frp =  path;
		tstring tof =  cb_dbfiles->at(dbcabfd-1).name;
		tstring top =  tstring(cb_dbdir) + _T("\\");
		top        +=  dbd != -1 ? cb_dbdirs->at(dbd).path : _T("");
		top        += _T("\\") + tof;
#ifdef _DEBUGNFO
		int     cmd;
		LPCTSTR ttl = _T("CAB Extracted File Info");
		tstring msg = _T("Rename and move file?\n\n");
		msg        +=  frf + _T("\n");
		msg        +=  tof + _T("\n");
		msg        +=  frp + _T("\n");
		msg        +=  top + _T("\n");

		if( !cb_dbask || ((cmd = MessageBox((HWND)pv, msg.c_str(), ttl, MB_YESNOCANCEL | MB_ICONQUESTION)) == IDYES) )
		{
#endif
			tstring                  sub = string::split(top, true, true, false, false);
			main::CreateDirHierarchy(sub.c_str());

			quit = !MoveFile(frp.c_str(), top.c_str());
#ifdef _DEBUGNFO
			if( cb_dbask )
			{
				LPCTSTR title = _T("CAB Extracted File Rename and Move");
				LPCTSTR messg = quit ? _T("Move failed.") : _T("Rename and move succeeded.");
				MessageBox((HWND)pv, messg, title, MB_OK);
				bool breakit = true;
				if( !quit && ++cb_dbaskcnt >= cb_dbaskask )
				{
					if( MessageBox((HWND)pv, _T("Stop asking to rename and move files?"), ttl, MB_YESNO | MB_ICONQUESTION) == IDYES )
						cb_dbask    = false;
					else
						cb_dbaskcnt = 0;
				}
			}
		}
		else
		if( cmd == IDCANCEL )
		{
			quit = true;
		}
#endif
	}

	return !quit;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getDirFullPath(dbase& db, LPCTSTR dir)
{
	tstring ret, key = dir;

	while( key.size() && key != TARGETDIR )
	{
		msiX::view dv(db);
		tstring    sql = _T("SELECT * FROM Directory WHERE Directory = '") + key + _T("'");

		if( !dv.open(sql) )    break;

		msiX::record dr(dv);

		if( !dr.fetch() )      break;

		tstring         def;
		if( !dr.path(3, def) ) break;

		if( def != _T(".") )
		{
			if( ret.size() )
				ret = def + _T("\\") + ret;
			else
				ret = def;
		}

		if( !dr.get (2, key) ) break;
	}

	return ret;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int msiX::getDirFullPaths(dbase& db, ctstring& product, array<msiX::folder>& dirs)
{
	dirs.clear();

	msiX::view    dv1(db);
	tstring       sql = _T("SELECT * FROM Directory");
	if( !dv1.open(sql) ) return 0;

	bool          stop;
	msiX::folder  fold;
	msiX::record  dr1(dv1);
	tstring       spf, key1, key2, def2;
	tstring       td = main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES) + _T("\\") + product;

	while( dr1.fetch() )
	{
		if( dr1.get(1, fold.key) && dr1.get(2, key1) && dr1.path(3, fold.def) )
		{
#ifdef _DEBUG
			if( fold.key == _T("Africa") )
				bool breakit = true;
#endif
			if( (spf = getDirPropertyPath(fold.key, product, stop)).empty() && !stop )
			{
				key2 = key1;

				while( key2.size() && (spf = getDirPropertyPath(key2, product, stop)).empty() && !stop )
				{
					msiX::view dv2(db);
					tstring    sql = _T("SELECT * FROM Directory WHERE Directory = '") + key2 + _T("'");

					if( dv2.open(sql) )
					{
						msiX::record dr2(dv2);

						if( dr2.fetch() && dr2.path(3, def2) )
						{
							if( def2 != _T(".") )
							{
								if( fold.path.size() )
									fold.path = def2 + _T("\\") + fold.path;
								else
									fold.path = def2;
							}

							if( !dr2.get(2, key2) ) break;
						}
					}
				}
			}

			if( fold.key != TARGETDIR && fold.key != SOURCEDIR ) // this is only for "admin install" use
			{
				if( spf.size() )
					fold.path  =  fold.path.size() ? spf + _T("\\") + fold.path : spf;

				if( fold.path == spf && (key1 == TARGETDIR || fold.key == SOURCEDIR) )
				{
					fold.def  =  spf;
				}
				else
				if( fold.path.size() && fold.def.size() && fold.def != _T(".") )
				{
					fold.path += _T("\\") + fold.def;
				}

				if( fold.path.empty() )
					fold.path = td;

				if( fold.def.empty() )
					fold.def  = td;

				dirs.push_back(fold);
				fold.path.clear();
			}
			else
			{
				if( fold.path.size() )
				{
					msiX::folder temp = fold;
				}
			}
		}
	}

	std::sort(dirs.begin(), dirs.end());

	return dirs.size();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getDirPropertyPath(ctstring& dir, ctstring& product, bool& stop)
{
	static LPCTSTR      spf[]   = {  SOURCEDIR, TARGETDIR, _T("AppDataFolder"), _T("CommonFilesFolder"),    _T("DesktopFolder"), _T("FavoritesFolder "), _T("NetHoodFolder"), _T("PersonalFolder"), _T("PrintHoodFolder"), _T("ProgramFilesFolder"), _T("ProgramFiles64Folder"), _T("ProgramMenuFolder"), _T("RecentFolder"), _T("SendToFolder"), _T("StartMenuFolder"), _T("StartupFolder"), _T("SystemFolder"), _T("WindowsFolder") };
	static const int    spfID[] = { -1,        -1,          CSIDL_APPDATA,       CSIDL_PROGRAM_FILES_COMMON, CSIDL_DESKTOP,       CSIDL_FAVORITES,        CSIDL_NETHOOD,       CSIDL_PERSONAL,       CSIDL_PRINTHOOD,       CSIDL_PROGRAM_FILES,      CSIDL_PROGRAM_FILES,        CSIDL_PROGRAMS,          CSIDL_RECENT,       CSIDL_SENDTO,       CSIDL_STARTMENU,       CSIDL_STARTUP,       CSIDL_SYSTEM,       CSIDL_WINDOWS };
	static const size_t spfn    =    SIZEOF(spf);

	tstring ret;

	stop = false;

	for( size_t s = 0; s < spfn; s++ )
	{
		if( _tcsicmp(dir.c_str(), spf[s]) == 0 )
		{
			if( spfID[s] == -1 )
				stop = true;
			else
				ret  = main::GetJPESpecialFolder(spfID[s]);

			break;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getFileComponent(dbase& db, tstring& file, int seq)
{
	tstring ret;
	view    fv(db);
	tstring sql = _T("SELECT * FROM File WHERE Sequence = ") + string::totstr(seq);

	if( fv.open(sql) )
	{
		record fr(fv);
		while( fr.fetch() )
		{
			tstring       comp,               name;
			if( fr.get(2, comp) && fr.path(3, name) )
			{
				ret  = comp;
				file = name;
				break;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msiX::getFileDirectoryInfo(HWND hMsg, dbase& db, ctstring& product, array<msiX::folder>& dirs, array<msiX::file>& dbfiles)
{
	if( IsWindowVisible(hMsg) )
		dlg::SetCtlTxt (hMsg, IDC_TEXT3, _T("Retrieving file and directory info..."));

	tstring    cdir;
	msiX::view sv(db);
	LPCTSTR    sql = _T("SELECT FileName, FileSize, Directory_ FROM File, Component WHERE Component_ = Component ORDER BY Sequence");
	bool       ret =  false;

	if( sv.open(sql) )
	{
		msiX::folder defd;
		msiX::file   file;
		msiX::record sr(sv);

		int          df = dirs.size();
		tstring      td = main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES) + _T("\\") + product;
		defd.key  =  td;
		defd.path =  td;
		defd.def  =  td;

		dirs.push_back(defd);

		while( sr.fetch() )
		{
			if( sr.path(1, file.name) && sr.get(2, file.size) && sr.get(3, cdir) &&
				file.name.size()                              && cdir.size() )
			{
				 file.folder = -1;

				 for( size_t d = 0; d < dirs.size(); d++ )
				 {
					if( cdir == dirs[d].key )
					{
						file.folder = (int)d;
						break;
					}
				 }

				 if( file.folder == -1 )
					 file.folder =   df;

				dbfiles.push_back(file);

				msiX::dbxtrsz += file.size;
				msiX::dbxtrfc++;
				ret = true;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msiX::getMediaCabinetInfo(HWND hMsg, dbase& db, array<msiX::media>& dbcabs, int& maxSeq)
{
	if( IsWindowVisible(hMsg) )
		dlg::SetCtlTxt (hMsg, IDC_TEXT3, _T("Retrieving media cabinet info..."));

	msiX::view mv(db);
	tstring    sql = _T("SELECT LastSequence, Cabinet FROM Media ORDER BY DiskId, LastSequence");
	bool       ret =  false;

	if( mv.open(sql) )
	{
		msiX::media  dbcab;
		msiX::record mr(mv);

		while( mr.fetch() )
		{
			if( mr.get(1, dbcab.lastSeq) && mr.get(2, dbcab.cab) && dbcab.cab.size() )
			{
				if( maxSeq < dbcab.lastSeq )
					maxSeq = dbcab.lastSeq;

				if( dbcab.cab[0] == _T('#') )
					dbcab.cab    =   dbcab.cab.substr(1);

				if( IsWindowVisible(hMsg) )
				{
					tstring msg = _T("Retrieving media cabinet contents for cab ") + dbcab.cab + _T("...");
					dlg::SetCtlTxt(hMsg, IDC_TEXT3, msg);
				}

				msiX::view sv(db);
				tstring    sql = _T("SELECT * FROM _Streams WHERE Name = '") + dbcab.cab + _T("'");

				if( sv.open(sql) )
				{
					tstring      cabf;
					msiX::record sr(sv);

					if( sr.fetch() && sr.get(1, cabf) && sr.stream(2, dbcab.data, dbcab.size) )
					{
						size_t                                   cabsz, cabnd, cabnf;
						if( cab::IsValid(dbcab.data, dbcab.size, cabsz, cabnd, cabnf) )
						{
							dbcabs.push_back(dbcab);
							ret = true;
						}
					}
				}
			}
		}

		dbcab.data = 0;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getProperty(dbase& db, ctstring& name)
{
	return getValue(db, _T("Property"), _T("Value"), _T("Property"), name);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getValue(dbase& db, ctstring& gettbl, ctstring& getcol, ctstring& keycol, ctstring& keyval)
{
	view    pv(db);
	tstring getval;
	tstring sql = _T("SELECT ") + getcol + _T(" FROM ") + gettbl + _T(" WHERE ") + keycol + _T(" = '") + keyval + _T("'");;

	if( pv.open(sql) )
	{
		record pr(pv);
		if( pr.fetch() )
			pr.get(1, getval);
	}

	return getval;
}

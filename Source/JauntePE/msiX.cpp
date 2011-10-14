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
#include "path.h"
#include "shell.h"
#include "dialog.h"
#include "string.h"
#include "waitDlg.h"
#include "registry.h"
#include "resource.h"
#include "treeView.h"

#ifdef   _DEBUG
//#define  _DEBUGNFO
#define  _DEBUGCATCH
#define  _DEBUGTESTUI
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

// ----------------------------------------------------------------------------
class   dbase;
class   view;
class   record;
class   gui;
class   dialog;
struct  media;
struct  folder;
struct  file;
struct  registry;
struct  shortcut;
struct  extractParms;

// ----------------------------------------------------------------------------
tstring defaultDir(dbase& db);
bool    expandCAB(HWND hMsg, LPCTSTR dir, LPCTSTR file, LPCBYTE data, size_t dasz, const array<msiX::folder>& dbdirs, array<msiX::file>& dbfiles, tstrings& files);
bool    cabCallback(bool open, ctstring& file, ctstring& path, size_t size, void* pv);
//tstring getDirFullPath(dbase& db, LPCTSTR dir);
tstring getDirFullPath(ctstring& dir, const array<msiX::folder>& dbdirs);
int     getDirFullPaths(dbase& db, ctstring& product, array<msiX::folder>& dirs);
tstring getDirPropertyPath(ctstring& dir, bool& stop);
tstring getFileComponent(dbase& db, tstring& file, int seq);
bool    getFileDirectoryInfo(HWND hMsg, dbase& db, ctstring& product, array<msiX::folder>& dbdirs, array<msiX::file>& dbfiles);
tstring getFileFullPath(ctstring& file, const array<msiX::folder>& dbdirs, const array<msiX::file>& dbfiles);
bool    getMediaCabinetInfo(HWND hMsg, dbase& db, array<msiX::media>& dbcabs, int& maxSeq);
tstring getJPETokenizedPath(ctstring& path);
tstring getProperty(dbase& db, ctstring& name);
bool    getRegistryInfo(dbase& db, const array<msiX::folder>& dbdirs, const array<msiX::file>& dbfiles, array<msiX::registry>& dbregs);
bool    getShortcutInfo(dbase& db, const array<msiX::folder>& dbdirs, const array<msiX::file>& dbfiles, array<msiX::shortcut>& dblnks);
tstring getUntokenized(dbase& db, ctstring& str);
tstring getUntokenizedPath(ctstring& value, const array<msiX::folder>& dbdirs, bool jpeTokenize);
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
#ifdef __MINGW32__ // MSI library is not yet available for this project type
	bool open (LPCTSTR   msi) { return false; }
	void close()              { hDBase = 0; }
#else
	bool open (LPCTSTR   msi) { return MsiOpenDatabase(msi, MSIDBOPEN_READONLY, &hDBase) == ERROR_SUCCESS; }
	void close()              { if( hDBase ) MsiCloseHandle(hDBase); hDBase = 0; }
#endif

	MSIHANDLE handle() const  { return hDBase; }

private:
	friend class gui;
	friend class view;

	MSIHANDLE hDBase;
};

// ----------------------------------------------------------------------------
class view
{
public:
	 view(dbase& db) { hDBase = db.handle(); hView = 0; }
	~view()          { close(); }

	bool open(ctstring& sql) { return open(sql.c_str()); }
	bool open(LPCTSTR   sql)
	{
#ifdef __MINGW32__ // MSI library is not yet available for this project type
		bool ret       = false;
		if(  ret ) ret = false;
#else
		bool ret       = MsiDatabaseOpenView(hDBase, sql, &hView) == ERROR_SUCCESS;
		if(  ret ) ret = MsiViewExecute(hView, 0) == ERROR_SUCCESS;
#endif
		return     ret;
	}

	void close()
	{
		if( hView )
		{
#ifndef __MINGW32__ // MSI library is not yet available for this project type
			MsiViewClose(hView);
			MsiCloseHandle(hView);
#endif
			hView = 0;
		}
	}

private:
	friend class record;

	MSIHANDLE handle() const { return hView; }
	MSIHANDLE hDBase;
	MSIHANDLE hView;
};

// ----------------------------------------------------------------------------
class record
{
public:
	 record(view& v) { hView = v.handle(); hRecord = 0; }
	~record()        { hView = 0;          hRecord = 0; }

	bool fetch()
	{
#ifdef __MINGW32__ // MSI library is not yet available for this project type
		return false;
#else
		return MsiViewFetch(hView, &hRecord) == ERROR_SUCCESS;
#endif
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
#ifdef __MINGW32__ // MSI library is not yet available for this project type
		return  false;
#else
		integer = MsiRecordGetInteger(hRecord, column);
		return (size_t)integer != MSI_NULL_INTEGER;
#endif
	}

	bool get(int column, LPTSTR data, DWORD& size) const
	{
#ifdef __MINGW32__ // MSI library is not yet available for this project type
		return false;
#else
		return MsiRecordGetString(hRecord, column, data, &size) == ERROR_SUCCESS;
#endif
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
#ifdef __MINGW32__ // MSI library is not yet available for this project type
		return false;
#else
		return MsiRecordReadStream(hRecord, column, (char*)data, &size) == ERROR_SUCCESS;
#endif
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
	MSIHANDLE hView;
	MSIHANDLE hRecord;
};

// ----------------------------------------------------------------------------
class gui
{
public:
	 gui(dbase& db) { hDBase = db.handle(); hGUI = 0; }
	~gui() { close(); }

	bool open()
	{
#ifdef __MINGW32__ // MSI library is not yet available for this project type
		return false;
#else
		return MsiEnableUIPreview(hDBase, &hGUI) == ERROR_SUCCESS;
#endif
	}

	void close()
	{
		if( hGUI )
		{
#ifndef __MINGW32__ // MSI library is not yet available for this project type
			MsiCloseHandle(hGUI);
#endif
			hGUI = 0;
		}
	}

private:
	friend class dialog;

	MSIHANDLE handle() const { return hGUI; }
	MSIHANDLE hDBase;
	MSIHANDLE hGUI;
};

// ----------------------------------------------------------------------------
class dialog
{
public:
	 dialog(gui& ui) { hGUI = ui.handle(); }
	~dialog() { close(); }

	bool open(LPCTSTR name)
	{
#ifdef __MINGW32__ // MSI library is not yet available for this project type
		return false;
#else
		return MsiPreviewDialog(hGUI, name) == ERROR_SUCCESS;
#endif
	}

	void close()
	{
#ifndef __MINGW32__ // MSI library is not yet available for this project type
		MsiPreviewDialog(hGUI, 0);
#endif
	}

private:
	MSIHANDLE hGUI;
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
	bool operator==(const folder& p) const { return key == p.key; }
	bool operator< (const folder& p) const { return key <  p.key; }

	tstring key;  // matched to by other tables
	tstring path; // "target" relative path of default names
	tstring def;  // default name to use
};

// ----------------------------------------------------------------------------
struct file
{
	bool operator==(const file& p) const { return key == p.key; }
	bool operator< (const file& p) const { return key <  p.key; }

	tstring key;    // matched to by other tables (this is the file's cab file name)
	tstring name;
	int     size;
	int     seq;
	int     folder; // index into folder array - -1 if no match found
};

// ----------------------------------------------------------------------------
struct registry
{
	void clear()
	{
		hKey    = 0;
		valtype = vallen = 0;
		key     = root   = keyname = valname = _T("");
		addkey  = false;

		value.clear();
	}

	HKEY        hKey;
	DWORD       valtype;
	DWORD       vallen;
	tstring     key;
	tstring     root;
	tstring     keyname;
	tstring     valname;
	bool        addkey;
	array<BYTE> value;
};

// ----------------------------------------------------------------------------
struct shortcut
{
	void clear()
	{
		key = dir = name = target = args = desc = hotkey = icon = iconIndex = showCmd = wrkDir = _T("");
	}

	tstring key;
	tstring dir;
	tstring name;
	tstring target;
	tstring args;
	tstring desc;
	tstring hotkey;
	tstring icon;
	tstring iconIndex;
	tstring showCmd;
	tstring wrkDir;
};

// ----------------------------------------------------------------------------
struct extractParms
{
	HWND     hMain;
	HWND     hMsg;
	tstring  msi;
	tstring  dir;
	tstrings comps; // components for user selected features to be installed
	bool     quit;
	int      rc;
};

}; // namespace msiX

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace msi
{

struct feature
{
	bool operator==(const feature& p) const { return hItem == p.hItem; }

	void clear() { hItem = 0; feat = title = desc = path = _T(""); display = -1; }

	HTREEITEM hItem;
	tstring   feat;
	tstring   title;
	tstring   desc;
	tstring   path;
	int       display;
};

BOOL CALLBACK  InstallDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK  ExtractDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
DWORD WINAPI   ExtractFunc(LPVOID pParam);
bool           Extract(HWND hMain, HWND hMsg, LPCTSTR msi, LPCTSTR dir, const bool& quit);

array<feature> AddFeatures(msiX::dbase& db, array<msiX::folder>& dbdirs, ctstring& product, ctstring& fpar, HWND hTree, HTREEITEM hPar);
void           SetFeaturesState(HWND hTree, HTREEITEM hItem, bool checked);

typedef BOOL (CALLBACK *tdBasicDlgProc)(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

HMODULE        ghModule       = NULL;
HWND           ghDlg          = NULL;
tdBasicDlgProc gpBasicDlgProc = NULL;
HFONT          ghFont         = NULL;

}; // namespace msi

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msi::IsValid(LPCTSTR msi)
{
#ifdef __MINGW32__ // MSI library is not yet available for this project type
	return false;
#else
	MSIHANDLE hDBase =  0;
	bool      opened =  MsiOpenDatabase(msi, MSIDBOPEN_READONLY, &hDBase) == ERROR_SUCCESS;
	bool      closed =  MsiCloseHandle(hDBase) == ERROR_SUCCESS;
	return    opened && closed;
#endif // __MINGW32__
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void msi::Init(HMODULE hModule, HWND hDlg, void* BasicDlgProc, HFONT hFont)
{
	ghModule       =  hModule;
	ghDlg          =  hDlg;
	gpBasicDlgProc = (tdBasicDlgProc)BasicDlgProc;
	ghFont         =  hFont;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msi::InstallToDirectory(HWND hWnd, LPCTSTR msi, LPCTSTR dir, bool& quit)
{
	msiX::extractParms parms;

	parms.hMain = hWnd;
	parms.hMsg  = 0;
	parms.msi   = msi;
	parms.dir   = dir;
	parms.quit  = false;
	parms.rc    = 0;

	quit        = true;

#ifdef _DEBUGTESTUI
/*	// various attempts to get the .msi packages gui working so that we can get the
	// various propertys populated via user interaction instead of via defaults
	// no such luck so far

	msiX::dbase db(msi);

	if( db.open() )
	{
		// the following works, even when the msi service is not running and is disabled,
		// but the user can't interact with the dialog box since it's shown in "preview" mode
//		msiX::gui ui(db);
//		ui.open();
//		msiX::dialog dbox(ui);
//		dbox.open(_T("WelcomeDlg"));
//		Sleep(15000);

		MSIHANDLE hProduct =  0;
		tstring   pkg      = _T("#") + string::totstr(db.handle());

		if( MsiOpenPackage(pkg.c_str(), &hProduct) == ERROR_SUCCESS )
		{
			// the DoAction call fails with ERROR_FUNCTION_NOT_CALLED even when the msi
			// service is running and enabled - the docs say the error message indicates
			// that "The action was not found." - but it exists in the InstallUISequence table
			uint ec;
			if( (ec = MsiDoAction(hProduct, _T("WelcomeDlg"))) == ERROR_SUCCESS )
			// the following works but attempts to do a regular msi service based install
//			if( (ec = MsiDoAction(hProduct, _T("INSTALL"))) == ERROR_SUCCESS )
			// neither of the following works - maybe because TARGETDIR was not set?
//			if( (ec = MsiDoAction(hProduct, _T("ADMIN"))) == ERROR_SUCCESS )
//			if( (ec = MsiDoAction(hProduct, _T("InstallAdminPackage"))) == ERROR_SUCCESS )
				MessageBox(hWnd, _T("Success"), _T("MsiDoAction"), MB_OK);
			else
				MessageBox(hWnd, _T("Failure"), _T("MsiDoAction"), MB_OK);

			MsiCloseHandle(hProduct);
		}
	}

	return false;*/

//	if( DialogBoxParam(GetModuleHandle(NULL), MAKEINTRESOURCE(IDD_INSTALL_MSI), hWnd, InstallDlgProc, 0) != IDOK )
	if( dlg::CreateModal(ghModule, ghDlg, IDD_INSTALL_MSI, InstallDlgProc, (LPARAM)&parms, ghFont) != IDOK )
		return true;

	if( parms.comps.empty() )
		return true;

#endif

	bool   ret = waitDlg::Begin(hWnd, ExtractDlgProc, ExtractFunc, &parms);
	quit       = parms.quit;
	return ret;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK msi::InstallDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static msiX::extractParms* pParms;
	static array<feature>      gFeats;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			dlg::Init(hDlg);

			if( pParms = (msiX::extractParms*)lParam )
			{
				gFeats.clear();

				tstring             fpar;
				array<msiX::folder> dbdirs;
				array<feature>      subfs, newfs;
				msiX::dbase         db(pParms->msi);

				HWND           hTree   = GetDlgItem (hDlg, IDC_LIST);
				SetWindowLong (hTree,  GWL_STYLE,  GetWindowLong(hTree, GWL_STYLE) | TVS_CHECKBOXES);
				tstring        product = msiX::getProperty(db, _T("ProductName"));
				int            ndirs   = msiX::getDirFullPaths(db, product, dbdirs);
				array<feature> feats   = AddFeatures(db, dbdirs, product, fpar, hTree, TVI_ROOT);

				while( feats.size() )
				{
					gFeats.insert(gFeats.end(), feats.begin(), feats.end());

					for( size_t f = 0; f < feats.size(); f++ )
					{
						subfs = AddFeatures(db, dbdirs, product, feats[f].feat, hTree, feats[f].hItem);
						newfs.insert(newfs.end(), subfs.begin(), subfs.end());
					}

					feats = newfs;
					newfs.clear();
				}
			}
		}
		break;

	case WM_COMMAND:
		{
			if( HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == IDOK && pParms )
			{
				tstring     comp;
				msiX::dbase db(pParms->msi);
				HWND        hTree = GetDlgItem(hDlg, IDC_LIST);

				for( size_t f = 0; f < gFeats.size(); f++ )
				{
					if( TreeView_GetCheckState(hTree, gFeats[f].hItem) )
					{
						msiX::view   fcv(db);
						tstring      sql = _T("SELECT Component_ FROM FeatureComponents WHERE Feature_ = '") + tstring(gFeats[f].feat) + _T("'");

						if( fcv.open(sql) )
						{
							msiX::record fcr(fcv);

							while( fcr.fetch() )
							{
								if( fcr.get(1, comp) )
								{
									if( std::find(pParms->comps.begin(), pParms->comps.end(), comp) == pParms->comps.end() )
										pParms->comps.push_back(comp);
								}
							}
						}
					}
				}
			}
		}
		break;

	case WM_NOTIFY:
		{
			LPNMHDR pNMH = (LPNMHDR)lParam;

			if( pNMH->code == (UINT)NM_CLICK )
			{
				DWORD         mpos    =   GetMessagePos();
				POINTS        cpos    =   MAKEPOINTS(mpos);
				TVHITTESTINFO hti     = { cpos.x, cpos.y, 0, 0 };
				int           noff    =   MapWindowPoints(0, pNMH->hwndFrom, &hti.pt, 2);
				HTREEITEM     hItem   =   TreeView_HitTest(pNMH->hwndFrom, &hti);
				bool          checked =   hItem ? TreeView_GetCheckState(pNMH->hwndFrom, hItem) == TRUE : false;

				if( hItem && (hti.flags & TVHT_ONITEMSTATEICON) == TVHT_ONITEMSTATEICON )
					SetFeaturesState(pNMH->hwndFrom, hItem, !checked);
			}
			else
			if( pNMH->code == TVN_SELCHANGED )
			{
				feature      feat;
				LPNMTREEVIEW pNMTV = (LPNMTREEVIEW)pNMH;
				feat.hItem         =  pNMTV->itemNew.hItem;

				array<feature>::iterator it = std::find(gFeats.begin(), gFeats.end(), feat);

				if( it != gFeats.end() )
				{
					SetDlgItemText(hDlg, IDC_DESC, it->desc.c_str());
					SetDlgItemText(hDlg, IDC_PATH, it->path.c_str());
				}
			}
		}
		break;
	}

	return gpBasicDlgProc ? gpBasicDlgProc(hDlg, uMsg, wParam, lParam) : FALSE;
}

// ----------------------------------------------------------------------------
array<msi::feature> msi::AddFeatures(msiX::dbase& db, array<msiX::folder>& dbdirs, ctstring& product, ctstring& fpar, HWND hTree, HTREEITEM hPar)
{
	array<feature> ret;
	feature        feat;
	msiX::view     fv(db);
	TVINSERTSTRUCT tvis  = { hPar, TVI_LAST, TVIF_TEXT | TVIF_STATE, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	tstring        sql   =  _T("SELECT * FROM Feature WHERE Feature_Parent ");

	sql +=  fpar.size() ? _T("= '") + fpar + _T("'") : _T("IS NULL");
	sql += _T(" ORDER BY Display");

	if( fv.open(sql) )
	{
		msiX::record fr(fv);

		while( fr.fetch() )
		{
			feat.clear();

			if( fr.get(1, feat.feat) && fr.get(3, feat.title) && fr.get(4, feat.desc) && fr.get(5, feat.display) && fr.get(7, feat.path) )
			{
				if( feat.path.size() )
				{
					tstring  path  =  msiX::getDirFullPath(feat.path, dbdirs);

					if( feat.path ==  path )
						feat.path  = _T("?");
					else
					{
						feat.path     =  path;
						tstring jpep  =  gRuntime.wrkpath + JPESHPTH2 + path;
						int     sfn   =  main::  GetJPESpecialFolder(jpep, false);
						tstring jpes  =  main::  GetJPESpecialFolder(sfn, true);
						tstring sfp   =  shell:: GetSpecialFolder(sfn, false);
						path          =  sfp +   path.substr(jpes.size());

						if( sfn != -1 && jpes.size() && sfp.size() )
							feat.path =  path;
					}
				}
				else
				if( fpar.empty() )
				{
					feat.path = _T("?");
				}

				if( feat.display > 0 )
				{
					feat.title          =  feat.title.empty() && fpar.empty() ? product : feat.title;
					tvis.item.pszText   = (LPTSTR)feat.title.c_str();
					tvis.item.state     =  feat.display % 2 ? TVIS_EXPANDED : 0;
					tvis.item.stateMask =  0xFFFFFFFF;
					feat.hItem          =  TreeView_InsertItem(hTree, &tvis);

					if( feat.hItem )
					{
						TreeView_SetCheckState(hTree, feat.hItem, TRUE);
						ret.push_back(feat);
					}
				}
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
void msi::SetFeaturesState(HWND hTree, HTREEITEM hItem, bool checked)
{
	HTREEITEM hChild = TreeView_GetChild(hTree, hItem);

	while( hChild )
	{
		TreeView_SetCheckState(hTree, hChild, checked ? TRUE : FALSE);
		SetFeaturesState(hTree, hChild, checked);

		hChild = TreeView_GetNextSibling(hTree, hChild);
	}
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

			if( pParms )
				pParms->hMsg = hDlg;

			return TRUE;
		}
		break;

	case WM_WAITINIT:
		{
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

			SetWindowText  (hDlg, msiX::dbtitle.c_str());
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
						msiX::extractParms* pParms = (msiX::extractParms*)waitDlg::GetInitParam(hDlg);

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
	CoInitialize(0);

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

	CoUninitialize();
	return rc;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msi::Extract(HWND hDlg, HWND hMsg, LPCTSTR msi, LPCTSTR dir, const bool& quit)
{
	msiX::dbase           db(msi);
	array<msiX::media>    dbcabs;
	array<msiX::folder>   dbdirs;
	array<msiX::file>     dbfiles;
	array<msiX::registry> dbregs;
	array<msiX::shortcut> dblnks;
	int                   maxSeq  = 1;
	tstring               product = main::LoadText(_T("DirUnknown"));
	bool                  ret     = false;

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
				msg += dbdirs[dbfiles[f].folder].path + PATHSEP + dbfiles[f].name + _T("\n");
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
			tstring tod = tdir + PATHSEP + _T("CDrive") + PATHSEP + product;

			main::CreateDirHierarchy(tod.c_str());

			for( size_t f = 0; f < files.size(); f++ )
			{
				if( quit ) break;

				if( IsWindowVisible(hMsg) )
					SendDlgItemMessage(hMsg, IDC_PBAR, PBM_SETPOS, f+1, 0);

				frf = tdir + PATHSEP + files[f];
				tof = tod  + PATHSEP + files[f];
				MoveFile(frf.c_str(), tof.c_str());
			}
		}
	}

	if( ret && !quit )
	{
		tstrings paths, folders;
		tstring  path,  jpep = gRuntime.wrkpath + JPESHPTH2;

		main::FindFiles(dir, _T("*.*"), paths, true, false, false, false, true);

		for( tstringIt it = paths.begin(); it != paths.end(); ++it )
		{
			path = jpep + *it;

			if( main::GetJPESpecialFolder(path, true) == -1 )
				folders.push_back(*it); // only move non-special folders to C Drive folder
		}

		if( folders.size() && !quit )
		{
			if( IsWindowVisible(hMsg) )
			{
				tstring             msg = main::LoadText(_T("Moving unprocessed folders to C:\\")) + product + _T("...");
				dlg::SetCtlTxt    (hMsg,  IDC_TEXT3, msg.c_str());
				SendDlgItemMessage(hMsg,  IDC_PBAR,  PBM_SETRANGE32, 0, folders.size());
			}

			tstring frf,  tof;
			tstring tod = tdir + PATHSEP + _T("CDrive") + PATHSEP + product;

			main::CreateDirHierarchy(tod.c_str());

			for( size_t f = 0; f < folders.size(); f++ )
			{
				if( quit ) break;

				if( IsWindowVisible(hMsg) )
					SendDlgItemMessage(hMsg, IDC_PBAR, PBM_SETPOS, f+1, 0);

				frf = tdir + PATHSEP + folders[f];
				tof = tod  + PATHSEP + folders[f];
				MoveFile(frf.c_str(), tof.c_str());
			}
		}
	}

	if( ret && !quit )
	{
		if( IsWindowVisible(hMsg) )
		{
			tstring msg = main::LoadText(_T("Creating registry content..."));
			dlg::SetCtlTxt(hMsg, IDC_TEXT3, msg.c_str());
		}

		if( ret = msiX::getRegistryInfo(db, dbdirs, dbfiles, dbregs) )
		{
			if( PkgRegInit() )
			{
				array<msiX::registry> bads;
				bool                  okay, okay1, okay2;

				for( size_t r = 0; r < dbregs.size(); r++ )
				{
					jpeRegKey reg;

					okay  = true;
					okay  = okay &&  reg.Create(dbregs[r].hKey, dbregs[r].keyname.c_str()) == ERROR_SUCCESS;
					okay1 = okay && !dbregs[r].addkey && reg.SetValueEx(dbregs[r].valname.c_str(), 0, dbregs[r].valtype, &dbregs[r].value.front(), dbregs[r].vallen) == ERROR_SUCCESS;
					okay2 = okay &&  dbregs[r].addkey;
					okay  = okay &&  reg.Close() == ERROR_SUCCESS;
					okay  = okay && (okay1 || okay2);
					if(    !okay )   bads.push_back(dbregs[r]);
				}

				PkgRegDeInit();

				jpeRegKey::Dump(false);

				if( bads.size() )
				{
					tstring msg;
					for( size_t b = 0; b < bads.size(); b++ )
						msg += _T("Key:\t") + bads[b].keyname + _T("\nValue:\t") + bads[b].valname + _T("\n\n");
					ErrorMsg(hDlg, msg, _T(""));
				}
			}
		}
	}

	if( ret && !quit )
	{
		if( IsWindowVisible(hMsg) )
		{
			tstring msg = main::LoadText(_T("Creating shortcuts..."));
			dlg::SetCtlTxt(hMsg, IDC_TEXT3, msg.c_str());
		}

		if( ret = msiX::getShortcutInfo(db, dbdirs, dbfiles, dblnks) )
		{
			for( size_t l = 0; l < dblnks.size(); l++ )
			{
				tstring folder = tdir   + PATHSEP + dblnks[l].dir;
				tstring path   = folder + PATHSEP + dblnks[l].name + _T(".lnk");
				tstring jpetgt = gRuntime.wrkpath + JPESHPTH2      +  dblnks[l].target;
				tstring jpewrk = gRuntime.wrkpath + JPESHPTH2      +  dblnks[l].wrkDir;
				tstring jpeico = gRuntime.wrkpath + JPESHPTH2      +  dblnks[l].icon;
				int     icondx = dblnks[l].iconIndex.size() > 0    ? _ttoi(dblnks[l].iconIndex.c_str()) : 0;

				tstring target = main::GetJPESpecialFolderSystSubf(jpetgt, 0);
				tstring wrkdir = main::GetJPESpecialFolderSystSubf(jpewrk, 0);
				tstring icopth = main::GetJPESpecialFolderSystSubf(jpeico, 0);

				if( dblnks[l].wrkDir.empty() )
				{
					wrkdir = string::split(target, true, true, false, false);
					wrkdir = wrkdir.substr(0, wrkdir.size()-1);
				}

				if( dblnks[l].icon.empty() )
				{
					tstringi tgtext = string::split(jpetgt, false, false, false, false);
					bool     canuse = tgtext == _T(".dll") || tgtext == _T(".exe") || tgtext == _T(".ico");
					icopth = canuse ? target :  _T("");
					icondx = 0;
				}

				main ::CreateDirHierarchy(folder.c_str());
				shell::SetLinkInfo(path, &target, &wrkdir, &dblnks[l].args, &dblnks[l].desc, &icopth, &icondx);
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
static       array<msiX::file>*   cb_dbfiles;

// ----------------------------------------------------------------------------
bool msiX::expandCAB(HWND hMsg, LPCTSTR dir, LPCTSTR file, LPCBYTE data, size_t dasz, const array<msiX::folder>& dbdirs, array<msiX::file>& dbfiles, tstrings& files)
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
		int     dbd = cb_dbfiles->at(dbcabfd-1).folder;
		tstring frf = file;
		tstring frp = path;
		tstring tof = cb_dbfiles->at(dbcabfd-1).name;
		tstring top = tstring(cb_dbdir) + PATHSEP;
		top        += dbd != -1 ? cb_dbdirs->at(dbd).path : _T("");
		top        += PATHSEP + tof;

		cb_dbfiles->at(dbcabfd-1).key = frf;

		if( top.find(_T(":"), 2) != tstring::npos )
		{
			size_t  colp = tstring::npos;
			tstring tod  = tstring(cb_dbdir) + PATHSEP;
			tod         += dbd != -1 ? cb_dbdirs->at(dbd).path : _T("");

			if( (colp = tod.find(_T(":"), 2)) != tstring::npos )
				tod   = tod.substr(0, colp);
			if( (colp = tof.find(_T(":")))    != tstring::npos )
				tof   = tof.substr(0, colp);

			top = tod + PATHSEP + tof;
		}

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

			if( !path::Exists(top) )
			{
//				quit = !MoveFile(frp.c_str(), top.c_str());
				quit = !MoveFileEx(frp.c_str(), top.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
			}
			else
			{
				DeleteFile(frp.c_str());
			}

#ifdef _DEBUGCATCH
		if( quit )
		{
			DWORD   le     = GetLastError();
			LPCTSTR frpsz  = frp.c_str();
			LPCTSTR topsz  = top.c_str();
			LPVOID  msgBuf = 0;

			FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
						  NULL, le, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&msgBuf, 0, 0);

			tstring msg    = _T("From path:\t") + frp + _T("\n") + _T("To path:\t") + top + _T("\n\n") + (LPCTSTR)msgBuf;
			LPCTSTR ttl    = _T("CAB Extracted File Rename and Move Error");

			LocalFree (msgBuf);
			MessageBox((HWND)pv, msg.c_str(), ttl, MB_OK | MB_ICONINFORMATION);
		}
#endif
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
				ret = def + PATHSEP + ret;
			else
				ret = def;
		}

		if( !dr.get (2, key) ) break;
	}

	return ret;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getDirFullPath(ctstring& dir, const array<msiX::folder>& dbdirs)
{
	msiX::folder fnd;
	tstring      ret = dir;

	fnd.key =    dir;

	array<msiX::folder>::const_iterator it = std::find(dbdirs.begin(), dbdirs.end(), fnd);

	if( it != dbdirs.end() )
		ret = it->path;

	return ret;
}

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
	tstring       td = main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES) + PATHSEP + product;

	while( dr1.fetch() )
	{
		if( dr1.get(1, fold.key) && dr1.get(2, key1) && dr1.path(3, fold.def) )
		{
#ifdef _DEBUG
			if( fold.key == _T("Africa") )
				bool breakit = true;
			if( fold.def.find(_T("system32")) != tstring::npos )
				bool breakit = true;
#endif
			if( (spf = getDirPropertyPath(fold.key, stop)).empty() && !stop )
			{
				key2 = key1;

				while( key2.size() && (spf = getDirPropertyPath(key2, stop)).empty() && !stop )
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
#ifdef _DEBUG
								if( def2.find(_T("system32")) != tstring::npos )
									bool breakit = true;
#endif
								if( fold.path.size() )
									fold.path = def2 + PATHSEP + fold.path;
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
					fold.path  =  fold.path.size() ? spf + PATHSEP + fold.path : spf;

				if( fold.path == spf && (key1 == TARGETDIR || fold.key == SOURCEDIR) )
				{
					fold.def  =  spf;
				}
				else
				if( fold.path.size() && fold.def.size() && fold.def != _T(".") )
				{
					if( (spf = getDirPropertyPath(fold.def, stop)).size() )
						fold.path  = spf; // guard against hardcoded defaults like system32
					else
						fold.path += PATHSEP + fold.def;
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
tstring msiX::getDirPropertyPath(ctstring& dir, bool& stop)
{
//	static LPCTSTR      spf[]   = {  SOURCEDIR, TARGETDIR, _T("AppDataFolder"), _T("CommonAppDataFolder"), _T("CommonFilesFolder"),     _T("DesktopFolder"), _T("FavoritesFolder "), _T("NetHoodFolder"), _T("PersonalFolder"), _T("PrintHoodFolder"), _T("ProgramFilesFolder"), _T("ProgramFiles64Folder"), _T("ProgramMenuFolder"), _T("RecentFolder"), _T("SendToFolder"), _T("StartMenuFolder"), _T("StartupFolder"), _T("SystemFolder"), _T("System16Folder"), _T("System32"), _T("System"), _T("WindowsFolder") };
//	static const int    spfID[] = { -1,        -1,          CSIDL_APPDATA,       CSIDL_COMMON_APPDATA,      CSIDL_PROGRAM_FILES_COMMON,  CSIDL_DESKTOP,       CSIDL_FAVORITES,        CSIDL_NETHOOD,       CSIDL_PERSONAL,       CSIDL_PRINTHOOD,       CSIDL_PROGRAM_FILES,      CSIDL_PROGRAM_FILES,        CSIDL_PROGRAMS,          CSIDL_RECENT,       CSIDL_SENDTO,       CSIDL_STARTMENU,       CSIDL_STARTUP,       CSIDL_SYSTEM,       CSIDL_SYSTEM,         CSIDL_SYSTEM,   CSIDL_SYSTEM, CSIDL_WINDOWS };
	static LPCTSTR      spf[]   = {  SOURCEDIR, TARGETDIR, _T("AppDataFolder"), _T("CommonAppDataFolder"), _T("CommonFilesFolder"),     _T("DesktopFolder"),     _T("FavoritesFolder "), _T("NetHoodFolder"), _T("PersonalFolder"), _T("PrintHoodFolder"), _T("ProgramFilesFolder"), _T("ProgramFiles64Folder"), _T("ProgramMenuFolder"), _T("RecentFolder"), _T("SendToFolder"), _T("StartMenuFolder"), _T("StartupFolder"), _T("SystemFolder"), _T("System16Folder"), _T("System32"), _T("System"),  _T("WindowsFolder") };
	static const int    spfID[] = { -1,        -1,          CSIDL_APPDATA,       CSIDL_COMMON_APPDATA,      CSIDL_PROGRAM_FILES_COMMON,  CSIDL_DESKTOPDIRECTORY,  CSIDL_FAVORITES,        CSIDL_NETHOOD,       CSIDL_PERSONAL,       CSIDL_PRINTHOOD,       CSIDL_PROGRAM_FILES,      CSIDL_PROGRAM_FILES,        CSIDL_PROGRAMS,          CSIDL_RECENT,       CSIDL_SENDTO,       CSIDL_STARTMENU,       CSIDL_STARTUP,       CSIDL_SYSTEM,       CSIDL_SYSTEM,         CSIDL_SYSTEM,   CSIDL_SYSTEM,  CSIDL_WINDOWS };
	static const size_t spfn    =    SIZEOF(spf);

#ifdef _DEBUG
	if( dir.find(_T("system32")) != tstring::npos )
		bool breakit = true;
#endif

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
bool msiX::getFileDirectoryInfo(HWND hMsg, dbase& db, ctstring& product, array<msiX::folder>& dbdirs, array<msiX::file>& dbfiles)
{
	if( IsWindowVisible(hMsg) )
		dlg::SetCtlTxt (hMsg, IDC_TEXT3, _T("Retrieving file and directory info..."));

	tstring    cdir;
	msiX::view sv(db);
	LPCTSTR    sql = _T("SELECT FileName, FileSize, Directory_, Sequence FROM File, Component WHERE Component_ = Component ORDER BY Sequence");
	bool       ret =  false;

	if( sv.open(sql) )
	{
		msiX::folder defd;
		msiX::file   file;
		msiX::record sr(sv);

		int          df = dbdirs.size();
		tstring      td = main::GetJPESpecialFolder(CSIDL_PROGRAM_FILES) + PATHSEP + product;
		defd.key  =  td;
		defd.path =  td;
		defd.def  =  td;

		dbdirs.push_back(defd);

		while( sr.fetch() )
		{
			if( sr.path(1, file.name) && sr.get(2, file.size) && sr.get(3, cdir) && sr.get(4, file.seq) &&
				file.name.size()                              && cdir.size() )
			{
				file.key    =  file.name; // default to same name
				file.folder = -1;

				 for( size_t d = 0; d < dbdirs.size(); d++ )
				 {
					if( cdir == dbdirs[d].key )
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
tstring msiX::getFileFullPath(ctstring& file, const array<msiX::folder>& dbdirs, const array<msiX::file>& dbfiles)
{
	msiX::file fnd;
	tstring    ret = file;

	fnd.key =  file;

	array<msiX::file>::const_iterator it = std::find(dbfiles.begin(), dbfiles.end(), fnd);

	if( it !=  dbfiles.end() )
	{
		if( it->folder >= 0 && (size_t)it->folder < dbdirs.size() )
			ret = dbdirs[it->folder].path + PATHSEP + it->name;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getJPETokenizedPath(ctstring& path)
{
	tstring subf;
	tstring ret  =  path;
	tstring jpep =  gRuntime.wrkpath + JPESHPTH2 +  ret;
	int     sfn  =  main::GetJPESpecialFolder(jpep, subf);
	if(     sfn != -1 )
		    ret  = _T("%JPE") + string::totstr(sfn) + _T("L%") + subf;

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
bool msiX::getRegistryInfo(dbase& db, const array<msiX::folder>& dbdirs, const array<msiX::file>& dbfiles, array<msiX::registry>& dbregs)
{
	tstring    val;
	msiX::view rv(db);
	tstring    sql = _T("SELECT * FROM Registry");
	bool       ret =  true, keep;

	if( rv.open(sql) )
	{
		msiX::registry dbreg;
		msiX::record   rr(rv);

		while( rr.fetch() )
		{
			dbreg.clear();

			if( rr.get(1, dbreg.key)     && rr.get(2, dbreg.root) && rr.get(3, dbreg.keyname) &&
				rr.get(4, dbreg.valname) && rr.get(5, val) )
			{
				switch( _ttoi(dbreg.root.c_str()) )
				{
				case 0: dbreg.hKey = HKEY_CLASSES_ROOT;  break;
				case 1: dbreg.hKey = HKEY_CURRENT_USER;  break;
				case 2: dbreg.hKey = HKEY_LOCAL_MACHINE; break;
				case 3: dbreg.hKey = HKEY_USERS;         break;
				}

				if( val == _T("\"[#FID_PXCPrevHost]\"") )
					bool breakit = true;

				if( val.size() )
					val = getUntokenized(db, val);

				if( val.size() )
					val = getUntokenizedPath(val, dbdirs, true);

				if( val.size() )
					val = getFileFullPath(val, dbdirs, dbfiles);

				if( val.size() )
					val = getDirFullPath(val, dbdirs);

				if( val.size() )
					val = getJPETokenizedPath(val);

				keep          = true;
				dbreg.valtype = REG_SZ;

				if( val.empty() )
				{
					if( dbreg.valname.size() == 1 )
					{
						switch( dbreg.valname[0] )
						{
						case _T('*'):
						case _T('+'): dbreg.addkey = true;  break;
						case _T('-'): keep         = false; break;
						}
					}
				}
				else
				{
					if( val[0] == _T('#') )
					{
						if( val.size() > 2 )
						{
							int skip = 0;

							switch( val[1] )
							{
							case _T('x'): dbreg.valtype = REG_BINARY;    skip = 2; break;
							case _T('%'): dbreg.valtype = REG_EXPAND_SZ; skip = 2; break;
							default:      dbreg.valtype = REG_DWORD;     skip = 1; break;
							}

							if( skip )
								val = val.substr(skip);
						}
						else
						{
							val           = val.substr(1);
							dbreg.valtype = REG_DWORD;
						}
					}
				}

				if( keep )
				{
					switch( dbreg.valtype )
					{
					case REG_SZ:
					case REG_EXPAND_SZ: dbreg.vallen = (val.size()+1)*sizeof(tchar); break;
					case REG_BINARY:    dbreg.vallen =  val.size();                  break;
					case REG_DWORD:     dbreg.vallen =  sizeof(DWORD);               break;
					}

					dbreg.value.resize(dbreg.vallen);

					switch( dbreg.valtype )
					{
					case REG_SZ:
					case REG_EXPAND_SZ:
						{
							for( size_t b = 0; b < dbreg.vallen; b++ )
								dbreg.value[b] = (*((LPBYTE)val.c_str() + b));
						}
						break;

					case REG_BINARY:
						{
							for( size_t b = 0; b < dbreg.vallen; b++ )
								dbreg.value[b] = 0;
						}
						break;

					case REG_DWORD:
						{
							DWORD dword = _ttoi(val.c_str());
							for( size_t b = 0; b < dbreg.vallen; b++ )
								dbreg.value[b] = (*((LPBYTE)&dword + b));
						}
						break;
					}

					dbregs.push_back(dbreg);
				}
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool msiX::getShortcutInfo(dbase& db, const array<msiX::folder>& dbdirs, const array<msiX::file>& dbfiles, array<msiX::shortcut>& dblnks)
{
	msiX::view sv(db);
	tstring    sql = _T("SELECT * FROM Shortcut ORDER BY Shortcut");
	bool       ret =  true;

	if( sv.open(sql) )
	{
		tstring        sc;
		msiX::shortcut dblnk;
		msiX::record   sr(sv);

		while( sr.fetch() )
		{
			dblnk.clear();

			if( sr.get(1,  dblnk.key)       && sr.get(2,  dblnk.dir)     && sr.path(3,  dblnk.name)   &&
				sr.get(4,  sc)              && sr.get(5,  dblnk.target)  && sr.get (6,  dblnk.args)   &&
				sr.get(7,  dblnk.desc)      && sr.get(8,  dblnk.hotkey)  && sr.get (9,  dblnk.icon)   &&
				sr.get(10, dblnk.iconIndex) && sr.get(11, dblnk.showCmd) && sr.get (12, dblnk.wrkDir) &&
				dblnk.key.size() )
			{
				{	// process advertised shortcuts
					msiX::view   fv(db);
					tstring      sql = _T("SELECT Feature FROM Feature WHERE Feature = '") + dblnk.target + _T("'");
					if( !fv.open(sql) )  continue; // bad query
					{
						msiX::record fr(fv);
						if( fr.fetch() ) // it's an advertised shortcut if target is a feature
						{
							msiX::view   cv(db);
							tstring      sql = _T("SELECT KeyPath FROM Component WHERE Component = '") + sc + _T("'");
							if( !cv.open(sql) )      continue; // bad query
							{
								tstring        kp;
								msiX::record   cr(cv);
								if( !cr.fetch() )    continue; // not found
								if( !cr.get(1, kp) ) continue; // error
								dblnk.target = kp;             // shortcut target
								dblnk.icon.clear();            // force to not be set for now
							}
						}
					}
				}

				dblnk.target = getUntokenizedPath (dblnk.target, dbdirs, false);

				if( dblnk.target.size() )
					dblnk.target = getFileFullPath(dblnk.target, dbdirs, dbfiles);

				if( dblnk.dir.size() )
					dblnk.dir    = getDirFullPath (dblnk.dir,    dbdirs);

				if( dblnk.wrkDir.size() )
					dblnk.wrkDir = getDirFullPath (dblnk.wrkDir, dbdirs);

				dblnks.push_back(dblnk);
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getUntokenized(dbase& db, ctstring& str)
{
	size_t  pos = 0,   tokbeg, tokend, toklen;
	tstring ret = str, prop;

	while( ret.size() > 3 && pos < ret.size() )
	{
		tokbeg = ret.find(_T('['), pos);
		tokend = ret.find(_T(']'), pos);

		if( tokbeg == tstring::npos ) break;
		if( tokend == tstring::npos ) break;
		if( tokend <= tokbeg        ) break;

		toklen = tokend - tokbeg;
		prop   = ret.substr(tokbeg+1, toklen-1);
		prop   = getProperty(db, prop);

		if( prop.size() )
			ret.replace(tokbeg, toklen+1, prop);
		else
			pos = tokend + 1;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getUntokenizedPath(ctstring& value, const array<msiX::folder>& dbdirs, bool jpeTokenize)
{
	tstring ret   = value;
	size_t  tgtsz = ret.size();

	if( tgtsz > 3 )
	{
		size_t tokbeg = ret.find(_T('['));
		size_t tokend = ret.find(_T(']'));

		if( tokbeg == 0 && ret[1] == _T('#') && tokend == tgtsz-1 )
		{
			ret = ret.substr(2, tgtsz-3);
		}
		else
		if( tokbeg != tstring::npos && tokend != tstring::npos )
		{
			bool    stop;
			tstring prop = ret.substr(tokbeg+1, tokend-tokbeg-1);
			tstring path = getDirPropertyPath(prop, stop);

			if( path.empty() )
				path     = getDirFullPath(prop, dbdirs);

			if( path.size() )
			{
				if( jpeTokenize )
					path = msiX::getJPETokenizedPath(path);

				if( tokbeg == 0 )
				{
					tstring rest = ret.substr(tokend+1);
					ret          = rest.empty() ? path : path + PATHSEP + rest;
				}
				else
				{
					// don't know what to do here with the property's path
				}
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring msiX::getValue(dbase& db, ctstring& gettbl, ctstring& getcol, ctstring& keycol, ctstring& keyval)
{
	view    pv(db);
	tstring getval;
	tstring sql = _T("SELECT ") + getcol + _T(" FROM ") + gettbl + _T(" WHERE ") + keycol + _T(" = '") + keyval + _T("'");

	if( pv.open(sql) )
	{
		record pr(pv);
		if( pr.fetch() )
			pr.get(1, getval);
	}

	return getval;
}

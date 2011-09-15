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
#include "syncDirs.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define  stdarray array
#define  WFD      WIN32_FIND_DATA
#define  WFAD     WIN32_FILE_ATTRIBUTE_DATA
#define  RESSIZE  1000

#define _USEMAP

enum updateMode
{
	umRunning=1,
	umChekInit1,
	umChekInit2,
	umChekDiff,
	umChekDone,
	umCheking,
	umSyncInit,
	umSyncDone,
	umSyncing
};

#ifdef _USEMAP
struct fileInfoKey
{
	tstring path;

	bool operator < (const fileInfoKey& p) const { return path < p.path; }
};

struct fileInfoDat
{
	WFD wfd;
};
#endif // ifdef _USEMAP

struct fileInfo
{
	tstring path;
	WFD     wfd;

	bool operator < (const fileInfo& p) const { return path < p.path; }
};

struct logInfo
{
	fileInfo from;
	WFAD     fad;  // the to's attributes
	tstring  msg;
};

struct syncInfo
{
	HWND    hDlg;
	tstring fromdir;
	tstring todir;
	bool    check;
	bool    check1;
	bool    sync;
};

#ifdef  _USEMAP
typedef stdmap  <fileInfoKey, fileInfoDat>             fileInfos;
typedef stdmap  <fileInfoKey, fileInfoDat>::iterator   fileInfoIt;
typedef stdmap  <fileInfoKey, fileInfoDat>::value_type fileInfoVT;
#else
typedef stdarray<fileInfo>           fileInfos;
typedef stdarray<fileInfo>::iterator fileInfoIt;
#endif

typedef stdarray<logInfo>            logInfos;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool    SyncOneWay(syncInfo* si);
DWORD   WINAPI SyncOneWayThread(VOID* pParam);
bool    CopyFiles(HWND hDlg, LPCTSTR fromdir, LPCTSTR todir, const tstrings& froms, const tstrings& tos, size_t begobject, size_t numobjects, int64 begbytes, int64 numbytes);
void    CreateDirHierarchy(LPCTSTR path, SECURITY_ATTRIBUTES* sa);
size_t  GetChanges1(HWND hDlg, ctstring& fromdir, ctstring& todir, tstrings& fromdirs, tstrings& todirs, tstrings& fromfiles, tstrings& tofiles, size_t& numdirs, size_t& numfiles, int64& numbytes, int64& chgbytes);
size_t  GetChanges2(HWND hDlg, ctstring& fromdir, ctstring& todir, tstrings& fromdirs, tstrings& todirs, tstrings& fromfiles, tstrings& tofiles, size_t& numdirs, size_t& numfiles, int64& numbytes, int64& chgbytes);
void    GetContents(HWND hDlg, bool from, LPCTSTR dir, fileInfos& fiDires, fileInfos& fiFiles);
bool    GetEntryDiff(ctstring& from, ctstring& to, bool dir, bool fromfnd, bool tofnd, const WFD& fromwfd, const WFD& towfd, tstrings& fromdirs, tstrings& todirs, tstrings& fromfiles, tstrings& tofiles, size_t& numdirs, size_t& numfiles, size_t& changes, int64& numbytes, int64& chgbytes);
bool    KillDirs (HWND hDlg, LPCTSTR fromdir, LPCTSTR todir, const tstrings& froms, const tstrings& tos);
bool    KillFiles(HWND hDlg, LPCTSTR fromdir, LPCTSTR todir, const tstrings& froms, const tstrings& tos);
bool    MakeDirs (HWND hDlg, LPCTSTR fromdir, LPCTSTR todir, const tstrings& froms, const tstrings& tos, size_t begobject, size_t numobjects, int64 begbytes, int64 numbytes);
void    UpdateProgress(HWND hDlg, size_t object, size_t numobjects, int64 bytes, int64 numbytes, updateMode mode);

// ----------------------------------------------------------------------------
tstring strFullPath(ctstring& path);
tstring strFullPath(LPCTSTR   path);
tstring strSize(int64 size);
tstring strSize(DWORD sizeLow, DWORD sizeHigh);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL     gSyncStop;
bool     gSyncError;
logInfos gSyncLog;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SyncDirs(HWND hDlg, ctstring& fromDir, ctstring& toDir)
{
	bool check  = true;
	bool check1 = true;
	bool sync   = true;
	bool flip   = false;

	HWND hFocus = GetFocus();

	static syncInfo si;

	gSyncLog.clear();
	gSyncStop  = FALSE;
	gSyncError = false;

	si.hDlg    = hDlg;
	si.fromdir = flip ? toDir   : fromDir;
	si.todir   = flip ? fromDir : toDir;
	si.check   = check;
	si.check1  = check1;
	si.sync    = sync;

	if( *si.fromdir.rbegin() != _T('\\') )
		 si.fromdir          += _T('\\');

	if( *si.todir.rbegin()   != _T('\\') )
		 si.todir            += _T('\\');

	return SyncOneWay(&si);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct getInfo
{
	HWND      hDlg;
	bool      from;
	tstring   path;
	fileInfos fiDires;
	fileInfos fiFiles;
};

// ----------------------------------------------------------------------------
bool SyncOneWay(syncInfo* si)
{
//	DWORD  tid;
//	CloseHandle(CreateThread(NULL, 0, SyncOneWayThread, (VOID*)si, 0, &tid));
//	return true;
	return SyncOneWayThread((VOID*)si) == 0;
}

// ----------------------------------------------------------------------------
DWORD WINAPI GetContentsThread(VOID* pParam)
{
	CoInitialize(0);
	getInfo* gi = (getInfo*)pParam;
	GetContents(gi->hDlg, gi->from, gi->path.c_str(), gi->fiDires, gi->fiFiles);
	CoUninitialize();
	return 0;
}

// ----------------------------------------------------------------------------
DWORD WINAPI SyncOneWayThread(VOID* pParam)
{
	tstrings frdirs, todirs;
	tstrings frfils, tofils;

	syncInfo si = *((syncInfo*)pParam);

	size_t changes  = 0;
	size_t numdirs  = 0;
	size_t numfiles = 0;
	int64  numbytes = 0;
	int64  chgbytes = 0;

	frdirs.reserve(RESSIZE);
	todirs.reserve(RESSIZE);
	frfils.reserve(RESSIZE);
	tofils.reserve(RESSIZE);

	if( si.check1 )
	{
		UpdateProgress(si.hDlg, 0, 0, 0, 0, umChekInit1);
		changes = GetChanges1(si.hDlg, si.fromdir, si.todir, frdirs, todirs, frfils, tofils, numdirs, numfiles, numbytes, chgbytes);
	}
	else
	{
		UpdateProgress(si.hDlg, 0, 0, 0, 0, umChekInit2);
		changes = GetChanges2(si.hDlg, si.fromdir, si.todir, frdirs, todirs, frfils, tofils, numdirs, numfiles, numbytes, chgbytes);
	}

	size_t numobjects = numdirs    + numfiles;
	size_t numdone    = numobjects - changes;
	int64  bytdone    = numbytes   - chgbytes;
	size_t chgdirs    = frdirs. size();
	size_t chgfiles   = frfils.size();
	bool   okay       = changes == 0;
	bool   enuffree   = true;

	if( !gSyncStop && chgbytes > 0 )
	{
		ULARGE_INTEGER bytesFree;
		bytesFree.QuadPart = 0;
		GetDiskFreeSpaceEx(si.todir.c_str(), &bytesFree, NULL, NULL);

		if( bytesFree.QuadPart < (ULONGLONG)chgbytes )
		{
			tstring msg = _T("There is not enough free space available to perform the sync.\n\nThere are ") + strSize(bytesFree.QuadPart) + _T(" free but ") + strSize(chgbytes) + _T(" are required.");
//			MessageBox(si.hDlg, msg.c_str(), APPMSGTITLE, MB_OK);
			gSyncError = true;
			enuffree = false;
		}
	}

	UpdateProgress(si.hDlg, numdone, numobjects, bytdone, numbytes, umChekDone);

	if( !gSyncStop && enuffree && si.sync )
	{
		UpdateProgress(si.hDlg, numdone, numobjects, bytdone, numbytes, umSyncInit);

		if( changes )
		{
			okay = true;
//			MessageBox(si.hDlg, _T("About to kill files"), _T("USB Sync 1.0"), MB_OK);
			okay = okay ? KillFiles(si.hDlg, si.fromdir.c_str(), si.todir.c_str(), frfils, tofils) : okay;
//			MessageBox(si.hDlg, _T("About to kill dirs"), _T("USB Sync 1.0"), MB_OK);
			okay = okay ? KillDirs (si.hDlg, si.fromdir.c_str(), si.todir.c_str(), frdirs, todirs) : okay;
//			MessageBox(si.hDlg, _T("About to make dirs"), _T("USB Sync 1.0"), MB_OK);
			okay = okay ? MakeDirs (si.hDlg, si.fromdir.c_str(), si.todir.c_str(), frdirs, todirs,  numdone,         numobjects, bytdone, numbytes) : okay;
//			MessageBox(si.hDlg, _T("About to make files"), _T("USB Sync 1.0"), MB_OK);
			okay = okay ? CopyFiles(si.hDlg, si.fromdir.c_str(), si.todir.c_str(), frfils, tofils,  numdone+chgdirs, numobjects, bytdone, numbytes) : okay;
//			MessageBox(si.hDlg, _T("Done"), _T("USB Sync 1.0"), MB_OK);
		}

		UpdateProgress(si.hDlg, numobjects-changes, numobjects, numbytes-chgbytes, numbytes, umSyncDone);
	}

//	PostMessage(si.hDlg, WM_SYNCDONE, okay ? TRUE : FALSE, 0);

	return okay ? 0 : 1;
}

// ----------------------------------------------------------------------------
size_t GetChanges1(HWND hDlg, ctstring& fromdir, ctstring& todir, tstrings& fromdirs, tstrings& todirs, tstrings& fromfiles, tstrings& tofiles, size_t& numdirs, size_t& numfiles, int64& numbytes, int64& chgbytes)
{
	DWORD   tid;
	getInfo fr, to;
	HANDLE  hThreads[2];

	fr.hDlg = hDlg;
	to.hDlg = hDlg;
	fr.from = true;
	to.from = false;
	fr.path = fromdir;
	to.path = todir;

#ifndef _USEMAP
	fr.fiDires.reserve(RESSIZE);
	to.fiDires.reserve(RESSIZE);
	fr.fiFiles.reserve(RESSIZE);
	to.fiFiles.reserve(RESSIZE);
#endif

	hThreads[0] = CreateThread(NULL, 0, GetContentsThread, (VOID*)&fr, 0, &tid);
	hThreads[1] = CreateThread(NULL, 0, GetContentsThread, (VOID*)&to, 0, &tid);

	WaitForMultipleObjects(SIZEOF(hThreads), hThreads, TRUE, INFINITE);
	CloseHandle(hThreads[0]);
	CloseHandle(hThreads[1]);

#ifndef _USEMAP
	std::sort(fr.fiDires.begin(), fr.fiDires.end());
	std::sort(to.fiDires.begin(), to.fiDires.end());
	std::sort(fr.fiFiles.begin(), fr.fiFiles.end());
	std::sort(to.fiFiles.begin(), to.fiFiles.end());
#endif
	size_t mind = min(fr.fiDires.size(), to.fiDires.size());
	size_t minf = min(fr.fiFiles.size(), to.fiFiles.size());
	size_t maxd = max(fr.fiDires.size(), to.fiDires.size());
	size_t maxf = max(fr.fiFiles.size(), to.fiFiles.size());

	size_t numobjects = maxd  + maxf;
	size_t changes    = 0;
//	size_t df         = 0, dt = 0;
//	size_t ff         = 0, ft = 0;

	WFD        nwfd;
	tstring    npath;
	LPCTSTR    pf, pt;
	tstring    fpath  = fromdir;
	tstring    tpath  = todir;
	size_t     fdlen  = fromdir.size();
	size_t     tdlen  = todir.size();
	fileInfoIt dfIt   = fr.fiDires.begin(), dfeIt = fr.fiDires.end();
	fileInfoIt dtIt   = to.fiDires.begin(), dteIt = to.fiDires.end();
	fileInfoIt ffIt   = fr.fiFiles.begin(), ffeIt = fr.fiFiles.end();
	fileInfoIt ftIt   = to.fiFiles.begin(), fteIt = to.fiFiles.end();

	ZeroMemory(&nwfd, sizeof(nwfd));

	UpdateProgress(hDlg, 0, numobjects, 0, numbytes, umChekDiff);

//	while( df < fr.fiDires.size() && dt < to.fiDires.size() )
	while( dfIt != dfeIt && dtIt != dteIt )
	{
//		pf = fr.fiDires[df].path.c_str() + fdlen;
//		pt = to.fiDires[dt].path.c_str() + tdlen;
#ifdef _USEMAP
		pf = dfIt->first.path.c_str() + fdlen;
		pt = dtIt->first.path.c_str() + tdlen;
#else
		pf = dfIt->path.c_str() + fdlen;
		pt = dtIt->path.c_str() + tdlen;
#endif
		int cmp =  _tcscmp(pf, pt);
		if( cmp <  0 )
		{
			npath = tpath + pf;

//			if( GetEntryDiff(fr.fiDires[df].path, npath, true, true, false, fr.fiDires[df].wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#ifdef _USEMAP
			if( GetEntryDiff(dfIt->first.path, npath, true, true, false, dfIt->second.wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#else
			if( GetEntryDiff(dfIt->path, npath, true, true, false, dfIt->wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#endif
			{
//				if( gProps.shochkprog )
					UpdateProgress(hDlg, changes, numobjects, chgbytes, numbytes, umChekDiff);
			}

//			df++;
			dfIt++;
		}
		else
		if( cmp == 0 )
		{
//			if( GetEntryDiff(fr.fiDires[df].path, to.fiDires[dt].path, true, true, true, fr.fiDires[df].wfd, to.fiDires[dt].wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#ifdef _USEMAP
			if( GetEntryDiff(dfIt->first.path, dtIt->first.path, true, true, true, dfIt->second.wfd, dtIt->second.wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#else
			if( GetEntryDiff(dfIt->path, dtIt->path, true, true, true, dfIt->wfd, dtIt->wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#endif
			{
//				if( gProps.shochkprog )
					UpdateProgress(hDlg, changes, numobjects, chgbytes, numbytes, umChekDiff);
			}

//			df++;
//			dt++;
			dfIt++;
			dtIt++;
		}
		else
		{
			npath = fpath + pt;

//			if( GetEntryDiff(npath, to.fiDires[dt].path, true, false, true, nwfd, to.fiDires[dt].wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#ifdef _USEMAP
			if( GetEntryDiff(npath, dtIt->first.path, true, false, true, nwfd, dtIt->second.wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#else
			if( GetEntryDiff(npath, dtIt->path, true, false, true, nwfd, dtIt->wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#endif
			{
//				if( gProps.shochkprog )
					UpdateProgress(hDlg, changes, numobjects, chgbytes, numbytes, umChekDiff);
			}

//			dt++;
			dtIt++;
		}

		if( gSyncStop ) return changes;
	}

	if( fr.fiDires.size() > mind && fr.fiDires.size() == maxd )
	{
//		while( df < maxd )
		while( dfIt != dfeIt )
		{
//			pf    = fr.fiDires[df].path.c_str() + fdlen;
#ifdef _USEMAP
			pf    = dfIt->first.path.c_str() + fdlen;
#else
			pf    = dfIt->path.c_str() + fdlen;
#endif
			npath = tpath + pf;

//			if( GetEntryDiff(fr.fiDires[df].path, npath, true, true, false, fr.fiDires[df].wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#ifdef _USEMAP
			if( GetEntryDiff(dfIt->first.path, npath, true, true, false, dfIt->second.wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#else
			if( GetEntryDiff(dfIt->path, npath, true, true, false, dfIt->wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#endif
			{
//				if( gProps.shochkprog )
					UpdateProgress(hDlg, changes, numobjects, chgbytes, numbytes, umChekDiff);
			}

//			df++;
			dfIt++;

			if( gSyncStop ) return changes;
		}
	}

//	while( ff < fr.fiFiles.size() && ft < to.fiFiles.size() )
	while( ffIt != ffeIt && ftIt != fteIt )
	{
//		pf = fr.fiFiles[ff].path.c_str() + fdlen;
//		pt = to.fiFiles[ft].path.c_str() + tdlen;
#ifdef _USEMAP
		pf = ffIt->first.path.c_str() + fdlen;
		pt = ftIt->first.path.c_str() + tdlen;
#else
		pf = ffIt->path.c_str() + fdlen;
		pt = ftIt->path.c_str() + tdlen;
#endif
		int cmp =  _tcscmp(pf, pt);
		if( cmp <  0 )
		{
			npath = tpath + pf;

//			if( GetEntryDiff(fr.fiFiles[ff].path, npath, false, true, false, fr.fiFiles[ff].wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#ifdef _USEMAP
			if( GetEntryDiff(ffIt->first.path, npath, false, true, false, ffIt->second.wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#else
			if( GetEntryDiff(ffIt->path, npath, false, true, false, ffIt->wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#endif
			{
//				if( gProps.shochkprog )
					UpdateProgress(hDlg, changes, numobjects, chgbytes, numbytes, umChekDiff);
			}

//			ff++;
			ffIt++;
		}
		else
		if( cmp == 0 )
		{
//			if( GetEntryDiff(fr.fiFiles[ff].path, to.fiFiles[ft].path, false, true, true, fr.fiFiles[ff].wfd, to.fiFiles[ft].wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#ifdef _USEMAP
			if( GetEntryDiff(ffIt->first.path, ftIt->first.path, false, true, true, ffIt->second.wfd, ftIt->second.wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#else
			if( GetEntryDiff(ffIt->path, ftIt->path, false, true, true, ffIt->wfd, ftIt->wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#endif
			{
//				if( gProps.shochkprog )
					UpdateProgress(hDlg, changes, numobjects, chgbytes, numbytes, umChekDiff);
			}

//			ff++;
//			ft++;
			ffIt++;
			ftIt++;
		}
		else
		{
			npath = fpath + pt;

//			if( GetEntryDiff(npath, to.fiFiles[ft].path, false, false, true, nwfd, to.fiFiles[ft].wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#ifdef _USEMAP
			if( GetEntryDiff(npath, ftIt->first.path, false, false, true, nwfd, ftIt->second.wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#else
			if( GetEntryDiff(npath, ftIt->path, false, false, true, nwfd, ftIt->wfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#endif
			{
//				if( gProps.shochkprog )
					UpdateProgress(hDlg, changes, numobjects, chgbytes, numbytes, umChekDiff);
			}

//			ft++;
			ftIt++;
		}

		if( gSyncStop ) return changes;
	}

	if( fr.fiFiles.size() > minf && fr.fiFiles.size() == maxf )
	{
//		while( ff < maxf )
		while( ffIt != ffeIt )
		{
//			pf    = fr.fiFiles[ff].path.c_str() + fdlen;
#ifdef _USEMAP
			pf    = ffIt->first.path.c_str() + fdlen;
#else
			pf    = ffIt->path.c_str() + fdlen;
#endif
			npath = tpath + pf;

//			if( GetEntryDiff(fr.fiFiles[ff].path, npath, false, true, false, fr.fiFiles[ff].wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#ifdef _USEMAP
			if( GetEntryDiff(ffIt->first.path, npath, false, true, false, ffIt->second.wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#else
			if( GetEntryDiff(ffIt->path, npath, false, true, false, ffIt->wfd, nwfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes) )
#endif
			{
//				if( gProps.shochkprog )
					UpdateProgress(hDlg, changes, numobjects, chgbytes, numbytes, umChekDiff);
			}

//			ff++;
			ffIt++;

			if( gSyncStop ) return changes;
		}
	}

	return changes;
}

// ----------------------------------------------------------------------------
size_t GetChanges2(HWND hDlg, ctstring& fromdir, ctstring& todir, tstrings& fromdirs, tstrings& todirs, tstrings& fromfiles, tstrings& tofiles, size_t& numdirs, size_t& numfiles, int64& numbytes, int64& chgbytes)
{
	WFAD     fad;
	WFD      wfd, tfd;
	bool     dir, fnd;
	tstring  msg, from, to, fromnew, tonew;

	ctstring fdir    = fromdir;
	ctstring tdir    = todir;
	tstring  search  = strFullPath(fdir + _T("*.*"));
	size_t   changes = 0;

	HANDLE hFile = FindFirstFile(search.c_str(), &wfd);
	bool   okay  = hFile != INVALID_HANDLE_VALUE;
	gSyncError   = okay  == false;

	while( okay )
	{
		if( lstrcmpi(wfd.cFileName, _T(".")) && lstrcmpi(wfd.cFileName, _T("..")) )
		{
			from =  fdir + wfd.cFileName;
			to   =  tdir + wfd.cFileName;
			dir  = (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;
			fnd  =  GetFileAttributesEx(to.c_str(), GetFileExInfoStandard, &fad) == TRUE;

			if( !fnd )
				ZeroMemory(&tfd, sizeof(tfd));
			else
			{
				tfd.dwFileAttributes = fad.dwFileAttributes;
				tfd.ftCreationTime   = fad.ftCreationTime;
				tfd.ftLastAccessTime = fad.ftLastAccessTime;
				tfd.ftLastWriteTime  = fad.ftLastWriteTime;
				tfd.nFileSizeHigh    = fad.nFileSizeHigh;
				tfd.nFileSizeLow     = fad.nFileSizeLow;

				_tcscpy(tfd.cFileName,          wfd.cFileName);
				_tcscpy(tfd.cAlternateFileName, wfd.cAlternateFileName);
			}

			GetEntryDiff(from, to, dir, true, fnd, wfd, tfd, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, changes, numbytes, chgbytes);

			if( (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
			{
				fromnew  = from + _T("\\");
				tonew    = to   + _T("\\");
				changes += GetChanges2(hDlg, fromnew, tonew, fromdirs, todirs, fromfiles, tofiles, numdirs, numfiles, numbytes, chgbytes);
			}
		}

		if( gSyncStop )
		{
			okay = false;
			break;
		}

		okay = FindNextFile(hFile, &wfd) == TRUE;
	}

	FindClose(hFile);

	return changes;
}

// ----------------------------------------------------------------------------
void GetContents(HWND hDlg, bool from, LPCTSTR dir, fileInfos& fiDires, fileInfos& fiFiles)
{
#ifndef _USEMAP
	fileInfo    fi;
#else
	fileInfoKey fik;
	fileInfoDat fid;
#endif

	WFD         wfd;
	bool        isdir;
	ctstring    sdir  = dir;
	tstring     path  = strFullPath(sdir + _T("*.*"));
	HANDLE      hFile = FindFirstFile(path.c_str(), &wfd);
	bool        okay  = hFile != INVALID_HANDLE_VALUE;
	gSyncError        = okay  == false;

	while( okay )
	{
		if( lstrcmpi(wfd.cFileName, _T(".")) && lstrcmpi(wfd.cFileName, _T("..")) )
		{
			path    =  sdir + wfd.cFileName;
			isdir   = (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;
#ifndef _USEMAP
			fi.path =  path;
			fi.wfd  =  wfd;
#else
			fik.path = path;
			fid.wfd  = wfd;
#endif
			if( isdir )
			{
#ifndef _USEMAP
				fiDires.push_back(fi);
#else
				fiDires.insert(fileInfoVT(fik, fid));
#endif
				path += _T("\\");
				GetContents(hDlg, from, path.c_str(), fiDires, fiFiles);
			}
			else
			{
#ifndef _USEMAP
				fiFiles.push_back(fi);
#else
				fiFiles.insert(fileInfoVT(fik, fid));
#endif
			}
		}

		if( gSyncStop )
		{
			okay = false;
			break;
		}

		okay = FindNextFile(hFile, &wfd) == TRUE;
	}

	FindClose(hFile);
}

// ----------------------------------------------------------------------------
bool GetEntryDiff(ctstring& from, ctstring& to, bool dir, bool fromfnd, bool tofnd, const WFD& fwfd, const WFD& twfd, tstrings& fromdirs, tstrings& todirs, tstrings& fromfiles, tstrings& tofiles, size_t& numdirs, size_t& numfiles, size_t& changes, int64& numbytes, int64& chgbytes)
{
	ULARGE_INTEGER quad;

	DWORD fada = twfd.dwFileAttributes & ~FILE_ATTRIBUTE_COMPRESSED;
	DWORD wfda = fwfd.dwFileAttributes & ~FILE_ATTRIBUTE_COMPRESSED;
//	bool  difa = twfd.dwFileAttributes                != fwfd.dwFileAttributes;
	bool  difa = fada                                 != wfda;
	bool  difw = twfd.ftLastWriteTime.dwLowDateTime   != fwfd.ftLastWriteTime.dwLowDateTime   ||
				 twfd.ftLastWriteTime.dwHighDateTime  != fwfd.ftLastWriteTime.dwHighDateTime;
	bool  difs = twfd.nFileSizeLow                    != fwfd.nFileSizeLow                    ||
				 twfd.nFileSizeHigh                   != fwfd.nFileSizeHigh;
	bool  difc = twfd.ftCreationTime.dwLowDateTime    != fwfd.ftCreationTime.dwLowDateTime    ||
				 twfd.ftCreationTime.dwHighDateTime   != fwfd.ftCreationTime.dwHighDateTime;
//	bool  difr = twfd.ftLastAccessTime.dwLowDateTime  != fwfd.ftLastAccessTime.dwLowDateTime  ||
//				 twfd.ftLastAccessTime.dwHighDateTime != fwfd.ftLastAccessTime.dwHighDateTime;

//	bool diff = difa || difw || difs || difc || difr;
	bool diff = difa || difw || difs || difc;

	quad.LowPart  = fwfd.nFileSizeLow;
	quad.HighPart = fwfd.nFileSizeHigh;

	if( diff )
	{
		tstring msg;

		chgbytes += quad.QuadPart;
		changes++;

		if( dir )
		{
			msg = _T("Directory");
			fromdirs. push_back(from);
			todirs.   push_back(to);
		}
		else
		{
			msg = _T("File");
			fromfiles.push_back(from);
			tofiles.  push_back(to);
		}

		if( fromfnd && tofnd )
		{
			bool difp = false;
			msg += _T("\t");
			if( difs ) { if( difp ) msg += _T(", "); msg += _T("size");   difp = true; }
			if( difc ) { if( difp ) msg += _T(", "); msg += _T("create"); difp = true; }
			if( difw ) { if( difp ) msg += _T(", "); msg += _T("modify"); difp = true; }
//			if( difr ) { if( difp ) msg += _T(", "); msg += _T("access"); difp = true; }
			if( difa ) { if( difp ) msg += _T(", "); msg += _T("attrs");  difp = true; }
			msg += _T("\t1\t") + from;
		}
		else
		if( tofnd )
		{
			msg += _T("\t- in To only -\t3\t") + to;
		}
		else
		{
			msg += _T("\t- in From only -\t2\t") + from;
		}

		WFAD    tfad;
		tfad.dwFileAttributes = twfd.dwFileAttributes;
		tfad.ftCreationTime   = twfd.ftCreationTime;
		tfad.ftLastAccessTime = twfd.ftLastAccessTime;
		tfad.ftLastWriteTime  = twfd.ftLastWriteTime;
		tfad.nFileSizeHigh    = twfd.nFileSizeHigh;
		tfad.nFileSizeLow     = twfd.nFileSizeLow;

		logInfo li;
		li.from.path = from;
		li.from.wfd  = fwfd;
		li.fad       = tfad;
		li.msg       = msg;

		gSyncLog.push_back(li);
	}

	if( dir )
	{
		numdirs++;
	}
	else
	{
		numbytes += quad.QuadPart;
		numfiles++;
	}

	return diff;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct copyInfo
{
	HWND   hDlg;
	size_t object;
	size_t numobjects;
	int64  bytes;
	int64  numbytes;
};

// ----------------------------------------------------------------------------
DWORD CALLBACK CopyProgressCB(LARGE_INTEGER fileSize, LARGE_INTEGER fileXfrd, LARGE_INTEGER strmSize, LARGE_INTEGER strmXfrd, DWORD strmNumb, DWORD cbCode, HANDLE hSorc, HANDLE hDest, LPVOID pData)
{
	copyInfo* pCI = (copyInfo*)pData;

	UpdateProgress(pCI->hDlg, pCI->object, pCI->numobjects, pCI->bytes+fileXfrd.QuadPart, pCI->numbytes, umSyncing);

	return gSyncStop ? PROGRESS_STOP : PROGRESS_CONTINUE;
}

// ----------------------------------------------------------------------------
bool CopyFiles(HWND hDlg, LPCTSTR fromdir, LPCTSTR todir, const tstrings& froms, const tstrings& tos, size_t begobject, size_t numobjects, int64 begbytes, int64 numbytes)
{
	WFAD           fad;
	DWORD          dlen;
	bool           doit;
	HANDLE         hFile;
	ULARGE_INTEGER quad;
	LPCTSTR        from, to;
	TCHAR          drv[4096], dir[4096];
	tstring        frpth = strFullPath(fromdir);
	tstring        topth = strFullPath(todir);
	size_t         n     = froms.size();
	bool           okay  = true, unc;
	int64          bytes = 0;

	if( froms.size() != tos.size() && !froms.size() )
	{
		gSyncError = true;
		return false;
	}

	if( GetFileAttributes (topth.c_str()) == 0xFFFFFFFF )
	{
		CreateDirHierarchy(topth.c_str(), NULL);
		CreateDirectory   (topth.c_str(), NULL);

		if( GetFileAttributes(topth.c_str()) == 0xFFFFFFFF )
		{
			gSyncError = true;
			return false;
		}
	}

	for( size_t i = 0; i < n; i++ )
	{
		frpth = strFullPath(froms[i]);
		topth = strFullPath(tos  [i]);
		from  = frpth.c_str();
		to    = topth.c_str();
		doit  = true;

		unc   = frpth.size() > 4 && from[0] == _T('\\') && from[1] == _T('\\') &&
									from[2] == _T('?')  && from[3] == _T('\\');
		if( unc )
		{
			dlen      = _tcsrchr(from, _T('\\')) - from - 6;
			_tcsncpy(drv, from,  6);
			_tcsncpy(dir, from + 6, dlen);
			drv[6]    = _T('\0');
			dir[dlen] = _T('\0');
		}
		else
		{
			_tsplitpath(from, drv, dir, NULL, NULL);
		}

		frpth = tstring(drv) + dir;

		unc   = topth.size() > 4 && to[0] == _T('\\') && to[1] == _T('\\') &&
									to[2] == _T('?')  && to[3] == _T('\\');
		if( unc )
		{
			dlen      = _tcsrchr(to, _T('\\')) - to - 6;
			_tcsncpy(drv, to,  6);
			_tcsncpy(dir, to + 6, dlen);
			drv[6]    = _T('\0');
			dir[dlen] = _T('\0');
		}
		else
		{
			_tsplitpath(to, drv, dir, NULL, NULL);
		}

		topth = tstring(drv) + dir;

		if( GetFileAttributes (topth.c_str()) == 0xFFFFFFFF && GetFileAttributes(frpth.c_str()) != 0xFFFFFFFF )
		{
			CreateDirHierarchy(topth.c_str(), NULL);
			CreateDirectory   (topth.c_str(), NULL);

			if( GetFileAttributes(topth.c_str()) == 0xFFFFFFFF )
			{
				gSyncError = true;
				doit = false;
			}
		}

		frpth = strFullPath(froms[i]);
		topth = strFullPath(tos  [i]);
		from  = frpth.c_str();
		to    = topth.c_str();

		if( doit )
		{
			SetFileAttributes(to, GetFileAttributes(to) & ~FILE_ATTRIBUTE_READONLY);

			int method =  2;
			if( method == 1 )
			{
				doit = CopyFile(from, to, FALSE) == TRUE;
				okay = okay && doit;
			}
			else
			if( method == 2 )
			{
				copyInfo ci;
				ci.hDlg       = hDlg;
				ci.object     = begobject + i + 1;
				ci.numobjects = numobjects;
				ci.bytes      = begbytes  + bytes;
				ci.numbytes   = numbytes;

				doit = CopyFileEx(from, to, CopyProgressCB, &ci, &gSyncStop, COPY_FILE_RESTARTABLE) == TRUE;
				okay = okay && doit;
			}
			else
			if( method == 3 )
			{
				FILEOP_FLAGS   flags = FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR | FOF_NOERRORUI | FOF_SILENT;
				SHFILEOPSTRUCT fo    = { NULL, FO_COPY, from, to, flags, FALSE, NULL, NULL };

				doit = SHFileOperation(&fo) == 0;
				okay = okay && doit;
			}

			gSyncError = gSyncError || !okay;
		}

		if( doit )
		{
			if( GetFileAttributesEx(from, GetFileExInfoStandard, &fad) )
			{
				SetFileAttributes  (to,   GetFileAttributes(to) & ~FILE_ATTRIBUTE_READONLY);

				hFile = CreateFile (to,   GENERIC_READ | GENERIC_WRITE, FILE_SHARE_DELETE | FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, fad.dwFileAttributes, NULL);

				if( hFile != INVALID_HANDLE_VALUE )
				{
					SetFileTime(hFile, &fad.ftCreationTime, &fad.ftLastAccessTime, &fad.ftLastWriteTime);
					CloseHandle(hFile);
				}
				else
				{
					gSyncError = true;
					doit = false;
				}

				SetFileAttributes(to, fad.dwFileAttributes);
				quad.LowPart  = fad.nFileSizeLow;
				quad.HighPart = fad.nFileSizeHigh;
				bytes += quad.QuadPart;
			}
			else
			{
				gSyncError = true;
				doit = false;
			}
		}

		UpdateProgress(hDlg, begobject+i+1, numobjects, begbytes+bytes, numbytes, umSyncing);

		if( gSyncStop )
		{
			okay = i != n - 1;
			break;
		}
	}

	return okay;
}

// ----------------------------------------------------------------------------
void CreateDirHierarchy(LPCTSTR path, SECURITY_ATTRIBUTES* sa)
{
	TCHAR   drv[16], dir[4096], *p;

	tstring delim   = _T("\\");
	LPCTSTR delimsz = delim.c_str();
	DWORD   len     = _tcslen(path);
	bool    unc     = len > 4 && path[0] == _T('\\') && path[1] == _T('\\') &&
								 path[2] == _T('?')  && path[3] == _T('\\');
	tstring dpath, pth;
	LPCTSTR dpathsz;

	dpath.reserve(len+1);
	pth.  reserve(len+1);
	pth = path;

	if( pth[len-1] == _T('\\') )
		pth.resize(len-1);

	if( unc )
	{
		_tcsncpy(drv, pth.c_str(), 6);
		_tcscpy (dir, pth.c_str()+ 7);
		drv[6] = _T('\0');
	}
	else
	{
		_tsplitpath(pth.c_str(), drv, dir, NULL, NULL);
	}

	p     = _tcstok(dir, delimsz);
	dpath = unc ? drv : strFullPath(drv);

	while( p )
	{
		dpath  += delim + p;
		dpathsz = dpath.c_str();

		bool exists = GetFileAttributes(dpathsz) != 0xFFFFFFFF;
		if( !exists )
			CreateDirectory(dpathsz, sa);

		p = _tcstok(NULL, delimsz);
	}
}

// ----------------------------------------------------------------------------
bool KillDirs(HWND hDlg, LPCTSTR fromdir, LPCTSTR todir, const tstrings& froms, const tstrings& tos)
{
	LPCTSTR from, to;
	tstring frpth = strFullPath(fromdir);
	tstring topth = strFullPath(todir);
	size_t  n     = froms.size();
	bool    okay  = true;

	if( froms.size() != tos.size() && !froms.size() ) return false;

	for( size_t i = 0; i < n; i++ )
	{
		frpth = strFullPath(froms[i]);
		topth = strFullPath(tos  [i]);
		from  = frpth.c_str();
		to    = topth.c_str();

		if( GetFileAttributes(from) == 0xFFFFFFFF )
		{
			if( (GetFileAttributes(to) & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
				 okay = RemoveDirectory(to) == TRUE;
			if( !okay )
			{
				DWORD err = GetLastError();
				break;
			}
		}
	}

	return okay;
}

// ----------------------------------------------------------------------------
bool KillFiles(HWND hDlg, LPCTSTR fromdir, LPCTSTR todir, const tstrings& froms, const tstrings& tos)
{
	LPCTSTR from, to;
	tstring frpth = strFullPath(fromdir);
	tstring topth = strFullPath(todir);
	size_t  n     = froms.size();
	bool    okay  = true;

	if( froms.size() != tos.size() && !froms.size() ) return false;

	for( size_t i = 0; i < n; i++ )
	{
		frpth = strFullPath(froms[i]);
		topth = strFullPath(tos  [i]);
		from  = frpth.c_str();
		to    = topth.c_str();

		if( GetFileAttributes(from) == 0xFFFFFFFF )
		{
			if( (GetFileAttributes(to) & FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY )
				 okay = DeleteFile(to) == TRUE;
			if( !okay )
			{
				DWORD err = GetLastError();
				break;
			}
		}
	}

	return okay;
}

// ----------------------------------------------------------------------------
bool MakeDirs(HWND hDlg, LPCTSTR fromdir, LPCTSTR todir, const tstrings& froms, const tstrings& tos, size_t begobject, size_t numobjects, int64 begbytes, int64 numbytes)
{
	WFAD    fad;
	HANDLE  hFile;
	LPCTSTR from, to;
	tstring frpth = strFullPath(fromdir);
	tstring topth = strFullPath(todir);
	size_t  n     = froms.size();
	bool    okay  = true;

	if( froms.size() != tos.size() && !froms.size() ) return false;

	if( GetFileAttributes (topth.c_str()) == 0xFFFFFFFF )
	{
		CreateDirHierarchy(topth.c_str(), NULL);
		CreateDirectoryEx (frpth.c_str(), topth.c_str(), NULL);
	}

	for( size_t i = 0; i < n; i++ )
	{
		frpth = strFullPath(froms[i]);
		topth = strFullPath(tos  [i]);
		from  = frpth.c_str();
		to    = topth.c_str();

		if( GetFileAttributes (to) == 0xFFFFFFFF && GetFileAttributes(from) != 0xFFFFFFFF )
		{
			CreateDirHierarchy(to,       NULL);
			CreateDirectoryEx (from, to, NULL);
		}

		if( GetFileAttributesEx(from, GetFileExInfoStandard, &fad) )
		{
			hFile = CreateFile(to, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_DELETE | FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, fad.dwFileAttributes | FILE_FLAG_BACKUP_SEMANTICS, NULL);

			if( hFile != INVALID_HANDLE_VALUE )
			{
				SetFileTime(hFile, &fad.ftCreationTime, &fad.ftLastAccessTime, &fad.ftLastWriteTime);
				CloseHandle(hFile);
			}
			else
				gSyncError = true;

			SetFileAttributes(to, fad.dwFileAttributes);
		}
		else
			gSyncError = true;

		UpdateProgress(hDlg, begobject+i+1, numobjects, begbytes, numbytes, umSyncing);

		if( gSyncStop )
		{
			okay = i != n - 1;
			break;
		}
	}

	return okay;
}

// ----------------------------------------------------------------------------
void UpdateProgress(HWND hDlg, size_t object, size_t numobjects, int64 bytes, int64 numbytes, updateMode mode)
{
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring strFullPath(ctstring& path)
{
	return strFullPath(path.c_str());
}

// ----------------------------------------------------------------------------
tstring strFullPath(LPCTSTR path)
{
#ifdef _UNICODE
	return tstring(_T("\\\\?\\")) + path;
#else
	return path;
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring strSize(int64 size)
{
	LARGE_INTEGER  li;
	li.QuadPart =  size;
	return strSize(li.LowPart, li.HighPart);
}

// ----------------------------------------------------------------------------
tstring strSize(DWORD sizeLow, DWORD sizeHigh)
{
	// MAX QWORD = 18446744073709551615 = 0xFFFFFFFFFFFFFFFF = 16.00 EB - 1
	// 1024^6    =  1152921504606846976 = 0x1000000000000000 =  1.00 EB

	TCHAR tstr[64];

	if( !sizeHigh && sizeLow < 1024 )
	{
		_sntprintf(tstr, SIZEOF(tstr), _T("%d B"), (int)sizeLow);
	}
	else
	{
		static LPCTSTR lbls[] = { _T("KB"), _T("MB"), _T("GB"), _T("TB"), _T("PB"), _T("EB") };
		LARGE_INTEGER  lnbr;

		lnbr.LowPart  =  sizeLow;
		lnbr.HighPart =  sizeHigh;
		double fnbr   = (double)lnbr.QuadPart/1024.0f;
		DWORD  l      =  0;

		while( l < SIZEOF(lbls) )
		{
			if( fnbr  < 1024.0f ) break;
			fnbr     /= 1024.0f;
			l++;
		}

		_sntprintf(tstr, SIZEOF(tstr), _T("%2.2f %s"), fnbr, lbls[l]);
	}

	return tstr;
}

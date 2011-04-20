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
#ifndef _fakeDir_h_
#define _fakeDir_h_

#include "frameWork.h"
#ifndef   fakeDrv
#include "utility.h"
#endif
#include <list>

namespace md5
{
bool CalcMD5(BYTE* buff, DWORD size, BYTE* digest);
};

#define WFDUC WIN32_FIND_DATAW

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class fakeDir
{
public:
	 fakeDir();
	~fakeDir();

	bool   Init(cwstring& pfake, cwstring& pdir, bool readOnly=true, DWORD sizeMB=2048);

	BOOL   DiskInfo  (DWORD* clusterSectors, DWORD* sectorBytes, DWORD* freeClusters, DWORD* numClusters);

	BOOL   SDirCreate(LPCWSTR dpath);
	BOOL   SDirDelete(LPCWSTR dpath);
	BOOL   SDirGetChg(HANDLE  hSDir, LPVOID pBuffer, DWORD bufLen, BOOL watchSubtree, DWORD filter, LPDWORD pBytesRet, OVERLAPPED* pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB) const;
	HANDLE SDirGetChg(LPCWSTR dpath,                               BOOL watchSubtree, DWORD filter) const;

	DWORD  FileAttrs (LPCWSTR fpath) const;
	BOOL   FileAttrs (HANDLE  hFile, BY_HANDLE_FILE_INFORMATION* bhfi) const;
	BOOL   FileAttrs (LPCWSTR fpath, WIN32_FIND_DATAW* wfd) const;
	BOOL   FileAttrs (LPCWSTR fpath, DWORD      attrs) const;
	BOOL   FileCopy  (LPCWSTR fpath, LPCWSTR    npath,    BOOL  errIfFound);
	HANDLE FileCreate(LPCWSTR fpath, DWORD      access,   DWORD share, DWORD  disp,  DWORD attrs,  HANDLE  hTmplt);
	BOOL   FileDelete(LPCWSTR fpath);
	DWORD  FileLPath (LPCWSTR spath, LPWSTR     fpath,    DWORD buflen) const;
	HANDLE FileMapper(HANDLE  hFile, DWORD      protect,  DWORD maxSizeHigh,  DWORD  maxSizeLow,   LPCWSTR name);
	BOOL   FileMove  (LPCWSTR fpath, LPCWSTR    npath);
	HFILE  FileOpen  (LPCWSTR fpath, OFSTRUCT*  ofs,      UINT  style);
	DWORD  FilePosit (HANDLE  hFile, LONG       moveDist, PLONG pMoveHigh,    DWORD  method);
	BOOL   FileRead  (HANDLE  hFile, VOID*      pBuffer,  DWORD bytesToRead,  DWORD* bytesRead,    OVERLAPPED* pOverlapped);
	DWORD  FileSize  (HANDLE  hFile, DWORD*     pSizeHigh) const;
	DWORD  FileSPath (LPCWSTR fpath, LPWSTR     spath,    DWORD buflen) const;
	BOOL   FileTime  (HANDLE  hFile, LPFILETIME pCreationTime,  LPFILETIME    pLastAccessTime,     LPFILETIME  pLastWriteTime) const;
	LPVOID FileView  (HANDLE  hMap,  DWORD      access,   DWORD offsetHigh,   DWORD  offsetLow,    DWORD       size);
	BOOL   FileWrite (HANDLE  hFile, LPCVOID    pBuffer,  DWORD bytesToWrite, DWORD* bytesWritten, OVERLAPPED* pOverlapped);

	HANDLE FindFirst (LPCWSTR fmask, WIN32_FIND_DATAW* wfd);
	BOOL   FindNext  (HANDLE  hFile, WIN32_FIND_DATAW* wfd);
	BOOL   FindClose (HANDLE  hFile);

private:

	// ------------------------------------------------------------------------
	struct dirhead
	{
		BYTE  magic[8];      // magic identifier: "JPEFAKE\0"
		BYTE  version;       // file format indicator
		BYTE  fill1[3];      // unused for now - keeps everything on a 4 byte boundary
		DWORD lock;          // used for shared memory locking of the header
		BYTE  checksum[16];  // to make sure that the file contents are correct
		DWORD fileSize;      // fake dir file size when it was last extended due to changes
		                     // (used by app to see if it needs to remap the fake dir file)
		DWORD frstChild;     // offset to the first used directory entry, if any
		DWORD lastChild;     // offset to the last  used directory entry, if any
		DWORD freeEntry;     // offset to the first open directory entry, if any
		DWORD lastEntry;     // offset to the last  open directory entry, if any
		DWORD freeData;      // offset to the first open data block, if any
		DWORD lastData;      // offset to the last  open data block, if any
	};

	struct direntry
	{
		DWORD lock;          // used for shared memory locking of the entry
		DWORD prevEntry;     // offset to the prev directory entry in its "chain", if any
		DWORD nextEntry;     // offset to the next directory entry in its "chain", if any
		DWORD offsParnt;     // offset to this directory entry's parent entry
		DWORD frstChild;     // offset to this directory entry's first child entry, if any
		DWORD lastChild;     // offset to this directory entry's last  child entry, if any
		DWORD frstData;      // offset to this directory entry's first data block, if any
		DWORD lastData;      // offset to this directory entry's last  data block, if any
		WFDUC dataEntry;     // the directory entry's entry info
	};

	// ------------------------------------------------------------------------
	struct chgparms
	{
		const fakeDir* pFake;
		DWORD dOffs;
		DWORD sOffs;
	};

	struct chgnotify
	{
		LPCWSTR path;
		DWORD   fflag;
		DWORD   nflag;
	};

	struct chgcall
	{
		HANDLE                          hSDir;
		VOID*                           pBuffer;
		DWORD                           bufLen;
		BOOL                            watchSubtree;
		DWORD                           filter;
		LPDWORD                         pBytesRet;
		OVERLAPPED*                     pOverlapped;
		LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB;
	};

	typedef struct chginfo
	{
		DWORD   pid;
		HANDLE  hSMem;
		HANDLE  hEvent;
		DWORD   retLen;
		wchar_t path[MAXPATH];
		chgcall call;
	};

	struct chghead
	{
		DWORD lock;          // used for shared memory locking of the header
		DWORD fileSize;      // change list size when it was last extended due to changes
		                     // (used by app to see if it needs to remap the change list)
		DWORD frstChild;     // offset to the first used change list entry, if any
		DWORD lastChild;     // offset to the last  used change list entry, if any
		DWORD freeEntry;     // offset to the first open change list entry, if any
		DWORD lastEntry;     // offset to the last  open change list entry, if any
	};

	struct chgentry
	{
		DWORD   lock;        // used for shared memory locking of the entry
		DWORD   prevEntry;   // offset to the prev change list entry in its "chain", if any
		DWORD   nextEntry;   // offset to the next change list entry in its "chain", if any
		chginfo dataEntry;   // the change list entry's entry info
	};

	// ------------------------------------------------------------------------
	// the handle struct usage really needs to generate the "found" list on the "findfirst"
	// call - otherwise it's possible that the offsets kept point to a just-deleted
	// entry, yielding bogus results from the "open entrys" chain

	struct handle
	{
		HANDLE  hHand;       // spoofed return handle: set to "handles" list entry's iterator
		LPBYTE  pData;       // mapped data pointer for current entry's moff within fake dir file
		DWORD   sData;       // size of mapped data
		DWORD   dOffs;       // fake dir file offset to actual data of interest (entry struct)
		DWORD   mOffs;       // fake dir file offset to page boundary (doff-moff is pdat offset to entry struct)
		DWORD   posit;       // opened file handle current position offset
		wstring fpath;       // findfile mask or open entry's path (both are "full")

		bool operator==(const handle& f) const { return f.hHand == hHand; }

		direntry* pEntry() const { return (direntry*)(pData + (dOffs - mOffs)); }
		WFDUC*    pWFD  () const { return (WFDUC*)((LPBYTE)pEntry() + offsetof(direntry, dataEntry)); }
	};

	class handles : public std::list<handle>
	{
	public:
		iterator Find(HANDLE hHand)
		{
			Lock();

			handle f;
			f.hHand     = hHand;
			iterator it = std::find(begin(), end(), f);

			Unlock();
			return it;
		}

		const_iterator Find(HANDLE hHand) const
		{
			Lock();

			handle f;
			f.hHand           = hHand;
			const_iterator it = std::find(begin(), end(), f);

			Unlock();
			return it;
		}

		iterator Add(const handle& f)
		{
			Lock();
			push_back(f);

			iterator it = end(); it--;
			it->hHand   = (HANDLE)&*it;

			Unlock();
			return it;
		}

		void Remove(iterator& it)
		{
			Lock();
			erase(it);
			Unlock();
		}

	private:
//		void Lock()   const { _access.Lock(); }
//		void Unlock() const { _access.Unlock(); }
//		CritSect _access;
		void Lock()   const {}
		void Unlock() const {}
	};

	typedef handles::iterator        handleIt;
	typedef handles::const_iterator chandleIt;

	// ------------------------------------------------------------------------
	bool   Find(bool first, handle& f, WFDUC& wfd, DWORD& err);

	bool   EntryCopy   (LPCWSTR file,  WFDUC*  pWFD)  const;
	WFDUC* EntryFirst  (LPBYTE& pData, DWORD&  sData, DWORD&  doffs, DWORD& moffs, bool   write=false) const;
	WFDUC* EntryNext   (LPBYTE& pData, DWORD&  sData, DWORD&  doffs, DWORD& moffs, bool   write=false) const;
	WFDUC* EntryFind   (LPCWSTR file,  LPBYTE& pData, DWORD&  sData, DWORD& doffs, DWORD& moffs, bool   write=false) const;
	WFDUC* EntryFind   (LPCWSTR file,  LPBYTE& pData, bool    write= false) const;
	WFDUC* EntryMake   (LPCWSTR file,  LPCWSTR orig,  LPBYTE& pData, DWORD& sData, DWORD& doffs, DWORD& moffs, bool write=false);
	BOOL   EntryRename (LPCWSTR file,  LPCWSTR name)  const;
	bool   EntryLock   () const { if( _notValid ) { SetLastError(ERROR_ACCESS_DENIED); return false; } _access.Lock(); return true; }
	void   EntryUnlock () const { _access.Unlock(); }
//	bool   EntryLock   () const { return true; }
//	void   EntryUnlock () const { }

	void   EntryChanged(const chgnotify* pNotifys, int count) const;

	LPBYTE EntryData   (HANDLE  hMap,  DWORD   doffs, DWORD   soffs, bool   write, DWORD& sData, DWORD& moffs) const;
	WFDUC* EntryGood   (LPBYTE& pData, DWORD&  sData, DWORD&  doffs, DWORD& moffs, bool   write) const;

	 handleIt HandyFind(HANDLE  hFile, LPCSTR  funct, DWORD&  err);
	chandleIt HandyFind(HANDLE  hFile, LPCSTR  funct, DWORD&  err) const;

	static DWORD WINAPI SDirGetChgThrdProc(LPVOID pParam);

	// ------------------------------------------------------------------------
	bool    _notValid;       // for security purposes
	bool    _readOnly;       // entire fake dir is read-only protected
	wstring _pdir;           // real fs path that the fake dir is to represent
	wstring _pfake;          // real fs path for fake dir file
	wstring _mapName;        // name given to the fake dir file's file mapping object
	DWORD   _maxSize;        // maximum size (bytes) the fake dir can be
	HANDLE  _hDirFile;       // file handle for fake dir file
	HANDLE  _hDirMap;        // file mapping handle for fake dir file
	HANDLE  _hChgMap;        // file mapping handle for change notification shared memory
	DWORD   _allocSize;      // virtual memory allocation size (bytes)
	handles _handles;        // list of the active/open "findfirst" and "createfile" calls

	utl::Mutex _access;      // to allow for multi-process access to the fake drive
};

typedef std::list<fakeDir>                  fakeDirs;
typedef std::list<fakeDir>::iterator        fakeDirIt;
typedef std::list<fakeDir>::const_iterator cfakeDirIt;

#endif

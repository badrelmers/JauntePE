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
#include "fakeDir.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifndef   fakeDrv

#include "string.h"

#define ByPassDrvBeg()
#define ByPassWFSBeg()
#define ByPassDrvEnd()
#define ByPassWFSEnd()
#define LOGWFS(a,b,c)

// ----------------------------------------------------------------------------
inline astring WCharToChar(cwstring& wstr)
{
	return string::WCharToChar(wstr);
}

// ----------------------------------------------------------------------------
inline wstring CharToWChar(castring& astr)
{
	return string::CharToWChar(astr);
}

namespace ext
{
// ----------------------------------------------------------------------------
inline void CloseHandle(HANDLE hHandle)
{
	::CloseHandle(hHandle);
}

// ----------------------------------------------------------------------------
inline HANDLE CreateFileMappingA(HANDLE hFile, LPSECURITY_ATTRIBUTES secAttrs, DWORD prot, DWORD maxSizeHigh, DWORD maxSizeLow, LPCSTR name)
{
	return ::CreateFileMappingA(hFile, secAttrs, prot, maxSizeHigh, maxSizeLow, name);
}

// ----------------------------------------------------------------------------
inline HANDLE CreateFileMappingW(HANDLE hFile, LPSECURITY_ATTRIBUTES secAttrs, DWORD prot, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name)
{
	return ::CreateFileMappingW(hFile, secAttrs, prot, maxSizeHigh, maxSizeLow, name);
}

// ----------------------------------------------------------------------------
inline BOOL UnmapViewOfFile(LPCVOID addr)
{
	return ::UnmapViewOfFile(addr);
}

// ----------------------------------------------------------------------------
inline LPVOID MapViewOfFile(HANDLE hMap, DWORD access, DWORD offHigh, DWORD offLow, DWORD size)
{
	return ::MapViewOfFile(hMap, access, offHigh, offLow, size);
}

};

#endif // fakeDrv

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline static wstring FwdToBwd(cwstring& str)
{
	wstring ret = str;

	for( wstring::iterator it = ret.begin();  it != ret.end(); ++it )
	{
		if( *it == L'\\' ) *it =  L'/';
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
fakeDir::fakeDir()
{
	SYSTEM_INFO    info;
	GetSystemInfo(&info);

	_hDirFile  = NULL;
	_hDirMap   = NULL;
	_hChgMap   = NULL;
	_allocSize = info.dwAllocationGranularity;
	_notValid  = true;
	_readOnly  = true;
}

// ----------------------------------------------------------------------------
fakeDir::~fakeDir()
{
	if( _hChgMap  && _hChgMap  != INVALID_HANDLE_VALUE )
		ext::CloseHandle(_hChgMap);
	if( _hDirMap  && _hDirMap  != INVALID_HANDLE_VALUE )
		ext::CloseHandle(_hDirMap);
	if( _hDirFile && _hDirFile != INVALID_HANDLE_VALUE )
		ext::CloseHandle(_hDirFile);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool fakeDir::Init(cwstring& pfake, cwstring& pdir, bool readOnly, DWORD sizeMB)
{
	#ifdef _LOGWFS
	wchar_t nbr[16];
	wstring msg1 = L"fakeDir::Init - pfake=\"" + pfake + L"\", pdir=\"" + pdir + L"\", readOnly=" + (readOnly ? L"yes" : L"no") + L", sizeMB=" + _itow((int)sizeMB, nbr, 10);
	LOGWFS (msg1.c_str(), (LPCWSTR)NULL, false);
	#endif

	ByPassDrvBeg();
	ByPassWFSBeg();

	LARGE_INTEGER   dirsiz, chgsiz;
	int     chgcnt  =  16;
	bool    pagemem =  pfake.size() == 0;
	__int64 sizebyt =  sizeMB*1024*1024;
	dirsiz.QuadPart =  pagemem      ?  sizebyt           : 0;
	chgsiz.QuadPart = (((sizeof(chghead)+sizeof(chgentry)*chgcnt)/4096)+1)*4096;
	DWORD   access  =  readOnly     ?  GENERIC_READ      : GENERIC_READ | GENERIC_WRITE;
	DWORD   protect =  readOnly     ?  PAGE_READONLY     : PAGE_READWRITE;
	_hDirFile       =  pagemem      ? (HANDLE)0xFFFFFFFF : ::CreateFileA(WCharToChar(pfake).c_str(), access, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
	if(    !pagemem && _hDirFile    == INVALID_HANDLE_VALUE ) return false;

	wstring basName = L"JPEDrive.<" + FwdToBwd(pagemem ? pdir : pfake) + L">";
	wstring muxName = basName + L".mutex";
	wstring mapName = basName + L".dirmap";
	wstring chgName = basName + L".chgmap";

	_pdir     =  pdir;
	_pfake    =  pfake;
	_mapName  =  mapName;
	_maxSize  =  sizebyt > 0xFFFFFFFF ? 0xFFFFFFFF : (DWORD)sizebyt;
	_readOnly =  readOnly;
	_hDirMap  =  ext::CreateFileMappingA(_hDirFile,          NULL, protect,        dirsiz.HighPart, dirsiz.LowPart, WCharToChar(mapName).c_str());
	bool newm =  GetLastError()  !=  ERROR_ALREADY_EXISTS;
	_hChgMap  =  ext::CreateFileMappingA((HANDLE)0xFFFFFFFF, NULL, PAGE_READWRITE, chgsiz.HighPart, chgsiz.LowPart, WCharToChar(chgName).c_str());
	bool newc =  GetLastError()  !=  ERROR_ALREADY_EXISTS;
	_notValid = _hDirMap == NULL || _hChgMap == NULL || (!pagemem && ::GetFileSize(_hDirFile, NULL) < sizeof(dirhead));

	if( !_notValid )
	{
		DWORD    doffs      =  0, soffs = sizeof(chghead), moffs, sData;
		LPBYTE   pChgHdrDat =  EntryData(_hChgMap, doffs,  soffs, true, sData, moffs);
		chghead* pChgHdr    = (chghead*)( pChgHdrDat + (doffs - moffs));

		if( pChgHdrDat )
		{
			if( newc )
			{
				ZeroMemory(pChgHdr,  soffs);
				pChgHdr->fileSize  = soffs;
				pChgHdr->freeEntry = pChgHdr->lastEntry = soffs;

				int       entry    = 0;
				LPBYTE    pPrevED  = NULL,  pNextED = NULL;
				chgentry *pPrevE   = NULL, *pNextE  = NULL;

				doffs += soffs;
				soffs  = sizeof(chgentry);

				while( entry <  chgcnt )
				{
					pNextED  =  EntryData(_hChgMap,   doffs,  soffs, true, sData, moffs);
					pNextE   = (chgentry*)(pNextED + (doffs - moffs));
					if( !pNextED ) break;

					ZeroMemory(pNextE, soffs);

					if( pPrevE )
					{
						pPrevE->nextEntry = doffs;
						pNextE->prevEntry = pChgHdr->lastEntry;
						::UnmapViewOfFile(pPrevED);
					}

					pNextE->lock      = 0;
					pNextE->nextEntry = 0;

					pPrevED = pNextED;
					pPrevE  = pNextE;
					pNextED = NULL;
					pNextE  = NULL;

					pChgHdr->fileSize += soffs;
					pChgHdr->lastEntry = doffs;

					doffs  += soffs;
					entry++;
				}

				if( pPrevED )
					::UnmapViewOfFile(pPrevED);

				if( pNextED )
					::UnmapViewOfFile(pNextED);
			}

			if( pChgHdrDat )
				::UnmapViewOfFile(pChgHdrDat);
		}
		else
			_notValid = true;

		bool      ramdsk =  pagemem && newm;
		DWORD     dirsiz =  ramdsk  ?  sizeof(dirhead)+sizeof(direntry) : 0;
		dirhead* pDirHdr = (dirhead*)::MapViewOfFile(_hDirMap, ramdsk ? FILE_MAP_WRITE : FILE_MAP_READ, 0, 0, dirsiz);

		if( pDirHdr )
		{
			if( pagemem )
			{
				if( newm )
				{
					ZeroMemory(pDirHdr, dirsiz);
					pDirHdr->fileSize = sizeof(dirhead);
				}
			}
			else
			{
//				BYTE   csum[16];
				DWORD  fsize = ::GetFileSize(_hDirFile, NULL);

				_notValid    = memcmp(pDirHdr->magic,  "JPEFAKE", offsetof(dirhead, version)) ||
							   pDirHdr->version != 1 || pDirHdr->fileSize != fsize;

/*				if( !_notValid && pDirHdr->fileSize > sizeof(head) )
				{
					md5::CalcMD5((LPBYTE)pDirHdr+sizeof(head), pDirHdr->fileSize-sizeof(head), csum);

					for( int b = 0; b < SIZEOF(csum); b++ )
					{
						if( csum[b]  != pDirHdr->checksum[b] )
						{
							_notValid = true;
							break;
						}
					}
				}*/
			}

			::UnmapViewOfFile(pDirHdr);
		}
		else
			_notValid = true;
	}

//	CloseHandle(_hDirFile);

	if( !_notValid )
		_access.Create(WCharToChar(muxName).c_str());

	ByPassWFSEnd();
	ByPassDrvEnd();

	return !_notValid;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL fakeDir::DiskInfo(DWORD* clusterSectors, DWORD* sectorBytes, DWORD* freeClusters, DWORD* numClusters)
{
	BOOL  ret = FALSE;
	DWORD err = ERROR_ACCESS_DENIED;

	LOGWFS("fakeDir::DiskInfo - entering", _pdir.c_str(), true);

	if( EntryLock() )
	{
		dirhead* pHead = (dirhead*)ext::MapViewOfFile(_hDirMap, FILE_MAP_READ, 0, 0, sizeof(dirhead));

		if( pHead )
		{
			if( clusterSectors ) *clusterSectors =  1;
			if( sectorBytes )    *sectorBytes    =  1;
			if( freeClusters )   *freeClusters   = _maxSize - pHead->fileSize;
			if( numClusters )    *numClusters    = _maxSize;
			ext::UnmapViewOfFile(pHead);
			ret = TRUE;
		}

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::DiskInfo - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL fakeDir::SDirCreate(LPCWSTR dpath)
{
	BOOL  ret = FALSE;
	DWORD err = ERROR_ACCESS_DENIED;

	LOGWFS("fakeDir::SDirCreate - entering", dpath, true);

	if( EntryLock() )
	{
		handle f;
		WFDUC* pWFD = EntryFind(dpath, f.pData, f.sData, f.dOffs, f.mOffs, !_readOnly);
		err         = GetLastError();

		if( pWFD )
		{
			if( f.pData )
				ext::UnmapViewOfFile(f.pData);

			err = ERROR_ALREADY_EXISTS;
		}
		else
		{
			if( _readOnly )
				err = ERROR_ACCESS_DENIED;
			else
			{
				LOGWFS("fakeDir::SDirCreate - call EntryMake", (LPCSTR)NULL, true);
				pWFD = EntryMake(dpath, NULL, f.pData, f.sData, f.dOffs, f.mOffs, true);
				err  = GetLastError();

				if( pWFD && !err )
				{
					pWFD->dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY;
					ret = TRUE;
					err = 0;
				}
			}
		}

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::SDirCreate - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::SDirDelete(LPCWSTR dpath)
{
	BOOL  ret = FALSE;
	DWORD err = 0;

	LOGWFS("fakeDir::SDirDelete - entering", dpath, true);

	if( _readOnly )
		err = ERROR_ACCESS_DENIED;
	else
	{
		if( EntryLock() )
		{
			LPBYTE pData = NULL;
			WFDUC* pWFD  = EntryFind(dpath, pData, true);
			err          = GetLastError();

			if( pWFD )
			{
				wstring fname;
				fname = wstring(L"?") + pWFD->cFileName;
				wcscpy(pWFD->cFileName, fname.c_str());
				fname = wstring(L"?") + pWFD->cAlternateFileName;
				wcscpy(pWFD->cAlternateFileName, fname.c_str());
				LOGWFS("fakeDir::SDirDelete - \"questioned-out\" entry", (LPCSTR)NULL, true);
				GetSystemTimeAsFileTime(&pWFD->ftLastWriteTime);
				ret   = TRUE;
			}

			if( pData )
				ext::UnmapViewOfFile(pData);

			EntryUnlock();
		}
		else
			err = GetLastError();
	}

	LOGWFS("fakeDir::SDirDelete - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD WINAPI fakeDir::SDirGetChgThrdProc(LPVOID pParam)
{
	// assumes EntryLock has already been called and is still active

	chgparms* pParms = (chgparms*)pParam;

	if( !pParms || !pParms->pFake ) return 1;

	const  fakeDir* pFake = pParms->pFake;
	DWORD  dofes =  pParms->dOffs, sofes = pParms->sOffs, seDat, mofes;
	LPBYTE peDat =  pFake->EntryData(pFake->_hChgMap, dofes, sofes, true, seDat, mofes);
	if(   !peDat )  return 2;

	chgentry* pEntry = (chgentry*)(peDat + (dofes - mofes));
	HANDLE    hEvent =  CreateEvent(NULL, TRUE, FALSE, NULL);
	HANDLE    hSMem  =  ext::CreateFileMappingA((HANDLE)0xFFFFFFFF, NULL, PAGE_READWRITE, 0, pEntry->dataEntry.call.bufLen, NULL);

	pEntry->dataEntry.pid    = GetCurrentProcessId();
	pEntry->dataEntry.hSMem  = hSMem;
	pEntry->dataEntry.hEvent = hEvent;
	pEntry->dataEntry.retLen = 0;

	ext::UnmapViewOfFile(peDat);

	if( !hSMem || !hEvent )
	{
		if( hSMem )
			ext::CloseHandle(hSMem);
		if( hEvent )
			ext::CloseHandle(hEvent);
		return 3;
	}

	pFake->EntryUnlock();
	WaitForSingleObject(hEvent, INFINITE);
	ext::CloseHandle(hEvent);

	if( !pFake->EntryLock() ) return 4;

	peDat  =  pFake->EntryData(pFake->_hChgMap, dofes, sofes, true, seDat, mofes);
	pEntry = (chgentry*)(peDat + (dofes - mofes));

	if( peDat )
	{
		pEntry->dataEntry.hEvent = NULL;
		pEntry->dataEntry.pid = 0;

		if( pEntry->dataEntry.retLen )
		{
			LPBYTE pData = (LPBYTE)ext::MapViewOfFile(pEntry->dataEntry.hSMem, FILE_MAP_READ, 0, 0, pEntry->dataEntry.retLen);

			if( pData )
			{
				CopyMemory(pEntry->dataEntry.call.pBuffer, pData, pEntry->dataEntry.retLen);
				ext::UnmapViewOfFile(pData);
			}
		}

		ext::CloseHandle(pEntry->dataEntry.hSMem);
		pEntry->dataEntry.hSMem = NULL;

		if( pEntry->dataEntry.call.pBytesRet )
		   *pEntry->dataEntry.call.pBytesRet = pEntry->dataEntry.retLen;

		if( pEntry->dataEntry.call.CompletionCB )
		{
			pEntry->dataEntry.call.CompletionCB(0, pEntry->dataEntry.retLen, pEntry->dataEntry.call.pOverlapped);
		}
		else
		if( pEntry->dataEntry.call.pOverlapped )
		{
			if( pEntry->dataEntry.call.pOverlapped->hEvent )
				SetEvent(pEntry->dataEntry.call.pOverlapped->hEvent);
		}
		else
		{
			if( pEntry->dataEntry.call.pBytesRet )
			   *pEntry->dataEntry.call.pBytesRet = pEntry->dataEntry.retLen;
		}

		ext::UnmapViewOfFile(peDat);
	}

	pFake->EntryUnlock();

	return 0;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::SDirGetChg(HANDLE hSDir, LPVOID pBuffer, DWORD bufLen, BOOL watchSubtree, DWORD filter, LPDWORD pBytesRet, OVERLAPPED* pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB) const
{
	LOGWFS("fakeDir::SDirGetChg(1) - entering", (LPCSTR)NULL, true);

	BOOL      ret = FALSE;
	DWORD     err = ERROR_NOT_SUPPORTED;
	chandleIt it  = HandyFind(hSDir, "SDirGetChg(1)", err);

#ifdef _LOGWFS
	char    msg[1024];
	sprintf(msg, "buffer=%s, len=%lu, watchAll=%s, filters=0x%lx, retBuf=%s, overlapped=%s, completion=%s",
			pBuffer      ? "yes" : "no", bufLen, watchSubtree ? "yes" : "no", filter,
			pBytesRet    ? "yes" : "no",         pOverlapped  ? "yes" : "no",
			CompletionCB ? "yes" : "no");
	LOGWFS ("fakeDir::SDirGetChg(1)", msg, true);
#endif

	if( !err )
	{
		LOGWFS("fakeDir::SDirGetChg(1) - got file handle", (LPCSTR)NULL, true);

		if( pBuffer && bufLen )
		{
			LOGWFS("fakeDir::SDirGetChg(1) - good buffer and buflen parms", (LPCSTR)NULL, true);

			err = ERROR_INVALID_DATA;

			*((LPBYTE)pBuffer) = 0;

			if( pBytesRet )
			   *pBytesRet  =  0;

			DWORD    dofhs =  0;
			DWORD    sofhs =  sizeof(chghead),                         shDat, mofhs;
			LPBYTE   phDat =  EntryData(_hChgMap, dofhs,  sofhs, true, shDat, mofhs);
			chghead* pHead = (chghead*)( phDat + (dofhs - mofhs));
			bool     okay  =  phDat != NULL;

			if( okay )
			{
				LOGWFS("fakeDir::SDirGetChg(1) - got change header", (LPCSTR)NULL, true);

				DWORD     dofes  = pHead->frstChild;
				DWORD     sofes  = sizeof(chgentry), seDat, mofes;
				LPBYTE    peDat  = NULL;
				chgentry* pEntry = NULL;

				okay = false;

				while( dofes )
				{
					if( peDat )
						ext::UnmapViewOfFile(peDat);

					peDat  =  EntryData(_hChgMap, dofes,  sofes, true, seDat, mofes);
					pEntry = (chgentry*)(peDat + (dofes - mofes));
					okay   =  peDat != NULL;
					if( !okay ) break;

					if( hSDir == pEntry->dataEntry.call.hSDir )
					{
						LOGWFS("fakeDir::SDirGetChg(1) - found existing change notification", (LPCSTR)NULL, true);
						break;
					}

					dofes = pEntry->nextEntry;
					okay  = false;
				}

				if( !okay )
				{
					LOGWFS("fakeDir::SDirGetChg(1) - failed to find change entry", (LPCSTR)NULL, true);
				}
				else
				{
					LOGWFS("fakeDir::SDirGetChg(1) - found change entry", (LPCSTR)NULL, true);
				}

				if( !okay &&  pHead->freeEntry != 0 )
				{
					dofes  =  pHead->freeEntry;
					peDat  =  EntryData(_hChgMap, dofes,  sofes, true, seDat, mofes);
					pEntry = (chgentry*)(peDat + (dofes - mofes));
					okay   =  peDat != NULL;

					if( okay )
					{
						if( pHead->frstChild == 0 )
							pHead->frstChild =  pHead->freeEntry;

						if( pHead->lastEntry == pHead->freeEntry )
							pHead->lastEntry =  pEntry->nextEntry;

						DWORD  lastChild = pHead->lastChild;
						pHead->lastChild = pHead->freeEntry;
						pHead->freeEntry = pEntry->nextEntry;

						ZeroMemory(pEntry, sizeof(chgentry));

						pEntry->prevEntry            = lastChild;
						pEntry->dataEntry.call.hSDir = hSDir;

						if( pEntry->prevEntry )
						{
							DWORD     dofps =  pEntry->prevEntry,  sofps = sizeof(chgentry), spDat, mofps;
							LPBYTE    ppDat =  EntryData(_hChgMap, dofps,  sofes, true, spDat, mofps);
							chgentry* pPrev = (chgentry*)(ppDat + (dofps - mofps));

							if( ppDat )
							{
								pPrev->nextEntry = dofes;
								ext::UnmapViewOfFile(ppDat);
							}
						}

						LOGWFS("fakeDir::SDirGetChg(1) - found new change notification entry", (LPCSTR)NULL, true);
					}
					else
					{
						LOGWFS("fakeDir::SDirGetChg(1) - failed to create a new change entry", (LPCSTR)NULL, true);
					}
				}
				else
				{
					if( !pHead->freeEntry )
					{
						LOGWFS("fakeDir::SDirGetChg(1) - failed to find change entry or create a new one (head.freeEntry is 0)", (LPCSTR)NULL, true);
					}
				}

				if( okay )
				{
					pEntry->dataEntry.pid               = 0;
					pEntry->dataEntry.hSMem             = 0;
					pEntry->dataEntry.hEvent            = 0;
					pEntry->dataEntry.call.pBuffer      = pBuffer;
					pEntry->dataEntry.call.bufLen       = bufLen;
					pEntry->dataEntry.call.watchSubtree = watchSubtree;
					pEntry->dataEntry.call.filter       = filter;
					pEntry->dataEntry.call.pOverlapped  = pOverlapped;
					pEntry->dataEntry.call.CompletionCB = CompletionCB;

					wcscpy(pEntry->dataEntry.path, it->fpath.c_str());

					LOGWFS("fakeDir::SDirGetChg(1) - updated change notification", (LPCSTR)NULL, true);
					LOGWFS("fakeDir::SDirGetChg(1) - handle   path=", it->fpath.c_str(),         true);
					LOGWFS("fakeDir::SDirGetChg(1) - chgentry path=", pEntry->dataEntry.path,    true);
				}
				else
				{
					LOGWFS("fakeDir::SDirGetChg(1) - failed to find change entry or create a new one", (LPCSTR)NULL, true);
				}

				ext::UnmapViewOfFile(phDat);

				if( okay )
				{
					LOGWFS("fakeDir::SDirGetChg(1) - creating change notification worker thread", (LPCSTR)NULL, true);

					DWORD    tid, stat;
					chgparms parms   = { this, dofes, sofes };
					HANDLE   hThread =   CreateThread(NULL, 0, SDirGetChgThrdProc, &parms, 0, &tid);
					okay             =   hThread != NULL;

					if( okay )
					{
						SetThreadPriority(hThread, THREAD_PRIORITY_HIGHEST);
						okay = false;

						while( !okay )
						{
							Sleep(0);
							GetExitCodeThread(hThread, &stat);
							if( stat != STILL_ACTIVE )  break;
							okay = pEntry->dataEntry.pid != 0 && pEntry->dataEntry.hSMem != NULL && pEntry->dataEntry.hEvent != NULL;
						}

						if( okay )
						{
							LOGWFS("fakeDir::SDirGetChg(1) - worker thread successfully init'd", (LPCSTR)NULL, true);

							SetThreadPriority(hThread, THREAD_PRIORITY_NORMAL);

							if( !pOverlapped )
								WaitForSingleObject(hThread, INFINITE);
						}
						else
						{
							LOGWFS("fakeDir::SDirGetChg(1) - worker thread failed to init", (LPCSTR)NULL, true);
						}

						ext::CloseHandle(hThread);
					}
					else
					{
						LOGWFS("fakeDir::SDirGetChg(1) - failed to create change notification worker thread", (LPCSTR)NULL, true);
					}
				}

				ext::UnmapViewOfFile(peDat);
			}
			else
			{
				LOGWFS("fakeDir::SDirGetChg(1) - failed to get change header", (LPCSTR)NULL, true);
			}


			if( okay )
			{
				ret = TRUE;
				err = 0;
			}
		}
		else
		{
			LOGWFS("fakeDir::SDirGetChg(1) - missing buffer and/or buflen parm", (LPCSTR)NULL, true);
			err = ERROR_INVALID_PARAMETER;
		}

		EntryUnlock();
	}
	else
	{
		LOGWFS("fakeDir::SDirGetChg(1) - failed to find file handle", (LPCSTR)NULL, true);
	}

	LOGWFS("fakeDir::SDirGetChg(1) - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
HANDLE fakeDir::SDirGetChg(LPCWSTR dpath, BOOL watchSubtree, DWORD filter) const
{
	LOGWFS("fakeDir::SDirGetChg(2) - entering", dpath, true);

	HANDLE ret = INVALID_HANDLE_VALUE;
	DWORD  err = ERROR_NOT_SUPPORTED;

#ifdef _LOGWFS
	char    msg[1024];
	sprintf(msg, "watchAll=%s, filters=0x%lx", watchSubtree ? "yes" : "no", filter);
	LOGWFS ("fakeDir::SDirGetChg(2)", msg, true);
#endif

	if( EntryLock() )
	{
		LPBYTE pData = NULL;
		WFDUC* pWFD  = EntryFind(dpath, pData);
		err          = GetLastError();

		if( pWFD )
		{
		}

		if( pData )
			ext::UnmapViewOfFile(pData);

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::SDirGetChg(2) - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD fakeDir::FileAttrs(LPCWSTR fpath) const
{
	DWORD ret = 0xFFFFFFFF;
	DWORD err = 0;

	LOGWFS("fakeDir::FileAttrs(1) - entering", fpath, true);

	if( EntryLock() )
	{
		LPBYTE pData = NULL;
		WFDUC* pWFD  = EntryFind(fpath, pData);
		err          = GetLastError();

		if( pWFD )
		{
			LOGWFS("fakeDir::FileAttrs(1:1) - found entry", (LPCSTR)NULL, true);
			ret = pWFD->dwFileAttributes;
		}
		else
		{
			if( _pdir[0] == fpath[0] && _pdir[1] == fpath[1] &&
				fpath[2] == '\\'     && fpath[3] == '\0' )
			{
				LOGWFS("fakeDir::FileAttrs(1:2) - found entry", (LPCSTR)NULL, true);
				ret  =  GetFileAttributesA(WCharToChar(_pfake).c_str());
				ret |=  FILE_ATTRIBUTE_DIRECTORY;
				ret &= ~FILE_ATTRIBUTE_OFFLINE;
				ret &= ~FILE_ATTRIBUTE_REPARSE_POINT;
				ret &= ~FILE_ATTRIBUTE_SPARSE_FILE;
				ret &= ~FILE_ATTRIBUTE_TEMPORARY;
				err  =  0;
			}
		}

		if( pData )
			ext::UnmapViewOfFile(pData);

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::FileAttrs(1) - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileAttrs(HANDLE hFile, BY_HANDLE_FILE_INFORMATION* bhfi) const
{
	LOGWFS("fakeDir::FileAttrs(2) - entering", (LPCSTR)NULL, true);

	DWORD     err;
	BOOL      ret = FALSE;
	chandleIt it  = HandyFind(hFile, "FileAttrs", err);

	if( !err )
	{
		if( bhfi )
		{
			WFDUC* pWFD                = it->pWFD();
			bhfi->dwFileAttributes     = pWFD->dwFileAttributes;
			bhfi->ftCreationTime       = pWFD->ftCreationTime;
			bhfi->ftLastAccessTime     = pWFD->ftLastAccessTime;
			bhfi->ftLastWriteTime      = pWFD->ftLastWriteTime;
			bhfi->dwVolumeSerialNumber = 0; // have to get from fakeDrive
			bhfi->nFileSizeHigh        = pWFD->nFileSizeHigh;
			bhfi->nFileSizeLow         = pWFD->nFileSizeLow;
			bhfi->nNumberOfLinks       = 1;
			bhfi->nFileIndexHigh       = HIWORD(pWFD);
			bhfi->nFileIndexLow        = LOWORD(pWFD);
			ret = TRUE;
			err = 0;
		}
		else
			err = ERROR_INVALID_PARAMETER;

		EntryUnlock();
	}

	LOGWFS("fakeDir::FileAttrs(2) - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileAttrs(LPCWSTR fpath, WIN32_FIND_DATAW* wfd) const
{
	BOOL  ret = FALSE;
	DWORD err = 0;

	LOGWFS("fakeDir::FileAttrs(3) - entering", fpath, true);

	if( EntryLock() )
	{
		LPBYTE pData = NULL;
		WFDUC* pWFD  = EntryFind(fpath, pData);
		err          = GetLastError();

		if( pWFD )
		{
			LOGWFS("fakeDir::FileAttrs(3:1) - found entry", (LPCSTR)NULL, true);

			if( wfd )
			{
				CopyMemory(wfd, pWFD, sizeof(WIN32_FIND_DATAW));
				ret = TRUE;
				err = 0;
			}
			else
				err = ERROR_INVALID_PARAMETER;
		}
		else
		{
			if( wfd )
			{
				if( _pdir[0] == fpath[0] && _pdir[1] == fpath[1] &&
					fpath[2] == '\\'     && fpath[3] == '\0' )
				{
					WIN32_FILE_ATTRIBUTE_DATA fad;
					GetFileAttributesExA(WCharToChar(_pfake).c_str(), GetFileExInfoStandard, &fad);
					LOGWFS("fakeDir::FileAttrs(3:2) - found entry", (LPCSTR)NULL, true);

					wfd->dwFileAttributes      =  fad.dwFileAttributes;
					wfd->dwFileAttributes     |=  FILE_ATTRIBUTE_DIRECTORY;
					wfd->dwFileAttributes     &= ~FILE_ATTRIBUTE_OFFLINE;
					wfd->dwFileAttributes     &= ~FILE_ATTRIBUTE_REPARSE_POINT;
					wfd->dwFileAttributes     &= ~FILE_ATTRIBUTE_SPARSE_FILE;
					wfd->dwFileAttributes     &= ~FILE_ATTRIBUTE_TEMPORARY;
					wfd->dwReserved0           =  0;
					wfd->dwReserved1           =  0;
					wfd->ftCreationTime        =  fad.ftCreationTime;
					wfd->ftLastAccessTime      =  fad.ftLastAccessTime;
					wfd->ftLastWriteTime       =  fad.ftLastWriteTime;
					wfd->nFileSizeLow          =  0;
					wfd->nFileSizeHigh         =  0;
					wfd->cFileName[0]          = '.';
					wfd->cFileName[1]          = '\0';
					wfd->cAlternateFileName[0] = '\0';
					ret                        =   TRUE;
					err                        =   0;
				}
			}
		}

		if( pData )
			ext::UnmapViewOfFile(pData);

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::FileAttrs(3) - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileAttrs(LPCWSTR fpath, DWORD attrs) const
{
	BOOL  ret = FALSE;
	DWORD err = 0;

	LOGWFS("fakeDir::FileAttrs(4) - entering", fpath, true);

	if( _readOnly )
		err = ERROR_ACCESS_DENIED;
	else
	{
		if( EntryLock() )
		{
			LPBYTE pData = NULL;
			WFDUC* pWFD  = EntryFind(fpath, pData, true);
			err          = GetLastError();

			if( pWFD )
			{
				pWFD->dwFileAttributes = attrs;
//				GetSystemTimeAsFileTime(&pWFD->ftLastWriteTime);
				ret = TRUE;
			}

			if( pData )
				ext::UnmapViewOfFile(pData);

			EntryUnlock();
		}
		else
			err = GetLastError();
	}

	LOGWFS("fakeDir::FileAttrs(4) - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileCopy(LPCWSTR fpath, LPCWSTR npath, BOOL errIfFound)
{
	BOOL  ret = FALSE;
	DWORD err = 0;

	LOGWFS("fakeDir::FileCopy - entering", fpath, true);
	LOGWFS("fakeDir::FileCopy - entering", npath, true);

	if( EntryLock() )
	{
//		LPBYTE  pData = NULL;
//		WFDUC*  pWFD  = EntryFind(fpath, pData);
		handle  f;
		WFDUC*  pWFD  = EntryFind(fpath, f.pData, f.sData, f.dOffs, f.mOffs);
		err           = fpath &&  npath  ? 0 : ERROR_PATH_NOT_FOUND;
		LPCWSTR tname = NULL;

		if( !err )
		{
			if( wcslen   (npath)                              >= (int)_pdir.size() &&
				_wcsnicmp(npath, _pdir.c_str(), _pdir.size()) ==  0 )
			{
				if( wcslen(npath) == (int)_pdir.size() )
				{
					// trying to copy something to the name of the fake dir itself
				}
				else if( npath[_pdir.size()] == L'\\' )
				{
					tname = npath + _pdir.size() + 1;

					if( wcsstr(tname, L"\\") || wcsstr(tname, L"/") )
					{
						// trying to copy to an inside dir
						// not supported yet until it is made sure that the dir exists
						err = ERROR_NOT_SUPPORTED;
					}
					else
					{
						LPBYTE pData = NULL;
						bool   nxist = EntryFind(npath, pData) != NULL;

						if( pData )
							ext::UnmapViewOfFile(pData);

						if( nxist )
							err = ERROR_FILE_EXISTS;
					}
				}
			}

			if( !err )
			{
				if( pWFD )      // from path is within the fake dir
				{
					if( tname ) // to path is within the fake dir
					{
//						ret = EntryRename(fpath, tname);
//						err = GetLastError();
						err = ERROR_NOT_SUPPORTED;
					}
					else        // to path is outside of the fake dir
					{
/*						if( ::GetFileAttributes(WCharToChar(fpath).c_str()) != 0xFFFFFFFF )
						{
							// trying to copy out of the fake dir to an outside dir
						}*/

						DWORD  sData =  f.dOffs - f.mOffs + sizeof(direntry) + pWFD->nFileSizeLow;
						LPBYTE pData = (LPBYTE)ext::MapViewOfFile(_hDirMap, FILE_MAP_READ, 0, f.mOffs, sData);

						if( pData )
						{
							ext::UnmapViewOfFile(f.pData);

							pWFD    = (WFDUC*)(pData + offsetof(direntry, dataEntry) + (f.dOffs - f.mOffs));
							f.pData =  pData;
							f.sData =  sData;

							if( EntryCopy(npath, pWFD) )
							{
								ret =  TRUE;
							}
							else
							{
								err =  GetLastError();
								ret = !err;
							}
						}
					}
				}
				else            // from path is outside of the fake dir
				{
					if( tname ) // to path is within the fake dir
					{
						if( ::GetFileAttributes(WCharToChar(fpath).c_str()) != 0xFFFFFFFF )
						{
							// trying to copy from an outside dir into the fake dir

							LOGWFS("fakeDir::FileCopy - call EntryMake", (LPCSTR)NULL, true);
							handle f;
							pWFD = EntryMake(npath, fpath, f.pData, f.sData, f.dOffs, f.mOffs, true);
							err  = GetLastError();
							ret  = pWFD && !err;
						}
					}
					else
					{
					}
				}
			}
		}

//		if( pData )
//			ext::UnmapViewOfFile(pData);
		if( f.pData )
			ext::UnmapViewOfFile(f.pData);

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::FileCopy - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
HANDLE fakeDir::FileCreate(LPCWSTR fpath, DWORD access, DWORD share, DWORD disp, DWORD attrs, HANDLE hTmplt)
{
	HANDLE ret = INVALID_HANDLE_VALUE;
	DWORD  err = ERROR_ACCESS_DENIED;

	LOGWFS("fakeDir::FileCreate - entering", fpath, true);

#ifdef _LOGWFS
	astring astr;
	if(  access                  == 0 )             astr  = "device";
	if( (access & GENERIC_READ)  == GENERIC_READ )  astr += "read ";
	if( (access & GENERIC_WRITE) == GENERIC_WRITE ) astr += "write";
	LOGWFS("fakeDir::FileCreate - access", astr.c_str(), true);

	astring sstr;
	if( (share & FILE_SHARE_DELETE) == FILE_SHARE_DELETE ) sstr += "delete ";
	if( (share & FILE_SHARE_READ)   == FILE_SHARE_READ )   sstr += "read ";
	if( (share & FILE_SHARE_WRITE)  == FILE_SHARE_WRITE )  sstr += "write";
	LOGWFS("fakeDir::FileCreate - share", sstr.c_str(), true);

	LPCSTR  dstr;
	switch( disp )
	{
	case CREATE_NEW:        dstr = "create new";        break;
	case CREATE_ALWAYS:     dstr = "create always";     break;
	case OPEN_EXISTING:     dstr = "open existing";     break;
	case OPEN_ALWAYS:       dstr = "open always";       break;
	case TRUNCATE_EXISTING: dstr = "truncate existing"; break;
	default:                dstr = "<unknown>";         break;
	}
	LOGWFS("fakeDir::FileCreate - disposition", dstr, true);

	astring astr2;
	if( (attrs & FILE_ATTRIBUTE_ARCHIVE)   == FILE_ATTRIBUTE_ARCHIVE )   astr2 += "archive ";
	if( (attrs & FILE_ATTRIBUTE_HIDDEN)    == FILE_ATTRIBUTE_HIDDEN )    astr2 += "hidden ";
	if( (attrs & FILE_ATTRIBUTE_NORMAL)    == FILE_ATTRIBUTE_NORMAL )    astr2 += "normal ";
	if( (attrs & FILE_ATTRIBUTE_OFFLINE)   == FILE_ATTRIBUTE_OFFLINE )   astr2 += "offline ";
	if( (attrs & FILE_ATTRIBUTE_READONLY)  == FILE_ATTRIBUTE_READONLY )  astr2 += "read-only ";
	if( (attrs & FILE_ATTRIBUTE_SYSTEM)    == FILE_ATTRIBUTE_SYSTEM )    astr2 += "system ";
	if( (attrs & FILE_ATTRIBUTE_TEMPORARY) == FILE_ATTRIBUTE_TEMPORARY ) astr2 += "temporary ";
	LOGWFS("fakeDir::FileCreate - attrs", astr2.c_str(), true);

	astring fstr;
	if( (attrs & FILE_FLAG_WRITE_THROUGH)      == FILE_FLAG_WRITE_THROUGH )      fstr += "write-through ";
	if( (attrs & FILE_FLAG_OVERLAPPED)         == FILE_FLAG_OVERLAPPED )         fstr += "overlapped ";
	if( (attrs & FILE_FLAG_NO_BUFFERING)       == FILE_FLAG_NO_BUFFERING )       fstr += "no-buffering ";
	if( (attrs & FILE_FLAG_RANDOM_ACCESS)      == FILE_FLAG_RANDOM_ACCESS )      fstr += "random-access ";
	if( (attrs & FILE_FLAG_SEQUENTIAL_SCAN)    == FILE_FLAG_SEQUENTIAL_SCAN )    fstr += "sequential-scan ";
	if( (attrs & FILE_FLAG_DELETE_ON_CLOSE)    == FILE_FLAG_DELETE_ON_CLOSE )    fstr += "delete-on-close ";
	if( (attrs & FILE_FLAG_BACKUP_SEMANTICS)   == FILE_FLAG_BACKUP_SEMANTICS )   fstr += "backup-semantics ";
	if( (attrs & FILE_FLAG_POSIX_SEMANTICS)    == FILE_FLAG_POSIX_SEMANTICS )    fstr += "posix-semantics ";
	if( (attrs & FILE_FLAG_OPEN_REPARSE_POINT) == FILE_FLAG_OPEN_REPARSE_POINT ) fstr += "open-reparse-point ";
	if( (attrs & FILE_FLAG_OPEN_NO_RECALL)     == FILE_FLAG_OPEN_NO_RECALL )     fstr += "open-no-recall ";
	LOGWFS("fakeDir::FileCreate - flags", fstr.c_str(), true);
#endif

	if( EntryLock() )
	{
		handle f;
		WFDUC* pWFD = EntryFind(fpath, f.pData, f.sData, f.dOffs, f.mOffs, !_readOnly);
		err         = GetLastError();
		f.posit     = 0;

		if( pWFD )
		{
			if( ((pWFD->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)   == FILE_ATTRIBUTE_DIRECTORY) &&
				((attrs                  & FILE_FLAG_BACKUP_SEMANTICS) != FILE_FLAG_BACKUP_SEMANTICS) )
			{
			}
			else
			{
			if( disp != CREATE_NEW )
			{
				if( !_readOnly )
					GetSystemTimeAsFileTime(&pWFD->ftLastAccessTime);

//				if( disp == CREATE_NEW || disp == CREATE_ALWAYS )
//					pWFD->dwFileAttributes = attrs;

				DWORD  sData =  f.dOffs - f.mOffs + sizeof(direntry) + pWFD->nFileSizeLow;
				LPBYTE pData = (LPBYTE)ext::MapViewOfFile(_hDirMap, _readOnly ? FILE_MAP_READ : FILE_MAP_WRITE, 0, f.mOffs, sData);

				if( pData )
				{
					LOGWFS("fakeDir::FileCreate - able to remap to entire file entry", (LPCSTR)NULL, true);
					ext::UnmapViewOfFile(f.pData);
					f.pData = pData;
					f.sData = sData;
				}
				else
				{
					LOGWFS("fakeDir::FileCreate - unable to remap to entire file entry", (LPCSTR)NULL, true);
				}

				f.fpath = fpath;
				ret     = _handles.Add(f)->hHand;
			}
			else
			{
				if( f.pData )
					ext::UnmapViewOfFile(f.pData);

				err = ERROR_ALREADY_EXISTS;
			}
			}
		}
		else
		{
			if( disp == CREATE_NEW )
			{
				if( _readOnly )
					err = ERROR_ACCESS_DENIED;
				else
				{
					LOGWFS("fakeDir::FileCreate - call EntryMake", (LPCSTR)NULL, true);
					pWFD = EntryMake(fpath, NULL, f.pData, f.sData, f.dOffs, f.mOffs, true);
					err  = GetLastError();

					if( pWFD && !err )
					{
						f.fpath = fpath;
						ret     = _handles.Add(f)->hHand;

						pWFD->dwFileAttributes = attrs;
					}
				}
			}
		}

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::FileCreate - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileDelete(LPCWSTR fpath)
{
	BOOL  ret = FALSE;
	DWORD err = 0;

	LOGWFS("fakeDir::FileDelete - entering", fpath, true);

	if( _readOnly )
		err = ERROR_ACCESS_DENIED;
	else
	{
		if( EntryLock() )
		{
			LPBYTE pData = NULL;
			WFDUC* pWFD  = EntryFind(fpath, pData, true);
			err          = GetLastError();

			if( pWFD )
			{
				wstring fname;
				fname = wstring(L"?") + pWFD->cFileName;
				wcscpy(pWFD->cFileName, fname.c_str());
				fname = wstring(L"?") + pWFD->cAlternateFileName;
				wcscpy(pWFD->cAlternateFileName, fname.c_str());
				LOGWFS("fakeDir::FileDelete - \"questioned-out\" entry", (LPCSTR)NULL, true);
				GetSystemTimeAsFileTime(&pWFD->ftLastWriteTime);
				ret   = TRUE;
			}

			if( pData )
				ext::UnmapViewOfFile(pData);

			EntryUnlock();
		}
		else
			err = GetLastError();
	}

	LOGWFS("fakeDir::FileDelete - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD fakeDir::FileLPath(LPCWSTR spath, LPWSTR fpath, DWORD buflen) const
{
	DWORD ret = 0;
	DWORD err = 0;

	LOGWFS("fakeDir::FileLPath - entering", spath, true);

	if( EntryLock() )
	{
		LPBYTE pData = NULL;
		WFDUC* pWFD  = EntryFind(spath, pData);
		err          = GetLastError();

		if( pWFD )
		{
			LOGWFS("fakeDir::FileLPath - found entry", pWFD->cFileName, true);

			WFDUC wfd  = *pWFD;
			DWORD plen =  wcslen(wfd.cFileName);
			bool  okay =  buflen > plen;

			if( fpath  && buflen )
				wcsncpy(fpath, wfd.cFileName, buflen);

			err = okay ?  0    : ERROR_INSUFFICIENT_BUFFER;
			ret = okay ?  plen : plen + 1;
		}

		if( pData )
			ext::UnmapViewOfFile(pData);

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::FileLPath - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
HANDLE fakeDir::FileMapper(HANDLE hFile, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name)
{
	LOGWFS("fakeDir::FileMapper - entering", name, true);

	DWORD    err;
	HANDLE   ret = NULL;
	handleIt it  = HandyFind(hFile, "FileMapper", err);

	if( !err )
	{
		handle f = *it;
		f.pData  = (LPBYTE)ext::MapViewOfFile(_hDirMap, _readOnly ? FILE_MAP_READ : FILE_MAP_WRITE, 0, f.mOffs, f.sData);

		if( f.pData )
		{
			LOGWFS("fakeDir::FileMapper - able to map to entire file entry", (LPCSTR)NULL, true);
			f.posit = 0;
			f.fpath = name ? name : L"";
			ret      = _handles.Add(f)->hHand;
		}

		EntryUnlock();
	}

	LOGWFS("fakeDir::FileMapper - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileMove(LPCWSTR fpath, LPCWSTR npath)
{
	BOOL  ret = FALSE;
	DWORD err = 0;

	LOGWFS("fakeDir::FileMove - entering", fpath, true);
	LOGWFS("fakeDir::FileMove - entering", npath, true);

	if( EntryLock() )
	{
		LPBYTE  pData = NULL;
		WFDUC*  pWFD  = EntryFind(fpath, pData);
		err           = fpath &&  npath  ? 0 : ERROR_PATH_NOT_FOUND;
		LPCWSTR tname = NULL;

		if( !err && pWFD )
		{
			if( wcslen   (npath)                              >= (int)_pdir.size() &&
				_wcsnicmp(npath, _pdir.c_str(), _pdir.size()) ==  0 )
			{
				if( wcslen(npath) == (int)_pdir.size() )
				{
					// trying to rename something to the name of the fake dir itself
				}
				else if( npath[_pdir.size()] == L'\\' )
				{
					tname = npath + _pdir.size() + 1;

					if( _wcsicmp(fpath, npath) != 0 )
					{
						const wchar_t* sep;

						if( (sep = wcsrchr(tname, L'\\')) || (sep = wcsrchr(tname, L'/')) )
						{
							wchar_t dpath[MAXPATH];
							size_t  lpath  = sep - npath;
							wcsncpy(dpath, npath,  lpath);
							dpath  [lpath] = L'\0';
							LPBYTE  pDat2  = NULL;
							WFDUC*  pWF2   = EntryFind(dpath, pDat2);
							err            = GetLastError();

							if( err == 0 && pWF2 && (pWF2->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY )
								err =  ERROR_PATH_NOT_FOUND;

							if( pDat2 )
								ext::UnmapViewOfFile(pDat2);
						}
					}
				}
			}

			if( !err )
			{
				if( pWFD )      // from path is within the fake dir
				{
					if( tname ) // to path is within the fake dir
					{
						ret = EntryRename(fpath, tname);
						err = GetLastError();
					}
					else        // to path is outside of the fake dir
					{
						if( ::GetFileAttributes(WCharToChar(fpath).c_str()) != 0xFFFFFFFF )
						{
							// trying to move out of the fake dir to an outside dir
						}
					}
				}
				else            // from path is outside of the fake dir
				{
					if( tname ) // to path is within the fake dir
					{
						if( ::GetFileAttributes(WCharToChar(fpath).c_str()) != 0xFFFFFFFF )
						{
							// trying to move from an outside dir into the fake dir
						}
					}
				}
			}
		}

		if( pData )
			ext::UnmapViewOfFile(pData);

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::FileMove - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
HFILE fakeDir::FileOpen(LPCWSTR fpath, OFSTRUCT* ofs, UINT style)
{
	DWORD err    = ERROR_NOT_SUPPORTED;
	DWORD access = 0, share = 0, disp = 0;

	LOGWFS("fakeDir::FileOpen - entering", (LPCSTR)NULL, true);

	if( (style & OF_READ)             == OF_READ )             access |= GENERIC_READ;
	if( (style & OF_WRITE)            == OF_WRITE )            access |= GENERIC_WRITE;
	if( (style & OF_READWRITE)        == OF_READWRITE )        access |= GENERIC_READ    | GENERIC_WRITE;
	if( (style & OF_SHARE_COMPAT)     == OF_SHARE_COMPAT )     share  |= FILE_SHARE_READ | FILE_SHARE_WRITE;
	if( (style & OF_SHARE_DENY_NONE)  == OF_SHARE_DENY_NONE )  share  |= FILE_SHARE_READ | FILE_SHARE_WRITE;
	if( (style & OF_SHARE_DENY_READ)  == OF_SHARE_DENY_READ )  share  |= FILE_SHARE_WRITE;
	if( (style & OF_SHARE_DENY_WRITE) == OF_SHARE_DENY_WRITE ) share  |= FILE_SHARE_READ;
	if( (style & OF_SHARE_EXCLUSIVE)  == OF_SHARE_EXCLUSIVE )  share  |= 0;
	if( (style & OF_CREATE)           == OF_CREATE )           disp   |= CREATE_NEW;

	if( (style & OF_DELETE) == OF_DELETE )
	{
	}

	if( (style & OF_EXIST)  == OF_EXIST )
	{
	}

	if( (style & OF_PARSE)  == OF_PARSE )
	{
	}

	if( (style & OF_PROMPT) == OF_PROMPT )
	{
	}

	if( (style & OF_REOPEN) == OF_REOPEN )
	{
	}

	if( (style & OF_VERIFY) == OF_VERIFY )
	{
	}

	if( access != 0xFFFFFFFF )
		return (HFILE)FileCreate(fpath, access, share, disp, 0, NULL);

	LOGWFS("fakeDir::FileOpen - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return HFILE_ERROR;
}

// ----------------------------------------------------------------------------
DWORD fakeDir::FilePosit(HANDLE hFile, LONG moveDist, PLONG pMoveHigh, DWORD method)
{
	LOGWFS("fakeDir::FilePosit - entering", (LPCSTR)NULL, true);

	DWORD    err;
	BOOL     ret = 0xFFFFFFFF;
	handleIt it  = HandyFind(hFile, "FilePosit", err);

	if( !err )
	{
		WFDUC* pWFD = it->pWFD();

		switch( method )
		{
		case FILE_BEGIN:   ret = moveDist;                      break;
		case FILE_CURRENT: ret = it->posit          + moveDist; break;
		case FILE_END:     ret = pWFD->nFileSizeLow - moveDist; break;
		}

		if( ret != 0xFFFFFFFF ) it->posit = ret;
		if( pMoveHigh ) *pMoveHigh = 0;

		EntryUnlock();
	}

	LOGWFS("fakeDir::FilePosit - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileRead(HANDLE hFile, VOID* pBuffer, DWORD bytesToRead, DWORD* bytesRead, OVERLAPPED* pOverlapped)
{
	LOGWFS("fakeDir::FileRead - entering", (LPCSTR)NULL, true);

	#ifdef _LOGWFS
	char    msg[1024];
	sprintf(msg, "fakeDir::FileRead - buffer passed=%s, to read=%lu, overlapped=%s",
			pBuffer ? "<yes>" : "<no>", bytesToRead, pOverlapped ? "<yes>" : "<no>");
	LOGWFS (msg, (LPCSTR)NULL, true);
	#endif

	DWORD    err;
	BOOL     ret = FALSE;
	handleIt it  = HandyFind(hFile, "FileRead", err);

	if(  bytesRead )
		*bytesRead = 0;

	if( !err )
	{
		if( hFile && pBuffer && bytesToRead )
		{
			WFDUC* pWFD =  it->pWFD();
			DWORD  left =  pWFD->nFileSizeLow  - it->posit;
			DWORD  read =  bytesToRead < left  ? bytesToRead : left;
			LPBYTE begr = (LPBYTE)pWFD + sizeof(WFDUC) + it->posit;

			#ifdef _LOGWFS
			char    msg[1024];
			sprintf(msg, "fakeDir::FileRead - file size=%lu, mapped size=%lu, curpos=%lu, left-to-read=%lu",
					pWFD->nFileSizeLow, it->sData, it->posit, left);
			LOGWFS (msg, (LPCSTR)NULL, true);
			#endif

			CopyMemory(pBuffer, begr, read);

			if(  bytesRead )
				*bytesRead = read;

			if( !_readOnly )
				GetSystemTimeAsFileTime(&pWFD->ftLastAccessTime);

			it->posit += read;
			ret        = TRUE;
			err        = 0;
		}
		else
			err = ERROR_INVALID_PARAMETER;

		EntryUnlock();
	}

	LOGWFS("fakeDir::FileRead - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD fakeDir::FileSize(HANDLE hFile, DWORD* pSizeHigh) const
{
	LOGWFS("fakeDir::FileSize - entering", (LPCSTR)NULL, true);

	DWORD     err;
	DWORD     ret = 0xFFFFFFFF;
	chandleIt it  = HandyFind(hFile, "FileSize", err);

	if( !err )
	{
		WFDUC *pWFD                = it->pWFD();
		if( pSizeHigh ) *pSizeHigh = pWFD->nFileSizeHigh;
		ret                        = pWFD->nFileSizeLow;

		EntryUnlock();
	}

	LOGWFS("fakeDir::FileSize - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD fakeDir::FileSPath(LPCWSTR fpath, LPWSTR spath, DWORD buflen) const
{
	DWORD ret = 0;
	DWORD err = 0;

	LOGWFS("fakeDir::FileSPath - entering", fpath, true);

	if( EntryLock() )
	{
		LPBYTE pData = NULL;
		WFDUC* pWFD  = EntryFind(fpath, pData);
		err          = GetLastError();

		if( pWFD )
		{
			LOGWFS("fakeDir::FileSPath - found entry", pWFD->cAlternateFileName, true);

			WFDUC wfd = *pWFD;

			if( *wfd.cAlternateFileName )
			{
				wchar_t dir[MAXPATH];
				_wsplitpath(pWFD->cFileName, wfd.cFileName, dir, NULL, NULL);
				wcscat(wfd.cFileName,  dir);
				wcscat(wfd.cFileName, pWFD->cAlternateFileName);
			}

			DWORD plen =  wcslen(wfd.cFileName);
			bool  okay =  buflen > plen;

			if( spath  && buflen )
				wcsncpy(spath, wfd.cFileName, buflen);

			err = okay ?  0    : ERROR_INSUFFICIENT_BUFFER;
			ret = okay ?  plen : plen + 1;
		}

		if( pData )
			ext::UnmapViewOfFile(pData);

		EntryUnlock();
	}
	else
		err = GetLastError();

	LOGWFS("fakeDir::FileSPath - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileTime(HANDLE hFile, LPFILETIME pCreationTime, LPFILETIME pLastAccessTime, LPFILETIME pLastWriteTime) const
{
	LOGWFS("fakeDir::FileTime - entering", (LPCSTR)NULL, true);

	DWORD     err;
	BOOL      ret = FALSE;
	chandleIt it  = HandyFind(hFile, "FileSize", err);

	if( !err )
	{
		WFDUC                 *pWFD            = it->pWFD();
		if( pCreationTime )   *pCreationTime   = pWFD->ftCreationTime;
		if( pLastAccessTime ) *pLastAccessTime = pWFD->ftLastAccessTime;
		if( pLastWriteTime )  *pLastWriteTime  = pWFD->ftLastWriteTime;
		ret = TRUE;

		EntryUnlock();
	}

	LOGWFS("fakeDir::FileTime - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
LPVOID fakeDir::FileView(HANDLE hMap, DWORD access, DWORD offsetHigh, DWORD offsetLow, DWORD size)
{
	LOGWFS("fakeDir::FileView - entering", (LPCSTR)NULL, true);

	DWORD    err;
	LPVOID   ret = NULL;
	handleIt it  = HandyFind(hMap, "FileView", err);

	if( !err )
	{
		WFDUC* pWFD =  it->pWFD();
		it->posit   =  offsetLow;
		ret         = (LPBYTE)pWFD + sizeof(WFDUC) + offsetLow;
		EntryUnlock();
	}

	LOGWFS("fakeDir::FileView - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FileWrite(HANDLE hFile, LPCVOID pBuffer, DWORD bytesToWrite, DWORD* bytesWritten, OVERLAPPED* pOverlapped)
{
	LOGWFS("fakeDir::FileRead - entering", (LPCSTR)NULL, true);

	#ifdef _LOGWFS
	char    msg[1024];
	sprintf(msg, "fakeDir::FileWrite - buffer passed=%s, to write=%lu, overlapped=%s",
			pBuffer ? "<yes>" : "<no>", bytesToWrite, pOverlapped ? "<yes>" : "<no>");
	LOGWFS (msg, (LPCSTR)NULL, true);
	#endif

	DWORD    err;
	BOOL     ret = FALSE;
	handleIt it  = HandyFind(hFile, "FileWrite", err);

	if(  bytesWritten )
		*bytesWritten = 0;

	if( !err )
	{
		if( !_readOnly )
		{
			if( hFile && pBuffer && bytesToWrite )
			{
				WFDUC* pWFD =  it->pWFD();
				DWORD  left =  pWFD->nFileSizeLow  - it->posit;
				DWORD  writ =  bytesToWrite < left ? bytesToWrite : left;
				LPBYTE begr = (LPBYTE)pWFD  + sizeof(WFDUC) + it->posit;

				#ifdef _LOGWFS
				char    msg[1024];
				sprintf(msg, "fakeDir::FileWrite - file size=%lu, mapped size=%lu, curpos=%lu, left-to-write=%lu",
						pWFD->nFileSizeLow, it->sData, it->posit, left);
				LOGWFS (msg, (LPCSTR)NULL, true);
				#endif

				CopyMemory(begr, pBuffer, writ);

				if(  bytesWritten )
					*bytesWritten = writ;

				GetSystemTimeAsFileTime(&pWFD->ftLastWriteTime);

				it->posit += writ;
				ret        = TRUE;
				err        = 0;
			}
			else
				err = ERROR_INVALID_PARAMETER;
		}
		else
			err = ERROR_ACCESS_DENIED;

		EntryUnlock();
	}

	LOGWFS("fakeDir::FileWrite - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// taken and modified from wine ntdll\directory.c match_filename function
// ----------------------------------------------------------------------------
static bool FindMatch(LPCWSTR fmask, LPCWSTR fname)
{
	LPCWSTR name     = fname, name_end = name + wcslen(fname);
	LPCWSTR mask     = fmask, mask_end = mask + wcslen(fmask);
	LPCWSTR dontcare = NULL,  retry    = NULL;

	while( name < name_end && mask < mask_end )
	{
		if( *mask == L'*' )
		{
			mask++;
			// skip consecutive "dont cares"
			while( mask < mask_end && *mask == L'*' ) mask++;
			if( mask == mask_end ) return true;
			dontcare =  mask;
			// skip to the next match after the "dont cares"
			while(  name < name_end && (towlower(*name) != towlower(*mask)) ) name++;
			retry = name;
		}
		else if( *mask == L'?' )
		{
			mask++; name++;
		}
		else
		{
			if( towlower(*mask) == towlower(*name) )
			{
				mask++; name++;
				if( mask == mask_end )
				{
					if( name == name_end ) return true;
					if( dontcare )         mask = dontcare;
				}
			}
			else // mismatch
			{
				if( dontcare ) // can try unlimitedly since had a "dont care"
				{
					mask = dontcare;
					name = ++retry; // scan sequence was a mismatch - restart 1 char after first char checked last time
				}
				else
					return false;
			}
		}
	}

	while( mask < mask_end && ((*mask == L'.') || (*mask == L'*')) ) mask++; // ignore trailing '.' or '*' in mask

	return name == name_end && mask == mask_end;
}

// ----------------------------------------------------------------------------
HANDLE fakeDir::FindFirst(LPCWSTR fmask, WIN32_FIND_DATAW* wfd)
{
	HANDLE ret = INVALID_HANDLE_VALUE;
	DWORD  err = ERROR_INVALID_PARAMETER;

	LOGWFS("fakeDir::FindFirst - entering", fmask, true);

	if( fmask && wfd )
	{
		size_t plen = _pdir.size();

		if( (wcslen   (fmask)                      >  plen) &&
			(_wcsnicmp(fmask, _pdir.c_str(), plen) == 0)    &&
			( fmask[plen]                          == L'\\') )
		{
			if( _hDirMap )
			{
				handle f;
				f.fpath = fmask + plen;

				if( EntryLock() )
				{
					size_t flen = f.fpath.size();
					bool   all1 = flen >  1 && f.fpath.substr(flen-2) == L"\\*";
					bool   all2 = flen >  3 && f.fpath.substr(flen-4) == L"\\*.*";
					bool   fall = all1 || all2;

					if( fall )
					{
						size_t n = max(0, (int)flen-(all1 ? 3 : 5));
						f.fpath  = n ? f.fpath.substr(1, n) : L"";
					}
					else
						f.fpath  = fmask + plen + 1;

					if( Find(true, f, *wfd, err) )
					{
						if( fall )
						{
							wcscpy(wfd->cFileName, L".");
							f.fpath = fmask + plen + 1;
						}

						ret = _handles.Add(f)->hHand;
						LOGWFS("fakeDir::FindFirst - first entry found", wfd->cFileName, true);
					}
					else
					{
						LOGWFS("fakeDir::FindFirst - no first entry found", f.fpath.c_str(), true);
					}

					EntryUnlock();
				}
				else
					err = GetLastError();
			}
			else
				err = ERROR_INVALID_DATA;
		}
		else
			err = ERROR_PATH_NOT_FOUND;
	}

	LOGWFS("fakeDir::FindFirst - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FindNext(HANDLE hFile, WIN32_FIND_DATAW* wfd)
{
	LOGWFS("fakeDir::FindNext - entering", (LPCSTR)NULL, true);

	DWORD    err;
	BOOL     ret = FALSE;
	handleIt it  = HandyFind(hFile, "FindNext", err);

	if( !err )
	{
		if( wfd )
		{
			if( Find(false, *it, *wfd, err) ) ret = TRUE;
		}
		else
			err = ERROR_INVALID_PARAMETER;

		EntryUnlock();
	}

	LOGWFS("fakeDir::FindNext - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::FindClose(HANDLE hFile)
{
	LOGWFS("fakeDir::FindClose - entering", (LPCSTR)NULL, true);

	DWORD    err;
	BOOL     ret = FALSE;
	handleIt it  = HandyFind(hFile, "FindClose", err);

	if( !err )
	{
		if( it->pData )
			ext::UnmapViewOfFile(it->pData);
		_handles.Remove(it);
		ret = TRUE;

		EntryUnlock();
	}

	LOGWFS("fakeDir::FindClose - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
inline size_t CountOfChr(cwstring& str, WCHAR chr)
{
	size_t  cnt = 0, pos = -1;
	while( (pos = str.find(chr, ++pos)) != wstring::npos ) cnt++;
	return  cnt;
}

// ----------------------------------------------------------------------------
bool fakeDir::Find(bool first, handle& f, WFDUC& wfd, DWORD& err)
{
	bool    ret   = false;
	LPCWSTR fpath = f.fpath.c_str();

	LOGWFS("fakeDir::Find - entering", fpath, true);

	// assumes "entry lock" is already in place

	WFDUC* pWFD = first ? EntryFirst(f.pData, f.sData, f.dOffs, f.mOffs) :
						  EntryNext (f.pData, f.sData, f.dOffs, f.mOffs);
	if( pWFD )
	{
#ifdef _LOGWFS
		wchar_t nbr [16];
#endif
		wchar_t fdir[MAXPATH], fnam[MAXPATH], fext[MAXPATH];
		size_t  mlvs = CountOfChr(f.fpath, L'\\'), elvs;
		bool    okay = false;

		LOGWFS(L"fakeDir::Find - mask levels", _itow(mlvs, nbr, 10), true);

		while( !okay && pWFD )
		{
			LOGWFS("fakeDir::Find - matching", pWFD->cFileName, true);

			if( okay =  FindMatch(fpath, pWFD->cFileName) )
			{
				_wsplitpath(pWFD->cFileName, NULL, fdir, fnam, fext);

				LOGWFS("fakeDir::Find - leveling", fdir, true);

				if( (elvs = CountOfChr(fdir, L'\\')) == mlvs )
				{
					CopyMemory(&wfd, pWFD, sizeof(WFDUC));
					wcscpy(wfd.cFileName, fnam);
					wcscat(wfd.cFileName, fext);
					LOGWFS("fakeDir::Find - copying", wfd.cFileName, true);
					break;
				}

				LOGWFS(L"fakeDir::Find - entry levels", _itow(elvs, nbr, 10), true);
				okay = false;
			}

			pWFD = EntryNext(f.pData, f.sData, f.dOffs, f.mOffs);
		}

		if( okay )
		{
			ret = true;
			err = 0;
		}
		else
		{
			if( f.pData )
				ext::UnmapViewOfFile(f.pData);

			err = first ? ERROR_FILE_NOT_FOUND : ERROR_NO_MORE_FILES;
		}
	}
	else
		err = first ? ERROR_FILE_NOT_FOUND : ERROR_NO_MORE_FILES;

	LOGWFS("fakeDir::Find - exiting", (LPCSTR)NULL, true);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void fakeDir::EntryChanged(const chgnotify* pNotifys, int count) const
{
	LOGWFS("fakeDir::EntryChanged - entering", pNotifys[0].path, true);

	int       last  =  count - 1;
	DWORD     plen  =  pNotifys[last].path ? wcslen(pNotifys[last].path) : 0, elen;
	if(      !plen )   return;

	DWORD     dofhs =  0;
	DWORD     sofhs =  sizeof(chghead),                          shDat, mofhs;
	LPBYTE    phDat =  EntryData(_hChgMap, dofhs,  sofhs, false, shDat, mofhs);
	if( !phDat )       return;

	chghead*  pHead = (chghead*)(phDat + (dofhs - mofhs));
	DWORD     dofes =  pHead->frstChild;
	DWORD     sofes =  sizeof(chgentry), seDat, mofes;
	LPBYTE    peDat =  NULL;
	chgentry* pEntry;
	DWORD     dofb4;

	while( dofes )
	{
		if( peDat )
			ext::UnmapViewOfFile(peDat);

		peDat  =  EntryData(_hChgMap, dofes, sofes, false, seDat, mofes);
		if( !peDat ) break;

		dofb4  =  dofes;
		pEntry = (chgentry*)(peDat + (dofes - mofes));
		dofes  =  pEntry->nextEntry;
		elen   =  wcslen(pEntry->dataEntry.path);

		LOGWFS("fakeDir::EntryChanged - matching against notification entry", pEntry->dataEntry.path, true);

		if( (pEntry->dataEntry.call.filter & pNotifys[last].fflag) != pNotifys[last].fflag )
			continue;

		if( plen < elen )
			continue;

		if( _wcsnicmp(pEntry->dataEntry.path, pNotifys[last].path, elen) )
			continue;

		if( plen > elen && !pEntry->dataEntry.call.watchSubtree && wcschr(pNotifys[last].path+elen, L'\\') )
			continue;

		LOGWFS("fakeDir::EntryChanged - found matching notification entry", pEntry->dataEntry.path, true);

		ext::UnmapViewOfFile(peDat);
		peDat  =  EntryData(_hChgMap, dofb4,  sofes, true, seDat, mofes);
		pEntry = (chgentry*)(peDat + (dofb4 - mofes));
		if( !peDat ) break;

		LOGWFS("fakeDir::EntryChanged - reacquired entry as writable", (LPCSTR)NULL, true);

		pEntry->dataEntry.retLen = 0;

		if( pEntry->dataEntry.call.pBuffer && pEntry->dataEntry.call.bufLen )
		{
			DWORD left = pEntry->dataEntry.call.bufLen, size;
			int   totl = 0, n;

			for( n = 0; n < count; n++ )
			{
				plen  = wcslen(pNotifys[n].path+elen)*sizeof(wchar_t);
				size  = offsetof(FILE_NOTIFY_INFORMATION, FileName) + plen;
				totl += size;
				left -= size;
				if( left < 0 ) break;
			}

			if( left >= 0 )
			{
				LOGWFS("fakeDir::EntryChanged - returning all notifications", (LPCSTR)NULL, true);

				HANDLE                   hSMem  =  NULL;
				HANDLE                   hEvent =  NULL;
				HANDLE                   hPDup  =  OpenProcess(PROCESS_DUP_HANDLE, FALSE, pEntry->dataEntry.pid);
				BOOL                     sokay  =  DuplicateHandle(hPDup, pEntry->dataEntry.hSMem,  GetCurrentProcess(), &hSMem,  FILE_MAP_WRITE,     FALSE, 0);
				BOOL                     eokay  =  DuplicateHandle(hPDup, pEntry->dataEntry.hEvent, GetCurrentProcess(), &hEvent, EVENT_MODIFY_STATE, FALSE, 0);
				FILE_NOTIFY_INFORMATION* pFNIW  = (FILE_NOTIFY_INFORMATION*)ext::MapViewOfFile(hSMem, FILE_MAP_WRITE, 0, 0, totl);
				LPVOID                   pFNIO  =  pFNIW;
				DWORD                    next   =  0;

				if( hPDup ) CloseHandle(hPDup);

				if( hSMem && hEvent && pFNIW )
				{
					for( n = 0; n < count; n++ )
					{
						plen = wcslen(pNotifys[n].path+elen)*sizeof(wchar_t);
						size = offsetof(FILE_NOTIFY_INFORMATION, FileName) + plen;
						next = n == count - 1 ? 0 : next + size;

						pFNIW->NextEntryOffset = next;
						pFNIW->Action          = pNotifys[n].nflag;
						pFNIW->FileNameLength  = plen;

						CopyMemory(pFNIW->FileName, pNotifys[n].path+elen, plen);

						pFNIW = (FILE_NOTIFY_INFORMATION*)((LPBYTE)pFNIW + size);
						pEntry->dataEntry.retLen += size;
					}
				}

				if( pFNIO )
					ext::UnmapViewOfFile(pFNIO);
				if( pFNIO && hSMem && hEvent )
					SetEvent(hEvent);
				if( hSMem )
					ext::CloseHandle(hSMem);
				if( hEvent )
					ext::CloseHandle(hEvent);
			}
		}
	}

	if( peDat )
		ext::UnmapViewOfFile(peDat);

	if( phDat )
		ext::UnmapViewOfFile(phDat);

	LOGWFS("fakeDir::EntryChanged - exiting", (LPCSTR)NULL, true);
}

// ----------------------------------------------------------------------------
bool fakeDir::EntryCopy(LPCWSTR file, WFDUC* pWFD) const
{
	ByPassDrvBeg();
	ByPassWFSBeg();

	HANDLE hFile = ::CreateFileA(WCharToChar(file).c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, pWFD->dwFileAttributes, NULL);
	bool   okay  =   hFile && hFile != INVALID_HANDLE_VALUE;

	if( okay )
	{
		DWORD writ =   0;
		okay       = ::WriteFile(hFile, (LPBYTE)pWFD+sizeof(WFDUC), pWFD->nFileSizeLow, &writ, NULL) == TRUE;
		okay       =   okay && writ == pWFD->nFileSizeLow;
		okay       =   true;

		::CloseHandle(hFile);
	}

	ByPassWFSEnd();
	ByPassDrvEnd();

	return okay;
}

// ----------------------------------------------------------------------------
LPBYTE fakeDir::EntryData(HANDLE hMap, DWORD doffs, DWORD soffs, bool write, DWORD& sData, DWORD& moffs) const
{
	moffs = (doffs/_allocSize)*_allocSize;
	sData =  doffs - moffs + soffs;
	return  (LPBYTE)ext::MapViewOfFile(hMap, write ? FILE_MAP_WRITE : FILE_MAP_READ, 0, moffs, sData);
}

// ----------------------------------------------------------------------------
WFDUC* fakeDir::EntryGood(LPBYTE& pData, DWORD& sData, DWORD& doffs, DWORD& moffs, bool write) const
{
	ext::UnmapViewOfFile(pData);

	if( !doffs ) return NULL;

	pData      = EntryData(_hDirMap, doffs, sizeof(direntry), write, sData, moffs);

	WFDUC* ret = (WFDUC*)(pData ? pData + offsetof(direntry, dataEntry) + (doffs - moffs) : NULL);

	while( ret && *(ret->cFileName) == '?' )
		ret = EntryNext(pData, sData, doffs, moffs);

	if( !ret && pData )
	{
		ext::UnmapViewOfFile(pData);
		pData = NULL;
	}

	return ret;
}

// ----------------------------------------------------------------------------
WFDUC* fakeDir::EntryFirst(LPBYTE& pData, DWORD& sData, DWORD& doffs, DWORD& moffs, bool write) const
{
	doffs = moffs = 0;
	pData = EntryData(_hDirMap, doffs, sizeof(dirhead), false, sData, moffs);
	if( !pData )   return NULL;

	dirhead* pHead = (dirhead*)(pData + (doffs - moffs));
	doffs          =    pHead->frstChild;

	return EntryGood(pData, sData, doffs, moffs, write);
}

// ----------------------------------------------------------------------------
WFDUC* fakeDir::EntryNext(LPBYTE& pData, DWORD& sData, DWORD& doffs, DWORD& moffs, bool write) const
{
	direntry* pEntry = (direntry*)(pData + (doffs - moffs));
	doffs            =    pEntry->nextEntry;

	return EntryGood(pData, sData, doffs, moffs, write);
}

// ----------------------------------------------------------------------------
WFDUC* fakeDir::EntryFind(LPCWSTR file, LPBYTE& pData, DWORD& sData, DWORD& doffs, DWORD& moffs, bool write) const
{
	size_t len  = _pdir.size();
	DWORD  err  =  ERROR_PATH_NOT_FOUND;
	WFDUC* pWFD =  NULL;
	pData       =  NULL;
	sData       =  doffs = moffs = 0;

	if( _hDirMap && file && wcslen(file) > len &&
		_wcsnicmp(file, _pdir.c_str(), len) == 0 && file[len] == L'\\' )
	{
		LPCWSTR name = file + len + 1;
		wstring entn = name;
		size_t  nlen = entn.size();

		if( entn[nlen-1] == L'\\' )
			entn.resize(nlen-1);

		err  = ERROR_FILE_NOT_FOUND;
		pWFD = EntryFirst(pData, sData, doffs, moffs, write);

		while( pData && pWFD )
		{
			if( _wcsicmp(pWFD->cFileName,          entn.c_str()) == 0 ||
				_wcsicmp(pWFD->cAlternateFileName, entn.c_str()) == 0 )
			{
				LOGWFS("fakeDir::EntryFind - found entry", pWFD->cFileName, true);
				err = 0;
				break;
			}

			pWFD = EntryNext(pData, sData, doffs, moffs, write);
		}
	}

	SetLastError(err);
	return pWFD;
}

// ----------------------------------------------------------------------------
WFDUC* fakeDir::EntryFind(LPCWSTR file, LPBYTE& pData, bool write) const
{
	DWORD                         sData, doffs, moffs;
	return EntryFind(file, pData, sData, doffs, moffs, write);
}

// ----------------------------------------------------------------------------
WFDUC* fakeDir::EntryMake(LPCWSTR file, LPCWSTR orig, LPBYTE& pData, DWORD& sData, DWORD& doffs, DWORD& moffs, bool write)
{
	LOGWFS("fakeDir::EntryMake - entering", file, true);
	LOGWFS("fakeDir::EntryMake - orig=",    orig, true);

	FILETIME                 ft;
	GetSystemTimeAsFileTime(&ft);

	direntry _entry;
	LPCWSTR   name   = file + _pdir.size() + 1;
	HANDLE    hOrig  = NULL;
	DWORD     offNew = 0;
	bool      okay   = true;

	ZeroMemory(&_entry, sizeof(_entry));

	_entry.dataEntry.ftCreationTime   = _entry.dataEntry.ftLastWriteTime = _entry.dataEntry.ftLastAccessTime = ft;
	_entry.dataEntry.nFileSizeLow     = _entry.dataEntry.nFileSizeHigh   = 0;
	_entry.dataEntry.dwReserved0      = _entry.dataEntry.dwReserved1     = 0;
	_entry.dataEntry.dwFileAttributes =  FILE_ATTRIBUTE_NORMAL;

	wcscpy(_entry.dataEntry.cFileName, name);

	if( wcslen(name) < SIZEOF(_entry.dataEntry.cAlternateFileName) )
	{
		wcscpy(_entry.dataEntry.cAlternateFileName, name);
	}
	else
	{
		WFDUC* pWFD = &_entry.dataEntry;

		WCHAR fnam[MAXPATH], fext[MAXPATH];

		_wsplitpath(name, NULL, NULL, fnam, fext);

		WCHAR*     space;
		while(     space = wcschr(fnam, L' ') )
			wcscpy(space,  space+1);
		while(     space = wcschr(fext, L' ') )
			wcscpy(space,  space+1);

		fext[4] = L'\0';

		int len = sizeof(WFDUC) - offsetof(WFDUC, cAlternateFileName);
		memset (pWFD->cAlternateFileName, 0,    len);
		wcsncpy(pWFD->cAlternateFileName, fnam, 6);

		WCHAR   spin  = L'1';
		LPBYTE  pDat3 = NULL;
		wstring tilde = L"~";
		wstring shrt;

		while( true )
		{
			shrt = _pdir + L"\\" + pWFD->cAlternateFileName + tilde + spin + fext;

			if( !EntryFind(shrt.c_str(), pDat3) ) break;
			if( spin == L'9' ) break;

			if( pDat3 )
			{
				ext::UnmapViewOfFile(pDat3);
				pDat3 = NULL;
			}

			spin++;
		}

		shrt =  pWFD->cAlternateFileName + tilde + spin + fext;

		wcscpy (pWFD->cAlternateFileName, shrt.c_str());
		_wcsupr(pWFD->cAlternateFileName);
	}

	LOGWFS("fakeDir::EntryMake - adding new entry", _entry.dataEntry.cFileName, true);

	ByPassDrvBeg();
	ByPassWFSBeg();

	if( orig )
	{
		hOrig = ::CreateFileA(WCharToChar(orig).c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
		okay  =   hOrig && hOrig != INVALID_HANDLE_VALUE;

		if( okay )
		{
			BY_HANDLE_FILE_INFORMATION         fi;
			GetFileInformationByHandle(hOrig, &fi);
			_entry.dataEntry.dwFileAttributes = fi.dwFileAttributes;
			_entry.dataEntry.ftCreationTime   = fi.ftCreationTime;
			_entry.dataEntry.ftLastAccessTime = fi.ftLastAccessTime;
			_entry.dataEntry.ftLastWriteTime  = fi.ftLastWriteTime;
			_entry.dataEntry.nFileSizeLow     = fi.nFileSizeLow;
			_entry.dataEntry.nFileSizeHigh    = fi.nFileSizeHigh;
		}
	}

	if( okay )
	{
		if( _hDirFile && _hDirFile != INVALID_HANDLE_VALUE )
		{
			DWORD  writ = 0;
			LOGWFS("fakeDir::EntryMake - before appending entry to file", (LPCSTR)NULL, true);
			offNew      =  ::SetFilePointer(_hDirFile, 0, 0, FILE_END);
			::WriteFile(_hDirFile, &_entry, sizeof(_entry), &writ, NULL);
			LOGWFS("fakeDir::EntryMake - after  appending entry to file", (LPCSTR)NULL, true);
			okay = writ == sizeof(_entry);
		}
		else // assume it's a "ram" disk fake dir
		{
			dirhead* pHead = (dirhead*)::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, 0, sizeof(dirhead));
			okay           =    pHead != NULL;

			if( okay )
			{
				DWORD  doffs =  pHead->fileSize;
				DWORD  moffs = (doffs/_allocSize)*_allocSize;
				DWORD  sData =  doffs - moffs + sizeof(_entry)*2;
				LPBYTE pData = (LPBYTE)::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, moffs, sData);
				okay         =  pData != NULL;

				if( okay )
				{
					WFDUC* pWFD = (WFDUC*)(pData + offsetof(direntry, dataEntry) + (doffs - moffs));
					LOGWFS("fakeDir::EntryMake - before appending entry to share", (LPCSTR)NULL, true);
					CopyMemory(pWFD, &_entry, sizeof(_entry));
					ZeroMemory((LPBYTE)pWFD + sizeof(_entry), sizeof(_entry));
					pHead->fileSize += sizeof(_entry);
					::UnmapViewOfFile(pData);
					LOGWFS("fakeDir::EntryMake - after  appending entry to share", (LPCSTR)NULL, true);
				}

				::UnmapViewOfFile(pHead);
			}
		}
	}

#ifdef _LOGWFS
	if( okay ) LOGWFS("fakeDir::EntryMake - successfully added new entry", (LPCSTR)NULL, true);
	else       LOGWFS("fakeDir::EntryMake - failed to add new entry",      (LPCSTR)NULL, true);
#endif

	if( okay && orig && (_entry.dataEntry.nFileSizeLow || _entry.dataEntry.nFileSizeHigh) )
	{
		LOGWFS("fakeDir::EntryMake - copying orig data to new entry",  orig, true);
		HANDLE hMap = ::CreateFileMappingA(hOrig, NULL, PAGE_READONLY, 0, 0, NULL);

		if( hMap )
		{
			LPVOID pMap = ::MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);

			if( pMap )
			{
				if( _hDirFile && _hDirFile != INVALID_HANDLE_VALUE )
				{
						DWORD  writ = 0;
						::WriteFile(_hDirFile, pMap, _entry.dataEntry.nFileSizeLow, &writ, NULL);
				}
				else // assume it's a "ram" disk fake dir
				{
/*					head* pHead = (head*)::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, 0, 0);

					if( pHead )
					{
						CopyMemory((LPBYTE)pHead+pHead->fileSize, pMap, wfd.nFileSizeLow);
						pHead->fileSize += wfd.nFileSizeLow;
						::UnmapViewOfFile(pHead);
					}*/

					dirhead* pHead = (dirhead*)::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, 0, sizeof(dirhead));
					okay           =    pHead != NULL;

					if( okay )
					{
						DWORD  doffs =  pHead->fileSize;
						DWORD  moffs = (doffs/_allocSize)*_allocSize;
						DWORD  sData =  doffs - moffs + _entry.dataEntry.nFileSizeLow + sizeof(_entry);
						LPBYTE pData = (LPBYTE)::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, moffs, sData);
						okay         =  pData != NULL;

						if( okay )
						{
							LPBYTE pFile = pData + offsetof(direntry, dataEntry) + (doffs - moffs);
							LOGWFS("fakeDir::EntryMake - before appending file to share", (LPCSTR)NULL, true);
							CopyMemory(pFile, pMap, _entry.dataEntry.nFileSizeLow);
							ZeroMemory(pFile +      _entry.dataEntry.nFileSizeLow, sizeof(_entry));
							pHead->fileSize  +=     _entry.dataEntry.nFileSizeLow;
							::UnmapViewOfFile(pData);
							LOGWFS("fakeDir::EntryMake - after  appending file to share", (LPCSTR)NULL, true);
						}

						::UnmapViewOfFile(pHead);
					}
				}

				::UnmapViewOfFile(pMap);
			}

			::CloseHandle(hMap);
		}
	}

	if( hOrig && hOrig != INVALID_HANDLE_VALUE )
		::CloseHandle(hOrig);

	if( okay )
	{
		if( _hDirFile && _hDirFile != INVALID_HANDLE_VALUE )
		{
			dirhead* pHead  = (dirhead*)::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, 0, sizeof(dirhead));
			pHead->fileSize =  ::GetFileSize(_hDirFile, NULL);

//			md5::CalcMD5((LPBYTE)pHead+sizeof(dirhead), pHead->fileSize-sizeof(dirhead), pHead->checksum);

			::UnmapViewOfFile(pHead);

			handleIt hbIt = _handles.begin(), heIt = _handles.end(), hIt;

			for( hIt = hbIt; hIt != heIt; ++hIt )
			{
				::UnmapViewOfFile(hIt->pData);
				hIt->pData = NULL;
			}

			::CloseHandle(_hDirMap);

			_hDirMap = ::CreateFileMappingA(_hDirFile, NULL, PAGE_READWRITE, 0, 0, WCharToChar(_mapName).c_str());
			okay     =  _hDirMap != NULL;

			if( okay )
			{
				for( hIt = hbIt; hIt != heIt; ++hIt )
				{
					hIt->pData = (LPBYTE)::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, hIt->mOffs, hIt->sData);
					okay = hIt->pData != NULL;
					if( !okay ) break;
				}

				if( offNew )
				{
					dirhead* pHead   = (dirhead*) ::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, 0, sizeof(dirhead));
					DWORD    offPre  =  pHead->lastChild;
					pHead->lastChild =  offNew;
					::UnmapViewOfFile(pHead);

					if( offPre )
					{
						DWORD     doffs  =  offPre;
						DWORD     moffs  = (doffs/_allocSize)*_allocSize;
						DWORD     sData  =  doffs - moffs + sizeof(direntry);
						LPBYTE    pData  = (LPBYTE)::MapViewOfFile(_hDirMap, FILE_MAP_WRITE, 0, moffs, sData);
						direntry* pPrev  = (direntry*)(pData + doffs - moffs);
						pPrev->nextEntry =  offNew;
						::UnmapViewOfFile(pData);
					}
				}
			}
		}
	}

#ifdef _LOGWFS
	if( okay ) LOGWFS("fakeDir::EntryMake - successfully bounced the map & views", (LPCSTR)NULL, true);
	else       LOGWFS("fakeDir::EntryMake - failed to bounce the map & views",     (LPCSTR)NULL, true);
#endif

	if( okay )
	{
		DWORD     flags =   orig ? FILE_NOTIFY_CHANGE_FILE_NAME : FILE_NOTIFY_CHANGE_DIR_NAME;
		chgnotify cn[]  = { file, flags, FILE_ACTION_ADDED };
		EntryChanged(cn, SIZEOF(cn));
	}

	ByPassWFSEnd();
	ByPassDrvEnd();

	WFDUC* ret = okay ? EntryFind(file, pData, sData, doffs, moffs, write) : NULL;

	LOGWFS("fakeDir::EntryMake - exiting", (LPCSTR)NULL, true);

	return ret;
}

// ----------------------------------------------------------------------------
BOOL fakeDir::EntryRename(LPCWSTR file, LPCWSTR name) const
{
	LOGWFS("fakeDir::EntryRename - entering",  file, true);
	LOGWFS("fakeDir::EntryRename - new name=", name, true);

	BOOL   ret   = FALSE;
	LPBYTE pData = NULL;
	WFDUC* pWFD  = EntryFind(file, pData, !_readOnly);
	DWORD  err   = file && name ? 0 : ERROR_PATH_NOT_FOUND;

	if( !err && pWFD )
	{
		if( _readOnly )
			err = ERROR_ACCESS_DENIED;
		else
		{
			LPBYTE  pDat2 =  NULL;
			wstring newf  = _pdir + L"\\" + name;
			WFDUC*  pWF2  =  EntryFind(newf.c_str(), pDat2);

			if( !pWF2 || (pWF2 && _wcsicmp(newf.c_str(), file) == 0) )
			{
				LOGWFS("fakeDir::EntryRename - didn't find new-name entry", newf.c_str(), true);

				wcscpy(pWFD->cFileName, name);

				wchar_t fnam[MAXPATH], fext[MAXPATH];
				_wsplitpath(name, NULL, NULL, fnam, fext);

				if( wcslen(fnam) > 8 )
				{
					wchar_t*   space;
					while(     space = wcschr(fnam, L' ') )
						wcscpy(space,  space+1);
					while(     space = wcschr(fext, L' ') )
						wcscpy(space,  space+1);

					fext[4] = L'\0';

					int len = sizeof(WFDUC) - offsetof(WFDUC, cAlternateFileName);
					memset (pWFD->cAlternateFileName, 0,    len);
					wcsncpy(pWFD->cAlternateFileName, fnam, 6);

					wchar_t spin  = L'1';
					LPBYTE  pDat3 = NULL;
					wstring tilde = L"~";
					wstring shrt;

					while( true )
					{
						shrt = _pdir + L"\\" + pWFD->cAlternateFileName + tilde + spin + fext;

						if( !EntryFind(shrt.c_str(), pDat3) ) break;
						if( spin == L'9' ) break;

						if( pDat3 )
						{
							ext::UnmapViewOfFile(pDat3);
							pDat3 = NULL;
						}

						spin++;
					}

					if( pDat3 )
						ext::UnmapViewOfFile(pDat3);

					shrt =  pWFD->cAlternateFileName + tilde + spin + fext;
					wcscpy (pWFD->cAlternateFileName, shrt.c_str());
					_wcsupr(pWFD->cAlternateFileName);
				}
				else
					pWFD->cAlternateFileName[0] = L'\0';

				LOGWFS("fakeDir::EntryRename - new short name=", pWFD->cAlternateFileName, true);

				GetSystemTimeAsFileTime(&pWFD->ftLastWriteTime);

				chgnotify cn[] =
				{
					file,         FILE_NOTIFY_CHANGE_FILE_NAME, FILE_ACTION_RENAMED_OLD_NAME,
					newf.c_str(), FILE_NOTIFY_CHANGE_FILE_NAME, FILE_ACTION_RENAMED_NEW_NAME
				};

				if( pDat2 ) ext::UnmapViewOfFile(pDat2);
				if( pData ) ext::UnmapViewOfFile(pData);
				pData = pDat2 = NULL;

				EntryChanged(cn, SIZEOF(cn));

				ret = TRUE;
				err = 0;
			}
			else
				err = ERROR_FILE_EXISTS;

			if( pDat2 )
				ext::UnmapViewOfFile(pDat2);
		}
	}

	if( pData )
		ext::UnmapViewOfFile(pData);

	LOGWFS("fakeDir::EntryRename - exiting", (LPCSTR)NULL, true);

	SetLastError(err);
	return ret;
}
	
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
fakeDir::handleIt fakeDir::HandyFind(HANDLE hFile, LPCSTR funct, DWORD& err)
{
	handleIt it = _handles.end();

	if( hFile )
	{
		if( _hDirMap )
		{
			if( EntryLock() )
			{
				if( (it = _handles.Find(hFile)) != _handles.end() )
				{
					#ifdef _LOGWFS
					astring msg = astring("fakeDir::") + funct + " - found handle";
					LOGWFS (msg.c_str(), it->fpath.c_str(), true);
					#endif

					err = 0;
				}
				else
				{
					err = ERROR_INVALID_HANDLE;
					EntryUnlock();
				}
			}
			else
				err = GetLastError();
		}
		else
			err = ERROR_INVALID_DATA;
	}
	else
		err = ERROR_INVALID_PARAMETER;

	return it;
}

// ----------------------------------------------------------------------------
fakeDir::chandleIt fakeDir::HandyFind(HANDLE hFile, LPCSTR funct, DWORD& err) const
{
	chandleIt it = _handles.end();

	if( hFile )
	{
		if( _hDirMap )
		{
			if( EntryLock() )
			{
				if( (it = _handles.Find(hFile)) != _handles.end() )
				{
					#ifdef _LOGWFS
					astring msg = astring("fakeDir::") + funct + " - found handle";
					LOGWFS (msg.c_str(), it->fpath.c_str(), true);
					#endif

					err = 0;
				}
				else
				{
					err = ERROR_INVALID_HANDLE;
					EntryUnlock();
				}
			}
			else
				err = GetLastError();
		}
		else
			err = ERROR_INVALID_DATA;
	}
	else
		err = ERROR_INVALID_PARAMETER;

	return it;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "md5.h"

#ifdef    fakeDrv
#include "md5.c"
#endif

namespace md5
{
// ----------------------------------------------------------------------------
bool CalcMD5(BYTE* buff, DWORD size, BYTE* digest)
{
	md5_state_t state;
	md5_init  (&state);
	md5_append(&state, (const md5_byte_t*)buff, size);
	md5_finish(&state,  digest);
	return true;
}

}; // md5 namespace

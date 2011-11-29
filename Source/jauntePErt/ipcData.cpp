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

// Code for the IPC data-passing and synchronization facilities of the dll
//
// NOTE: The use of the samee variable has been removed since I can't remember
//       why it was added and I can't see any reason for it to be needed and
//       can see why using it would cause problems

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "ipcData.h"

void   SetPipe(pipeData&       pd,    bool   suspended);
HANDLE BldPipe(const pipeData& pd,    DWORD  pid);
bool   SndPipe(const pipeData& pd,    HANDLE hPipe, DWORD flags, DWORD pid);
void   SyncUp (HANDLE          hSync, bool   slow);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool PipeRead(CHAR* pipeBuff)
{
/*	// default to full redirection using common storage, with no in-memory registry use

	gPipeData.version    = PIPEVERS;
	gPipeData.redirMisc  = true;
	gPipeData.redirMSI   = true;
	gPipeData.redirReg   = true;
	gPipeData.redirWFS   = true;
	gPipeData.memReg     = 0;
	gPipeData.hierarchy  = false;
	gPipeData.discovery  = false;
	gPipeData.drawIcon   = true;
	gPipeData.drawFrame  = true;
	gPipeData.flashDisc  = true;
	gPipeData.iconDisc   = true;
	gPipeData.suspended  = false;
	gPipeData.frameInner = RGB( 32, 32, 32);
	gPipeData.frameOuter = RGB(255, 32, 32);

	CHAR drv[MAXPATH], dir[MAXPATH];
	_splitpath(gadllPath, drv, dir, NULL, NULL);
	#if PIPEVERS != PIPEVERS2
	sprintf(gPipeData.regIni, "%s%s" APPNAMEA "_" DLLNAMEA ".ini", drv, dir);
	sprintf(gPipeData.regDat, "%s%s" DLLNAMEA "_registry.reg",     drv, dir);
	strcpy (gPipeData.wfsIni, gPipeData.regIni);
	strcpy (gPipeData.wfsDat, ".\\");
	#endif
	#if PIPEVERS == PIPEVERS2
	sprintf(gPipeData.paths+gPipeData.regIni, "%s%s" APPNAMEA "_" DLLNAMEA ".ini", drv, dir);
	sprintf(gPipeData.paths+gPipeData.regDat, "%s%s" DLLNAMEA "_registry.reg",     drv, dir);
	strcpy (gPipeData.paths+gPipeData.wfsIni, gPipeData.paths+gPipeData.regIni);
	strcpy (gPipeData.paths+gPipeData.wfsDat, ".\\");
	#endif

	memcpy(pipeBuff, &gPipeData, PIPESIZE);
*/
#if PIPEVERS < PIPEVERS3
	LOGMIS("***** Calling pipe (create or wait, transact, close)", (LPCSTR)NULL, false);
	DWORD   nRead;
	CHAR    pipemsg [PIPESIZE] = "feed me";
	bool    child = CallNamedPipeA(PIPENAMEA, pipemsg, PIPESIZE, pipeBuff, PIPESIZE, &nRead, NMPWAIT_USE_DEFAULT_WAIT) == TRUE;
#else
	LOGMIS("***** Retrieving shared memory \"pipe\" data", (LPCSTR)NULL, false);
	utl::mfile pipe;
	CHAR    name[32];
	DWORD   mpid  = GetCurrentProcessId();
	sprintf(name,   PIPENAMEA "%lu",    mpid);
	bool    child = pipe.open(name, true, false) && pipe.length() > 4 && pipe.read(pipeBuff, PIPESIZE);
	pipe.close();
#endif

/*	if( !child )
	{
//		Uncomment this if the launcher is tweaked for a system-wide injection test.
//		This will just modify any top-level window to show that the injection works
//		and that child processes are also hooked.

		if( systemWide )
		{
			pipeData* pPipeData   = (pipeData*)pipeBuff;
			pPipeData->version    = PIPEVERS;
			pPipeData->redirMisc  = true;
			pPipeData->redirMSI   = false;
			pPipeData->redirReg   = false;
			pPipeData->redirWFS   = false;
			pPipeData->memReg     = 0;
			pPipeData->hierarchy  = false;
			pPipeData->discovery  = false;
			pPipeData->drawIcon   = true;
			pPipeData->drawFrame  = true;
			pPipeData->flashDisc  = false;
			pPipeData->iconDisc   = false;
			pPipeData->suspended  = false;
			pPipeData->frameInner = RGB(  0,  0,  0);
			pPipeData->frameOuter = RGB(255, 32, 32);
			#if PIPEVERS != PIPEVERS2
			strcpy(pPipeData->regIni, "");
			strcpy(pPipeData->regDat, "");
			strcpy(pPipeData->wfsIni, "");
			strcpy(pPipeData->wfsDat, "");
			#endif
			#if PIPEVERS == PIPEVERS2
			strcpy(pPipeData->paths+pPipeData->regIni, "");
			strcpy(pPipeData->paths+pPipeData->regDat, "");
			strcpy(pPipeData->paths+pPipeData->wfsIni, "");
			strcpy(pPipeData->paths+pPipeData->wfsDat, "");
			#endif
		}
	}*/

	#ifdef _LOGMISC
	if(  child ) LOGMIS("Successfully read from the pipe", (LPCSTR)NULL, true);
	if( !child ) LOGMIS("Failed to read from the pipe",    (LPCSTR)NULL, true);
	#endif

	if( !child ) PipeClose();

	return child;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void PipeClose()
{
#if PIPEVERS < PIPEVERS3
#else
	CHAR    name[32];
	DWORD   mpid  = GetCurrentProcessId();
	sprintf(name,   DLLNAMEA "Data%lu", mpid);
	HANDLE  hData = OpenEventA(EVENT_MODIFY_STATE, FALSE, name);

	if( hData )
	{
		SetEvent(hData);
		ext::CloseHandle(hData);
	}
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetPipe(DWORD flags, DWORD pid, HANDLE hThread)
{
	pipeData pd;
	bool         suspend = (flags & CREATE_SUSPENDED) == CREATE_SUSPENDED;
	SetPipe (pd, suspend);

	HANDLE   hSync = NULL;
	HANDLE   hPipe = BldPipe(pd, pid);
	bool     bPipe = hPipe && hPipe != INVALID_HANDLE_VALUE;
	bool     bSync = false;

#if PIPEVERS >= PIPEVERS3
	HANDLE   hData = NULL;
	bool     bData = false;

	if( bPipe )
	{
		CHAR    name[32];
		sprintf(name, DLLNAMEA "Data%lu", pid);
		hData = CreateEventA(NULL, TRUE, FALSE, name);
		bData = hData && hData != INVALID_HANDLE_VALUE;
	}
#endif

	if( bPipe && suspend )
	{
		CHAR    name[32];
		sprintf(name, DLLNAMEA "Sync%lu", pid);
		hSync = CreateEventA(NULL, TRUE, FALSE, name);
		bSync = hSync && hSync != INVALID_HANDLE_VALUE;

		#ifdef _LOGMISC
		if(  bSync ) LOGMIS("SetPipe: Successfully created the suspend sync event", name, true);
		if( !bSync ) LOGMIS("SetPipe: Failed to create the suspend sync event",     name, true);
		#endif
	}

	ResumeThread(hThread);

	if( bPipe )
	{
		SndPipe(pd, hPipe, flags, pid);

#if PIPEVERS >= PIPEVERS3
		if( bData )
			SyncUp(hData, false);
#endif
		ext::CloseHandle(hPipe);

		if( bSync )
			SyncUp(hSync, true);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetPipe(pipeData& pd, bool suspended)
{
	pd           = gPipeData;
	pd.suspended = suspended;

	#if PIPEVERS >  PIPEVERS2
	pd.launchApp = true;
	#endif

	#if PIPEVERS != PIPEVERS2 && PIPEVERS != PIPEVERS5
	strcpy(pd.regIni, gregprf1A);
	strcpy(pd.regDat, gportregA);
	strcpy(pd.wfsIni, gwfsprf1A);
	strcpy(pd.wfsDat, gportwfsA);
	#endif

	#if PIPEVERS == PIPEVERS5
	wcscpy(pd.regIni, gregprf1W);
	wcscpy(pd.regDat, gportregW);
	wcscpy(pd.wfsIni, gwfsprf1W);
	wcscpy(pd.wfsDat, gportwfsW);
	wcscpy(pd.launch, gwexePath);
	#endif

	#if PIPEVERS == PIPEVERS2
	pd.regIni = 0;
	pd.regDat = pd.regIni + strlen(gregprf1A) + 1;
	pd.wfsIni = pd.regDat + strlen(gportregA) + 1;
	pd.wfsDat = pd.wfsIni + strlen(gwfsprf1A) + 1;
	pd.pthEnd = pd.wfsDat + strlen(gportwfsA) + 1;

	strcpy(pd.paths+pd.regIni, gregprf1A);
	strcpy(pd.paths+pd.regDat, gportregA);
	strcpy(pd.paths+pd.wfsIni, gwfsprf1A);
	strcpy(pd.paths+pd.wfsDat, gportwfsA);

//	*(pd.paths+pd.regDat-1) = '\0';
//	*(pd.paths+pd.wfsIni-1) = '\0';
//	*(pd.paths+pd.wfsDat-1) = '\0';
//	*(pd.paths+pd.pthEnd-1) = '\0';
	#endif
}

#if PIPEVERS < PIPEVERS3
// ----------------------------------------------------------------------------
//HANDLE PipeInit(bool samee, pipeData* pipemsg, DWORD pid)
HANDLE BldPipe(const pipeData& pd, DWORD pid)
{
	HANDLE hPipe = NULL;

//	if( samee )
//	{
//		LOGMIS("PipeInit: Not creating pipe since starting same exe", (LPCSTR)NULL, true);
//	}
//	else
//	{
		hPipe = CreateNamedPipeA(PIPENAMEA, PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 4, PIPESIZE, PIPESIZE, 1000, NULL);

		if( hPipe != INVALID_HANDLE_VALUE )
		{
//			LOGMIS("PipeInit: Successfully created the pipe", (LPCSTR)NULL, true);
			LOGMIS("BldPipe: Successfully created the pipe", (LPCSTR)NULL, true);
		}
		else
		{
//			LOGMIS("PipeInit: Failed to create the pipe", (LPCSTR)NULL, true);
			LOGMIS("BldPipe: Failed to create the pipe", (LPCSTR)NULL, true);
			hPipe = NULL;
		}
//	}

	return hPipe;
}

// ----------------------------------------------------------------------------
//bool SndPipe(HANDLE hPipe, DWORD flags, DWORD pid, HANDLE& hSync)
bool SndPipe(const pipeData& pd, HANDLE hPipe, DWORD flags, DWORD pid)
{
	#ifdef _LOGMISC
	{
		char nbr[16];
		itoa(pid, nbr, 10);
		LOGMIS("SndPipe: Successfully started the process - connecting to the pipe", nbr, true);
	}
	#endif

	bool okay = ConnectNamedPipe(hPipe, NULL) ? true : (GetLastError() == ERROR_PIPE_CONNECTED);

	if( okay )
	{
		LOGMIS("SndPipe: Successful connection was made to the pipe", (LPCSTR)NULL, true);

		DWORD nRead, nWrit;
		CHAR  pipemsg[PIPESIZE];
//		bool  suspend = (flags & CREATE_SUSPENDED) == CREATE_SUSPENDED;

/*		if( suspend )
		{
			CHAR    name[128];
			sprintf(name, DLLNAMEA "Sync%lu", pid);
			hSync = CreateEventA(NULL, TRUE, FALSE, name);

			#ifdef _LOGMISC
			if(  hSync ) LOGMIS("SndPipe: Successfully created the suspend sync event", name, true);
			if( !hSync ) LOGMIS("SndPipe: Failed to create the suspend sync event",     name, true);
			#endif
		}*/

		ReadFile(hPipe, pipemsg, PIPESIZE, &nRead, NULL);
//		SetPipe((pipeData*)pipemsg, suspend);

//		okay = WriteFile(hPipe, pipemsg, PIPESIZE, &nWrit, NULL) == TRUE;
		okay = WriteFile(hPipe, (LPCVOID)&pd, PIPESIZE, &nWrit, NULL) == TRUE;

		#ifdef _LOGMISC
		if(  okay ) LOGMIS("SndPipe: Successfully wrote to the pipe", (LPCSTR)NULL, true);
		if( !okay ) LOGMIS("SndPipe: Failed to write to the pipe",    (LPCSTR)NULL, true);
		#endif

		FlushFileBuffers(hPipe);
		DisconnectNamedPipe(hPipe);
	}
	#ifdef _LOGMISC
	else
	{
		LOGMIS("SndPipe: Failed to get a connection to the pipe", (LPCSTR)NULL, true);
	}
	#endif

	return okay;
}

#else // PIPEVERS >= PIPEVERS3

// ----------------------------------------------------------------------------
//HANDLE PipeInit(bool samee, pipeData* pipemsg, DWORD pid)
HANDLE BldPipe(const pipeData& pd, DWORD pid)
{
	HANDLE hMap = NULL;

//	if( samee )
//	{
//		LOGMIS("PipeInit: Not creating pipe since starting same exe", (LPCSTR)NULL, true);
//	}
//	else
//	{
		CHAR    name[32];
		sprintf(name, PIPENAMEA "%lu", pid);

		hMap = ext::CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE | SEC_COMMIT, 0, PIPESIZE+sizeof(int), name);

		if( hMap )
		{
//			LOGMIS("PipeInit: Successfully created the pipe", (LPCSTR)NULL, true);
			LOGMIS("BldPipe: Successfully created the pipe", (LPCSTR)NULL, true);

			BYTE* pData = (BYTE*)ext::MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

			if( pData )
			{
				*(int*)pData = PIPESIZE;
				memcpy(pData+sizeof(int), &pd, PIPESIZE);
				ext::UnmapViewOfFile(pData);

//				LOGMIS("PipeInit: Successfully stuffed the pipe", (LPCSTR)NULL, true);
				LOGMIS("BldPipe: Successfully stuffed the pipe", (LPCSTR)NULL, true);
			}
			else
			{
//				LOGMIS("PipeInit: Failed to stuff the pipe", (LPCSTR)NULL, true);
				LOGMIS("BldPipe: Failed to stuff the pipe", (LPCSTR)NULL, true);
			}
		}
		else
		{
//			LOGMIS("PipeInit: Failed to create the pipe", (LPCSTR)NULL, true);
			LOGMIS("BldPipe: Failed to create the pipe", (LPCSTR)NULL, true);
		}
//	}

	return hMap;
}

// ----------------------------------------------------------------------------
bool SndPipe(const pipeData& pd, HANDLE hPipe, DWORD flags, DWORD pid)
{
	return true;
}

#endif // PIPEVERS < PIPEVERS3

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SyncUp(HANDLE hSync, bool slow)
{
	if( hSync )
	{
		LOGMIS("***** SyncUp: Waiting for the sync event to be signaled", (LPCSTR)NULL, false);
		WaitForSingleObject(hSync, 30000);
/*
//		Wait for process to die or sync-event is fired or we time out

		HANDLE hSync[] = { hProc, hData };

		WaitForMultipleObjects(SIZEOF(hSync), hSync, FALSE, 30000);
*/
		ext::CloseHandle(hSync);

		if( slow )
			Sleep(250); // give someone else a chance to catch up
	}
}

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
#include "app.h"
#include "settings.h"
#include "apiHooks.h"
#include "system.h"

//#define _JPEBUILD  0x00050200 // MCH runtime with Ansi paths "pipe" data
//#define _JPEBUILD  0x00050201 // MCH runtime with Unicode paths "pipe" data
  #define _JPEBUILD  0x00060000 // non-MCH runtime with Unicode paths "pipe" data

//#define _USEDETOURS
  #define _USEJPENJCT // default - use the exported functions from the jauntePE lib
//#define _USEJPEMCH
//#define _USEOWNINJECT
//#define _USEMADCHOOK
//#define _USEHOOKDLL
//#define _USEMCHPTRS // use the MadCodeHook function pointers set via LoadLibrary

#ifdef  _USEJPENJCT
//#define _USEMADCHOOK
#define _USEHOOKDLL
#endif

#ifdef  _USEJPEMCH
#define _USEMADCHOOK
#define _USEHOOKDLL
#endif

/*
#ifdef _USEDETOURS
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <detours.h>

// ----------------------------------------------------------------------------
tstring apiHooks::GetHookLib() { return _T(""); }

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int apiHooks::CreateProcessWithDLL(ctstring& appName, LPCTSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi, LPCTSTR dllPath, CPROC RealCreateProcess)
{
	return DetourCreateProcessWithDll(appName, cmdLine, proc_sa, thrd_sa, useHandles,
									  flags, env, currDir, si, pi, dllPath,
									  RealCreateProcess) ? 0 : 1;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static BOOL CALLBACK InsertBywayCB(PVOID pContext,                 PCHAR pFile, PCHAR* pOutFile);
static BOOL CALLBACK ListBywayCB  (PVOID pContext,                 PCHAR pFile, PCHAR* pOutFile);
static BOOL CALLBACK ListFileCB   (PVOID pContext, PCHAR origFile, PCHAR pFile, PCHAR* pOutFile);

static TCHAR    gDLLFile[MAX_PATH];
static TCHAR    gDLLPath[MAX_PATH];
static tstrings oldModules;
static tstrings newModules;

// ----------------------------------------------------------------------------
int apiHooks::BuildExecutableWithDLL(LPCTSTR appPath, bool forceBuild, LPCTSTR dllFile)
{
	bool           okay    = true;
	HANDLE         hOld    = INVALID_HANDLE_VALUE;
	HANDLE         hNew    = INVALID_HANDLE_VALUE;
	PDETOUR_BINARY pBinary = NULL;
	int            ret     = 0;

	lstrcpy(gDLLFile, _T(""));
	lstrcat(gDLLFile, dllFile);

	TCHAR drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];
	_tsplitpath(appPath, drv, dir, fnm, ext);

	tstring orig = appPath;
	tstring newf = tstring(drv) + dir + fnm + _T("_portatmp") + ext;
	tstring oldf = tstring(drv) + dir + fnm + _T("_portable") + ext;

	oldModules.clear();
	newModules.clear();

	hOld = CreateFile(orig.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
					  FILE_ATTRIBUTE_NORMAL, NULL);

	if( hOld == INVALID_HANDLE_VALUE )
	{
		ret  =  1;
		okay =  false;
	}

	if( okay )
	{
		hNew = CreateFile(newf.c_str(), GENERIC_WRITE | GENERIC_READ, 0, NULL, CREATE_ALWAYS,
						  FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);

		if( hNew == INVALID_HANDLE_VALUE )
		{
			ret  =  2;
			okay =  false;
		}
	}

	if( okay && !(pBinary = DetourBinaryOpen(hOld)) )
	{
		ret  = 3;
		okay = false;
	}

	if( hOld != INVALID_HANDLE_VALUE )
	{
		CloseHandle(hOld);
		hOld  = INVALID_HANDLE_VALUE;
	}

	if( okay )
	{
		DetourBinaryResetImports(pBinary);

		if( !forceBuild )
		{
			// get a list of modules

			if( !DetourBinaryEditImports(pBinary, &oldModules, ListBywayCB, ListFileCB, NULL, NULL) )
			{
				ret  = 4;
				okay = false;
			}
		}
	}

	if( okay )
	{
		// add in our own

		bool insertDLL = false;

		if( !DetourBinaryEditImports(pBinary, &insertDLL, InsertBywayCB, NULL, NULL, NULL) )
		{
			ret  = 5;
			okay = false;
		}
	}

	if( okay && !forceBuild )
	{
		// get another list of modules

		if( !DetourBinaryEditImports(pBinary, &newModules, ListBywayCB, ListFileCB, NULL, NULL) )
		{
			ret  = 6;
			okay = false;
		}
	}

	if( okay && !forceBuild )
	{
		// compare both lists to see if it's the same as before but with ours added in

		if( oldModules.size() == 0 || (oldModules.size() != newModules.size()-1) )
		{
			if( oldModules.size() == 0 )
				ret = 7;
			else
				ret = 8;

			okay = false;
		}
		else
		{
			for( tstringIt o = oldModules.begin(); o != oldModules.end(); ++o )
			{
				bool fnd = false;

				for( tstringIt n = newModules.begin(); n != newModules.end(); ++n )
				{
					tstring oldm = *o;
					tstring newm = *n;

					if( *o == *n )
					{
						fnd = true;
						break;
					}
				}

				if( !fnd )
				{
					ret  = 9;
					okay = false;
					break;
				}
			}
		}
	}

	if( okay && !DetourBinaryWrite(pBinary, hNew) )
	{
		ret  = 10;
		okay = false;
	}

	if( pBinary )
	{
		DetourBinaryClose(pBinary);
		pBinary = NULL;
	}


	if( hNew != INVALID_HANDLE_VALUE )
	{
		CloseHandle(hNew);
		hNew  = INVALID_HANDLE_VALUE;
	}

	if( okay )
	{
		TCHAR newt[MAX_PATH];
		lstrcpy(newt, newf.c_str());

		if( !DetourBinaryBind(newt, _T("."), _T(".")) )
		{
			ret  = 11;
			okay = false;
		}
	}

	if( okay )
	{
		if( !DeleteFile(oldf.c_str()) )
		{
			DWORD dwError = GetLastError();

			if( dwError != ERROR_FILE_NOT_FOUND )
			{
				ret  = 12;
				okay = false;
			}
		}
	}

	if( okay )
	{
		if( !MoveFile(newf.c_str(), oldf.c_str()) )
		{
			ret  = 13;
			okay = false;
		}
	}
	else
		DeleteFile(newf.c_str());

	return ret;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK InsertBywayCB(PVOID pContext, PCHAR pFile, PCHAR* pOutFile)
{
	bool* insertDLL = (bool*)pContext;

	if( !pFile && !*insertDLL ) // insert new byway
	{
		*insertDLL = true;
		*pOutFile  = gDLLFile;
	}

	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK ListBywayCB(PVOID pContext, PCHAR pFile, PCHAR* pOutFile)
{
	*pOutFile = pFile;
	tstrings* modules = (tstrings*)pContext;
	if( pFile ) modules->push_back(pFile);

	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK ListFileCB(PVOID pContext, PCHAR origFile, PCHAR pFile, PCHAR* pOutFile)
{
	*pOutFile = pFile;
	tstrings* modules = (tstrings*)pContext;
	if( pFile ) modules->push_back(pFile);

	return TRUE;
}

#endif // _USEDETOURS
*/

//#ifdef _USEMADCHOOK
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _USEHOOKDLL
	#ifdef _USEJPEMCH
		#include <jpeMCH.h>
		#pragma comment(lib, "jpeMCH")
	#else
		#ifdef _USEJPENJCT
		#else
			#include <madCHookDLL.h>
			#pragma comment(lib, "madCHookDLL")
		#endif
	#endif
#else
	#ifdef _USEOWNINJECT
	#else
		#include <madCHook.h>
		#pragma comment(lib, "madCHook")
		#pragma comment(lib, "oleaut32") // only needed for static library
	#endif
#endif

//#pragma comment(linker, "/DELAYLOAD:madCHook.dll") // delay loading causes
													 // SystemWideHook uninject
													 // of madCHook dll to kill the app

#ifdef _USEHOOKDLL
	#ifdef _USEJPEMCH
		#define INJECTPROC "JPEInjectDLLs"   GPASUFFIX
		#define UNJECTPROC "JPEUninjectDLLs" GPASUFFIX
		typedef int  (__stdcall *INJECTLIB)(LPCTSTR dllPath,  HANDLE  hProcess, HANDLE hThread, bool check);
		typedef int  (__stdcall *UNJECTLIB)(HANDLE  hProcess, LPCTSTR libPath);
	#else
		#ifdef _USEJPENJCT
			#define INJECTPROC  "JPEInject"
			#define INJECTPROC2 "JPEInject@8"
			#define UNJECTPROC  "JPEUnject"
			#define UNJECTPROC2 "JPEUnject@4"
			#if _JPEBUILD == 0x00060000
			typedef int  (__stdcall *INJECTLIB)(HANDLE hProcess, HANDLE hThread);
			#else
			typedef int  (__stdcall *INJECTLIB)(HANDLE hProcess);
			#endif
			typedef int  (__stdcall *UNJECTLIB)(HANDLE hProcess);
		#else
			#define INJECTPROC "InjectLibrary"   GPASUFFIX
			#define UNJECTPROC "UninjectLibrary" GPASUFFIX
			typedef BOOL (__stdcall *INJECTLIB)(HANDLE hProcess, LPCTSTR libPath, DWORD timeOut);
			typedef BOOL (__stdcall *UNJECTLIB)(HANDLE hProcess, LPCTSTR libPath, DWORD timeOut);
		#endif
	#endif
#endif

//static bool InjectMemoryLibrary(HANDLE hProcess, LPCTSTR libPath, DWORD timeOut=7000);
static int  InjectMemoryLibrary(LPCTSTR appName, DWORD pid, HANDLE hProcess, HANDLE hThread, LPCTSTR libPath, DWORD timeOut=7000);
static bool UnjectMemoryLibrary(LPCTSTR appName, HANDLE hProcess, LPCTSTR libPath, DWORD timeOut=7000);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring apiHooks::GetDriveDir(const tstrings& dllPaths)
{
/*
#ifdef MINBUILD
	tstring drvdir = system::PathDir(dllPaths[0]);
#else
	#ifdef _DEBUG
	tstring drvdir = settings::IniDir();
	#else
	tstring drvdir = settings::JPEDir();
	#endif
#endif
*/
	tstring drvdir = system::PathDir(dllPaths[0]);
	return  drvdir + _T("\\");
//	return  system::PathDir(dllPaths[0]);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _USEHOOKDLL
	#ifdef _USEJPEMCH
		tstring apiHooks::GetHookLib() { return _T("jpeMCH.dll");   }
	#else
		#ifdef _USEJPENJCT
			#if   defined(_WIN64)
			tstring apiHooks::GetHookLib() { return _T("jauntePE64.dll"); }
			#elif defined(_WIN32)
			tstring apiHooks::GetHookLib() { return _T("jauntePE32.dll"); }
			#else
			tstring apiHooks::GetHookLib() { return _T("jauntePE.dll"); }
			#endif
		#else
			tstring apiHooks::GetHookLib() { return _T("madCHook.dll"); }
		#endif
	#endif
#else
	tstring apiHooks::GetHookLib() { return _T(""); }
#endif

/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void apiHooks::SystemWideHook(bool tempIt)
{
	DWORD     flags      = ALL_SESSIONS | SYSTEM_PROCESSES;
	bool      hook       = GetModuleHandle(DLLFILE) == NULL;
	tstring   madDLLto   = settings::GetFullPath(_T(".\\") MCHFILE);
	tstring   apiDLLto   = settings::GetFullPath(_T(".\\") DLLFILE);
	HMODULE   hModDLL    = LoadLibrary(MCHFILE);
	INJECTLIB pInjectLib = hModDLL ? (INJECTLIB)GetProcAddress(hModDLL, "InjectLibrary"   GPASUFFIX) : NULL;
	UNJECTLIB pUnjectLib = hModDLL ? (UNJECTLIB)GetProcAddress(hModDLL, "UninjectLibrary" GPASUFFIX) : NULL;

	if( !hModDLL || !pInjectLib  || !pUnjectLib )
	{
		if( hModDLL ) FreeLibrary(hModDLL);
		return;
	}

	if( tempIt )
	{
		TCHAR   tempDir[MAX_PATH];
		tstring madDLLfr, apiDLLfr;
		GetTempPath(SIZEOF(tempDir), tempDir);

		madDLLfr = madDLLto;
		apiDLLfr = apiDLLto;
		madDLLto = tstring(tempDir) + MCHFILE;
		apiDLLto = tstring(tempDir) + DLLFILE;

		if( hook )
		{
			CopyFile(madDLLfr.c_str(), madDLLto.c_str(), FALSE);
			CopyFile(apiDLLfr.c_str(), apiDLLto.c_str(), FALSE);
		}
	}

	if( hook )
	{
		pInjectLib(flags, madDLLto.c_str(), 0);
		pInjectLib(flags, apiDLLto.c_str(), 0);
	}
	else
	{
		pUnjectLib(flags, apiDLLto.c_str(), 0);
		pUnjectLib(flags, madDLLto.c_str(), 0);

		if( tempIt )
		{
			while( system::PathExists(apiDLLto) )
			{
				DeleteFile(apiDLLto.c_str());
				Sleep(100);
			}

			while( system::PathExists(madDLLto) )
			{
				DeleteFile(madDLLto.c_str());
				Sleep(100);
			}
		}
		else
			Sleep(100);
	}

	FreeLibrary(hModDLL);

	Sleep(100);
	BroadcastSystemMessage(BSF_IGNORECURRENTTASK | BSF_FORCEIFHUNG, NULL, WM_NCPAINT, 1, 0);
	Sleep(100);
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int apiHooks::CreateProcessWithDLL(LPCTSTR appName, LPCTSTR cmdLine,
	SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles,
	DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi,
	CPROC RealCreateProcess, bool noPlugins, ctstrings& dllPaths, ctstring& runtimePaths,
	BYTE injector)
{
#ifdef _TIMELAUNCH
	DWORD begTime = app::TimeFuncTime();
#endif

	if( !env )
	{
		const   TCHAR DELIM = _T(';');
		tstring opath;

		if( !opath.size() )
		{
			int    size  = GetEnvironmentVariable(_T("Path"), NULL, 0) + 1;
			TCHAR* paths = new TCHAR[size+2];
			GetEnvironmentVariable(_T("Path"), paths, size);
			opath        = paths;
			delete [] paths;
		}

		tstring npath = opath;

		if( runtimePaths.size() )
		{
			size_t  begc = 0, endc, size = runtimePaths.size();
			while( (endc = runtimePaths.find(DELIM, begc)) != tstring::npos )
			{
				tstring runtimePath = runtimePaths.substr(begc, endc-begc);
				tstring fullrtPaths = settings::GetFullPath(runtimePath);
				npath = fullrtPaths + DELIM + npath;
				begc  = endc + 1;
			}
			if( begc < size )
			{
				tstring runtimePath = runtimePaths.substr(begc, size-begc);
				tstring fullrtPaths = settings::GetFullPath(runtimePath);
				npath = fullrtPaths + DELIM + npath;
			}
		}

//		npath = GetDriveDir(dllPaths) + DELIM + npath;
		npath = GetDriveDir(dllPaths) + npath;

//		system::MsgBox(false, npath, _T("CreateProcessWithDLL - New PATH"));

		SetEnvironmentVariable(_T("Path"), npath.c_str());

		#ifdef _DEBUG
		{
//			TCHAR*     msg = new TCHAR[npath.size()+1024];
//			_sntprintf(msg, SIZEOF(msg), _T("apiHooks::CreateProcessWithDLL: Path=\"%s\"\n"), npath.c_str());
//			OutputDebugString(msg);
//			MessageBox(0, msg, _T("JPEPortable Path Var Contents"), MB_OK);
//			delete []  msg;
			system::MsgBox(false, npath, _T("CreateProcessWithDLL - New PATH"));
		}
		#endif
	}

#ifdef _DEBUG
	if( currDir )
		system::MsgBox(false, tstring(currDir), _T("CreateProcessWithDLL - currDir"));
#endif

	int   ret    = 0;
	DWORD btype  = 0;
	bool  exe    = system::GetBinaryType(appName, btype);
	bool  wow16  = exe   && btype == SCS_WOW_BINARY;
	DWORD mflags = flags | (noPlugins ? 0 : CREATE_SUSPENDED) | (wow16 ? CREATE_SEPARATE_WOW_VDM : 0);
	CPROC cpFunc = RealCreateProcess  ? RealCreateProcess : CreateProcess;
	bool  okay   = cpFunc(appName, (LPTSTR)cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;

	if( okay )
	{
		if( noPlugins == false )
			ret = InjectProcessWithDLL(appName, pi->dwProcessId, pi->hProcess, pi->hThread, dllPaths, injector);
		if( ret ) TerminateProcess(pi->hProcess, 0);
	}
	else
	{
		ret = 1; // failed to create process
	}

#ifdef _TIMELAUNCH
	app::gLaunchedTime = app::TimeFuncTime();
	app::gLaunchTime   = app::gLaunchedTime - begTime;
#endif

	return ret;
}

// ----------------------------------------------------------------------------
int apiHooks::InjectProcessWithDLL(LPCTSTR appName, DWORD pid, HANDLE hProcess, HANDLE hThread, const tstrings& dllPaths, BYTE injector)
{
	int ret = 0;

#ifdef _USEHOOKDLL
//	tstring   hookPath   = injector == 0 ? GetDriveDir(dllPaths) + GetHookLib() : _T("");
//	HMODULE   hModDLL    = injector == 0 ? LoadLibrary(hookPath.c_str())        : NULL;
//	INJECTLIB pInjectLib = hModDLL       ? (INJECTLIB)GetProcAddress(hModDLL, INJECTPROC) : NULL;
	tstring   hookPath   = GetDriveDir(dllPaths) + GetHookLib();
	HMODULE   hModDLL    = LoadLibrary(hookPath.c_str());
	INJECTLIB pInjectLib = hModDLL ?  (INJECTLIB)GetProcAddress(hModDLL, INJECTPROC) : NULL;

#if _JPEBUILD == 0x00060000
	if( hModDLL && !pInjectLib )
		pInjectLib = (INJECTLIB)GetProcAddress(hModDLL, INJECTPROC2);
#endif

//	if( injector == 0 && (!hModDLL || !pInjectLib) )
	if( !hModDLL || !pInjectLib )
	{
		if( hModDLL )
			FreeLibrary(hModDLL);

		app::errPath = hookPath;
		return 4; // can't locate the library
	}
#endif

//	if( type == SCS_WOW_BINARY )
//	{
//		TCHAR dir[MAX_PATH];
//		GetTempPath(SIZEOF(dir), dir);
//		hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, dwProcessId);
//		if( hProc ) hProcess = hProc;
//	}

//	#ifdef _USEHOOKDLL
//		#ifdef _USEJPEMCH
//	if( 0 )
//		#else
//			#ifdef _USEMCHPTRS
//	if( 0 )
//			#else
//				#ifdef _USEJPENJCT
//	if( pInjectLib(hProcess) )
//				#else
//	if( pInjectLib((DWORD)hProcess, hookPath.c_str(), 0) == 0 )
//				#endif
//			#endif
//		#endif
//	{
//		ret = 5; // can't inject library into process
//	}
//	else
//	#endif
//	{
//		for( size_t d = 0; d < dllPaths.size(); d++ )
//		{
//			#ifdef _USEJPENJCT
//			#else
//				#ifdef _USEHOOKDLL
//					#ifdef _USEJPEMCH
//			if( pInjectLib(dllPaths[d].c_str(), hProcess, hThread, false) )
//					#else
//			if( pInjectLib((DWORD)hProcess, dllPaths[d].c_str(), 0) == 0 )
//					#endif
//				#else
//					#ifdef _USEOWNINJECT
//			if( !InjectMemoryLibrary(appName, hProcess, dllPaths[d].c_str()) )
//					#else
//			if( !InjectLibrary(hProcess, dllPaths[d].c_str(), 0) )
//					#endif
//				#endif
//			{
//				ret = 3; // can't inject library into process
//				break;
//			}
//			#endif
//		}
//	}

	for( size_t d = 0; d < dllPaths.size(); d++ )
	{
//		if( injector == 0 )
		{
			#ifdef _USEJPENJCT
			#if _JPEBUILD == 0x00060000
			if( pInjectLib(hProcess, hThread) )
			#else
			if( pInjectLib(hProcess) )
			#endif
				ret = 5; // can't inject library into process
			break;
			#endif
		}
//		else
//		if( injector == 1 )
//		{
//			#ifdef _USEOWNINJECT
//			if( !(ret = InjectMemoryLibrary(appName, pid, hProcess, hThread, dllPaths[d].c_str())) )
//			{
////				ret = 3; // can't inject library into process
//				break;
//			}
//			#endif
//		}
	}

#ifdef _USEHOOKDLL
	if( hModDLL ) FreeLibrary(hModDLL);
#endif

	return ret;
}
/*
// ----------------------------------------------------------------------------
int apiHooks::InjectProcessWithDLL(LPCTSTR appName, DWORD pid, HANDLE hProcess, HANDLE hThread, const tstrings& dllPaths, BYTE injector)
{
	LPCTSTR dllPath = dllPaths.front().c_str();

//	asmLoadLibrary_start();

#if   defined(_M_IX86)
	BYTE asmLoadLibrary[] =
	{
		0x68, 0xef, 0xbe, 0xad, 0xde, // push      0xDEADBEEF (replaced with current IP)
		0x9c,                         // pushfd
		0x60,                         // pushad
		0x68, 0xef, 0xbe, 0xad, 0xde, // push      0xDEADBEEF (replaced with dllPath)
		0xb8, 0xef, 0xbe, 0xad, 0xde, // mov  eax, 0xDEADBEEF (replaced with LoadLibraryW addr)
		0xff, 0xd0,                   // call eax
		0x61,                         // popad
		0x9d,                         // popfd
		0xc3                          // ret
	};
#elif defined(_M_AMD64)
//	BYTE asmLoadLibrary[] =
//	{
//		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
//		0x48, 0x50,                                                 // push rax
//		0x9c,                                                       // pushfd
//		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
//		0x48, 0x50,                                                 // push rax
//		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
//		0x48, 0xff, 0xd0,                                           // call rax
//		0x9d,                                                       // popfd
//		0xc3                                                        // ret
//	};
	BYTE asmLoadLibrary[] =
	{
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0x50,                                                 // push rax
		0x9c,                                                       // pushfd
		0x48, 0x51,                                                 // push rcx
		0x48, 0x83, 0xec, 0x20,                                     // sub  rsp, 32
		0x48, 0xb9, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rcx, 0xDEADBEEFDEADBEEF
		0x48, 0xb8, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, // mov  rax, 0xDEADBEEFDEADBEEF
		0x48, 0xff, 0xd0,                                           // call rax
		0x48, 0x83, 0xc4, 0x20,                                     // add  rsp, 32
		0x48, 0x59,                                                 // pop  rcx
		0x9d,                                                       // popfd
		0xc3                                                        // ret
	};
#endif

	bool    okay = true;

	CONTEXT context;
//	DWORD   codeLength     = gasmEnd - gasmStart;
	DWORD   codeLength     = SIZEOF(asmLoadLibrary);
	FARPROC loadLibraryW   = 0;
	PVOID   pLibraryString = NULL;
	PVOID   pCodeCave      = NULL;
#if   defined(_M_IX86)
	DWORD   currentEIP     = 0;
#elif defined(_M_AMD64)
	DWORD64 currentRIP     = 0;
#endif
//	DWORD   oldProtect     = 0;

//	if( codeLength > 100 ) okay = false;

//	LOGHOOKS("InjectDLLIntoProcess2W entry", false);
//	LOGHOOKS(dllPath, true);

//	NtHookEngine::LogDisasm(asmLoadLibrary, codeLength);

	if( okay )
	{
		loadLibraryW = GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryW");
		okay         = loadLibraryW != NULL;

//		#ifdef _LOGHOOKS
//		LPCSTR msg = okay ? "LoadLibraryW address fetch succeeded" : "LoadLibraryW address fetch failed";
//		LOGANY(msg,  true);
//		#endif
	}

	if( okay )
	{
		pLibraryString = VirtualAllocEx(hProcess, NULL, (size_t)(wcslen(dllPath)+1)*sizeof(wchar_t), MEM_COMMIT, PAGE_READWRITE);
		okay           = pLibraryString != NULL;

//		#ifdef _LOGHOOKS
//		LPCSTR msg = okay ? "VirtualAllocEx call for dll path succeeded" : "VirtualAllocEx call for dll path failed";
//		LOGANY(msg,  true);
//		#endif
	}

	if( okay )
	{
		pCodeCave = VirtualAllocEx(hProcess, NULL, (size_t)codeLength, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
		okay      = pCodeCave != NULL;

//		#ifdef _LOGHOOKS
//		LPCSTR msg = okay ? "VirtualAllocEx call for code cave succeeded" : "VirtualAllocEx call for code cave failed";
//		LOGANY(msg,  true);
//		#endif
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;

		okay = GetThreadContext(hThread, &context) == TRUE;

//		#ifdef _LOGHOOKS
//		LPCSTR msg = okay ? "GetThreadContext call succeeded" : "GetThreadContext call failed";
//		LOGANY(msg,  true);
//		#endif

		if( okay )
		{
#if   defined(_M_IX86)
			currentEIP = context.Eip;
#elif defined(_M_AMD64)
			currentRIP = context.Rip;
#endif
//			oldProtect = 0;
		}
	}

//	if( okay )
//	{
//		if( !VirtualProtect((LPVOID)gasmStart, (size_t)codeLength, PAGE_EXECUTE_READWRITE, &oldProtect) ) okay = false;
//	}

	if( okay )
	{
//		memcpy((void*)(gasmStart +  1), &currentEIP,     4);
//		memcpy((void*)(gasmStart +  8), &pLibraryString, 4);
//		memcpy((void*)(gasmStart + 13), &loadLibraryW,   4);
#if   defined(_M_IX86)
		memcpy((void*)(asmLoadLibrary +  1), &currentEIP,     4);
		memcpy((void*)(asmLoadLibrary +  8), &pLibraryString, 4);
		memcpy((void*)(asmLoadLibrary + 13), &loadLibraryW,   4);
#elif defined(_M_AMD64)
		memcpy((void*)(asmLoadLibrary +  2), &currentRIP,     8);
		memcpy((void*)(asmLoadLibrary + 21), &pLibraryString, 8);
		memcpy((void*)(asmLoadLibrary + 31), &loadLibraryW,   8);
#endif
//		NtHookEngine::LogDisasm(asmLoadLibrary, codeLength);
	}

//	if( okay )
//	{
//		if( !VirtualProtect((LPVOID)gasmStart, (size_t)codeLength, oldProtect, &oldProtect) ) okay = false;
//	}

	if( okay )
	{
		okay = WriteProcessMemory(hProcess, pLibraryString, (LPCVOID)dllPath, wcslen(dllPath)*sizeof(wchar_t), NULL) == TRUE;

//		#ifdef _LOGHOOKS
//		LPCSTR msg = okay ? "WriteProcessMemory call for dll path succeeded" : "WriteProcessMemory call for dll path failed";
//		LOGANY(msg,  true);
//		#endif
	}

	if( okay )
	{
//		okay = WriteProcessMemory(hProcess, pCodeCave, (LPCVOID)gasmStart, (size_t)codeLength, NULL) == TRUE;
		okay = WriteProcessMemory(hProcess, pCodeCave, (LPCVOID)asmLoadLibrary, (size_t)codeLength, NULL) == TRUE;

//		#ifdef _LOGHOOKS
//		LPCSTR msg = okay ? "WriteProcessMemory call for code cave succeeded" : "WriteProcessMemory call for code cave failed";
//		LOGANY(msg,  true);
//		#endif
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;
#if   defined(_M_IX86)
		context.Eip          = PtrToUlong(pCodeCave);
#elif defined(_M_AMD64)
		context.Rip          = (DWORD64)pCodeCave;
#endif
		okay = SetThreadContext(hThread, &context) == TRUE;

//		#ifdef _LOGHOOKS
//		LPCSTR msg = okay ? "SetThreadContext call succeeded" : "SetThreadContext call failed";
//		LOGANY(msg,  true);
//		#endif
	}

//	LOGHOOKS("InjectDLLIntoProcess2W exit", false);

	return okay ? 0 : 1;
}*/
/*
// ----------------------------------------------------------------------------
int apiHooks::UnjectProcess(LPCTSTR appName, HANDLE hProcess, const tstrings& dllPaths)
{
	int ret = 0;

#ifdef _USEHOOKDLL
	tstring   hookPath   = GetDriveDir(dllPaths) + GetHookLib();
	HMODULE   hModDLL    = LoadLibrary(hookPath.c_str());
	UNJECTLIB pUnjectLib = hModDLL ? (UNJECTLIB)GetProcAddress(hModDLL, UNJECTPROC) : NULL;

	if( !hModDLL || !pUnjectLib )
	{
		if( hModDLL ) FreeLibrary(hModDLL);
		app::errPath = hookPath;
		return 4;
	}
#endif

	#ifdef _USEHOOKDLL
	#ifdef _USEJPEMCH
	if( 0 )
	#else
	#ifdef _USEMCHPTRS
	if( 0 )
	#else
	#ifdef _USEJPENJCT
	if( pUnjectLib(hProcess) )
	#else
	if( pUnjectLib((DWORD)hProcess, hookPath.c_str(), 0) == 0 )
	#endif
	#endif
	#endif
	{
		ret = 5; // can't inject library into process
	}
	else
	#endif
	{
		#ifndef _USEJPENJCT
		for( size_t d = 0; d < dllPaths.size(); d++ )
		{
			#ifdef _USEHOOKDLL
			#ifdef _USEJPEMCH
			if( pUnjectLib(dllPaths[d].c_str(), hProcess, hThread, false) )
			#else
			if( pUnjectLib((DWORD)hProcess, dllPaths[d].c_str(), 0) == 0 )
			#endif
			#else
			#ifdef _USEOWNINJECT
//			if( !UnjectMemoryLibrary(hProcess, dllPaths[d].c_str(), 0) )
//			if( !UnjectMemoryLibrary(hProcess, dllPaths[d].c_str()) )
			if( !UnjectMemoryLibrary(appName, hProcess, dllPaths[d].c_str()) )
			#else
			if( !UnjectLibrary((DWORD)hProcess, dllPaths[d].c_str(), 0) )
			#endif
			#endif
			{
				ret = 3; // can't inject library into process
				break;
			}
		}
		#endif
	}

#ifdef _USEHOOKDLL
	if( hModDLL ) FreeLibrary(hModDLL);
#endif

	return ret;
}*/
/*
// ----------------------------------------------------------------------------
int apiHooks::BuildExecutableWithDLL(LPCTSTR appPath, bool forceBuild, LPCTSTR dllFile)
{
	return 14;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define HOOKFNC(fn)        (__stdcall *apif##fn)
#define HOOKAPI(hapi, rapi) static hapi
#define HOOKKER(fn, tfn)    HookAPI("kernel32.dll", ##tfn, hook##fn, (PVOID*)&apif##fn)
#define HOOKEND(fn)         UnhookAPI((PVOID*)&apif##fn)

HOOKAPI(HANDLE HOOKFNC(CreateFileA)(LPCSTR  fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate), CreateFileA);
HOOKAPI(HANDLE HOOKFNC(CreateFileW)(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate), CreateFileW);
HOOKAPI(DWORD HOOKFNC(GetFileAttributesA)(LPCSTR  fileName), GetFileAttributesA);
HOOKAPI(DWORD HOOKFNC(GetFileAttributesW)(LPCWSTR fileName), GetFileAttributesW);
HOOKAPI(HINSTANCE HOOKFNC(LoadLibraryA)(LPCSTR  fileName), LoadLibraryA);
HOOKAPI(HINSTANCE HOOKFNC(LoadLibraryW)(LPCWSTR fileName), LoadLibraryW);
HOOKAPI(HINSTANCE HOOKFNC(LoadLibraryExA)(LPCSTR  fileName, HANDLE hFile, DWORD flags), LoadLibraryExA);
HOOKAPI(HINSTANCE HOOKFNC(LoadLibraryExW)(LPCWSTR fileName, HANDLE hFile, DWORD flags), LoadLibraryExW);
HOOKAPI(HANDLE HOOKFNC(OpenFileMappingA)(DWORD access, BOOL inherit, LPCSTR  name), OpenFileMappingA);
HOOKAPI(HANDLE HOOKFNC(OpenFileMappingW)(DWORD access, BOOL inherit, LPCWSTR name), OpenFileMappingW);
HOOKAPI(BOOL HOOKFNC(WriteProcessMemory)(HANDLE hProcess, LPVOID pBase, LPVOID pBuffer, DWORD size, LPDWORD pNumBytesWritten), WriteProcessMemory);

HANDLE __stdcall hookCreateFileA(LPCSTR  fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate);
HANDLE __stdcall hookCreateFileW(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate);
DWORD __stdcall hookGetFileAttributesA(LPCSTR  fileName);
DWORD __stdcall hookGetFileAttributesW(LPCWSTR fileName);
HINSTANCE __stdcall hookLoadLibraryA(LPCSTR  fileName);
HINSTANCE __stdcall hookLoadLibraryW(LPCWSTR fileName);
HINSTANCE __stdcall hookLoadLibraryExA(LPCSTR  fileName, HANDLE hFile, DWORD flags);
HINSTANCE __stdcall hookLoadLibraryExW(LPCWSTR fileName, HANDLE hFile, DWORD flags);
HANDLE __stdcall hookOpenFileMappingA(DWORD access, BOOL inherit, LPCSTR  name);
HANDLE __stdcall hookOpenFileMappingW(DWORD access, BOOL inherit, LPCWSTR name);
BOOL __stdcall hookWriteProcessMemory(HANDLE hProcess, LPVOID pBase, LPVOID pBuffer, DWORD size, LPDWORD pNumBytesWritten);

#define DUMMYDLLA  "dummy.dll"
#define DUMMYDLLW L"dummy.dll"

#ifdef _UNICODE
#define DUMMYDLL    DUMMYDLLW
#else
#define DUMMYDLL    DUMMYDLLA
#endif

static void LogItA(HMODULE hCaller, LPCSTR  api, LPCSTR  name);
static void LogItW(HMODULE hCaller, LPCWSTR api, LPCWSTR name);
static void LogApiA(LPCSTR  api, bool dummy);
static void LogApiW(LPCWSTR api, bool dummy);
static void LogCaller(HMODULE hCaller);
static void LogHex(LPVOID pBase, LPVOID pBuffer, DWORD size);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static bool InjectMemoryLibrary(HANDLE hProcess, LPCTSTR libPath, DWORD timeOut)
{
	static bool first = true;
	static bool last  = false;

	if( first )
	{
		first = false;

		InitializeMadCHook();

//		bool okay1  = HOOKKER(CreateFileA,        "CreateFileA")        != FALSE;
//		bool okay2  = HOOKKER(CreateFileW,        "CreateFileW")        != FALSE;
		bool okay3  = HOOKKER(GetFileAttributesA, "GetFileAttributesA") != FALSE;
		bool okay4  = HOOKKER(GetFileAttributesW, "GetFileAttributesW") != FALSE;
//		bool okay5  = HOOKKER(LoadLibraryA,       "LoadLibraryA")       != FALSE;
//		bool okay6  = HOOKKER(LoadLibraryW,       "LoadLibraryW")       != FALSE;
//		bool okay7  = HOOKKER(LoadLibraryExA,     "LoadLibraryExA")     != FALSE;
//		bool okay8  = HOOKKER(LoadLibraryExW,     "LoadLibraryExW")     != FALSE;
//		bool okay9  = HOOKKER(OpenFileMappingA,   "OpenFileMappingA")   != FALSE;
//		bool okay10 = HOOKKER(OpenFileMappingW,   "OpenFileMappingW")   != FALSE;
		bool okay11 = HOOKKER(WriteProcessMemory, "WriteProcessMemory") != FALSE;
	}

	OutputDebugStringA("\n###### INJECTING BEGIN #######################################\n");
//	HANDLE hFile = CreateFileW(DUMMYDLLW, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
//	CloseHandle(hFile);
	bool   okay9999 = InjectLibrary(hProcess, DUMMYDLL, timeOut) != FALSE;
//	bool   okay9999 = InjectLibrary(hProcess, libPath,  timeOut) != FALSE;
	OutputDebugStringA("###### INJECTING DONE  #######################################\n\n");

	if( last )
	{
//		HOOKEND(CreateFileA);
//		HOOKEND(CreateFileW);
		HOOKEND(GetFileAttributesA);
		HOOKEND(GetFileAttributesW);
//		HOOKEND(LoadLibraryA);
//		HOOKEND(LoadLibraryW);
//		HOOKEND(LoadLibraryExA);
//		HOOKEND(LoadLibraryExW);
//		HOOKEND(OpenFileMappingA);
//		HOOKEND(OpenFileMappingW);
		HOOKEND(WriteProcessMemory);

		FinalizeMadCHook();
	}

	return okay9999;
}

// ----------------------------------------------------------------------------
static HANDLE __stdcall hookCreateFileA(LPCSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = strstr(fileName, DUMMYDLLA) != NULL;

	RenewHook((PVOID*)&apifCreateFileA);

//	if( dummy )
	{
		LogItA(hCaller, "CreateFileA", fileName);
//		SetLastError(ERROR_PATH_NOT_FOUND);
//		return INVALID_HANDLE_VALUE;
	}

	return apifCreateFileA(fileName, access, share, sa, disp, attrs, hTemplate);
}

// ----------------------------------------------------------------------------
static HANDLE __stdcall hookCreateFileW(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = wcsstr(fileName, DUMMYDLLW) != NULL;

	RenewHook((PVOID*)&apifCreateFileW);

//	if( dummy )
	{
		LogItW(hCaller, L"CreateFileW", fileName);
//		SetLastError(ERROR_PATH_NOT_FOUND);
//		return INVALID_HANDLE_VALUE;
	}

	return apifCreateFileW(fileName, access, share, sa, disp, attrs, hTemplate);
}

// ----------------------------------------------------------------------------
static DWORD __stdcall hookGetFileAttributesA(LPCSTR fileName)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = strstr(fileName, DUMMYDLLA) != NULL;

	RenewHook((PVOID*)&apifGetFileAttributesA);

	if( dummy )
	{
		LogItA(hCaller, "GetFileAttributesA", fileName);
//		SetLastError(0);
		return FILE_ATTRIBUTE_NORMAL;
	}

	return apifGetFileAttributesA(fileName);
}

// ----------------------------------------------------------------------------
static DWORD __stdcall hookGetFileAttributesW(LPCWSTR fileName)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = wcsstr(fileName, DUMMYDLLW) != NULL;

	RenewHook((PVOID*)&apifGetFileAttributesW);

	if( dummy )
	{
		LogItW(hCaller, L"GetFileAttributesW", fileName);
//		SetLastError(0);
		return FILE_ATTRIBUTE_NORMAL;
	}

	return apifGetFileAttributesW(fileName);
}

// ----------------------------------------------------------------------------
static HINSTANCE __stdcall hookLoadLibraryA(LPCSTR fileName)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = strstr(fileName, DUMMYDLLA) != NULL;

	RenewHook((PVOID*)&apifLoadLibraryA);

//	if( dummy )
	{
		LogItA(hCaller, "LoadLibraryA", fileName);
//		SetLastError(ERROR_PATH_NOT_FOUND);
//		return NULL;
	}

	return apifLoadLibraryA(fileName);
}

// ----------------------------------------------------------------------------
static HINSTANCE __stdcall hookLoadLibraryW(LPCWSTR fileName)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = wcsstr(fileName, DUMMYDLLW) != NULL;

	RenewHook((PVOID*)&apifLoadLibraryW);

//	if( dummy )
	{
		LogItW(hCaller, L"LoadLibraryW", fileName);
//		SetLastError(ERROR_PATH_NOT_FOUND);
//		return NULL;
	}

	return apifLoadLibraryW(fileName);
}

// ----------------------------------------------------------------------------
static HINSTANCE __stdcall hookLoadLibraryExA(LPCSTR fileName, HANDLE hFile, DWORD flags)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = strstr(fileName, DUMMYDLLA) != NULL;

	RenewHook((PVOID*)&apifLoadLibraryExA);

//	if( dummy )
	{
		LogItA(hCaller, "LoadLibraryExA", fileName);
//		SetLastError(ERROR_PATH_NOT_FOUND);
//		return NULL;
	}

	return apifLoadLibraryExA(fileName, hFile, flags);
}

// ----------------------------------------------------------------------------
static HINSTANCE __stdcall hookLoadLibraryExW(LPCWSTR fileName, HANDLE hFile, DWORD flags)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = wcsstr(fileName, DUMMYDLLW) != NULL;

	RenewHook((PVOID*)&apifLoadLibraryExW);

//	if( dummy )
	{
		LogItW(hCaller, L"LoadLibraryExW", fileName);
//		SetLastError(ERROR_PATH_NOT_FOUND);
//		return NULL;
	}

	return apifLoadLibraryExW(fileName, hFile, flags);
}

// ----------------------------------------------------------------------------
static HANDLE __stdcall hookOpenFileMappingA(DWORD access, BOOL inherit, LPCSTR name)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = strstr(name, DUMMYDLLA) != NULL;

	RenewHook((PVOID*)&apifOpenFileMappingA);

//	if( dummy )
	{
		LogItA(hCaller, "OpenFileMappingA", name);
	}

	return apifOpenFileMappingA(access, inherit, name);
}

// ----------------------------------------------------------------------------
static HANDLE __stdcall hookOpenFileMappingW(DWORD access, BOOL inherit, LPCWSTR name)
{
	HMODULE hCaller = GetCallingModule();
	bool    dummy   = wcsstr(name, DUMMYDLLW) != NULL;

	RenewHook((PVOID*)&apifOpenFileMappingW);

//	if( dummy )
	{
		LogItW(hCaller, L"OpenFileMappingW", name);
	}

	return apifOpenFileMappingW(access, inherit, name);
}

// ----------------------------------------------------------------------------
static BOOL __stdcall hookWriteProcessMemory(HANDLE hProcess, LPVOID pBase, LPVOID pBuffer, DWORD size, LPDWORD pNumBytesWritten)
{
	HMODULE hCaller = GetCallingModule();

	RenewHook((PVOID*)&apifWriteProcessMemory);

	LogApiA("WriteProcessMemory", false);
	LogCaller(hCaller);
	LogHex(pBase, pBuffer, size);
	OutputDebugStringA("\n");

	return apifWriteProcessMemory(hProcess, pBase, pBuffer, size, pNumBytesWritten);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static void LogItA(HMODULE hCaller, LPCSTR api, LPCSTR name)
{
	LogApiA(api, true);
	LogCaller(hCaller);
	OutputDebugStringA(name ? name : "<null> name");
	OutputDebugStringA("\n\n");
}

// ----------------------------------------------------------------------------
static void LogItW(HMODULE hCaller, LPCWSTR api, LPCWSTR name)
{
	LogApiW(api, true);
	LogCaller(hCaller);
	OutputDebugStringW(name ? name : L"<null> name");
	OutputDebugStringW(L"\n\n");
}

// ----------------------------------------------------------------------------
static void LogApiA(LPCSTR api, bool dummy)
{
	OutputDebugStringA("##### ");
	OutputDebugStringA(api);
	OutputDebugStringA(" hook function called");
	if( dummy )
	OutputDebugStringA(" for dummy dll");
	OutputDebugStringA(" #####\n");
}

// ----------------------------------------------------------------------------
static void LogApiW(LPCWSTR api, bool dummy)
{
	OutputDebugStringW(L"##### ");
	OutputDebugStringW(api);
	OutputDebugStringW(L" hook function called");
	if( dummy )
	OutputDebugStringW(L" for dummy dll");
	OutputDebugStringW(L" #####\n");
}

// ----------------------------------------------------------------------------
static void LogCaller(HMODULE hCaller)
{
	CHAR   moduleName[MAX_PATH];
	GetModuleFileNameA(hCaller, moduleName, SIZEOF(moduleName));
	OutputDebugStringA(moduleName);
	OutputDebugStringA("\n");
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static tstring HexLine(DWORD baseAddr, int line, int npl, int left, LPCTSTR pBytes);

// ----------------------------------------------------------------------------
static void LogHex(LPVOID pBase, LPVOID pBuffer, DWORD size)
{
	TCHAR     msg[80];
	_stprintf(msg, _T("HEX DUMP OF %d BYTES\n"), (int)size);

	OutputDebugString(_T("--------------------------------------------\n"));
	OutputDebugString(msg);
	OutputDebugString(_T("--------------------------------------------\n"));

	int nLines = (size+7)/8;

	for( int l = 0; l < nLines; l++ )
	{
		tstring line = HexLine((DWORD)pBase, l, 8, size, (LPCTSTR)pBuffer+l*8) + _T("\n");
		OutputDebugString(line.c_str());
		size -= 8;
	}

	OutputDebugString(_T("--------------------------------------------\n"));
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static inline void BtoH(BYTE ch, LPTSTR s)
{
	s[0] = ch >> 4; if( s[0] < 10 ) s[0] += _T('0'); else s[0] += _T('A') - 10;
	s[1] = ch & 15; if( s[1] < 10 ) s[1] += _T('0'); else s[1] += _T('A') - 10;
	s[2] = _T('\0');
}

// ----------------------------------------------------------------------------
static tstring HexLine(DWORD baseAddr, int line, int npl, int left, LPCTSTR pBytes)
{
	TCHAR   hex[9], asc, dot = _T('.');
	tstring ret, str;
	bool    ascIt;
//	WORD    type;
	int     b10;

	_stprintf(hex, _T("%8.8X"), baseAddr+line*npl);
	ret +=    hex;
	ret +=   _T("  ");

	int n = min(npl, left);

	for( int chr = 0; chr < n; chr++ )
	{
		BtoH(pBytes[chr], hex);
		ret  += hex;
		ret  += _T(" ");

		_stscanf(hex, _T("%x"), &b10);
		asc   =  b10;
		ascIt = (b10 >= 0x20 && b10 <= 0x7f) || (b10 >= 0xa0 && b10 <= 0xff);
//		ascIt = (b10 >= 0x20);
//		GetStringTypeEx(LOCALE_USER_DEFAULT, CT_CTYPE1, &asc, 1, &type);
//		ascIt = !((type & C1_CNTRL) == C1_CNTRL);

		str  += ascIt ? asc : dot;
	}

	while( n < npl )
	{
		ret += _T("   ");
		n++;
	}

	ret += _T(" ") + str;

	return ret;
}
*/
//#endif // _USEMADCHOOK


#ifdef _USEOWNINJECT
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//static bool InjectDLLIntoProcess1(DWORD pid, HANDLE hProcess, HANDLE hThread, HANDLE hFile, LPCSTR dllName, bool checkTLS);
static bool InjectDLLIntoProcess2(DWORD pid, HANDLE hProcess, HANDLE hThread, LPCSTR dllPath);
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//int apiHooks::CreateProcessWithDLL(LPCTSTR appName, LPTSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi, LPCTSTR dllPath, CPROC RealCreateProcess)
static int CreateProcessWithDLL(LPCTSTR appName, LPTSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi, LPCTSTR dllPath, CPROC RealCreateProcess)
{
	int   ret    = 0;
	DWORD mflags = flags | CREATE_SUSPENDED;
	CPROC cpFunc = RealCreateProcess ? RealCreateProcess : CreateProcess;
	bool  okay   = cpFunc(appName, cmdLine, proc_sa, thrd_sa, useHandles, mflags, env, currDir, si, pi) == TRUE;

	if( okay )
	{
		HANDLE fh = CreateFileA(appName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

		if( fh && fh != INVALID_HANDLE_VALUE )
		{
			if( !InjectDLLIntoProcess(pi->hProcess, fh, dllPath, true) )
			{
				if( !InjectDLLIntoProcess(pi->hProcess, fh, dllPath, false) )
				{
					ret = 3; // can't inject library into process
				}
			}

			CloseHandle(fh);

//			if( ret == 0 )
//			{
//				if( (flags & CREATE_SUSPENDED) != CREATE_SUSPENDED )
//					ResumeThread(pi->hThread);
//			}
		}
		else
		{
			ret = 2; // can't read executable file
		}

		if( ret ) TerminateProcess(pi->hProcess, 0);
	}
	else
	{
		ret = 1; // failed to create process
	}

	return ret;
}*/
/*
// ----------------------------------------------------------------------------
//int apiHooks::BuildExecutableWithDLL(LPCTSTR appPath, bool forceBuild, LPCTSTR dllFile)
static int BuildExecutableWithDLL(LPCTSTR appPath, bool forceBuild, LPCTSTR dllFile)
{
	return 14;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static int InjectMemoryLibrary(LPCTSTR appName, DWORD pid, HANDLE hProcess, HANDLE hThread, LPCTSTR libPath, DWORD timeOut)
{
	int ret = 0;

	if( !system::PathExists(libPath) )
	{
		app::errPath = libPath;
		ret = 4; // can't locate the library
	}
	else
	{
//		HANDLE hFile = CreateFile(appName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);

//		if( hFile && hFile != INVALID_HANDLE_VALUE )
//		{
			#ifdef _UNICODE
			LPCSTR dllPath = system::WCharToChar(libPath).c_str();
			#else
			LPCSTR dllPath = libPath;
			#endif

//			if( !InjectDLLIntoProcess1(hProcess, hThread, NULL, dllPath, true) )
//			if( !InjectDLLIntoProcess1(pid, hProcess, hThread, hFile, dllPath, true) )
			if( !InjectDLLIntoProcess2(pid, hProcess, hThread, dllPath) )
			{
//				if( !InjectDLLIntoProcess1(pid, hProcess, hThread, hFile, dllPath, false) )
//				{
					ret = 3; // can't inject library into process
//				}
			}

//			CloseHandle(hFile);
//		}
//		else
//		{
//			ret = 2; // can't read executable file
//		}
	}

	return ret;
}*/
/*
// ----------------------------------------------------------------------------
static bool UnjectMemoryLibrary(LPCTSTR appName, HANDLE hProcess, LPCTSTR libPath, DWORD timeOut)
{
	return false;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static inline PBYTE GenMyProc(PBYTE pbCode, PBYTE EPCodeStore, PBYTE EntryPoint, PBYTE DLLFile);
static inline PBYTE GenPushad(PBYTE pbCode);
static inline PBYTE GenPopad (PBYTE pbCode);
static inline PBYTE GenMovsd (PBYTE pbCode);
static inline PBYTE GenMovsb (PBYTE pbCode);
static inline PBYTE GenPush  (PBYTE pbCode, UINT32 nValue);
static inline PBYTE GenMovEsi(PBYTE pbCode, UINT32 nValue);
static inline PBYTE GenMovEdi(PBYTE pbCode, UINT32 nValue);
static inline PBYTE GenJump  (PBYTE pbCode, PBYTE  pbJmpDst, PBYTE pbJmpSrc = 0);
static inline PBYTE GenCall  (PBYTE pbCode, PBYTE  pbJmpDst, PBYTE pbJmpSrc = 0);
static inline PBYTE GenText  (PBYTE pbCode, char*  text);

#define stsizeof(s,m) sizeof(&(((s *)0)->m))

#include <tlhelp32.h>

// ----------------------------------------------------------------------------
static bool InjectDLLIntoProcess1(DWORD pid, HANDLE hProcess, HANDLE hThread, HANDLE hFile, LPCSTR dllName, bool checkTLS)
{
//	if( !hProcess || !hFile || !dllName ) return false;
	if( !pid || !hProcess || !hThread || !hFile || !dllName ) return false;

	DWORD                 nread, nwrit, addressPE;
//	DWORD                 nread, nwrit;
	BYTE                  buffer[30],  *pointer;
	IMAGE_NT_HEADERS      ntHeader;
	IMAGE_TLS_DIRECTORY32 tls_dir;
	const int             offsetPE = offsetof(IMAGE_DOS_HEADER, e_lfanew);
	const int             sizeofPE = stsizeof(IMAGE_DOS_HEADER, e_lfanew);
	const int             sizeofNT = sizeof(ntHeader);

	bool    okay = true;
	LPCTSTR fps  = NULL;
	int     fpt  = 0;

	ZeroMemory(buffer, sizeof(buffer));

	if( okay )
	{
		fpt++; fps = _T("invalid header");
		if( SetFilePointer(hFile, 0, NULL, FILE_BEGIN) == 0xFFFFFFFF ) okay = false;
		if( okay && !ReadFile(hFile, buffer, 2, &nread, NULL) ) okay = false;
		if( okay && nread != 2 ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid header");
		if( okay && (buffer[0] !='M' || buffer[1] !='Z') ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid header");
		if( SetFilePointer(hFile, offsetPE,  NULL, FILE_BEGIN) == 0xFFFFFFFF ) okay = false;
		if( okay && !ReadFile(hFile, &addressPE, sizeofPE, &nread, NULL) ) okay = false;
		if( okay && nread != sizeofPE ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid header");
		if( SetFilePointer(hFile, addressPE, NULL, FILE_BEGIN) == 0xFFFFFFFF ) okay = false;
		if( okay && !ReadFile(hFile, &ntHeader,  sizeofNT, &nread, NULL) ) okay = false;
		if( okay && nread != sizeofNT ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid header");
		if( ntHeader.Signature != IMAGE_NT_SIGNATURE ) okay = false; // PE00
	}

	DWORD entrypoint = ntHeader.OptionalHeader.AddressOfEntryPoint;
	DWORD imagebase  = ntHeader.OptionalHeader.ImageBase;
	PBYTE epz        = (PBYTE)(imagebase + entrypoint);
	void* cba        = (void*)(imagebase + entrypoint);
	int   epn        = 5;

	if( okay && checkTLS )
	{
		DWORD tls_virtual_address = ntHeader.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_TLS].VirtualAddress;

		fpt++; fps = _T("invalid TLS section");

		// TLS section doesn't exist - can't inject DLL by modifying EntryPoint
		if( !tls_virtual_address ) okay = false;

		if( okay && !ReadProcessMemory(hProcess, (void*)(imagebase+tls_virtual_address), &tls_dir, sizeof(tls_dir), &nread) ) okay = false;
		if( okay && nread != sizeof(tls_dir) ) okay = false;

		// there is no callBack table - don't inject this way
		if( okay && !tls_dir.AddressOfCallBacks ) okay = false;

		if( okay )
		{
			epz = (PBYTE)tls_dir.AddressOfCallBacks;
			epn = 4;
		}
	}

	CONTEXT context;
	MODULEENTRY32 me = { sizeof(me) };

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;
		fpt++; fps = _T("invalid GetThreadContext call");
		if( !GetThreadContext(hThread, &context) ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid CreateToolhelp32Snapshot call");
		HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pid);
		if( hSnap == INVALID_HANDLE_VALUE ) okay = false;
		if( okay && !Module32First(hSnap, &me) ) okay = false;
		okay = true; // module32first fails since process is suspended
		if( okay && hSnap != INVALID_HANDLE_VALUE ) CloseHandle(hSnap);
	}

	if( okay )
	{
		TCHAR msg[1024];
		_stprintf(msg, _T("PID=%lu, Entry point=%lx, Callback address=%lx, Context bp=%lx, Context cs=%lx, Context eip=%lx, Module base address=%lx"),
				  pid, epz, cba, context.Ebp, context.SegCs, context.Eip, me.modBaseAddr);
		system::MsgBox(false, msg);
	}

//	PBYTE epz = (PBYTE)context.Eip;
//	void* cba = epz;
//	int   epn = 5;

	PBYTE LoadLibAddr, DLLFileName, EPCodeStore, MyLoadProc;
	LoadLibAddr = DLLFileName = EPCodeStore = MyLoadProc = NULL;

	while( okay )
	{
		okay = false;

		const DWORD pendSize = 11; // accounts for the call(5), popad(1), & jump(5) instructions at the end of the injected "load proc"
		const DWORD nameSize = lstrlenA (dllName);
		const DWORD jumpSize = GenJump  (buffer, 0)       - buffer;
		DWORD       procSize = GenMyProc(buffer, 0, 0, 0) - buffer + pendSize;
		DWORD       nProtect = 0;

		fpt++; fps = _T("invalid VirtualProtectEx call");
		if( !VirtualProtectEx(hProcess, epz, epn, PAGE_EXECUTE_READWRITE, &nProtect) ) break;

		LoadLibAddr = (PBYTE)GetProcAddress(GetModuleHandleA("kernel32"), "LoadLibraryA");
		fpt++; fps  = _T("invalid GetProcAddress(LoadLibraryA) call");
		if( !LoadLibAddr ) break;

		DLLFileName = (PBYTE)VirtualAllocEx(hProcess, NULL, nameSize+1,   MEM_COMMIT, PAGE_READWRITE);
		EPCodeStore = (PBYTE)VirtualAllocEx(hProcess, NULL, jumpSize+1,   MEM_COMMIT, PAGE_READWRITE);
		MyLoadProc  = (PBYTE)VirtualAllocEx(hProcess, NULL, procSize,     MEM_COMMIT, PAGE_EXECUTE_READWRITE);

		fpt++; fps = _T("invalid VirtualAllocEx call");
		if( !DLLFileName || !EPCodeStore || !MyLoadProc ) break;

//		if( checkTLS )
//		{
//			DWORD original_callback_address = 0;
//			fpt++; fps = _T("invalid ReadProcessMemory call");
//			if( !ReadProcessMemory(hProcess, (void*)(tls_dir.AddressOfCallBacks), &original_callback_address, 4, &nread) ) break;
//			if(  nread != 4 ) break;
//			if( !original_callback_address )  break;
//			cba = (void*)original_callback_address;
//		}

		fpt++; fps = _T("invalid WriteProcessMemory call");
		if( !WriteProcessMemory(hProcess, DLLFileName, dllName, nameSize+1, &nwrit) ) break;
		if(  nwrit != (nameSize+1) ) break;

		fpt++; fps = _T("invalid ReadProcessMemory call");
		if( !ReadProcessMemory (hProcess, cba,         buffer,  jumpSize,   &nread) ) break;
		if(  nread !=  jumpSize ) break;

		fpt++; fps = _T("invalid WriteProcessMemory call");
		if( !WriteProcessMemory(hProcess, EPCodeStore, buffer,  jumpSize,   &nwrit) ) break;
		if(  nwrit !=  jumpSize ) break;

		pointer  = GenMyProc(buffer,   EPCodeStore,  (PBYTE)cba,  DLLFileName);
		pointer  = GenCall  (pointer,  LoadLibAddr,   MyLoadProc+(pointer-buffer));
		pointer  = GenPopad (pointer);
		pointer  = GenJump  (pointer, (PBYTE)cba,     MyLoadProc+(pointer-buffer));

		procSize = pointer - buffer +  pendSize;

		fpt++; fps = _T("invalid WriteProcessMemory call");
		if( !WriteProcessMemory(hProcess, MyLoadProc, buffer, procSize, &nwrit) ) break;
		if(  nwrit !=  procSize ) break;

		pointer  = GenJump  (buffer,   MyLoadProc,   (PBYTE)cba);

		fpt++; fps = _T("invalid WriteProcessMemory call");
		if( !WriteProcessMemory(hProcess, (PBYTE)cba, buffer, jumpSize, &nwrit) ) break;
		if(  nwrit != jumpSize )  break;

		okay = true;
		break;
	}

	app::errAddl = _T("");

	if( !okay )
	{
		TCHAR     msg[1024];
		DWORD     err = GetLastError();
		LPVOID    ers;
		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
					  NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&ers, 0, NULL);
		_stprintf(msg, _T("<InjectDLLIntoProcess1::Failure point #%d - %s>\nLast error(%d): %s"),
				  fpt, fps, (int)err, (LPCSTR)ers);
		app::errAddl = msg;
		LocalFree(ers);

		if( DLLFileName ) VirtualFreeEx(hProcess, DLLFileName, 0, MEM_RELEASE);
		if( EPCodeStore ) VirtualFreeEx(hProcess, EPCodeStore, 0, MEM_RELEASE);
		if( MyLoadProc )  VirtualFreeEx(hProcess, MyLoadProc,  0, MEM_RELEASE);
	}

	return okay;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static __forceinline PBYTE GenMyProc(PBYTE pbCode, PBYTE EPCodeStore, PBYTE EntryPoint, PBYTE DLLFile)
{
//        the load procedure looks like this:
//
//        pushad                             ; remember all registers on stack
//        mov  esi,   offset EPCodeStore     ; copy from EPCodeStore
//        mov  edi,   EntryPoint             ;   to EntryPoint address
//        movsd                              ; original 4 bytes...
//        movsb                              ;   ... and next 1 original byte
//        push offset DLLFile                ; address of our Library Name as a parm
//        call        kernel32.LoadLibraryA  ; call kernel32 LoadLibraryA function
//        popad                              ; restore all registers from stack
//        jmp         EntryPoint             ; back to original entry point
//DLLFile db         'dllFile.dll', 0

	pbCode = GenPushad(pbCode);
	pbCode = GenMovEsi(pbCode, (UINT32)EPCodeStore);
	pbCode = GenMovEdi(pbCode, (UINT32)EntryPoint);
	pbCode = GenMovsd (pbCode);
	pbCode = GenMovsb (pbCode);
	pbCode = GenPush  (pbCode, (UINT32)DLLFile);

	return pbCode;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static __forceinline PBYTE GenPushad(PBYTE pbCode)
{
    *pbCode++ = 0x60;
    return pbCode;
}

// ----------------------------------------------------------------------------
static __forceinline PBYTE GenPopad(PBYTE pbCode)
{
    *pbCode++ = 0x61;
    return pbCode;
}

// ----------------------------------------------------------------------------
static __forceinline PBYTE GenMovsd(PBYTE pbCode)
{
    *pbCode++ = 0xA5;
    return pbCode;
}

// ----------------------------------------------------------------------------
static __forceinline PBYTE GenMovsb(PBYTE pbCode)
{
    *pbCode++ = 0xA4;
    return pbCode;
}

// ----------------------------------------------------------------------------
static __forceinline PBYTE GenPush(PBYTE pbCode, UINT32 nValue)
{
    *pbCode++ = 0x68;
    *((UINT32*&)pbCode)++ = nValue;
    return pbCode;
}


// ----------------------------------------------------------------------------
static __forceinline PBYTE GenMovEsi(PBYTE pbCode, UINT32 nValue)
{
    *pbCode++ = 0xBE;
    *((UINT32*&)pbCode)++ = nValue;
    return pbCode;
}

// ----------------------------------------------------------------------------
static __forceinline PBYTE GenMovEdi(PBYTE pbCode, UINT32 nValue)
{
    *pbCode++ = 0xBF;
    *((UINT32*&)pbCode)++ = nValue;
    return pbCode;
}

// ----------------------------------------------------------------------------
static __forceinline PBYTE GenJump(PBYTE pbCode, PBYTE pbJmpDst, PBYTE pbJmpSrc)
{
    if( pbJmpSrc == 0 ) pbJmpSrc = pbCode;

    *pbCode++ = 0xE9;
    *((INT32*&)pbCode)++ = pbJmpDst - (pbJmpSrc + 5);
    return pbCode;
}

// ----------------------------------------------------------------------------
static __forceinline PBYTE GenCall(PBYTE pbCode, PBYTE pbJmpDst, PBYTE pbJmpSrc)
{
	if( pbJmpSrc == 0 ) pbJmpSrc = pbCode;

	*pbCode++ = 0xE8;
	*((INT32*&)pbCode)++ = pbJmpDst - (pbJmpSrc + 5);
	return pbCode;
}

// ----------------------------------------------------------------------------
static __forceinline PBYTE GenText(PBYTE pbCode, char *text)
{
	while( *text )
		*pbCode++ = *text++;
	*pbCode++ = 0;
	return pbCode;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static DWORD gasmStart = 0;
static DWORD gasmEnd   = 0;

// ----------------------------------------------------------------------------
static void asmLoadLibrary_start()
{
   __asm
   {
	   jmp asmLoadLibrary_start2;
asmLoadLibrary_start1:
      push      0xDEADBEEF;

      pushfd;
      pushad;

      push      0xDEADBEEF;
      mov  eax, 0xDEADBEEF;

      call eax;

      popad;
      popfd;

      ret;
asmLoadLibrary_start2:
	  push eax;
	  lea  eax,       asmLoadLibrary_start1;
	  mov  gasmStart, eax;
	  lea  eax,       asmLoadLibrary_start2;
	  mov  gasmEnd,   eax;
	  pop  eax;
   }
}

// ----------------------------------------------------------------------------
static bool InjectDLLIntoProcess2(DWORD pid, HANDLE hProcess, HANDLE hThread, LPCSTR dllPath)
{
	asmLoadLibrary_start();

	bool    okay = true;
	LPCTSTR fps  = NULL;
	int     fpt  = 0;

	CONTEXT context;
	DWORD   codeLength     = gasmEnd - gasmStart;
	DWORD   loadLibraryA   = 0;
	PVOID   pLibraryString = NULL;
	PVOID   pCodeCave      = NULL;
	DWORD   currentEIP     = 0;
	DWORD   oldProtect     = 0;

	fpt++; fps = _T("invalid injection code address and/or length");
	if( codeLength > 100 ) okay = false;

	if( okay )
	{
		fpt++; fps = _T("invalid GetProcAddress(LoadLibraryA) call");
		if( !(loadLibraryA = (DWORD)GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA")) ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid VirtualAllocEx call");
		if( !(pLibraryString = VirtualAllocEx(hProcess, NULL, (size_t)(strlen(dllPath) + 1), MEM_COMMIT, PAGE_READWRITE)) ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid VirtualAllocEx call");
		if( !(pCodeCave = VirtualAllocEx(hProcess, NULL, (size_t)codeLength, MEM_COMMIT, PAGE_EXECUTE_READWRITE)) ) okay = false;
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;

		fpt++; fps = _T("invalid GetThreadContext call");
		if( !GetThreadContext(hThread, &context) ) okay = false;

		if( okay )
		{
			currentEIP = context.Eip;
			oldProtect = 0;
		}
	}

	if( okay )
	{
		fpt++; fps = _T("invalid VirtualProtect call");
		if( !VirtualProtect((LPVOID)gasmStart, (size_t)codeLength, PAGE_EXECUTE_READWRITE, &oldProtect) ) okay = false;
	}

	if( okay )
	{
		memcpy((void*)(gasmStart +  1), &currentEIP,     4);
		memcpy((void*)(gasmStart +  8), &pLibraryString, 4);
		memcpy((void*)(gasmStart + 13), &loadLibraryA,   4);
	}

	if( okay )
	{
		fpt++; fps = _T("invalid VirtualProtect call");
		if( !VirtualProtect((LPVOID)gasmStart, (size_t)codeLength, oldProtect, &oldProtect) ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid WriteProcessMemory call");
		if( !WriteProcessMemory(hProcess, pLibraryString, (LPCVOID)dllPath, strlen(dllPath), NULL) ) okay = false;
	}

	if( okay )
	{
		fpt++; fps = _T("invalid WriteProcessMemory call");
		if( !WriteProcessMemory(hProcess, pCodeCave, (LPCVOID)gasmStart, (size_t)codeLength, NULL) ) okay = false;
	}

	if( okay )
	{
		context.ContextFlags = CONTEXT_CONTROL;
		context.Eip          = (DWORD)pCodeCave;

		fpt++; fps = _T("invalid SetThreadContext call");
		if( !SetThreadContext(hThread, &context) ) okay = false;
	}

	app::errAddl = _T("");

	if( !okay )
	{
		TCHAR     msg[1024];
		DWORD     err = GetLastError();
		LPVOID    ers;
		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
					  NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&ers, 0, NULL);
		_stprintf(msg, _T("<InjectDLLIntoProcess2::Failure point #%d - %s>\nLast error(%d): %s"),
				  fpt, fps, (int)err, (LPCSTR)ers);
		app::errAddl = msg;
		LocalFree(ers);
	}

	return okay;
}*/

#endif // _USEOWNINJECT

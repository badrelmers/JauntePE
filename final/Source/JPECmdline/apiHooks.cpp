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

#define _JPEBUILD  0x00080000 // MinHook runtime with Unicode paths "pipe" data

#define _USEJPENJCT // default - use the exported functions from the jauntePE lib
#define _USEHOOKDLL

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _USEHOOKDLL
	#ifdef _USEJPENJCT
		#define INJECTPROC  "JPEInject"
		#define INJECTPROC2 "JPEInject@8"
		#define UNJECTPROC  "JPEUnject"
		#define UNJECTPROC2 "JPEUnject@4"
		#if _JPEBUILD >= 0x00060000
		typedef int  (__stdcall *INJECTLIB)(HANDLE hProcess, HANDLE hThread);
		#else
		typedef int  (__stdcall *INJECTLIB)(HANDLE hProcess);
		#endif
		typedef int  (__stdcall *UNJECTLIB)(HANDLE hProcess);
	#endif
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring apiHooks::GetDriveDir(const tstrings& dllPaths)
{
	tstring drvdir = system::PathDir(dllPaths[0]);
	return  drvdir + _T("\\");
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _USEHOOKDLL
	#ifdef _USEJPENJCT
		#if   defined(_WIN64)
		tstring apiHooks::GetHookLib() { return _T("jauntePE64.dll"); }
		#elif defined(_WIN32)
		tstring apiHooks::GetHookLib() { return _T("jauntePE32.dll"); }
		#else
		tstring apiHooks::GetHookLib() { return _T("jauntePE.dll"); }
		#endif
	#endif
#else
	tstring apiHooks::GetHookLib() { return _T(""); }
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int apiHooks::CreateProcessWithDLL(LPCTSTR appName, LPCTSTR cmdLine,
	SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles,
	DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi,
	CPROC RealCreateProcess, bool noPlugins, ctstrings& dllPaths, ctstring& runtimePaths,
	BYTE injector)
{
	if( !env )
	{
		const   TCHAR DELIM = _T(';');
		tstring opath;

		int    size  = GetEnvironmentVariable(_T("Path"), NULL, 0) + 1;
		TCHAR* paths = new TCHAR[size+2];
		GetEnvironmentVariable(_T("Path"), paths, size);
		opath        = paths;
		delete [] paths;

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

		npath = GetDriveDir(dllPaths) + npath;
		SetEnvironmentVariable(_T("Path"), npath.c_str());
	}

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

	return ret;
}

// ----------------------------------------------------------------------------
int apiHooks::InjectProcessWithDLL(LPCTSTR appName, DWORD pid, HANDLE hProcess, HANDLE hThread, const tstrings& dllPaths, BYTE injector)
{
	int ret = 0;

#ifdef _USEHOOKDLL
	tstring   hookPath   = GetDriveDir(dllPaths) + GetHookLib();
	HMODULE   hModDLL    = LoadLibrary(hookPath.c_str());
	INJECTLIB pInjectLib = hModDLL ?  (INJECTLIB)GetProcAddress(hModDLL, INJECTPROC) : NULL;

#if _JPEBUILD >= 0x00060000
	if( hModDLL && !pInjectLib )
		pInjectLib = (INJECTLIB)GetProcAddress(hModDLL, INJECTPROC2);
#endif

	if( !hModDLL || !pInjectLib )
	{
		if( hModDLL )
			FreeLibrary(hModDLL);

		app::errPath = hookPath;
		return 4; // can't locate the library
	}
#endif

	for( size_t d = 0; d < dllPaths.size(); d++ )
	{
		#ifdef _USEJPENJCT
		#if _JPEBUILD >= 0x00060000
		if( pInjectLib(hProcess, hThread) )
		#else
		if( pInjectLib(hProcess) )
		#endif
			ret = 5; // can't inject library into process
		break;
		#endif
	}

#ifdef _USEHOOKDLL
	if( hModDLL ) FreeLibrary(hModDLL);
#endif

	return ret;
}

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
#ifndef _apiHooks_h_
#define _apiHooks_h_

#include "frameWork.h"
#include "profile.h"

//#define MCHFILE _T("madCHook.dll")

typedef BOOL (__stdcall *CPROC)(LPCTSTR appName, LPTSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi);

class apiHooks
{
public:
	static int  CreateProcessWithDLL(LPCTSTR appName, LPCTSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCTSTR currDir, STARTUPINFO* si, PROCESS_INFORMATION* pi, CPROC RealCreateProcess, bool noPlugins, ctstrings& dllPaths, ctstring& runtimePaths, BYTE injector);
	static int  BuildExecutableWithDLL(LPCTSTR appPath, bool forceBuild, LPCTSTR dllFile);
//	static void SystemWideHook(bool tempIt);

	static int  InjectProcessWithDLL(LPCTSTR appName, DWORD pid, HANDLE hProcess, HANDLE hThread, const tstrings& dllPaths, BYTE injector);
	static int  UnjectProcess       (LPCTSTR appName, HANDLE hProcess, const tstrings& dllPaths);

	static tstring GetDriveDir(const tstrings& dllPaths);
	static tstring GetHookLib();
};

#endif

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

// JauntePE Application

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "app.h"
#include "system.h"

#ifdef MINBUILD
#include  "standAlone.h"
static     standAlone gApp;
#else
#include  "launchPad.h"
static     launchPad  gApp;
#endif

static void TestTheory(); // for ?

#if defined(MINBUILD) && defined(_UNICODE) && defined(_DEBUG)
tstring gTestModPath;
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// CodeBlocks 10.05 included mingw version

#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#elif _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPTSTR cmdLine, int cmdShow)
#endif
{
#ifdef _TIMELAUNCH
	DWORD begTime = app::TimeFuncTime();
#endif

#if defined(MINBUILD) && defined(_UNICODE) && defined(_DEBUG)
	WIN32_FIND_DATA wfd;
	tstring         dir   = _T("C:\\myProjects\\JauntePE\\Projects\\VC06\\JPETester\\ReleaseU");
	tstring         wild  = dir + _T("\\*.*");
	HANDLE          hFind = FindFirstFile(wild.c_str(), &wfd);
	bool            okay  = hFind != INVALID_HANDLE_VALUE;

	while( okay )
	{
		if( wfd.cFileName[0] != _T('.') &&
		   (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
		{
			gTestModPath = tstring(dir) + _T("\\") + wfd.cFileName + _T("\\JPETester_portable.exe");
			SetCurrentDirectory(wfd.cFileName);
			break;
		}

		okay = FindNextFile(hFind, &wfd) == TRUE;
	}

	FindClose(hFind);
#endif

	if( gApp.Init(hInstance) )
	{
//		gApp.DoCmdLine(cmdLine);
		gApp.DoCmdLine(GetCommandLine());
		gApp.Run();
	}

#ifdef _TIMELAUNCH
	DWORD runTime = app::gLaunchedTime  - begTime;
	DWORD ttlTime = app::TimeFuncTime() - begTime;

	char    msg[1024];
	sprintf(msg,
			"%lu ms to get runtime options.\n"
			"%lu ms to create and inject the launched app.\n"
			"%lu ms to launch the requested application(s).\n"
			"%lu ms to pipe the runtime data between the apps.\n"
			"%lu ms to complete all of the launcher tasks.",
			app::gGetOptTime, app::gLaunchTime, runTime, app::gPipedTime, ttlTime);

	MessageBoxA(NULL, msg, "JPE Launcher", MB_OK);
#endif

	return 0;
}

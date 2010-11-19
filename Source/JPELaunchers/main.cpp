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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR cmdLine, int cmdShow)
{
#ifdef _TIMELAUNCH
	DWORD begTime = app::TimeFuncTime();
#endif

	if( gApp.Init(hInstance) )
	{
		gApp.DoCmdLine(cmdLine);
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

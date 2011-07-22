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
#include "toolhelp.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace toolhelp
{

#include <tlhelp32.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD GetChildProcess(DWORD pid)
{
	PROCESSENTRY32 pe32   = { sizeof(pe32), 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	HANDLE         hpSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	bool           gotpid = hpSnap && Process32First(hpSnap, &pe32) == TRUE;
	DWORD          ret    = 0;

	while( gotpid )
	{
		if( pe32.th32ParentProcessID == pid )
		{
			ret = pe32.th32ProcessID;
			break;
		}

		gotpid = Process32Next(hpSnap, &pe32) == TRUE;
	}

	if( hpSnap != (HANDLE)-1 )
		CloseHandle(hpSnap);

	return ret;
}

}; // toolhelp namespace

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
#ifndef _utility_h_
#define _utility_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class CritSect
{
public:
	 CritSect()   { InitializeCriticalSection(&cs); }
	~CritSect()   { DeleteCriticalSection    (&cs); }

	void Lock  () { EnterCriticalSection(&cs); }
	void Unlock() { LeaveCriticalSection(&cs); }

private:
	CRITICAL_SECTION cs;
};

// ----------------------------------------------------------------------------
class Mutex
{
public:
	 Mutex() { hMutex = NULL; }
	~Mutex() { CloseHandle(hMutex); }

	void Create(LPCTSTR name) { hMutex = CreateMutex(NULL,   FALSE, name); }
	void Lock  () const       { WaitForSingleObject (hMutex, INFINITE); }
	void Unlock() const       { ReleaseMutex        (hMutex); }

private:
	HANDLE hMutex;
};

#endif

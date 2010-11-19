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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifndef _ipcData_h_
#define _ipcData_h_

#include "pipeData.h"

bool PipeRead(CHAR* pipeBuff);
void PipeClose();

void SetPipe(DWORD flags, DWORD pid, HANDLE hThread);

//HANDLE PipeInit(bool samee, pipeData* pipemsg, DWORD pid);
//void   SetPipe(pipeData* pipemsg, bool suspended);
//bool   SndPipe(HANDLE hPipe, DWORD flags, DWORD pid, HANDLE& hSync);
//void   SyncUp(HANDLE hSync);

#endif

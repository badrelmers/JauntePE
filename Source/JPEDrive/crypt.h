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
#ifndef _crypt_h_
#define _crypt_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CryptBuf(void* buf, int buflen, int filpos, const void* pwd, int pwdlen, int type, bool encrypt);
void CryptDir(void* buf, int buflen, int filpos, const void* pwd, int pwdlen,           bool encrypt);

astring CryptHex(LPSTR  str, const void* pwd, int pwdlen, int type, bool encrypt);
wstring CryptHex(LPWSTR str, const void* pwd, int pwdlen, int type, bool encrypt);

#endif

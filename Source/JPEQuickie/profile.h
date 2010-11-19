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
#ifndef _profile_h_
#define _profile_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace profile
{

void SetIni(ctstring& _ini);
void ValGet(ctstring& sect, tstrings& keys, tstrings& vals);
void ValGet(LPCTSTR   sect, tstrings& keys, tstrings& vals);
void ValGet(ctstring& sect, ctstring& key,  tstring&  val);
void ValGet(LPCTSTR   sect, LPCTSTR   key,  tstring&  val);
void ValOut(ctstring& sect);
void ValOut(LPCTSTR   sect);
void ValOut(ctstring& name, ctstring& valu, bool toke=false);
void ValOut(LPCTSTR   name, ctstring& valu, bool toke=false);
void ValClr();
int  ValNbr();
void ValOut();

};

#endif

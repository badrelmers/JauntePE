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
#ifndef _registry_h_
#define _registry_h_

#include "frameWork.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class regKey
{
public:
	 regKey() { _hKey = NULL; }
	~regKey() { Close(); }

	virtual LONG Close();
	virtual LONG Create(HKEY hPar, LPCTSTR subKey);
	virtual LONG CreateEx(HKEY hPar, LPCTSTR subKey, DWORD resv, LPTSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, DWORD* disp);
	virtual LONG DeleteSubKey(LPCTSTR subKey);
	virtual LONG DeleteValue(LPCTSTR value);
	virtual LONG Enum(DWORD index, LPTSTR name, DWORD sznm);
	virtual LONG EnumEx(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, LPTSTR clss, DWORD* szcl, FILETIME* lastwrite);
	virtual LONG EnumValue(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata);
	virtual LONG Open(HKEY hPar, LPCTSTR subKey);
	virtual LONG OpenEx(HKEY hPath, LPCTSTR subKey, DWORD opts, REGSAM rsam);
	virtual LONG QueryInfo(LPTSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite);
	virtual LONG QueryValue(LPCTSTR subKey, LPTSTR data, LONG* szdata);
	virtual LONG QueryValueEx(LPCTSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata);
	virtual LONG SetValue(LPCTSTR subKey, DWORD type, LPCTSTR data, DWORD szdata);
	virtual LONG SetValueEx(LPCTSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata);

protected:
	HKEY _hKey;
};

// ----------------------------------------------------------------------------
class jpeRegKey : public regKey
{
public:
	bool    Init(LPCTSTR regpath);
	bool    Dump();

	static tstring GetPrf() { return _regpath; }

public:
	LONG Close();
	LONG Create(HKEY hPar, LPCTSTR subKey);
	LONG CreateEx(HKEY hPar, LPCTSTR subKey, DWORD resv, LPTSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, DWORD* disp);
	LONG DeleteSubKey(LPCTSTR subKey);
	LONG DeleteValue(LPCTSTR value);
	LONG Enum(DWORD index, LPTSTR name, DWORD sznm);
	LONG EnumEx(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, LPTSTR clss, DWORD* szcl, FILETIME* lastwrite);
	LONG EnumValue(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata);
	LONG Open(HKEY hPar, LPCTSTR subKey);
	LONG OpenEx(HKEY hPath, LPCTSTR subKey, DWORD opts, REGSAM rsam);
	LONG QueryInfo(LPTSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite);
	LONG QueryValue(LPCTSTR subKey, LPTSTR data, LONG* szdata);
	LONG QueryValueEx(LPCTSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata);
	LONG SetValue(LPCTSTR subKey, DWORD type, LPCTSTR data, DWORD szdata);
	LONG SetValueEx(LPCTSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata);

private:
	static tstring _regpath;
};

// ----------------------------------------------------------------------------
class sysRegKey : public regKey
{
public:
	LONG Close();
	LONG Create(HKEY hPar, LPCTSTR subKey);
	LONG CreateEx(HKEY hPar, LPCTSTR subKey, DWORD resv, LPTSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, DWORD* disp);
	LONG DeleteSubKey(LPCTSTR subKey);
	LONG DeleteValue(LPCTSTR value);
	LONG Enum(DWORD index, LPTSTR name, DWORD sznm);
	LONG EnumEx(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, LPTSTR clss, DWORD* szcl, FILETIME* lastwrite);
	LONG EnumValue(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata);
	LONG Open(HKEY hPar, LPCTSTR subKey);
	LONG OpenEx(HKEY hPath, LPCTSTR subKey, DWORD opts, REGSAM rsam);
	LONG QueryInfo(LPTSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite);
	LONG QueryValue(LPCTSTR subKey, LPTSTR data, LONG* szdata);
	LONG QueryValueEx(LPCTSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata);
	LONG SetValue(LPCTSTR subKey, DWORD type, LPCTSTR data, DWORD szdata);
	LONG SetValueEx(LPCTSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata);
};

#endif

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

// Code for directly browsing and editing the system or portable registry's contents

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "registry.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LONG regKey::Close()
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::Create(HKEY hPar, LPCTSTR subKey)
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::CreateEx(HKEY hPar, LPCTSTR subKey, DWORD resv, LPTSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, DWORD* disp)
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::DeleteSubKey(LPCTSTR subKey)
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::DeleteValue(LPCTSTR value)
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::Enum(DWORD index, LPTSTR name, DWORD sznm) const
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::EnumEx(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, LPTSTR clss, DWORD* szcl, FILETIME* lastwrite) const
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::EnumValue(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata) const
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::Open(HKEY hPar, LPCTSTR subKey)
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::OpenEx(HKEY hPar, LPCTSTR subKey, DWORD opts, REGSAM rsam)
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::QueryInfo(LPTSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite) const
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::QueryValue(LPCTSTR subKey, LPTSTR data, LONG* szdata) const
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::QueryValueEx(LPCTSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata) const
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::SetValue(LPCTSTR subKey, DWORD type, LPCTSTR data, DWORD szdata)
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
LONG regKey::SetValueEx(LPCTSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata)
{
	return ERROR_INVALID_FUNCTION;
}

// ----------------------------------------------------------------------------
bool regKey::CopyTo(regKey& to) const
{
	tchar name[1024], clss[1024];
	LONG  retc = ERROR_SUCCESS;
	DWORD sznm = SIZEOF(name), szcl = SIZEOF(clss);
	DWORD szdt = 0, k = 0, v = 0, type, disp;
	BYTE* data = NULL;
	bool  okay = true;

	while( okay && (retc = EnumValue(v, name, &sznm, NULL, &type, data, &szdt)) == ERROR_SUCCESS )
	{
		sznm      = SIZEOF(name);
		data      = new BYTE[szdt+1];

		if( (retc = EnumValue(v, name, &sznm, NULL, &type, data, &szdt)) != ERROR_SUCCESS )
			 okay = false;
		else
		if( (retc = to.SetValueEx(name, 0, type, data, szdt) != ERROR_SUCCESS) )
			 okay = false;

		delete [] data;

		data = NULL;
		sznm = SIZEOF(name);
		szdt = 0;
		v++;
	}

	okay = okay &&  retc == ERROR_SUCCESS || retc == ERROR_NO_MORE_ITEMS;

	while( okay && (retc =  EnumEx(k, name, &sznm, NULL, clss, &szcl, NULL)) == ERROR_SUCCESS )
	{
		regKey* subFrom  =  NewKey();
		regKey* subTo    =  NewKey();

		if( (retc = subTo->CreateEx(to.Key(), name, 0, clss, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &disp) != ERROR_SUCCESS) )
			 okay = false;
		else
		{
			if( (retc = subFrom->Open(_hKey, name)) == ERROR_SUCCESS )
			{
				 okay = subFrom->CopyTo(*subTo);
				 subFrom->Close();
			}

			subTo->Close();
		}

		delete subFrom;
		delete subTo;

		sznm = SIZEOF(name);
		szcl = SIZEOF(clss);
		k++;
	}

	okay = okay && retc == ERROR_SUCCESS || retc == ERROR_NO_MORE_ITEMS;

	return okay;
}

// ----------------------------------------------------------------------------
bool regKey::DeleteSubKeyTree(LPCTSTR subKey)
{
	LONG    retc;
	tchar   name[1024];
	DWORD   k    = 0;
	regKey* main = NewKey();
	bool    open = main->Open(_hKey, subKey) == ERROR_SUCCESS;
	bool    okay = open;

	while( okay && (retc = main->Enum(k++, name, SIZEOF(name))) == ERROR_SUCCESS )
	{
		okay = main->DeleteSubKeyTree(name);
	}

	if( open )
		main->Close();

	delete main;

	okay = okay && DeleteSubKey(subKey) == ERROR_SUCCESS;

	return okay;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LONG sysRegKey::Close()
{
	return ::RegCloseKey(_hKey);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::Create(HKEY hPar, LPCTSTR subKey)
{
	return ::RegCreateKey(hPar, subKey, &_hKey);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::CreateEx(HKEY hPar, LPCTSTR subKey, DWORD resv, LPTSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, DWORD* disp)
{
	return ::RegCreateKeyEx(hPar, subKey, resv, clss, opts, rsam, sa, &_hKey, disp);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::DeleteSubKey(LPCTSTR subKey)
{
	return ::RegDeleteKey(_hKey, subKey);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::DeleteValue(LPCTSTR value)
{
	return ::RegDeleteValue(_hKey, value);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::Enum(DWORD index, LPTSTR name, DWORD sznm) const
{
	return ::RegEnumKey(_hKey, index, name, sznm);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::EnumEx(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, LPTSTR clss, DWORD* szcl, FILETIME* lastwrite) const
{
	return ::RegEnumKeyEx(_hKey, index, name, sznm, resv, clss, szcl, lastwrite);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::EnumValue(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata) const
{
	return ::RegEnumValue(_hKey, index, name, sznm, resv, type, data, szdata);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::Open(HKEY hPar, LPCTSTR subKey)
{
	return ::RegOpenKey(hPar, subKey, &_hKey);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::OpenEx(HKEY hPar, LPCTSTR subKey, DWORD opts, REGSAM rsam)
{
	return ::RegOpenKeyEx(hPar, subKey, opts, rsam, &_hKey);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::QueryInfo(LPTSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite) const
{
	return ::RegQueryInfoKey(_hKey, clss, szclass, resv, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen, sd, ftLastWrite);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::QueryValue(LPCTSTR subKey, LPTSTR data, LONG* szdata) const
{
	return ::RegQueryValue(_hKey, subKey, data, szdata);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::QueryValueEx(LPCTSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata) const
{
	return ::RegQueryValueEx(_hKey, value, resv, type, data, szdata);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::SetValue(LPCTSTR subKey, DWORD type, LPCTSTR data, DWORD szdata)
{
	return ::RegSetValue(_hKey, subKey, type, data, szdata);
}

// ----------------------------------------------------------------------------
LONG sysRegKey::SetValueEx(LPCTSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata)
{
	return ::RegSetValueEx(_hKey, value, resv, type, data, szdata);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "string.h"
#include <set>

namespace regrt
{

#define   MAXPATH 1024
#define   TLSBYPASS
#define  _FUNCSAW
#define   INMEMREG
#undef    CONFIGREG
#define   REGDBASE
#define   USELOCK
#undef    WFSPLUGIN // don't mess with jpe tokens in registry data paths

// ----------------------------------------------------------------------------
#pragma   comment(lib,    "advapi32.lib")
#if _MSC_VER == 1200
#pragma   comment(lib,    "delayimp")
#pragma   comment(linker, "/DELAYLOAD:advapi32.dll")
#endif

#define   ShowErrorMsg(a, b, c, d) d = false

namespace dsc
{
	inline void KeyPath(LPCSTR  path, BYTE type) {}
	inline void KeyPath(LPCWSTR path, BYTE type) {}
};

namespace ext
{

BOOL CloseHandle(HANDLE hObject)
{
	return ::CloseHandle(hObject);
}

LPVOID MapViewOfFile(HANDLE hMap, DWORD access, DWORD offHigh, DWORD offLow, DWORD size)
{
	return ::MapViewOfFile(hMap, access, offHigh, offLow, size);
}

BOOL UnmapViewOfFile(LPCVOID addr)
{
// CodeBlocks 10.05 included mingw version

#if __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
	BOOL   ret = ::UnmapViewOfFile((LPVOID)addr);
#else
	BOOL   ret = ::UnmapViewOfFile(addr);
#endif

	return ret;
}

}; // namespace ext

#include "../jauntePErt/utility.cpp"

// ----------------------------------------------------------------------------
typedef std::vector<astring>       astringsA;
typedef std::vector<wstring>       wstringsA;
typedef astringsA::iterator        astringAIt;
typedef wstringsA::iterator        wstringAIt;
typedef astringsA::const_iterator castringAIt;
typedef wstringsA::const_iterator cwstringAIt;

struct astriless : public std::binary_function<astring, astring, bool>
{
	bool operator()(castring& x, castring& y) const
	{
		return _stricmp(x.c_str(), y.c_str()) < 0;
	}
};

struct wstriless : public std::binary_function<wstring, wstring, bool>
{
	bool operator()(cwstring& x, cwstring& y) const
	{
		return _wcsicmp(x.c_str(), y.c_str()) < 0;
	}
};

class astringsSI : public std::set<astring, astriless> {};
class wstringsSI : public std::set<wstring, wstriless> {};

typedef astringsSI::const_iterator castringSIIt;
typedef wstringsSI::const_iterator cwstringSIIt;

typedef LONG NTSTATUS;

struct pipeData
{
	bool filReg;
	BYTE memReg;
	bool regIgnDel;
	bool regMerge;
};

typedef LONG (__stdcall *tdRegEnumKeyA)(HKEY hKey, DWORD index, LPSTR  name, DWORD sznm);
typedef LONG (__stdcall *tdRegEnumKeyW)(HKEY hKey, DWORD index, LPWSTR name, DWORD sznm);

// ----------------------------------------------------------------------------
#define   ByPassModule() false
#define   ByPassRegBeg()
#define   ByPassRegEnd()
#define   LOGREG(a, b, c, d)
#define   LOGTOINI(a, b)

LPWSTR    BtoHW(BYTE   chr, LPWSTR s);
BYTE      HtoBA(LPCSTR chr);
void      HtoBA(LPCSTR chr, BYTE*  byt, int nbr);
BYTE      HtoNA(LPCSTR chr);

void      CatKeySub(astring& key, LPCSTR  subKey);
void      CatKeySub(wstring& key, LPCWSTR subKey);

astring   CorrectPathReg(castring& pathIn);
wstring   CorrectPathReg(cwstring& pathIn);

void      CreateDirHierarchy(LPCSTR  path, SECURITY_ATTRIBUTES* sa) {}
void      CreateDirHierarchy(LPCWSTR path, SECURITY_ATTRIBUTES* sa) {}

wstring   CharToWChar(LPCSTR    astr, size_t len=0);
astring   WCharToChar(LPCWSTR   wstr, size_t len=0);
wstring   CharToWChar(castring& astr) { return CharToWChar(astr.c_str(), astr.size()); }
astring   WCharToChar(cwstring& wstr) { return WCharToChar(wstr.c_str(), wstr.size()); }

// ----------------------------------------------------------------------------
#include "../jauntePErt/portaReg.h"

pipeData  gPipeData;
regKeys   gRegKeys;
astringsA gRegExcludesA, gRegIncludesA, gRegIgnoresA, gRegIgnDelsA, gDotRegExcludesA, gDotRegIncludesA;
wstringsA gRegExcludesW, gRegIncludesW, gRegIgnoresW, gRegIgnDelsW, gDotRegExcludesW, gDotRegIncludesW;

bool      gRegCheckIgnore     =  true;
bool      gRegCheckSkip       =  true;
bool      gRegCheckTemp       =  true;
bool      gRegExcludeAll      =  false;
char      gportregA[MAXPATH]  =  "";
wchar_t   gportregW[MAXPATH]  = L"";

tdRegEnumKeyA apifRegEnumKeyA =  NULL;
tdRegEnumKeyW apifRegEnumKeyW =  NULL;

#include "../jauntePErt/portaRegLvl5.cpp" // in-memory portable registry functions
#include "../jauntePErt/portaRegLvl4.cpp" // low-level portable registry<->private profile functions
#include "../jauntePErt/portaRegLvl3.cpp" // mid-level portable registry<->private profile functions
#include "../jauntePErt/portaRegLvl1.cpp" // system registry<->portable registry top-level functions
#include "../jauntePErt/portaRegMisc.cpp" // miscellaneous portable registry support functions

}; // namespace regrt

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ByPassRegKey (HKEY hKey, LPCSTR  subKey)                { return regrt::ByPassRegKey (hKey, subKey);       }
bool ByPassRegKey (HKEY hKey, LPCWSTR subKey)                { return regrt::ByPassRegKey (hKey, subKey);       }
bool ByPassRegKey2(HKEY hKey, LPCSTR  subKey, astring& sect) { return regrt::ByPassRegKey2(hKey, subKey, sect); }
bool ByPassRegKey2(HKEY hKey, LPCWSTR subKey, wstring& sect) { return regrt::ByPassRegKey2(hKey, subKey, sect); }

tstring jpeRegKey::_regpath;

// ----------------------------------------------------------------------------
bool jpeRegKey::Init(LPCTSTR regpath, bool share)
{
	bool newreg                = _regpath != regpath;

	_regpath                   =  regpath;
	regrt::gPipeData.filReg    =  true;
	regrt::gPipeData.memReg    =  3;
	regrt::gPipeData.regIgnDel =  false;
	regrt::gPipeData.regMerge  =  false;
	regrt::gMemKeysMapd        =  false;
	regrt::gMemKeysChgd        =  false;
	regrt::gRegCheckIgnore     =  true;
	regrt::gRegCheckSkip       =  false;
	regrt::gRegCheckTemp       =  false;
#ifdef REGDBASE
	regrt::gMemKeys.DBase(share);
#endif
	strcpy(regrt::gportregA, string::toastr(regpath).c_str());
	wcscpy(regrt::gportregW, string::towstr(regpath).c_str());

	regrt::gMemKeys.clear();
	regrt::gRegKeys.clear();
	regrt::gRegKeys.Reserve(256);

#ifdef _UNICODE
	regrt::gRegIgnDelsW.clear();
	regrt::gRegExcludesW.clear();
	regrt::gRegIncludesW.clear();
	regrt::gRegIgnoresW.clear();
	regrt::gDotRegExcludesW.clear();
	regrt::gDotRegIncludesW.clear();
#else
	regrt::gRegIgnDelsA.clear();
	regrt::gRegExcludesA.clear();
	regrt::gRegIncludesA.clear();
	regrt::gRegIgnoresA.clear();
	regrt::gDotRegExcludesA.clear();
	regrt::gDotRegIncludesA.clear();
#endif

	bool okload = false;
	bool userMR = true;
	bool binary = false;
	bool regmap = regrt::MemRegLoadMap(NULL, binary);
//#ifdef REGDBASE
	if(  newreg ) regrt::gMemKeys.DeInit();
//#endif
	if( !regmap ) binary = regrt::RegProfileSet(userMR);
	if(  binary ) okload = regrt::MemRegLoadBinary(NULL, false);
	else          okload = regrt::MemRegLoadText  (NULL, false);

	if( !okload && GetFileAttributes(regpath) == 0xFFFFFFFF )
		 okload =  true;

	if( okload && regrt::gPipeData.filReg )
		regrt::MemRegCreateHierarchy(false);

	if( okload && !regrt::gPipeData.regMerge )
	{
		static LPCTSTR keyps[] = { _T("HKEY_CLASSES_ROOT"), _T("HKEY_CURRENT_CONFIG"), _T("HKEY_CURRENT_USER"), _T("HKEY_LOCAL_MACHINE"), _T("HKEY_USERS") };

		for( size_t k = 0; k < SIZEOF(keyps); k++ )
		{
#ifdef _UNICODE
			regrt::gRegIgnoresW.push_back(keyps[k]);
#else
			regrt::gRegIgnoresA.push_back(keyps[k]);
#endif
		}
	}

#ifdef REGDBASE
	if( !okload && binary && share )
		regrt::MemRegUnload(true);
#endif

	return okload;
}

// ----------------------------------------------------------------------------
void jpeRegKey::DeInit()
{
#ifdef REGDBASE
	if( regrt::gMemKeys.DBase() )
		regrt::MemRegUnload(true);
#endif
}

// ----------------------------------------------------------------------------
bool jpeRegKey::Dump(bool force)
{
#ifdef REGDBASE
	if( regrt::gMemKeys.DBase() && !force )
		return regrt::MemRegUnload(false);

	bool   dbase = regrt::gMemKeys.DBase();
	regrt::gMemKeys.DBase(false);
#endif

	bool   ret   = regrt::MemRegUnload(false);

#ifdef REGDBASE
	regrt::gMemKeys.DBase(dbase);
#endif

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::Close()
{
	LONG ret  = ERROR_SUCCESS;
	HKEY hSys = INVALID_HKEY;

	if( !CALLSYSREG(_hKey, "") )
	{
		regrt::regKey*                 kIt;
		if( regrt::GetRegKeyIt(_hKey, &kIt) ) // close the key if it's an ini key
		{
			if( kIt->hPar )                   // make sure the ini key is open
			{
				hSys = kIt->hKey;             // save off the stored key to check

				regrt::gRegKeys.Close(kIt);

				if( hSys == INVALID_HKEY )    // we're done if the key was only an ini key
					ret  =  ERROR_SUCCESS;
				else
					ret  =  ::RegCloseKey(hSys);
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::Create(HKEY hPar, LPCTSTR subKey)
{
	LONG    ret = ERROR_FILE_NOT_FOUND;
	DWORD   dispt;
	bool    inIni;
	tstring kpath;

	if( !CALLSYSRG2(hPar, subKey, kpath) )
	{
		if( _hKey = regrt::OpnRegKey2(kpath, hPar, subKey, NULL, 0, KEY_ALL_ACCESS, true, &dispt, &inIni) )
			ret   = ERROR_SUCCESS;
	}

	return  ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::CreateEx(HKEY hPar, LPCTSTR subKey, DWORD resv, LPTSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, DWORD* disp)
{
	LONG    ret = ERROR_FILE_NOT_FOUND;
	DWORD   dispt;
	bool    inIni;
	tstring kpath;

	if( !CALLSYSRG2(hPar, subKey, kpath) )
	{
		if( _hKey = regrt::OpnRegKey2(kpath, hPar, subKey, clss, opts, rsam, true, &dispt, &inIni) )
		{
			if( disp ) *disp = dispt;
			ret   = ERROR_SUCCESS;
		}
	}

	return  ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::DeleteSubKey(LPCTSTR subKey)
{
	LONG   ret  = ERROR_FILE_NOT_FOUND;
	bool   okay = regrt::DelRegKey(_hKey, subKey);
	ret =  okay ? ERROR_SUCCESS : ERROR_KEY_DELETED;
	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::DeleteValue(LPCTSTR value)
{
	LONG    ret = ERROR_FILE_NOT_FOUND;
	LPCTSTR val = value && *value ? value : (LPCTSTR)REG_DEFAULT;

	if( regrt::DelRegVal(_hKey, val) )
			ret = ERROR_SUCCESS;

	return  ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::Enum(DWORD index, LPTSTR name, DWORD sznm) const
{
	LONG ret = ERROR_FILE_NOT_FOUND;

	if( !CALLSYSREG(_hKey, _T("")) )
	{
		DWORD size = sznm;

		regrt::regKey*                 kIt;
		if( regrt::GetRegKeyIt(_hKey, &kIt) )
		{
			if( regrt::EnmRegKey(kIt, _hKey, index, name, &size, NULL, NULL, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::EnumEx(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, LPTSTR clss, DWORD* szcl, FILETIME* lastwrite) const
{
	LONG ret = ERROR_FILE_NOT_FOUND;

	if( !CALLSYSREG(_hKey, L"") )
	{
		regrt::regKey*                 kIt;
		if( regrt::GetRegKeyIt(_hKey, &kIt) )
		{
			if( lastwrite )
			{
				SYSTEMTIME st = { 1900, 1, 0, 1, 0, 0, 0, 0 };
				SystemTimeToFileTime(&st, lastwrite);
			}

			if( regrt::EnmRegKey(kIt, _hKey, index, name, sznm, clss, szcl, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::EnumValue(DWORD index, LPTSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata) const
{
	LONG ret = ERROR_FILE_NOT_FOUND;

	if( !CALLSYSREG(_hKey, L"") )
	{
		regrt::regKey*                 kIt;
		if( regrt::GetRegKeyIt(_hKey, &kIt) )
		{
			if( regrt::EnmRegVal(kIt, _hKey, index, name, sznm, type, data, szdata, ret) )
			{
				if( ret != ERROR_NO_MORE_ITEMS )
					ret  = ERROR_SUCCESS;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::Open(HKEY hPar, LPCTSTR subKey)
{
	LONG    ret = ERROR_FILE_NOT_FOUND;
	bool    inIni;
	tstring kpath;

	if( !CALLSYSRG2(hPar, subKey, kpath) )
	{
		if( _hKey = regrt::OpnRegKey2(kpath, hPar, subKey, NULL, 0, 0, false, NULL, &inIni) )
		{
			ret   = ERROR_SUCCESS;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::OpenEx(HKEY hPar, LPCTSTR subKey, DWORD opts, REGSAM rsam)
{
	LONG    ret = ERROR_FILE_NOT_FOUND;
	bool    inIni;
	tstring kpath;

	if( !CALLSYSRG2(hPar, subKey, kpath) )
	{
		if( _hKey = regrt::OpnRegKey2(kpath, hPar, subKey, NULL, opts, rsam, false, NULL, &inIni) )
		{
			ret   = ERROR_SUCCESS;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::QueryInfo(LPTSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite) const
{
	LONG ret = ERROR_FILE_NOT_FOUND;

	if( !CALLSYSREG(_hKey, _T("")) )
	{
		regrt::regKey*                 kIt;
		if( regrt::GetRegKeyIt(_hKey, &kIt) )
		{
			if( regrt::QryRegKey(kIt, _hKey, clss, szclass, subKeys, maxSubKeyLen, maxClassLen, values, maxValNameLen, maxValueLen) )
				ret = ERROR_SUCCESS;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::QueryValue(LPCTSTR subKey, LPTSTR data, LONG* szdata) const
{
	LONG    ret =  ERROR_FILE_NOT_FOUND;
	LPCTSTR val = (LPCTSTR)REG_DEFAULT;
	tstring kpath;

	if( !CALLSYSRG2(_hKey, subKey, kpath) )
	{
		DWORD size = szdata ? *szdata : 0;
		DWORD type;

		if( regrt::GetRegVal2(kpath, val, &type, (BYTE*)data, &size, ret) )
		{
			if( szdata )
			   *szdata = size;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::QueryValueEx(LPCTSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata) const
{
	LONG    ret = ERROR_FILE_NOT_FOUND;
	LPCTSTR val = value && *value ? value : (LPCTSTR)REG_DEFAULT;
	tstring kpath;

	if( !CALLSYSRG2(_hKey, _T(""), kpath) )
	{
		if( regrt::GetRegVal2(kpath, val, type, data, szdata, ret) )
		{
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::SetValue(LPCTSTR subKey, DWORD type, LPCTSTR data, DWORD szdata)
{
	LONG    ret =  ERROR_CANTWRITE;
	LPCTSTR val = (LPCTSTR)REG_DEFAULT;
	tstring kpath;

	if( !CALLSYSRG2(_hKey, subKey, kpath) )
	{
		if( szdata )
			szdata += sizeof(tchar);

		if( regrt::SetRegVal2(kpath, val, type, (CONST BYTE*)data, szdata) )
		{
			ret = ERROR_SUCCESS;
			regrt::gMemKeysChgd = true;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
LONG jpeRegKey::SetValueEx(LPCTSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata)
{
	LONG    ret = ERROR_CANTWRITE;
	LPCTSTR val = value && *value ? value : (LPCTSTR)REG_DEFAULT;
	tstring kpath;

	if( !CALLSYSRG2(_hKey, _T(""), kpath) )
	{
		if( regrt::SetRegVal2(kpath, val, type, data, szdata) )
		{
			ret = ERROR_SUCCESS;
			regrt::gMemKeysChgd = true;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPWSTR regrt::BtoHW(BYTE chr, LPWSTR s)
{
#ifdef _MSC_VER
	_asm
	{
		mov bl,    chr
		mov edi,   s
		mov al,    bl
		xor ah,    ah
		shr al,    4
		add al,    90h
		daa
		adc al,    40h
		daa
		xor ah,    ah
		mov [edi], ax
		inc edi
		inc edi
		mov al,    bl
		xor ah,    ah
		and al,    0Fh
		add al,    90h
		daa
		adc al,    40h
		daa
		xor ah,    ah
		mov [edi], ax
	}
#else
	s[0] = chr >> 4; if( s[0] < 10 ) s[0] += L'0'; else s[0] += L'A' - 10;
	s[1] = chr & 15; if( s[1] < 10 ) s[1] += L'0'; else s[1] += L'A' - 10;
#endif

	return s;
}

// ----------------------------------------------------------------------------
BYTE regrt::HtoBA(LPCSTR chr)
{
#ifdef _MSC_VER
	BYTE byt;
	_asm
	{
		mov esi, chr
		mov al,  [esi]
		add al,  40h
		cbw
		and ah,  09h
		add al,  ah
		and al,  0Fh
		mov bl,  al
		shl bl,  4
		mov al,  [esi+1]
		add al,  40h
		cbw
		and ah,  09h
		add al,  ah
		and al,  0Fh
		add bl,  al
		mov byt, bl
	}
	return  byt;
#else
	BYTE    n1 =  chr[0] <=  '9' ? chr[0] -  '0' : chr[0] -  'A' + 10;
	BYTE    n2 =  chr[1] <=  '9' ? chr[1] -  '0' : chr[1] -  'A' + 10;
	return (n1 << 4) + n2;
#endif
}

// ----------------------------------------------------------------------------
void regrt::HtoBA(LPCSTR chr, BYTE* byt, int nbr)
{
#ifdef _MSC_VER
	_asm
	{
		mov esi,   chr
		mov edi,   byt
		mov ecx,   nbr
chloop:	mov al,    [esi]
		add al,    40h
		cbw
		and ah,    09h
		add al,    ah
		and al,    0Fh
		mov bl,    al
		shl bl,    4
		mov al,    [esi+1]
		add al,    40h
		cbw
		and ah,    09h
		add al,    ah
		and al,    0Fh
		add bl,    al
		mov [edi], bl
		add esi,   3
		inc edi
		dec ecx
		jnz chloop
	}
#else
	while( nbr )
	{
		*byt = HtoBA(chr);
		chr += 3;
		byt++;
		nbr--;
	}
#endif
}

// ----------------------------------------------------------------------------
BYTE regrt::HtoNA(LPCSTR chr)
{
#ifdef _MSC_VER
	BYTE byt;
	_asm
	{
		mov esi, chr
		mov al,  [esi]
		add al,  40h
		cbw
		and ah,  09h
		add al,  ah
		and al,  0Fh
		mov byt, al
	}
	return  byt;
#else
	BYTE   n1 = chr[0] <=  '9' ? chr[0] -  '0' : chr[0] -  'A' + 10;
	return n1;
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring regrt::CorrectPathReg(castring& pathIn)
{
	static LPCSTR bad [] = { "\\\\" };
	static LPCSTR good[] = { "\\",  };

	size_t  i;
	astring str = pathIn;

	for( size_t s = 0; s < SIZEOF(bad); s++ )
	{
		while( (i = str.find(bad[s])) != astring::npos )
			str.replace(i, strlen(bad[s]), good[s]);
	}

	return str;
}

// ----------------------------------------------------------------------------
wstring regrt::CorrectPathReg(cwstring& pathIn)
{
	static LPCWSTR bad [] = { L"\\\\" };
	static LPCWSTR good[] = { L"\\",  };

	size_t  i;
	wstring str = pathIn;

	for( size_t s = 0; s < SIZEOF(bad); s++ )
	{
		while( (i = str.find(bad[s])) != wstring::npos )
			str.replace(i, wcslen(bad[s]), good[s]);
	}

	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring regrt::CharToWChar(LPCSTR astr, size_t len)
{
	wstring ret;
	ret.resize(len ? len : strlen(astr));
	wstring::iterator it = ret.begin(), end = ret.end();
	for ( ; it != end; ++it, astr++ )   *it = (WCHAR)(UCHAR)*astr;
	return  ret;
}

// ----------------------------------------------------------------------------
astring regrt::WCharToChar(LPCWSTR wstr, size_t len)
{
	astring ret;
	ret.resize(len ? len : wcslen(wstr));
	astring::iterator it = ret.begin(), end = ret.end();
	for ( ; it != end; ++it, wstr++ )   *it = (UCHAR)*wstr;
	return  ret;
}

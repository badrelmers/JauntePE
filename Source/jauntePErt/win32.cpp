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

// Code for the generic portablization and logging functions of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef   _MSC_VER
#ifndef  _USENTDDK

#undef    WIN32_NO_STATUS // so ntstatus does define the nt status macros
#include <winternl.h>
#include <ntstatus.h>

#endif // _USENTDDK

#else  // _MSC_VER

typedef   LONG NTSTATUS;
#define   STATUS_SUCCESS               ((NTSTATUS)0x00000000L)
#define   STATUS_NO_MORE_FILES         ((NTSTATUS)0x80000006L)
#define   STATUS_OBJECT_NAME_NOT_FOUND ((NTSTATUS)0xC0000034L)

#ifndef  _USERNTDDK

//#include "winternl.h"

#ifndef   UNICODE_STRING
struct    UNICODE_STRING
{
    USHORT Length;
    USHORT MaximumLength;
    PWSTR  Buffer;
};
#endif

#ifndef   PUNICODE_STRING
typedef    UNICODE_STRING* PUNICODE_STRING;
#endif

#ifndef   OBJECT_ATTRIBUTES
struct    OBJECT_ATTRIBUTES
{
	ULONG           Length;
	HANDLE          RootDirectory;
	PUNICODE_STRING ObjectName;
	ULONG           Attributes;
	PVOID           SecurityDescriptor;
	PVOID           SecurityQualityOfService;
};
#endif

#ifndef   POBJECT_ATTRIBUTES
typedef    OBJECT_ATTRIBUTES* POBJECT_ATTRIBUTES;
#endif

#ifndef   IO_STATUS_BLOCK
struct    IO_STATUS_BLOCK
{
	union
	{
		NTSTATUS Status;
		PVOID    Pointer;
	};

    ULONG_PTR Information;
};
#endif

#ifndef   PIO_STATUS_BLOCK
typedef    IO_STATUS_BLOCK* PIO_STATUS_BLOCK;
#endif

#ifndef   PIO_APC_ROUTINE
typedef   VOID (NTAPI* PIO_APC_ROUTINE)(IN PVOID ApcContext, IN PIO_STATUS_BLOCK IoStatusBlock, IN ULONG Reserved);
#endif

#endif // _USERNTDDK
#endif // _MSC_VER

#include <shlwapi.h>
#include <shlobj.h>

#ifndef   CSIDL_PROFILE
#define   CSIDL_PROFILE 0x0028
#endif

#ifdef _REGPLUGIN
#ifdef _WFSPLUGIN
#define JUSTCALLNTDLL gCallSyst || gByPassNTD || gByPassReg || gByPassWFS
#else
#define JUSTCALLNTDLL gCallSyst || gByPassNTD || gByPassReg
#endif
#else
#ifdef _WFSPLUGIN
#define JUSTCALLNTDLL gCallSyst || gByPassNTD || gByPassWFS
#else
#define JUSTCALLNTDLL gCallSyst || gByPassNTD
#endif
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// The BLDFROMAW define is meant to eventually allow only one "version" of the
// code to be kept, since right now there needs to be both ANSI (A) and Unicode (W)
// versions of a given function. The define allows a separate, TCHAR-based
// version of each function to be built and kept around until all the code is
// finally TCHAR-based and then the define can be turned on.

// Don't use the BLDFROMAW define until all of the "sub-files" have been converted
// to use TCHAR, et.al. as of now, only the "misc" file has any code of this sort,
// and it's now way out of date.

//#define BLDFROMAW

//#include "fakeDrvs.h" // why is this here? it isn't needed here and causes problems

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
enum   jkvType
{
	jkvBool = 0,
	jkvByte,
	jkvColor,
	jkvDword,
	jkvInt,
	jkvAStr,
	jkvWord,
	jkvWStr
};

struct jpeKeyVal
{
	jkvType typ;
	LPCSTR  str;
	void*   val;
};

#ifdef TIMEFUNCS

class funcKey
{
public:
	astring name;

	bool operator==(const funcKey& p) const
	{
		return _stricmp(name.c_str(), p.name.c_str()) == 0;
	}

	bool operator< (const funcKey& p) const
	{
		return _stricmp(name.c_str(), p.name.c_str()) <  0;
	}
};

class funcTime
{
public:
	LONG     calls; // # of calls made to a func
	LONG     redir; // # of calls made to a func that were redirected
	LONG     times; // total time (ms) taken by all calls made to a func
//	ULONG    start; // time (ms) first call to a func was made
	FILETIME start; // time first call to a func was made
};

class funcTimes : public std::map<funcKey, funcTime>
{
public:
#ifdef USELOCK
	inline void Lock  () { lock.Lock();   }
	inline void Unlock() { lock.Unlock(); }

private:
	utl::CritSect lock;
#else
	inline void Lock  () {}
	inline void Unlock() {}
#endif
};

typedef funcTimes::iterator        funcTimeIt;
typedef funcTimes::const_iterator cfuncTimeIt;
typedef funcTimes::value_type      funcTimeVT;

#endif // TIMEFUNCS

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _MODBUILD
fnline void GetCaller();
void        SetCaller(HMODULE hModule);
bool        ByPassModule();
#else
fnline void GetCaller() {}
fnline void SetCaller(HMODULE hModule) {}
fnline bool ByPassModule() { return false; }
#endif

inline bool ByPass(const astringsA& exc, const astringsA& inc, LPCSTR str, bool ifEmpty);
bool        MakeHook(LPCSTR apiFunc, HMODULE hModule=NULL, bool useAnsi=true, bool init=true);

#ifdef _LOGBUILD
#define     GETCALLER() GetCaller()
void        LogCaller();
#else
#define     GETCALLER()
#define     LogCaller()
#endif

#ifdef USELOCK
inline void LockDiscovery();
inline void UnlockDiscovery();
void        BegSerialize(LPCSTR name, void* pBeg);
#define     BEGSERIALIZE(name, p) bool redirCall = false; BegSerialize(name, (void*)p)
#ifdef TIMEFUNCS
void        EndSerialize(LPCSTR name, bool redirCall);
#define     ENDSERIALIZE(name) EndSerialize(name, redirCall)
#define     CALLREDIRD() redirCall = true
#else  // TIMEFUNCS
void        EndSerialize();
#define     ENDSERIALIZE(name) EndSerialize()
#define     CALLREDIRD()
#endif // TIMEFUNCS
#else  // USELOCK
#define     LockDiscovery()
#define     UnlockDiscovery()
#define     BegSerialize()
#define     BEGSERIALIZE(name, p)
#define     EndSerialize()
#define     ENDSERIALIZE(name)
#define     CALLREDIRD()
#endif // USELOCK

        wstring  CharToWChar(LPCSTR    astr, size_t len=0);
        astring  WCharToChar(LPCWSTR   wstr, size_t len=0);
inline  wstring  CharToWChar(castring& astr) { return CharToWChar(astr.c_str(), astr.size()); }
inline  astring  WCharToChar(cwstring& wstr) { return WCharToChar(wstr.c_str(), wstr.size()); }
/*
        wstring& CharToWChar(LPCSTR    astr, wstring& ret, size_t len=0);
        astring& WCharToChar(LPCWSTR   wstr, astring& ret, size_t len=0);
inline  wstring& CharToWChar(castring& astr, wstring& ret) { return CharToWChar(astr.c_str(), ret, astr.size()); }
inline  astring& WCharToChar(cwstring& wstr, astring& ret) { return WCharToChar(wstr.c_str(), ret, wstr.size()); }

inline  wstring  CharToWChar(LPCSTR    astr, size_t len=0) { wstring ret = CharToWChar(astr, ret, len); return ret; }
inline  astring  WCharToChar(LPCWSTR   wstr, size_t len=0) { astring ret = WCharToChar(wstr, ret, len); return ret; }
inline  wstring  CharToWChar(castring& astr)               { return CharToWChar(astr.c_str(), astr.size()); }
inline  astring  WCharToChar(cwstring& wstr)               { return WCharToChar(wstr.c_str(), wstr.size()); }
*/
void    CreateDirHierarchy(LPCSTR  path, SECURITY_ATTRIBUTES* sa);
void    CreateDirHierarchy(LPCWSTR path, SECURITY_ATTRIBUTES* sa);

astring Detokenize(LPCSTR  drv, LPCSTR  adir, LPCSTR  fnm, LPCSTR  pid, LPCSTR  pdt, LPCSTR  ptm, astring& str);
wstring Detokenize(LPCWSTR drv, LPCWSTR adir, LPCWSTR fnm, LPCWSTR pid, LPCWSTR pdt, LPCWSTR ptm, wstring& str);

size_t  GetFullPathA(LPCSTR  iniDir, LPCSTR  pathIn, LPSTR  pathOut);
size_t  GetFullPathW(LPCWSTR iniDir, LPCWSTR pathIn, LPWSTR pathOut);

astring GetIniSect(castring& sect);
wstring GetIniSect(cwstring& sect);
void    GetIniSectVals(LPCSTR sect, jpeKeyVal* jkvs, size_t     njkvs);
void    GetIniSectVals(LPCSTR sect, astringsA& keys, astringsA& vals);

void    InitMakeListLC( astringsA& lst);
void    InitMakeListW (castringsA& lstA, wstringsA& lstW);

bool    IsDevicePath(LPCSTR  path);
bool    IsDevicePath(LPCWSTR path);

inline  DWORD PathAttrs (LPCSTR  path, bool devCheck=true);
inline  DWORD PathAttrs (LPCWSTR path, bool devCheck=true);
inline  bool  PathExists(LPCSTR  path, bool devCheck=true);
inline  bool  PathExists(LPCWSTR path, bool devCheck=true);
void          PathSecure(LPCSTR  path);
void          PathSecure(LPCWSTR path);

namespace wfs
{
bool UnChangePath(LPSTR  path, bool stupidMS, DWORD buflen, DWORD& reqlen);
bool UnChangePath(LPWSTR path, bool stupidMS, DWORD buflen, DWORD& reqlen);
};

#ifdef BASICLOG
namespace prt
{
#ifdef _JPEANSI
void Init(bool skipIni, const pipeData& pipedata, astring& name, astrings& log);
void InitLog(const astring& ttl, const astring& allmsg, const astringsA& list, bool all, bool some, astrings& log);
#else
void Init(bool skipIni, const pipeData& pipedata, astring& name, wstrings& log);
void InitLog(const wstring& ttl, const wstring& allmsg, const wstringsA& list, bool all, bool some, wstrings& log);
#endif
};
#endif

#ifdef _JPEANSI
#ifdef _LOGBUILD
void    SetPrfA(bool skipIni, LPCSTR sect, bool reg, LPCSTR ino, bool& redirect, LPSTR iniOut1, LPSTR iniOut2, LPSTR datOut, astringsA& excsA, astringsA& incsA, astringsA& ignsA, LPSTR profLog);
void    SetPrfW(LPCSTR profileA, LPWSTR profileW);
#else
void    SetPrfA(bool skipIni, LPCSTR sect, bool reg, LPCSTR ino, bool& redirect, LPSTR iniOut1, LPSTR iniOut2, LPSTR datOut, astringsA& excsA, astringsA& incsA, astringsA& ignsA);
void    SetPrfW(LPCSTR profileA, LPWSTR profileW);
#endif
#else // _JPEANSI
#ifdef _LOGBUILD
void    SetPrfA(bool skipIni, LPCWSTR sect, bool reg, LPCWSTR ino, bool& redirect, LPWSTR iniOut1, LPWSTR iniOut2, LPWSTR datOut, astringsA& excsA, astringsA& incsA, astringsA& ignsA, LPWSTR profLog);
void    SetPrfW(LPCWSTR profileW, LPSTR profileA);
#else
void    SetPrfA(bool skipIni, LPCWSTR sect, bool reg, LPCWSTR ino, bool& redirect, LPWSTR iniOut1, LPWSTR iniOut2, LPWSTR datOut, astringsA& excsA, astringsA& incsA, astringsA& ignsA);
void    SetPrfW(LPCWSTR profileW, LPSTR profileA);
#endif
#endif // _JPEANSI

#ifdef _LOGBUILD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void    LogIt(LPCSTR  str, HKEY hKey, LPCSTR  other, bool indent);
void    LogIt(LPCSTR  str, HKEY hKey, LPCWSTR other, bool indent);
void    LogIt(LPCWSTR str, HKEY hKey, LPCWSTR other, bool indent);
void    LogIt(LPCSTR  str, HKEY hKey, LPCVOID other, bool indent, bool ansi);

void    LogIt(LPCSTR  str, HWND hWnd, LPCSTR  other, bool indent);
void    LogIt(LPCSTR  str, HWND hWnd, LPCWSTR other, bool indent);
void    LogIt(LPCWSTR str, HWND hWnd, LPCWSTR other, bool indent);

LONG    LogRet(LONG ret);
BOOL    LogRet(BOOL ret);

//moved these to main.cpp
//void    LogToIni(LPCSTR  msg, bool indent=true);
//void    LogToIni(LPCWSTR msg, bool indent=true);
#endif

#ifdef _LOGBUILD
#define LOGRET(ret)        LogRet(ret)
#else
#define LOGRET(ret)
#endif

#ifdef _LOGBUILD
#define LOGERR(ret, err)   LogRet(ret, err)
#else
#define LOGERR(ret, err)
#endif

#ifdef _LOGREG
#define LOGREG(l, h, s, i) LogIt(l, (HKEY)h, s, i)
#else
#define LOGREG(l, h, s, i)
#endif

#ifdef _LOGREG
#define LOGREGAW(l, h, s, i, a) LogIt(l, (HKEY)h, s, i, a)
#else
#define LOGREGAW(l, h, s, i, a)
#endif

#ifdef _LOGWFS
#define LOGWFS(l, s, i)    LogIt(l, (HKEY)NULL, s, i)
#else
#define LOGWFS(l, s, i)
#endif

#ifdef _LOGMISC
#define LOGMIS(l, s, i)    LogIt(l, (HKEY)NULL, s, i)
#else
#define LOGMIS(l, s, i)
#endif

#ifdef _LOGIDENT
#define LOGWID(l, h, s, i) LogIt(l, (HWND)h, s, i)
#else
#define LOGWID(l, h, s, i)
#endif

#ifdef _LOGGETS
#define LOGGET(m, i)       LogToIni(m, i)
#else
#define LOGGET(m, i)
#endif

#ifdef _LOGBUILD
#define LOGANY(m, i)       LogToIni(m, i)
#else
#define LOGANY(m, i)
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
/*
CHAR      gregprf1A[MAXPATH] =  "";
WCHAR     gregprf1W[MAXPATH] = L"";

CHAR      gregprf2A[MAXPATH] =  "";
WCHAR     gregprf2W[MAXPATH] = L"";

CHAR      gportregA[MAXPATH] =  "";
WCHAR     gportregW[MAXPATH] = L"";

CHAR      gwfsprf1A[MAXPATH] =  "";
WCHAR     gwfsprf1W[MAXPATH] = L"";

CHAR      gwfsprf2A[MAXPATH] =  "";
WCHAR     gwfsprf2W[MAXPATH] = L"";

CHAR      gportwfsA[MAXPATH] =  "";
WCHAR     gportwfsW[MAXPATH] = L"";

#ifdef _LOGBUILD
CHAR      gproflogA[MAXPATH] =  "";
WCHAR     gproflogW[MAXPATH] = L"";
#endif*/

// NOTE: not initing MAXPATH arrays (in all cpps) saves 30KB for gcc/mingw64 built 'min' dll

CHAR      gregprf1A[MAXPATH];
WCHAR     gregprf1W[MAXPATH];

CHAR      gregprf2A[MAXPATH];
WCHAR     gregprf2W[MAXPATH];

CHAR      gportregA[MAXPATH];
WCHAR     gportregW[MAXPATH];

CHAR      gwfsprf1A[MAXPATH];
WCHAR     gwfsprf1W[MAXPATH];

CHAR      gwfsprf2A[MAXPATH];
WCHAR     gwfsprf2W[MAXPATH];

CHAR      gportwfsA[MAXPATH];
WCHAR     gportwfsW[MAXPATH];

#ifdef _LOGBUILD
CHAR      gproflogA[MAXPATH];
WCHAR     gproflogW[MAXPATH];
#endif

#ifdef _LOGBUILD
bool      gLogIt = true;
#else
bool      gLogIt = false;
#endif

int       glogToIni       = 0;
bool      gHookAll        = true;
bool      gModGetCaller   = true;
bool      gRegExcludeAll  = false;
bool      gRegCheckSkip   = true;
bool      gRegCheckIgnore = true;
bool      gRegCheckTemp   = true;
bool      gRegCheckToken  = true;
bool      gWFSExcludeAll  = false;
bool      gWFSCheckSkip   = true;
bool      gWFSCheckIgnore = true;
bool      gSecureDelete   = false;

#ifdef TIMEFUNCS
funcTimes gFuncTimes;
#endif

//#if defined(REGPLUGIN) || defined(WFSPLUGIN)
astringsA gHokIncludesA, gHokExcludesA, gHCSIncludesA, gHCSExcludesA;
wstringsA gHokIncludesW, gHokExcludesW, gHCSIncludesW, gHCSExcludesW;

astringsA gIniIncludesA, gIniExcludesA, gICSIncludesA, gICSExcludesA;
wstringsA gIniIncludesW, gIniExcludesW, gICSIncludesW, gICSExcludesW;
//#endif

#ifdef _MODBUILD
#if defined(REGPLUGIN) || defined(WFSPLUGIN)
astringsA gModIncludesA, gModExcludesA, gMCSIncludesA, gMCSExcludesA;
wstringsA gModIncludesW, gModExcludesW, gMCSIncludesW, gMCSExcludesW;
#endif
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// For 9x-targeted builds
// ----------------------------------------------------------------------------
#define ntCopyFileW                   CopyFileW
#define ntCreateDirectoryW            CreateDirectoryW
#define ntCreateDirectoryExW          CreateDirectoryExW
#define ntCreateFileW                 CreateFileW
#define ntFindFirstFileW              FindFirstFileW
#define ntFindNextFileW               FindNextFileW
#define ntFindResourceW               FindResourceW
#define ntGetBinaryTypeA              GetBinaryTypeA
#define ntGetBinaryTypeW              GetBinaryTypeW
#define ntGetCurrentDirectoryW        GetCurrentDirectoryW
#define ntGetFileAttributesW          GetFileAttributesW
#define ntGetFullPathNameW            GetFullPathNameW
#define ntGetModuleFileNameW          GetModuleFileNameW
#define ntGetShortPathNameW           GetShortPathNameW
#define ntGetPrivateProfileIntW       GetPrivateProfileIntW
#define ntGetPrivateProfileSectionW   GetPrivateProfileSectionW
#define ntGetPrivateProfileStringW    GetPrivateProfileStringW
#define ntGetProcessTimes             GetProcessTimes
#define ntGetWindowsDirectoryW        GetWindowsDirectoryW
#define ntWritePrivateProfileSectionW WritePrivateProfileSectionW
#define ntWritePrivateProfileStringW  WritePrivateProfileStringW

#define ntCallWindowProcW             CallWindowProcW
#define ntDefWindowProcW              DefWindowProcW
#define ntGetWindowTextW              GetWindowTextW
#define ntMessageBoxW                 MessageBoxW
#define ntSetWindowsHookExW           SetWindowsHookExW
#define ntSetWindowLongW              SetWindowLongW

#ifdef _TGT9x
#ifdef _WINNT
// ----------------------------------------------------------------------------
#undef  ntCopyFileW
#undef  ntCreateDirectoryW
#undef  ntCreateDirectoryExW
#undef  ntCreateFileW
#undef  ntFindFirstFileW
#undef  ntFindNextFileW
#undef  ntFindResourceW
#undef  ntGetBinaryTypeA
#undef  ntGetBinaryTypeW
#undef  ntGetCurrentDirectoryW
#undef  ntGetFileAttributesW
#undef  ntGetFullPathNameW
#undef  ntGetModuleFileNameW
#undef  ntGetShortPathNameW
#undef  ntGetPrivateProfileIntW
#undef  ntGetPrivateProfileSectionW
#undef  ntGetPrivateProfileStringW
#undef  ntGetProcessTimes
#undef  ntGetWindowsDirectoryW
#undef  ntWritePrivateProfileSectionW
#undef  ntWritePrivateProfileStringW

#undef  ntCallWindowProcW
#undef  ntDefWindowProcW
#undef  ntGetWindowTextW
#undef  ntMessageBoxW
#undef  ntSetWindowsHookExW
#undef  ntSetWindowLongW

#define ntCopyFileW                   gCopyFileW
#define ntCreateDirectoryW            gCreateDirectoryW
#define ntCreateDirectoryExW          gCreateDirectoryExW
#define ntCreateFileW                 gCreateFileW
#define ntFindFirstFileW              gFindFirstFileW
#define ntFindNextFileW               gFindNextFileW
#define ntFindResourceW               gFindResourceW
#define ntGetBinaryTypeA              gGetBinaryTypeA
#define ntGetBinaryTypeW              gGetBinaryTypeW
#define ntGetCurrentDirectoryW        gGetCurrentDirectoryW
#define ntGetFileAttributesW          gGetFileAttributesW
#define ntGetFullPathNameW            gGetFullPathNameW
#define ntGetModuleFileNameW          gGetModuleFileNameW
#define ntGetShortPathNameW           gGetShortPathNameW
#define ntGetPrivateProfileIntW       gGetPrivateProfileIntW
#define ntGetPrivateProfileSectionW   gGetPrivateProfileSectionW
#define ntGetPrivateProfileStringW    gGetPrivateProfileStringW
#define ntGetProcessTimes             gGetProcessTimes
#define ntGetWindowsDirectoryW        gGetWindowsDirectoryW
#define ntWritePrivateProfileSectionW gWritePrivateProfileSectionW
#define ntWritePrivateProfileStringW  gWritePrivateProfileStringW

#define ntCallWindowProcW             gCallWindowProcW
#define ntDefWindowProcW              gDefWindowProcW
#define ntGetWindowTextW              gGetWindowTextW
#define ntMessageBoxW                 gMessageBoxW
#define ntSetWindowsHookExW           gSetWindowsHookExW
#define ntSetWindowLongW              gSetWindowLongW

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef BOOL  (__stdcall *tdCopyFileW)(LPCWSTR oldFileName, LPCWSTR newFileName, BOOL failIfExists);
typedef BOOL  (__stdcall *tdCreateDirectoryW)(LPCWSTR pathName, SECURITY_ATTRIBUTES* sa);
typedef BOOL  (__stdcall *tdCreateDirectoryExW)(LPCWSTR tempName, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa);
typedef HNDL  (__stdcall *tdCreateFileW)(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate);
typedef HNDL  (__stdcall *tdFindFirstFileW)(LPCWSTR fileName, WIN32_FIND_DATAW* findFileData);
typedef BOOL  (__stdcall *tdFindNextFileW)(HANDLE hFindFile, WIN32_FIND_DATAW* findFileData);
typedef HRSRC (__stdcall *tdFindResourceW)(HMODULE hModule, LPCWSTR name, LPCWSTR type);
typedef BOOL  (__stdcall *tdGetBinaryTypeA)(LPCSTR  fileName, DWORD* fileType);
typedef BOOL  (__stdcall *tdGetBinaryTypeW)(LPCWSTR fileName, DWORD* fileType);
typedef DWRD  (__stdcall *tdGetCurrentDirectoryW)(DWORD buflen, LPWSTR buffer);
typedef DWRD  (__stdcall *tdGetFileAttributesW)(LPCWSTR fileName);
typedef DWRD  (__stdcall *tdGetFullPathNameW)(LPCWSTR fileName, DWORD bufLen, LPWSTR path, LPWSTR* filePart);
typedef DWRD  (__stdcall *tdGetModuleFileNameW)(HMODULE hModule, LPWSTR fileName, DWORD size);
typedef DWRD  (__stdcall *tdGetShortPathNameW)(LPCWSTR longPath, LPWSTR shortPath, DWORD buflen);
typedef UINT  (__stdcall *tdGetPrivateProfileIntW)(LPCWSTR sect, LPCWSTR key, INT def, LPCWSTR iniFile);
typedef DWRD  (__stdcall *tdGetPrivateProfileSectionW)(LPCWSTR sect, LPWSTR str, DWORD size, LPCWSTR iniFile);
typedef DWRD  (__stdcall *tdGetPrivateProfileStringW)(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size, LPCWSTR iniFile);
typedef BOOL  (__stdcall *tdGetProcessTimes)(HANDLE hProcess, LPFILETIME createTime, LPFILETIME exitTime, LPFILETIME kernelTime, LPFILETIME userTime);
typedef UINT  (__stdcall *tdGetWindowsDirectoryW)(LPWSTR buffer, UINT size);
typedef BOOL  (__stdcall *tdWritePrivateProfileSectionW)(LPCWSTR sect, LPCWSTR str, LPCWSTR iniFile);
typedef BOOL  (__stdcall *tdWritePrivateProfileStringW)(LPCWSTR sect, LPCWSTR key, LPCWSTR str, LPCWSTR iniFile);

typedef LRES  (__stdcall *tdCallWindowProcW)(WNDPROC lpPrevWndFunc, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
typedef LRES  (__stdcall *tdDefWindowProcW)(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
typedef int   (__stdcall *tdGetWindowTextW)(HWND hWnd, LPWSTR lpString, int nMaxCount);
typedef int   (__stdcall *tdMessageBoxW)(HWND hWnd, LPCWSTR text, LPCWSTR caption, UINT type);
typedef HHOOK (__stdcall *tdSetWindowsHookExW)(int idHook, HOOKPROC lpfn, HINSTANCE hMod, DWORD dwThreadId);
typedef LONG  (__stdcall *tdSetWindowLongW)(HWND hWnd, int nIndex, LONG dwNewLong);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall myCopyFileW(LPCWSTR oldFileName, LPCWSTR newFileName, BOOL failIfExists)
{
	return CopyFileA(WCharToChar(oldFileName).c_str(), WCharToChar(newFileName).c_str(), failIfExists);
}

// ----------------------------------------------------------------------------
BOOL __stdcall myCreateDirectoryW(LPCWSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	return CreateDirectoryA(WCharToChar(pathName).c_str(), sa);
}

// ----------------------------------------------------------------------------
BOOL __stdcall myCreateDirectoryExW(LPCWSTR tempName, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	return CreateDirectoryExA(WCharToChar(tempName).c_str(), WCharToChar(pathName).c_str(), sa);
}

// ----------------------------------------------------------------------------
HANDLE __stdcall myCreateFileW(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate)
{
	return CreateFileA(WCharToChar(fileName).c_str(), access, share, sa, disp, attrs, hTemplate);
}

// ----------------------------------------------------------------------------
void myFindFileAtoW(WIN32_FIND_DATAW* findFileData, WIN32_FIND_DATAA& afindFileData)
{
	if( !findFileData ) return;

	findFileData->dwFileAttributes = afindFileData.dwFileAttributes;
	findFileData->ftCreationTime   = afindFileData.ftCreationTime;
	findFileData->ftLastAccessTime = afindFileData.ftLastAccessTime;
	findFileData->ftLastWriteTime  = afindFileData.ftLastWriteTime;
	findFileData->nFileSizeHigh    = afindFileData.nFileSizeHigh;
	findFileData->nFileSizeLow     = afindFileData.nFileSizeLow;
	findFileData->dwReserved0      = afindFileData.dwReserved0;
	findFileData->dwReserved1      = afindFileData.dwReserved1;

	if( *afindFileData.cFileName )
		wcscpy(findFileData->cFileName,
			CharToWChar(afindFileData.cFileName).c_str());
	else
		*findFileData->cFileName = L'\0';

	if( *afindFileData.cAlternateFileName )
		wcscpy(findFileData->cAlternateFileName,
			CharToWChar(afindFileData.cAlternateFileName).c_str());
	else
		*findFileData->cAlternateFileName = L'\0';
}

// ----------------------------------------------------------------------------
HANDLE __stdcall myFindFirstFileW(LPCWSTR fileName, WIN32_FIND_DATAW* findFileData)
{
	WIN32_FIND_DATAA afindFileData;
	HANDLE ret = FindFirstFileA(WCharToChar(fileName).c_str(), &afindFileData);

	if( ret != INVALID_HANDLE_VALUE )
		myFindFileAtoW(findFileData, afindFileData);

	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall myFindNextFileW(HANDLE hFindFile, WIN32_FIND_DATAW* findFileData)
{
	WIN32_FIND_DATAA afindFileData;
	BOOL ret = FindNextFile(hFindFile, &afindFileData);

	if( ret )
		myFindFileAtoW(findFileData, afindFileData);

	return ret;
}

// ----------------------------------------------------------------------------
HRSRC __stdcall myFindResourceW(HMODULE hModule, LPCWSTR name, LPCWSTR type)
{
	return FindResourceA(hModule, WCharToChar(name).c_str(), WCharToChar(type).c_str());
}

// ----------------------------------------------------------------------------
BOOL __stdcall myGetBinaryTypeA(LPCSTR fileName, DWORD* fileType)
{
//	CHAR   ext[MAXPATH] = "";
	CHAR   ext[MAXPATH];
	_splitpath(fileName, NULL, NULL, NULL, ext);
	BOOL   exe = _stricmp(ext, ".exe") == 0 || _stricmp(ext, ".dll") == 0;
	if(    exe && fileType ) *fileType = SCS_32BIT_BINARY;
	return exe;
}

// ----------------------------------------------------------------------------
BOOL __stdcall myGetBinaryTypeW(LPCWSTR fileName, DWORD* fileType)
{
//	WCHAR  ext[MAXPATH] = L"";
	WCHAR  ext[MAXPATH];
	_wsplitpath(fileName, NULL, NULL, NULL, ext);
	BOOL   exe = _wcsicmp(ext, L".exe") == 0 || _wcsicmp(ext, L".dll") == 0;
	if(    exe && fileType ) *fileType = SCS_32BIT_BINARY;
	return exe;
}

// ----------------------------------------------------------------------------
DWORD __stdcall myGetCurrentDirectoryW(DWORD buflen, LPWSTR buffer)
{
	CHAR   abuffer[MAXPATH];
	DWORD  ret = GetCurrentDirectoryA(SIZEOF(abuffer), abuffer);
	wcsncpy(buffer, CharToWChar(abuffer).c_str(), buflen);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall myGetFileAttributesW(LPCWSTR fileName)
{
	return GetFileAttributesA(WCharToChar(fileName).c_str());
}

// ----------------------------------------------------------------------------
DWORD __stdcall myGetFullPathNameW(LPCWSTR fileName, DWORD bufLen, LPWSTR path, LPWSTR* filePart)
{
	CHAR*  afilePart;
	CHAR   apath[MAXPATH];
	DWORD  ret = GetFullPathNameA(WCharToChar(fileName).c_str(), SIZEOF(apath), apath, &afilePart);
	wcscpy(path, CharToWChar(apath).c_str());
	*filePart  = (LPWSTR)afilePart;
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall myGetModuleFileNameW(HMODULE hModule, LPWSTR fileName, DWORD size)
{
	CHAR   afileName[MAXPATH];
	DWORD  ret = GetModuleFileNameA(hModule, afileName, SIZEOF(afileName));
	wcsncpy(fileName, CharToWChar(afileName).c_str(), size);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall myGetShortPathNameW(LPCWSTR longPath, LPWSTR shortPath, DWORD buflen)
{
	CHAR   ashortPath[MAXPATH];
	DWORD  ret = GetShortPathNameA(WCharToChar(longPath).c_str(), ashortPath, SIZEOF(ashortPath));
	wcsncpy(shortPath, CharToWChar(ashortPath).c_str(), buflen);
	return ret;
}

// ----------------------------------------------------------------------------
UINT __stdcall myGetPrivateProfileIntW(LPCWSTR sect, LPCWSTR key, INT def, LPCWSTR iniFile)
{
	return GetPrivateProfileIntA(
				sect    ? WCharToChar(sect).c_str()    : NULL,
				key     ? WCharToChar(key).c_str()     : NULL,
				def,
				iniFile ? WCharToChar(iniFile).c_str() : NULL);
}

// ----------------------------------------------------------------------------
DWORD __stdcall myGetPrivateProfileSectionW(LPCWSTR sect, LPWSTR str, DWORD size, LPCWSTR iniFile)
{
	CHAR*  astr = str && size ? new CHAR[size+1]             : NULL;
	DWORD  ret  = GetPrivateProfileSectionA(
					sect      ? WCharToChar(sect).c_str()    : NULL,
					astr,
					size,
					iniFile   ? WCharToChar(iniFile).c_str() : NULL);
	if( astr )
	{
		wcsncpy(str, CharToWChar(astr).c_str(), size);
		delete [] astr;
	}

	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall myGetPrivateProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size, LPCWSTR iniFile)
{
	CHAR*  astr = str && size ? new CHAR[size+1]             : NULL;
	DWORD  ret  = GetPrivateProfileStringA(
					sect      ? WCharToChar(sect).c_str()    : NULL,
					key       ? WCharToChar(key).c_str()     : NULL,
					def       ? WCharToChar(def).c_str()     : NULL,
					astr,
					size,
					iniFile   ? WCharToChar(iniFile).c_str() : NULL);
	if( astr )
	{
		wcsncpy(str, CharToWChar(astr).c_str(), size);
		delete [] astr;
	}

	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall myGetProcessTimes(HANDLE hProcess, LPFILETIME createTime, LPFILETIME exitTime, LPFILETIME kernelTime, LPFILETIME userTime)
{
	GetSystemTimeAsFileTime(createTime);
	exitTime->dwLowDateTime  = kernelTime->dwLowDateTime  = userTime->dwLowDateTime  = 0;
	exitTime->dwHighDateTime = kernelTime->dwHighDateTime = userTime->dwHighDateTime = 0;
	return FALSE;
}

// ----------------------------------------------------------------------------
UINT __stdcall myGetWindowsDirectoryW(LPWSTR buffer, UINT size)
{
	CHAR   abuffer[MAXPATH];
	UINT   ret = GetWindowsDirectoryA(abuffer, SIZEOF(abuffer));
	wcsncpy(buffer, CharToWChar(abuffer).c_str(), size);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall myWritePrivateProfileSectionW(LPCWSTR sect, LPCWSTR str, LPCWSTR iniFile)
{
	return WritePrivateProfileSectionA(
				sect    ? WCharToChar(sect).c_str()    : NULL,
				str     ? WCharToChar(str).c_str()     : NULL,
				iniFile ? WCharToChar(iniFile).c_str() : NULL);
}

// ----------------------------------------------------------------------------
BOOL __stdcall myWritePrivateProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR str, LPCWSTR iniFile)
{
	return WritePrivateProfileStringA(
				sect    ? WCharToChar(sect).c_str()    : NULL,
				key     ? WCharToChar(key).c_str()     : NULL,
				str     ? WCharToChar(str).c_str()     : NULL,
				iniFile ? WCharToChar(iniFile).c_str() : NULL);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT __stdcall myCallWindowProcW(WNDPROC lpPrevWndFunc, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return CallWindowProcA(lpPrevWndFunc, hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
LRESULT __stdcall myDefWindowProcW(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
int __stdcall myGetWindowTextW(HWND hWnd, LPWSTR lpString, int nMaxCount)
{
	LPSTR  lpStringA = lpString != NULL && nMaxCount > 0 ? new CHAR[nMaxCount] : NULL;
	int    ret       = GetWindowTextA(hWnd, lpStringA, nMaxCount);
	if(    ret )       wcsncpy(lpString, CharToWChar(lpStringA).c_str(), ret);
	else
	if(    lpString ) *lpString = L'\0';
	if(    lpStringA ) delete lpStringA;

	return ret;
}

// ----------------------------------------------------------------------------
int __stdcall myMessageBoxW(HWND hWnd, LPCWSTR text, LPCWSTR caption, UINT type)
{
	return MessageBoxA(hWnd, text    ? WCharToChar(text).c_str()    : NULL,
							 caption ? WCharToChar(caption).c_str() : NULL,
					   type);
}

// ----------------------------------------------------------------------------
HHOOK __stdcall mySetWindowsHookExW(int idHook, HOOKPROC lpfn, HINSTANCE hMod, DWORD dwThreadId)
{
	return SetWindowsHookExA(idHook, lpfn, hMod, dwThreadId);
}

// ----------------------------------------------------------------------------
LONG __stdcall mySetWindowLongW(HWND hWnd, int nIndex, LONG dwNewLong)
{
	return SetWindowLongA(hWnd, nIndex, dwNewLong);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tdCopyFileW                   gCopyFileW                   = NULL;
tdCreateDirectoryW            gCreateDirectoryW            = NULL;
tdCreateDirectoryExW          gCreateDirectoryExW          = NULL;
tdCreateFileW                 gCreateFileW                 = NULL;
tdFindFirstFileW              gFindFirstFileW              = NULL;
tdFindNextFileW               gFindNextFileW               = NULL;
tdFindResourceW               gFindResourceW               = NULL;
tdGetBinaryTypeA              gGetBinaryTypeA              = NULL;
tdGetBinaryTypeW              gGetBinaryTypeW              = NULL;
tdGetCurrentDirectoryW        gGetCurrentDirectoryW        = NULL;
tdGetFileAttributesW          gGetFileAttributesW          = NULL;
tdGetFullPathNameW            gGetFullPathNameW            = NULL;
tdGetModuleFileNameW          gGetModuleFileNameW          = NULL;
tdGetShortPathNameW           gGetShortPathNameW           = NULL;
tdGetPrivateProfileIntW       gGetPrivateProfileIntW       = NULL;
tdGetPrivateProfileSectionW   gGetPrivateProfileSectionW   = NULL;
tdGetPrivateProfileStringW    gGetPrivateProfileStringW    = NULL;
tdGetProcessTimes             gGetProcessTimes             = NULL;
tdGetWindowsDirectoryW        gGetWindowsDirectoryW        = NULL;
tdWritePrivateProfileSectionW gWritePrivateProfileSectionW = NULL;
tdWritePrivateProfileStringW  gWritePrivateProfileStringW  = NULL;

tdCallWindowProcW             gCallWindowProcW             = NULL;
tdDefWindowProcW              gDefWindowProcW              = NULL;
tdGetWindowTextW              gGetWindowTextW              = NULL;
tdMessageBoxW                 gMessageBoxW                 = NULL;
tdSetWindowsHookExW           gSetWindowsHookExW           = NULL;
tdSetWindowLongW              gSetWindowLongW              = NULL;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Win32Init(bool onWinNT)
{
	struct uc9xThunk
	{
		int      lib;
		LPCSTR   name;
		FARPROC* procP;
		FARPROC  procW;
	};

	LPCSTR    libs[]   = { "kernel32.dll", "user32.dll" };
	uc9xThunk thunks[] =
	{
		0, "CopyFileW",                   (FARPROC*)&gCopyFileW,                   (FARPROC)myCopyFileW,
		0, "CreateDirectoryW",            (FARPROC*)&gCreateDirectoryW,            (FARPROC)myCreateDirectoryW,
		0, "CreateDirectoryExW",          (FARPROC*)&gCreateDirectoryExW,          (FARPROC)myCreateDirectoryExW,
		0, "CreateFileW",                 (FARPROC*)&gCreateFileW,                 (FARPROC)myCreateFileW,
		0, "FindFirstFileW",              (FARPROC*)&gFindFirstFileW,              (FARPROC)myFindFirstFileW,
		0, "FindNextFileW",               (FARPROC*)&gFindNextFileW,               (FARPROC)myFindNextFileW,
		0, "FindResourceW",               (FARPROC*)&gFindResourceW,               (FARPROC)myFindResourceW,
		0, "GetBinaryTypeA",              (FARPROC*)&gGetBinaryTypeA,              (FARPROC)myGetBinaryTypeA,
		0, "GetBinaryTypeW",              (FARPROC*)&gGetBinaryTypeW,              (FARPROC)myGetBinaryTypeW,
		0, "GetCurrentDirectoryW",        (FARPROC*)&gGetCurrentDirectoryW,        (FARPROC)myGetCurrentDirectoryW,
        0, "GetFileAttributesW",          (FARPROC*)&gGetFileAttributesW,          (FARPROC)myGetFileAttributesW,
		0, "GetFullPathNameW",            (FARPROC*)&gGetFullPathNameW,            (FARPROC)myGetFullPathNameW,
		0, "GetModuleFileNameW",          (FARPROC*)&gGetModuleFileNameW,          (FARPROC)myGetModuleFileNameW,
		0, "GetShortPathNameW",           (FARPROC*)&gGetShortPathNameW,           (FARPROC)myGetShortPathNameW,
        0, "GetPrivateProfileIntW",       (FARPROC*)&gGetPrivateProfileIntW,       (FARPROC)myGetPrivateProfileIntW,
		0, "GetPrivateProfileSectionW",   (FARPROC*)&gGetPrivateProfileSectionW,   (FARPROC)myGetPrivateProfileSectionW,
		0, "GetPrivateProfileStringW",    (FARPROC*)&gGetPrivateProfileStringW,    (FARPROC)myGetPrivateProfileStringW,
		0, "GetProcessTimes",             (FARPROC*)&gGetProcessTimes,             (FARPROC)myGetProcessTimes,
		0, "GetWindowsDirectoryW",        (FARPROC*)&gGetWindowsDirectoryW,        (FARPROC)myGetWindowsDirectoryW,
		0, "WritePrivateProfileSectionW", (FARPROC*)&gWritePrivateProfileSectionW, (FARPROC)myWritePrivateProfileSectionW,
		0, "WritePrivateProfileStringW",  (FARPROC*)&gWritePrivateProfileStringW,  (FARPROC)myWritePrivateProfileStringW,

		1, "CallWindowProcW",             (FARPROC*)&gCallWindowProcW,             (FARPROC)myCallWindowProcW,
		1, "DefWindowProcW",              (FARPROC*)&gDefWindowProcW,              (FARPROC)myDefWindowProcW,
		1, "GetWindowTextW",              (FARPROC*)&gGetWindowTextW,              (FARPROC)myGetWindowTextW,
		1, "MessageBoxW",                 (FARPROC*)&gMessageBoxW,                 (FARPROC)myMessageBoxW,
		1, "SetWindowsHookExW",           (FARPROC*)&gSetWindowsHookExW,           (FARPROC)mySetWindowsHookExW,
		1, "SetWindowLongW",              (FARPROC*)&gSetWindowLongW,              (FARPROC)mySetWindowLongW,
	};

	for( int t = 0; t < SIZEOF(thunks); t++ )
	{
		if( onWinNT )
		{
			HMODULE hDLL     =  GetModuleHandleA(libs[thunks[t].lib]);
			*thunks[t].procP =  GetProcAddress(hDLL,  thunks[t].name);
		}

		if( *thunks[t].procP == NULL )
			*thunks[t].procP =  thunks[t].procW;
	}

#ifdef _LOGBUILD
	{
		LPCSTR savail = "available";
		LPCSTR snotav = "not available (using our own)";

		for( int t = 0; t < SIZEOF(thunks); t++ )
		{
			CHAR     msg[1024];
			_snprintf(msg, SIZEOF(msg), "Win32Init: %s %s", thunks[t].name,
					 *thunks[t].procP != thunks[t].procW ? savail : snotav);
			LogToIni(msg, true);
		}
	}
#endif
}

#else  // _WINNT

#define Win32Init(x)

#endif // _WINNT
#endif // _TGT9x

#ifdef TIMEFUNCS
#else
#define BEGINTFS()
#define ENDINTFS(func)
#endif

#ifdef TIMEFUNCS
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef TIMEINTFS
#define BEGINTFS()     DWORD begTime = TimeFuncTime()
#define ENDINTFS(func) TimeFuncSave(func, begTime, false)
#else
#define BEGINTFS()
#define ENDINTFS(func)
#endif

// ----------------------------------------------------------------------------
DWORD TimeFuncTime()
{
/*	LARGE_INTEGER pc;
	QueryPerformanceCounter(&pc);
	DWORD  time = (DWORD)(pc.QuadPart/10000);
	return time;*/
	LARGE_INTEGER pf, pc;
	QueryPerformanceFrequency(&pf);
	QueryPerformanceCounter  (&pc);
	return (DWORD)(pc.QuadPart*1000/pf.QuadPart); // return time in ms
//	return (DWORD)((double)pc.QuadPart*1000.0/(double)pf.QuadPart); // return time in ms
}

// ----------------------------------------------------------------------------
void TimeFuncSave(LPCSTR name, DWORD begTime, bool redirCall)
{
	LONG delta = TimeFuncTime() - begTime;

	gFuncTimes.Lock();

	funcKey    fk;
	funcTime   ft;
	fk.name  = name      ? name : "<unknown>";
	ft.calls = 1;
	ft.redir = redirCall ? 1    : 0;
	ft.times = delta;

	std::pair<funcTimeIt, bool> p = gFuncTimes.insert(funcTimeVT(fk, ft));
	funcTimeIt it = p.first;

	if( !p.second )
	{
		it->second.calls++;
		it->second.times += delta;

		if( redirCall )
			it->second.redir++;
	}
	else
	{
		it->second.start  = sys::GetFTime();
	}

	gFuncTimes.Unlock();
}

#endif // TIMEFUNCS

#ifdef USELOCK
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void BegSerialize(LPCSTR name, void* pBeg)
{
	if( gSerializeIt )
		gSerialize.Lock();

#ifdef _USESEH
	if( gUseSEH )
	{
		if( (char *)gsHooker )
			strcpy((char *)gsHooker, name ? name : "<unknown>");

//		gpHookAddr = pBeg ? (DWORD)pBeg : (DWORD)0;
		gpHookAddr = pBeg ? (ULONG_PTR)pBeg : (ULONG_PTR)0;
	}
#endif

#ifdef TIMEFUNCS
	if( gTimeFuncs )
		gTimer = TimeFuncTime();
#endif
}

// ----------------------------------------------------------------------------
#ifdef TIMEFUNCS
void EndSerialize(LPCSTR name, bool redirCall)
#else
void EndSerialize()
#endif
{
	if( gSerializeIt )
		gSerialize.Unlock();

#ifdef TIMEFUNCS
	if( gTimeFuncs )
		TimeFuncSave(name, gTimer, redirCall);
#endif
}

#endif // USELOCK

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring CharToWChar(LPCSTR astr, size_t len)
{
	wstring ret;
	ret.resize(len ? len : strlen(astr));
	wstring::iterator it = ret.begin(), end = ret.end();
	for ( ; it != end; ++it, astr++ )   *it = (WCHAR)(UCHAR)*astr;
	return  ret;
}

// ----------------------------------------------------------------------------
astring WCharToChar(LPCWSTR wstr, size_t len)
{
	astring ret;
	ret.resize(len ? len : wcslen(wstr));
	astring::iterator it = ret.begin(), end = ret.end();
	for ( ; it != end; ++it, wstr++ )   *it = (UCHAR)*wstr;
	return  ret;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring& CharToWChar(LPCSTR astr, wstring& ret, size_t len)
{
	if( len == 0 ) len = strlen(astr);
	if( len )
	{
		ret.resize(len);
		wstring::iterator it =  ret.begin(), end = ret.end();
		for( ; it != end; ++it, astr++ )     *it = (WCHAR)(UCHAR)*astr;
	}
	else
		ret.clear();
	return ret;
}

// ----------------------------------------------------------------------------
astring& WCharToChar(LPCWSTR wstr, astring& ret, size_t len)
{
	if( len == 0 ) len = wcslen(wstr);
	if( len )
	{
		ret.resize(len);
		astring::iterator it =  ret.begin(), end = ret.end();
		for( ; it != end; ++it, wstr++ )     *it = (UCHAR)*wstr;
	}
	else
		ret.clear();
	return ret;
}
*/
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline LPSTR __cdecl BtoHA(BYTE chr, LPSTR s)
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
		mov [edi], al
		inc edi
		mov al,    bl
		xor ah,    ah
		and al,    0Fh
		add al,    90h
		daa
		adc al,    40h
		daa
		mov [edi], al
	}
#else
//	s[0] = chr >> 4; if( s[0] < 10 ) s[0] +=  '0'; else s[0] +=  'a' - 10;
//	s[1] = chr & 15; if( s[1] < 10 ) s[1] +=  '0'; else s[1] +=  'a' - 10;
	s[0] = chr >> 4; if( s[0] < 10 ) s[0] +=  '0'; else s[0] +=  'A' - 10;
	s[1] = chr & 15; if( s[1] < 10 ) s[1] +=  '0'; else s[1] +=  'A' - 10;
#endif

	return s;
}

// ----------------------------------------------------------------------------
inline LPWSTR __cdecl BtoHW(BYTE chr, LPWSTR s)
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
//	s[0] = chr >> 4; if( s[0] < 10 ) s[0] += L'0'; else s[0] += L'a' - 10;
//	s[1] = chr & 15; if( s[1] < 10 ) s[1] += L'0'; else s[1] += L'a' - 10;
	s[0] = chr >> 4; if( s[0] < 10 ) s[0] += L'0'; else s[0] += L'A' - 10;
	s[1] = chr & 15; if( s[1] < 10 ) s[1] += L'0'; else s[1] += L'A' - 10;
#endif

	return s;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline BYTE __cdecl HtoBA(LPCSTR chr)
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
//	BYTE    n1 =  chr[0] <=  '9' ? chr[0] -  '0' : chr[0] -  'a' + 10;
//	BYTE    n2 =  chr[1] <=  '9' ? chr[1] -  '0' : chr[1] -  'a' + 10;
	BYTE    n1 =  chr[0] <=  '9' ? chr[0] -  '0' : chr[0] -  'A' + 10;
	BYTE    n2 =  chr[1] <=  '9' ? chr[1] -  '0' : chr[1] -  'A' + 10;
	return (n1 << 4) + n2;
#endif
}

// ----------------------------------------------------------------------------
inline BYTE __cdecl HtoBW(LPCWSTR chr)
{
#ifdef _MSC_VER
	BYTE byt;
	_asm
	{
		mov esi, chr
		mov ax,  [esi]
		add al,  40h
		cbw
		and ah,  09h
		add al,  ah
		and al,  0Fh
		mov bl,  al
		shl bl,  4
		mov ax,  [esi+2]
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
//	BYTE    n1 =  chr[0] <= L'9' ? chr[0] - L'0' : chr[0] - L'a' + 10;
//	BYTE    n2 =  chr[1] <= L'9' ? chr[1] - L'0' : chr[1] - L'a' + 10;
	BYTE    n1 =  chr[0] <= L'9' ? chr[0] - L'0' : chr[0] - L'A' + 10;
	BYTE    n2 =  chr[1] <= L'9' ? chr[1] - L'0' : chr[1] - L'A' + 10;
	return (n1 << 4) + n2;
#endif
}

// ----------------------------------------------------------------------------
void __cdecl HtoBA(LPCSTR chr, BYTE* byt, int nbr)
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
void __cdecl HtoBW(LPCWSTR chr, BYTE* byt, int nbr)
{
#ifdef _MSC_VER
	_asm
	{
		mov esi,   chr
		mov edi,   byt
		mov ecx,   nbr
chloop:	mov ax,    [esi]
		add al,    40h
		cbw
		and ah,    09h
		add al,    ah
		and al,    0Fh
		mov bl,    al
		shl bl,    4
		mov ax,    [esi+2]
		add al,    40h
		cbw
		and ah,    09h
		add al,    ah
		and al,    0Fh
		add bl,    al
		mov [edi], bl
		add esi,   6
		inc edi
		dec ecx
		jnz chloop
	}
#else
	while( nbr )
	{
		*byt = HtoBW(chr);
		chr += 3;
		byt++;
		nbr--;
	}
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline BYTE __cdecl HtoNA(LPCSTR chr)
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
//	BYTE   n1 = chr[0] <=  '9' ? chr[0] -  '0' : chr[0] -  'a' + 10;
	BYTE   n1 = chr[0] <=  '9' ? chr[0] -  '0' : chr[0] -  'A' + 10;
	return n1;
#endif
}

// ----------------------------------------------------------------------------
inline BYTE __cdecl HtoNW(LPCWSTR chr)
{
#ifdef _MSC_VER
	BYTE byt;
	_asm
	{
		mov esi, chr
		mov ax,  [esi]
		add al,  40h
		cbw
		and ah,  09h
		add al,  ah
		and al,  0Fh
		mov byt, al
	}
	return  byt;
#else
//	BYTE   n1 = chr[0] <= L'9' ? chr[0] - L'0' : chr[0] - L'a' + 10;
	BYTE   n1 = chr[0] <= L'9' ? chr[0] - L'0' : chr[0] - L'A' + 10;
	return n1;
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring CorrectPathReg(castring& pathIn)
{
	static LPCSTR bad [] = { "\\\\" };
	static LPCSTR good[] = { "\\",  };

	size_t  i;
	astring str = pathIn;

	for( int s = 0; s < SIZEOF(bad); s++ )
	{
		while( (i = str.find(bad[s])) != astring::npos )
			str.replace(i, strlen(bad[s]), good[s]);
	}

	return str;
}

// ----------------------------------------------------------------------------
wstring CorrectPathReg(cwstring& pathIn)
{
	static LPCWSTR bad [] = { L"\\\\" };
	static LPCWSTR good[] = { L"\\",  };

	size_t  i;
	wstring str = pathIn;

	for( int s = 0; s < SIZEOF(bad); s++ )
	{
		while( (i = str.find(bad[s])) != wstring::npos )
			str.replace(i, wcslen(bad[s]), good[s]);
	}

	return str;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring CorrectPathWFS(LPCSTR pathIn, bool& uncpath)
{
//	uncpath      = false;
	astring str  = pathIn;
	uncpath      = str.size() > 2 && pathIn[0] == '\\' && pathIn[1] == '\\';
	bool    spcl = str.size() > 3 && pathIn[0] == '\\' && pathIn[1] == '\\' && pathIn[3] == '\\';

//	if( uncpath ) return str;

	if( spcl && pathIn[2] == '.' )
	{
		 // skip file system path correction if it's a path to a physical device
	}
	else
	{
		if( spcl && pathIn[2] == '?' )
		{
			str     = pathIn + 4; // get rid of UNC part of path
			uncpath = true;
		}

		static LPCSTR bad [] = { "/",  "\\\\" };
		static LPCSTR good[] = { "\\", "\\"   };

		size_t   i;
		for( int s = 0; s < SIZEOF(bad); s++ )
		{
			while( (i = str.find(bad[s])) != astring::npos )
				str.replace(i, strlen(bad[s]), good[s]);
		}
	}

	return str;
}

// ----------------------------------------------------------------------------
wstring CorrectPathWFS(LPCWSTR pathIn, bool& uncpath)
{
//	uncpath      = false;
	wstring str  = pathIn;
	uncpath      = str.size() > 2 && pathIn[0] == L'\\' && pathIn[1] == L'\\';
	bool    spcl = str.size() > 3 && pathIn[0] == L'\\' && pathIn[1] == L'\\' && pathIn[3] == L'\\';

//	if( uncpath ) return str;

	if( spcl && pathIn[2] == L'.' )
	{
		 // skip file system path correction if it's a path to a physical device
	}
	else
	{
		if( spcl && pathIn[2] == L'?' )
		{
			str     = pathIn + 4; // get rid of UNC part of path
			uncpath = true;
		}

		static LPCWSTR bad [] = { L"/",  L"\\\\" };
		static LPCWSTR good[] = { L"\\", L"\\"   };

		size_t   i;
		for( int s = 0; s < SIZEOF(bad); s++ )
		{
			while( (i = str.find(bad[s])) != wstring::npos )
				str.replace(i, wcslen(bad[s]), good[s]);
		}
	}

	return str;
}

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CreateDirHierarchy(LPCSTR path, SECURITY_ATTRIBUTES* sa)
{
	LOGWFS("CreateDirHierarchy", path, true);

	if( !path || path[0] == '\0' ) return;

#ifdef WFSPLUGIN
	DWORD  slen, attrs;
	CHAR   spath[MAXPATH], fpath[MAXPATH];
#endif
	bool   unc, exists;
	CHAR   pth[MAXPATH], dir[MAXPATH], dpath[MAXPATH];
	DWORD  lst =  strlen(path) - 1;
	strcpy(pth,   path);

	if( pth[lst] == '\\' ) pth[lst] = '\0';

	astring    cdp = CorrectPathWFS(pth, unc);
	_splitpath(cdp.c_str(), dpath,  dir, NULL, NULL);

	LOGWFS("CreateDirHierarchy - pth", cdp.c_str(),        true);
	LOGWFS("CreateDirHierarchy - unc", unc ? "yes" : "no", true);
	LOGWFS("CreateDirHierarchy - drv", dpath,              true);
	LOGWFS("CreateDirHierarchy - dir", dir,                true);

	LPCSTR delim =  "\\";
	int    a     =  unc ? 2 : 0;
	CHAR*  p     =  strtok(dir+a, delim);

	if( unc )
	{
		strcat(dpath, dir);
		p = strtok(NULL, delim);
	}

	ByPassAllBeg();

	while( p )
	{
		strcat(dpath, delim);
		strcat(dpath, p);

		exists = PathExists(dpath);
		LOGWFS(exists ? "CreateDirHierarchy - exists " : "CreateDirHierarchy - created", dpath, true);

#ifdef WFSPLUGIN
		if( !exists )
		{
			strcpy(spath, dpath);

			if( wfs::UnChangePath(spath, false, SIZEOF(spath), slen = SIZEOF(spath)) &&
				((attrs = GetFileAttributesA(spath)) != 0xFFFFFFFF) )
			{
				LOGWFS("CreateDirHierarchy - created using template directory", spath, true);

				if( !CreateDirectoryExA(spath, dpath, sa) )
					CreateDirectoryA(dpath, sa);

				strcat(spath, "\\desktop.ini");

				if( GetFileAttributesA(spath) != 0xFFFFFFFF )
				{
					strcpy(fpath, dpath);
					strcat(fpath, "\\desktop.ini");
					CopyFileA(spath, fpath, FALSE);
				}
			}
			else
				CreateDirectoryA(dpath, sa);
		}
#else
		if( !exists )
			CreateDirectoryA(dpath, sa);
#endif
		p = strtok(NULL, delim);
	}

	ByPassAllEnd();
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CreateDirHierarchy(LPCSTR path, SECURITY_ATTRIBUTES* sa)
{
	LOGWFS("CreateDirHierarchy", path, true);

	if( path )
	{
		wstring wpath = CharToWChar(path);
		CreateDirHierarchy(wpath.c_str(), sa);
	}
//	else
//		CreateDirHierarchy((LPCWSTR)path, sa);
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
void CreateDirHierarchy(LPCWSTR path, SECURITY_ATTRIBUTES* sa)
{
	LOGWFS("CreateDirHierarchy", path, true);

	if( !path || path[0] == L'\0' ) return;

#ifdef WFSPLUGIN
	DWORD slen, attrs;
	WCHAR spath[MAXPATH], fpath[MAXPATH];
#endif
	bool   unc, exists;
	WCHAR  pth[MAXPATH], dir[MAXPATH], dpath[MAXPATH];
	size_t lst = wcslen(path) - 1;
	wcscpy(pth,  path);

	if( pth[lst] == L'\\' ) pth[lst] = L'\0';

	wstring     cdp = CorrectPathWFS(pth, unc);
	_wsplitpath(cdp.c_str(), dpath,  dir, NULL, NULL);

	LOGWFS("CreateDirHierarchy - pth", cdp.c_str(),        true);
	LOGWFS("CreateDirHierarchy - unc", unc ? "yes" : "no", true);
	LOGWFS("CreateDirHierarchy - drv", dpath,              true);
	LOGWFS("CreateDirHierarchy - dir", dir,                true);

	LPCWSTR delim =  L"\\";
	int     a     =  unc ? 2 : 0;
	WCHAR*  p     =  wcstok(dir+a, delim);

	if( unc )
	{
		wcscat(dpath, dir);
		p = wcstok(NULL, delim);
	}

	ByPassAllBeg();

	while( p )
	{
		wcscat(dpath, delim);
		wcscat(dpath, p);

		exists = PathExists(dpath);
		LOGWFS(exists ? "CreateDirHierarchy - exists " : "CreateDirHierarchy - created", dpath, true);

#ifdef WFSPLUGIN
		if( !exists )
		{
			wcscpy(spath, dpath);

			if( wfs::UnChangePath(spath, false, SIZEOF(spath), slen = SIZEOF(spath)) &&
				((attrs = ntGetFileAttributesW(spath)) != 0xFFFFFFFF) )
			{
				LOGWFS("CreateDirHierarchy - created using template directory", spath, true);

				if( !ntCreateDirectoryExW(spath, dpath, sa) )
					ntCreateDirectoryW(dpath, sa);

				wcscat(spath, L"\\desktop.ini");

				if( ntGetFileAttributesW(spath) != 0xFFFFFFFF )
				{
					wcscpy(fpath, dpath);
					wcscat(fpath, L"\\desktop.ini");
					ntCopyFileW(spath, fpath, FALSE);
				}
			}
			else
				ntCreateDirectoryW(dpath, sa);
		}
#else
		if( !exists )
			ntCreateDirectoryW(dpath, sa);
#endif
		p = wcstok(NULL, delim);
	}

	ByPassAllEnd();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring Detokenize(LPCSTR drv, LPCSTR adir, LPCSTR fnm, LPCSTR pid, LPCSTR pdt, LPCSTR ptm, astring& str)
{
	ByPassAllBeg();

	CHAR   stmp[MAXPATH], ltmp[MAXPATH];
	GetEnvironmentVariableA("temp", stmp, SIZEOF(stmp));
	GetLongPathNameA(stmp, ltmp, SIZEOF(ltmp));

	LPCSTR token[] = { "appdrive", "appdir", "appname", "pid", "date", "time", "temp", "tmp" };
	LPCSTR value[] = {  drv,        adir,     fnm,       pid,   pdt,    ptm,    ltmp,  ltmp  };

	for( int t = 0; t < SIZEOF(token); t++ )
	{
		if( value[t] )
			SetEnvironmentVariableA(token[t], value[t]);
	}

	CHAR   path[MAXPATH];
	ExpandEnvironmentStringsA(str.c_str(), path, SIZEOF(path));
	SetEnvironmentVariableA("temp", stmp); // put these back the way they were
	SetEnvironmentVariableA("tmp",  stmp);
	str =  path;

	ByPassAllEnd();

	return str;
}

// ----------------------------------------------------------------------------
wstring Detokenize(LPCWSTR drv, LPCWSTR adir, LPCWSTR fnm, LPCWSTR pid, LPCWSTR pdt, LPCWSTR ptm, wstring& str)
{
	ByPassAllBeg();

	WCHAR  stmp[MAXPATH], ltmp[MAXPATH];
	GetEnvironmentVariableW(L"temp", stmp, SIZEOF(stmp));
	GetLongPathNameW(stmp, ltmp, SIZEOF(ltmp));

	LPCWSTR token[] = { L"appdrive", L"appdir", L"appname", L"pid", L"date", L"time", L"temp", L"tmp" };
	LPCWSTR value[] = {   drv,         adir,      fnm,        pid,    pdt,     ptm,     ltmp,   ltmp  };

	for( int t = 0; t < SIZEOF(token); t++ )
	{
		if( value[t] )
			SetEnvironmentVariableW(token[t], value[t]);
	}

	WCHAR  path[MAXPATH];
	ExpandEnvironmentStringsW(str.c_str(), path, SIZEOF(path));
	SetEnvironmentVariableW(L"temp", stmp); // put these back the way they were
	SetEnvironmentVariableW(L"tmp",  stmp);
	str =  path;

	ByPassAllEnd();

	return str;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
size_t GetFullPathA(LPCSTR iniDir, LPCSTR pathIn, LPSTR pathOut)
{
	size_t ret;
	LPSTR  file;
	CHAR   cur[MAXPATH], home[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];

	*pathOut = '\0';

	ByPassAllBeg();
	GetCurrentDirectoryA(SIZEOF(cur), cur);

	_splitpath(iniDir, home, dir, fnm, ext);
	strcat(home, dir);

	SetCurrentDirectoryA(home); // THIS MAY CAUSE PROBS IF DLL IS IN RUNNING PROCESS

	ret = GetFullPathNameA(pathIn, MAXPATH, pathOut, &file);

	SetCurrentDirectoryA(cur);  // THIS MAY CAUSE PROBS IF DLL IS IN RUNNING PROCESS
	ByPassAllEnd();

	return ret;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
size_t GetFullPathA(LPCSTR iniDir, LPCSTR pathIn, LPSTR pathOut)
{
	CHAR   cur[MAXPATH];
	size_t ret = strlen(pathIn);

	ByPassAllBeg();
	GetCurrentDirectoryA(SIZEOF(cur), cur);
	ByPassAllEnd();

	// there is a bug in GetFullPathName where, if PathIn is just a drive root path,
	// and it is for the same drive as the current directory's drive, the api will
	// will return the current directory's path instead of just the drive root path,
	// as it does if PathIn is just a drive root path but for a drive that isn't the
	// same drive as the current directory's drive

	if( ret >= 2 && ret <= 3 && _strnicmp(iniDir, pathIn, ret) == 0 )
	{
		pathOut[0] = iniDir[0];
		pathOut[1] = iniDir[1];
		pathOut[2] = '\\';
		pathOut[3] = '\0';
		ret        = 3;
	}
	else
	{
		LPSTR      tmp;
		CHAR       hom[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
		_splitpath(iniDir, hom,  dir, fnm, ext);
		strcat    (hom,    dir);

		ByPassAllBeg();
		SetCurrentDirectoryA(hom);  // THIS MAY CAUSE PROBS IF DLL IS IN RUNNING PROCESS
		ret = GetFullPathNameA(pathIn, MAXPATH, pathOut, &tmp);
		SetCurrentDirectoryA(cur);  // THIS MAY CAUSE PROBS IF DLL IS IN RUNNING PROCESS
		ByPassAllEnd();
	}

	return ret;
}

// ----------------------------------------------------------------------------
size_t GetFullPathW(LPCWSTR iniDir, LPCWSTR pathIn, LPWSTR pathOut)
{
	WCHAR  cur[MAXPATH];
	size_t ret = wcslen(pathIn);

	ByPassAllBeg();
	GetCurrentDirectoryW(SIZEOF(cur), cur);
	ByPassAllEnd();

	// there is a bug in GetFullPathName where, if PathIn is just a drive root path,
	// and it is for the same drive as the current directory's drive, the api will
	// will return the current directory's path instead of just the drive root path,
	// as it does if PathIn is just a drive root path but for a drive that isn't the
	// same drive as the current directory's drive

	if( ret >= 2 && ret <= 3 && _wcsnicmp(iniDir, pathIn, ret) == 0 )
	{
		pathOut[0] = iniDir[0];
		pathOut[1] = iniDir[1];
		pathOut[2] = L'\\';
		pathOut[3] = L'\0';
		ret        = 3;
	}
	else
	{
		LPWSTR      tmp;
		WCHAR       hom[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
		_wsplitpath(iniDir, hom,  dir, fnm, ext);
		wcscat     (hom,    dir);

		ByPassAllBeg();
		SetCurrentDirectoryW(hom);  // THIS MAY CAUSE PROBS IF DLL IS IN RUNNING PROCESS
		ret = GetFullPathNameW(pathIn, MAXPATH, pathOut, &tmp);
		SetCurrentDirectoryW(cur);  // THIS MAY CAUSE PROBS IF DLL IS IN RUNNING PROCESS
		ByPassAllEnd();
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring GetIniSect(castring& sect)
{
	astring app   =  CorrectPathReg(sect);
	size_t  last  =  app.size() - 1;
	if( app[last] == '\\' )
		app[last] =  '\0';
	return  app;
}

// ----------------------------------------------------------------------------
wstring GetIniSect(cwstring& sect)
{
	wstring app   =  CorrectPathReg(sect);
	size_t  last  =  app.size() - 1;
	if( app[last] == L'\\' )
		app[last] =  L'\0';
	return  app;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "memIni.cpp"
memIni   gMemIni;

// ----------------------------------------------------------------------------
bool MemIniInit(LPCSTR iniPath, bool noMemMapped)
{
	CHAR name[32] = "";

	if( !noMemMapped )
		_snprintf(name, SIZEOF(name), DLLNAMEA "ini%lu", GetCurrentProcessId());

	return gMemIni.Get(name, iniPath ? iniPath : NULL);
}

// ----------------------------------------------------------------------------
bool MemIniInit(LPCWSTR iniPath, bool noMemMapped)
{
	WCHAR name[32] = L"";

	if( !noMemMapped )
		_snwprintf(name, SIZEOF(name), DLLNAMEW L"ini%lu", GetCurrentProcessId());

	return gMemIni.Get(name, iniPath ? iniPath : NULL);
}
/*
// ----------------------------------------------------------------------------
void MemIniClear()
{
	gMemIni.Clr();
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GetIniSectVals(LPCSTR sect, jpeKeyVal* jkvs, size_t njkvs)
{
	astringsA            keys, vals;
	GetIniSectVals(sect, keys, vals);

	for( size_t v = 0; v < vals.size(); v++ )
	{
		for( size_t s = 0; s < njkvs; s++ )
		{
			if( _stricmp(keys[v].c_str(), jkvs[s].str) ) continue;

			switch( jkvs[s].typ )
			{
			case jkvBool:  *((bool*)    jkvs[s].val) =                vals[v] == "1";   break;
			case jkvByte:  *((BYTE*)    jkvs[s].val) = (BYTE)    atoi(vals[v].c_str()); break;
			case jkvColor: *((COLORREF*)jkvs[s].val) = (COLORREF)atol(vals[v].c_str()); break;
			case jkvDword: *((DWORD*)   jkvs[s].val) = (DWORD)   atol(vals[v].c_str()); break;
			case jkvInt:   *((int*)     jkvs[s].val) = (int)     atoi(vals[v].c_str()); break;
			case jkvAStr:  *((astring*) jkvs[s].val) =                vals[v];          break;
			case jkvWord:  *((WORD*)    jkvs[s].val) = (WORD)    atol(vals[v].c_str()); break;
			case jkvWStr:  *((wstring*) jkvs[s].val) =    CharToWChar(vals[v]);         break;
			}

			break;
		}
	}
}

// ----------------------------------------------------------------------------
void GetIniSectVals(LPCSTR sect, astringsA& keys, astringsA& vals)
{
	keys.clear();
	vals.clear();

	gMemIni.Get(sect, keys, vals);

/*	OutputDebugStringA("***** GetIniSectVals - sect\n");
	OutputDebugStringA(sect);
	OutputDebugStringA("\n");
	OutputDebugStringA("***** GetIniSectVals - keys\n");

	for( size_t k = 0; k < wkeys.size(); k++ )
	{
//		keys.push_back(WCharToChar(wkeys[k]));
		OutputDebugStringW(wkeys[k].c_str());
		OutputDebugStringA("\n");
	}

	OutputDebugStringA("***** GetIniSectVals - vals\n");

	for( size_t v = 0; v < wvals.size(); v++ )
	{
//		vals.push_back(WCharToChar(wvals[v]));
		OutputDebugStringW(wvals[v].c_str());
		OutputDebugStringA("\n");
	}*/
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void InitMakeListLC(astringsA& lst)
{
	CHAR       str[MAXPATH];
	astringAIt beg = lst.begin(), end = lst.end(), aIt;

	for( aIt = beg; aIt != end; ++aIt )
	{
		strcpy (str, aIt->c_str());
		_strlwr(str);
		*aIt =  str;
	}
}

// ----------------------------------------------------------------------------
void InitMakeListLC(wstringsA& lst)
{
	WCHAR      str[MAXPATH];
	wstringAIt beg = lst.begin(), end = lst.end(), aIt;

	for( aIt = beg; aIt != end; ++aIt )
	{
		wcscpy (str, aIt->c_str());
		_wcslwr(str);
		*aIt =  str;
	}
}

// ----------------------------------------------------------------------------
void InitMakeListA(cwstringsA& lstW, astringsA& lstA)
{
	lstA.clear();

	if( lstW.size() )
	{
//		lstA.resize(lstW.size());
		lstA.reserve(lstW.size());

		cwstringAIt beg = lstW.begin(), end = lstW.end(), wIt;

		for( wIt = beg; wIt != end; ++wIt )
			lstA.push_back(WCharToChar(*wIt));
	}
}

// ----------------------------------------------------------------------------
void InitMakeListW(castringsA& lstA, wstringsA& lstW)
{
	lstW.clear();

	if( lstA.size() )
	{
//		lstW.resize(lstA.size());
		lstW.reserve(lstA.size());

		castringAIt beg = lstA.begin(), end = lstA.end(), aIt;

		for( aIt = beg; aIt != end; ++aIt )
			lstW.push_back(CharToWChar(*aIt));
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsDevicePath(LPCSTR path)
{
	static LPCSTR nonfile[] = { "\\device\\", "\\\\.\\mountpointmanager", "\\\\.\\scsi#", "\\\\.\\storage#", "\\\\.\\physicaldrive", "\\\\?\\volume{", "\\\\.\\pipe\\", "\\\\.\\mailslot\\", "\\\\.\\tape", "com1", "com2", "com3", "conin$", "conout$" };
	static int    nflen  [] = { 8,            21,                         9,              12,                17,                     11,               9,               13,                  8,             4,      4,      4,      6,        7         };
//	static bool   ntdll  [] = { true,         false,                      true,           true,              false,                  false,            false,           false,               false,         false,  false,  false,  false,    false     };

	bool ret = false;

	if( path )
	{
		if( strlen(path) == 6    &&
			path[0]      == '\\' && path[1] == '\\' && path[2] == '.' &&
			path[3]      == '\\' && path[5] == ':' )
		{
			CHAR p4 = path[4];
			if( p4 >= 'A' && p4 <= 'Z' ) p4 += 'a' - 'A';

			for( CHAR d = 'a'; d <= 'z'; d++ )
			{
				if( p4 == d )
				{
					ret = true;
					break;
				}
			}
		}

		if( !ret )
		{
			for( int n = 0; n < SIZEOF(nonfile); n++ )
			{
				if( _strnicmp(path, nonfile[n], nflen[n]) == 0 )
				{
					ret = true;
					break;
				}
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool IsDevicePath(LPCWSTR path)
{
	static LPCWSTR nonfile[] = { L"\\device\\", L"\\\\.\\mountpointmanager", L"\\\\.\\scsi#", L"\\\\.\\storage#", L"\\\\.\\physicaldrive", L"\\\\?\\volume{", L"\\\\.\\pipe\\", L"\\\\.\\mailslot\\", L"\\\\.\\tape", L"com1", L"com2", L"com3", L"conin$", L"conout$" };
	static int     nflen  [] = { 8,             21,                          9,               12,                 17,                      11,                9,                13,                   8,              4,       4,       4,       6,         7          };
//	static bool    ntdll  [] = { true,          false,                       true,            true,               false,                   false,             false,            false,                false,          false,   false,   false,   false,     false      };

	bool ret = false;

	if( path )
	{
		if( wcslen(path) == 6     &&
			path[0]      == L'\\' && path[1] == L'\\' && path[2] == L'.' &&
			path[3]      == L'\\' && path[5] == L':' )
		{
			WCHAR p4 = path[4];
			if( p4 >= L'A' && p4 <= L'Z' ) p4 += L'a' - L'A';

			for( WCHAR d = L'a'; d <= L'z'; d++ )
			{
				if( p4 == d )
				{
					ret = true;
					break;
				}
			}
		}

		if( !ret )
		{
			for( int n = 0; n < SIZEOF(nonfile); n++ )
			{
				if( _wcsnicmp(path, nonfile[n], nflen[n]) == 0 )
				{
					ret = true;
					break;
				}
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsExecutable(LPCSTR fileName)
{
	DWORD  typ;
#if   defined(_WIN64)
	BOOL   exe =  ntGetBinaryTypeA(fileName, &typ) && ((typ == SCS_32BIT_BINARY) || (typ == SCS_64BIT_BINARY));
#elif defined(_WIN32)
	BOOL   exe =  ntGetBinaryTypeA(fileName, &typ) && ((typ == SCS_32BIT_BINARY) || (typ == SCS_WOW_BINARY));
#else
	BOOL   exe =  FALSE;
#endif
	if( !exe )
	{
		CHAR  ext[_MAX_EXT] = "";
		_splitpath(fileName, 0, 0, 0, ext);
		exe = _stricmp(ext, ".bat") == 0 || _stricmp(ext, ".cmd") == 0;
	}

	return exe == TRUE;
}

// ----------------------------------------------------------------------------
bool IsExecutable(LPCWSTR fileName)
{
	DWORD  typ;
#if   defined(_WIN64)
	BOOL   exe =  ntGetBinaryTypeW(fileName, &typ) && ((typ == SCS_32BIT_BINARY) || (typ == SCS_64BIT_BINARY));
#elif defined(_WIN32)
	BOOL   exe =  ntGetBinaryTypeW(fileName, &typ) && ((typ == SCS_32BIT_BINARY) || (typ == SCS_WOW_BINARY));
#else
	BOOL   exe =  FALSE;
#endif
	if( !exe )
	{
		WCHAR  ext[_MAX_EXT] = L"";
		_wsplitpath(fileName, 0, 0, 0, ext);
		exe = _wcsicmp(ext, L".bat") == 0 || _wcsicmp(ext, L".cmd") == 0;
	}

	return exe == TRUE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD PathAttrs(LPCSTR path, bool devCheck)
{
	if( devCheck && IsDevicePath(path) ) return 0xFFFFFFFF;

	ByPassAllBeg();
	DWORD ret = GetFileAttributesA(path);
	ByPassAllEnd();

	return ret;
}

// ----------------------------------------------------------------------------
DWORD PathAttrs(LPCWSTR path, bool devCheck)
{
	if( devCheck && IsDevicePath(path) ) return 0xFFFFFFFF;

	ByPassAllBeg();
	DWORD ret = ntGetFileAttributesW(path);
	ByPassAllEnd();

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline bool PathExists(LPCSTR path, bool devCheck)
{
	return PathAttrs(path, devCheck) != 0xFFFFFFFF;
}

// ----------------------------------------------------------------------------
inline bool PathExists(LPCWSTR path, bool devCheck)
{
	return PathAttrs(path, devCheck) != 0xFFFFFFFF;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void PathSecure(LPCSTR path)
{
	if( path )
		PathSecure(CharToWChar(path).c_str());
}

// ----------------------------------------------------------------------------
void PathSecure(LPCWSTR path)
{
	ByPassAllBeg();

	HANDLE hFile = ntCreateFileW(path, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);

	if( hFile && hFile != INVALID_HANDLE_VALUE )
	{
		DWORD size = GetFileSize(hFile, NULL);

		if( size )
		{
			HANDLE hMap = CreateFileMappingA(hFile, NULL, PAGE_READWRITE | SEC_COMMIT | SEC_NOCACHE, 0, 0, NULL);

			if( hMap )
			{
				LPBYTE pData = (LPBYTE)MapViewOfFile(hMap, FILE_MAP_WRITE, 0, 0, 0);

				if( pData )
				{
					ZeroMemory(pData, size);
					UnmapViewOfFile(pData);
				}

				CloseHandle(hMap);
			}
		}

		CloseHandle(hFile);
	}

	ByPassAllEnd();
}

#ifdef _LOGBUILD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace reg { astring GetKeyA(HKEY hKey); }
namespace reg { wstring GetKeyW(HKEY hKey); }

// ----------------------------------------------------------------------------
void LogIt(LPCSTR str, HKEY hKey, LPCSTR other, bool indent)
{
	astring* smsg = new astring;
	*smsg = str ? str : "";

	if( hKey )
	{
		CHAR      xkey[128];
		astring   skey = reg::GetKeyA(hKey);
		_snprintf(xkey, SIZEOF(xkey), "%p", hKey);
		*smsg += astring(" (hKey=")       + xkey + ", path=";
		*smsg += skey.size() ? skey       : "<unknown>";
		*smsg += other       ? ", other=" : "";
		*smsg += other       ? other      : "";
		*smsg += ")";
	}
	else
	{
		if( other )
			*smsg += astring("(other=") + other + ")";
	}

	LogToIni(smsg->c_str(), indent);
	delete smsg;
}

// ----------------------------------------------------------------------------
void LogIt(LPCSTR str, HKEY hKey, LPCWSTR other, bool indent)
{
	wstring wstr = str ? CharToWChar(str) : L" ";
	LogIt(wstr.c_str(), hKey, other, indent);
}

// ----------------------------------------------------------------------------
void LogIt(LPCWSTR str, HKEY hKey, LPCWSTR other, bool indent)
{
	wstring* smsg = new wstring;
	*smsg = str ? str : L"";

	if( hKey )
	{
		WCHAR      xkey[128];
		wstring    skey = reg::GetKeyW(hKey);
		_snwprintf(xkey, SIZEOF(xkey), L"%p", hKey);
		*smsg += wstring(L" (hKey=")        + xkey + L", path=";
		*smsg += skey.size() ? skey         : L"<unknown>";
		*smsg += other       ? L", other="  : L"";
		*smsg += other       ? other        : L"";
		*smsg += L")";
	}
	else
	{
		if( other )
			*smsg += wstring(L"(other=") + other + L")";
	}

	LogToIni(smsg->c_str(), indent);
	delete smsg;
}

// ----------------------------------------------------------------------------
void LogIt(LPCSTR str, HKEY hKey, LPCVOID other, bool indent, bool ansi)
{
	if( ansi ) LogIt(str, hKey, (LPCSTR) other, indent);
	else       LogIt(str, hKey, (LPCWSTR)other, indent);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LogIt(LPCSTR str, HWND hWnd, LPCSTR cname, bool indent)
{
	astring* smsg = new astring;
	*smsg  = str ? str : "";
	*smsg += " (hWnd=";

	if( hWnd )
	{
		CHAR      xwnd[128];
		_snprintf(xwnd, SIZEOF(xwnd), "%p", hWnd);
		*smsg +=  xwnd;
	}
	else
		*smsg += "<unknown>";

	*smsg += ", class=";

	if( cname )
	{
		if( HIWORD(cname) )
			*smsg += cname;
		else
		{
			CHAR aname[256];
//			if( GlobalGetAtomNameA(LOWORD((DWORD)cname), aname, SIZEOF(aname)) )
			if( GlobalGetAtomNameA(LOWORD(PtrToUlong(cname)), aname, SIZEOF(aname)) )
				*smsg += aname;
			else
			{
				CHAR      xcnm[128];
//				_snprintf(xcnm, SIZEOF(xcnm), "%8.8X", (ATOM)cname);
				_snprintf(xcnm, SIZEOF(xcnm), "%p", PtrToUlong(cname));
				*smsg +=  xcnm;
			}
		}
	}
	else
		*smsg += "<unknown>";

	*smsg += ")";

	LogToIni(smsg->c_str(), indent);
	delete smsg;
}

// ----------------------------------------------------------------------------
void LogIt(LPCSTR str, HWND hWnd, LPCWSTR cname, bool indent)
{
	wstring wstr = str ? CharToWChar(str) : L" ";
	LogIt(wstr.c_str(), hWnd, cname, indent);
}

// ----------------------------------------------------------------------------
void LogIt(LPCWSTR str, HWND hWnd, LPCWSTR cname, bool indent)
{
	wstring* smsg = new wstring;
	*smsg  = str ? str : L"";
	*smsg += L" (hWnd=";

	if( hWnd )
	{
		WCHAR      xwnd[128];
		_snwprintf(xwnd, SIZEOF(xwnd), L"%p", hWnd);
		*smsg +=   xwnd;
	}
	else
		*smsg += L"<unknown>";

	*smsg += L", class=";

	if( cname )
	{
		if( HIWORD(cname) )
			*smsg += cname;
		else
		{
			WCHAR wname[256];
//			if( GlobalGetAtomNameW(LOWORD((DWORD)cname), wname, SIZEOF(wname)) )
			if( GlobalGetAtomNameW(LOWORD(PtrToUlong(cname)), wname, SIZEOF(wname)) )
				*smsg += wname;
			else
			{
				WCHAR      xcnm[128];
//				_snwprintf(xcnm, SIZEOF(xcnm), L"%8.8X", (ATOM)cname);
				_snwprintf(xcnm, SIZEOF(xcnm), L"%p", PtrToUlong(cname));
				*smsg +=   xcnm;
			}
		}
	}
	else
		*smsg += L"<unknown>";

	*smsg += L")";

	LogToIni(smsg->c_str(), indent);
	delete smsg;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
unsigned int LogRet(WORD ret)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %hu", ret);
	LogToIni(msg, true);
#endif
	return ret;
}


// ----------------------------------------------------------------------------
int LogRet(int ret)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %d", ret);
	LogToIni(msg, true);
#endif
	return ret;
}

// ----------------------------------------------------------------------------
unsigned int LogRet(unsigned int ret)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %lu", ret);
	LogToIni(msg, true);
#endif
	return ret;
}

// ----------------------------------------------------------------------------
LONG LogRet(LONG ret)
{
#ifdef _LOGRETS
	CHAR msg[64];
//	_snprintf(msg, SIZEOF(msg), "return code: %ld", ret);
	_snprintf(msg, SIZEOF(msg), "return code: 0x%8.8lx", ret);
	LogToIni(msg, true);
#endif
	return ret;
}
/*
// ----------------------------------------------------------------------------
BOOL LogRet(BOOL ret)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %s", ret ? "true" : "false");
	LogToIni(msg, true);
#endif
	return ret;
}*/

// ----------------------------------------------------------------------------
HANDLE LogRet(HANDLE ret)
{
#ifdef _LOGRETS
	CHAR      msg[128];
	_snprintf(msg, SIZEOF(msg), "return code: 0x%p", ret);
	LogToIni (msg, true);
#endif
	return ret;
}

// ----------------------------------------------------------------------------
//inline ATOM    LogRet(ATOM    ret) { return (ATOM)              LogRet((WORD)  ret ); }
inline DWORD   LogRet(DWORD   ret) { return (DWORD)  PtrToUlong(LogRet((HANDLE)ret)); }
inline HMODULE LogRet(HMODULE ret) { return (HMODULE)           LogRet((HANDLE)ret ); }

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LogRet(LPCSTR ret, DWORD err)
{
#ifdef _LOGRETS
	CHAR  msg[1024];
	LPSTR str = NULL;

	ByPassAllBeg();
	FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				   NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&str, 0, NULL);
	ByPassAllEnd();

	if( str )
	{
		LPSTR   chr = str + strlen(str) - 1;
		while( *chr < ' ' )
		{
			*chr = '\0';
			chr--;
		}
	}

//	_snprintf(msg, SIZEOF(msg), "return code: %s, last error: %lu (%s)", ret, err, str ? str : "<none given>");
	_snprintf(msg, SIZEOF(msg), "%s, last error: %lu (%s)", ret, err, str ? str : "<none given>");
	LogToIni(msg, true);

	if( str )
		LocalFree(str);
#endif
}

// ----------------------------------------------------------------------------
int LogRet(int ret, DWORD err)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %d", ret);
	LogRet(msg, err);
#endif
	return ret;
}

// ----------------------------------------------------------------------------
LONG LogRet(LONG ret, DWORD err)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %ld", ret);
	LogRet(msg, err);
#endif
	return ret;
}
/*
// ----------------------------------------------------------------------------
BOOL LogRet(BOOL ret, DWORD err)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %s", ret ? "true" : "false");
	LogRet(msg, err);
#endif
	return ret;
}*/

// ----------------------------------------------------------------------------
HANDLE LogRet(HANDLE ret, DWORD err)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: 0x%p", ret);
	LogRet(msg, err);
#endif
	return ret;
}

// ----------------------------------------------------------------------------
DWORD LogRet(DWORD ret, DWORD err)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %lu", ret);
	LogRet(msg, err);
#endif
	return ret;
}

// ----------------------------------------------------------------------------
UINT LogRet(UINT ret, DWORD err)
{
#ifdef _LOGRETS
	CHAR msg[64];
	_snprintf(msg, SIZEOF(msg), "return code: %lu", ret);
	LogRet(msg, err);
#endif
	return ret;
}

// ----------------------------------------------------------------------------
//inline ATOM    LogRet(ATOM    ret, DWORD err) { return (ATOM)              LogRet((WORD)  ret, err ); }
//inline DWORD   LogRet(DWORD   ret, DWORD err) { return (DWORD)  PtrToUlong(LogRet((HANDLE)ret, err)); }
inline HMODULE LogRet(HMODULE ret, DWORD err) { return (HMODULE)           LogRet((HANDLE)ret, err ); }
//inline UINT    LogRet(UINT    ret, DWORD err) { return (UINT)   PtrToUlong(LogRet((HANDLE)ret, err)); }

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LogToIni(LPCSTR msg, bool indent)
{
	if( gLogIt && msg && *msg )
	{
		CHAR   key[128];
		LPCSTR tab = "";
		ByPassAllBeg();
		_snprintf(key, SIZEOF(key), "%8.8d-%8.8d(%5.5d)", GetCurrentProcessId(), GetCurrentThreadId(), ++glogToIni);
		if( indent ) tab = "    ";
		astring      str = astring(key) + "=" + tab + msg + "\n";
		AppLog::Log (str.c_str(), gLogRunInfo < 2, false);
		ByPassAllEnd();
	}
}

// ----------------------------------------------------------------------------
void LogToIni(LPCWSTR msg, bool indent)
{
	if( gLogIt && msg && *msg )
	{
		WCHAR   key[128];
		LPCWSTR tab = L"";
		ByPassAllBeg();
		_snwprintf(key, SIZEOF(key), L"%8.8d-%8.8d(%5.5d)", GetCurrentProcessId(), GetCurrentThreadId(), ++glogToIni);
		if( indent )  tab = L"    ";
		wstring       str = wstring(key) + L"=" + tab + msg + L"\n";
		AppLog::Log  (str.c_str(), gLogRunInfo < 2, false);
		ByPassAllEnd();
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline LPCSTR GetLogA()
{
	return gproflogA;
}

// ----------------------------------------------------------------------------
inline LPCWSTR GetLogW()
{
	return gproflogW;
}
#endif // _LOGBUILD

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "apiHooks.cpp"

#ifdef BLDFROMAW
	#define  BLDANSI          // the ANSI version of the functions
	#undef   BLDUNICODE
	#include "defines.h"

//	#ifdef WFSPLUGIN
//	#include "portaWFS.cpp"
//	#endif
	#ifdef PRCPLUGIN
	#include "portaPrc.cpp"
	#endif
//	#ifdef REGPLUGIN
//	#include "portaReg.cpp"
//	#endif
//	#ifdef SHLPLUGIN
//	#include "shellMod.cpp"
//	#endif
//	#ifdef DRVPLUGIN
//	#include "fakeDrvs.cpp"
//	#endif
//	#ifdef NOAPLUGIN
//	#include "stopAnnoy.cpp"
//	#endif
//	#ifdef WIDPLUGIN
//	#include "winIdent.cpp"
//	#endif

	#define  BLDUNICODE       // the Unicode version of the functions
	#undef   BLDANSI
	#include "defines.h"

//	#ifdef WFSPLUGIN
//	#include "portaWFS.cpp"
//	#endif
	#ifdef PRCPLUGIN
	#include "portaPrc.cpp"
	#endif
//	#ifdef REGPLUGIN
//	#include "portaReg.cpp"
//	#endif
//	#ifdef SHLPLUGIN
//	#include "shellMod.cpp"
//	#endif
//	#ifdef DRVPLUGIN
//	#include "fakeDrvs.cpp"
//	#endif
//	#ifdef NOAPLUGIN
//	#include "stopAnnoy.cpp"
//	#endif
//	#ifdef WIDPLUGIN
//	#include "winIdent.cpp"
//	#endif

#else

	#ifdef WFSPLUGIN
	#include "portaWFS.cpp"
	#endif
	#ifdef PRCPLUGIN
	#include "portaPrc.cpp"
	#endif
	#ifdef REGPLUGIN
	#include "portaReg.cpp"
	#endif
	#ifdef SHLPLUGIN
	#include "shellMod.cpp"
	#endif
	#ifdef DRVPLUGIN
	#include "fakeDrvs.cpp"
	#endif
	#ifdef NOAPLUGIN
	#include "stopAnnoy.cpp"
	#endif
	#ifdef WIDPLUGIN
	#include "winIdent.cpp"
	#endif

#endif

#ifdef _MODBUILD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
fnline void GetCaller()
{
	if( gModGetCaller )
	{
		HMODULE   hModule = HookLibGetCaller();
		SetCaller(hModule);
	}
}

// ----------------------------------------------------------------------------
void SetCaller(HMODULE hModule)
{
	if( (char *)gsCaller && hModule != ghInstance )
	{
//		CHAR caller[MAXPATH] = "";
		CHAR caller[MAXPATH];

		ByPassAllBeg();
		bool okay = GetModuleFileNameA(hModule, caller, MAXPATH) != 0;
		ByPassAllEnd();

		if( okay && *caller )
		{
//			CHAR file[MAXPATH] = "", ext[MAXPATH] = "";
			CHAR file[MAXPATH], ext[MAXPATH];
			_splitpath(caller, NULL, NULL, file, ext);
			_snprintf(caller, SIZEOF(caller), "%s%s", file, ext);
			_strlwr(caller);
			strcpy((char *)gsCaller, caller);
		}
	}
}
#endif // _MODBUILD

#ifdef _LOGBUILD
// ----------------------------------------------------------------------------
void LogCaller()
{
#ifdef _MODBUILD
	CHAR msg[1024];
	_snprintf(msg, SIZEOF(msg), "** caller=%s", (char*)gsCaller);
#else
	LPCSTR msg = "** caller=<unknown>";
#endif
	LogIt(msg, (HKEY)NULL, (LPCSTR)NULL, true);
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline bool InList(const astringsA& lst, LPCSTR str)
{
	return std::binary_search(lst.begin(), lst.end(), str);
}

// ----------------------------------------------------------------------------
inline bool ByPass(const astringsA& exc, const astringsA& inc, LPCSTR str, bool ifEmpty)
{
	if( exc.size() == 0 && inc.size() == 0 ) return ifEmpty;
	bool   bypass  =       exc.size() == 1 && exc[0] == "*";

	if(    bypass  == false && InList(exc, str) ) bypass = true;
	if(    bypass  == true  && InList(inc, str) ) bypass = false;
	return bypass;
}

#ifdef _MODBUILD
#if defined(REGPLUGIN) || defined(WFSPLUGIN)
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ByPassModule()
{
	bool bypass = false;

	if( gModGetCaller )
	{
		char    caller[MAXPATH];
		strcpy (caller, (char *)gsCaller);
		_strlwr(caller);

		bypass = ByPass(gModExcludesA, gModIncludesA, caller, false);

		if( bypass )
		{
			static LPCSTR fixed[] = { JPEFILEA, "aclayers.dll", "acgenral.dll",
			#ifdef MCHFILEA
									  MCHFILEA
			#endif
									};

			for( int f = 0; f < SIZEOF(fixed); f++ )
			{
				if( strcmp(caller, fixed[f]) == 0 )
				{
					bypass = false;
					break;
				}
			}
		}
	}

#ifdef _LOGBUILD
	{
		CHAR    msg[1024];
		_snprintf(msg, SIZEOF(msg), "ByPassModule: %s", bypass ? "yes" : "no");
		LogIt  (msg, (HKEY)NULL, (LPCSTR)NULL, true);
	}
#endif

	return bypass;
}
#endif
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool MakeHook(LPCSTR apiFunc, HMODULE hModule, bool useAnsi, bool init)
{
	bool hook = false;

	if( gHookAll )
	{
		hook  = init;
	}
	else
	{
		if( (!hModule || (hModule && GetProcAddress(hModule, apiFunc+3))) &&
			( useAnsi ||  apiFunc[strlen(apiFunc)-1] != 'A') )
		{
			bool    hkin;
			CHAR    lwrFunc[MAXPATH];
			strcpy (lwrFunc, apiFunc);
			_strlwr(lwrFunc);
			hook = !ByPass(gHokExcludesA, gHokIncludesA, lwrFunc, false);
#ifdef DEFERHKS
			hkin = !ByPass(gIniExcludesA, gIniIncludesA, lwrFunc, false);
#else
			hkin =  true;
#endif
			if( hook )
			{
				if( init ) hook =  hkin; // only hook hookables that are in the init list
				else       hook = !hkin; // only hook hookables that aren't in the init list
			}
		}
	}

#ifdef _LOGBUILD
	{
		CHAR    msg[1024];
		_snprintf(msg, SIZEOF(msg), "** %s hook now=%s", apiFunc, hook ? "yes" : "no");
		LogIt  (msg, (HKEY)NULL, (LPCSTR)NULL, true);
	}
#endif

	return hook;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace prt
{
/*
#if !defined(REGPLUGIN) && !defined(WFSPLUGIN)
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(bool skipIni, pipeData& pipedata)
{
	#if PIPEVERS == PIPEVERS1 || PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4
	strcpy(gwfsprf1A, gPipeData.wfsIni);
	strcpy(gwfsprf2A, gPipeData.wfsIni);
	strcpy(gportwfsA, gPipeData.wfsDat);
	#endif
	#if PIPEVERS == PIPEVERS2
	strcpy(gwfsprf1A, gPipeData.paths+gPipeData.wfsIni);
	strcpy(gwfsprf2A, gPipeData.paths+gPipeData.wfsIni);
	strcpy(gportwfsA, gPipeData.paths+gPipeData.wfsDat);
	#endif

	astringsA gWFSIncludesA, gWFSExcludesA, gWFSIgnoresA;
	bool      redirect = true;

	#ifdef _LOGBUILD
	SetPrfA(skipIni, "Redirection", false, gwfsprf2A, redirect, gwfsprf1A, gwfsprf2A, gportwfsA, gWFSExcludesA, gWFSIncludesA, gWFSIgnoresA, gproflogA);
	#else
	SetPrfA(skipIni, "Redirection", false, gwfsprf2A, redirect, gwfsprf1A, gwfsprf2A, gportwfsA, gWFSExcludesA, gWFSIncludesA, gWFSIgnoresA);
	#endif

	gPipeData.redirMisc = true;
}
#endif // !REGPLUGIN && !WFSPLUGIN*/

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(bool skipIni, const pipeData& pipedata, astring& name, astrings& log)
{
#ifdef BASICLOG
	CHAR msg[1024], *yes = "yes", *no = "no";

	name = "Portablizer";

#ifdef    _USESEH
	_snprintf(msg,  SIZEOF(msg), "   Capture SEH:       %s",  gUseSEH ? yes : no);
	log.push_back(msg);
#endif
#ifdef _USENTDLL
	_snprintf(msg,  SIZEOF(msg), "   Hook NT APIs:      %s",  gHookNT ? yes : no);
	log.push_back(msg);
#endif
#ifdef USELOCK
	_snprintf(msg,  SIZEOF(msg), "   Single thread:     %s",  gSerializeIt ? yes : no);
	log.push_back(msg);
#endif
#ifdef BASICLOG
	_snprintf(msg,  SIZEOF(msg), "   Logging mode:      %d", (int)gLogRunInfo);
	log.push_back(msg);
#endif
#ifdef TIMEFUNCS
	_snprintf(msg,  SIZEOF(msg), "   Logging funcs:     %s",  gTimeFuncs ? yes : no);
	log.push_back(msg);
#endif
#ifdef BASICLOG
	_snprintf(msg,  SIZEOF(msg), "   Logging path:      %s",  gLogRunPathA.size() ? gLogRunPathA.c_str() : "<none given>");
	log.push_back(msg);
#endif
#ifdef DISCOVER
	_snprintf(msg,  SIZEOF(msg), "   Discovery mode:    %d", (int)pipedata.discovery);
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   Discovery job ID:  %lu", pipedata.jobPID);
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   Discovery jobpath: %s",  *pipedata.jobIni ? pipedata.jobIni : "<none given>");
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   Discovery path:    %s",  gDiscoveryPathA.size() ? gDiscoveryPathA.c_str() : "<none given>");
	log.push_back(msg);
#endif
	log.push_back("\r\n");
#endif

//#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	bool    incall, excall, incsome, excsome;
	astring incttl, excttl, incmsg,  excmsg;
//#endif

//#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	incall  = gHokIncludesA.size() == 0;
	excall  = gHokExcludesA.size() == 1 && gHokExcludesA[0] == "*";
	incsome = gHokIncludesA.size() >  0;
	excsome = gHokExcludesA.size() >  0;
	incttl  = "Funcs redirected";
	excttl  = "Not redirected";
	incmsg  = "<everything except \"" + excttl + "\">";
	excmsg  = "<everything except \"" + incttl + "\">";

#ifdef BASICLOG
	log.push_back("-- API Hooks");
	InitLog(incttl+": ", incmsg, gHCSIncludesA, incall, incsome, log);
	InitLog(excttl+": ", excmsg, gHCSExcludesA, excall, excsome, log);
#endif

	gHCSIncludesA.clear();
	gHCSExcludesA.clear();
	gHCSIncludesW.clear();
	gHCSExcludesW.clear();

#ifdef BASICLOG
	log.push_back("\r\n");
#endif
//#endif

//#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	incall  = gIniIncludesA.size() == 0;
	excall  = gIniExcludesA.size() == 1 && gIniExcludesA[0] == "*";
	incsome = gIniIncludesA.size() >  0;
	excsome = gIniExcludesA.size() >  0;
	incttl  = "Funcs init hooked";
	excttl  = "Not init hooked";
	incmsg  = "<everything except \"" + excttl + "\">";
	excmsg  = "<everything except \"" + incttl + "\">";

#ifdef BASICLOG
	log.push_back("-- API Init Hooks");
	InitLog(incttl+": ", incmsg, gICSIncludesA, incall, incsome, log);
	InitLog(excttl+": ", excmsg, gICSExcludesA, excall, excsome, log);
#endif

	gICSIncludesA.clear();
	gICSExcludesA.clear();
	gICSIncludesW.clear();
	gICSExcludesW.clear();

#ifdef BASICLOG
	log.push_back("\r\n");
#endif
//#endif

#ifdef _MODBUILD
#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	incall  = gModIncludesA.size() == 0;
	excall  = gModExcludesA.size() == 1 && gModExcludesA[0] == "*";
	incsome = gModIncludesA.size() >  0;
	excsome = gModExcludesA.size() >  0;
	incttl  = "Codes redirected";
	excttl  = "Not redirected";
	incmsg  = "<everything except \"" + excttl + "\">";
	excmsg  = "<everything except \"" + incttl + "\">";

#ifdef BASICLOG
	log.push_back("-- Modules");
	InitLog(incttl+": ", incmsg, gMCSIncludesA, incall, incsome, log);
	InitLog(excttl+": ", excmsg, gMCSExcludesA, excall, excsome, log);
#endif

	gMCSIncludesA.clear();
	gMCSExcludesA.clear();
	gMCSIncludesW.clear();
	gMCSExcludesW.clear();

#ifdef BASICLOG
	log.push_back("\r\n");
#endif
#endif
#endif

#ifdef PRCPLUGIN
	prc::Init(pipedata, log);
#endif

#ifdef REGPLUGIN
	reg::Init(pipedata, log, skipIni, gMapdMemReg, gPipeMemReg);
#endif

#ifdef WFSPLUGIN
	wfs::Init(pipedata, log, skipIni);
#endif
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(bool skipIni, const pipeData& pipedata, wstring& name, wstrings& log)
{
#ifdef BASICLOG
	WCHAR   msg[1024];
	LPCWSTR yes = L"yes", no = L"no";

	name = L"Portablizer";

#ifdef    _USESEH
	_snwprintf(msg,  SIZEOF(msg), L"   Capture SEH:       %s",  gUseSEH ? yes : no);
	log.push_back(msg);
#endif
#ifdef _USENTDLL
	_snwprintf(msg,  SIZEOF(msg), L"   Hook NT APIs:      %s",  gHookNT ? yes : no);
	log.push_back(msg);
#endif
#ifdef USELOCK
	_snwprintf(msg,  SIZEOF(msg), L"   Single thread:     %s",  gSerializeIt ? yes : no);
	log.push_back(msg);
#endif
#ifdef BASICLOG
	_snwprintf(msg,  SIZEOF(msg), L"   Logging mode:      %d", (int)gLogRunInfo);
	log.push_back(msg);
#endif
#ifdef TIMEFUNCS
	_snwprintf(msg,  SIZEOF(msg), L"   Logging funcs:     %s",  gTimeFuncs ? yes : no);
	log.push_back(msg);
#endif
#ifdef BASICLOG
	_snwprintf(msg,  SIZEOF(msg), L"   Logging path:      %s",  gLogRunPathW.size() ? gLogRunPathW.c_str() : L"<none given>");
	log.push_back(msg);
#endif
#ifdef DISCOVER
	_snwprintf(msg,  SIZEOF(msg), L"   Discovery mode:    %d", (int)pipedata.discovery);
	log.push_back(msg);
	_snwprintf(msg,  SIZEOF(msg), L"   Discovery job ID:  %lu", pipedata.jobPID);
	log.push_back(msg);
	_snwprintf(msg,  SIZEOF(msg), L"   Discovery jobpath: %s",  *pipedata.jobIni ? pipedata.jobIni : L"<none given>");
	log.push_back(msg);
	_snwprintf(msg,  SIZEOF(msg), L"   Discovery path:    %s",  gDiscoveryPathW.size() ? gDiscoveryPathW.c_str() : L"<none given>");
	log.push_back(msg);
#endif
	log.push_back(L"\r\n");
#endif

//#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	bool    incall, excall, incsome, excsome;
	wstring incttl, excttl, incmsg,  excmsg;
//#endif

//#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	incall  = gHokIncludesW.size() == 0;
	excall  = gHokExcludesW.size() == 1 && gHokExcludesW[0] == L"*";
	incsome = gHokIncludesW.size() >  0;
	excsome = gHokExcludesW.size() >  0;
	incttl  = L"Funcs redirected";
	excttl  = L"Not redirected";
	incmsg  = L"<everything except \"" + excttl + L"\">";
	excmsg  = L"<everything except \"" + incttl + L"\">";

#ifdef BASICLOG
	log.push_back(L"-- API Hooks");
	InitLog(incttl+L": ", incmsg, gHCSIncludesW, incall, incsome, log);
	InitLog(excttl+L": ", excmsg, gHCSExcludesW, excall, excsome, log);
#endif

	gHCSIncludesA.clear();
	gHCSExcludesA.clear();
	gHCSIncludesW.clear();
	gHCSExcludesW.clear();

#ifdef BASICLOG
	log.push_back(L"\r\n");
#endif
//#endif

//#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	incall  = gIniIncludesW.size() == 0;
	excall  = gIniExcludesW.size() == 1 && gIniExcludesW[0] == L"*";
	incsome = gIniIncludesW.size() >  0;
	excsome = gIniExcludesW.size() >  0;
	incttl  = L"Funcs init hooked";
	excttl  = L"Not init hooked";
	incmsg  = L"<everything except \"" + excttl + L"\">";
	excmsg  = L"<everything except \"" + incttl + L"\">";

#ifdef BASICLOG
	log.push_back(L"-- API Init Hooks");
	InitLog(incttl+L": ", incmsg, gICSIncludesW, incall, incsome, log);
	InitLog(excttl+L": ", excmsg, gICSExcludesW, excall, excsome, log);
#endif

	gICSIncludesA.clear();
	gICSExcludesA.clear();
	gICSIncludesW.clear();
	gICSExcludesW.clear();

#ifdef BASICLOG
	log.push_back(L"\r\n");
#endif
//#endif

#ifdef _MODBUILD
#if defined(REGPLUGIN) || defined(WFSPLUGIN)
	incall  = gModIncludesW.size() == 0;
	excall  = gModExcludesW.size() == 1 && gModExcludesW[0] == L"*";
	incsome = gModIncludesW.size() >  0;
	excsome = gModExcludesW.size() >  0;
	incttl  = L"Codes redirected";
	excttl  = L"Not redirected";
	incmsg  = L"<everything except \"" + excttl + L"\">";
	excmsg  = L"<everything except \"" + incttl + L"\">";

#ifdef BASICLOG
	log.push_back(L"-- Modules");
	InitLog(incttl+L": ", incmsg, gMCSIncludesW, incall, incsome, log);
	InitLog(excttl+L": ", excmsg, gMCSExcludesW, excall, excsome, log);
#endif

	gMCSIncludesA.clear();
	gMCSExcludesA.clear();
	gMCSIncludesW.clear();
	gMCSExcludesW.clear();

#ifdef BASICLOG
	log.push_back(L"\r\n");
#endif
#endif
#endif

#ifdef PRCPLUGIN
	prc::Init(pipedata, log);
#endif

#ifdef REGPLUGIN
	reg::Init(pipedata, log, skipIni, gMapdMemReg, gPipeMemReg);
#endif

#ifdef WFSPLUGIN
	wfs::Init(pipedata, log, skipIni);
#endif
}

#endif // _JPEANSI

#ifdef BASICLOG
#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void InitLog(const astring& ttl, const astring& allmsg, const astringsA& list, bool all, bool some, astrings& log)
{
	CHAR    msg[1024];
	LPCSTR  fmt = "   %18.18s %s";
	astring txt = all  ? allmsg : (some ? list[0] : "<nothing>");
	_snprintf(msg, SIZEOF(msg), fmt, ttl.c_str(), txt.c_str());
	log.push_back(msg);

	if( !all && list.size() > 1 )
	{
		for( size_t k = 1; k < list.size(); k++ )
		{
			_snprintf(msg, SIZEOF(msg), fmt, " ", list[k].c_str());
			log.push_back(msg);
		}
	}
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void InitLog(const wstring& ttl, const wstring& allmsg, const wstringsA& list, bool all, bool some, wstrings& log)
{
	WCHAR   msg[1024];
	LPCWSTR fmt = L"   %18.18s %s";
	wstring txt = all  ? allmsg : (some ? list[0] : L"<nothing>");
	_snwprintf(msg, SIZEOF(msg), fmt, ttl.c_str(), txt.c_str());
	log.push_back(msg);

	if( !all && list.size() > 1 )
	{
		for( size_t k = 1; k < list.size(); k++ )
		{
			_snwprintf(msg, SIZEOF(msg), fmt, L" ", list[k].c_str());
			log.push_back(msg);
		}
	}
}

#endif // _JPEANSI
#endif // BASICLOG

} // namespace prt

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
VOID HookAPIs(const pipeData& pipedata, bool winNT, bool hookNT, bool launchApp, FILETIME* begTime, FILETIME* endTime)
{
	if(  begTime )
		*begTime = sys::GetFTime();

	HookLibHookBeg(launchApp);
//	HookLibHookBeg(false);

	HMODULE hAdvApi = GetModuleHandleA("advapi32.dll");
	HMODULE hKernel = GetModuleHandleA("kernel32.dll");

	#ifdef PRCPLUGIN
	if( pipedata.redirMisc )
	{
		#ifdef BLDFROMAW
		prc::HookAPIsA(pipedata.redirMSI, winNT);
		prc::HookAPIsW(pipedata.redirMSI, winNT);
		#else
		prc::HookAPIs (pipedata.redirMSI, winNT, true);
		#endif
	}
	#endif

	#ifdef REGPLUGIN
	if( pipedata.redirReg )
		reg::HookAPIs(winNT, hAdvApi, true);
	#endif

	#ifdef WFSPLUGIN
	if( pipedata.redirWFS )
		wfs::HookAPIs(winNT, hookNT, hKernel, true);
	#endif

	#ifdef SHLPLUGIN
	shl::HookAPIs(winNT);
	#endif

	#ifdef DRVPLUGIN
	drv::HookAPIs(winNT, true);
	#endif

	#ifdef NOAPLUGIN
	noy::HookAPIs(winNT);
	#endif

	#ifdef WIDPLUGIN
	if( pipedata.drawIcon || pipedata.drawFrame || pipedata.flashDisc || pipedata.iconDisc )
		wid::HookAPIs(winNT);
	#endif

//	MemIniClear();

//	HookLibHookEnd(!pipedata.discovery);
//	HookLibHookEnd(false);
	HookLibHookEnd(true);

	if(  endTime )
		*endTime = sys::GetFTime();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
VOID UnHookAPIs(const pipeData& pipedata, bool winNT, bool hookNT)
{
	HMODULE hAdvApi = GetModuleHandleA("advapi32.dll");
	HMODULE hKernel = GetModuleHandleA("kernel32.dll");

	#ifdef PRCPLUGIN
	if( pipedata.redirMisc )
	{
		#ifdef BLDFROMAW
		prc::UnHookAPIsA(pipedata.redirMSI, winNT);
		prc::UnHookAPIsW(pipedata.redirMSI, winNT);
		#else
		prc::UnHookAPIs (pipedata.redirMSI, winNT);
		#endif
	}
	#endif

	#ifdef REGPLUGIN
	if( pipedata.redirReg )
		reg::UnHookAPIs(winNT, hAdvApi);
	#endif

	#ifdef WFSPLUGIN
	if( pipedata.redirWFS )
		wfs::UnHookAPIs(winNT, hookNT, hKernel);
	#endif

	#ifdef SHLPLUGIN
	shl::UnHookAPIs(winNT);
	#endif

	#ifdef DRVPLUGIN
	drv::UnHookAPIs(winNT);
	#endif

	#ifdef NOAPLUGIN
	noy::UnHookAPIs(winNT);
	#endif

	#ifdef WIDPLUGIN
	if( pipedata.drawIcon || pipedata.drawFrame || pipedata.flashDisc || pipedata.iconDisc )
		wid::UnHookAPIs(winNT);
	#endif

	HookLibUnHook();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ChkPrfA(LPSTR profile, LPCSTR drv, LPCSTR dir, LPCSTR fnm, bool appReg=true, bool appIni=false)
{
	_snprintf(profile, MAXPATH, "%s%s%s", drv, dir, fnm);

	if( appReg ) strcat(profile, "_registry.reg");
	if( appIni ) strcat(profile, "_" DLLNAMEA ".ini");
	return PathExists(profile);
}

// ----------------------------------------------------------------------------
bool ChkPrfW(LPWSTR profile, LPCWSTR drv, LPCWSTR dir, LPCWSTR fnm, bool appReg=true, bool appIni=false)
{
	_snwprintf(profile, MAXPATH, L"%s%s%s", drv, dir, fnm);

	if( appReg ) wcscat(profile, L"_registry.reg");
	if( appIni ) wcscat(profile, L"_" DLLNAMEW L".ini");
	return PathExists(profile);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ChkIniA(LPCSTR sect, LPSTR inf, LPSTR in1)
{
	CHAR drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];

	strcpy(in1, inf);

	ByPassAllBeg();
	size_t len = GetPrivateProfileStringA(sect, "Ini", "", inf, MAXPATH, in1);
	ByPassAllEnd();

	if( *inf )
		len = GetFullPathA(in1, inf, inf);
	else
		strcpy(inf, in1);

	_splitpath(inf, drv, dir, fnm, ext);
	strcat(fnm, ext);

	return ChkPrfA(inf, drv, dir, fnm, false, false);
}

// ----------------------------------------------------------------------------
bool ChkIniW(LPCWSTR sect, LPWSTR inf, LPWSTR in1)
{
	WCHAR drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];

	wcscpy(in1, inf);

	ByPassAllBeg();
	size_t len = GetPrivateProfileStringW(sect, L"Ini", L"", inf, MAXPATH, in1);
	ByPassAllEnd();

	if( *inf )
		len = GetFullPathW(in1, inf, inf);
	else
		wcscpy(inf, in1);

	_wsplitpath(inf, drv, dir, fnm, ext);
	wcscat(fnm, ext);

	return ChkPrfW(inf, drv, dir, fnm, false, false);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void GetIniLists(LPCSTR sect, LPCSTR inf, LPCSTR edrv, LPCSTR edir, LPCSTR efnm, astringsA** lst)
{
	LPCSTR pfx[] = { "Exclude", "Include", "Ignore" };

	for( size_t p = 0; p < SIZEOF(pfx); p++ )
	{
		if( !lst[p] ) continue;

		astring ssect = astring(sect) + pfx[p];
		LPCSTR  psect = ssect.c_str();

		#ifdef _LOGBUILD
		astring  msg  = "SetPrfA: Reading " + ssect + " paths";
		LogToIni(msg.c_str(), true);
		#endif

		astringsA             keys, vals;
		GetIniSectVals(psect, keys, vals);

		for( size_t v = 0; v < vals.size(); v++ )
		{
			vals[v] = Detokenize(edrv, edir, efnm, NULL, NULL, NULL, vals[v]);
			lst[p]->push_back(vals[v]);

			#ifdef _LOGBUILD
			LogToIni(vals[v].c_str(), true);
			#endif
		}

		std::sort(lst[p]->begin(), lst[p]->end(), str::astringLess);
	}
}

// ----------------------------------------------------------------------------
void GetIniLists(LPCSTR sect, LPCWSTR inf, LPCWSTR edrv, LPCWSTR edir, LPCWSTR efnm, astringsA** lst)
{
	LPCSTR pfx[] = { "Exclude", "Include", "Ignore" };

	CHAR   adrv[1024], adir[1024], afnm[1024];

	strcpy(adrv, edrv ? WCharToChar(edrv).c_str() : "");
	strcpy(adir, edir ? WCharToChar(edir).c_str() : "");
	strcpy(afnm, efnm ? WCharToChar(efnm).c_str() : "");

	for( size_t p = 0; p < SIZEOF(pfx); p++ )
	{
		if( !lst[p] ) continue;

		astring ssect = astring(sect) + pfx[p];
		LPCSTR  psect = ssect.c_str();

		#ifdef _LOGBUILD
		astring  msg  = "SetPrfA: Reading " + ssect + " paths";
		LogToIni(msg.c_str(), true);
		#endif

		astringsA             keys, vals;
		GetIniSectVals(psect, keys, vals);

		for( size_t v = 0; v < vals.size(); v++ )
		{
			vals[v] = Detokenize(adrv, adir, afnm, NULL, NULL, NULL, vals[v]);
			lst[p]->push_back(vals[v]);

			#ifdef _LOGBUILD
			LogToIni(vals[v].c_str(), true);
			#endif
		}

		std::sort(lst[p]->begin(), lst[p]->end(), str::astringLess);
	}
}

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
#ifdef _LOGBUILD
void SetPrfA(bool skipIni, LPCSTR sect, bool reg, LPCSTR ino, bool& redirect, LPSTR iniOut1, LPSTR iniOut2, LPSTR datOut, astringsA& excsA, astringsA& incsA, astringsA& ignsA, LPSTR profLog)
#else
void SetPrfA(bool skipIni, LPCSTR sect, bool reg, LPCSTR ino, bool& redirect, LPSTR iniOut1, LPSTR iniOut2, LPSTR datOut, astringsA& excsA, astringsA& incsA, astringsA& ignsA)
#endif
{
	LOGMIS("SetPrfA: ENTERING", (LPCSTR)NULL, true);

	size_t len;
	CHAR   datIn[MAXPATH], adir[MAXPATH];
	CHAR   inf  [MAXPATH], in1 [MAXPATH], pth [MAXPATH];
	CHAR   edrv [MAXPATH], edir[MAXPATH], efnm[MAXPATH];
	CHAR   ddrv [MAXPATH], ddir[MAXPATH], dfnm[MAXPATH];
	bool   ini = false, set = false;

	_splitpath(gaexePath, edrv, edir, efnm, NULL);
	_splitpath(gadllPath, ddrv, ddir, dfnm, NULL);

	#ifdef _LOGBUILD
	{
	CHAR     msg[4096];
	_snprintf(msg, SIZEOF(msg), "SetPrfA: Entry - sect=%s, reg=%s, skipIni=%s", sect, reg ? "yes" : "no", skipIni ? "yes" : "no");
	LogToIni(msg, true);
	_snprintf(msg, SIZEOF(msg), "SetPrfA: Entry - exePath=%s, drv=%s, dir=%s, fnm=%s", gaexePath, edrv, edir, efnm);
	LogToIni(msg, true);
	_snprintf(msg, SIZEOF(msg), "SetPrfA: Entry - dllPath=%s, drv=%s, dir=%s, fnm=%s", gadllPath, ddrv, ddir, dfnm);
	LogToIni(msg, true);
	}
	#endif

	if( skipIni )
	{
		strcpy(inf,   iniOut1);
		strcpy(in1,   iniOut1);
		strcpy(datIn, datOut);
		ini = true;
	}
	else
	{
		#if PIPEVERS > PIPEVERS2
		if( gPipeData.justPipeDat )
		{
			strcpy(inf,   iniOut1);
			strcpy(in1,   iniOut1);
			strcpy(datIn, datOut);
			ini =  PathExists(inf);
		}
		else
		#endif
		{
			CHAR iniIn[MAXPATH];
			CHAR idrv [MAXPATH], idir[MAXPATH], ifnm[MAXPATH];
			CHAR tdrv [MAXPATH], tdir[MAXPATH], tfnm[MAXPATH];

			strcpy(iniIn, iniOut1);
			strcpy(datIn, datOut);

			_splitpath(iniIn, idrv, idir, ifnm, NULL);
			_splitpath(datIn, tdrv, tdir, tfnm, NULL);

			{
				if( ini == false ) // appname_jauntePE.ini  in exe dir?
				{
					ini =  ChkPrfA(inf, edrv, edir, efnm,     false, true);
					if( ini ) ini = ChkIniA(sect, inf, in1);
				}
				if( ini == false ) // JauntePE_jauntePE.ini in exe dir?
				{
					ini =  ChkPrfA(inf, edrv, edir, APPNAMEA, false, true);
					if( ini ) ini = ChkIniA(sect, inf, in1);
				}
			}

			if( _stricmp(tdrv, edrv) || _stricmp(tdir, edir) )
			{
				if( ini == false ) // appname_jauntePE.ini  in dat dir?
				{
					ini =  ChkPrfA(inf, tdrv, tdir, efnm,     false, true);
					if( ini ) ini = ChkIniA(sect, inf, in1);
				}
				if( ini == false ) // JauntePE_jauntePE.ini in dat dir?
				{
					ini =  ChkPrfA(inf, tdrv, tdir, APPNAMEA, false, true);
					if( ini ) ini = ChkIniA(sect, inf, in1);
				}
			}

			if( _stricmp(idrv, edrv) || _stricmp(idir, edir) ||
				_stricmp(idrv, tdrv) || _stricmp(idir, tdir) )
			{
				if( ini == false ) // appname_jauntePE.ini  in ini dir?
				{
					ini =  ChkPrfA(inf, idrv, idir, efnm,     false, true);
					if( ini ) ini = ChkIniA(sect, inf, in1);
				}
				if( ini == false ) // JauntePE_jauntePE.ini in ini dir?
				{
					ini =  ChkPrfA(inf, idrv, idir, APPNAMEA, false, true);
					if( ini ) ini = ChkIniA(sect, inf, in1);
				}
			}

			if( _stricmp(ddrv, edrv) || _stricmp(ddir, edir) ||
				_stricmp(ddrv, tdrv) || _stricmp(ddir, tdir) ||
				_stricmp(ddrv, idrv) || _stricmp(ddir, idir) )
			{
				if( ini == false ) // appname_jauntePE.ini  in dll dir?
				{
					ini =  ChkPrfA(inf, ddrv, ddir, efnm,     false, true);
					if( ini ) ini = ChkIniA(sect, inf, in1);
				}
				if( ini == false ) // JauntePE_jauntePE.ini in dll dir?
				{
					ini =  ChkPrfA(inf, ddrv, ddir, APPNAMEA, false, true);
					if( ini ) ini = ChkIniA(sect, inf, in1);
				}
			}

			if( ini == false )
			{
				strcpy(inf,   iniOut1);
				strcpy(in1,   iniOut1);
				strcpy(datIn, datOut);
				ini =  PathExists(inf);
			}
		}
	}

	if( ini )
	{
#if PIPEVERS > PIPEVERS2
		if( !gPipeData.justPipeDat )
#endif
		{
			if( skipIni )
			{
				jpeKeyVal jkvs[] = { jkvBool, "Use", &redirect };
				GetIniSectVals(sect, jkvs, SIZEOF(jkvs));
			}
			else
			{
				ByPassAllBeg();
				redirect = GetPrivateProfileIntA(sect, "Use", redirect ? 1 : 0, inf) == 1;
				ByPassAllEnd();
			}
		}

		// following commented out since it must go through no matter what
		// to get possible hook and module settings

//		if( redirect )
		{
			*pth = '\0';
			_snprintf(adir, SIZEOF(adir), "%s%s", edrv, edir);
			adir[strlen(adir)-1] = '\0'; // get rid of trailing slash

#if PIPEVERS > PIPEVERS2
			if( !gPipeData.justPipeDat )
#endif
			{
				if( skipIni )
				{
					astring   spth;
					jpeKeyVal jkvs[] = { jkvAStr, "Data", &spth };
					GetIniSectVals(sect, jkvs, SIZEOF(jkvs));
					if( spth.size() ) strcpy(pth, spth.c_str());
				}
				else
				{
					ByPassAllBeg();
					len = GetPrivateProfileStringA(sect, "Data", "", pth, SIZEOF(pth), inf);
					ByPassAllEnd();
				}
			}

			if( *pth )
			{
				astring p    = pth;
				LPCSTR  inip = skipIni ? (reg ? gPipeData.regIni : gPipeData.wfsIni) : inf;
				p            = Detokenize(edrv, adir, efnm, NULL, NULL, NULL, p);
				len          = GetFullPathA(inip, p.c_str(), datOut);
				set          = true; // use ini-specified portable path
			}

#if defined(REGPLUGIN) || defined(WFSPLUGIN)
			bool skipwfs = !reg && ino && _stricmp(inf, ino) == 0;
#else
			bool skipwfs = false;
			gPipeData.redirMisc = true;
#endif

			if( !skipIni && (reg || !ino || !skipwfs) )
			{
//				astring msg  = "Before MemIniInit call: inf=\"";
//				msg         += inf;
//				msg         += "\", ino=\"";
//				msg         += ino ? ino : "<null>";
//				msg         += "\"\n";
//				OutputDebugStringA(msg.c_str());
				MemIniInit(inf, gSkipMem);
			}

#if PIPEVERS > PIPEVERS2
			if( !gPipeData.justPipeDat )
#endif
			{
				static jpeKeyVal jkvs[] =
				{
					jkvBool,  "LaunchApp",     &gPipeData.launchApp,
					#ifdef    _USESEH
					jkvBool,  "UseSEH",        &gUseSEH,
					#endif
					#ifdef    _USENTDLL
					jkvBool,  "HookNT",        &gHookNT,
					#endif
					#ifdef     BASICLOG
					jkvByte,  "Logging",       &gLogRunInfo,
					jkvAStr,  "LogPath",       &gLogRunPathA,
					#endif
					#ifdef     TIMEFUNCS
					jkvBool,  "LogFuncs",      &gTimeFuncs,
					#endif
					#ifdef     DISCOVER
					jkvByte,  "Discovery",     &gPipeData.discovery,
					jkvAStr,  "DiscoveryPath", &gDiscoveryPathA,
					#endif
					#ifdef     WIDPLUGIN
					jkvByte,  "IdentMode",     &wid::gIdentMode,
					#ifdef     USETOTRAY
					jkvBool,  "MinToTray",     &wid::gMinToTray,
					#endif
					#ifdef     USEREDUCE
					jkvByte,  "ReduceMem",     &wid::gReduceMem,
					#endif
					jkvBool,  "UseIcon",       &gPipeData.drawIcon,
					jkvBool,  "ModFrame",      &gPipeData.drawFrame,
					jkvBool,  "FlashDisco",    &gPipeData.flashDisc,
					jkvBool,  "IconDisco",     &gPipeData.iconDisc,
					jkvColor, "InnerColor",    &gPipeData.frameInner,
					jkvColor, "OuterColor",    &gPipeData.frameOuter,
					#endif
					#ifdef     REGPLUGIN
					jkvByte,  "MemRegistry",   &gPipeData.memReg,
					jkvBool,  "FillRegistry",  &gPipeData.filReg,
					jkvBool,  "RegMerge",      &gPipeData.regMerge,
					jkvBool,  "RegIgnDel",     &gPipeData.regIgnDel,
					jkvByte,  "RegTokens",     &reg::gRegTokens,
					#ifdef     REGDBASE
					jkvBool,  "RegDBase",      &reg::gMemKeys.dbase,
					#endif
					#endif
					#ifdef     WFSPLUGIN
					jkvBool,  "ExcludeAppDir", &gPipeData.excAppDir,
					jkvBool,  "WFSMerge",      &gPipeData.wfsMerge,
					#endif
					#ifdef     PRCPLUGIN
					jkvBool,  "RedirMisc",     &gPipeData.redirMisc,
					jkvBool,  "RedirMSI",      &gPipeData.redirMSI,
					#endif
					#ifdef     USELOCK
					jkvBool,  "SingleThread",  &gSerializeIt
					#endif
				};

				if( reg || !ino || !skipwfs )
				{
					LOGMIS("SetPrfA: Retrieving [Redirection] settings", (LPCSTR)NULL, true);

					GetIniSectVals("Redirection", jkvs, SIZEOF(jkvs));

					static CHAR epid[16], epsd[16], epst[16];
					static bool gpid = false;

					if( gpid == false )
					{
						gpid =  true;

						SYSTEMTIME pst;
						FILETIME   pct, pet, pkt, put;

						ntGetProcessTimes(GetCurrentProcess(), &pct, &pet, &pkt, &put);
						FileTimeToSystemTime(&pct, &pst);

						_snprintf(epid, SIZEOF(epid), "%lu",                GetCurrentProcessId());
						_snprintf(epsd, SIZEOF(epsd), "%4.4lu%2.2lu%2.2lu", pst.wYear, pst.wMonth,  pst.wDay);
						_snprintf(epst, SIZEOF(epst), "%2.2lu%2.2lu%2.2lu", pst.wHour, pst.wMinute, pst.wSecond);
					}

					#if defined BASICLOG || defined DISCOVER
					CHAR   path[MAXPATH], drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH];
					LPCSTR inip = skipIni ? (reg ? gPipeData.regIni : gPipeData.wfsIni) : inf;

					#ifdef _LOGBUILD
					{
						CHAR     msg[4096];
						_snprintf(msg, SIZEOF(msg), "SetPrfA: Before setting log/discovery paths");
						LogToIni(msg, true);
						_snprintf(msg, SIZEOF(msg), "SetPrfA:     inip=%s", inip);
						LogToIni(msg, true);
						_snprintf(msg, SIZEOF(msg), "SetPrfA:     edrv=%s, adir=%s, efnm=%s", edrv, adir, efnm);
						LogToIni(msg, true);
						_snprintf(msg, SIZEOF(msg), "SetPrfA:     logpath=%s", gLogRunPathA.c_str());
						LogToIni(msg, true);
						_snprintf(msg, SIZEOF(msg), "SetPrfA:     dscpath=%s", gDiscoveryPathA.c_str());
						LogToIni(msg, true);
					}
					#endif

					#ifdef BASICLOG
					gLogRunPathW    = CharToWChar(gLogRunPathA);
					gDiscoveryPathW = CharToWChar(gDiscoveryPathA);

					if( gLogRunPathA.size() )
					{
						gLogRunPathA = Detokenize(edrv, adir, efnm, epid, epsd, epst, gLogRunPathA);
						gLogRunPathW = CharToWChar(gLogRunPathA);

						#ifdef _LOGBUILD
						{
							CHAR     msg[4096];
							_snprintf(msg, SIZEOF(msg), "SetPrfA:     detokenized logpath=%s", gLogRunPathA.c_str());
							LogToIni(msg, true);
						}
						#endif

						GetFullPathA(inip, gLogRunPathA.c_str(), path);
						gLogRunPathA = path;
						gLogRunPathW = CharToWChar(gLogRunPathA);

						#ifdef _LOGBUILD
						{
							CHAR     msg[4096];
							_snprintf(msg, SIZEOF(msg), "SetPrfA:     full logpath=%s", gLogRunPathA.c_str());
							LogToIni(msg, true);
						}
						#endif
					}
//					else
//					{
//						_splitpath(gaexePath, drv, dir, fnm, NULL);
//						_snprintf(path, SIZEOF(path), "%s%s%s_%s.log", drv, dir, fnm, DLLNAMEA);
//						gLogRunPathA = path;
//						gLogRunPathW = CharToWChar(gLogRunPathA);
//					}
// already done in main
//					if( gLogRunInfo && gLogRunPathA.size() )
//					{
//						LOGMIS("SetPrfA: Creating LogRunPath directory hierarchy", gLogRunPathA.c_str(), true);
//						CreateDirHierarchy(gLogRunPathA.c_str(), NULL);
//					}
					#endif

					#ifdef DISCOVER
					if( gDiscoveryPathA.size() )
					{
						gDiscoveryPathA = Detokenize(edrv, adir, efnm, epid, epsd, epst, gDiscoveryPathA);
						gDiscoveryPathW = CharToWChar(gDiscoveryPathA);

						#ifdef _LOGBUILD
						{
							CHAR     msg[4096];
							_snprintf(msg, SIZEOF(msg), "SetPrfA:     detokenized dscpath=%s", gDiscoveryPathA.c_str());
							LogToIni(msg, true);
						}
						#endif

						GetFullPathA(inip, gDiscoveryPathA.c_str(), path);
						gDiscoveryPathA = path;
						gDiscoveryPathW = CharToWChar(gDiscoveryPathA);

						#ifdef _LOGBUILD
						{
							CHAR     msg[4096];
							_snprintf(msg, SIZEOF(msg), "SetPrfA:     full dscpath=%s", gDiscoveryPathA.c_str());
							LogToIni(msg, true);
						}
						#endif
					}
					else
					{
						_splitpath(gadllPath, drv, dir, fnm, NULL);
						_snprintf(path, SIZEOF(path), "%s%s%s_discovery.log", drv, dir, fnm);
						gDiscoveryPathA = path;
						gDiscoveryPathW = CharToWChar(gDiscoveryPathA);

						#ifdef _LOGBUILD
						{
							CHAR     msg[4096];
							_snprintf(msg, SIZEOF(msg), "SetPrfA:     full dscpath=%s", gDiscoveryPathA.c_str());
							LogToIni(msg, true);
						}
						#endif
					}

					if( gPipeData.discovery && gDiscoveryPathA.size() )
					{
						LOGMIS("SetPrfA: Creating DiscoveryPath directory hierarchy", gDiscoveryPathA.c_str(), true);
						CreateDirHierarchy(gDiscoveryPathA.c_str(), NULL);
					}
					#endif
					#endif
				}
			}

			astringsA*  lst[] = { &excsA, &incsA, &ignsA };
			GetIniLists(sect, inf, edrv,   adir,   efnm, lst);

			// following reworked since it must go through no matter what
			// to get possible hook and module settings, unless reg & wfs
			// ini are the same

			// what about non-reg and non-wfs builds that still want to
			// use the hook and/or module lists? does this func get called?

			#ifdef REGPLUGIN
			if( reg )
			{
				if( !reg::gRegTokExcludesA.size() && !reg::gRegTokIncludesA.size() )
				{
				lst[0] = &reg::gRegTokExcludesA;
				lst[1] = &reg::gRegTokIncludesA;
				lst[2] = NULL;
				GetIniLists("RegistryToken", inf, edrv, adir, efnm, lst);
				}

				if( !reg::gDotRegExcludesA.size() && !reg::gDotRegIncludesA.size() )
				{
				lst[0] = &reg::gDotRegExcludesA;
				lst[1] = &reg::gDotRegIncludesA;
				lst[2] = NULL;
				GetIniLists("PortableReg",   inf, edrv, adir, efnm, lst);
				}
			}
			#endif

//			if( reg || !ino || !skipwfs )
			{
//				#if defined(REGPLUGIN) || defined(WFSPLUGIN)
				if( !gHokExcludesA.size() && !gHokIncludesA.size() )
				{
				lst[0] = &gHokExcludesA;
				lst[1] = &gHokIncludesA;
				lst[2] = NULL;
				GetIniLists("Hook",          inf, edrv, adir, efnm, lst);
				gHCSExcludesA = gHokExcludesA;
				gHCSIncludesA = gHokIncludesA;
				InitMakeListLC (gHokExcludesA);
				InitMakeListLC (gHokIncludesA);
				InitMakeListW  (gHokExcludesA, gHokExcludesW);
				InitMakeListW  (gHokIncludesA, gHokIncludesW);
				InitMakeListW  (gHCSExcludesA, gHCSExcludesW);
				InitMakeListW  (gHCSIncludesA, gHCSIncludesW);
				}
//				#endif

//				#if defined(REGPLUGIN) || defined(WFSPLUGIN)
				if( !gIniExcludesA.size() && !gIniIncludesA.size() )
				{
				lst[0] = &gIniExcludesA;
				lst[1] = &gIniIncludesA;
				lst[2] = NULL;
				GetIniLists("HookInit",      inf, edrv, adir, efnm, lst);
				gICSExcludesA = gIniExcludesA;
				gICSIncludesA = gIniIncludesA;
				InitMakeListLC (gIniExcludesA);
				InitMakeListLC (gIniIncludesA);
				InitMakeListW  (gIniExcludesA, gIniExcludesW);
				InitMakeListW  (gIniIncludesA, gIniIncludesW);
				InitMakeListW  (gICSExcludesA, gICSExcludesW);
				InitMakeListW  (gICSIncludesA, gICSIncludesW);
				}
//				#endif

				#ifdef _MODBUILD
				#if defined(REGPLUGIN) || defined(WFSPLUGIN)
				if( !gModExcludesA.size() && !gModIncludesA.size() )
				{
				lst[0] = &gModExcludesA;
				lst[1] = &gModIncludesA;
				lst[2] = NULL;
				GetIniLists("Module",        inf, edrv, adir, efnm, lst);
				gMCSExcludesA = gModExcludesA;
				gMCSIncludesA = gModIncludesA;
				InitMakeListLC (gModExcludesA);
				InitMakeListLC (gModIncludesA);
				InitMakeListW  (gModExcludesA, gModExcludesW);
				InitMakeListW  (gModIncludesA, gModIncludesW);
				InitMakeListW  (gMCSExcludesA, gMCSExcludesW);
				InitMakeListW  (gMCSIncludesA, gMCSIncludesW);
				}
				#endif
				#endif

				#ifdef PRCPLUGIN
				if( !prc::gAppExcludesA.size() && !prc::gAppIncludesA.size() )
				{
				lst[0] = &prc::gAppExcludesA;
				lst[1] = &prc::gAppIncludesA;
				lst[2] = NULL;
				GetIniLists("Child",         inf, edrv, adir, efnm, lst);
				prc::gACSExcludesA = prc::gAppExcludesA;
				prc::gACSIncludesA = prc::gAppIncludesA;
				InitMakeListLC(prc::gAppExcludesA);
				InitMakeListLC(prc::gAppIncludesA);
				InitMakeListW (prc::gAppExcludesA, prc::gAppExcludesW);
				InitMakeListW (prc::gAppIncludesA, prc::gAppIncludesW);
				InitMakeListW (prc::gACSExcludesA, prc::gACSExcludesW);
				InitMakeListW (prc::gACSIncludesA, prc::gACSIncludesW);
				}
				#endif
			}
		}

		strcpy(iniOut1, in1);
		strcpy(iniOut2, inf);
	}

	if( !skipIni )
	{
		#if PIPEVERS > PIPEVERS2
		if( reg && !gPipeData.justPipeDat )
		#else
		if( reg )
		#endif
		{
			if( !set && !ChkPrfA(datOut, edrv, edir, efnm) )         // exe reg in exe dir?
				if( !ChkPrfA(datOut, edrv, edir, APPNAMEA) )         // dll reg in exe dir?
					if( !ChkPrfA(datOut, ddrv, ddir, efnm) )         // exe reg in dll dir?
//						if( !ChkPrfA(datOut, ddrv, ddir, APPNAMEA) ) // dll reg in dll dir?
							if( datIn ) strcpy(datOut, datIn);       // use parent's reg
		}
		else
		{
			if( !set && datIn )
			{
				strcpy(datOut, datIn); // use parent's location
			}
		}
	}

/*	#ifdef _LOGBUILD
	{
		astring msg;
		CHAR    nbr[16];
		int     nexc = excludes.size();
		int     ninc = includes.size();
		int     nign = ignores.size();
//		int     ntok = tokens ? tokens->size() : 0;
		astring ttl  = "SetPrfA: ";
		astring ini1 = astring(iniOut1);
		astring ini2 = astring(iniOut2);
		astring dout = astring(datOut);
		astring excs = itoa(nexc, nbr, 10);
		astring incs = itoa(ninc, nbr, 10);
		astring igns = itoa(nign, nbr, 10);
//		astring toks = itoa(ntok, nbr, 10);

		msg = ttl + "Portable " + sect + ".";
		LogToIni(msg.c_str(), true);
		msg = ttl + (ini      ? "Ini1 used      (" + ini1 + ")." : "No ini1 used.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (ini      ? "Ini2 used      (" + ini2 + ")." : "No ini2 used.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (redirect ? "Redirection on (" + dout + ")." : "No redirection.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (nexc     ? excs + " excludes read in." : "No excludes read in.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (ninc     ? incs + " includes read in." : "No includes read in.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (nign     ? igns + " ignores  read in." : "No ignores  read in.");
		LogToIni(msg.c_str(), true);
//		msg = ttl + (ntok     ? toks + " tokens   read in." : "No tokens   read in.");
//		LogToIni(msg.c_str(), true);
	}
	#endif

	#ifdef _LOGBUILD
	{
		CHAR     msg[MAXPATH];
		LPCSTR   ttl  = "SetPrfA: ";

		_snprintf(msg, SIZEOF(msg), "%sini1=*****%s*****", ttl, iniOut1 ? iniOut1 : "<null>");
		LogToIni(msg, true);
		_snprintf(msg, SIZEOF(msg), "%sini2=*****%s*****", ttl, iniOut2 ? iniOut2 : "<null>");
		LogToIni(msg, true);
		_snprintf(msg, SIZEOF(msg), "%sdat =*****%s*****", ttl, datOut  ? datOut  : "<null>");
		LogToIni(msg, true);
	}
	#endif*/

	LOGMIS("SetPrfA: EXITING", (LPCSTR)NULL, true);
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
#ifdef _LOGBUILD
void SetPrfA(bool skipIni, LPCWSTR wsect, bool reg, LPCWSTR ino, bool& redirect, LPWSTR iniOut1, LPWSTR iniOut2, LPWSTR datOut, astringsA& excsA, astringsA& incsA, astringsA& ignsA, LPWSTR profLog)
#else
void SetPrfA(bool skipIni, LPCWSTR wsect, bool reg, LPCWSTR ino, bool& redirect, LPWSTR iniOut1, LPWSTR iniOut2, LPWSTR datOut, astringsA& excsA, astringsA& incsA, astringsA& ignsA)
#endif
{
	LOGMIS("SetPrfA: ENTERING", (LPCSTR)NULL, true);

	size_t len;
	CHAR   asect[ 32];
	WCHAR  datIn[MAXPATH], adir[MAXPATH];
	WCHAR  inf  [MAXPATH], in1 [MAXPATH], pth [MAXPATH];
	WCHAR  edrv [MAXPATH], edir[MAXPATH], efnm[MAXPATH];
	WCHAR  ddrv [MAXPATH], ddir[MAXPATH], dfnm[MAXPATH];
	bool   ini = false, set = false;

	strcpy(asect, WCharToChar(wsect).c_str());

	_wsplitpath(gwexePath, edrv, edir, efnm, NULL);
	_wsplitpath(gwdllPath, ddrv, ddir, dfnm, NULL);

	#ifdef _LOGBUILD
	{
	WCHAR    msg[4096];
	_snwprintf(msg, SIZEOF(msg), L"SetPrfA: Entry - sect=%s, reg=%s, skipIni=%s", wsect, reg ? L"yes" : L"no", skipIni ? L"yes" : L"no");
	LogToIni(msg, true);
	_snwprintf(msg, SIZEOF(msg), L"SetPrfA: Entry - exePath=%s, drv=%s, dir=%s, fnm=%s", gwexePath, edrv, edir, efnm);
	LogToIni(msg, true);
	_snwprintf(msg, SIZEOF(msg), L"SetPrfA: Entry - dllPath=%s, drv=%s, dir=%s, fnm=%s", gwdllPath, ddrv, ddir, dfnm);
	LogToIni(msg, true);
	}
	#endif

	if( skipIni )
	{
		wcscpy(inf,   iniOut1);
		wcscpy(in1,   iniOut1);
		wcscpy(datIn, datOut);
		ini = true;
	}
	else
	{
		#if PIPEVERS > PIPEVERS2
		if( gPipeData.justPipeDat )
		{
			wcscpy(inf,   iniOut1);
			wcscpy(in1,   iniOut1);
			wcscpy(datIn, datOut);
			ini =  PathExists(inf);
		}
		else
		#endif
		{
			WCHAR iniIn[MAXPATH];
			WCHAR idrv [MAXPATH], idir[MAXPATH], ifnm[MAXPATH];
			WCHAR tdrv [MAXPATH], tdir[MAXPATH], tfnm[MAXPATH];

			wcscpy(iniIn, iniOut1);
			wcscpy(datIn, datOut);

			_wsplitpath(iniIn, idrv, idir, ifnm, NULL);
			_wsplitpath(datIn, tdrv, tdir, tfnm, NULL);

			{
				if( ini == false ) // appname_jauntePE.ini  in exe dir?
				{
					ini =  ChkPrfW(inf, edrv, edir, efnm,     false, true);
					if( ini ) ini = ChkIniW(wsect, inf, in1);
				}
				if( ini == false ) // JauntePE_jauntePE.ini in exe dir?
				{
					ini =  ChkPrfW(inf, edrv, edir, APPNAMEW, false, true);
					if( ini ) ini = ChkIniW(wsect, inf, in1);
				}
			}

			if( _wcsicmp(tdrv, edrv) || _wcsicmp(tdir, edir) )
			{
				if( ini == false ) // appname_jauntePE.ini  in dat dir?
				{
					ini =  ChkPrfW(inf, tdrv, tdir, efnm,     false, true);
					if( ini ) ini = ChkIniW(wsect, inf, in1);
				}
				if( ini == false ) // JauntePE_jauntePE.ini in dat dir?
				{
					ini =  ChkPrfW(inf, tdrv, tdir, APPNAMEW, false, true);
					if( ini ) ini = ChkIniW(wsect, inf, in1);
				}
			}

			if( _wcsicmp(idrv, edrv) || _wcsicmp(idir, edir) ||
				_wcsicmp(idrv, tdrv) || _wcsicmp(idir, tdir) )
			{
				if( ini == false ) // appname_jauntePE.ini  in ini dir?
				{
					ini =  ChkPrfW(inf, idrv, idir, efnm,     false, true);
					if( ini ) ini = ChkIniW(wsect, inf, in1);
				}
				if( ini == false ) // JauntePE_jauntePE.ini in ini dir?
				{
					ini =  ChkPrfW(inf, idrv, idir, APPNAMEW, false, true);
					if( ini ) ini = ChkIniW(wsect, inf, in1);
				}
			}

			if( _wcsicmp(ddrv, edrv) || _wcsicmp(ddir, edir) ||
				_wcsicmp(ddrv, tdrv) || _wcsicmp(ddir, tdir) ||
				_wcsicmp(ddrv, idrv) || _wcsicmp(ddir, idir) )
			{
				if( ini == false ) // appname_jauntePE.ini  in dll dir?
				{
					ini =  ChkPrfW(inf, ddrv, ddir, efnm,     false, true);
					if( ini ) ini = ChkIniW(wsect, inf, in1);
				}
				if( ini == false ) // JauntePE_jauntePE.ini in dll dir?
				{
					ini =  ChkPrfW(inf, ddrv, ddir, APPNAMEW, false, true);
					if( ini ) ini = ChkIniW(wsect, inf, in1);
				}
			}

			if( ini == false )
			{
				wcscpy(inf,   iniOut1);
				wcscpy(in1,   iniOut1);
				wcscpy(datIn, datOut);
				ini =  PathExists(inf);
			}
		}
	}

	if( ini )
	{
#if PIPEVERS > PIPEVERS2
		if( !gPipeData.justPipeDat )
#endif
		{
			if( skipIni )
			{
				jpeKeyVal jkvs[] = { jkvBool, "Use", &redirect };
				GetIniSectVals(asect, jkvs, SIZEOF(jkvs));
			}
			else
			{
				ByPassAllBeg();
				redirect = GetPrivateProfileIntW(wsect, L"Use", redirect ? 1 : 0, inf) == 1;
				ByPassAllEnd();
			}
		}

		// following commented out since it must go through no matter what
		// to get possible hook and module settings

//		if( redirect )
		{
			*pth = L'\0';
			_snwprintf(adir, SIZEOF(adir), L"%s%s", edrv, edir);
			adir[wcslen(adir)-1] = L'\0'; // get rid of trailing slash

#if PIPEVERS > PIPEVERS2
			if( !gPipeData.justPipeDat )
#endif
			{
				if( skipIni )
				{
					astring   spth;
					jpeKeyVal jkvs[] = { jkvAStr, "Data", &spth };
					GetIniSectVals(asect, jkvs, SIZEOF(jkvs));
					if( spth.size() ) wcscpy(pth, CharToWChar(spth.c_str()).c_str());
				}
				else
				{
					ByPassAllBeg();
					len = GetPrivateProfileStringW(wsect, L"Data", L"", pth, SIZEOF(pth), inf);
					ByPassAllEnd();
				}
			}

			if( *pth )
			{
				wstring p    = pth;
				LPCWSTR inip = skipIni ? (reg ? gPipeData.regIni : gPipeData.wfsIni) : inf;
				p            = Detokenize(edrv, adir, efnm, NULL, NULL, NULL, p);
				len          = GetFullPathW(inip, p.c_str(), datOut);
				set          = true; // use ini-specified portable path
			}

#if defined(REGPLUGIN) || defined(WFSPLUGIN)
			bool skipwfs = !reg && ino && _wcsicmp(inf, ino) == 0;
#else
			bool skipwfs = false;
			gPipeData.redirMisc = true;
#endif

			if( !skipIni  && (reg || !ino || !skipwfs) )
			{
//				astring msg  = "Before MemIniInit call: inf=\"";
//				msg         += inf;
//				msg         += "\", ino=\"";
//				msg         += ino ? ino : "<null>";
//				msg         += "\"\n";
//				OutputDebugStringA(msg.c_str());
				MemIniInit(inf, gSkipMem);
			}

#if PIPEVERS > PIPEVERS2
			if( !gPipeData.justPipeDat )
#endif
			{
#ifdef REGDBASE
				bool regdbase = false;
#endif
				static jpeKeyVal jkvs[] =
				{
					jkvBool,  "LaunchApp",     &gPipeData.launchApp,
					#ifdef    _USESEH
					jkvBool,  "UseSEH",        &gUseSEH,
					#endif
					#ifdef    _USENTDLL
					jkvBool,  "HookNT",        &gHookNT,
					#endif
					#ifdef     BASICLOG
					jkvByte,  "Logging",       &gLogRunInfo,
					jkvAStr,  "LogPath",       &gLogRunPathA,
					#endif
					#ifdef     TIMEFUNCS
					jkvBool,  "LogFuncs",      &gTimeFuncs,
					#endif
					#ifdef     DISCOVER
					jkvByte,  "Discovery",     &gPipeData.discovery,
					jkvAStr,  "DiscoveryPath", &gDiscoveryPathA,
					#endif
					#ifdef     WIDPLUGIN
					jkvByte,  "IdentMode",     &wid::gIdentMode,
					#ifdef     USETOTRAY
					jkvBool,  "MinToTray",     &wid::gMinToTray,
					#endif
					#ifdef     USEREDUCE
					jkvByte,  "ReduceMem",     &wid::gReduceMem,
					#endif
					jkvBool,  "UseIcon",       &gPipeData.drawIcon,
					jkvBool,  "ModFrame",      &gPipeData.drawFrame,
					jkvBool,  "FlashDisco",    &gPipeData.flashDisc,
					jkvBool,  "IconDisco",     &gPipeData.iconDisc,
					jkvColor, "InnerColor",    &gPipeData.frameInner,
					jkvColor, "OuterColor",    &gPipeData.frameOuter,
					#endif
					#ifdef     REGPLUGIN
					jkvByte,  "MemRegistry",   &gPipeData.memReg,
					jkvBool,  "FillRegistry",  &gPipeData.filReg,
					jkvBool,  "RegMerge",      &gPipeData.regMerge,
					jkvBool,  "RegIgnDel",     &gPipeData.regIgnDel,
					jkvByte,  "RegTokens",     &reg::gRegTokens,
					#ifdef     REGDBASE
					jkvBool,  "RegDBase",      &regdbase,
					#endif
					#endif
					#ifdef     WFSPLUGIN
					jkvBool,  "ExcludeAppDir", &gPipeData.excAppDir,
					jkvBool,  "WFSMerge",      &gPipeData.wfsMerge,
					#endif
					#ifdef     PRCPLUGIN
					jkvBool,  "RedirMisc",     &gPipeData.redirMisc,
					jkvBool,  "RedirMSI",      &gPipeData.redirMSI,
					#endif
					#ifdef     USELOCK
					jkvBool,  "SingleThread",  &gSerializeIt
					#endif
				};

				if( reg || !ino || !skipwfs )
				{
					LOGMIS("SetPrfA: Retrieving [Redirection] settings", (LPCSTR)NULL, true);

					GetIniSectVals("Redirection", jkvs, SIZEOF(jkvs));
#ifdef REGDBASE
					reg::gMemKeys.DBase(regdbase);
#endif
					static WCHAR epid[16], epsd[16], epst[16];
					static bool  gpid = false;

					if( gpid == false )
					{
						gpid =  true;

						SYSTEMTIME pst;
						FILETIME   pct, pet, pkt, put;

						ntGetProcessTimes(GetCurrentProcess(), &pct, &pet, &pkt, &put);
						FileTimeToSystemTime(&pct, &pst);

						_snwprintf(epid, SIZEOF(epid), L"%lu",                GetCurrentProcessId());
						_snwprintf(epsd, SIZEOF(epsd), L"%4.4lu%2.2lu%2.2lu", pst.wYear, pst.wMonth,  pst.wDay);
						_snwprintf(epst, SIZEOF(epst), L"%2.2lu%2.2lu%2.2lu", pst.wHour, pst.wMinute, pst.wSecond);
					}

					#if defined BASICLOG || defined DISCOVER
					WCHAR   path[MAXPATH];

					#ifdef DISCOVER
					WCHAR   drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH];
					#endif

					LPCWSTR inip    = skipIni ? (reg ? gPipeData.regIni : gPipeData.wfsIni) : inf;

					gLogRunPathW    = CharToWChar(gLogRunPathA);

					#ifdef DISCOVER
					gDiscoveryPathW = CharToWChar(gDiscoveryPathA);
					#endif

					#ifdef _LOGBUILD
					{
						WCHAR    msg[4096];
						_snwprintf(msg, SIZEOF(msg), L"SetPrfA: Before setting log/discovery paths");
						LogToIni(msg, true);
						_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     inip=%s", inip);
						LogToIni(msg, true);
						_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     edrv=%s, adir=%s, efnm=%s", edrv, adir, efnm);
						LogToIni(msg, true);
						_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     logpath=%s", gLogRunPathW.c_str());
						LogToIni(msg, true);
						#ifdef DISCOVER
						_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     dscpath=%s", gDiscoveryPathW.c_str());
						LogToIni(msg, true);
						#endif
					}
					#endif

					#ifdef BASICLOG
					if( gLogRunPathW.size() )
					{
						gLogRunPathW = Detokenize(edrv, adir, efnm, epid, epsd, epst, gLogRunPathW);
						gLogRunPathA = WCharToChar(gLogRunPathW);

						#ifdef _LOGBUILD
						{
							WCHAR    msg[4096];
							_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     detokenized logpath=%s", gLogRunPathW.c_str());
							LogToIni(msg, true);
						}
						#endif

						GetFullPathW(inip, gLogRunPathW.c_str(), path);
						gLogRunPathW = path;
						gLogRunPathA = WCharToChar(gLogRunPathW);

						#ifdef _LOGBUILD
						{
							WCHAR    msg[4096];
							_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     full logpath=%s", gLogRunPathW.c_str());
							LogToIni(msg, true);
						}
						#endif
					}
//					else
//					{
//						_wsplitpath(gwexePath, drv, dir, fnm, NULL);
//						_snwprintf(path, SIZEOF(path), "%s%s%s_%s.log", drv, dir, fnm, DLLNAMEW);
//						gLogRunPathW = path;
//						gLogRunPathA = WCharToChar(gLogRunPathW);
//					}
// already done in main
//					if( gLogRunInfo && gLogRunPathW.size() )
//					{
//						LOGMIS("SetPrfA: Creating LogRunPath directory hierarchy", gLogRunPathW.c_str(), true);
//						CreateDirHierarchy(gLogRunPathW.c_str(), NULL);
//					}
					#endif

					#ifdef DISCOVER
					if( gDiscoveryPathW.size() )
					{
						gDiscoveryPathW = Detokenize(edrv, adir, efnm, epid, epsd, epst, gDiscoveryPathW);
						gDiscoveryPathA = WCharToChar(gDiscoveryPathW);

						#ifdef _LOGBUILD
						{
							WCHAR    msg[4096];
							_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     detokenized dscpath=%s", gDiscoveryPathW.c_str());
							LogToIni(msg, true);
						}
						#endif

						GetFullPathW(inip, gDiscoveryPathW.c_str(), path);
						gDiscoveryPathW = path;
						gDiscoveryPathA = WCharToChar(gDiscoveryPathW);

						#ifdef _LOGBUILD
						{
							WCHAR    msg[4096];
							_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     full dscpath=%s", gDiscoveryPathW.c_str());
							LogToIni(msg, true);
						}
						#endif
					}
					else
					{
						_wsplitpath(gwdllPath, drv, dir, fnm, NULL);
						_snwprintf(path, SIZEOF(path), L"%s%s%s_discovery.log", drv, dir, fnm);
						gDiscoveryPathW = path;
						gDiscoveryPathA = WCharToChar(gDiscoveryPathW);

						#ifdef _LOGBUILD
						{
							WCHAR    msg[4096];
							_snwprintf(msg, SIZEOF(msg), L"SetPrfA:     full dscpath=%s", gDiscoveryPathW.c_str());
							LogToIni(msg, true);
						}
						#endif
					}

					if( gPipeData.discovery && gDiscoveryPathW.size() )
					{
						LOGMIS("SetPrfA: Creating DiscoveryPath directory hierarchy", gDiscoveryPathW.c_str(), true);
						CreateDirHierarchy(gDiscoveryPathW.c_str(), NULL);
					}
					#endif
					#endif
				}
			}

			astringsA*  lst[] = { &excsA, &incsA, &ignsA };
			GetIniLists(asect, inf, edrv, adir, efnm, lst);

			// following reworked since it must go through no matter what
			// to get possible hook and module settings, unless reg & wfs
			// ini are the same

			// what about non-reg and non-wfs builds that still want to
			// use the hook and/or module lists? does this func get called?

			#ifdef REGPLUGIN
			if( reg )
			{
				if( !reg::gRegTokExcludesA.size() && !reg::gRegTokIncludesA.size() )
				{
				lst[0] = &reg::gRegTokExcludesA;
				lst[1] = &reg::gRegTokIncludesA;
				lst[2] = NULL;
				GetIniLists("RegistryToken", inf, edrv, adir, efnm, lst);
				}

				if( !reg::gDotRegExcludesA.size() && !reg::gDotRegIncludesA.size() )
				{
				lst[0] = &reg::gDotRegExcludesA;
				lst[1] = &reg::gDotRegIncludesA;
				lst[2] = NULL;
				GetIniLists("PortableReg",   inf, edrv, adir, efnm, lst);
				}
			}
			#endif

//			if( reg || !ino || !skipwfs )
			{
//				#if defined(REGPLUGIN) || defined(WFSPLUGIN)
				if( !gHokExcludesA.size() && !gHokIncludesA.size() )
				{
				lst[0] = &gHokExcludesA;
				lst[1] = &gHokIncludesA;
				lst[2] = NULL;
				GetIniLists("Hook",          inf, edrv, adir, efnm, lst);
				gHCSExcludesA = gHokExcludesA;
				gHCSIncludesA = gHokIncludesA;
				InitMakeListLC (gHokExcludesA);
				InitMakeListLC (gHokIncludesA);
				InitMakeListW  (gHokExcludesA, gHokExcludesW);
				InitMakeListW  (gHokIncludesA, gHokIncludesW);
				InitMakeListW  (gHCSExcludesA, gHCSExcludesW);
				InitMakeListW  (gHCSIncludesA, gHCSIncludesW);
				}
//				#endif

//				#if defined(REGPLUGIN) || defined(WFSPLUGIN)
				if( !gIniExcludesA.size() && !gIniIncludesA.size() )
				{
				lst[0] = &gIniExcludesA;
				lst[1] = &gIniIncludesA;
				lst[2] = NULL;
				GetIniLists("HookInit",      inf, edrv, adir, efnm, lst);
				gICSExcludesA = gIniExcludesA;
				gICSIncludesA = gIniIncludesA;
				InitMakeListLC (gIniExcludesA);
				InitMakeListLC (gIniIncludesA);
				InitMakeListW  (gIniExcludesA, gIniExcludesW);
				InitMakeListW  (gIniIncludesA, gIniIncludesW);
				InitMakeListW  (gICSExcludesA, gICSExcludesW);
				InitMakeListW  (gICSIncludesA, gICSIncludesW);
				}
//				#endif

				#ifdef _MODBUILD
				#if defined(REGPLUGIN) || defined(WFSPLUGIN)
				if( !gModExcludesA.size() && !gModIncludesA.size() )
				{
				lst[0] = &gModExcludesA;
				lst[1] = &gModIncludesA;
				lst[2] = NULL;
				GetIniLists("Module",        inf, edrv, adir, efnm, lst);
				gMCSExcludesA = gModExcludesA;
				gMCSIncludesA = gModIncludesA;
				InitMakeListLC (gModExcludesA);
				InitMakeListLC (gModIncludesA);
				InitMakeListW  (gModExcludesA, gModExcludesW);
				InitMakeListW  (gModIncludesA, gModIncludesW);
				InitMakeListW  (gMCSExcludesA, gMCSExcludesW);
				InitMakeListW  (gMCSIncludesA, gMCSIncludesW);
				}
				#endif
				#endif

				#ifdef PRCPLUGIN
				if( !prc::gAppExcludesA.size() && !prc::gAppIncludesA.size() )
				{
				lst[0] = &prc::gAppExcludesA;
				lst[1] = &prc::gAppIncludesA;
				lst[2] = NULL;
				GetIniLists("Child",         inf, edrv, adir, efnm, lst);
				prc::gACSExcludesA = prc::gAppExcludesA;
				prc::gACSIncludesA = prc::gAppIncludesA;
				InitMakeListLC(prc::gAppExcludesA);
				InitMakeListLC(prc::gAppIncludesA);
				InitMakeListW (prc::gAppExcludesA, prc::gAppExcludesW);
				InitMakeListW (prc::gAppIncludesA, prc::gAppIncludesW);
				InitMakeListW (prc::gACSExcludesA, prc::gACSExcludesW);
				InitMakeListW (prc::gACSIncludesA, prc::gACSIncludesW);
				}
				#endif
			}
		}

		wcscpy(iniOut1, in1);
		wcscpy(iniOut2, inf);
	}

	if( !skipIni )
	{
		#if PIPEVERS > PIPEVERS2
		if( reg && !gPipeData.justPipeDat )
		#else
		if( reg )
		#endif
		{
			if( !set && !ChkPrfW(datOut, edrv, edir, efnm) )         // exe reg in exe dir?
				if( !ChkPrfW(datOut, edrv, edir, APPNAMEW) )         // dll reg in exe dir?
					if( !ChkPrfW(datOut, ddrv, ddir, efnm) )         // exe reg in dll dir?
//						if( !ChkPrfW(datOut, ddrv, ddir, APPNAMEW) ) // dll reg in dll dir?
							if( datIn ) wcscpy(datOut, datIn);       // use parent's reg
		}
		else
		{
			if( !set && datIn )
			{
				wcscpy(datOut, datIn); // use parent's location
			}
		}
	}

/*	#ifdef _LOGBUILD
	{
		astring msg;
		CHAR    nbr[16];
		int     nexc = excludes.size();
		int     ninc = includes.size();
		int     nign = ignores.size();
//		int     ntok = tokens ? tokens->size() : 0;
		astring ttl  = "SetPrfA: ";
		astring ini1 = astring(iniOut1);
		astring ini2 = astring(iniOut2);
		astring dout = astring(datOut);
		astring excs = itoa(nexc, nbr, 10);
		astring incs = itoa(ninc, nbr, 10);
		astring igns = itoa(nign, nbr, 10);
//		astring toks = itoa(ntok, nbr, 10);

		msg = ttl + "Portable " + asect + ".";
		LogToIni(msg.c_str(), true);
		msg = ttl + (ini      ? "Ini1 used      (" + ini1 + ")." : "No ini1 used.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (ini      ? "Ini2 used      (" + ini2 + ")." : "No ini2 used.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (redirect ? "Redirection on (" + dout + ")." : "No redirection.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (nexc     ? excs + " excludes read in." : "No excludes read in.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (ninc     ? incs + " includes read in." : "No includes read in.");
		LogToIni(msg.c_str(), true);
		msg = ttl + (nign     ? igns + " ignores  read in." : "No ignores  read in.");
		LogToIni(msg.c_str(), true);
//		msg = ttl + (ntok     ? toks + " tokens   read in." : "No tokens   read in.");
//		LogToIni(msg.c_str(), true);
	}
	#endif

	#ifdef _LOGBUILD
	{
		CHAR     msg[MAXPATH];
		LPCSTR   ttl  = "SetPrfA: ";

		_snprintf(msg, SIZEOF(msg), "%sini1=*****%s*****", ttl, iniOut1 ? iniOut1 : "<null>");
		LogToIni(msg, true);
		_snprintf(msg, SIZEOF(msg), "%sini2=*****%s*****", ttl, iniOut2 ? iniOut2 : "<null>");
		LogToIni(msg, true);
		_snprintf(msg, SIZEOF(msg), "%sdat =*****%s*****", ttl, datOut  ? datOut  : "<null>");
		LogToIni(msg, true);
	}
	#endif*/

	LOGMIS("SetPrfA: EXITING", (LPCSTR)NULL, true);
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void SetPrfW(LPCSTR profileA, LPWSTR profileW)
{
//	if( profileA && profileW && *profileA && *profileW == L'\0' )
	if( profileA && profileW && *profileA )
	{
		wcscpy(profileW, CharToWChar(profileA).c_str());

		LOGMIS("SetPrfW: profileA", profileA, true);
		LOGMIS("SetPrfW: profileW", profileW, true);
	}
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void SetPrfW(LPCWSTR profileW, LPSTR profileA)
{
//	if( profileW && profileA && *profileW && *profileA == L'\0' )
	if( profileW && profileA && *profileW )
	{
		strcpy(profileA, WCharToChar(profileW).c_str());

		LOGMIS("SetPrfW: profileA", profileA, true);
		LOGMIS("SetPrfW: profileW", profileW, true);
	}
}
#endif // _JPEANSI

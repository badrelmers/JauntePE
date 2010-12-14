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

// Code for the system registry portablization functionality of the dll

#ifndef HKEY_CURRENT_USER_LOCAL_SETTINGS
#define HKEY_CURRENT_USER_LOCAL_SETTINGS ((HKEY)(ULONG_PTR)((LONG)0x80000007))
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace reg
{
#define regnsp "reg"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _USENTDLL

// ----------------------------------------------------------------------------
typedef enum _KEY_INFORMATION_CLASS
{
	KeyBasicInformation          = 0,
	KeyNodeInformation           = 1,
	KeyFullInformation           = 2,
	KeyNameInformation           = 3,
	KeyCachedInformation         = 4,
	KeyFlagsInformation          = 5,
	KeyVirtualizationInformation = 6,
	KeyHandleTagsInformation     = 7,
	MaxKeyInfoClass              = 8 
}
	KEY_INFORMATION_CLASS, *PKEY_INFORMATION_CLASS;

// ----------------------------------------------------------------------------
NTSTATUS APIENTRY NtClose(IN HANDLE handle);
HOOKAPI(NTST HOOKFNC(NtClose)(IN HANDLE handle), NtClose, regnsp);
NTSTATUS __stdcall hookNtClose(IN HANDLE handle);

NTSTATUS APIENTRY NtCreateKey(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, IN ULONG ttlIndex, IN PUNICODE_STRING clss OPTIONAL, IN ULONG opts, OUT PULONG disp OPTIONAL);
HOOKAPI(NTST HOOKFNC(NtCreateKey)(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, IN ULONG ttlIndex, IN PUNICODE_STRING clss OPTIONAL, IN ULONG opts, OUT PULONG disp OPTIONAL), NtCreateKey, regnsp);
NTSTATUS __stdcall hookNtCreateKey(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, IN ULONG ttlIndex, IN PUNICODE_STRING clss OPTIONAL, IN ULONG opts, OUT PULONG disp OPTIONAL);

NTSTATUS APIENTRY NtEnumerateKey(IN HANDLE hKey, IN ULONG index, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength);
HOOKAPI(NTST HOOKFNC(NtEnumerateKey)(IN HANDLE hKey, IN ULONG index, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength), NtEnumerateKey, regnsp);
NTSTATUS __stdcall hookNtEnumerateKey(IN HANDLE hKey, IN ULONG index, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength);

NTSTATUS APIENTRY NtNotifyChangeKey(IN HANDLE hKey, IN HANDLE Event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG compFilter, IN BOOLEAN watchTree, OUT PVOID buffer OPTIONAL, IN ULONG buffSize, IN BOOLEAN asynch);
HOOKAPI(NTST HOOKFNC(NtNotifyChangeKey)(IN HANDLE hKey, IN HANDLE Event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG compFilter, IN BOOLEAN watchTree, OUT PVOID buffer OPTIONAL, IN ULONG buffSize, IN BOOLEAN asynch), NtNotifyChangeKey, regnsp);
NTSTATUS __stdcall hookNtNotifyChangeKey(IN HANDLE hKey, IN HANDLE Event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG compFilter, IN BOOLEAN watchTree, OUT PVOID buffer OPTIONAL, IN ULONG buffSize, IN BOOLEAN asynch);

NTSTATUS APIENTRY NtOpenKey(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);
HOOKAPI(NTST HOOKFNC(NtOpenKey)(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs), NtOpenKey, regnsp);
NTSTATUS __stdcall hookNtOpenKey(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);

NTSTATUS APIENTRY NtQueryKey(IN HANDLE hKey, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength);
HOOKAPI(NTST HOOKFNC(NtQueryKey)(IN HANDLE hKey, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength), NtQueryKey, regnsp);
NTSTATUS __stdcall hookNtQueryKey(IN HANDLE hKey, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength);

#endif // _USENTDLL

/*
// ----------------------------------------------------------------------------
// Some of the new XP64-or-newer api functions that I haven't implemented yet that would be "nice to have"
// ----------------------------------------------------------------------------
LONG WINAPI RegCopyTreeA(HKEY hKeySrc, LPCSTR  subKey, HKEY hKeyDest, regnsp);
LONG WINAPI RegCopyTreeW(HKEY hKeySrc, LPCWSTR subKey, HKEY hKeyDest, regnsp);
LONG WINAPI RegCreateKeyTransactedA(HKEY hKey, LPCSTR  subKey, DWORD resv, LPSTR  clss, DWORD opts, REGSAM rsam, const SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp, HANDLE hTransaction, PVOID pParam, regnsp);
LONG WINAPI RegCreateKeyTransactedW(HKEY hKey, LPCWSTR subKey, DWORD resv, LPWSTR clss, DWORD opts, REGSAM rsam, const SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp, HANDLE hTransaction, PVOID pParam, regnsp);
LONG WINAPI RegDeleteKeyExA(HKEY hKey, LPCSTR  subKey, REGSAM rsam, DWORD resv, regnsp);
LONG WINAPI RegDeleteKeyExW(HKEY hKey, LPCWSTR subKey, REGSAM rsam, DWORD resv, regnsp);
LONG WINAPI RegDeleteKeyTransactedA(HKEY hKey, LPCSTR  subKey, REGSAM rsam, DWORD resv, HANDLE hTransaction, PVOID pParam, regnsp);
LONG WINAPI RegDeleteKeyTransactedW(HKEY hKey, LPCWSTR subKey, REGSAM rsam, DWORD resv, HANDLE hTransaction, PVOID pParam, regnsp);
LONG WINAPI RegDeleteKeyValueA(HKEY hKey, LPCSTR  subKey, LPCSTR  valueName, regnsp);
LONG WINAPI RegDeleteKeyValueW(HKEY hKey, LPCWSTR subKey, LPCWSTR valueName, regnsp);
LONG WINAPI RegDeleteTreeA(HKEY hKey, LPCSTR  subKey, regnsp);
LONG WINAPI RegDeleteTreeW(HKEY hKey, LPCWSTR subKey, regnsp);
LONG WINAPI RegGetValueA(HKEY hKey, LPCSTR  subKey, LPCSTR  value, DWORD flags, DWORD* type, PVOID data, DWORD* szdata, regnsp);
LONG WINAPI RegGetValueW(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD flags, DWORD* type, PVOID data, DWORD* szdata, regnsp);
LONG WINAPI RegLoadMUIStringA(HKEY hKey, LPCSTR  value, LPSTR  outBuf, DWORD szOutBuf, DWORD* szdata, DWORD flags, LPCSTR  dir, regnsp);
LONG WINAPI RegLoadMUIStringW(HKEY hKey, LPCWSTR value, LPWSTR outBuf, DWORD szOutBuf, DWORD* szdata, DWORD flags, LPCWSTR dir, regnsp);
LONG WINAPI RegOpenKeyTransactedA(HKEY hKey, LPCSTR  subKey, DWORD opts, REGSAM rsam, HKEY* key, HANDLE hTransaction, PVOID pParam, regnsp);
LONG WINAPI RegOpenKeyTransactedW(HKEY hKey, LPCWSTR subKey, DWORD opts, REGSAM rsam, HKEY* key, HANDLE hTransaction, PVOID pParam, regnsp);
LONG WINAPI RegSetKeyValueA(HKEY hKey, LPCSTR  subKey, LPCSTR  value, DWORD type, const LPVOID data, DWORD szdata, regnsp);
LONG WINAPI RegSetKeyValueW(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD type, const LPVOID data, DWORD szdata, regnsp);
*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _HOOKREG9x
HOOKAPI(LONG HOOKFNC(RegConnectRegistryA)(LPSTR  machine, HKEY hKey, HKEY* key), RegConnectRegistryA, regnsp);
HOOKAPI(LONG HOOKFNC(RegCreateKeyA)(HKEY hKey, LPCSTR  subKey, HKEY* key), RegCreateKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegCreateKeyExA)(HKEY hKey, LPCSTR  subKey, DWORD resv, LPSTR  clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp), RegCreateKeyExA, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteKeyA)(HKEY hKey, LPCSTR  subKey), RegDeleteKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteValueA)(HKEY hKey, LPCSTR  value), RegDeleteValueA, regnsp);
HOOKAPI(LONG HOOKFNC(RegEnumKeyA)(HKEY hKey, DWORD index, LPSTR  name, DWORD sznm), RegEnumKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegEnumKeyExA)(HKEY hKey, DWORD index, LPSTR  name, DWORD* sznm, DWORD* resv, LPSTR  clss, DWORD* szcl, FILETIME* lastwrite), RegEnumKeyExA, regnsp);
HOOKAPI(LONG HOOKFNC(RegEnumValueA)(HKEY hKey, DWORD index, LPSTR  name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata), RegEnumValueA, regnsp);
HOOKAPI(LONG HOOKFNC(RegLoadKeyA)(HKEY hKey, LPCSTR  subKey, LPCSTR  file), RegLoadKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegOpenKeyA)(HKEY hKey, LPCSTR  subKey, HKEY* key), RegOpenKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegOpenKeyExA)(HKEY hKey, LPCSTR  subKey, DWORD opts, REGSAM rsam, HKEY* key), RegOpenKeyExA, regnsp);
HOOKAPI(LONG HOOKFNC(RegQueryInfoKeyA)(HKEY hKey, LPSTR  clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite), RegQueryInfoKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegQueryMultipleValuesA)(HKEY hKey, VALENT* valList, DWORD numVals, LPSTR  valBuf, DWORD* szval), RegQueryMultipleValuesA, regnsp);
HOOKAPI(LONG HOOKFNC(RegQueryValueA)(HKEY hKey, LPCSTR  subKey, LPSTR  data, LONG* szdata), RegQueryValueA, regnsp);
HOOKAPI(LONG HOOKFNC(RegQueryValueExA)(HKEY hKey, LPCSTR  value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata), RegQueryValueExA, regnsp);
HOOKAPI(LONG HOOKFNC(RegReplaceKeyA)(HKEY hKey, LPCSTR  subKey, LPCSTR  newFile, LPCSTR  oldFile), RegReplaceKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegRestoreKeyA)(HKEY hKey, LPCSTR  file, DWORD flags), RegRestoreKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegSaveKeyA)(HKEY hKey, LPCSTR  file, SECURITY_ATTRIBUTES* sa), RegSaveKeyA, regnsp);
HOOKAPI(LONG HOOKFNC(RegSetValueA)(HKEY hKey, LPCSTR  subKey, DWORD type, LPCSTR  data, DWORD szdata), RegSetValueA, regnsp);
HOOKAPI(LONG HOOKFNC(RegSetValueExA)(HKEY hKey, LPCSTR  value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata), RegSetValueExA, regnsp);
HOOKAPI(LONG HOOKFNC(RegUnLoadKeyA)(HKEY hKey, LPCSTR  subKey), RegUnLoadKeyA, regnsp);
#endif

HOOKAPI(LONG HOOKFNC(RegCloseKey)(HKEY hKey), RegCloseKey, regnsp);
HOOKAPI(LONG HOOKFNC(RegConnectRegistryW)(LPWSTR machine, HKEY hKey, HKEY* key), RegConnectRegistryW, regnsp);
HOOKAPI(LONG HOOKFNC(RegCreateKeyW)(HKEY hKey, LPCWSTR subKey, HKEY* key), RegCreateKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegCreateKeyExW)(HKEY hKey, LPCWSTR subKey, DWORD resv, LPWSTR clss, DWORD opts, REGSAM rsam, SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp), RegCreateKeyExW, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteKeyW)(HKEY hKey, LPCWSTR subKey), RegDeleteKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteValueW)(HKEY hKey, LPCWSTR value), RegDeleteValueW, regnsp);
HOOKAPI(LONG HOOKFNC(RegEnumKeyW)(HKEY hKey, DWORD index, LPWSTR name, DWORD sznm), RegEnumKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegEnumKeyExW)(HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, DWORD* resv, LPWSTR clss, DWORD* szcl, FILETIME* lastwrite), RegEnumKeyExW, regnsp);
HOOKAPI(LONG HOOKFNC(RegEnumValueW)(HKEY hKey, DWORD index, LPWSTR name, DWORD* sznm, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata), RegEnumValueW, regnsp);
HOOKAPI(LONG HOOKFNC(RegFlushKey)(HKEY hKey), RegFlushKey, regnsp);
HOOKAPI(LONG HOOKFNC(RegGetKeySecurity)(HKEY hKey, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD* szsd), RegGetKeySecurity, regnsp);
HOOKAPI(LONG HOOKFNC(RegLoadKeyW)(HKEY hKey, LPCWSTR subKey, LPCWSTR file), RegLoadKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegNotifyChangeKeyValue)(HKEY hKey, BOOL watchTree, DWORD filter, HANDLE hEvent, BOOL async), RegNotifyChangeKeyValue, regnsp);
HOOKAPI(LONG HOOKFNC(RegOpenKeyW)(HKEY hKey, LPCWSTR subKey, HKEY* key), RegOpenKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegOpenKeyExW)(HKEY hKey, LPCWSTR subKey, DWORD opts, REGSAM rsam, HKEY* key), RegOpenKeyExW, regnsp);
HOOKAPI(LONG HOOKFNC(RegQueryInfoKeyW)(HKEY hKey, LPWSTR clss, DWORD* szclass, DWORD* resv, DWORD* subKeys, DWORD* maxSubKeyLen, DWORD* maxClassLen, DWORD* values, DWORD* maxValNameLen, DWORD* maxValueLen, DWORD* sd, FILETIME* ftLastWrite), RegQueryInfoKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegQueryMultipleValuesW)(HKEY hKey, VALENT* valList, DWORD numVals, LPWSTR valBuf, DWORD* szval), RegQueryMultipleValuesW, regnsp);
HOOKAPI(LONG HOOKFNC(RegQueryValueW)(HKEY hKey, LPCWSTR subKey, LPWSTR data, LONG* szdata), RegQueryValueW, regnsp);
HOOKAPI(LONG HOOKFNC(RegQueryValueExW)(HKEY hKey, LPCWSTR value, DWORD* resv, DWORD* type, BYTE* data, DWORD* szdata), RegQueryValueExW, regnsp);
HOOKAPI(LONG HOOKFNC(RegReplaceKeyW)(HKEY hKey, LPCWSTR subKey, LPCWSTR newFile, LPCWSTR oldFile), RegReplaceKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegRestoreKeyW)(HKEY hKey, LPCWSTR file, DWORD flags), RegRestoreKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegSaveKeyW)(HKEY hKey, LPCWSTR file, SECURITY_ATTRIBUTES* sa), RegSaveKeyW, regnsp);
HOOKAPI(LONG HOOKFNC(RegSetKeySecurity)(HKEY hKey, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd), RegSetKeySecurity, regnsp);
HOOKAPI(LONG HOOKFNC(RegSetValueW)(HKEY hKey, LPCWSTR subKey, DWORD type, LPCWSTR data, DWORD szdata), RegSetValueW, regnsp);
HOOKAPI(LONG HOOKFNC(RegSetValueExW)(HKEY hKey, LPCWSTR value, DWORD resv, DWORD type, CONST BYTE* data, DWORD szdata), RegSetValueExW, regnsp);
HOOKAPI(LONG HOOKFNC(RegUnLoadKeyW)(HKEY hKey, LPCWSTR subKey), RegUnLoadKeyW, regnsp);
HOOKAPI(BOOL HOOKFNC(DuplicateHandle)(HANDLE hSrcProc, HANDLE hSource, HANDLE hDupProc, LPHANDLE phDup, DWORD access, BOOL inherit, DWORD opts), DuplicateHandle, regnsp);
HOOKAPI(LONG HOOKFNC(RegOpenCurrentUser)(REGSAM rsam, HKEY* key), RegOpenCurrentUser, regnsp);
HOOKAPI(LONG HOOKFNC(RegOpenUserClassesRoot)(HANDLE hToken, DWORD opts, REGSAM rsam, HKEY* key), RegOpenUserClassesRoot, regnsp);

//HOOKAPI(NTST HOOKFNC(NtSetValueKey)(IN HANDLE KeyHandle, IN PUNICODE_STRING ValueName, IN ULONG TitleIndex OPTIONAL, IN ULONG Type, IN PVOID Data, IN ULONG DataSize), NtSetValueKey, regnsp);
//HOOKAPI(NTST HOOKFNC(ZwSetValueKey)(IN HANDLE KeyHandle, IN PUNICODE_STRING ValueName, IN ULONG TitleIndex OPTIONAL, IN ULONG Type, IN PVOID Data, IN ULONG DataSize), ZwSetValueKey, regnsp);

#ifdef _TGTVista
HOOKAPI(LONG HOOKFNC(RegCopyTreeA)(HKEY hKeySrc, LPCSTR  subKey, HKEY hKeyDest), RegCopyTreeA, regnsp);
HOOKAPI(LONG HOOKFNC(RegCopyTreeW)(HKEY hKeySrc, LPCWSTR subKey, HKEY hKeyDest), RegCopyTreeW, regnsp);
HOOKAPI(LONG HOOKFNC(RegCreateKeyTransactedA)(HKEY hKey, LPCSTR  subKey, DWORD resv, LPSTR  clss, DWORD opts, REGSAM rsam, const SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp, HANDLE hTransaction, PVOID pParam), RegCreateKeyTransactedA, regnsp);
HOOKAPI(LONG HOOKFNC(RegCreateKeyTransactedW)(HKEY hKey, LPCWSTR subKey, DWORD resv, LPWSTR clss, DWORD opts, REGSAM rsam, const SECURITY_ATTRIBUTES* sa, HKEY* key, DWORD* disp, HANDLE hTransaction, PVOID pParam), RegCreateKeyTransactedW, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteKeyExA)(HKEY hKey, LPCSTR  subKey, REGSAM rsam, DWORD resv), RegDeleteKeyExA, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteKeyExW)(HKEY hKey, LPCWSTR subKey, REGSAM rsam, DWORD resv), RegDeleteKeyExW, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteKeyTransactedA)(HKEY hKey, LPCSTR  subKey, REGSAM rsam, DWORD resv, HANDLE hTransaction, PVOID pParam), RegDeleteKeyTransactedA, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteKeyTransactedW)(HKEY hKey, LPCWSTR subKey, REGSAM rsam, DWORD resv, HANDLE hTransaction, PVOID pParam), RegDeleteKeyTransactedW, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteKeyValueA)(HKEY hKey, LPCSTR  subKey, LPCSTR  valueName), RegDeleteKeyValueA, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteKeyValueW)(HKEY hKey, LPCWSTR subKey, LPCWSTR valueName), RegDeleteKeyValueW, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteTreeA)(HKEY hKey, LPCSTR  subKey), RegDeleteTreeA, regnsp);
HOOKAPI(LONG HOOKFNC(RegDeleteTreeW)(HKEY hKey, LPCWSTR subKey), RegDeleteTreeW, regnsp);
HOOKAPI(LONG HOOKFNC(RegGetValueA)(HKEY hKey, LPCSTR  subKey, LPCSTR  value, DWORD flags, DWORD* type, PVOID data, DWORD* szdata), RegGetValueA, regnsp);
HOOKAPI(LONG HOOKFNC(RegGetValueW)(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD flags, DWORD* type, PVOID data, DWORD* szdata), RegGetValueW, regnsp);
HOOKAPI(LONG HOOKFNC(RegLoadMUIStringA)(HKEY hKey, LPCSTR  value, LPSTR  outBuf, DWORD szOutBuf, DWORD* szdata, DWORD flags, LPCSTR  dir), RegLoadMUIStringA, regnsp);
HOOKAPI(LONG HOOKFNC(RegLoadMUIStringW)(HKEY hKey, LPCWSTR value, LPWSTR outBuf, DWORD szOutBuf, DWORD* szdata, DWORD flags, LPCWSTR dir), RegLoadMUIStringW, regnsp);
HOOKAPI(LONG HOOKFNC(RegOpenKeyTransactedA)(HKEY hKey, LPCSTR  subKey, DWORD opts, REGSAM rsam, HKEY* key, HANDLE hTransaction, PVOID pParam), RegOpenKeyTransactedA, regnsp);
HOOKAPI(LONG HOOKFNC(RegOpenKeyTransactedW)(HKEY hKey, LPCWSTR subKey, DWORD opts, REGSAM rsam, HKEY* key, HANDLE hTransaction, PVOID pParam), RegOpenKeyTransactedW, regnsp);
HOOKAPI(LONG HOOKFNC(RegSetKeyValueA)(HKEY hKey, LPCSTR  subKey, LPCSTR  value, DWORD type, const LPVOID data, DWORD szdata), RegSetKeyValueA, regnsp);
HOOKAPI(LONG HOOKFNC(RegSetKeyValueW)(HKEY hKey, LPCWSTR subKey, LPCWSTR value, DWORD type, const LPVOID data, DWORD szdata), RegSetKeyValueW, regnsp);
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define MAGICNUM        0x4A504552  // JPER - indicator for a JPE created open reg key handle
#define MAGIC_HKEY      0x4A504500  // JPE? - indicator for a JPE created open reg key handle
//#define MAGIC_HKEY      0x4A500000  // JP?? - indicator for a JPE created open reg key handle
#define INVALID_HKEY   ((HKEY)(-1))
#define REG_CLASSNM     0x4A504543  // JPEC - "pointer" for a key's class value name
#define REG_DEFAULT     0x4A504544  // JPED - "pointer" for a default value name
#define REG_CLASSNMSZA  "!"
#define REG_DEFAULTSZA  "@"
#define REG_CLASSNMSZW L"!"
#define REG_DEFAULTSZW L"@"

#define BAD_TYPE         65535
#define BAD_TYPE_STRA   "65535"
#define BAD_TYPE_STRW  L"65535"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astringsA gRegIncludesA,    gRegExcludesA, gRegIgnoresA, gRegIgnDelsA;
wstringsA gRegIncludesW,    gRegExcludesW, gRegIgnoresW, gRegIgnDelsW;

BYTE      gRegTokens = 0;
astringsA gRegTokExcludesA, gRegTokIncludesA;
wstringsA gRegTokExcludesW, gRegTokIncludesW;
astringsA gDotRegExcludesA, gDotRegIncludesA;
wstringsA gDotRegExcludesW, gDotRegIncludesW;

#ifdef REGNOTIFY
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class regWatch
{
public:
	HKEY    hKey;   // watcher key (defines path to watch for changes)
	DWORD   flags;  // changes to be watched
	HANDLE  hEvent; // notification event for asynchronous signaling
	bool    async;  // true if notification event is to be used
	bool    subs;   // true if watching subtree changes
	wstring path;   // this is the full path for ini key lookups
};

class regWatchs : public std::list<regWatch>
{
public:
	bool Create(HKEY hKey, DWORD flags, HANDLE& hEvent, bool async, bool subs, LONG& ret);
	void Close (HKEY hKey, bool  signal);
	void Wait  (HKEY hKey);

	inline void NotifyAddChgDelVal(HKEY hKey) { Notify(hKey, REG_NOTIFY_CHANGE_LAST_SET);   }
	inline void NotifyAddDelSubKey(HKEY hKey) { Notify(hKey, REG_NOTIFY_CHANGE_NAME);       }
	inline void NotifyChgAttribute(HKEY hKey) { Notify(hKey, REG_NOTIFY_CHANGE_ATTRIBUTES); }
	inline void NotifyChgSecurity (HKEY hKey) { Notify(hKey, REG_NOTIFY_CHANGE_SECURITY);   }

private:
	bool GetWatcherIt(HKEY hKey, iterator& it);
	void Notify(HKEY hKey, DWORD flags); // hKey is the key that changed - not a watcher key
	void Signal(const iterator& it);

#ifdef USELOCK
	inline void Lock  () { lock.Lock();   }
	inline void Unlock() { lock.Unlock(); }

private:
	CritSect lock;
#else
	inline void Lock  () {}
	inline void Unlock() {}
#endif
};

typedef regWatchs::iterator regWatchIt;

#endif // REGNOTIFY

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class regKey
{
public:
//	 regKey() { handle = NULL; magic = 0; hKey = NULL; hPar = NULL; ekeys = NULL; evals = NULL; port = false; }
	 regKey() { hKey = INVALID_HKEY; hPar = NULL; ekeys = evals = NULL; port = open = false; index = 0; }
	~regKey() { if( ekeys ) delete ekeys; if( evals ) delete evals; }

	HKEY Handle() const
	{
		return hKey && hKey != INVALID_HKEY ? hKey : (HKEY)(MAGIC_HKEY | index);
//		return (HKEY)(MAGIC_HKEY | index);
	}

public:
//	HKEY       handle; // returned handle
//	DWORD      magic;  // unique identifier for an ini key - set to MAGICNUM
	HKEY       hKey;   // this is either INVALID_HKEY for a "created" ini key or a real registry key returned via an "open" call
	HKEY       hPar;   // this is the parent regKey handle
	wstring    subKey; // this is the child path off of the hPar path for this key
	astring    pathA;  // this is the full path for ini key lookups
	wstring    pathW;  // this is the full path for ini key lookups
//	wstring    clss;   // this is the key's class
	wstringsA* ekeys;  // list of enumerated subkeys
	wstringsA* evals;  // list of enumerated values
	bool       port;   // true if found in portable registry when opened or created
	bool       open;   // true if the key is in use - otherwise it's available for use
	UINT8      index;  // index into its container list
//	UINT16     index;  // index into its container list
};

//class regKeys : public std::list<regKey>
class regKeys : public std::vector<regKey>
{
public:
	regKeys() { maxIndex = 0; maxhKey = 0; }

	void Reserve(size_t n)
	{
		Lock();

		n = 256;
//		n = 4096;
//		size_t s = size();
		resize(n);
//		resize(s);
//		reserve(n);

		Unlock();
	}

//	iterator Open(const regKey& key, HKEY hOpn)
	regKey* Open(const regKey& key, HKEY hOpn)
	{
		Lock();

//		push_front(key);

//		iterator kIt = begin();
//		kIt->handle  = (HKEY)&front();

//		push_back(key);

//		iterator kIt = end();
//		kIt--;
//		kIt->handle  = (HKEY)&back();

		UINT8    index =  0;
//		UINT16   index = (size_t)hOpn;
//		iterator kIt   =  end();
		regKey*  kIt   =  NULL;

/*		if( hOpn != INVALID_HKEY && index < size() && !at(index).open )
		{
			kIt   = &at(index);

		}
		else*/
		{
//			index = 0;
			for( iterator it = begin(); it != end(); ++it, ++index )
			{
				if( !it->open )
				{
//					*it       = key;
//					it->open  = true;
//					it->index = index;
//					kIt       = it;
					kIt       = &*it;
					break;
				}
			}
		}

		if( kIt )
		{
			*kIt         =  key;
			 kIt->open   =  true;
			 kIt->index  =  index;

			if( maxIndex <  index )
				maxIndex =  index;

			size_t hKey  = (size_t)(hOpn != INVALID_HKEY ? hOpn : 0);

			if( maxhKey  <  hKey && hKey < 99999 )
				maxhKey  =  hKey;
		}

		Unlock();

		return kIt;
//		return kIt == end() ? NULL : &*kIt;
	}

//	void Close(const iterator& kIt)
//	void Close(const regKey* kIt)
	void Close(regKey* kIt)
	{
		if( !kIt ) return;

		Lock();

//		erase(kIt);

//		for( iterator it = begin(); it != end(); ++it )
		{
//			if( &*it == kIt )
			{
//				erase(it);
//				it->open = false;
				kIt->open = false;
//				break;
			}
		}

		Unlock();
	}

//	iterator Find(HKEY hKey, iterator& eIt)
	regKey* Find(HKEY hKey)
	{
		Lock();

//		iterator kIt = eIt = end();
		iterator eIt = end();
//		iterator kIt = eIt;
		regKey*  kIt = NULL;

		if( hKey && hKey != INVALID_HKEY )
		{
			DWORD dKey = (DWORD)hKey;
//			WORD  wKey = HIWORD(dKey);

//			if( wKey > 0x00ff && wKey != 0x8000 ) // assume it's probably a JPE "handle"
			if( (dKey & 0xffffff00) == MAGIC_HKEY )
//			if( (dKey & 0xffff0000) == MAGIC_HKEY )
			{
//				regKey* pKey = (regKey*)dKey;
				regKey* pKey = &at(dKey & 0x000000ff);
//				regKey* pKey = &at(dKey & 0x0000ffff);

//				if( pKey->handle == hKey && pKey->magic == MAGICNUM )
//				if( dKey != 0xfffffffe ) // why is this func sometimes called with a key set to this?
				if( pKey->open )
				{
					Unlock();
					return pKey;
//					return &at(dKey & 0x000000ff);
//					return &at(dKey & 0x0000ffff);
				}
			}

/*			if( dKey < size() && at(dKey).hKey == hKey )
			{
				regKey* pKey = &at(dKey);

				if( pKey->open )
				{
					Unlock();
					return pKey;
				}
			}*/

			for( iterator oIt = begin(); oIt != eIt; ++oIt )
			{
//				if( (oIt->magic  == MAGICNUM) &&
//					(oIt->handle == hKey      || oIt->hKey == hKey) )
//				if( &*oIt == (regKey*)hKey || oIt->hKey == hKey )
//				if( oIt->hKey == hKey )
				if( oIt->hKey == hKey && oIt->open )
				{
//					kIt = oIt;
					kIt = &*oIt;
					break;
				}
			}
		}

		Unlock();

		return kIt;
//		return kIt == eIt ? NULL : &*kIt;
	}

	HKEY Handle(const regKey* kIt) const
	{
//		return kIt->hKey != INVALID_HKEY ? kIt->hKey : (HKEY)&*kIt;
		return kIt->Handle();
	}

	size_t MaxhKey () const { return maxhKey;  }
	size_t MaxIndex() const { return maxIndex; }

private:
	size_t maxIndex;
	size_t maxhKey;

public:
#ifdef USELOCK
	inline void Lock  () { lock.Lock();   }
	inline void Unlock() { lock.Unlock(); }
private:
	CritSect lock;
#else
	inline void Lock  () {};
	inline void Unlock() {};
#endif
};

typedef regKeys::iterator        regKeyIt;
typedef regKeys::const_iterator cregKeyIt;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
regKeys   gRegKeys;

#ifdef    REGNOTIFY
regWatchs gRegWatchs;
#define   REGNOTIFYCHGATT(hKey) gRegWatchs.NotifyChgAttribute(hKey)
#define   REGNOTIFYCHGKEY(hKey) gRegWatchs.NotifyAddDelSubKey(hKey)
#define   REGNOTIFYCHGSEC(hKey) gRegWatchs.NotifyChgSecurity (hKey)
#define   REGNOTIFYCHGVAL(hKey) gRegWatchs.NotifyAddChgDelVal(hKey)
#else
#define   REGNOTIFYCHGATT(hKey)
#define   REGNOTIFYCHGKEY(hKey)
#define   REGNOTIFYCHGSEC(hKey)
#define   REGNOTIFYCHGVAL(hKey)
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// from misc - needed in lvl1 & lvl2 functions
// ----------------------------------------------------------------------------
namespace KeyName
{
void    Init();
astring GetA(HKEY hKey);
wstring GetW(HKEY hKey);
};

bool    IgnoreRegKey(HKEY hKey, LPCSTR  subKey);
bool    IgnoreRegKey(HKEY hKey, LPCWSTR subKey);
bool    IgnoreRegKey(castring& sect);
bool    IgnoreRegKey(cwstring& sect);

bool    TmpDotRegKey(castring& sect);
bool    TmpDotRegKey(cwstring& sect);
bool    TokensRegKey(castring& sect, castring& value);
bool    TokensRegKey(cwstring& sect, cwstring& value);

BYTE*   TokenizeRegVal  (castring& sect, castring& value, CONST BYTE* data, DWORD& size);
BYTE*   TokenizeRegVal  (cwstring& sect, cwstring& value, CONST BYTE* data, DWORD& size);
astring DeTokenizeRegVal(castring& sect, castring& value, LPSTR       data, DWORD  bsiz, DWORD osiz, DWORD& size);
wstring DeTokenizeRegVal(cwstring& sect, cwstring& value, LPWSTR      data, DWORD  bsiz, DWORD osiz, DWORD& size);

void    SethKey(HKEY hPar, LPCWSTR subKey, HKEY hKey, cwstring& path, LPCWSTR clss, regKey& rk, bool port);

// ----------------------------------------------------------------------------
// from misc - needed in lvl4 & lvl5 functions
// ----------------------------------------------------------------------------
inline LPCSTR  GetPrfA();
inline LPCWSTR GetPrfW();
inline LPCSTR  GetKeyBaseA(HKEY hKey);
inline LPCWSTR GetKeyBaseW(HKEY hKey);

// ----------------------------------------------------------------------------
size_t OpenRegKeyMaxhKey () { return gRegKeys.MaxhKey (); }
size_t OpenRegKeyMaxIndex() { return gRegKeys.MaxIndex(); }

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "portaRegLvl5.cpp" // in-memory portable registry functions
#include "portaRegLvl4.cpp" // low-level portable registry<->private profile functions
#include "portaRegLvl3.cpp" // mid-level portable registry<->private profile functions
#include "portaRegLvl1.cpp" // system registry<->portable registry top-level functions
#include "portaRegMisc.cpp" // miscellaneous portable registry support functions
#include "portaRegHook.cpp" // system registry api hook functions

#ifdef REGNOTIFY
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool regWatchs::Create(HKEY hKey, DWORD flags, HANDLE& hEvent, bool async, bool subs, LONG& ret)
{
	Lock();
	iterator it;
	bool     okay = false;

	LOGREG("* regWatchs::Create - entry - watcher key", hKey, (LPCSTR)NULL, false);

	if( okay = GetWatcherIt(hKey, it) )
	{
		// MSDN says to ignore subs (bWatchSubtree) and flags (dwNotifyFilter) updates
		// so we update just the event and async values

		it->hEvent = async ? hEvent : NULL;
		it->async  = async;

		#ifdef _LOGBUILD
		{
			CHAR    msg[1024];
			sprintf(msg, "Watcher key updated: okay=%s, hEvent=%8.8x, async=%s",
					okay ? "yes" : "no", hEvent, async ? "yes" : "no");
			LOGREG (msg, NULL, (LPCSTR)NULL, true);
		}
		#endif
	}
	else
	{
		regWatch rw;
		rw.hKey    = hKey;
		rw.flags   = flags;
		rw.hEvent  = async ? hEvent : NULL;
		rw.async   = async;
		rw.subs    = subs;
		rw.path    = GetKeyW(hKey);

		push_front(rw);
		it   = begin();
		okay = it != end() && it->hKey == hKey;

		#ifdef _LOGBUILD
		{
			CHAR    msg[1024];
			sprintf(msg, "Watcher key created: okay=%s, hEvent=%8.8x, async=%s",
					okay ? "yes" : "no", hEvent, async ? "yes" : "no");
			LOGREG (msg, NULL, (LPCSTR)NULL, true);
		}
		#endif
	}

	if( okay && !async )
	{
		CHAR    name[MAX_PATH];
		sprintf(name, DLLNAMEA "regWatchs%lu", hKey);
		it->hEvent = CreateEventA(NULL, TRUE, FALSE, name);
		hEvent     = it->hEvent;

		if( GetLastError() == ERROR_ALREADY_EXISTS )
			ResetEvent(hEvent);

		#ifdef _LOGBUILD
		{
			CHAR    msg[1024];
			sprintf(msg, "Watcher key internal event created: hEvent=%8.8x", hEvent);
			LOGREG (msg, NULL, (LPCSTR)NULL, true);
		}
		#endif
	}

	if( okay && it->hEvent )
	{
		LOGREG("Returning successful return code", NULL, (LPCSTR)NULL, true);
		ret = ERROR_SUCCESS;
	}
	#ifdef _LOGBUILD
	else
	{
		LOGREG("***** Returning non-successful return code *****", NULL, (LPCSTR)NULL, true);
	}
	#endif

	Unlock();

	return ret == ERROR_SUCCESS;
}

void regWatchs::Close(HKEY hKey, bool signal)
{
	Lock();
	iterator it;

	LOGREG("* regWatchs::Close - entry - watcher key", hKey, (LPCSTR)NULL, false);

	if( GetWatcherIt(hKey, it) )
	{
		if( signal )
		{
			LOGREG(" === SIGNALED === ", NULL, (LPCSTR)NULL, true);
			Signal(it);
		}

		LOGREG("Entry removed", NULL, (LPCSTR)NULL, true);
		erase(it);
	}
	else
	{
		LOGREG("Entry not found", NULL, (LPCSTR)NULL, true);
	}

	Unlock();
}

void regWatchs::Wait(HKEY hKey)
{
	Lock();

	iterator it;
	bool     okay   = GetWatcherIt(hKey, it);
	HANDLE   hEvent = okay ? it->hEvent : NULL;
	bool     async  = okay ? it->async  : false;

	Unlock();

	#ifdef _LOGBUILD
	{
		CHAR    msg[1024];
		sprintf(msg, "* regWatchs::Wait - entry: okay=%s, hEvent=%8.8x, async=%s",
				okay ? "yes" : "no", hEvent, async ? "yes" : "no");
		LOGREG (msg, NULL, (LPCSTR)NULL, false);
	}
	#endif

	if( okay && hEvent && !async )
	{
		LOGREG("* regWatchs::Wait - waiting for internal event to trigger", NULL, (LPCSTR)NULL, false);
		WaitForSingleObject(hEvent, INFINITE);
		LOGREG("* regWatchs::Wait - internal event triggered", NULL, (LPCSTR)NULL, false);
		ext::CloseHandle(hEvent);
		Close(hKey, false);
	}
}

bool regWatchs::GetWatcherIt(HKEY hKey, iterator& it)
{
	iterator ib = begin();
	iterator ie = end();
	it          = ie;

	for( it = ib; it != ie; ++it )
	{
		if( it->hKey == hKey ) break;
	}

	return it != ie;
}

void regWatchs::Notify(HKEY hKey, DWORD flags) // hKey is the key that changed - not a watcher key
{
	wstring sfnd = GetKeyW(hKey);
	LPCWSTR sstr = sfnd.c_str();
	int     slen = sfnd.size();
	int     ilen;

	LOGREG("* regWatchs::Notify - entry - changed key", hKey, (LPCSTR)NULL, false);

	Lock();

	for( iterator it = begin(); it != end(); ++it )
	{
		if( (it->flags & flags) == flags )
		{
			ilen = it->path.size();

			LOGREG(" === a watcher key === ", it->hKey, it->path.c_str(), true);

			if( (slen >= ilen) && (_wcsnicmp(it->path.c_str(), sstr, ilen) == 0) )
			{
				if( (slen == ilen) || (it->subs && sstr[ilen] == L'\\') )
				{
					LOGREG(" === SIGNALED === ", NULL, (LPCSTR)NULL, true);
					Signal(it);
				}
			}
		}
	}

	Unlock();

	LOGREG("* regWatchs::Notify - exit", NULL, (LPCSTR)NULL, false);
}

void regWatchs::Signal(const iterator& it)
{
	if( it->hEvent )
		SetEvent(it->hEvent);
}

#endif // REGNOTIFY

/*
#ifdef REGMONITOR
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE ghThread = NULL;

// ----------------------------------------------------------------------------
DWORD WINAPI WatchRegistry(VOID* pParm)
{
	while( true )
		apifRegNotifyChangeKeyValue(HKEY_CURRENT_USER, TRUE, REG_NOTIFY_CHANGE_NAME, NULL, FALSE);

	ghThread = NULL;
	return 0;
}
#endif*/

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
PVOID hookFuncReg[] =
{
	(PVOID)hookRegCloseKey,
	(PVOID)hookRegConnectRegistryA,     (PVOID)hookRegConnectRegistryW,
	(PVOID)hookRegCreateKeyA,           (PVOID)hookRegCreateKeyW,
	(PVOID)hookRegCreateKeyExA,         (PVOID)hookRegCreateKeyExW,
	(PVOID)hookRegDeleteKeyA,           (PVOID)hookRegDeleteKeyW,
	(PVOID)hookRegDeleteValueA,         (PVOID)hookRegDeleteValueW,
	(PVOID)hookRegEnumKeyA,             (PVOID)hookRegEnumKeyW,
	(PVOID)hookRegEnumKeyExA,           (PVOID)hookRegEnumKeyExW,
	(PVOID)hookRegEnumValueA,           (PVOID)hookRegEnumValueW,
	(PVOID)hookRegFlushKey,
	(PVOID)hookRegGetKeySecurity,
	(PVOID)hookRegLoadKeyA,             (PVOID)hookRegLoadKeyW,
	(PVOID)hookRegNotifyChangeKeyValue,
	(PVOID)hookRegOpenKeyA,             (PVOID)hookRegOpenKeyW,
	(PVOID)hookRegOpenKeyExA,           (PVOID)hookRegOpenKeyExW,
	(PVOID)hookRegQueryInfoKeyA,        (PVOID)hookRegQueryInfoKeyW,
	(PVOID)hookRegQueryMultipleValuesA, (PVOID)hookRegQueryMultipleValuesW,
	(PVOID)hookRegQueryValueA,          (PVOID)hookRegQueryValueW,
	(PVOID)hookRegQueryValueExA,        (PVOID)hookRegQueryValueExW,
	(PVOID)hookRegReplaceKeyA,          (PVOID)hookRegReplaceKeyW,
	(PVOID)hookRegRestoreKeyA,          (PVOID)hookRegRestoreKeyW,
	(PVOID)hookRegSaveKeyA,             (PVOID)hookRegSaveKeyW,
	(PVOID)hookRegSetKeySecurity,
	(PVOID)hookRegSetValueA,            (PVOID)hookRegSetValueW,
	(PVOID)hookRegSetValueExA,          (PVOID)hookRegSetValueExW,
	(PVOID)hookRegUnLoadKeyA,           (PVOID)hookRegUnLoadKeyW,
	(PVOID)hookDuplicateHandle,
	(PVOID)hookRegOpenCurrentUser,
	(PVOID)hookRegOpenUserClassesRoot,

#ifdef _USENTDLL
	(PVOID)hookNtClose,
	(PVOID)hookNtCreateKey,
	(PVOID)hookNtEnumerateKey,
	(PVOID)hookNtNotifyChangeKey,
	(PVOID)hookNtOpenKey,
	(PVOID)hookNtQueryKey,
#endif

//	(PVOID)hookZwCreateKey,
//	(PVOID)hookZwOpenKey,

//	(PVOID)hookDllRegisterServer
};

PVOID* apifFuncReg[] =
{
	(PVOID*)&apifRegCloseKey,
	(PVOID*)&apifRegConnectRegistryA,     (PVOID*)&apifRegConnectRegistryW,
	(PVOID*)&apifRegCreateKeyA,           (PVOID*)&apifRegCreateKeyW,
	(PVOID*)&apifRegCreateKeyExA,         (PVOID*)&apifRegCreateKeyExW,
	(PVOID*)&apifRegDeleteKeyA,           (PVOID*)&apifRegDeleteKeyW,
	(PVOID*)&apifRegDeleteValueA,         (PVOID*)&apifRegDeleteValueW,
	(PVOID*)&apifRegEnumKeyA,             (PVOID*)&apifRegEnumKeyW,
	(PVOID*)&apifRegEnumKeyExA,           (PVOID*)&apifRegEnumKeyExW,
	(PVOID*)&apifRegEnumValueA,           (PVOID*)&apifRegEnumValueW,
	(PVOID*)&apifRegFlushKey,
	(PVOID*)&apifRegGetKeySecurity,
	(PVOID*)&apifRegLoadKeyA,             (PVOID*)&apifRegLoadKeyW,
	(PVOID*)&apifRegNotifyChangeKeyValue,
	(PVOID*)&apifRegOpenKeyA,             (PVOID*)&apifRegOpenKeyW,
	(PVOID*)&apifRegOpenKeyExA,           (PVOID*)&apifRegOpenKeyExW,
	(PVOID*)&apifRegQueryInfoKeyA,        (PVOID*)&apifRegQueryInfoKeyW,
	(PVOID*)&apifRegQueryMultipleValuesA, (PVOID*)&apifRegQueryMultipleValuesW,
	(PVOID*)&apifRegQueryValueA,          (PVOID*)&apifRegQueryValueW,
	(PVOID*)&apifRegQueryValueExA,        (PVOID*)&apifRegQueryValueExW,
	(PVOID*)&apifRegReplaceKeyA,          (PVOID*)&apifRegReplaceKeyW,
	(PVOID*)&apifRegRestoreKeyA,          (PVOID*)&apifRegRestoreKeyW,
	(PVOID*)&apifRegSaveKeyA,             (PVOID*)&apifRegSaveKeyW,
	(PVOID*)&apifRegSetKeySecurity,
	(PVOID*)&apifRegSetValueA,            (PVOID*)&apifRegSetValueW,
	(PVOID*)&apifRegSetValueExA,          (PVOID*)&apifRegSetValueExW,
	(PVOID*)&apifRegUnLoadKeyA,           (PVOID*)&apifRegUnLoadKeyW,
	(PVOID*)&apifDuplicateHandle,
	(PVOID*)&apifRegOpenCurrentUser,
	(PVOID*)&apifRegOpenUserClassesRoot,

#ifdef _USENTDLL
	(PVOID*)&apifNtClose,
	(PVOID*)&apifNtCreateKey,
	(PVOID*)&apifNtEnumerateKey,
	(PVOID*)&apifNtNotifyChangeKey,
	(PVOID*)&apifNtOpenKey,
	(PVOID*)&apifNtQueryKey,
#endif

//	(PVOID*)&apifZwCreateKey,
//	(PVOID*)&apifZwOpenKey,

//	(PVOID*)&apifDllRegisterServer
};

#endif // _USEJPEMCH

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static LPCSTR baseKeysA[] =
{
	"hkey_classes_root",
	"hkey_current_config",
	"hkey_current_user",
	"hkey_current_user_local_settings",
	"hkey_dyn_data",
	"hkey_local_machine",
	"hkey_performance_data",
	"hkey_users",
};

static LPCWSTR baseKeysW[] =
{
	L"hkey_classes_root",
	L"hkey_current_config",
	L"hkey_current_user",
	L"hkey_current_user_local_settings",
	L"hkey_dyn_data",
	L"hkey_local_machine",
	L"hkey_performance_data",
	L"hkey_users",
};

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(bool skipIni, pipeData& pipedata)
{
	gRegKeys.Reserve(256);

	#if PIPEVERS == PIPEVERS1 || PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4
	strcpy(gregprf1A, pipedata.regIni);
	strcpy(gregprf2A, pipedata.regIni);
	strcpy(gportregA, pipedata.regDat);
	#endif
	#if PIPEVERS == PIPEVERS2
	strcpy(gregprf1A, pipedata.paths+pipedata.regIni);
	strcpy(gregprf2A, pipedata.paths+pipedata.regIni);
	strcpy(gportregA, pipedata.paths+pipedata.regDat);
	#endif

	#ifdef _LOGBUILD
	SetPrfA(skipIni, "Registry", true, NULL, pipedata.redirReg, gregprf1A, gregprf2A, gportregA, gRegExcludesA, gRegIncludesA, gRegIgnoresA, gproflogA);
	#else
	SetPrfA(skipIni, "Registry", true, NULL, pipedata.redirReg, gregprf1A, gregprf2A, gportregA, gRegExcludesA, gRegIncludesA, gRegIgnoresA);
	#endif

	SetPrfW(gportregA, gportregW);

	LOGMIS("reg::Init: BEFORE InitMakeListW calls", (LPCSTR)NULL, true);
	InitMakeListW(gRegExcludesA,    gRegExcludesW);
	InitMakeListW(gRegIncludesA,    gRegIncludesW);
	InitMakeListW(gRegIgnoresA,     gRegIgnoresW);
	InitMakeListW(gRegTokExcludesA, gRegTokExcludesW);
	InitMakeListW(gRegTokIncludesA, gRegTokIncludesW);
	InitMakeListW(gDotRegExcludesA, gDotRegExcludesW);
	InitMakeListW(gDotRegIncludesA, gDotRegIncludesW);
	LOGMIS("reg::Init: AFTER  InitMakeListW calls", (LPCSTR)NULL, true);
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(bool skipIni, pipeData& pipedata)
{
	gRegKeys.Reserve(256);

	#if PIPEVERS == PIPEVERS1 || PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4
	strcpy(gregprf1A, pipedata.regIni);
	strcpy(gregprf2A, pipedata.regIni);
	strcpy(gportregA, pipedata.regDat);
	#endif
	#if PIPEVERS == PIPEVERS5
	strcpy(gregprf1A, WCharToChar(pipedata.regIni).c_str());
	strcpy(gregprf2A, WCharToChar(pipedata.regIni).c_str());
	strcpy(gportregA, WCharToChar(pipedata.regDat).c_str());
	wcscpy(gregprf1W, pipedata.regIni);
	wcscpy(gregprf2W, pipedata.regIni);
	wcscpy(gportregW, pipedata.regDat);
	#endif
	#if PIPEVERS == PIPEVERS2
	strcpy(gregprf1A, pipedata.paths+pipedata.regIni);
	strcpy(gregprf2A, pipedata.paths+pipedata.regIni);
	strcpy(gportregA, pipedata.paths+pipedata.regDat);
	#endif

	#ifdef _LOGBUILD
	SetPrfA(skipIni, L"Registry", true, NULL, pipedata.redirReg, gregprf1W, gregprf2W, gportregW, gRegExcludesA, gRegIncludesA, gRegIgnoresA, gproflogW);
	#else
	SetPrfA(skipIni, L"Registry", true, NULL, pipedata.redirReg, gregprf1W, gregprf2W, gportregW, gRegExcludesA, gRegIncludesA, gRegIgnoresA);
	#endif

	SetPrfW(gportregA, gportregW);

	LOGMIS("reg::Init: BEFORE InitMakeListW calls", (LPCSTR)NULL, true);
	InitMakeListW(gRegExcludesA,    gRegExcludesW);
	InitMakeListW(gRegIncludesA,    gRegIncludesW);
	InitMakeListW(gRegIgnoresA,     gRegIgnoresW);
	InitMakeListW(gRegTokExcludesA, gRegTokExcludesW);
	InitMakeListW(gRegTokIncludesA, gRegTokIncludesW);
	InitMakeListW(gDotRegExcludesA, gDotRegExcludesW);
	InitMakeListW(gDotRegIncludesA, gDotRegIncludesW);
	LOGMIS("reg::Init: AFTER  InitMakeListW calls", (LPCSTR)NULL, true);
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void InitChk(const astringsA& list, bool chkif0, bool& all, bool& some)
{
	const int  nkeys    = SIZEOF(baseKeysA);
	const bool samesize = list.size() == nkeys;

	all  = samesize || (chkif0 ? list.size() == 0 : list.size() == 1 && list[0] == "*");
	some = list.size() > 0;

	if( samesize )
	{
		for( int k = 0; k < nkeys; k++ )
		{
			if( list[k] != baseKeysA[k] )
			{
				all = false;
				break;
			}
		}
	}
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void InitChk(const wstringsA& list, bool chkif0, bool& all, bool& some)
{
	const int  nkeys    = SIZEOF(baseKeysW);
	const bool samesize = list.size() == nkeys;

	all  = samesize || (chkif0 ? list.size() == 0 : list.size() == 1 && list[0] == L"*");
	some = list.size() > 0;

	if( samesize )
	{
		for( int k = 0; k < nkeys; k++ )
		{
			if( list[k] != baseKeysW[k] )
			{
				all = false;
				break;
			}
		}
	}
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, astrings& log, bool skipIni, bool mapped, BYTE origMemReg)
{
	CHAR msg[1024], pmr[32] = "", *yes = "yes", *no = "no";

	if( origMemReg != pipedata.memReg )
		sprintf(pmr, " (changed from %d)", (int)origMemReg);

	log.push_back("-- Registry");
	sprintf(msg,  "   Use:               %s",        pipedata.redirReg  ?  yes : no);
	log.push_back(msg);
	sprintf(msg,  "   In-memory version: %d%s", (int)pipedata.memReg,      pmr);
	log.push_back(msg);
	sprintf(msg,  "   Fill in hierarchy: %s",        pipedata.filReg    ?  yes : no);
	log.push_back(msg);
	sprintf(msg,  "   Browse w/real reg: %s",        pipedata.regMerge  ?  yes : no);
	log.push_back(msg);
	sprintf(msg,  "   Stop delete loops: %s",        pipedata.regIgnDel ?  yes : no);
	log.push_back(msg);
	sprintf(msg,  "   Path tokens mode:  %d",   (int)gRegTokens);
	log.push_back(msg);
	sprintf(msg,  "   PipeData ini:      %s",        pipedata.regIni);
	log.push_back(msg);
	sprintf(msg,  "   PipeData reg:      %s",        pipedata.regDat);
	log.push_back(msg);
	sprintf(msg,  "   Override ini1:     %s%s",      gregprf1A, skipIni ? " <in shared memory>" : "");
	log.push_back(msg);
	sprintf(msg,  "   Override ini2:     %s%s",      gregprf2A, skipIni ? " <in shared memory>" : "");
	log.push_back(msg);
	sprintf(msg,  "   Override reg:      %s%s",      gportregA, mapped  ? " <in shared memory>" : "");
	log.push_back(msg);

	bool    incall  = true,  ipsall  = true,  itkall  = true;
	bool    excall  = false, epsall  = false, etkall  = false;
	bool    incsome = false, ipssome = false, itksome = false;
	bool    excsome = false, epssome = false, etksome = false;
	bool    ignsome = gRegIgnoresA.size() > 0;
	astring incttl  = "Paths redirected", ipsttl = "Paths stored", itkttl = "Paths tokenized";
	astring excttl  = "Not redirected",   epsttl = "Not stored",   etkttl = "Not tokenized";
	astring ignttl  = "Ignored";
	astring incmsg  = "<everything except \"" + excttl + "\">";
	astring excmsg  = "<everything except \"" + incttl + "\">";
	astring ipsmsg  = "<everything except \"" + epsttl + "\">";
	astring epsmsg  = "<everything except \"" + ipsttl + "\">";
	astring itkmsg  = "<everything except \"" + etkttl + "\">";
	astring etkmsg  = "<everything except \"" + itkttl + "\">";

	InitChk(gRegIncludesA,    true,  incall, incsome);
	InitChk(gRegExcludesA,    false, excall, excsome);
	InitChk(gDotRegIncludesA, true,  ipsall, ipssome);
	InitChk(gDotRegExcludesA, false, epsall, epssome);
	InitChk(gRegTokIncludesA, true,  itkall, itksome);
	InitChk(gRegTokExcludesA, false, etkall, etksome);

	if( incall && !incsome && excall ) incall = false;
	if( ipsall && !ipssome && epsall ) ipsall = false;
	if( itkall && !itksome && etkall ) itkall = false;

	prt::InitLog(incttl+": ", incmsg, gRegIncludesA,    incall, incsome, log);
	prt::InitLog(excttl+": ", excmsg, gRegExcludesA,    excall, excsome, log);
	prt::InitLog(ignttl+": ", "",     gRegIgnoresA,     false,  ignsome, log);
	prt::InitLog(itkttl+": ", itkmsg, gRegTokIncludesA, itkall, itksome, log);
	prt::InitLog(etkttl+": ", etkmsg, gRegTokExcludesA, etkall, etksome, log);
	prt::InitLog(ipsttl+": ", ipsmsg, gDotRegIncludesA, ipsall, ipssome, log);
	prt::InitLog(epsttl+": ", epsmsg, gDotRegExcludesA, epsall, epssome, log);
	log.push_back("\r\n");
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, wstrings& log, bool skipIni, bool mapped, BYTE origMemReg)
{
	WCHAR msg[1024], pmr[32] = L"", *yes = L"yes", *no = L"no";

	if( origMemReg != pipedata.memReg )
		swprintf(pmr, L" (changed from %d)", (int)origMemReg);

	log.push_back(L"-- Registry");
	swprintf(msg, L"   Use:               %s",        pipedata.redirReg  ?  yes : no);
	log.push_back(msg);
	swprintf(msg, L"   In-memory version: %d%s", (int)pipedata.memReg,      pmr);
	log.push_back(msg);
	swprintf(msg, L"   Fill in hierarchy: %s",        pipedata.filReg    ?  yes : no);
	log.push_back(msg);
	swprintf(msg, L"   Browse w/real reg: %s",        pipedata.regMerge  ?  yes : no);
	log.push_back(msg);
	swprintf(msg, L"   Stop delete loops: %s",        pipedata.regIgnDel ?  yes : no);
	log.push_back(msg);
	swprintf(msg, L"   Path tokens mode:  %d",   (int)gRegTokens);
	log.push_back(msg);
	swprintf(msg, L"   PipeData ini:      %s",        pipedata.regIni);
	log.push_back(msg);
	swprintf(msg, L"   PipeData reg:      %s",        pipedata.regDat);
	log.push_back(msg);
	swprintf(msg, L"   Override ini1:     %s%s",      gregprf1W, skipIni ? L" <in shared memory>" : L"");
	log.push_back(msg);
	swprintf(msg, L"   Override ini2:     %s%s",      gregprf2W, skipIni ? L" <in shared memory>" : L"");
	log.push_back(msg);
	swprintf(msg, L"   Override reg:      %s%s",      gportregW, mapped  ? L" <in shared memory>" : L"");
	log.push_back(msg);

	bool    incall  = true,  ipsall  = true,  itkall  = true;
	bool    excall  = false, epsall  = false, etkall  = false;
	bool    incsome = false, ipssome = false, itksome = false;
	bool    excsome = false, epssome = false, etksome = false;
	bool    ignsome = gRegIgnoresW.size() > 0;
	wstring incttl  = L"Paths redirected", ipsttl = L"Paths stored", itkttl = L"Paths tokenized";
	wstring excttl  = L"Not redirected",   epsttl = L"Not stored",   etkttl = L"Not tokenized";
	wstring ignttl  = L"Ignored";
	wstring incmsg  = L"<everything except \"" + excttl + L"\">";
	wstring excmsg  = L"<everything except \"" + incttl + L"\">";
	wstring ipsmsg  = L"<everything except \"" + epsttl + L"\">";
	wstring epsmsg  = L"<everything except \"" + ipsttl + L"\">";
	wstring itkmsg  = L"<everything except \"" + etkttl + L"\">";
	wstring etkmsg  = L"<everything except \"" + itkttl + L"\">";

	InitChk(gRegIncludesW,    true,  incall, incsome);
	InitChk(gRegExcludesW,    false, excall, excsome);
	InitChk(gDotRegIncludesW, true,  ipsall, ipssome);
	InitChk(gDotRegExcludesW, false, epsall, epssome);
	InitChk(gRegTokIncludesW, true,  itkall, itksome);
	InitChk(gRegTokExcludesW, false, etkall, etksome);

	if( incall && !incsome && excall ) incall = false;
	if( ipsall && !ipssome && epsall ) ipsall = false;
	if( itkall && !itksome && etkall ) itkall = false;

	prt::InitLog(incttl+L": ", incmsg, gRegIncludesW,    incall, incsome, log);
	prt::InitLog(excttl+L": ", excmsg, gRegExcludesW,    excall, excsome, log);
	prt::InitLog(ignttl+L": ", L"",    gRegIgnoresW,     false,  ignsome, log);
	prt::InitLog(itkttl+L": ", itkmsg, gRegTokIncludesW, itkall, itksome, log);
	prt::InitLog(etkttl+L": ", etkmsg, gRegTokExcludesW, etkall, etksome, log);
	prt::InitLog(ipsttl+L": ", ipsmsg, gDotRegIncludesW, ipsall, ipssome, log);
	prt::InitLog(epsttl+L": ", epsmsg, gDotRegExcludesW, epsall, epssome, log);
	log.push_back(L"\r\n");
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void HookAPIs(bool winNT, HMODULE hAdvApi, bool init)
{
//#ifdef REGMONITOR
//	ghThread = CreateThread(NULL, 0, WatchRegistry, NULL, 0, NULL);
//#endif

#ifdef _USEJPEMCH
	bool hookReg[] = { false };
	JPEHookReg(hookFuncReg, apifFuncReg, hookReg);
#else
#ifdef _HOOKREG9x
	ADVHKMD(RegConnectRegistryA, NULL, true, init);
	ADVHKMD(RegCreateKeyA, NULL, true, init);
	ADVHKMD(RegCreateKeyExA, NULL, true, init);
	ADVHKMD(RegDeleteKeyA, NULL, true, init);
	ADVHKMD(RegDeleteValueA, NULL, true, init);
	ADVHKMD(RegEnumKeyA, NULL, true, init);
	ADVHKMD(RegEnumKeyExA, NULL, true, init);
	ADVHKMD(RegEnumValueA, NULL, true, init);
	ADVHKMD(RegLoadKeyA, NULL, true, init);
	ADVHKMD(RegOpenKeyA, NULL, true, init);
	ADVHKMD(RegOpenKeyExA, NULL, true, init);
	ADVHKMD(RegQueryInfoKeyA, NULL, true, init);
	ADVHKMD(RegQueryMultipleValuesA, NULL, true, init);
	ADVHKMD(RegQueryValueA, NULL, true, init);
	ADVHKMD(RegQueryValueExA, NULL, true, init);
	ADVHKMD(RegReplaceKeyA, NULL, true, init);
	ADVHKMD(RegRestoreKeyA, NULL, true, init);
	ADVHKMD(RegSaveKeyA, NULL, true, init);
	ADVHKMD(RegSetValueA, NULL, true, init);
	ADVHKMD(RegSetValueExA, NULL, true, init);
	ADVHKMD(RegUnLoadKeyA, NULL, true, init);
#endif

	ADVHKMD(RegCloseKey, NULL, true, init);
	ADVHKMD(RegFlushKey, NULL, true, init);
	ADVHKMD(RegNotifyChangeKeyValue, NULL, true, init);

	if( winNT )
	{
	ADVHKMD(RegConnectRegistryW, NULL, true, init);
	ADVHKMD(RegCreateKeyW, NULL, true, init);
	ADVHKMD(RegCreateKeyExW, NULL, true, init);
	ADVHKMD(RegDeleteKeyW, NULL, true, init);
	ADVHKMD(RegDeleteValueW, NULL, true, init);
	ADVHKMD(RegEnumKeyW, NULL, true, init);
	ADVHKMD(RegEnumKeyExW, NULL, true, init);
	ADVHKMD(RegEnumValueW, NULL, true, init);
	ADVHKMD(RegGetKeySecurity, NULL, true, init);
	ADVHKMD(RegLoadKeyW, NULL, true, init);
	ADVHKMD(RegOpenKeyW, NULL, true, init);
	ADVHKMD(RegOpenKeyExW, NULL, true, init);
	ADVHKMD(RegQueryInfoKeyW, NULL, true, init);
	ADVHKMD(RegQueryMultipleValuesW, NULL, true, init);
	ADVHKMD(RegQueryValueW, NULL, true, init);
	ADVHKMD(RegQueryValueExW, NULL, true, init);
	ADVHKMD(RegReplaceKeyW, NULL, true, init);
	ADVHKMD(RegRestoreKeyW, NULL, true, init);
	ADVHKMD(RegSaveKeyW, NULL, true, init);
	ADVHKMD(RegSetKeySecurity, NULL, true, init);
	ADVHKMD(RegSetValueW, NULL, true, init);
	ADVHKMD(RegSetValueExW, NULL, true, init);
	ADVHKMD(RegUnLoadKeyW, NULL, true, init);
	KERHKMD(DuplicateHandle, NULL, true, init);
	ADVHKMD(RegOpenCurrentUser, NULL, true, init);
	ADVHKMD(RegOpenUserClassesRoot, NULL, true, init);

#ifdef _USENTDLL
	NTDHKMD(NtClose, NULL, true, init);
	NTDHKMD(NtCreateKey, NULL, true, init);
	NTDHKMD(NtEnumerateKey, NULL, true, init);
	NTDHKMD(NtNotifyChangeKey, NULL, true, init);
	NTDHKMD(NtOpenKey, NULL, true, init);
	NTDHKMD(NtQueryKey, NULL, true, init);
#endif

//	NTDHOOK(NtSetValueKey);
//	NTDHOOK(ZwSetValueKey);

//	NTDHOOK(ZwCreateKey);
//	NTDHOOK(ZwOpenKey);

#ifdef _TGTVista
	ADVHKMD(RegCopyTreeA,            hAdvApi, true, init);
	ADVHKMD(RegCopyTreeW,            hAdvApi, true, init);
	ADVHKMD(RegCreateKeyTransactedA, hAdvApi, true, init);
	ADVHKMD(RegCreateKeyTransactedW, hAdvApi, true, init);
	ADVHKMD(RegDeleteKeyExA,         hAdvApi, true, init);
	ADVHKMD(RegDeleteKeyExW,         hAdvApi, true, init);
	ADVHKMD(RegDeleteKeyTransactedA, hAdvApi, true, init);
	ADVHKMD(RegDeleteKeyTransactedW, hAdvApi, true, init);
	ADVHKMD(RegDeleteKeyValueA,      hAdvApi, true, init);
	ADVHKMD(RegDeleteKeyValueW,      hAdvApi, true, init);
	ADVHKMD(RegDeleteTreeA,          hAdvApi, true, init);
	ADVHKMD(RegDeleteTreeW,          hAdvApi, true, init);
	ADVHKMD(RegGetValueA,            hAdvApi, true, init);
	ADVHKMD(RegGetValueW,            hAdvApi, true, init);
	ADVHKMD(RegLoadMUIStringA,       hAdvApi, true, init);
	ADVHKMD(RegLoadMUIStringW,       hAdvApi, true, init);
	ADVHKMD(RegOpenKeyTransactedA,   hAdvApi, true, init);
	ADVHKMD(RegOpenKeyTransactedW,   hAdvApi, true, init);
	ADVHKMD(RegSetKeyValueA,         hAdvApi, true, init);
	ADVHKMD(RegSetKeyValueW,         hAdvApi, true, init);
#endif
	}

//	OLAHOOK(DllRegisterServer);
#endif
}

// ----------------------------------------------------------------------------
void UnHookAPIs(bool winNT, HMODULE hAdvApi)
{
#ifdef _USEJPEMCH
//	bool hookReg[] = { false };
//	JPEUnhookReg(apifFuncReg, hookReg);
#else
#ifdef _HOOKREG9x
	ENDHOOK(RegConnectRegistryA);
	ENDHOOK(RegCreateKeyA);
	ENDHOOK(RegCreateKeyExA);
	ENDHOOK(RegDeleteKeyA);
	ENDHOOK(RegDeleteValueA);
	ENDHOOK(RegEnumKeyA);
	ENDHOOK(RegEnumKeyExA);
	ENDHOOK(RegEnumValueA);
	ENDHOOK(RegLoadKeyA);
	ENDHOOK(RegOpenKeyA);
	ENDHOOK(RegOpenKeyExA);
	ENDHOOK(RegQueryInfoKeyA);
	ENDHOOK(RegQueryMultipleValuesA);
	ENDHOOK(RegQueryValueA);
	ENDHOOK(RegQueryValueExA);
	ENDHOOK(RegReplaceKeyA);
	ENDHOOK(RegRestoreKeyA);
	ENDHOOK(RegSaveKeyA);
	ENDHOOK(RegSetValueA);
	ENDHOOK(RegSetValueExA);
	ENDHOOK(RegUnLoadKeyA);
#endif

	ENDHOOK(RegCloseKey);
	ENDHOOK(RegFlushKey);
	ENDHOOK(RegNotifyChangeKeyValue);

	if( winNT )
	{
	ENDHOOK(RegConnectRegistryW);
	ENDHOOK(RegCreateKeyW);
	ENDHOOK(RegCreateKeyExW);
	ENDHOOK(RegDeleteKeyW);
	ENDHOOK(RegDeleteValueW);
	ENDHOOK(RegEnumKeyW);
	ENDHOOK(RegEnumKeyExW);
	ENDHOOK(RegEnumValueW);
	ENDHOOK(RegGetKeySecurity);
	ENDHOOK(RegLoadKeyW);
	ENDHOOK(RegOpenKeyW);
	ENDHOOK(RegOpenKeyExW);
	ENDHOOK(RegQueryInfoKeyW);
	ENDHOOK(RegQueryMultipleValuesW);
	ENDHOOK(RegQueryValueW);
	ENDHOOK(RegQueryValueExW);
	ENDHOOK(RegReplaceKeyW);
	ENDHOOK(RegRestoreKeyW);
	ENDHOOK(RegSaveKeyW);
	ENDHOOK(RegSetKeySecurity);
	ENDHOOK(RegSetValueW);
	ENDHOOK(RegSetValueExW);
	ENDHOOK(RegUnLoadKeyW);
	ENDHOOK(DuplicateHandle);
	ENDHOOK(RegOpenCurrentUser);
	ENDHOOK(RegOpenUserClassesRoot);

#ifdef _USENTDLL
	ENDHOOK(NtClose);
	ENDHOOK(NtCreateKey);
	ENDHOOK(NtEnumerateKey);
	ENDHOOK(NtNotifyChangeKey);
	ENDHOOK(NtOpenKey);
	ENDHOOK(NtQueryKey);
#endif

//	ENDHOOK(NtSetValueKey);
//	ENDHOOK(ZwSetValueKey);

//	ENDHOOK(ZwCreateKey);
//	ENDHOOK(ZwOpenKey);

#ifdef _TGTVista
	ENDHKMD(RegCopyTreeA,            hAdvApi);
	ENDHKMD(RegCopyTreeW,            hAdvApi);
	ENDHKMD(RegCreateKeyTransactedA, hAdvApi);
	ENDHKMD(RegCreateKeyTransactedW, hAdvApi);
	ENDHKMD(RegDeleteKeyExA,         hAdvApi);
	ENDHKMD(RegDeleteKeyExW,         hAdvApi);
	ENDHKMD(RegDeleteKeyTransactedA, hAdvApi);
	ENDHKMD(RegDeleteKeyTransactedW, hAdvApi);
	ENDHKMD(RegDeleteKeyValueA,      hAdvApi);
	ENDHKMD(RegDeleteKeyValueW,      hAdvApi);
	ENDHKMD(RegDeleteTreeA,          hAdvApi);
	ENDHKMD(RegDeleteTreeW,          hAdvApi);
	ENDHKMD(RegGetValueA,            hAdvApi);
	ENDHKMD(RegGetValueW,            hAdvApi);
	ENDHKMD(RegLoadMUIStringA,       hAdvApi);
	ENDHKMD(RegLoadMUIStringW,       hAdvApi);
	ENDHKMD(RegOpenKeyTransactedA,   hAdvApi);
	ENDHKMD(RegOpenKeyTransactedW,   hAdvApi);
	ENDHKMD(RegSetKeyValueA,         hAdvApi);
	ENDHKMD(RegSetKeyValueW,         hAdvApi);
#endif
	}

//	ENDHOOK(DllRegisterServer);
#endif

//#ifdef REGMONITOR
//	if( ghThread ) TerminateThread(ghThread, 1);
//#endif
}

} // namespace reg

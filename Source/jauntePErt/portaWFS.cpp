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

// Code for the file system portablization functionality of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace wfs
{
#define wfsnsp "wfs"

#ifndef CSIDL_PROFILES
#define CSIDL_PROFILES 62
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _USENTDLL

// ----------------------------------------------------------------------------
#define FILE_SUPERSEDE            0x00000000
#define FILE_OPEN                 0x00000001
#define FILE_CREATE               0x00000002
#define FILE_OPEN_IF              0x00000003
#define FILE_OVERWRITE            0x00000004
#define FILE_OVERWRITE_IF         0x00000005
#define FILE_MAXIMUM_DISPOSITION  0x00000005

enum OBJECT_INFORMATION_CLASS
{
	ObjectBasicInformation = 0,
	ObjectNameInformation,
	ObjectTypeInformation,
	ObjectAllInformation,
	ObjectDataInformation
};

typedef struct _FILE_BASIC_INFORMATION
{
    LARGE_INTEGER CreationTime;
    LARGE_INTEGER LastAccessTime;
    LARGE_INTEGER LastWriteTime;
    LARGE_INTEGER ChangeTime;
    ULONG FileAttributes;
} FILE_BASIC_INFORMATION, *PFILE_BASIC_INFORMATION;

// ----------------------------------------------------------------------------
NTSTATUS APIENTRY NtQueryAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT PFILE_BASIC_INFORMATION fileInfo);
HOOKAPI(NTST HOOKFNC(NtQueryAttributesFile)(IN POBJECT_ATTRIBUTES objAttrs, OUT PFILE_BASIC_INFORMATION fileInfo), NtQueryAttributesFile, wfsnsp);
NTSTATUS __stdcall hookNtQueryAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT PFILE_BASIC_INFORMATION fileInfo);

NTSTATUS APIENTRY NtQueryFullAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT PVOID fileAttrs);
HOOKAPI(NTST HOOKFNC(NtQueryFullAttributesFile)(IN POBJECT_ATTRIBUTES objAttrs, OUT PVOID fileAttrs), NtQueryFullAttributesFile, wfsnsp);
NTSTATUS __stdcall hookNtQueryFullAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT PVOID fileAttrs);

NTSTATUS APIENTRY NtOpenFile(OUT PHANDLE fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG shareAccess, IN ULONG options);
HOOKAPI(NTST HOOKFNC(NtOpenFile)(OUT PHANDLE fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG shareAccess, IN ULONG options), NtOpenFile, wfsnsp);
NTSTATUS __stdcall hookNtOpenFile(OUT PHANDLE fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG shareAccess, IN ULONG options);

NTSTATUS APIENTRY NtCreateFile(OUT PHANDLE  fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN PLARGE_INTEGER allocSize OPTIONAL, IN ULONG fileAttrs, IN ULONG shareAccess, IN ULONG disp, IN ULONG options, IN PVOID eaBuf OPTIONAL, IN ULONG eaLen);
HOOKAPI(NTST HOOKFNC(NtCreateFile)(OUT PHANDLE  fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN PLARGE_INTEGER allocSize OPTIONAL, IN ULONG fileAttrs, IN ULONG shareAccess, IN ULONG disp, IN ULONG options, IN PVOID eaBuf OPTIONAL, IN ULONG eaLen), NtCreateFile, wfsnsp);
NTSTATUS __stdcall hookNtCreateFile(OUT PHANDLE  fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN PLARGE_INTEGER allocSize OPTIONAL, IN ULONG fileAttrs, IN ULONG shareAccess, IN ULONG disp, IN ULONG options, IN PVOID eaBuf OPTIONAL, IN ULONG eaLen);

NTSTATUS APIENTRY NtDeleteFile(IN POBJECT_ATTRIBUTES objAttrs);
HOOKAPI(NTST HOOKFNC(NtDeleteFile)(IN POBJECT_ATTRIBUTES objAttrs), NtDeleteFile, wfsnsp);
NTSTATUS __stdcall hookNtDeleteFile(IN POBJECT_ATTRIBUTES objAttrs);

NTSTATUS APIENTRY NtQueryDirectoryFile(IN HANDLE fileHandle, IN HANDLE event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, OUT PVOID fileInfo, IN ULONG len, IN FILE_INFORMATION_CLASS fileInfoClass, IN BOOLEAN retSingleEntry, IN PUNICODE_STRING fileMask OPTIONAL, IN BOOLEAN restartScan);
HOOKAPI(NTST HOOKFNC(NtQueryDirectoryFile)(IN HANDLE fileHandle, IN HANDLE event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, OUT PVOID fileInfo, IN ULONG len, IN FILE_INFORMATION_CLASS fileInfoClass, IN BOOLEAN retSingleEntry, IN PUNICODE_STRING fileMask OPTIONAL, IN BOOLEAN restartScan), NtQueryDirectoryFile, wfsnsp);
NTSTATUS __stdcall hookNtQueryDirectoryFile(IN HANDLE fileHandle, IN HANDLE event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, OUT PVOID fileInfo, IN ULONG len, IN FILE_INFORMATION_CLASS fileInfoClass, IN BOOLEAN retSingleEntry, IN PUNICODE_STRING fileMask OPTIONAL, IN BOOLEAN restartScan);

NTSTATUS APIENTRY NtOpenDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);
HOOKAPI(NTST HOOKFNC(NtOpenDirectoryObject)(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs), NtOpenDirectoryObject, wfsnsp);
NTSTATUS __stdcall hookNtOpenDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);

NTSTATUS APIENTRY NtCreateDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);
HOOKAPI(NTST HOOKFNC(NtCreateDirectoryObject)(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs), NtCreateDirectoryObject, wfsnsp);
NTSTATUS __stdcall hookNtCreateDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);

#endif // _USENTDLL

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _HOOKWFS9x
HOOKAPI(int  HOOKFNC(AddFontResourceA)(LPCSTR path), AddFontResourceA, wfsnsp);
HOOKAPI(HINS HOOKFNC(ShellExecuteA)(HWND hWnd, LPCSTR op, LPCSTR file, LPCSTR parms, LPCSTR dir, int showCmd), ShellExecuteA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(ShellExecuteExA)(SHELLEXECUTEINFOA* sei), ShellExecuteExA, wfsnsp);
#ifndef _USENTDLL2
//HOOKAPI(int  HOOKFNC(SHFileOperationA)(SHFILEOPSTRUCTA* fileOp), SHFileOperationA, wfsnsp);
HOOKAPI(DPTR HOOKFNC(SHGetFileInfoA)(LPCSTR path, DWORD attrs, SHFILEINFOA* sfi, UINT sizefi, UINT flags), SHGetFileInfoA, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetDataFromIDListA)(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size), SHGetDataFromIDListA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(SHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path), SHGetPathFromIDListA, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetSpecialFolderPathA)(HWND hWnd, LPSTR path, int folder, BOOL create), SHGetSpecialFolderPathA, wfsnsp);
#endif
#ifndef _USENTDLL2
//HOOKAPI(BOOL HOOKFNC(GetOpenFileNameA)(LPOPENFILENAMEA pOFN), GetOpenFileNameA, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(GetSaveFileNameA)(LPOPENFILENAMEA pOFN), GetSaveFileNameA, wfsnsp);
HOOKAPI(INT  HOOKFNC(GetExpandedNameA)(LPSTR source, LPSTR  buffer), GetExpandedNameA, wfsnsp);
HOOKAPI(INT  HOOKFNC(LZOpenFileA)(LPSTR fileName, OFSTRUCT* OFStruct, WORD style), LZOpenFileA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetFileVersionInfoA)(LPSTR fileName, DWORD handle, DWORD len, VOID* data), GetFileVersionInfoA, wfsnsp);
#endif
HOOKAPI(BOOL HOOKFNC(SetEnvironmentVariableA)(LPCSTR name, LPCSTR value), SetEnvironmentVariableA, wfsnsp);
#ifndef _USENTDLL2
HOOKAPI(HFIL HOOKFNC(_lopen)(LPCSTR fileName, int access), _lopen, wfsnsp);
HOOKAPI(HFIL HOOKFNC(_lcreat)(LPCSTR fileName, int attr), _lcreat, wfsnsp);
HOOKAPI(BOOL HOOKFNC(CopyFileA)(LPCSTR oldFileName, LPCSTR newFileName, BOOL failIfExists), CopyFileA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(CreateDirectoryA)(LPCSTR pathName, SECURITY_ATTRIBUTES* sa), CreateDirectoryA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(CreateDirectoryExA)(LPCSTR tmpltDir, LPCSTR pathName, SECURITY_ATTRIBUTES* sa), CreateDirectoryExA, wfsnsp);
HOOKAPI(HNDL HOOKFNC(CreateFileA)(LPCSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate), CreateFileA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(DeleteFileA)(LPCSTR fileName), DeleteFileA, wfsnsp);
#endif
#ifndef WFSNOTIFY
HOOKAPI(HNDL HOOKFNC(FindFirstChangeNotificationA)(LPCSTR pathName, BOOL watchTree, DWORD filter), FindFirstChangeNotificationA, wfsnsp);
#endif
HOOKAPI(HNDL HOOKFNC(FindFirstFileA)(LPCSTR fileName, WIN32_FIND_DATAA* findFileData), FindFirstFileA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(FindNextFileA)(HANDLE hFindFile, WIN32_FIND_DATAA* findFileData), FindNextFileA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetCurrentDirectoryA)(DWORD buflen, LPSTR  buffer), GetCurrentDirectoryA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetDiskFreeSpaceExA)(LPCSTR dirName, ULARGE_INTEGER* freeBytes, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFree), GetDiskFreeSpaceExA, wfsnsp);
#ifndef _USENTDLL2
HOOKAPI(DWRD HOOKFNC(GetFileAttributesA)(LPCSTR fileName), GetFileAttributesA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetFileAttributesExA)(LPCSTR fileName, GET_FILEEX_INFO_LEVELS gfil, VOID* fi), GetFileAttributesExA, wfsnsp);
#endif
HOOKAPI(DWRD HOOKFNC(GetFullPathNameA)(LPCSTR fileName, DWORD buflen, LPSTR path, LPSTR* filePart), GetFullPathNameA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetLongPathNameA)(LPCSTR shortPath, LPSTR longPath, DWORD buflen), GetLongPathNameA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetModuleFileNameA)(HMODULE hModule, LPSTR fileName, DWORD size), GetModuleFileNameA, wfsnsp);
HOOKAPI(HMOD HOOKFNC(GetModuleHandleA)(LPCSTR moduleName), GetModuleHandleA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetShortPathNameA)(LPCSTR longPath, LPSTR shortPath, DWORD buflen), GetShortPathNameA, wfsnsp);
#ifndef _USENTDLL2
HOOKAPI(HINS HOOKFNC(LoadLibraryA)(LPCSTR fileName), LoadLibraryA, wfsnsp);
HOOKAPI(HINS HOOKFNC(LoadLibraryExA)(LPCSTR fileName, HANDLE hFile, DWORD flags), LoadLibraryExA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileA)(LPCSTR oldFileName, LPCSTR newFileName), MoveFileA, wfsnsp);
HOOKAPI(HFIL HOOKFNC(OpenFile)(LPCSTR fileName, OFSTRUCT* ofs, UINT style), OpenFile, wfsnsp);
HOOKAPI(BOOL HOOKFNC(RemoveDirectoryA)(LPCSTR pathName), RemoveDirectoryA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(SearchPathA)(LPCSTR path, LPCSTR fileName, LPCSTR ext, DWORD buflen, LPSTR buffer, LPSTR* filePart), SearchPathA, wfsnsp);
#endif
HOOKAPI(BOOL HOOKFNC(SetCurrentDirectoryA)(LPCSTR pathName), SetCurrentDirectoryA, wfsnsp);
#ifndef _USENTDLL2
HOOKAPI(BOOL HOOKFNC(SetFileAttributesA)(LPCSTR fileName, DWORD fileAttrs), SetFileAttributesA, wfsnsp);
#ifdef REDIRPRF
HOOKAPI(UINT HOOKFNC(GetPrivateProfileIntA)(LPCSTR sect, LPCSTR key, INT def, LPCSTR iniFile), GetPrivateProfileIntA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileSectionA)(LPCSTR sect, LPSTR str, DWORD size, LPCSTR iniFile), GetPrivateProfileSectionA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileSectionNamesA)(LPSTR str, DWORD size, LPCSTR iniFile), GetPrivateProfileSectionNamesA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileStringA)(LPCSTR sect, LPCSTR key, LPCSTR def, LPSTR str, DWORD size, LPCSTR iniFile), GetPrivateProfileStringA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetPrivateProfileStructA)(LPCSTR sect, LPCSTR key, VOID* pStruct, UINT size, LPCSTR iniFile), GetPrivateProfileStructA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileSectionA)(LPCSTR sect, LPCSTR str, LPCSTR iniFile), WritePrivateProfileSectionA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileStringA)(LPCSTR sect, LPCSTR key, LPCSTR str, LPCSTR iniFile), WritePrivateProfileStringA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileStructA)(LPCSTR sect, LPCSTR key, VOID* pStruct, UINT size, LPCSTR iniFile), WritePrivateProfileStructA, wfsnsp);
HOOKAPI(UINT HOOKFNC(GetProfileIntA)(LPCSTR sect, LPCSTR key, INT def), GetProfileIntA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetProfileSectionA)(LPCSTR sect, LPSTR str, DWORD size), GetProfileSectionA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetProfileStringA)(LPCSTR sect, LPCSTR key, LPCSTR def, LPSTR str, DWORD size), GetProfileStringA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WriteProfileSectionA)(LPCSTR sect, LPCSTR str), WriteProfileSectionA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WriteProfileStringA)(LPCSTR sect, LPCSTR key, LPCSTR str), WriteProfileStringA, wfsnsp);
#endif
#endif
#endif // _HOOKWFS9x

// ----------------------------------------------------------------------------
HOOKAPI(int  HOOKFNC(AddFontResourceW)(LPCWSTR path), AddFontResourceW, wfsnsp);
HOOKAPI(HINS HOOKFNC(ShellExecuteW)(HWND hWnd, LPCWSTR op, LPCWSTR file, LPCWSTR parms, LPCWSTR dir, int showCmd), ShellExecuteW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(ShellExecuteExW)(SHELLEXECUTEINFOW* sei), ShellExecuteExW, wfsnsp);
#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
HOOKAPI(HRES HOOKFNC(SHGetFolderPathA)(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPSTR  path), SHGetFolderPathA, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetFolderPathAndSubDirA)(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCSTR  subDir, LPSTR  path), SHGetFolderPathAndSubDirA, wfsnsp);
#endif
//HOOKAPI(int  HOOKFNC(SHFileOperationW)(SHFILEOPSTRUCTW* fileOp), SHFileOperationW, wfsnsp);
HOOKAPI(DPTR HOOKFNC(SHGetFileInfoW)(LPCWSTR path, DWORD attrs, SHFILEINFOW* sfi, UINT sizefi, UINT flags), SHGetFileInfoW, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetFolderLocation)(HWND hWnd, int folder, HANDLE hToken, DWORD resv, LPITEMIDLIST* pPIDL), SHGetFolderLocation, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetFolderPathW)(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPWSTR path), SHGetFolderPathW, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetFolderPathAndSubDirW)(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCWSTR subDir, LPWSTR path), SHGetFolderPathAndSubDirW, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetDataFromIDListW)(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size), SHGetDataFromIDListW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(SHGetPathFromIDListW)(const ITEMIDLIST* pIDL, LPWSTR path), SHGetPathFromIDListW, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetSpecialFolderLocation)(HWND hWnd, int folder, LPITEMIDLIST* pPIDL), SHGetSpecialFolderLocation, wfsnsp);
HOOKAPI(HRES HOOKFNC(SHGetSpecialFolderPathW)(HWND hWnd, LPWSTR path, int folder, BOOL create), SHGetSpecialFolderPathW, wfsnsp);
#endif
#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(DecryptFileA)(LPCSTR fileName, DWORD resv), DecryptFileA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(EncryptFileA)(LPCSTR fileName), EncryptFileA, wfsnsp);
#endif
//HOOKAPI(BOOL HOOKFNC(GetOpenFileNameW)(LPOPENFILENAMEW pOFN), GetOpenFileNameW, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(GetSaveFileNameW)(LPOPENFILENAMEW pOFN), GetSaveFileNameW, wfsnsp);
HOOKAPI(INT  HOOKFNC(GetExpandedNameW)(LPWSTR source, LPWSTR buffer), GetExpandedNameW, wfsnsp);
HOOKAPI(INT  HOOKFNC(LZOpenFileW)(LPWSTR fileName, OFSTRUCT* OFStruct, WORD style), LZOpenFileW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetFileVersionInfoW)(LPWSTR fileName, DWORD handle, DWORD len, VOID* data), GetFileVersionInfoW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(DecryptFileW)(LPCWSTR fileName, DWORD resv), DecryptFileW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(EncryptFileW)(LPCWSTR fileName), EncryptFileW, wfsnsp);
#endif
HOOKAPI(BOOL HOOKFNC(SetEnvironmentVariableW)(LPCWSTR name, LPCWSTR value), SetEnvironmentVariableW, wfsnsp);
#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(CopyFileExA)(LPCSTR oldFileName, LPCSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags), CopyFileExA, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(CreateHardLinkA)(LPCSTR  linkName, LPCSTR  fileName, SECURITY_ATTRIBUTES* sa), CreateHardLinkA, wfsnsp);
#endif
HOOKAPI(BOOL HOOKFNC(CopyFileW)(LPCWSTR oldFileName, LPCWSTR newFileName, BOOL failIfExists), CopyFileW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(CopyFileExW)(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags), CopyFileExW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(CreateDirectoryW)(LPCWSTR pathName, SECURITY_ATTRIBUTES* sa), CreateDirectoryW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(CreateDirectoryExW)(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa), CreateDirectoryExW, wfsnsp);
HOOKAPI(HNDL HOOKFNC(CreateFileW)(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate), CreateFileW, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(CreateHardLinkW)(LPCWSTR linkName, LPCWSTR fileName, SECURITY_ATTRIBUTES* sa), CreateHardLinkW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(DeleteFileW)(LPCWSTR fileName), DeleteFileW, wfsnsp);
#endif
#ifndef WFSNOTIFY
HOOKAPI(HNDL HOOKFNC(FindFirstChangeNotificationW)(LPCWSTR pathName, BOOL watchTree, DWORD filter), FindFirstChangeNotificationW, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(ReadDirectoryChangesW)(HANDLE hDir, LPVOID pBuffer, DWORD bufLen, BOOL watchTree, DWORD filter, LPDWORD pBytesRet, LPOVERLAPPED pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE pCompletionRoutine), ReadDirectoryChangesW, wfsnsp);
#endif
#ifdef _HOOKWFS9x
HOOKAPI(HNDL HOOKFNC(FindFirstFileExA)(LPCSTR  fileName, FINDEX_INFO_LEVELS fiil, VOID* findFileData, FINDEX_SEARCH_OPS fiso, VOID* searchFilter, DWORD addFlags), FindFirstFileExA, wfsnsp);
#endif
HOOKAPI(HNDL HOOKFNC(FindFirstFileW)(LPCWSTR fileName, WIN32_FIND_DATAW* findFileData), FindFirstFileW, wfsnsp);
HOOKAPI(HNDL HOOKFNC(FindFirstFileExW)(LPCWSTR fileName, FINDEX_INFO_LEVELS fiil, VOID* findFileData, FINDEX_SEARCH_OPS fiso, VOID* searchFilter, DWORD addFlags), FindFirstFileExW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(FindNextFileW)(HANDLE hFindFile, WIN32_FIND_DATAW* findFileData), FindNextFileW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(FindClose)(HANDLE hFindFile), FindClose, wfsnsp);
#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(GetBinaryTypeA)(LPCSTR  fileName, DWORD* fileType), GetBinaryTypeA, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetCompressedFileSizeA)(LPCSTR  fileName, DWORD* fileSizeHigh), GetCompressedFileSizeA, wfsnsp);
#endif
HOOKAPI(BOOL HOOKFNC(GetBinaryTypeW)(LPCWSTR fileName, DWORD* fileType), GetBinaryTypeW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetCompressedFileSizeW)(LPCWSTR fileName, DWORD* fileSizeHigh), GetCompressedFileSizeW, wfsnsp);
#endif
HOOKAPI(DWRD HOOKFNC(GetCurrentDirectoryW)(DWORD buflen, LPWSTR buffer), GetCurrentDirectoryW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetDiskFreeSpaceExW)(LPCWSTR dirName, ULARGE_INTEGER* freeBytes, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFree), GetDiskFreeSpaceExW, wfsnsp);
#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(GetFileSecurityA)(LPCSTR  fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded), GetFileSecurityA, wfsnsp);
#endif
HOOKAPI(DWRD HOOKFNC(GetFileAttributesW)(LPCWSTR fileName), GetFileAttributesW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetFileAttributesExW)(LPCWSTR fileName, GET_FILEEX_INFO_LEVELS gfil, VOID* fi), GetFileAttributesExW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetFileSecurityW)(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded), GetFileSecurityW, wfsnsp);
#endif
HOOKAPI(DWRD HOOKFNC(GetFullPathNameW)(LPCWSTR fileName, DWORD buflen, LPWSTR path, LPWSTR* filePart), GetFullPathNameW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetLongPathNameW)(LPCWSTR shortPath, LPWSTR longPath, DWORD buflen), GetLongPathNameW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetModuleFileNameW)(HMODULE hModule, LPWSTR fileName, DWORD size), GetModuleFileNameW, wfsnsp);
HOOKAPI(HMOD HOOKFNC(GetModuleHandleW)(LPCWSTR moduleName), GetModuleHandleW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetShortPathNameW)(LPCWSTR longPath, LPWSTR shortPath, DWORD buflen), GetShortPathNameW, wfsnsp);
#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(MoveFileExA)(LPCSTR  oldFileName, LPCSTR  newFileName, DWORD flags), MoveFileExA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileWithProgressA)(LPCSTR  oldFileName, LPCSTR  newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags), MoveFileWithProgressA, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(ReplaceFileA)(LPCSTR  newFileName, LPCSTR  oldFileName, LPCSTR  bakFileName, DWORD flags, LPVOID exclude, LPVOID resv), ReplaceFileA, wfsnsp);
#endif
HOOKAPI(HINS HOOKFNC(LoadLibraryW)(LPCWSTR fileName), LoadLibraryW, wfsnsp);
HOOKAPI(HINS HOOKFNC(LoadLibraryExW)(LPCWSTR fileName, HANDLE hFile, DWORD flags), LoadLibraryExW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileW)(LPCWSTR oldFileName, LPCWSTR newFileName), MoveFileW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileExW)(LPCWSTR oldFileName, LPCWSTR newFileName, DWORD flags), MoveFileExW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileWithProgressW)(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags), MoveFileWithProgressW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(RemoveDirectoryW)(LPCWSTR pathName), RemoveDirectoryW, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(ReplaceFileW)(LPCWSTR newFileName, LPCWSTR oldFileName, LPCWSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv), ReplaceFileW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(SearchPathW)(LPCWSTR path, LPCWSTR fileName, LPCWSTR ext, DWORD buflen, LPWSTR buffer, LPWSTR* filePart), SearchPathW, wfsnsp);
#endif
HOOKAPI(BOOL HOOKFNC(SetCurrentDirectoryW)(LPCWSTR pathName), SetCurrentDirectoryW, wfsnsp);
#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(SetFileSecurityA)(LPCSTR  fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd), SetFileSecurityA, wfsnsp);
#endif
HOOKAPI(BOOL HOOKFNC(SetFileAttributesW)(LPCWSTR fileName, DWORD fileAttrs), SetFileAttributesW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(SetFileSecurityW)(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd), SetFileSecurityW, wfsnsp);
#endif
#ifndef _USENTDLL2
#ifdef REDIRPRF
HOOKAPI(UINT HOOKFNC(GetPrivateProfileIntW)(LPCWSTR sect, LPCWSTR key, INT def, LPCWSTR iniFile), GetPrivateProfileIntW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileSectionW)(LPCWSTR sect, LPWSTR str, DWORD size, LPCWSTR iniFile), GetPrivateProfileSectionW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileSectionNamesW)(LPWSTR str, DWORD size, LPCWSTR iniFile), GetPrivateProfileSectionNamesW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileStringW)(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size, LPCWSTR iniFile), GetPrivateProfileStringW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(GetPrivateProfileStructW)(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile), GetPrivateProfileStructW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileSectionW)(LPCWSTR sect, LPCWSTR str, LPCWSTR iniFile), WritePrivateProfileSectionW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileStringW)(LPCWSTR sect, LPCWSTR key, LPCWSTR str, LPCWSTR iniFile), WritePrivateProfileStringW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileStructW)(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile), WritePrivateProfileStructW, wfsnsp);
HOOKAPI(UINT HOOKFNC(GetProfileIntW)(LPCWSTR sect, LPCWSTR key, INT def), GetProfileIntW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetProfileSectionW)(LPCWSTR sect, LPWSTR str, DWORD size), GetProfileSectionW, wfsnsp);
HOOKAPI(DWRD HOOKFNC(GetProfileStringW)(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size), GetProfileStringW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WriteProfileSectionW)(LPCWSTR sect, LPCWSTR str), WriteProfileSectionW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(WriteProfileStringW)(LPCWSTR sect, LPCWSTR key, LPCWSTR str), WriteProfileStringW, wfsnsp);
#endif
#endif
#ifdef WFSNOTIFY
#ifdef _HOOKWFS9x
HOOKAPI(HNDL HOOKFNC(FindFirstChangeNotificationA)(LPCSTR  pathName, BOOL watchTree, DWORD filter), FindFirstChangeNotificationA, wfsnsp);
#endif
HOOKAPI(HNDL HOOKFNC(FindFirstChangeNotificationW)(LPCWSTR pathName, BOOL watchTree, DWORD filter), FindFirstChangeNotificationW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(FindNextChangeNotification)(HANDLE hHandle), FindNextChangeNotification, wfsnsp);
HOOKAPI(BOOL HOOKFNC(FindCloseChangeNotification)(HANDLE hHandle), FindCloseChangeNotification, wfsnsp);
HOOKAPI(DWORD HOOKFNC(MsgWaitForMultipleObjects)(DWORD count, LPHANDLE pHandles, BOOL waitAll, DWORD msecs, DWORD wakeMask), MsgWaitForMultipleObjects, wfsnsp);
HOOKAPI(DWORD HOOKFNC(MsgWaitForMultipleObjectsEx)(DWORD count, LPHANDLE pHandles, DWORD msecs, DWORD wakeMask, DWORD flags), MsgWaitForMultipleObjectsEx, wfsnsp);
HOOKAPI(DWORD HOOKFNC(SignalObjectAndWait)(HANDLE hSignal, HANDLE hWaitOn, DWORD msecs, BOOL alert), SignalObjectAndWait, wfsnsp);
HOOKAPI(DWORD HOOKFNC(WaitForMultipleObjects)(DWORD count, CONST HANDLE *pHandles, BOOL waitAll, DWORD msecs), WaitForMultipleObjects, wfsnsp);
HOOKAPI(DWORD HOOKFNC(WaitForMultipleObjectsEx)(DWORD count, CONST HANDLE *pHandles, BOOL waitAll, DWORD msecs, BOOL alert), WaitForMultipleObjectsEx, wfsnsp);
HOOKAPI(DWORD HOOKFNC(WaitForSingleObject)(HANDLE hHandle, DWORD msecs), WaitForSingleObject, wfsnsp);
HOOKAPI(DWORD HOOKFNC(WaitForSingleObjectEx)(HANDLE hHandle, DWORD msecs, BOOL alert), WaitForSingleObjectEx, wfsnsp);
#endif
#ifdef _TGTVista
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(CreateDirectoryTransactedA)(LPCSTR  tmpltDir, LPCSTR  pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction), CreateDirectoryTransactedA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(RemoveDirectoryTransactedA)(LPCSTR  pathName, HANDLE hTransaction), RemoveDirectoryTransactedA, wfsnsp);
#endif
HOOKAPI(BOOL HOOKFNC(CreateDirectoryTransactedW)(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction), CreateDirectoryTransactedW, wfsnsp);
HOOKAPI(BOOL HOOKFNC(RemoveDirectoryTransactedW)(LPCWSTR pathName, HANDLE hTransaction), RemoveDirectoryTransactedW, wfsnsp);
HOOKAPI(HNDL HOOKFNC(FindFirstFileNameW)(LPCWSTR fileName, DWORD flags, DWORD* strLength, WCHAR* linkName), FindFirstFileNameW, wfsnsp);
#endif
#ifdef _HOOKWFS9x
HOOKAPI(HHOOK HOOKFNC(SetWindowsHookExA)(int type, HOOKPROC hookProc, HINSTANCE hModule, DWORD tid), SetWindowsHookExA, wfsnsp);
#endif
HOOKAPI(HHOOK HOOKFNC(SetWindowsHookExW)(int type, HOOKPROC hookProc, HINSTANCE hModule, DWORD tid), SetWindowsHookExW, wfsnsp);

// ----------------------------------------------------------------------------
bool IgnorePath  (LPCSTR  fulpath);
bool IgnorePath  (LPCWSTR fulpath);
bool RedirectPath(LPCSTR  func,    LPCSTR  pathIn,  LPSTR  pathOut, bool&  ignore, bool find, int action);
bool RedirectPath(LPCSTR  func,    LPCWSTR pathIn,  LPWSTR pathOut, bool&  ignore, bool find, int action);
bool UnChangePath(LPSTR   path,    bool    gmfnFix, DWORD  buflen,  DWORD& reqlen);
bool UnChangePath(LPWSTR  path,    bool    gmfnFix, DWORD  buflen,  DWORD& reqlen);
bool SkipWFSRedir(LPCSTR  fulpath, int     pathlen);
bool SkipWFSRedir(LPCWSTR fulpath, int     pathlen);
bool ValidatePath(LPCSTR  pathIn,  LPSTR   pathOut, bool   find,    bool   modify);
bool ValidatePath(LPCWSTR pathIn,  LPWSTR  pathOut, bool   find,    bool   modify);
bool VerifyPathNF(LPCSTR  pathIn,  LPSTR   pathOut, DWORD& err);
bool VerifyPathNF(LPCWSTR pathIn,  LPWSTR  pathOut, DWORD& err);
bool ValidateEnvP(LPCSTR  pathIn,  LPSTR   pathOut);
bool ValidateEnvP(LPCWSTR pathIn,  LPWSTR  pathOut);

// ----------------------------------------------------------------------------
int  __stdcall hookAddFontResourceA(LPCSTR  path);
int  __stdcall hookAddFontResourceW(LPCWSTR path);
HINS __stdcall hookShellExecuteA(HWND hWnd, LPCSTR  op, LPCSTR  fileName, LPCSTR  parms, LPCSTR  dir, int showCmd);
HINS __stdcall hookShellExecuteW(HWND hWnd, LPCWSTR op, LPCWSTR fileName, LPCWSTR parms, LPCWSTR dir, int showCmd);
BOOL __stdcall hookShellExecuteExA(SHELLEXECUTEINFOA* sei);
BOOL __stdcall hookShellExecuteExW(SHELLEXECUTEINFOW* sei);
#ifndef _USENTDLL2
int  __stdcall hookSHFileOperationA(SHFILEOPSTRUCTA* fileOp);
int  __stdcall hookSHFileOperationW(SHFILEOPSTRUCTW* fileOp);
DPTR __stdcall hookSHGetFileInfoA(LPCSTR  pathFolder, DWORD attrs, SHFILEINFOA* sfi, UINT sizefi, UINT flags);
DPTR __stdcall hookSHGetFileInfoW(LPCWSTR pathFolder, DWORD attrs, SHFILEINFOW* sfi, UINT sizefi, UINT flags);
HRES __stdcall hookSHGetFolderLocation(HWND hWnd, int folder, HANDLE hToken, DWORD resv, LPITEMIDLIST* pPIDL);
HRES __stdcall hookSHGetFolderPathA(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPSTR  pathFolder);
HRES __stdcall hookSHGetFolderPathW(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPWSTR pathFolder);
HRES __stdcall hookSHGetFolderPathAndSubDirA(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCSTR  subDir, LPSTR  path);
HRES __stdcall hookSHGetFolderPathAndSubDirW(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCWSTR subDir, LPWSTR path);
HRES __stdcall hookSHGetDataFromIDListA(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size);
HRES __stdcall hookSHGetDataFromIDListW(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size);
BOOL __stdcall hookSHGetPathFromIDListA(const ITEMIDLIST* pIDL, LPSTR  pathFolder);
BOOL __stdcall hookSHGetPathFromIDListW(const ITEMIDLIST* pIDL, LPWSTR pathFolder);
HRES __stdcall hookSHGetSpecialFolderLocation(HWND hWnd, int folder, LPITEMIDLIST* pPIDL);
HRES __stdcall hookSHGetSpecialFolderPathA(HWND hWnd, LPSTR  pathFolder, int folder, BOOL create);
HRES __stdcall hookSHGetSpecialFolderPathW(HWND hWnd, LPWSTR pathFolder, int folder, BOOL create);
#endif
#ifndef _USENTDLL2
BOOL __stdcall hookGetOpenFileNameA(LPOPENFILENAMEA pOFN);
BOOL __stdcall hookGetOpenFileNameW(LPOPENFILENAMEW pOFN);
BOOL __stdcall hookGetSaveFileNameA(LPOPENFILENAMEA pOFN);
BOOL __stdcall hookGetSaveFileNameW(LPOPENFILENAMEW pOFN);
INT  __stdcall hookGetExpandedNameA(LPSTR  source, LPSTR  buffer);
INT  __stdcall hookGetExpandedNameW(LPWSTR source, LPWSTR buffer);
INT  __stdcall hookLZOpenFileA(LPSTR  fileName, OFSTRUCT* OFStruct, WORD style);
INT  __stdcall hookLZOpenFileW(LPWSTR fileName, OFSTRUCT* OFStruct, WORD style);
BOOL __stdcall hookGetFileVersionInfoA(LPSTR  fileName, DWORD handle, DWORD len, VOID* data);
BOOL __stdcall hookGetFileVersionInfoW(LPWSTR fileName, DWORD handle, DWORD len, VOID* data);
BOOL __stdcall hookDecryptFileA(LPCSTR  fileName, DWORD resv);
BOOL __stdcall hookDecryptFileW(LPCWSTR fileName, DWORD resv);
BOOL __stdcall hookEncryptFileA(LPCSTR  fileName);
BOOL __stdcall hookEncryptFileW(LPCWSTR fileName);
#endif
BOOL __stdcall hookSetEnvironmentVariableA(LPCSTR  name, LPCSTR  value);
BOOL __stdcall hookSetEnvironmentVariableW(LPCWSTR name, LPCWSTR value);
#ifndef _USENTDLL2
HFIL __stdcall hook_lopen(LPCSTR  fileName, int access);
HFIL __stdcall hook_lcreat(LPCSTR fileName, int attr);
BOOL __stdcall hookCopyFileA(LPCSTR  oldFileName, LPCSTR  newFileName, BOOL failIfExists);
BOOL __stdcall hookCopyFileW(LPCWSTR oldFileName, LPCWSTR newFileName, BOOL failIfExists);
BOOL __stdcall hookCopyFileExA(LPCSTR  oldFileName, LPCSTR  newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags);
BOOL __stdcall hookCopyFileExW(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags);
BOOL __stdcall hookCreateDirectoryA(LPCSTR  pathName, SECURITY_ATTRIBUTES* sa);
BOOL __stdcall hookCreateDirectoryW(LPCWSTR pathName, SECURITY_ATTRIBUTES* sa);
BOOL __stdcall hookCreateDirectoryExA(LPCSTR  tmpltDir, LPCSTR  pathName, SECURITY_ATTRIBUTES* sa);
BOOL __stdcall hookCreateDirectoryExW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa);
HNDL __stdcall hookCreateFileA(LPCSTR  fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate);
HNDL __stdcall hookCreateFileW(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate);
BOOL __stdcall hookCreateHardLinkA(LPCSTR  linkName, LPCSTR  fileName, SECURITY_ATTRIBUTES* sa);
BOOL __stdcall hookCreateHardLinkW(LPCWSTR linkName, LPCWSTR fileName, SECURITY_ATTRIBUTES* sa);
BOOL __stdcall hookDeleteFileA(LPCSTR  fileName);
BOOL __stdcall hookDeleteFileW(LPCWSTR fileName);
#endif
#ifndef WFSNOTIFY
HNDL __stdcall hookFindFirstChangeNotificationA(LPCSTR  pathName, BOOL watchTree, DWORD filter);
HNDL __stdcall hookFindFirstChangeNotificationW(LPCWSTR pathName, BOOL watchTree, DWORD filter);
//BOOL __stdcall hookReadDirectoryChangesW(HANDLE hDir, LPVOID pBuffer, DWORD bufLen, BOOL watchTree, DWORD filter, LPDWORD pBytesRet, LPOVERLAPPED pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE pCompletionRoutine);
#endif
HNDL __stdcall hookFindFirstFileA(LPCSTR  fileName, WIN32_FIND_DATAA* findFileData);
HNDL __stdcall hookFindFirstFileW(LPCWSTR fileName, WIN32_FIND_DATAW* findFileData);
HNDL __stdcall hookFindFirstFileExA(LPCSTR  fileName, FINDEX_INFO_LEVELS fiil, VOID* findFileData, FINDEX_SEARCH_OPS fiso, VOID* searchFilter, DWORD addFlags);
HNDL __stdcall hookFindFirstFileExW(LPCWSTR fileName, FINDEX_INFO_LEVELS fiil, VOID* findFileData, FINDEX_SEARCH_OPS fiso, VOID* searchFilter, DWORD addFlags);
BOOL __stdcall hookFindNextFileA(HANDLE hFindFile, WIN32_FIND_DATAA* findFileData);
BOOL __stdcall hookFindNextFileW(HANDLE hFindFile, WIN32_FIND_DATAW* findFileData);
BOOL __stdcall hookFindClose(HANDLE hFindFile);
#ifndef _USENTDLL2
BOOL __stdcall hookGetBinaryTypeA(LPCSTR  fileName, DWORD* fileType);
BOOL __stdcall hookGetBinaryTypeW(LPCWSTR fileName, DWORD* fileType);
DWRD __stdcall hookGetCompressedFileSizeA(LPCSTR  fileName, DWORD* fileSizeHigh);
DWRD __stdcall hookGetCompressedFileSizeW(LPCWSTR fileName, DWORD* fileSizeHigh);
#endif
DWRD __stdcall hookGetCurrentDirectoryA(DWORD buflen, LPSTR  buffer);
DWRD __stdcall hookGetCurrentDirectoryW(DWORD buflen, LPWSTR buffer);
BOOL __stdcall hookGetDiskFreeSpaceExA(LPCSTR  dirName, ULARGE_INTEGER* freeBytes, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFree);
BOOL __stdcall hookGetDiskFreeSpaceExW(LPCWSTR dirName, ULARGE_INTEGER* freeBytes, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFree);
#ifndef _USENTDLL2
DWRD __stdcall hookGetFileAttributesA(LPCSTR  fileName);
DWRD __stdcall hookGetFileAttributesW(LPCWSTR fileName);
BOOL __stdcall hookGetFileAttributesExA(LPCSTR  fileName, GET_FILEEX_INFO_LEVELS gfil, VOID* fi);
BOOL __stdcall hookGetFileAttributesExW(LPCWSTR fileName, GET_FILEEX_INFO_LEVELS gfil, VOID* fi);
BOOL __stdcall hookGetFileSecurityA(LPCSTR  fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded);
BOOL __stdcall hookGetFileSecurityW(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded);
#endif
DWRD __stdcall hookGetFullPathNameA(LPCSTR  fileName, DWORD buflen, LPSTR  path, LPSTR*  filePart);
DWRD __stdcall hookGetFullPathNameW(LPCWSTR fileName, DWORD buflen, LPWSTR path, LPWSTR* filePart);
DWRD __stdcall hookGetLongPathNameA(LPCSTR  shortPath, LPSTR  longPath, DWORD buflen);
DWRD __stdcall hookGetLongPathNameW(LPCWSTR shortPath, LPWSTR longPath, DWORD buflen);
DWRD __stdcall hookGetModuleFileNameA(HMODULE hModule, LPSTR  fileName, DWORD size);
DWRD __stdcall hookGetModuleFileNameW(HMODULE hModule, LPWSTR fileName, DWORD size);
HMOD __stdcall hookGetModuleHandleA(LPCSTR  moduleName);
HMOD __stdcall hookGetModuleHandleW(LPCWSTR moduleName);
DWRD __stdcall hookGetShortPathNameA(LPCSTR  longPath, LPSTR  shortPath, DWORD buflen);
DWRD __stdcall hookGetShortPathNameW(LPCWSTR longPath, LPWSTR shortPath, DWORD buflen);
#ifndef _USENTDLL2
HINS __stdcall hookLoadLibraryA(LPCSTR  fileName);
HINS __stdcall hookLoadLibraryW(LPCWSTR fileName);
HINS __stdcall hookLoadLibraryExA(LPCSTR  fileName, HANDLE hFile, DWORD flags);
HINS __stdcall hookLoadLibraryExW(LPCWSTR fileName, HANDLE hFile, DWORD flags);
BOOL __stdcall hookMoveFileA(LPCSTR  oldFileName, LPCSTR  newFileName);
BOOL __stdcall hookMoveFileW(LPCWSTR oldFileName, LPCWSTR newFileName);
BOOL __stdcall hookMoveFileExA(LPCSTR  oldFileName, LPCSTR  newFileName, DWORD flags);
BOOL __stdcall hookMoveFileExW(LPCWSTR oldFileName, LPCWSTR newFileName, DWORD flags);
BOOL __stdcall hookMoveFileWithProgressA(LPCSTR  oldFileName, LPCSTR  newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags);
BOOL __stdcall hookMoveFileWithProgressW(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags);
HFIL __stdcall hookOpenFile(LPCSTR fileName, OFSTRUCT* ofs, UINT style);
BOOL __stdcall hookRemoveDirectoryA(LPCSTR  pathName);
BOOL __stdcall hookRemoveDirectoryW(LPCWSTR pathName);
BOOL __stdcall hookReplaceFileA(LPCSTR  newFileName, LPCSTR  oldFileName, LPCSTR  bakFileName, DWORD flags, LPVOID exclude, LPVOID resv);
BOOL __stdcall hookReplaceFileW(LPCWSTR newFileName, LPCWSTR oldFileName, LPCWSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv);
DWRD __stdcall hookSearchPathA(LPCSTR  path, LPCSTR  fileName, LPCSTR  ext, DWORD buflen, LPSTR  buffer, LPSTR*  filePart);
DWRD __stdcall hookSearchPathW(LPCWSTR path, LPCWSTR fileName, LPCWSTR ext, DWORD buflen, LPWSTR buffer, LPWSTR* filePart);
#endif
BOOL __stdcall hookSetCurrentDirectoryA(LPCSTR  pathName);
BOOL __stdcall hookSetCurrentDirectoryW(LPCWSTR pathName);
#ifndef _USENTDLL2
BOOL __stdcall hookSetFileAttributesA(LPCSTR  fileName, DWORD fileAttrs);
BOOL __stdcall hookSetFileAttributesW(LPCWSTR fileName, DWORD fileAttrs);
BOOL __stdcall hookSetFileSecurityA(LPCSTR  fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd);
BOOL __stdcall hookSetFileSecurityW(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd);
#ifdef REDIRPRF
UINT __stdcall hookGetPrivateProfileIntA(LPCSTR  sect, LPCSTR  key, INT def, LPCSTR  iniFile);
UINT __stdcall hookGetPrivateProfileIntW(LPCWSTR sect, LPCWSTR key, INT def, LPCWSTR iniFile);
DWRD __stdcall hookGetPrivateProfileSectionA(LPCSTR  sect, LPSTR  str, DWORD size, LPCSTR  iniFile);
DWRD __stdcall hookGetPrivateProfileSectionW(LPCWSTR sect, LPWSTR str, DWORD size, LPCWSTR iniFile);
DWRD __stdcall hookGetPrivateProfileSectionNamesA(LPSTR  str, DWORD size, LPCSTR  iniFile);
DWRD __stdcall hookGetPrivateProfileSectionNamesW(LPWSTR str, DWORD size, LPCWSTR iniFile);
DWRD __stdcall hookGetPrivateProfileStringA(LPCSTR  sect, LPCSTR  key, LPCSTR  def, LPSTR  str, DWORD size, LPCSTR  iniFile);
DWRD __stdcall hookGetPrivateProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size, LPCWSTR iniFile);
BOOL __stdcall hookGetPrivateProfileStructA(LPCSTR  sect, LPCSTR  key, VOID* pStruct, UINT size, LPCSTR  iniFile);
BOOL __stdcall hookGetPrivateProfileStructW(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile);
BOOL __stdcall hookWritePrivateProfileSectionA(LPCSTR  sect, LPCSTR  str, LPCSTR  iniFile);
BOOL __stdcall hookWritePrivateProfileSectionW(LPCWSTR sect, LPCWSTR str, LPCWSTR iniFile);
BOOL __stdcall hookWritePrivateProfileStringA(LPCSTR  sect, LPCSTR  key, LPCSTR  str, LPCSTR  iniFile);
BOOL __stdcall hookWritePrivateProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR str, LPCWSTR iniFile);
BOOL __stdcall hookWritePrivateProfileStructA(LPCSTR  sect, LPCSTR  key, VOID* pStruct, UINT size, LPCSTR  iniFile);
BOOL __stdcall hookWritePrivateProfileStructW(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile);
UINT __stdcall hookGetProfileIntA(LPCSTR  sect, LPCSTR  key, INT def);
UINT __stdcall hookGetProfileIntW(LPCWSTR sect, LPCWSTR key, INT def);
DWRD __stdcall hookGetProfileSectionA(LPCSTR  sect, LPSTR  str, DWORD size);
DWRD __stdcall hookGetProfileSectionW(LPCWSTR sect, LPWSTR str, DWORD size);
DWRD __stdcall hookGetProfileStringA(LPCSTR  sect, LPCSTR  key, LPCSTR  def, LPSTR  str, DWORD size);
DWRD __stdcall hookGetProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size);
BOOL __stdcall hookWriteProfileSectionA(LPCSTR  sect, LPCSTR  str);
BOOL __stdcall hookWriteProfileSectionW(LPCWSTR sect, LPCWSTR str);
BOOL __stdcall hookWriteProfileStringA(LPCSTR  sect, LPCSTR  key, LPCSTR  str);
BOOL __stdcall hookWriteProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR str);
#endif
#endif
#ifdef WFSNOTIFY
HNDL __stdcall hookFindFirstChangeNotificationA(LPCSTR  pathName, BOOL watchTree, DWORD filter);
HNDL __stdcall hookFindFirstChangeNotificationW(LPCWSTR pathName, BOOL watchTree, DWORD filter);
BOOL __stdcall hookFindNextChangeNotification(HANDLE hHandle);
BOOL __stdcall hookFindCloseChangeNotification(HANDLE hHandle);
DWORD __stdcall hookMsgWaitForMultipleObjects(DWORD count, LPHANDLE pHandles, BOOL waitAll, DWORD msecs, DWORD wakeMask);
DWORD __stdcall hookMsgWaitForMultipleObjectsEx(DWORD count, LPHANDLE pHandles, DWORD msecs, DWORD wakeMask, DWORD flags);
DWORD __stdcall hookSignalObjectAndWait(HANDLE hSignal, HANDLE hWaitOn, DWORD msecs, BOOL alert);
DWORD __stdcall hookWaitForMultipleObjects(DWORD count, CONST HANDLE *pHandles, BOOL waitAll, DWORD msecs);
DWORD __stdcall hookWaitForMultipleObjectsEx(DWORD count, CONST HANDLE *pHandles, BOOL waitAll, DWORD msecs, BOOL alert);
DWORD __stdcall hookWaitForSingleObject(HANDLE hHandle, DWORD msecs);
DWORD __stdcall hookWaitForSingleObjectEx(HANDLE hHandle, DWORD msecs, BOOL alert);
#endif
#ifdef _TGTVista
BOOL __stdcall hookCreateDirectoryTransactedA(LPCSTR  tmpltDir, LPCSTR  pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction);
BOOL __stdcall hookCreateDirectoryTransactedW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction);
BOOL __stdcall hookRemoveDirectoryTransactedA(LPCSTR  pathName, HANDLE hTransaction);
BOOL __stdcall hookRemoveDirectoryTransactedW(LPCWSTR pathName, HANDLE hTransaction);
HNDL __stdcall hookFindFirstFileNameW(LPCWSTR fileName, DWORD flags, DWORD* strLength, WCHAR* linkName);
#endif
HHOOK __stdcall hookSetWindowsHookExA(int type, HOOKPROC hookProc, HINSTANCE hModule, DWORD tid);
HHOOK __stdcall hookSetWindowsHookExW(int type, HOOKPROC hookProc, HINSTANCE hModule, DWORD tid);

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
PVOID hookFuncWFS[] =
{
	(PVOID)hookShellExecuteA,                  (PVOID)hookShellExecuteW,
	(PVOID)hookShellExecuteExA,                (PVOID)hookShellExecuteExW,
//	(PVOID)hookSHFileOperationA,               (PVOID)hookSHFileOperationW,
	(PVOID)hookSHGetFileInfoA,                 (PVOID)hookSHGetFileInfoW,
	(PVOID)hookSHGetFolderLocation,
	(PVOID)hookSHGetFolderPathA,               (PVOID)hookSHGetFolderPathW,
	(PVOID)hookSHGetFolderPathAndSubDirA,      (PVOID)hookSHGetFolderPathAndSubDirW,
	(PVOID)hookSHGetDataFromIDListA,           (PVOID)hookSHGetDataFromIDListW,
	(PVOID)hookSHGetPathFromIDListA,           (PVOID)hookSHGetPathFromIDListW,
	(PVOID)hookSHGetSpecialFolderLocation,
	(PVOID)hookSHGetSpecialFolderPathA,        (PVOID)hookSHGetSpecialFolderPathW,
//	(PVOID)hookGetOpenFileNameA,               (PVOID)hookGetOpenFileNameW,
//	(PVOID)hookGetSaveFileNameA,               (PVOID)hookGetSaveFileNameW,
	(PVOID)hookGetExpandedNameA,               (PVOID)hookGetExpandedNameW,
	(PVOID)hookLZOpenFileA,                    (PVOID)hookLZOpenFileW,
	(PVOID)hookGetFileVersionInfoA,            (PVOID)hookGetFileVersionInfoW,
	(PVOID)NULL,                               (PVOID)NULL,
	(PVOID)hookDecryptFileA,                   (PVOID)hookDecryptFileW,
	(PVOID)hookEncryptFileA,                   (PVOID)hookEncryptFileW,
	(PVOID)hookSetEnvironmentVariableA,        (PVOID)hookSetEnvironmentVariableW,
	(PVOID)hook_lopen,
	(PVOID)hook_lcreat,
	(PVOID)hookCopyFileA,                      (PVOID)hookCopyFileW,
	(PVOID)hookCopyFileExA,                    (PVOID)hookCopyFileExW,
	(PVOID)hookCreateDirectoryA,               (PVOID)hookCreateDirectoryW,
	(PVOID)hookCreateDirectoryExA,             (PVOID)hookCreateDirectoryExW,
	(PVOID)hookCreateFileA,                    (PVOID)hookCreateFileW,
//	(PVOID)hookCreateHardLinkA,                (PVOID)hookCreateHardLinkW,
	(PVOID)hookDeleteFileA,                    (PVOID)hookDeleteFileW,
	(PVOID)hookFindFirstChangeNotificationA,   (PVOID)hookFindFirstChangeNotificationW,
	(PVOID)hookFindFirstFileA,                 (PVOID)hookFindFirstFileW,
	(PVOID)hookFindFirstFileExA,               (PVOID)hookFindFirstFileExW,
	(PVOID)hookFindNextFileA,                  (PVOID)hookFindNextFileW,
	(PVOID)hookFindClose,
	(PVOID)hookGetBinaryTypeA,                 (PVOID)hookGetBinaryTypeW,
	(PVOID)hookGetCompressedFileSizeA,         (PVOID)hookGetCompressedFileSizeW,
	(PVOID)hookGetCurrentDirectoryA,           (PVOID)hookGetCurrentDirectoryW,
	(PVOID)hookGetDiskFreeSpaceExA,            (PVOID)hookGetDiskFreeSpaceExW,
	(PVOID)hookGetFileAttributesA,             (PVOID)hookGetFileAttributesW,
	(PVOID)hookGetFileAttributesExA,           (PVOID)hookGetFileAttributesExW,
	(PVOID)hookGetFileSecurityA,               (PVOID)hookGetFileSecurityW,
	(PVOID)hookGetFullPathNameA,               (PVOID)hookGetFullPathNameW,
	(PVOID)hookGetLongPathNameA,               (PVOID)hookGetLongPathNameW,
	(PVOID)hookGetModuleFileNameA,             (PVOID)hookGetModuleFileNameW,
	(PVOID)hookGetShortPathNameA,              (PVOID)hookGetShortPathNameW,
	(PVOID)hookLoadLibraryA,                   (PVOID)hookLoadLibraryW,
	(PVOID)hookLoadLibraryExA,                 (PVOID)hookLoadLibraryExW,
	(PVOID)hookMoveFileA,                      (PVOID)hookMoveFileW,
	(PVOID)hookMoveFileExA,                    (PVOID)hookMoveFileExW,
	(PVOID)hookMoveFileWithProgressA,          (PVOID)hookMoveFileWithProgressW,
	(PVOID)hookOpenFile,
	(PVOID)hookRemoveDirectoryA,               (PVOID)hookRemoveDirectoryW,
//	(PVOID)hookReplaceFileA,                   (PVOID)hookReplaceFileW,
	(PVOID)hookSearchPathA,                    (PVOID)hookSearchPathW,
	(PVOID)hookSetCurrentDirectoryA,           (PVOID)hookSetCurrentDirectoryW,
	(PVOID)hookSetFileAttributesA,             (PVOID)hookSetFileAttributesW,
	(PVOID)hookSetFileSecurityA,               (PVOID)hookSetFileSecurityW,
	(PVOID)hookGetPrivateProfileIntA,          (PVOID)hookGetPrivateProfileIntW,
	(PVOID)hookGetPrivateProfileSectionA,      (PVOID)hookGetPrivateProfileSectionW,
	(PVOID)hookGetPrivateProfileSectionNamesA, (PVOID)hookGetPrivateProfileSectionNamesW,
	(PVOID)hookGetPrivateProfileStringA,       (PVOID)hookGetPrivateProfileStringW,
	(PVOID)hookGetPrivateProfileStructA,       (PVOID)hookGetPrivateProfileStructW,
	(PVOID)hookWritePrivateProfileSectionA,    (PVOID)hookWritePrivateProfileSectionW,
	(PVOID)hookWritePrivateProfileStringA,     (PVOID)hookWritePrivateProfileStringW,
	(PVOID)hookWritePrivateProfileStructA,     (PVOID)hookWritePrivateProfileStructW,
	(PVOID)hookGetProfileIntA,                 (PVOID)hookGetProfileIntW,
	(PVOID)hookGetProfileSectionA,             (PVOID)hookGetProfileSectionW,
	(PVOID)hookGetProfileStringA,              (PVOID)hookGetProfileStringW,
	(PVOID)hookWriteProfileSectionA,           (PVOID)hookWriteProfileSectionW,
	(PVOID)hookWriteProfileStringA,            (PVOID)hookWriteProfileStringW,
};

PVOID* apifFuncWFS[] =
{
	(PVOID*)&apifShellExecuteA,                  (PVOID*)&apifShellExecuteW,
	(PVOID*)&apifShellExecuteExA,                (PVOID*)&apifShellExecuteExW,
//	(PVOID*)&apifSHFileOperationA,               (PVOID*)&apifSHFileOperationW,
	(PVOID*)&apifSHGetFileInfoA,                 (PVOID*)&apifSHGetFileInfoW,
	(PVOID*)&apifSHGetFolderLocation,
	(PVOID*)&apifSHGetFolderPathA,               (PVOID*)&apifSHGetFolderPathW,
	(PVOID*)&apifSHGetFolderPathAndSubDirA,      (PVOID*)&apifSHGetFolderPathAndSubDirW,
	(PVOID*)&apifSHGetDataFromIDListA,           (PVOID*)&apifSHGetDataFromIDListW,
	(PVOID*)&apifSHGetPathFromIDListA,           (PVOID*)&apifSHGetPathFromIDListW,
	(PVOID*)&apifSHGetSpecialFolderLocation,
	(PVOID*)&apifSHGetSpecialFolderPathA,        (PVOID*)&apifSHGetSpecialFolderPathW,
//	(PVOID*)&apifGetOpenFileNameA,               (PVOID*)&apifGetOpenFileNameW,
//	(PVOID*)&apifGetSaveFileNameA,               (PVOID*)&apifGetSaveFileNameW,
	(PVOID*)&apifGetExpandedNameA,               (PVOID*)&apifGetExpandedNameW,
	(PVOID*)&apifLZOpenFileA,                    (PVOID*)&apifLZOpenFileW,
	(PVOID*)&apifGetFileVersionInfoA,            (PVOID*)&apifGetFileVersionInfoW,
	(PVOID*)&apifDecryptFileA,                   (PVOID*)&apifDecryptFileW,
	(PVOID*)&apifEncryptFileA,                   (PVOID*)&apifEncryptFileW,
	(PVOID*)&apifSetEnvironmentVariableA,        (PVOID*)&apifSetEnvironmentVariableW,
	(PVOID*)&apif_lopen,
	(PVOID*)&apif_lcreat,
	(PVOID*)&apifCopyFileA,                      (PVOID*)&apifCopyFileW,
	(PVOID*)&apifCopyFileExA,                    (PVOID*)&apifCopyFileExW,
	(PVOID*)&apifCreateDirectoryA,               (PVOID*)&apifCreateDirectoryW,
	(PVOID*)&apifCreateDirectoryExA,             (PVOID*)&apifCreateDirectoryExW,
	(PVOID*)&apifCreateFileA,                    (PVOID*)&apifCreateFileW,
//	(PVOID*)&apifCreateHardLinkA,                (PVOID*)&apifCreateHardLinkW,
	(PVOID*)&apifDeleteFileA,                    (PVOID*)&apifDeleteFileW,
	(PVOID*)&apifFindFirstChangeNotificationA,   (PVOID*)&apifFindFirstChangeNotificationW,
	(PVOID*)&apifFindFirstFileA,                 (PVOID*)&apifFindFirstFileW,
	(PVOID*)&apifFindFirstFileExA,               (PVOID*)&apifFindFirstFileExW,
	(PVOID*)&apifFindNextFileA,                  (PVOID*)&apifFindNextFileW,
	(PVOID*)&apifFindClose,
	(PVOID*)&apifGetBinaryTypeA,                 (PVOID*)&apifGetBinaryTypeW,
	(PVOID*)&apifGetCompressedFileSizeA,         (PVOID*)&apifGetCompressedFileSizeW,
	(PVOID*)&apifGetCurrentDirectoryA,           (PVOID*)&apifGetCurrentDirectoryW,
	(PVOID*)&apifGetDiskFreeSpaceExA,            (PVOID*)&apifGetDiskFreeSpaceExW,
	(PVOID*)&apifGetFileAttributesA,             (PVOID*)&apifGetFileAttributesW,
	(PVOID*)&apifGetFileAttributesExA,           (PVOID*)&apifGetFileAttributesExW,
	(PVOID*)&apifGetFileSecurityA,               (PVOID*)&apifGetFileSecurityW,
	(PVOID*)&apifGetFullPathNameA,               (PVOID*)&apifGetFullPathNameW,
	(PVOID*)&apifGetLongPathNameA,               (PVOID*)&apifGetLongPathNameW,
	(PVOID*)&apifGetModuleFileNameA,             (PVOID*)&apifGetModuleFileNameW,
	(PVOID*)&apifGetShortPathNameA,              (PVOID*)&apifGetShortPathNameW,
	(PVOID*)&apifLoadLibraryA,                   (PVOID*)&apifLoadLibraryW,
	(PVOID*)&apifLoadLibraryExA,                 (PVOID*)&apifLoadLibraryExW,
	(PVOID*)&apifMoveFileA,                      (PVOID*)&apifMoveFileW,
	(PVOID*)&apifMoveFileExA,                    (PVOID*)&apifMoveFileExW,
	(PVOID*)&apifMoveFileWithProgressA,          (PVOID*)&apifMoveFileWithProgressW,
	(PVOID*)&apifOpenFile,
	(PVOID*)&apifRemoveDirectoryA,               (PVOID*)&apifRemoveDirectoryW,
//	(PVOID*)&apifReplaceFileA,                   (PVOID*)&apifReplaceFileW,
	(PVOID*)&apifSetCurrentDirectoryA,           (PVOID*)&apifSetCurrentDirectoryW,
	(PVOID*)&apifSetFileAttributesA,             (PVOID*)&apifSetFileAttributesW,
	(PVOID*)&apifSetFileSecurityA,               (PVOID*)&apifSetFileSecurityW,
	(PVOID*)&apifGetPrivateProfileIntA,          (PVOID*)&apifGetPrivateProfileIntW,
	(PVOID*)&apifGetPrivateProfileSectionA,      (PVOID*)&apifGetPrivateProfileSectionW,
	(PVOID*)&apifGetPrivateProfileSectionNamesA, (PVOID*)&apifGetPrivateProfileSectionNamesW,
	(PVOID*)&apifGetPrivateProfileStringA,       (PVOID*)&apifGetPrivateProfileStringW,
	(PVOID*)&apifGetPrivateProfileStructA,       (PVOID*)&apifGetPrivateProfileStructW,
	(PVOID*)&apifWritePrivateProfileSectionA,    (PVOID*)&apifWritePrivateProfileSectionW,
	(PVOID*)&apifWritePrivateProfileStringA,     (PVOID*)&apifWritePrivateProfileStringW,
	(PVOID*)&apifWritePrivateProfileStructA,     (PVOID*)&apifWritePrivateProfileStructW,
	(PVOID*)&apifGetProfileIntA,                 (PVOID*)&apifGetProfileIntW,
	(PVOID*)&apifGetProfileSectionA,             (PVOID*)&apifGetProfileSectionW,
	(PVOID*)&apifGetProfileStringA,              (PVOID*)&apifGetProfileStringW,
	(PVOID*)&apifWriteProfileSectionA,           (PVOID*)&apifWriteProfileSectionW,
	(PVOID*)&apifWriteProfileStringA,            (PVOID*)&apifWriteProfileStringW,
};

#ifdef _LOGBUILD
#ifdef REDIRPRF
	bool hookWFS[] = { true,  true  };
#else
	bool hookWFS[] = { true,  false };
#endif
#else
#ifdef REDIRPRF
	bool hookWFS[] = { false, true  };
#else
	bool hookWFS[] = { false, false };
#endif
#endif

#endif // _USEJPEMCH

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetWFSA();
void SetWFSFonts(bool add);

astringsA gWFSIncludesA, gWFSExcludesA, gWFSIgnoresA;
wstringsA gWFSIncludesW, gWFSExcludesW, gWFSIgnoresW;

#ifdef _JPEANSI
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

	#ifdef _LOGBUILD
	SetPrfA(skipIni, "Filesystem", false, gregprf2A, gPipeData.redirWFS, gwfsprf1A, gwfsprf2A, gportwfsA, gWFSExcludesA, gWFSIncludesA, gWFSIgnoresA, gproflogA);
	#else
	SetPrfA(skipIni, "Filesystem", false, gregprf2A, gPipeData.redirWFS, gwfsprf1A, gwfsprf2A, gportwfsA, gWFSExcludesA, gWFSIncludesA, gWFSIgnoresA);
	#endif

	SetWFSA();

	InitMakeListW(gWFSExcludesA, gWFSExcludesW);
	InitMakeListW(gWFSIncludesA, gWFSIncludesW);
	InitMakeListW(gWFSIgnoresA,  gWFSIgnoresW);
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void Init(bool skipIni, pipeData& pipedata)
{
	#if PIPEVERS == PIPEVERS1 || PIPEVERS == PIPEVERS3 || PIPEVERS == PIPEVERS4
	strcpy(gwfsprf1A, gPipeData.wfsIni);
	strcpy(gwfsprf2A, gPipeData.wfsIni);
	strcpy(gportwfsA, gPipeData.wfsDat);
	#endif
	#if PIPEVERS == PIPEVERS5
	strcpy(gwfsprf1A, WCharToChar(gPipeData.wfsIni).c_str());
	strcpy(gwfsprf2A, WCharToChar(gPipeData.wfsIni).c_str());
	strcpy(gportwfsA, WCharToChar(gPipeData.wfsDat).c_str());
	wcscpy(gwfsprf1W, gPipeData.wfsIni);
	wcscpy(gwfsprf2W, gPipeData.wfsIni);
	wcscpy(gportwfsW, gPipeData.wfsDat);
	#endif
	#if PIPEVERS == PIPEVERS2
	strcpy(gwfsprf1A, gPipeData.paths+gPipeData.wfsIni);
	strcpy(gwfsprf2A, gPipeData.paths+gPipeData.wfsIni);
	strcpy(gportwfsA, gPipeData.paths+gPipeData.wfsDat);
	#endif

	#ifdef _LOGBUILD
	SetPrfA(skipIni, L"Filesystem", false, gregprf2W, gPipeData.redirWFS, gwfsprf1W, gwfsprf2W, gportwfsW, gWFSExcludesA, gWFSIncludesA, gWFSIgnoresA, gproflogW);
	#else
	SetPrfA(skipIni, L"Filesystem", false, gregprf2W, gPipeData.redirWFS, gwfsprf1W, gwfsprf2W, gportwfsW, gWFSExcludesA, gWFSIncludesA, gWFSIgnoresA);
	#endif

	SetWFSA();

	InitMakeListW(gWFSExcludesA, gWFSExcludesW);
	InitMakeListW(gWFSIncludesA, gWFSIncludesW);
	InitMakeListW(gWFSIgnoresA,  gWFSIgnoresW);
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void InitChk(castringsA& list, bool chkif0, bool& all, bool& some)
{
	all  = chkif0 ? list.size() == 0 : list.size() == 1 && list[0] == "*";
	some = list.size() > 0;
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void InitChk(cwstringsA& list, bool chkif0, bool& all, bool& some)
{
	all  = chkif0 ? list.size() == 0 : list.size() == 1 && list[0] == L"*";
	some = list.size() > 0;
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void InitLogSpecials(castring& ttl, astrings& log);

// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, astrings& log, bool skipIni)
{
	CHAR msg[1024], *yes = "yes", *no = "no";

	log.push_back("-- File system");
	sprintf(msg,  "   Use:               %s",   pipedata.redirWFS  ? yes : no);
	log.push_back(msg);
	sprintf(msg,  "   Exclude app dir:   %s",   pipedata.excAppDir ? yes : no);
	log.push_back(msg);
	sprintf(msg,  "   Browse w/real wfs: %s",   pipedata.wfsMerge  ? yes : no);
	log.push_back(msg);
	sprintf(msg,  "   PipeData ini:      %s",   pipedata.wfsIni);
	log.push_back(msg);
	sprintf(msg,  "   PipeData dir:      %s",   pipedata.wfsDat);
	log.push_back(msg);
	sprintf(msg,  "   Override ini1:     %s%s", gwfsprf1A, skipIni ? " <in shared memory>" : "");
	log.push_back(msg);
	sprintf(msg,  "   Override ini2:     %s%s", gwfsprf2A, skipIni ? " <in shared memory>" : "");
	log.push_back(msg);
	sprintf(msg,  "   Override dir:      %s",   gportwfsA);
	log.push_back(msg);

	bool    incall  = true;
	bool    excall  = false;
	bool    incsome = false;
	bool    excsome = false;
	bool    ignsome = gWFSIgnoresA.size() > 0;
	astring incttl  = "Paths redirected";
	astring excttl  = "Not redirected";
	astring ignttl  = "Ignored";
	astring incmsg  = "<everything except \"" + excttl + "\">";
	astring excmsg  = "<everything except \"" + incttl + "\">";

	InitChk(gWFSIncludesA, true,  incall, incsome);
	InitChk(gWFSExcludesA, false, excall, excsome);

	if( incall && !incsome && excall ) incall = false;

	prt::InitLog(incttl+": ", incmsg, gWFSIncludesA, incall, incsome, log);
	prt::InitLog(excttl+": ", excmsg, gWFSExcludesA, excall, excsome, log);
	prt::InitLog(ignttl+": ", "",     gWFSIgnoresA,  false,  ignsome, log);

	InitLogSpecials("Dirs to redir: ", log);
	log.push_back("\n");
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void InitLogSpecials(cwstring& ttl, wstrings& log);

// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, wstrings& log, bool skipIni)
{
	WCHAR msg[1024], *yes = L"yes", *no = L"no";

	log.push_back(L"-- File system");
	swprintf(msg, L"   Use:               %s",   pipedata.redirWFS  ? yes : no);
	log.push_back(msg);
	swprintf(msg, L"   Exclude app dir:   %s",   pipedata.excAppDir ? yes : no);
	log.push_back(msg);
	swprintf(msg, L"   Browse w/real wfs: %s",   pipedata.wfsMerge  ? yes : no);
	log.push_back(msg);
	swprintf(msg, L"   PipeData ini:      %s",   pipedata.wfsIni);
	log.push_back(msg);
	swprintf(msg, L"   PipeData dir:      %s",   pipedata.wfsDat);
	log.push_back(msg);
	swprintf(msg, L"   Override ini1:     %s%s", gwfsprf1W, skipIni ? L" <in shared memory>" : L"");
	log.push_back(msg);
	swprintf(msg, L"   Override ini2:     %s%s", gwfsprf2W, skipIni ? L" <in shared memory>" : L"");
	log.push_back(msg);
	swprintf(msg, L"   Override dir:      %s",   gportwfsW);
	log.push_back(msg);

	bool    incall  = true;
	bool    excall  = false;
	bool    incsome = false;
	bool    excsome = false;
	bool    ignsome = gWFSIgnoresA.size() > 0;
	wstring incttl  = L"Paths redirected";
	wstring excttl  = L"Not redirected";
	wstring ignttl  = L"Ignored";
	wstring incmsg  = L"<everything except \"" + excttl + L"\">";
	wstring excmsg  = L"<everything except \"" + incttl + L"\">";

	InitChk(gWFSIncludesW, true,  incall, incsome);
	InitChk(gWFSExcludesW, false, excall, excsome);

	if( incall && !incsome && excall ) incall = false;

	prt::InitLog(incttl+L": ", incmsg, gWFSIncludesW, incall, incsome, log);
	prt::InitLog(excttl+L": ", excmsg, gWFSExcludesW, excall, excsome, log);
	prt::InitLog(ignttl+L": ", L"",    gWFSIgnoresW,  false,  ignsome, log);

	InitLogSpecials(L"Dirs to redir: ", log);
	log.push_back(L"\n");
}

#endif // _JPEANSI
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int HookAPIs(bool winNT)
{
	int hooks = 0;
//	if( SIZEOF(dllpFuncWFS) == SIZEOF(nameFuncWFS) == SIZEOF(hookFuncWFS) == SIZEOF(apifFuncWFS) )
	if( SIZEOF(hookFuncWFS) == SIZEOF(apifFuncWFS) )
	{
		for( int h = 0; h < SIZEOF(hookFuncWFS); h++ )
		{
//			if( dllpFuncWFS[h] && nameFuncWFS[h] && hookFuncWFS[h] && apifFuncWFS[h] )
			if( hookFuncWFS[h] && apifFuncWFS[h] )
			{
//				if( MakeHook(nameFuncWFS[h]) )
//					HookAPI (dllpFuncWFS[h], nameFuncWFS[h], hookFuncWFS[h], apifFuncWFS[h], MCHFLAGS);
					HookAPI ("kernel32.dll", "namesFuncWFS", hookFuncWFS[h], apifFuncWFS[h], MCHFLAGS);
				hooks++;
			}
		}
	}

	return hooks;
}

int UnHookAPIs(bool winNT)
{
	int hooks = 0;
//	if( SIZEOF(nameFuncWFS) == SIZEOF(hookFuncWFS) == SIZEOF(apifFuncWFS) )
	if( SIZEOF(hookFuncWFS) == SIZEOF(apifFuncWFS) )
	{
		for( int h = 0; h < SIZEOF(hookFuncWFS); h++ )
		{
//			if( nameFuncWFS[h] && hookFuncWFS[h] && apifFuncWFS[h] )
			if( hookFuncWFS[h] && apifFuncWFS[h] )
			{
//				if( MakeHook (nameFuncWFS[h]) )
					UnhookAPI(apifFuncWFS[h]);
				hooks++;
			}
		}
	}

	return hooks;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void HookAPIs(bool winNT, bool hookNT, HMODULE hKernel, bool init)
{
#ifdef _USEJPEMCH
	JPEHookWFS(hookFuncWFS, apifFuncWFS, hookWFS);
#else
#ifdef _HOOKWFS9x
	GDIHKMD(AddFontResourceA, NULL, true, init);
	SHLHKMD(ShellExecuteA, NULL, true, init);
	SHLHKMD(ShellExecuteExA, NULL, true, init);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
//	SHLHKMD(SHFileOperationA, NULL, true, init);
	SHLHKMD(SHGetFileInfoA, NULL, true, init);
	SHLHKMD(SHGetDataFromIDListA, NULL, true, init);
	SHLHKMD(SHGetPathFromIDListA, NULL, true, init);
	SHLHKMD(SHGetSpecialFolderPathA, NULL, true, init);
	}
#endif
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
//	DLGHKMD(GetOpenFileNameA, NULL, true, init);
//	DLGHKMD(GetSaveFileNameA, NULL, true, init);
	LZWHKMD(GetExpandedNameA, NULL, true, init);
	LZWHKMD(LZOpenFileA, NULL, true, init);
	VERHKMD(GetFileVersionInfoA, NULL, true, init);
	}
#endif
	KERHKMD(SetEnvironmentVariableA, NULL, true, init);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	KERHKMD(_lopen, NULL, true, init);
	KERHKMD(_lcreat, NULL, true, init);
	KERHKMD(CopyFileA, NULL, true, init);
	KERHKMD(CreateDirectoryA, NULL, true, init);
	KERHKMD(CreateDirectoryExA, NULL, true, init);
	KERHKMD(CreateFileA, NULL, true, init);
	KERHKMD(DeleteFileA, NULL, true, init);
	}
#endif
#ifndef WFSNOTIFY
	KERHKMD(FindFirstChangeNotificationA, NULL, true, init);
#endif
	KERHKMD(FindFirstFileA, NULL, true, init);
	KERHKMD(FindNextFileA, NULL, true, init);
	KERHKMD(GetCurrentDirectoryA, NULL, true, init);
	KERHKMD(GetDiskFreeSpaceExA, NULL, true, init);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	KERHKMD(GetFileAttributesA, NULL, true, init);
	KERHKMD(GetFileAttributesExA, NULL, true, init);
	}
#endif
	KERHKMD(GetFullPathNameA, NULL, true, init);
	KERHKMD(GetLongPathNameA, NULL, true, init);
	KERHKMD(GetModuleFileNameA, NULL, true, init);
	KERHKMD(GetModuleHandleA, NULL, true, init);
	KERHKMD(GetShortPathNameA, NULL, true, init);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	KERHKMD(LoadLibraryA, NULL, true, init);
	KERHKMD(LoadLibraryExA, NULL, true, init);
	KERHKMD(MoveFileA, NULL, true, init);
	KERHKMD(OpenFile, NULL, true, init);
	KERHKMD(RemoveDirectoryA, NULL, true, init);
	KERHKMD(SearchPathA, NULL, true, init);
	}
#endif
	KERHKMD(SetCurrentDirectoryA, NULL, true, init);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	KERHKMD(SetFileAttributesA, NULL, true, init);
#ifdef REDIRPRF
	KERHKMD(GetPrivateProfileIntA, NULL, true, init);
	KERHKMD(GetPrivateProfileSectionA, NULL, true, init);
	KERHKMD(GetPrivateProfileSectionNamesA, NULL, true, init);
	KERHKMD(GetPrivateProfileStringA, NULL, true, init);
	KERHKMD(GetPrivateProfileStructA, NULL, true, init);
	KERHKMD(WritePrivateProfileSectionA, NULL, true, init);
	KERHKMD(WritePrivateProfileStringA, NULL, true, init);
	KERHKMD(WritePrivateProfileStructA, NULL, true, init);
	KERHKMD(GetProfileIntA, NULL, true, init);
	KERHKMD(GetProfileSectionA, NULL, true, init);
	KERHKMD(GetProfileStringA, NULL, true, init);
	KERHKMD(WriteProfileSectionA, NULL, true, init);
	KERHKMD(WriteProfileStringA, NULL, true, init);
#endif
	}
#endif
#endif // _HOOKWFS9x
	KERHKMD(FindClose, NULL, true, init);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	SHLHKMD(SHGetSpecialFolderLocation, NULL, true, init);
	}
#endif
#ifdef _HOOKWFS9x
	USRHKMD(SetWindowsHookExA, NULL, true, init);
#endif
	if( winNT )
	{
	GDIHKMD(AddFontResourceW, NULL, true, init);
	SHLHKMD(ShellExecuteW, NULL, true, init);
	SHLHKMD(ShellExecuteExW, NULL, true, init);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	SHLHKMD(SHGetFolderPathA, NULL, true, init);
	SHLHKMD(SHGetFolderPathAndSubDirA, NULL, true, init);
#endif
//	SHLHKMD(SHFileOperationW, NULL, true, init);
	SHLHKMD(SHGetFileInfoW, NULL, true, init);
	SHLHKMD(SHGetFolderLocation, NULL, true, init);
	SHLHKMD(SHGetFolderPathW, NULL, true, init);
	SHLHKMD(SHGetFolderPathAndSubDirW, NULL, true, init);
	SHLHKMD(SHGetDataFromIDListW, NULL, true, init);
	SHLHKMD(SHGetPathFromIDListW, NULL, true, init);
	SHLHKMD(SHGetSpecialFolderPathW, NULL, true, init);
	}
#endif
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ADVHKMD(DecryptFileA, NULL, true, init);
	ADVHKMD(EncryptFileA, NULL, true, init);
#endif
//	DLGHKMD(GetOpenFileNameW, NULL, true, init);
//	DLGHKMD(GetSaveFileNameW, NULL, true, init);
	LZWHKMD(GetExpandedNameW, NULL, true, init);
	LZWHKMD(LZOpenFileW, NULL, true, init);
	VERHKMD(GetFileVersionInfoW, NULL, true, init);
	ADVHKMD(DecryptFileW, NULL, true, init);
	ADVHKMD(EncryptFileW, NULL, true, init);
	}
#endif
	KERHKMD(SetEnvironmentVariableW, NULL, true, init);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	KERHKMD(CopyFileExA, NULL, true, init);
//	KERHKMD(CreateHardLinkA, NULL, true, init);
#endif
	KERHKMD(CopyFileW, NULL, true, init);
	KERHKMD(CopyFileExW, NULL, true, init);
	KERHKMD(CreateDirectoryW, NULL, true, init);
	KERHKMD(CreateDirectoryExW, NULL, true, init);
	KERHKMD(CreateFileW, NULL, true, init);
//	KERHKMD(CreateHardLinkW, NULL, true, init);
	KERHKMD(DeleteFileW, NULL, true, init);
	}
#endif
#ifndef WFSNOTIFY
	KERHKMD(FindFirstChangeNotificationW, NULL, true, init);
//	KERHKMD(ReadDirectoryChangesW, NULL, true, init);
#endif
#ifdef _HOOKWFS9x
	KERHKMD(FindFirstFileExA, NULL, true, init);
#endif
	KERHKMD(FindFirstFileW, NULL, true, init);
	KERHKMD(FindFirstFileExW, NULL, true, init);
	KERHKMD(FindNextFileW, NULL, true, init);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	KERHKMD(GetBinaryTypeA, NULL, true, init);
	KERHKMD(GetCompressedFileSizeA, NULL, true, init);
#endif
	KERHKMD(GetBinaryTypeW, NULL, true, init);
	KERHKMD(GetCompressedFileSizeW, NULL, true, init);
	}
#endif
	KERHKMD(GetCurrentDirectoryW, NULL, true, init);
	KERHKMD(GetDiskFreeSpaceExW, NULL, true, init);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ADVHKMD(GetFileSecurityA, NULL, true, init);
#endif
	KERHKMD(GetFileAttributesW, NULL, true, init);
	KERHKMD(GetFileAttributesExW, NULL, true, init);
	ADVHKMD(GetFileSecurityW, NULL, true, init);
	}
#endif
	KERHKMD(GetFullPathNameW, NULL, true, init);
	KERHKMD(GetLongPathNameW, NULL, true, init);
	KERHKMD(GetModuleFileNameW, NULL, true, init);
	KERHKMD(GetModuleHandleW, NULL, true, init);
	KERHKMD(GetShortPathNameW, NULL, true, init);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	KERHKMD(MoveFileExA, NULL, true, init);
	KERHKMD(MoveFileWithProgressA, NULL, true, init);
//	KERHKMD(ReplaceFileA, NULL, true, init);
#endif
	KERHKMD(LoadLibraryW, NULL, true, init);
	KERHKMD(LoadLibraryExW, NULL, true, init);
	KERHKMD(MoveFileW, NULL, true, init);
	KERHKMD(MoveFileExW, NULL, true, init);
	KERHKMD(MoveFileWithProgressW, NULL, true, init);
	KERHKMD(RemoveDirectoryW, NULL, true, init);
//	KERHKMD(ReplaceFileW, NULL, true, init);
	KERHKMD(SearchPathW, NULL, true, init);
	}
#endif
	KERHKMD(SetCurrentDirectoryW, NULL, true, init);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ADVHKMD(SetFileSecurityA, NULL, true, init);
#endif
	KERHKMD(SetFileAttributesW, NULL, true, init);
	ADVHKMD(SetFileSecurityW, NULL, true, init);
#ifdef REDIRPRF
	KERHKMD(GetPrivateProfileIntW, NULL, true, init);
	KERHKMD(GetPrivateProfileSectionW, NULL, true, init);
	KERHKMD(GetPrivateProfileSectionNamesW, NULL, true, init);
	KERHKMD(GetPrivateProfileStringW, NULL, true, init);
	KERHKMD(GetPrivateProfileStructW, NULL, true, init);
	KERHKMD(WritePrivateProfileSectionW, NULL, true, init);
	KERHKMD(WritePrivateProfileStringW, NULL, true, init);
	KERHKMD(WritePrivateProfileStructW, NULL, true, init);
	KERHKMD(GetProfileIntW, NULL, true, init);
	KERHKMD(GetProfileSectionW, NULL, true, init);
	KERHKMD(GetProfileStringW, NULL, true, init);
	KERHKMD(WriteProfileSectionW, NULL, true, init);
	KERHKMD(WriteProfileStringW, NULL, true, init);
#endif
	}
#endif
#ifdef WFSNOTIFY
#ifdef _HOOKWFS9x
	KERHKMD(FindFirstChangeNotificationA, hKernel, true, init);
#endif
	KERHKMD(FindFirstChangeNotificationW, hKernel, true, init);
	KERHKMD(FindNextChangeNotification, hKernel, true, init);
	KERHKMD(FindCloseChangeNotification, hKernel, true, init);
	KERHKMD(MsgWaitForMultipleObjects, hKernel, true, init);
	KERHKMD(MsgWaitForMultipleObjectsEx, hKernel, true, init);
	KERHKMD(SignalObjectAndWait, hKernel, true, init);
	KERHKMD(WaitForMultipleObjects, hKernel, true, init);
	KERHKMD(WaitForMultipleObjectsEx, hKernel, true, init);
	KERHKMD(WaitForSingleObject, hKernel, true, init);
	KERHKMD(WaitForSingleObjectEx, hKernel, true, init);
#endif
#ifdef _TGTVista
#ifdef _HOOKWFS9x
	KERHKMD(CreateDirectoryTransactedA, hKernel, true, init);
	KERHKMD(RemoveDirectoryTransactedA, hKernel, true, init);
#endif
	KERHKMD(CreateDirectoryTransactedW, hKernel, true, init);
	KERHKMD(RemoveDirectoryTransactedW, hKernel, true, init);
	KERHKMD(FindFirstFileNameW,         hKernel, true, init);
#endif
	USRHKMD(SetWindowsHookExW, NULL, true, init);
#ifdef _USENTDLL
//	if( hookNT )
	{
/*	NTDHKMD(NtQueryAttributesFile, NULL, true, init);
	NTDHKMD(NtQueryFullAttributesFile, NULL, true, init);
	NTDHKMD(NtOpenFile, NULL, true, init);
	NTDHKMD(NtCreateFile, NULL, true, init);
	NTDHKMD(NtDeleteFile, NULL, true, init);
	NTDHKMD(NtQueryDirectoryFile, NULL, true, init);
	NTDHKMD(NtOpenDirectoryObject, NULL, true, init);
	NTDHKMD(NtCreateDirectoryObject, NULL, true, init);*/
	}
#endif
	}
#endif // _USEJPEMCH
}

// ----------------------------------------------------------------------------
void UnHookAPIs(bool winNT, bool hookNT, HMODULE hKernel)
{
#ifdef _USEJPEMCH
//	JPEUnhookWFS(apifFuncWFS, hookWFS);
#else
#ifdef _HOOKWFS9x
	ENDHOOK(AddFontResourceA);
	ENDHOOK(ShellExecuteA);
	ENDHOOK(ShellExecuteExA);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
//	ENDHOOK(SHFileOperationA);
	ENDHOOK(SHGetFileInfoA);
	ENDHOOK(SHGetDataFromIDListA);
	ENDHOOK(SHGetPathFromIDListA);
	ENDHOOK(SHGetSpecialFolderPathA);
	}
#endif
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
//	ENDHOOK(GetOpenFileNameA);
//	ENDHOOK(GetSaveFileNameA);
	ENDHOOK(GetExpandedNameA);
	ENDHOOK(LZOpenFileA);
	ENDHOOK(GetFileVersionInfoA);
	}
#endif
	ENDHOOK(SetEnvironmentVariableA);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	ENDHOOK(_lopen);
	ENDHOOK(_lcreat);
	ENDHOOK(CopyFileA);
	ENDHOOK(CreateDirectoryA);
	ENDHOOK(CreateDirectoryExA);
	ENDHOOK(CreateFileA);
	ENDHOOK(DeleteFileA);
	}
#endif
#ifndef WFSNOTIFY
	ENDHOOK(FindFirstChangeNotificationA);
#endif
	ENDHOOK(FindFirstFileA);
	ENDHOOK(FindNextFileA);
	ENDHOOK(GetCurrentDirectoryA);
	ENDHOOK(GetDiskFreeSpaceExA);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	ENDHOOK(GetFileAttributesA);
	ENDHOOK(GetFileAttributesExA);
	}
#endif
	ENDHOOK(GetFullPathNameA);
	ENDHOOK(GetLongPathNameA);
	ENDHOOK(GetModuleFileNameA);
	ENDHOOK(GetModuleHandleA);
	ENDHOOK(GetShortPathNameA);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	ENDHOOK(LoadLibraryA);
	ENDHOOK(LoadLibraryExA);
	ENDHOOK(MoveFileA);
	ENDHOOK(OpenFile);
	ENDHOOK(RemoveDirectoryA);
	ENDHOOK(SearchPathA);
	}
#endif
	ENDHOOK(SetCurrentDirectoryA);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	ENDHOOK(SetFileAttributesA);
#ifdef REDIRPRF
	ENDHOOK(GetPrivateProfileIntA);
	ENDHOOK(GetPrivateProfileSectionA);
	ENDHOOK(GetPrivateProfileSectionNamesA);
	ENDHOOK(GetPrivateProfileStringA);
	ENDHOOK(GetPrivateProfileStructA);
	ENDHOOK(WritePrivateProfileSectionA);
	ENDHOOK(WritePrivateProfileStringA);
	ENDHOOK(WritePrivateProfileStructA);
	ENDHOOK(GetProfileIntA);
	ENDHOOK(GetProfileSectionA);
	ENDHOOK(GetProfileStringA);
	ENDHOOK(WriteProfileSectionA);
	ENDHOOK(WriteProfileStringA);
#endif
	}
#endif
#endif // _HOOKWFS9x
	ENDHOOK(FindClose);
#ifndef _USENTDLL2
//	if( !winNT || !hookNT )
	{
	ENDHOOK(SHGetSpecialFolderLocation);
	}
#endif
#ifdef _HOOKWFS9x
	ENDHOOK(SetWindowsHookExA);
#endif
	if( winNT )
	{
	ENDHOOK(AddFontResourceW);
	ENDHOOK(ShellExecuteW);
	ENDHOOK(ShellExecuteExW);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ENDHOOK(SHGetFolderPathA);
	ENDHOOK(SHGetFolderPathAndSubDirA);
#endif
//	ENDHOOK(SHFileOperationW);
	ENDHOOK(SHGetFileInfoW);
	ENDHOOK(SHGetFolderLocation);
	ENDHOOK(SHGetFolderPathW);
	ENDHOOK(SHGetFolderPathAndSubDirW);
	ENDHOOK(SHGetDataFromIDListW);
	ENDHOOK(SHGetPathFromIDListW);
	ENDHOOK(SHGetSpecialFolderPathW);
	}
#endif
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ENDHOOK(DecryptFileA);
	ENDHOOK(EncryptFileA);
#endif
//	ENDHOOK(GetOpenFileNameW);
//	ENDHOOK(GetSaveFileNameW);
	ENDHOOK(GetExpandedNameW);
	ENDHOOK(LZOpenFileW);
	ENDHOOK(GetFileVersionInfoW);
	ENDHOOK(DecryptFileW);
	ENDHOOK(EncryptFileW);
	}
#endif
	ENDHOOK(SetEnvironmentVariableW);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ENDHOOK(CopyFileExA);
//	ENDHOOK(CreateHardLinkA);
#endif
	ENDHOOK(CopyFileW);
	ENDHOOK(CopyFileExW);
	ENDHOOK(CreateDirectoryW);
	ENDHOOK(CreateDirectoryExW);
	ENDHOOK(CreateFileW);
//	ENDHOOK(CreateHardLinkW);
	ENDHOOK(DeleteFileW);
	}
#endif
#ifndef WFSNOTIFY
	ENDHOOK(FindFirstChangeNotificationW);
//	ENDHOOK(ReadDirectoryChangesW);
#endif
#ifdef _HOOKWFS9x
	ENDHOOK(FindFirstFileExA);
#endif
	ENDHOOK(FindFirstFileW);
	ENDHOOK(FindFirstFileExW);
	ENDHOOK(FindNextFileW);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ENDHOOK(GetBinaryTypeA);
	ENDHOOK(GetCompressedFileSizeA);
#endif
	ENDHOOK(GetBinaryTypeW);
	ENDHOOK(GetCompressedFileSizeW);
	}
#endif
	ENDHOOK(GetCurrentDirectoryW);
	ENDHOOK(GetDiskFreeSpaceExW);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ENDHOOK(GetFileSecurityA);
#endif
	ENDHOOK(GetFileAttributesW);
	ENDHOOK(GetFileAttributesExW);
	ENDHOOK(GetFileSecurityW);
	}
#endif
	ENDHOOK(GetFullPathNameW);
	ENDHOOK(GetLongPathNameW);
	ENDHOOK(GetModuleFileNameW);
	ENDHOOK(GetModuleHandleW);
	ENDHOOK(GetShortPathNameW);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ENDHOOK(MoveFileExA);
	ENDHOOK(MoveFileWithProgressA);
//	ENDHOOK(ReplaceFileA);
#endif
	ENDHOOK(LoadLibraryW);
	ENDHOOK(LoadLibraryExW);
	ENDHOOK(MoveFileW);
	ENDHOOK(MoveFileExW);
	ENDHOOK(MoveFileWithProgressW);
	ENDHOOK(RemoveDirectoryW);
//	ENDHOOK(ReplaceFileW);
	ENDHOOK(SearchPathW);
	}
#endif
	ENDHOOK(SetCurrentDirectoryW);
#ifndef _USENTDLL2
//	if( !hookNT )
	{
#ifdef _HOOKWFS9x
	ENDHOOK(SetFileSecurityA);
#endif
	ENDHOOK(SetFileAttributesW);
	ENDHOOK(SetFileSecurityW);
#ifdef REDIRPRF
	ENDHOOK(GetPrivateProfileIntW);
	ENDHOOK(GetPrivateProfileSectionW);
	ENDHOOK(GetPrivateProfileSectionNamesW);
	ENDHOOK(GetPrivateProfileStringW);
	ENDHOOK(GetPrivateProfileStructW);
	ENDHOOK(WritePrivateProfileSectionW);
	ENDHOOK(WritePrivateProfileStringW);
	ENDHOOK(WritePrivateProfileStructW);
	ENDHOOK(GetProfileIntW);
	ENDHOOK(GetProfileSectionW);
	ENDHOOK(GetProfileStringW);
	ENDHOOK(WriteProfileSectionW);
	ENDHOOK(WriteProfileStringW);
#endif
	}
#endif
#ifdef WFSNOTIFY
#ifdef _HOOKWFS9x
	ENDHOOK(FindFirstChangeNotificationA);
#endif
	ENDHOOK(FindFirstChangeNotificationW);
	ENDHOOK(FindNextChangeNotification);
	ENDHOOK(FindCloseChangeNotification);
	ENDHOOK(MsgWaitForMultipleObjects);
	ENDHOOK(MsgWaitForMultipleObjectsEx);
	ENDHOOK(SignalObjectAndWait);
	ENDHOOK(WaitForMultipleObjects);
	ENDHOOK(WaitForMultipleObjectsEx);
	ENDHOOK(WaitForSingleObject);
	ENDHOOK(WaitForSingleObjectEx);
#endif
#ifdef _TGTVista
#ifdef _HOOKWFS9x
	ENDHOOK(CreateDirectoryTransactedA);
	ENDHOOK(RemoveDirectoryTransactedA);
#endif
	ENDHOOK(CreateDirectoryTransactedW);
	ENDHOOK(RemoveDirectoryTransactedW);
	ENDHOOK(FindFirstFileNameW);
#endif
	ENDHOOK(SetWindowsHookExW);
#ifdef _USENTDLL
//	if( hookNT )
	{
/*	ENDHOOK(NtQueryAttributesFile);
	ENDHOOK(NtQueryFullAttributesFile);
	ENDHOOK(NtOpenFile);
	ENDHOOK(NtCreateFile);
	ENDHOOK(NtDeleteFile);
	ENDHOOK(NtQueryDirectoryFile);
	ENDHOOK(NtOpenDirectoryObject);
	ENDHOOK(NtCreateDirectoryObject);*/
	}
#endif
	}
#endif // _USEJPEMCH
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define WFSCREATE 0
#define WFSACCESS 1
#define WFSMODIFY 2
#define WFSDELETE 3

#ifndef MERGEDRV
#define WFSAPIPREF(func) apif##func
#else
#define WFSAPIPREF(func) drv::hook##func
#endif

#define WFSAPICALL(ret, err, func) \
	ByPassWFSBeg(); \
	ret = WFSAPIPREF(func); \
	err = GetLastError(); \
	ByPassWFSEnd()

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef DISCOVER
inline DWORD DiscoverIt(DWORD hash, LPCSTR  path, LPCSTR func, BYTE action, bool redir=false)
{
	return dsc::LogUse(hash, path, func, 1, action, redir, 0, NULL, NULL, 0, false);
}
inline DWORD DiscoverIt(DWORD hash, LPCWSTR path, LPCSTR func, BYTE action, bool redir=false)
{
	return dsc::LogUse(hash, path, func, 1, action, redir, 0, NULL, NULL, 0, false);
}
#else
#define     DiscoverIt(hash, path, func, action, redir)
#endif

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int SetFontResource(LPCSTR path, bool add, bool init, bool stop)
{
	typedef int  (__stdcall *tdAFRA) (LPCSTR);
	typedef BOOL (__stdcall *tdRFRA) (LPCSTR);
	typedef int  (__stdcall *tdAFREA)(LPCSTR, DWORD, PVOID);

	static  HMODULE hGDI                 = NULL;
	static  tdAFRA  pAddFontResourceA    = NULL;
	static  tdRFRA  pRemoveFontResourceA = NULL;
	static  tdAFREA pAddFontResourceExA  = NULL;

	int   ret = TRUE;
	DWORD err = GetLastError();

	if( init )
	{
		hGDI = LoadLibraryA("gdi32.dll");

		if( hGDI )
		{
			pAddFontResourceA    = (tdAFRA) GetProcAddress(hGDI, "AddFontResourceA");
			pRemoveFontResourceA = (tdRFRA) GetProcAddress(hGDI, "RemoveFontResourceA");
			pAddFontResourceExA  = (tdAFREA)GetProcAddress(hGDI, "AddFontResourceExA");
		}
		else
		{
			pAddFontResourceA    = NULL;
			pRemoveFontResourceA = NULL;
			pAddFontResourceExA  = NULL;
		}
	}

	if( path &&  add )
	{
#ifdef _WIN2K
		if( pAddFontResourceExA )  ret = pAddFontResourceExA (path,  FR_PRIVATE, NULL);
		else
#endif
		if( pAddFontResourceA )    ret = pAddFontResourceA   (path); // needs to be removed at app end
		err = GetLastError();
	}

	if( path && !add )
	{
		if( pAddFontResourceExA )  ; // nothing to do since the fonts were added as "private"
		else
		if( pRemoveFontResourceA ) ret = pRemoveFontResourceA(path);
		err = GetLastError();
	}

	if( stop )
	{
		if( hGDI )
			FreeLibrary(hGDI);

		hGDI                 = NULL;
		pAddFontResourceA    = NULL;
		pRemoveFontResourceA = NULL;
		pAddFontResourceExA  = NULL;
	}

	SetLastError(err);
	return ret;
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
int SetFontResource(LPCWSTR path, bool add, bool init, bool stop)
{
	typedef int  (__stdcall *tdAFRW) (LPCWSTR);
	typedef BOOL (__stdcall *tdRFRW) (LPCWSTR);
	typedef int  (__stdcall *tdAFREW)(LPCWSTR, DWORD, PVOID);

	static  HMODULE hGDI                 = NULL;
	static  tdAFRW  pAddFontResourceW    = NULL;
	static  tdRFRW  pRemoveFontResourceW = NULL;
	static  tdAFREW pAddFontResourceExW  = NULL;

	int   ret = TRUE;
	DWORD err = GetLastError();

	if( init )
	{
		hGDI = LoadLibraryA("gdi32.dll");

		if( hGDI )
		{
			pAddFontResourceW    = (tdAFRW) GetProcAddress(hGDI, "AddFontResourceW");
			pRemoveFontResourceW = (tdRFRW) GetProcAddress(hGDI, "RemoveFontResourceW");
			pAddFontResourceExW  = (tdAFREW)GetProcAddress(hGDI, "AddFontResourceExW");
		}
		else
		{
			pAddFontResourceW    = NULL;
			pRemoveFontResourceW = NULL;
			pAddFontResourceExW  = NULL;
		}
	}

	if( path &&  add )
	{
#ifdef _WIN2K
		if( pAddFontResourceExW )  ret = pAddFontResourceExW (path,  FR_PRIVATE, NULL);
		else
#endif
		if( pAddFontResourceW )    ret = pAddFontResourceW   (path); // needs to be removed at app end
		err = GetLastError();
	}

	if( path && !add )
	{
		if( pAddFontResourceExW )  ; // nothing to do since the fonts were added as "private"
		else
		if( pRemoveFontResourceW ) ret = pRemoveFontResourceW(path);
		err = GetLastError();
	}

	if( stop )
	{
		if( hGDI )
			FreeLibrary(hGDI);

		hGDI                 = NULL;
		pAddFontResourceW    = NULL;
		pRemoveFontResourceW = NULL;
		pAddFontResourceExW  = NULL;
	}

	SetLastError(err);
	return ret;
}

#endif // _JPEANSI

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
int __stdcall hookAddFontResourceA(LPCSTR path)
{
	if( gCallSyst || gByPassWFS )
		return apifAddFontResourceA(path);

	GetCaller();
	BEGSERIALIZE(szAddFontResourceA, hookAddFontResourceA);
	LOGWFS(szAddFontResourceA, path, false);
	LogCaller();

	INT    ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR font = path;
	CHAR   fpath[MAXPATH], rpath[MAXPATH];
	bool   ignoreIt;

	if( GetFileAttributesA(path) == 0xFFFFFFFF )
	{
		HMODULE   hShell = LoadLibraryA("shell32.dll");
		typedef   HRES (__stdcall *tdSHGSFPA)(HWND hWnd, LPSTR path, int folder, BOOL create);
		tdSHGSFPA pSHGetSpecialFolderPathA = hShell ? (tdSHGSFPA)GetProcAddress(hShell, "SHGetSpecialFolderPathA") : NULL;

		if( pSHGetSpecialFolderPathA )
		{
			pSHGetSpecialFolderPathA(NULL, fpath, CSIDL_FONTS, FALSE);
			if( hShell ) FreeLibrary(hShell);

			strcat(fpath, "\\");
			strcat(fpath, path);
			if( GetFileAttributesA(fpath) != 0xFFFFFFFF )
				font = fpath;
		}
	}

	if( RedirectPath(szAddFontResourceA, font, rpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", rpath, true);
		font = rpath;
	}

	if( !ignoreIt )
	{
		ByPassWFSBeg();

#ifdef _JPEANSI
		ret = SetFontResource(font, true, true, true);
#else
		wstring wfont = *font ? CharToWChar(font) : L"";
//		wstring wfont = *font ? CharToWChar(font, wfont) : L"";

		ret = SetFontResource(wfont.c_str(), true, true, true);
#endif
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGERR(ret,  err);
	ENDSERIALIZE(szAddFontResourceA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int __stdcall hookAddFontResourceW(LPCWSTR path)
{
	if( gCallSyst || gByPassWFS )
		return apifAddFontResourceW(path);

	GetCaller();
	BEGSERIALIZE(szAddFontResourceW, hookAddFontResourceW);
	LOGWFS(szAddFontResourceW, path, false);
	LogCaller();

	INT     ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR font = path;
	WCHAR   fpath[MAXPATH], rpath[MAXPATH];
	bool    ignoreIt;

	if( ntGetFileAttributesW(path) == 0xFFFFFFFF )
	{
		HMODULE   hShell = LoadLibraryA("shell32.dll");
		typedef   HRES (__stdcall *tdSHGSFPW)(HWND hWnd, LPWSTR path, int folder, BOOL create);
		tdSHGSFPW pSHGetSpecialFolderPathW = hShell ? (tdSHGSFPW)GetProcAddress(hShell, "SHGetSpecialFolderPathW") : NULL;

		if( pSHGetSpecialFolderPathW )
		{
			pSHGetSpecialFolderPathW(NULL, fpath, CSIDL_FONTS, FALSE);
			if( hShell ) FreeLibrary(hShell);

			wcscat(fpath, L"\\");
			wcscat(fpath, path);
			if( ntGetFileAttributesW(fpath) != 0xFFFFFFFF )
				font = fpath;
		}
	}

	if( RedirectPath(szAddFontResourceW, font, rpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", rpath, true);
		font = rpath;
	}

	if( !ignoreIt )
	{
		ByPassWFSBeg();

#ifdef _JPEANSI
		astring afont = *font ? WCharToChar(font) : "";
//		astring afont = *font ? WCharToChar(font, afont) : "";

		ret = SetFontResource(afont.c_str(), true, true, true);
#else
		ret = SetFontResource(font, true, true, true);
#endif
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGERR(ret,  err);
	ENDSERIALIZE(szAddFontResourceW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookShellExecuteA(HWND hWnd, LPCSTR op, LPCSTR fileName, LPCSTR parms, LPCSTR dir, int showCmd)
{
	if( gCallSyst || gByPassWFS )
		return apifShellExecuteA(hWnd, op, fileName, parms, dir, showCmd);

	GetCaller();
	BEGSERIALIZE(szShellExecuteA, hookShellExecuteA);
	LOGWFS(szShellExecuteA, fileName, false);
	LOGWFS(" ", op,    false);
	LOGWFS(" ", parms, false);
	LOGWFS(" ", dir,   false);
	LogCaller();

	LPCSTR    path = fileName,  wdir = dir;
	CHAR   newpath[MAXPATH],  newdir[MAXPATH];

#ifdef DISCOVER
	DWORD hashp, hashw;
	if( gPipeData.discovery )
	{
		hashp = DiscoverIt(0, path, szShellExecuteA, WFSACCESS);
		hashw = DiscoverIt(0, wdir, szShellExecuteA, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(fileName, newpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery > 1 )
				DiscoverIt(hashp, path, szShellExecuteA, WFSACCESS, true);
#endif
			path = newpath;
		}

		if( ValidatePath(dir, newdir, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing dir *****", newdir, true);
#ifdef DISCOVER
			if( gPipeData.discovery > 1 )
				DiscoverIt(hashw, wdir, szShellExecuteA, WFSACCESS, true);
#endif
			wdir = newdir;
		}
	}
#ifdef DISCOVER
	}
#endif

	ByPassWFSBeg();
	gByPassPrc = FALSE;
	HINSTANCE ret = apifShellExecuteA(hWnd, op, path, parms, wdir, showCmd);
	DWORD     err = GetLastError();
	gByPassPrc = TRUE;
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szShellExecuteA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookShellExecuteW(HWND hWnd, LPCWSTR op, LPCWSTR fileName, LPCWSTR parms, LPCWSTR dir, int showCmd)
{
	if( gCallSyst || gByPassWFS )
		return apifShellExecuteW(hWnd, op, fileName, parms, dir, showCmd);

	GetCaller();
	BEGSERIALIZE(szShellExecuteW, hookShellExecuteW);
	LOGWFS(szShellExecuteW, fileName, false);
	LOGWFS(" ", op,    false);
	LOGWFS(" ", parms, false);
	LOGWFS(" ", dir,   false);
	LogCaller();

	LPCWSTR    path = fileName,  wdir = dir;
	WCHAR   newpath[MAXPATH],  newdir[MAXPATH];

#ifdef DISCOVER
	DWORD hashp, hashw;
	if( gPipeData.discovery )
	{
		hashp = DiscoverIt(0, path, szShellExecuteW, WFSACCESS);
		hashw = DiscoverIt(0, wdir, szShellExecuteW, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(fileName, newpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashp, path, szShellExecuteW, WFSACCESS, true);
#endif
			path = newpath;
		}

		if( ValidatePath(dir, newdir, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newdir, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashw, wdir, szShellExecuteW, WFSACCESS, true);
#endif
			wdir = newdir;
		}
	}
#ifdef DISCOVER
	}
#endif

	ByPassWFSBeg();
	gByPassPrc = FALSE;
	HINSTANCE ret = apifShellExecuteW(hWnd, op, path, parms, wdir, showCmd);
	DWORD     err = GetLastError();
	gByPassPrc = TRUE;
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szShellExecuteW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookShellExecuteExA(SHELLEXECUTEINFOA* sei)
{
	if( gCallSyst || gByPassWFS )
		return apifShellExecuteExA(sei);

	GetCaller();
	BEGSERIALIZE(szShellExecuteExA, hookShellExecuteExA);
	LOGWFS(szShellExecuteExA, sei->lpFile, false);
	LOGWFS(" ", sei->lpVerb,       false);
	LOGWFS(" ", sei->lpParameters, false);
	LOGWFS(" ", sei->lpDirectory,  false);
	LogCaller();

	LPCSTR    path = sei->lpFile, wdir = sei->lpDirectory;
	CHAR   newpath[MAXPATH],    newdir[MAXPATH];

#ifdef DISCOVER
	DWORD hashp, hashw;
	if( gPipeData.discovery )
	{
		hashp = DiscoverIt(0, path, szShellExecuteExA, WFSACCESS);
		hashw = DiscoverIt(0, wdir, szShellExecuteExA, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(sei->lpFile, newpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashp, path, szShellExecuteExA, WFSACCESS, true);
#endif
			path = newpath;
		}

		if( ValidatePath(sei->lpDirectory, newdir, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing dir *****", newdir, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashw, wdir, szShellExecuteExA, WFSACCESS, true);
#endif
			wdir = newdir;
		}
	}
#ifdef DISCOVER
	}
#endif

	SHELLEXECUTEINFOA sein = *sei;
	sein.lpFile      = path;
	sein.lpDirectory = wdir;

	ByPassWFSBeg();
	gByPassPrc = FALSE;
	BOOL  ret = apifShellExecuteExA(&sein);
	DWORD err = GetLastError();
	gByPassPrc = TRUE;
	ByPassWFSEnd();

	sei->hInstApp = sein.hInstApp;
	sei->hProcess = sein.hProcess;

	LOGRET(ret);
	ENDSERIALIZE(szShellExecuteExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookShellExecuteExW(SHELLEXECUTEINFOW* sei)
{
	if( gCallSyst || gByPassWFS )
		return apifShellExecuteExW(sei);

	GetCaller();
	BEGSERIALIZE(szShellExecuteExW, hookShellExecuteExW);
	LOGWFS(szShellExecuteExW, sei->lpFile, false);
	LOGWFS(" ", sei->lpVerb,       false);
	LOGWFS(" ", sei->lpParameters, false);
	LOGWFS(" ", sei->lpDirectory,  false);
	LogCaller();

	LPCWSTR    path = sei->lpFile, wdir = sei->lpDirectory;
	WCHAR   newpath[MAXPATH],    newdir[MAXPATH];

#ifdef DISCOVER
	DWORD hashp, hashw;
	if( gPipeData.discovery )
	{
		hashp = DiscoverIt(0, path, szShellExecuteExW, WFSACCESS);
		hashw = DiscoverIt(0, wdir, szShellExecuteExW, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(sei->lpFile, newpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashp, path, szShellExecuteExW, WFSACCESS, true);
#endif
			path = newpath;
		}

		if( ValidatePath(sei->lpDirectory, newdir, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing dir *****", newdir, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashw, wdir, szShellExecuteExW, WFSACCESS, true);
#endif
			wdir = newdir;
		}
	}
#ifdef DISCOVER
	}
#endif

	SHELLEXECUTEINFOW sein = *sei;
	sein.lpFile      = path;
	sein.lpDirectory = wdir;

	ByPassWFSBeg();
	gByPassPrc = FALSE;
	BOOL  ret = apifShellExecuteExW(&sein);
	DWORD err = GetLastError();
	gByPassPrc = TRUE;
	ByPassWFSEnd();

	sei->hInstApp = sein.hInstApp;
	sei->hProcess = sein.hProcess;

	LOGRET(ret);
	ENDSERIALIZE(szShellExecuteExW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
/*#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int __stdcall hookSHFileOperationA(SHFILEOPSTRUCTA* fileOp)
{
	if( gCallSyst || gByPassWFS )
		return apifSHFileOperationA(fileOp);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szSHFileOperationA, hookSHFileOperationA);
	LOGWFS(szSHFileOperationA, (LPCSTR)NULL, false);
	LogCaller();

#ifdef _LOGWFS
	{
		LPCSTR  op = NULL;
		switch( fileOp->wFunc )
		{
		case FO_COPY:   op = "copy";      break;
		case FO_DELETE: op = "delete";    break;
		case FO_MOVE:   op = "move";      break;
		case FO_RENAME: op = "rename";    break;
		default:        op = "<unknown>"; break;
		}
		LOGWFS("           wFunc", op, false);
	}
#endif

	#ifdef DISCOVER
	BYTE   ft = fileOp->wFunc == FO_DELETE ? WFSDELETE : WFSMODIFY;
	LPCSTR pF = fileOp->pFrom;
	while( pF && *pF && *(pF+1) == ':' && *(pF+2) == '\\' )
	{
		if( strlen(pF) > MAXPATH ) break;
		LOGWFS("           pFrom", pF, false);
		if( gPipeData.discovery )
			DiscoverIt(0, pF, szSHFileOperationA, ft);
		pF += strlen(pF) + 1;
	}

	LPCSTR pT = fileOp->wFunc == FO_DELETE ? NULL : fileOp->pTo;
	while( pT && *pT && *(pT+1) == ':' && *(pT+2) == '\\' )
	{
		if( strlen(pT) > MAXPATH ) break;
		LOGWFS("             pTo", pT, false);
		if( gPipeData.discovery )
			DiscoverIt(0, pT, szSHFileOperationA, ft);
		pT += strlen(pT) + 1;
	}
	#endif

	int   ret = apifSHFileOperationA(fileOp);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szSHFileOperationA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int __stdcall hookSHFileOperationW(SHFILEOPSTRUCTW* fileOp)
{
	if( gCallSyst || gByPassWFS )
		return apifSHFileOperationW(fileOp);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szSHFileOperationW, hookSHFileOperationW);
	LOGWFS(szSHFileOperationW, (LPCSTR)NULL, false);
	LogCaller();

#ifdef _LOGWFS
	{
		LPCSTR  op = NULL;
		switch( fileOp->wFunc )
		{
		case FO_COPY:   op = "copy";      break;
		case FO_DELETE: op = "delete";    break;
		case FO_MOVE:   op = "move";      break;
		case FO_RENAME: op = "rename";    break;
		default:        op = "<unknown>"; break;
		}
		LOGWFS("           wFunc", op, false);
	}
#endif

	#ifdef DISCOVER
	BYTE    ft = fileOp->wFunc == FO_DELETE ? WFSDELETE : WFSMODIFY;
	LPCWSTR pF = fileOp->pFrom;
	while(  pF && *pF && *(pF+1) == ':' && *(pF+2) == '\\' )
	{
		if( wcslen(pF) > MAXPATH ) break;
		LOGWFS("           pFrom", pF, false);
		if( gPipeData.discovery )
			DiscoverIt(0, pF, szSHFileOperationW, ft);
		pF += wcslen(pF) + 1;
	}

	LPCWSTR pT = fileOp->wFunc == FO_DELETE ? NULL : fileOp->pTo;
	while(  pT && *pT && *(pT+1) == ':' && *(pT+2) == '\\' )
	{
		if( wcslen(pT) > MAXPATH ) break;
		LOGWFS("             pTo", pT, false);
		if( gPipeData.discovery )
			DiscoverIt(0, pT, szSHFileOperationW, ft);
		pT += wcslen(pT) + 1;
	}
	#endif

	int   ret = apifSHFileOperationW(fileOp);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szSHFileOperationW);
	SetLastError(err);
	return ret;
}*/
#endif // _USENTDLL2

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD_PTR __stdcall hookSHGetFileInfoA(LPCSTR pathFolder, DWORD attrs, SHFILEINFOA* sfi, UINT sizefi, UINT flags)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFileInfoA(pathFolder, attrs, sfi, sizefi, flags);

	GetCaller();
	BEGSERIALIZE(szSHGetFileInfoA, hookSHGetFileInfoA);

#ifdef _LOGWFS
	LOGWFS(szSHGetFileInfoA, (flags & SHGFI_PIDL) == SHGFI_PIDL ? "<pIDL>" : pathFolder, false);
	static LPCSTR flgs[] = { "attributes",     "display name",    "exe type",    "icon",     "icon location",    "large icon",    "link overlay",    "open icon",    "selected icon", "shell-sized icon",  "small icon",    "sys icon index",   "type name",    "file attrs used" };
	static UINT   flgi[] = { SHGFI_ATTRIBUTES, SHGFI_DISPLAYNAME, SHGFI_EXETYPE, SHGFI_ICON, SHGFI_ICONLOCATION, SHGFI_LARGEICON, SHGFI_LINKOVERLAY, SHGFI_OPENICON, SHGFI_SELECTED,  SHGFI_SHELLICONSIZE, SHGFI_SMALLICON, SHGFI_SYSICONINDEX, SHGFI_TYPENAME, SHGFI_USEFILEATTRIBUTES };
	astring       spc    =   " ";
	astring       msg    =   "wants";
	for( int f = 0; f < SIZEOF(flgs); f++ )
	{
		if( (flags & flgi[f]) == flgi[f] )
		{
			if( msg.size() != 5 ) msg += ",";
			msg += spc + flgs[f];
		}
	}
	if( msg.size() == 5 ) msg += spc + "nothing";
	LOGWFS(" ", msg.c_str(), true);
#endif
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
	{
		CHAR path[MAX_PATH] = "";

		if( (flags & SHGFI_PIDL) == SHGFI_PIDL )
		{
			ByPassWFSBeg();
			HMODULE hShell = GetModuleHandleA("shell32.dll");
			typedef HRES (__stdcall *tdSHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path);
			tdSHGetPathFromIDListA    pSHGetPathFromIDListA = hShell ? (tdSHGetPathFromIDListA)GetProcAddress(hShell, "SHGetPathFromIDListA") : NULL;
			ByPassWFSEnd();

			if( pSHGetPathFromIDListA )
			{
				ByPassWFSBeg();
				pSHGetPathFromIDListA((LPCITEMIDLIST)pathFolder, path);
				ByPassWFSEnd();
			}
		}
		else if( pathFolder && *pathFolder )
			strcpy(path, pathFolder);

		DiscoverIt(0, path, szSHGetFileInfoA, WFSACCESS);
	}
#endif

	bool      red =  ((flags & SHGFI_PIDL)          != SHGFI_PIDL)          &&
					(((flags & SHGFI_ICON)          == SHGFI_ICON)          ||
					 ((flags & SHGFI_ICONLOCATION)  == SHGFI_ICONLOCATION)  ||
					 ((flags & SHGFI_LARGEICON)     == SHGFI_LARGEICON)     ||
					 ((flags & SHGFI_OPENICON)      == SHGFI_OPENICON)      ||
					 ((flags & SHGFI_SELECTED)      == SHGFI_SELECTED)      ||
					 ((flags & SHGFI_SHELLICONSIZE) == SHGFI_SHELLICONSIZE) ||
					 ((flags & SHGFI_SMALLICON)     == SHGFI_SMALLICON)     ||
					 ((flags & SHGFI_SYSICONINDEX)  == SHGFI_SYSICONINDEX)
					);
	if( !red ) ByPassWFSBeg();
	DWORD_PTR ret = apifSHGetFileInfoA(pathFolder, attrs, sfi, sizefi, flags);
	DWORD     err = GetLastError();
	if( !red ) ByPassWFSEnd();

#ifdef _LOGWFS
	if( sfi && ((flags & SHGFI_DISPLAYNAME) == SHGFI_DISPLAYNAME) && sfi->szDisplayName[0] )
		LOGWFS("display name", sfi->szDisplayName, true);
	if( sfi && ((flags & SHGFI_TYPENAME)    == SHGFI_TYPENAME)    && sfi->szTypeName[0] )
		LOGWFS("type name",    sfi->szTypeName,    true);
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFileInfoA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD_PTR __stdcall hookSHGetFileInfoW(LPCWSTR pathFolder, DWORD attrs, SHFILEINFOW* sfi, UINT sizefi, UINT flags)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFileInfoW(pathFolder, attrs, sfi, sizefi, flags);

	GetCaller();
	BEGSERIALIZE(szSHGetFileInfoW, hookSHGetFileInfoW);

#ifdef _LOGWFS
	LOGWFS(szSHGetFileInfoW, (flags & SHGFI_PIDL) == SHGFI_PIDL ? L"<pIDL>" : pathFolder, false);
	static LPCSTR flgs[] = { "attributes",     "display name",    "exe type",    "icon",     "icon location",    "large icon",    "link overlay",    "open icon",    "selected icon", "shell-sized icon",  "small icon",    "sys icon index",   "type name",    "file attrs used" };
	static UINT   flgi[] = { SHGFI_ATTRIBUTES, SHGFI_DISPLAYNAME, SHGFI_EXETYPE, SHGFI_ICON, SHGFI_ICONLOCATION, SHGFI_LARGEICON, SHGFI_LINKOVERLAY, SHGFI_OPENICON, SHGFI_SELECTED,  SHGFI_SHELLICONSIZE, SHGFI_SMALLICON, SHGFI_SYSICONINDEX, SHGFI_TYPENAME, SHGFI_USEFILEATTRIBUTES };
	astring       spc    =   " ";
	astring       msg    =   "wants";
	for( int f = 0; f < SIZEOF(flgs); f++ )
	{
		if( (flags & flgi[f]) == flgi[f] )
		{
			if( msg.size() != 5 ) msg += ",";
			msg += spc + flgs[f];
		}
	}
	if( msg.size() == 5 ) msg += spc + "nothing";
	LOGWFS(" ", msg.c_str(), true);
#endif
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
	{
		WCHAR path[MAX_PATH] = L"";

		if( (flags & SHGFI_PIDL) == SHGFI_PIDL )
		{
			ByPassWFSBeg();
			HMODULE hShell = GetModuleHandleA("shell32.dll");
			typedef HRES (__stdcall *tdSHGetPathFromIDListW)(const ITEMIDLIST* pIDL, LPWSTR path);
			tdSHGetPathFromIDListW    pSHGetPathFromIDListW = hShell ? (tdSHGetPathFromIDListW)GetProcAddress(hShell, "SHGetPathFromIDListW") : NULL;
			ByPassWFSEnd();

			if( pSHGetPathFromIDListW )
			{
				ByPassWFSBeg();
				pSHGetPathFromIDListW((LPCITEMIDLIST)pathFolder, path);
				ByPassWFSEnd();
			}
		}
		else if( pathFolder && *pathFolder )
			wcscpy(path, pathFolder);

		DiscoverIt(0, path, szSHGetFileInfoW, WFSACCESS);
	}
#endif

	bool      red =  ((flags & SHGFI_PIDL)          != SHGFI_PIDL)          &&
					(((flags & SHGFI_ICON)          == SHGFI_ICON)          ||
					 ((flags & SHGFI_ICONLOCATION)  == SHGFI_ICONLOCATION)  ||
					 ((flags & SHGFI_LARGEICON)     == SHGFI_LARGEICON)     ||
					 ((flags & SHGFI_OPENICON)      == SHGFI_OPENICON)      ||
					 ((flags & SHGFI_SELECTED)      == SHGFI_SELECTED)      ||
					 ((flags & SHGFI_SHELLICONSIZE) == SHGFI_SHELLICONSIZE) ||
					 ((flags & SHGFI_SMALLICON)     == SHGFI_SMALLICON)     ||
					 ((flags & SHGFI_SYSICONINDEX)  == SHGFI_SYSICONINDEX)
					);
	if( !red ) ByPassWFSBeg();
	DWORD_PTR ret = apifSHGetFileInfoW(pathFolder, attrs, sfi, sizefi, flags);
	DWORD     err = GetLastError();
	if( !red ) ByPassWFSEnd();

#ifdef _LOGWFS
	if( sfi && ((flags & SHGFI_DISPLAYNAME) == SHGFI_DISPLAYNAME) && sfi->szDisplayName[0] )
		LOGWFS("display name", sfi->szDisplayName, true);
	if( sfi && ((flags & SHGFI_TYPENAME)    == SHGFI_TYPENAME)    && sfi->szTypeName[0] )
		LOGWFS("type name",    sfi->szTypeName,    true);
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFileInfoW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderLocation(HWND hWnd, int folder, HANDLE hToken, DWORD resv, LPITEMIDLIST* pPIDL)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderLocation(hWnd, folder, hToken, resv, pPIDL);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderLocation, hookSHGetFolderLocation);
	LOGWFS(szSHGetFolderLocation, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderLocation(hWnd, folder, hToken, resv, pPIDL);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) && pPIDL && *pPIDL )
	{
		CHAR path[MAX_PATH] = "";

		ByPassWFSBeg();
		HMODULE hShell = GetModuleHandleA("shell32.dll");
		typedef HRES (__stdcall *tdSHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path);
		tdSHGetPathFromIDListA    pSHGetPathFromIDListA = hShell ? (tdSHGetPathFromIDListA)GetProcAddress(hShell, "SHGetPathFromIDListA") : NULL;
		ByPassWFSEnd();

		if( pSHGetPathFromIDListA )
		{
			ByPassWFSBeg();
			pSHGetPathFromIDListA(*pPIDL, path);
			ByPassWFSEnd();
		}

		DiscoverIt(0, path, szSHGetFolderLocation, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderLocation);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderPathA(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPSTR pathFolder)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderPathA(hWnd, folder, hToken, flags, pathFolder);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderPathA, hookSHGetFolderPathA);
	LOGWFS(szSHGetFolderPathA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderPathA(hWnd, folder, hToken, flags, pathFolder);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", pathFolder, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, pathFolder, szSHGetFolderPathA, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderPathA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderPathW(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPWSTR pathFolder)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderPathW(hWnd, folder, hToken, flags, pathFolder);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderPathW, hookSHGetFolderPathW);
	LOGWFS(szSHGetFolderPathW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderPathW(hWnd, folder, hToken, flags, pathFolder);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", pathFolder, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, pathFolder, szSHGetFolderPathW, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderPathW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderPathAndSubDirA(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCSTR subDir, LPSTR path)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderPathAndSubDirA(hWnd, folder, hToken, flags, subDir, path);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderPathAndSubDirA, hookSHGetFolderPathAndSubDirA);
	LOGWFS(szSHGetFolderPathAndSubDirA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderPathAndSubDirA(hWnd, folder, hToken, flags, subDir, path);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", path, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, path, szSHGetFolderPathAndSubDirA, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderPathAndSubDirA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetFolderPathAndSubDirW(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCWSTR subDir, LPWSTR path)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetFolderPathAndSubDirW(hWnd, folder, hToken, flags, subDir, path);

	GetCaller();
	BEGSERIALIZE(szSHGetFolderPathAndSubDirW, hookSHGetFolderPathAndSubDirW);
	LOGWFS(szSHGetFolderPathAndSubDirW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetFolderPathAndSubDirW(hWnd, folder, hToken, flags, subDir, path);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", path, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, path, szSHGetFolderPathAndSubDirW, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetFolderPathAndSubDirW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetDataFromIDListA(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetDataFromIDListA(pSF, pIDL, format, buffer, size);

	GetCaller();
	BEGSERIALIZE(szSHGetDataFromIDListA, hookSHGetDataFromIDListA);
	LOGWFS(szSHGetDataFromIDListA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	BOOL  ret = apifSHGetDataFromIDListA(pSF, pIDL, format, buffer, size);
	DWORD err = GetLastError();
	ByPassWFSEnd();

#ifdef _LOGWFS
	if( (ret == S_OK) && (format == SHGDFIL_FINDDATA) )
	{
		WIN32_FIND_DATAA* pWFD = (WIN32_FIND_DATAA*)buffer;
		LOGWFS(" ", pWFD->cFileName, true);
	}
#endif

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) && (format == SHGDFIL_FINDDATA) )
	{
		WIN32_FIND_DATAA* pWFD = (WIN32_FIND_DATAA*)buffer;
		DiscoverIt(0, pWFD->cFileName, szSHGetDataFromIDListA, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetDataFromIDListA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetDataFromIDListW(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetDataFromIDListW(pSF, pIDL, format, buffer, size);

	GetCaller();
	BEGSERIALIZE(szSHGetDataFromIDListW, hookSHGetDataFromIDListW);
	LOGWFS(szSHGetDataFromIDListW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	BOOL  ret = apifSHGetDataFromIDListW(pSF, pIDL, format, buffer, size);
	DWORD err = GetLastError();
	ByPassWFSEnd();

#ifdef _LOGWFS
	if( (ret == S_OK) && (format == SHGDFIL_FINDDATA) )
	{
		WIN32_FIND_DATAW* pWFD = (WIN32_FIND_DATAW*)buffer;
		LOGWFS(" ", pWFD->cFileName, true);
	}
#endif

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) && (format == SHGDFIL_FINDDATA) )
	{
		WIN32_FIND_DATAW* pWFD = (WIN32_FIND_DATAW*)buffer;
		DiscoverIt(0, pWFD->cFileName, szSHGetDataFromIDListW, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetDataFromIDListW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSHGetPathFromIDListA(const ITEMIDLIST* pIDL, LPSTR pathFolder)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetPathFromIDListA(pIDL, pathFolder);

	GetCaller();
	BEGSERIALIZE(szSHGetPathFromIDListA, hookSHGetPathFromIDListA);
	LOGWFS(szSHGetPathFromIDListA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	BOOL  ret = apifSHGetPathFromIDListA(pIDL, pathFolder);
	DWORD err = GetLastError();
	ByPassWFSEnd();

#ifdef _LOGWFS
	if( ret ) LOGWFS(" ", pathFolder, true);
#endif

#ifdef DISCOVER
	if( gPipeData.discovery && ret )
		DiscoverIt(0, pathFolder, szSHGetPathFromIDListA, WFSACCESS);
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetPathFromIDListA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSHGetPathFromIDListW(const ITEMIDLIST* pIDL, LPWSTR pathFolder)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetPathFromIDListW(pIDL, pathFolder);

	GetCaller();
	BEGSERIALIZE(szSHGetPathFromIDListW, hookSHGetPathFromIDListW);
	LOGWFS(szSHGetPathFromIDListW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	BOOL  ret = apifSHGetPathFromIDListW(pIDL, pathFolder);
	DWORD err = GetLastError();
	ByPassWFSEnd();

#ifdef _LOGWFS
	if( ret ) LOGWFS(" ", pathFolder, true);
#endif

#ifdef DISCOVER
	if( gPipeData.discovery && ret )
		DiscoverIt(0, pathFolder, szSHGetPathFromIDListW, WFSACCESS);
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetPathFromIDListW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetSpecialFolderLocation(HWND hWnd, int folder, LPITEMIDLIST* pPIDL)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetSpecialFolderLocation(hWnd, folder, pPIDL);

	GetCaller();
	BEGSERIALIZE(szSHGetSpecialFolderLocation, hookSHGetSpecialFolderLocation);
#ifdef _LOGWFS
	CHAR   nbr[16];
	LOGWFS(szSHGetSpecialFolderLocation, itoa(folder & 0xff, nbr, 10), false);
#endif
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetSpecialFolderLocation(hWnd, folder, pPIDL);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) && pPIDL && *pPIDL )
	{
		CHAR path[MAX_PATH] = "";

		ByPassWFSBeg();
		HMODULE hShell = GetModuleHandleA("shell32.dll");
		typedef HRES (__stdcall *tdSHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path);
		tdSHGetPathFromIDListA    pSHGetPathFromIDListA = hShell ? (tdSHGetPathFromIDListA)GetProcAddress(hShell, "SHGetPathFromIDListA") : NULL;
		ByPassWFSEnd();

		if( pSHGetPathFromIDListA )
		{
			ByPassWFSBeg();
			pSHGetPathFromIDListA(*pPIDL, path);
			ByPassWFSEnd();
		}

		DiscoverIt(0, path, szSHGetSpecialFolderLocation, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetSpecialFolderLocation);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetSpecialFolderPathA(HWND hWnd, LPSTR pathFolder, int folder, BOOL create)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetSpecialFolderPathA(hWnd, pathFolder, folder, create);

	GetCaller();
	BEGSERIALIZE(szSHGetSpecialFolderPathA, hookSHGetSpecialFolderPathA);
	LOGWFS(szSHGetSpecialFolderPathA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetSpecialFolderPathA(hWnd, pathFolder, folder, create);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", pathFolder, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, pathFolder, szSHGetSpecialFolderPathA, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetSpecialFolderPathA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HRESULT __stdcall hookSHGetSpecialFolderPathW(HWND hWnd, LPWSTR pathFolder, int folder, BOOL create)
{
	if( gCallSyst || gByPassWFS )
		return apifSHGetSpecialFolderPathW(hWnd, pathFolder, folder, create);

	GetCaller();
	BEGSERIALIZE(szSHGetSpecialFolderPathW, hookSHGetSpecialFolderPathW);
	LOGWFS(szSHGetSpecialFolderPathW, (LPCWSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
	HRESULT ret = apifSHGetSpecialFolderPathW(hWnd, pathFolder, folder, create);
	DWORD   err = GetLastError();
	ByPassWFSEnd();

	LOGWFS(" ", pathFolder, true);

#ifdef DISCOVER
	if( gPipeData.discovery && (ret == S_OK) )
	{
		DiscoverIt(0, pathFolder, szSHGetSpecialFolderPathW, WFSACCESS);
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szSHGetSpecialFolderPathW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifndef _USENTDLL2
/*#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetOpenFileNameA(LPOPENFILENAMEA pOFN)
{
	if( gCallSyst || gByPassWFS )
		return apifGetOpenFileNameA(pOFN);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szGetOpenFileNameA, hookGetOpenFileNameA);
	LOGWFS(szGetOpenFileNameA, pOFN->lpstrInitialDir, false);
	LOGWFS(" ",                pOFN->lpstrFile,       true);
	LogCaller();

	BOOL  ret = apifGetOpenFileNameA(pOFN);
	DWORD err = GetLastError();

	LOGWFS(" ", pOFN->lpstrFile, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetOpenFileNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetOpenFileNameW(LPOPENFILENAMEW pOFN)
{
	if( gCallSyst || gByPassWFS )
		return apifGetOpenFileNameW(pOFN);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szGetOpenFileNameW, hookGetOpenFileNameW);
	LOGWFS(szGetOpenFileNameW, pOFN->lpstrInitialDir, false);
	LOGWFS(" ",                pOFN->lpstrFile,       true);
	LogCaller();

	BOOL  ret = apifGetOpenFileNameW(pOFN);
	DWORD err = GetLastError();

	LOGWFS(" ", pOFN->lpstrFile, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetOpenFileNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetSaveFileNameA(LPOPENFILENAMEA pOFN)
{
	if( gCallSyst || gByPassWFS )
		return apifGetSaveFileNameA(pOFN);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szGetSaveFileNameA, hookGetSaveFileNameA);
	LOGWFS(szGetSaveFileNameA, pOFN->lpstrInitialDir, false);
	LOGWFS(" ",                pOFN->lpstrFile,       true);
	LogCaller();

	BOOL  ret = apifGetSaveFileNameA(pOFN);
	DWORD err = GetLastError();

	LOGWFS(" ", pOFN->lpstrFile, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetSaveFileNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetSaveFileNameW(LPOPENFILENAMEW pOFN)
{
	if( gCallSyst || gByPassWFS )
		return apifGetSaveFileNameW(pOFN);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szGetSaveFileNameW, hookGetSaveFileNameW);
	LOGWFS(szGetSaveFileNameW, pOFN->lpstrInitialDir, false);
	LOGWFS(" ",                pOFN->lpstrFile,       true);
	LogCaller();

	BOOL  ret = apifGetSaveFileNameW(pOFN);
	DWORD err = GetLastError();

	LOGWFS(" ", pOFN->lpstrFile, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetSaveFileNameW);
	SetLastError(err);
	return ret;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
INT __stdcall hookGetExpandedNameA(LPSTR source, LPSTR buffer)
{
	if( gCallSyst || gByPassWFS )
		return apifGetExpandedNameA(source, buffer);

	GetCaller();
	BEGSERIALIZE(szGetExpandedNameA, hookGetExpandedNameA);
	LOGWFS(szGetExpandedNameA, source, false);
	LogCaller();

	INT   ret  = LZERROR_BADVALUE;
	DWORD err  = ERROR_FILE_NOT_FOUND;
	LPSTR path = source;
	CHAR  newpath[MAXPATH];
	bool  ignoreIt;

	if( RedirectPath(szGetExpandedNameA, source, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetExpandedNameA(path, buffer);
#else
		ret = drv::hookGetExpandedNameA(path, buffer);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetExpandedNameA(path, buffer));

		if( ret == LZERROR_BADVALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetExpandedNameA);
	SetLastError(err); // according to MSDN docs, system function does not do this
	return ret;
}
#endif

// ----------------------------------------------------------------------------
INT __stdcall hookGetExpandedNameW(LPWSTR source, LPWSTR buffer)
{
	if( gCallSyst || gByPassWFS )
		return apifGetExpandedNameW(source, buffer);

	GetCaller();
	BEGSERIALIZE(szGetExpandedNameW, hookGetExpandedNameW);
	LOGWFS(szGetExpandedNameW, source, false);
	LogCaller();

	INT    ret  = LZERROR_BADVALUE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPWSTR path = source;
	WCHAR  newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetExpandedNameW, source, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetExpandedNameW(path, buffer);
#else
		ret = drv::hookGetExpandedNameW(path, buffer);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetExpandedNameW(path, buffer));

		if( ret == LZERROR_BADVALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetExpandedNameW);
	SetLastError(err); // according to MSDN docs, system function does not do this
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
INT __stdcall hookLZOpenFileA(LPSTR fileName, OFSTRUCT* OFStruct, WORD style)
{
	if( gCallSyst || gByPassWFS )
		return apifLZOpenFileA(fileName, OFStruct, style);

	GetCaller();
	BEGSERIALIZE(szLZOpenFileA, hookLZOpenFileA);
	LOGWFS(szLZOpenFileA, fileName, false);
	LogCaller();

	INT   ret  = LZERROR_BADINHANDLE;
	DWORD err  = ERROR_FILE_NOT_FOUND;
	LPSTR path = fileName;
	CHAR  newpath[MAXPATH];
	bool  ignoreIt;

	if( RedirectPath(szLZOpenFileA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLZOpenFileA(path, OFStruct, style);
#else
		ret = drv::hookLZOpenFileA(path, OFStruct, style);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LZOpenFileA(path, OFStruct, style));

		if( ret == LZERROR_BADINHANDLE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szLZOpenFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
INT __stdcall hookLZOpenFileW(LPWSTR fileName, OFSTRUCT* OFStruct, WORD style)
{
	if( gCallSyst || gByPassWFS )
		return apifLZOpenFileW(fileName, OFStruct, style);

	GetCaller();
	BEGSERIALIZE(szLZOpenFileW, hookLZOpenFileW);
	LOGWFS(szLZOpenFileW, fileName, false);
	LogCaller();

	INT    ret  = LZERROR_BADINHANDLE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPWSTR path = fileName;
	WCHAR  newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szLZOpenFileW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLZOpenFileW(path, OFStruct, style);
#else
		ret = drv::hookLZOpenFileW(path, OFStruct, style);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LZOpenFileW(path, OFStruct, style));

		if( ret == LZERROR_BADINHANDLE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szLZOpenFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileVersionInfoA(LPSTR fileName, DWORD handle, DWORD len, VOID* data)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileVersionInfoA(fileName, handle, len, data);

	GetCaller();
	BEGSERIALIZE(szGetFileVersionInfoA, hookGetFileVersionInfoA);
	LOGWFS(szGetFileVersionInfoA, fileName, false);
	LogCaller();

	BOOL  ret  = FALSE;
	DWORD err  = ERROR_FILE_NOT_FOUND;
	LPSTR path = fileName;
	CHAR  newpath[MAXPATH];
	bool  ignoreIt;

	if( RedirectPath(szGetFileVersionInfoA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileVersionInfoA(path, handle, len, data);
#else
		ret = drv::hookGetFileVersionInfoA(path, handle, len, data);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileVersionInfoA(path, handle, len, data));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileVersionInfoA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileVersionInfoW(LPWSTR fileName, DWORD handle, DWORD len, VOID* data)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileVersionInfoW(fileName, handle, len, data);

	GetCaller();
	BEGSERIALIZE(szGetFileVersionInfoW, hookGetFileVersionInfoW);
	LOGWFS(szGetFileVersionInfoW, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPWSTR path = fileName;
	WCHAR  newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetFileVersionInfoW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileVersionInfoW(path, handle, len, data);
#else
		ret = drv::hookGetFileVersionInfoW(path, handle, len, data);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileVersionInfoW(path, handle, len, data));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileVersionInfoW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookDecryptFileA(LPCSTR fileName, DWORD resv)
{
	if( gCallSyst || gByPassWFS )
		return apifDecryptFileA(fileName, resv);

	GetCaller();
	BEGSERIALIZE(szDecryptFileA, hookDecryptFileA);
	LOGWFS(szDecryptFileA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szDecryptFileA, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifDecryptFileA(path, resv);
#else
		ret = drv::hookDecryptFileA(path, resv);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, DecryptFileA(path, resv));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szDecryptFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookDecryptFileW(LPCWSTR fileName, DWORD resv)
{
	if( gCallSyst || gByPassWFS )
		return apifDecryptFileW(fileName, resv);

	GetCaller();
	BEGSERIALIZE(szDecryptFileW, hookDecryptFileW);
	LOGWFS(szDecryptFileW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szDecryptFileW, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifDecryptFileW(path, resv);
#else
		ret = drv::hookDecryptFileW(path, resv);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, DecryptFileW(path, resv));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szDecryptFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookEncryptFileA(LPCSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifEncryptFileA(fileName);

	GetCaller();
	BEGSERIALIZE(szEncryptFileA, hookEncryptFileA);
	LOGWFS(szEncryptFileA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szEncryptFileA, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifEncryptFileA(path);
#else
		ret = drv::hookEncryptFileA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, EncryptFileA(path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szEncryptFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookEncryptFileW(LPCWSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifEncryptFileW(fileName);

	GetCaller();
	BEGSERIALIZE(szEncryptFileW, hookEncryptFileW);
	LOGWFS(szEncryptFileW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szEncryptFileW, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifEncryptFileW(path);
#else
		ret = drv::hookEncryptFileW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, EncryptFileW(path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szEncryptFileW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetEnvironmentVariableA(LPCSTR name, LPCSTR value)
{
	if( gCallSyst || gByPassWFS )
		return apifSetEnvironmentVariableA(name, value);

	GetCaller();
	BEGSERIALIZE(szSetEnvironmentVariableA, hookSetEnvironmentVariableA);
	LOGWFS(szSetEnvironmentVariableA, name,  false);
	LOGWFS(" ",                       value, true);
	LogCaller();

	LPCSTR vval = value;
	CHAR   newval[8192];

	if( (_stricmp(name, "Path") == 0) && ValidateEnvP(value, newval) )
	{
		#ifdef DISCOVER
		if( gPipeData.discovery )
		{
			DiscoverIt(0, "Path", szSetEnvironmentVariableA, WFSACCESS, true);
		}
		#endif

		CALLREDIRD();
		LOGWFS("***** Changing path value *****", newval, true);
		vval = newval;
	}

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifSetEnvironmentVariableA(name, vval);
#else
	BOOL  ret = drv::hookSetEnvironmentVariableA(name, vval);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, SetEnvironmentVariableA(name, vval));

	LOGRET(ret);
	ENDSERIALIZE(szSetEnvironmentVariableA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetEnvironmentVariableW(LPCWSTR name, LPCWSTR value)
{
	if( gCallSyst || gByPassWFS )
		return apifSetEnvironmentVariableW(name, value);

	GetCaller();
	BEGSERIALIZE(szSetEnvironmentVariableW, hookSetEnvironmentVariableW);
	LOGWFS(szSetEnvironmentVariableW, name,  false);
	LOGWFS(" ",                       value, true);
	LogCaller();

	LPCWSTR vval = value;
	WCHAR   newval[8192];

	if( (_wcsicmp(name, L"Path") == 0) && ValidateEnvP(value, newval) )
	{
		#ifdef DISCOVER
		if( gPipeData.discovery )
		{
			DiscoverIt(0, "Path", szSetEnvironmentVariableW, WFSACCESS, true);
		}
		#endif

		CALLREDIRD();
		LOGWFS("***** Changing path value *****", newval, true);
		vval = newval;
	}

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifSetEnvironmentVariableW(name, vval);
#else
	BOOL  ret = drv::hookSetEnvironmentVariableW(name, vval);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, SetEnvironmentVariableW(name, vval));

	LOGRET(ret);
	ENDSERIALIZE(szSetEnvironmentVariableW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HFILE __stdcall hook_lcreat(LPCSTR fileName, int attr)
{
	if( gCallSyst || gByPassWFS )
		return apif_lcreat(fileName, attr);

	GetCaller();
	BEGSERIALIZE(sz_lcreat, hook_lcreat);
	LOGWFS(sz_lcreat, fileName, false);
	LogCaller();

	HFILE  ret  = HFILE_ERROR;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(sz_lcreat, fileName, newpath, ignoreIt, false, WFSCREATE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apif_lcreat(path, attr);
#else
		ret = drv::hook_lcreat(path, attr);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, _lcreat(path, attr));

		if( ret == HFILE_ERROR )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(sz_lcreat);
	SetLastError(err);
	return ret;
}
#endif

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HFILE __stdcall hook_lopen(LPCSTR fileName, int access)
{
	if( gCallSyst || gByPassWFS )
		return apif_lopen(fileName, access);

	GetCaller();
	BEGSERIALIZE(sz_lopen, hook_lopen);
	LOGWFS(sz_lopen, fileName, false);
	LogCaller();

	HFILE  ret    = HFILE_ERROR;
	DWORD  err    = ERROR_FILE_NOT_FOUND;
	LPCSTR path   = fileName;
	bool   modify = (access & OF_READWRITE) == OF_READWRITE ||
					(access & OF_WRITE)     == OF_WRITE;
	int    action = modify  ? WFSMODIFY : WFSACCESS;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(sz_lopen, fileName, newpath, ignoreIt, false, action) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( modify && !PathExists(path) )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( !oisdir ) // ignore directory access attempts
			{
				CreateDirHierarchy(path, NULL); // redirected directory doesn't exist - do its ancestors exist?

				if( oexists && !IgnorePath(fileName) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					CopyFileA(fileName, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apif_lopen(path, access);
#else
		ret = drv::hook_lopen(path, access);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, _lopen(path, access));

		if( ret == HFILE_ERROR )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(sz_lopen);
	SetLastError(err);
	return ret;
}
#endif
#endif // _USENTDLL2

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileA(LPCSTR oldFileName, LPCSTR newFileName, BOOL failIfExists)
{
	if( gCallSyst || gByPassWFS )
		return apifCopyFileA(oldFileName, newFileName, failIfExists);

	GetCaller();
	BEGSERIALIZE(szCopyFileA, hookCopyFileA);
	LOGWFS(szCopyFileA, oldFileName, false);
	LOGWFS(" ",         newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szCopyFileA, WFSACCESS);
		hashn = DiscoverIt(0, npath, szCopyFileA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szCopyFileA, WFSACCESS, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szCopyFileA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCopyFileA(opath, npath, failIfExists);
#else
		ret = drv::hookCopyFileA(opath, npath, failIfExists);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CopyFileA(opath, npath, failIfExists));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileW(LPCWSTR oldFileName, LPCWSTR newFileName, BOOL failIfExists)
{
	if( gCallSyst || gByPassWFS )
		return apifCopyFileW(oldFileName, newFileName, failIfExists);

	GetCaller();
	BEGSERIALIZE(szCopyFileW, hookCopyFileW);
	LOGWFS(szCopyFileW, oldFileName, false);
	LOGWFS(" ",         newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szCopyFileW, WFSACCESS);
		hashn = DiscoverIt(0, npath, szCopyFileW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szCopyFileW, WFSACCESS, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szCopyFileW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCopyFileW(opath, npath, failIfExists);
#else
		ret = drv::hookCopyFileW(opath, npath, failIfExists);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CopyFileW(opath, npath, failIfExists));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileExA(LPCSTR oldFileName, LPCSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifCopyFileExA(oldFileName, newFileName, progRoutine, data, cancel, flags);

	GetCaller();
	BEGSERIALIZE(szCopyFileExA, hookCopyFileExA);
	LOGWFS(szCopyFileExA, oldFileName, false);
	LOGWFS(" ",           newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szCopyFileExA, WFSACCESS);
		hashn = DiscoverIt(0, npath, szCopyFileExA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szCopyFileExA, WFSACCESS, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szCopyFileExA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCopyFileExA(opath, npath, progRoutine, data, cancel, flags);
#else
		ret = drv::hookCopyFileExA(opath, npath, progRoutine, data, cancel, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CopyFileExA(opath, npath, progRoutine, data, cancel, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileExW(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifCopyFileExW(oldFileName, newFileName, progRoutine, data, cancel, flags);

	GetCaller();
	BEGSERIALIZE(szCopyFileExW, hookCopyFileExW);
	LOGWFS(szCopyFileExW, oldFileName, false);
	LOGWFS(" ",           newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szCopyFileExW, WFSACCESS);
		hashn = DiscoverIt(0, npath, szCopyFileExW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szCopyFileExW, WFSACCESS, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szCopyFileExW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCopyFileExW(opath, npath, progRoutine, data, cancel, flags);
#else
		ret = drv::hookCopyFileExW(opath, npath, progRoutine, data, cancel, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CopyFileExW(opath, npath, progRoutine, data, cancel, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryA(LPCSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryA(pathName, sa);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryA, hookCreateDirectoryA);
	LOGWFS(szCreateDirectoryA, pathName, false);
	LogCaller();

	LPCSTR path             = pathName;
	CHAR   newpath[MAXPATH] = "";
	bool   ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryA, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryA(path, sa);
#else
	BOOL  ret = drv::hookCreateDirectoryA(path, sa);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryA(path, sa));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryW(LPCWSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryW(pathName, sa);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryW, hookCreateDirectoryW);
	LOGWFS(szCreateDirectoryW, pathName, false);
	LogCaller();

	LPCWSTR path             = pathName;
	WCHAR   newpath[MAXPATH] = L"";
	bool    ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryW, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryW(path, sa);
#else
	BOOL  ret = drv::hookCreateDirectoryW(path, sa);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryW(path, sa));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryExA(LPCSTR tmpltDir, LPCSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryExA(tmpltDir, pathName, sa);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryExA, hookCreateDirectoryExA);
	LOGWFS(szCreateDirectoryExA, pathName, false);
	LogCaller();

	LPCSTR path             = pathName;
	CHAR   newpath[MAXPATH] = "";
	bool   ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryExA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryExA, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryExA(tmpltDir, path, sa);
#else
	BOOL  ret = drv::hookCreateDirectoryExA(tmpltDir, path, sa);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryExA(tmpltDir, path, sa));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryExW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryExW(tmpltDir, pathName, sa);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryExW, hookCreateDirectoryExW);
	LOGWFS(szCreateDirectoryExW, pathName, false);
	LogCaller();

	LPCWSTR path             = pathName;
	WCHAR   newpath[MAXPATH] = L"";
	bool    ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryExW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryExW, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryExW(tmpltDir, path, sa);
#else
	BOOL  ret = drv::hookCreateDirectoryExW(tmpltDir, path, sa);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryExW(tmpltDir, path, sa));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileA(LPCSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateFileA(fileName, access, share, sa, disp, attrs, hTemplate);

	GetCaller();
	BEGSERIALIZE(szCreateFileA, hookCreateFileA);
	LOGWFS(szCreateFileA, fileName, false);
	LogCaller();

#ifdef _LOGWFS
	{
		CHAR   msg[2048];
		strcpy(msg, "access:");
		if( access == 0 )                         strcat(msg, " device_query");
		if( access &  GENERIC_READ )              strcat(msg, " gen_read");
		if( access &  GENERIC_WRITE )             strcat(msg, " gen_write");
		if( access &  GENERIC_EXECUTE )           strcat(msg, " gen_execute");
		if( access &  GENERIC_ALL )               strcat(msg, " gen_all");
		if( access &  FILE_ADD_FILE )             strcat(msg, " add_file");
		if( access &  FILE_ADD_SUBDIRECTORY )     strcat(msg, " add_subdir");
		if( access &  FILE_ALL_ACCESS )           strcat(msg, " all_access");
		if( access &  FILE_APPEND_DATA )          strcat(msg, " append_data");
		if( access &  FILE_CREATE_PIPE_INSTANCE ) strcat(msg, " create_pipe");
		if( access &  FILE_DELETE_CHILD )         strcat(msg, " write_data");
		if( access &  FILE_EXECUTE )              strcat(msg, " execute");
		if( access &  FILE_LIST_DIRECTORY )       strcat(msg, " list_dir");
		if( access &  FILE_READ_ATTRIBUTES )      strcat(msg, " read_attrs");
		if( access &  FILE_READ_DATA )            strcat(msg, " read_data");
		if( access &  FILE_READ_EA )              strcat(msg, " read_ea");
		if( access &  FILE_TRAVERSE )             strcat(msg, " traverse");
		if( access &  FILE_WRITE_ATTRIBUTES )     strcat(msg, " write_attrs");
		if( access &  FILE_WRITE_DATA )           strcat(msg, " write_data");
		if( access &  FILE_WRITE_EA )             strcat(msg, " write_ea");
		if( access &  STANDARD_RIGHTS_READ )      strcat(msg, " std_rights_read");
		if( access &  STANDARD_RIGHTS_WRITE )     strcat(msg, " std_rights_write");
		if( access &  SYNCHRONIZE )               strcat(msg, " synchronize");
		strcat(msg, ", share:");
		if( share  == 0 )                 strcat(msg, " none");
		if( share  &  FILE_SHARE_DELETE ) strcat(msg, " delete");
		if( share  &  FILE_SHARE_READ   ) strcat(msg, " read");
		if( share  &  FILE_SHARE_WRITE  ) strcat(msg, " write");
		strcat(msg, ", disposition:");
		if( disp   == CREATE_NEW        ) strcat(msg, " create new");
		if( disp   == CREATE_ALWAYS     ) strcat(msg, " create always");
		if( disp   == OPEN_EXISTING     ) strcat(msg, " open existing");
		if( disp   == OPEN_ALWAYS       ) strcat(msg, " open always");
		if( disp   == TRUNCATE_EXISTING ) strcat(msg, " truncate existing");
		LOGWFS("", msg, true);
	}
#endif

	CHAR   newpath[MAXPATH];
	HANDLE ret      = INVALID_HANDLE_VALUE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR path     = fileName;
	bool   ignoreIt = false;
	bool   create   = (disp                     == CREATE_NEW)            ||
					  (disp                     == CREATE_ALWAYS);
	bool   modify   = ((access & GENERIC_WRITE) == GENERIC_WRITE)         ||
					  ((access & GENERIC_ALL)   == GENERIC_ALL)           ||
					  (disp                     == TRUNCATE_EXISTING)     ||
					  create;
	int    action   = create   ? WFSCREATE : (modify ? WFSMODIFY : WFSACCESS);

	if( RedirectPath(szCreateFileA, fileName, newpath, ignoreIt, false, action) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( modify && !PathExists(path) )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( !oisdir ) // ignore directory access attempts
			{
				CreateDirHierarchy(path, sa); // redirected directory doesn't exist - do its ancestors exist?

				if( oexists && !IgnorePath(fileName) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					CopyFileA(fileName, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCreateFileA(path, access, share, sa, disp, attrs, hTemplate);
#else
		ret = drv::hookCreateFileA(path, access, share, sa, disp, attrs, hTemplate);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CreateFileA(path, access, share, sa, disp, attrs, hTemplate));

		if( ret == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileW(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateFileW(fileName, access, share, sa, disp, attrs, hTemplate);

	GetCaller();
	BEGSERIALIZE(szCreateFileW, hookCreateFileW);
	LOGWFS(szCreateFileW, fileName, false);
	LogCaller();

#ifdef _LOGWFS
	{
		CHAR   msg[2048];
		strcpy(msg, "access:");
		if( access == 0 )                         strcat(msg, " device_query");
		if( access &  GENERIC_READ )              strcat(msg, " gen_read");
		if( access &  GENERIC_WRITE )             strcat(msg, " gen_write");
		if( access &  GENERIC_EXECUTE )           strcat(msg, " gen_execute");
		if( access &  GENERIC_ALL )               strcat(msg, " gen_all");
		if( access &  FILE_ADD_FILE )             strcat(msg, " add_file");
		if( access &  FILE_ADD_SUBDIRECTORY )     strcat(msg, " add_subdir");
		if( access &  FILE_ALL_ACCESS )           strcat(msg, " all_access");
		if( access &  FILE_APPEND_DATA )          strcat(msg, " append_data");
		if( access &  FILE_CREATE_PIPE_INSTANCE ) strcat(msg, " create_pipe");
		if( access &  FILE_DELETE_CHILD )         strcat(msg, " write_data");
		if( access &  FILE_EXECUTE )              strcat(msg, " execute");
		if( access &  FILE_LIST_DIRECTORY )       strcat(msg, " list_dir");
		if( access &  FILE_READ_ATTRIBUTES )      strcat(msg, " read_attrs");
		if( access &  FILE_READ_DATA )            strcat(msg, " read_data");
		if( access &  FILE_READ_EA )              strcat(msg, " read_ea");
		if( access &  FILE_TRAVERSE )             strcat(msg, " traverse");
		if( access &  FILE_WRITE_ATTRIBUTES )     strcat(msg, " write_attrs");
		if( access &  FILE_WRITE_DATA )           strcat(msg, " write_data");
		if( access &  FILE_WRITE_EA )             strcat(msg, " write_ea");
		if( access &  STANDARD_RIGHTS_READ )      strcat(msg, " std_rights_read");
		if( access &  STANDARD_RIGHTS_WRITE )     strcat(msg, " std_rights_write");
		if( access &  SYNCHRONIZE )               strcat(msg, " synchronize");
		strcat(msg, ", share:");
		if( share  == 0 )                 strcat(msg, " none");
		if( share  &  FILE_SHARE_DELETE ) strcat(msg, " delete");
		if( share  &  FILE_SHARE_READ   ) strcat(msg, " read");
		if( share  &  FILE_SHARE_WRITE  ) strcat(msg, " write");
		strcat(msg, ", disposition:");
		if( disp   == CREATE_NEW        ) strcat(msg, " create new");
		if( disp   == CREATE_ALWAYS     ) strcat(msg, " create always");
		if( disp   == OPEN_EXISTING     ) strcat(msg, " open existing");
		if( disp   == OPEN_ALWAYS       ) strcat(msg, " open always");
		if( disp   == TRUNCATE_EXISTING ) strcat(msg, " truncate existing");
		LOGWFS("", msg, true);
	}
#endif

	WCHAR   newpath[MAXPATH];
	HANDLE  ret      = INVALID_HANDLE_VALUE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR path     = fileName;
	bool    ignoreIt = false;
	bool    create   = (disp                     == CREATE_NEW)            ||
					   (disp                     == CREATE_ALWAYS);
	bool    modify   = ((access & GENERIC_WRITE) == GENERIC_WRITE)         ||
					   ((access & GENERIC_ALL)   == GENERIC_ALL)           ||
					   (disp                     == TRUNCATE_EXISTING)     ||
					   create;
	int     action   = create   ? WFSCREATE : (modify ? WFSMODIFY : WFSACCESS);

	if( RedirectPath(szCreateFileW, fileName, newpath, ignoreIt, false, action) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( modify && !PathExists(path) )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( !oisdir ) // ignore directory access attempts
			{
				CreateDirHierarchy(path, sa); // redirected directory doesn't exist - do its ancestors exist?

				if( oexists && !IgnorePath(fileName) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					ntCopyFileW(fileName, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifCreateFileW(path, access, share, sa, disp, attrs, hTemplate);
#else
		ret = drv::hookCreateFileW(path, access, share, sa, disp, attrs, hTemplate);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, CreateFileW(path, access, share, sa, disp, attrs, hTemplate));

		if( ret == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateFileW);
	SetLastError(err);
	return ret;
}
/*
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateHardLinkA(LPCSTR linkName, LPCSTR fileName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateHardLinkA(linkName, fileName, sa);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szCreateHardLinkA, hookCreateHardLinkA);
	LOGWFS(szCreateHardLinkA, linkName, false);
	LOGWFS(" ", fileName, false);
	LogCaller();

	BOOL  ret = apifCreateHardLinkA(linkName, fileName, sa);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szCreateHardLinkA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateHardLinkW(LPCWSTR linkName, LPCWSTR fileName, SECURITY_ATTRIBUTES* sa)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateHardLinkW(linkName, fileName, sa);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szCreateHardLinkW, hookCreateHardLinkW);
	LOGWFS(szCreateHardLinkW, linkName, false);
	LOGWFS(" ", fileName, false);
	LogCaller();

	BOOL  ret = apifCreateHardLinkW(linkName, fileName, sa);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szCreateHardLinkW);
	SetLastError(err);
	return ret;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookDeleteFileA(LPCSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifDeleteFileA(fileName);

	GetCaller();
	BEGSERIALIZE(szDeleteFileA, hookDeleteFileA);
	LOGWFS(szDeleteFileA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szDeleteFileA, fileName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) )
		{
			ByPassWFSBeg();
			HANDLE hFile = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
			if( hFile && hFile != INVALID_HANDLE_VALUE ) CloseHandle(hFile);
			ByPassWFSEnd();
		}
	}

	if( !ignoreIt )
	{
		if( gSecureDelete )
			PathSecure(path);
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifDeleteFileA(path);
#else
		ret = drv::hookDeleteFileA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, DeleteFileA(path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szDeleteFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookDeleteFileW(LPCWSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifDeleteFileW(fileName);

	GetCaller();
	BEGSERIALIZE(szDeleteFileW, hookDeleteFileW);
	LOGWFS(szDeleteFileW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szDeleteFileW, fileName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) )
		{
			ByPassWFSBeg();
			HANDLE hFile = ntCreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
			if( hFile && hFile != INVALID_HANDLE_VALUE ) CloseHandle(hFile);
			ByPassWFSEnd();
		}
	}

	if( !ignoreIt )
	{
		if( gSecureDelete )
			PathSecure(path);
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifDeleteFileW(path);
#else
		ret = drv::hookDeleteFileW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, DeleteFileW(path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szDeleteFileW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifndef WFSNOTIFY
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationA(LPCSTR pathName, BOOL watchTree, DWORD filter)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstChangeNotificationA(pathName, watchTree, filter);

	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationA, hookFindFirstChangeNotificationA);
	LOGWFS(szFindFirstChangeNotificationA, pathName, false);
	LogCaller();

	HANDLE ret  = INVALID_HANDLE_VALUE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = pathName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szFindFirstChangeNotificationA, pathName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstChangeNotificationA(path, watchTree, filter);
#else
		ret = drv::hookFindFirstChangeNotificationA(path, watchTree, filter);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstChangeNotificationA(path, watchTree, filter));
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationW(LPCWSTR pathName, BOOL watchTree, DWORD filter)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstChangeNotificationW(pathName, watchTree, filter);

	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationW, hookFindFirstChangeNotificationW);
	LOGWFS(szFindFirstChangeNotificationW, pathName, false);
	LogCaller();

	HANDLE  ret  = INVALID_HANDLE_VALUE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = pathName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szFindFirstChangeNotificationW, pathName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstChangeNotificationW(path, watchTree, filter);
#else
		ret = drv::hookFindFirstChangeNotificationW(path, watchTree, filter);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstChangeNotificationW(path, watchTree, filter));
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationW);
	SetLastError(err);
	return ret;
}
/*
// ----------------------------------------------------------------------------
BOOL __stdcall hookReadDirectoryChangesW(HANDLE hDir, LPVOID pBuffer, DWORD bufLen, BOOL watchTree, DWORD filter, LPDWORD pBytesRet, LPOVERLAPPED pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE pCompletionRoutine)
{
	if( gCallSyst || gByPassWFS )
		return apifReadDirectoryChangesW(hDir, pBuffer, bufLen, watchTree, filter, pBytesRet, pOverlapped, pCompletionRoutine);

	GetCaller();
	BEGSERIALIZE(szReadDirectoryChangesW, hookReadDirectoryChangesW);
	LOGWFS(szReadDirectoryChangesW, (LPCSTR)NULL, false);
	LogCaller();

	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifReadDirectoryChangesW(hDir, pBuffer, bufLen, watchTree, filter, pBytesRet, pOverlapped, pCompletionRoutine);
#else
	DWORD ret = drv::hookReadDirectoryChangesW(hDir, pBuffer, bufLen, watchTree, filter, pBytesRet, pOverlapped, pCompletionRoutine);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szReadDirectoryChangesW);
	SetLastError(err);
	return ret;
}*/
#endif // WFSNOTIFY

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class findFile
{
public:
	WIN32_FIND_DATAW wfd;

	bool operator==(const findFile& p) const
	{
		return _wcsicmp(wfd.cFileName, p.wfd.cFileName) == 0;
	}

	bool operator< (const findFile& p) const
	{
		return _wcsicmp(wfd.cFileName, p.wfd.cFileName) <  0;
	}
};

// ----------------------------------------------------------------------------
//class findFiles : public std::list<findFile>
class findFiles : public std::set<findFile>
{
public:

	void append(const WIN32_FIND_DATAA& wfda)
	{
		WIN32_FIND_DATAW wfdw;

		wfdw.dwFileAttributes = wfda.dwFileAttributes;
		wfdw.ftCreationTime   = wfda.ftCreationTime;
		wfdw.ftLastAccessTime = wfda.ftLastAccessTime;
		wfdw.ftLastWriteTime  = wfda.ftLastWriteTime;
		wfdw.nFileSizeHigh    = wfda.nFileSizeHigh;
		wfdw.nFileSizeLow     = wfda.nFileSizeLow;
		wfdw.dwReserved0      = wfda.dwReserved0;
		wfdw.dwReserved1      = wfda.dwReserved1;

		wcscpy(wfdw.cFileName,          CharToWChar(wfda.cFileName).c_str());
		wcscpy(wfdw.cAlternateFileName, CharToWChar(wfda.cAlternateFileName).c_str());
		append(wfdw);
	}

	void append(const WIN32_FIND_DATAW& wfdw)
	{
		findFile  ff;
		ff.wfd = wfdw;
//		push_back(ff);
		insert(ff);
	}

	wstring wildCard;
	wstring prevFile;
};

typedef findFiles::iterator        findFilesIt;
typedef findFiles::const_iterator cfindFilesIt;

class findFilesList : public std::list<findFiles>
{
public:
	iterator Find(HANDLE hFindFile)
	{
		for( iterator it = begin(); it != end(); ++it )
		{
			if( &*it == (findFiles*)hFindFile ) return it;
		}

		return end();
	}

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

typedef findFilesList::iterator findFilesListIt;

findFilesList gFindFiles;

// ----------------------------------------------------------------------------
void FindFilePrepAppend(WIN32_FIND_DATAA* findFileData, findFiles& ffds, LPCSTR drv, LPCSTR dir)
{
	CHAR  fpath[MAXPATH], fnm[_MAX_FNAME], ext[_MAX_EXT];
	DWORD len = SIZEOF(findFileData->cFileName);
	DWORD req = len;

	sprintf     (fpath, "%s%s%s",   drv,  dir,    findFileData->cFileName);
	UnChangePath(fpath, false,      len,  req);
	_splitpath  (fpath, NULL, NULL, fnm,  ext);
	sprintf     (findFileData->cFileName, "%s%s", fnm, ext);
	LOGWFS("FindFilePrepList: added portable to list", findFileData->cFileName, true);
	ffds.append(*findFileData);
}

// ----------------------------------------------------------------------------
void FindFilePrepAppend(WIN32_FIND_DATAW* findFileData, findFiles& ffds, LPCWSTR drv, LPCWSTR dir)
{
	WCHAR fpath[MAXPATH], fnm[_MAX_FNAME], ext[_MAX_EXT];
	DWORD len = SIZEOF(findFileData->cFileName);
	DWORD req = len;

	swprintf    (fpath, L"%s%s%s",  drv,  dir,     findFileData->cFileName);
	UnChangePath(fpath, false,      len,  req);
	_wsplitpath (fpath, NULL, NULL, fnm,  ext);
	swprintf    (findFileData->cFileName, L"%s%s", fnm, ext);
	LOGWFS("FindFilePrepList: added portable to list", findFileData->cFileName, true);
	ffds.append(*findFileData);
}

// ----------------------------------------------------------------------------
void FindFileGet(cfindFilesIt& it, WIN32_FIND_DATAA& findFileData, findFiles& ffds)
{
	findFileData.dwFileAttributes = it->wfd.dwFileAttributes;
	findFileData.ftCreationTime   = it->wfd.ftCreationTime;
	findFileData.ftLastAccessTime = it->wfd.ftLastAccessTime;
	findFileData.ftLastWriteTime  = it->wfd.ftLastWriteTime;
	findFileData.nFileSizeHigh    = it->wfd.nFileSizeHigh;
	findFileData.nFileSizeLow     = it->wfd.nFileSizeLow;
	findFileData.dwReserved0      = it->wfd.dwReserved0;
	findFileData.dwReserved1      = it->wfd.dwReserved1;

	strcpy(findFileData.cFileName,          WCharToChar(it->wfd.cFileName).c_str());
	strcpy(findFileData.cAlternateFileName, WCharToChar(it->wfd.cAlternateFileName).c_str());
	ffds.prevFile = it->wfd.cFileName;
}

// ----------------------------------------------------------------------------
void FindFileGet(cfindFilesIt& it, WIN32_FIND_DATAW& findFileData, findFiles& ffds)
{
	findFileData.dwFileAttributes = it->wfd.dwFileAttributes;
	findFileData.ftCreationTime   = it->wfd.ftCreationTime;
	findFileData.ftLastAccessTime = it->wfd.ftLastAccessTime;
	findFileData.ftLastWriteTime  = it->wfd.ftLastWriteTime;
	findFileData.nFileSizeHigh    = it->wfd.nFileSizeHigh;
	findFileData.nFileSizeLow     = it->wfd.nFileSizeLow;
	findFileData.dwReserved0      = it->wfd.dwReserved0;
	findFileData.dwReserved1      = it->wfd.dwReserved1;

	wcscpy(findFileData.cFileName,          it->wfd.cFileName);
	wcscpy(findFileData.cAlternateFileName, it->wfd.cAlternateFileName);
	ffds.prevFile = it->wfd.cFileName;
}

// ----------------------------------------------------------------------------
HANDLE FindFilePrepList(LPCSTR fileName, LPCSTR pathRedir, WIN32_FIND_DATAA* findFileData, HANDLE ret, bool redirected)
{
	if( ret != INVALID_HANDLE_VALUE && findFileData && redirected )
	{
		// check if we need to unchange a sub-directory name back from its redirected
		// name to its special directory name, e.g., change "Documents" back to
		// "My Documents" for "H:\PortableFS\User\Documents", which is the redirected
		// subdir for "C:\Documents and Settings\User\My Documents"

		if( (findFileData->cFileName[0] != '.') &&
			(findFileData->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY &&
			(strchr(fileName, '*') == NULL) && (strchr(fileName, '?') == NULL) )
		{
			LOGWFS("***** Returned FileName for redirected subdirectory needs to be changed back", (LPCSTR)NULL, true);
			LOGWFS("***** old returning FileName", findFileData->cFileName, true);
			_splitpath(fileName, NULL, NULL,       findFileData->cFileName, NULL);
			LOGWFS("***** new returning FileName", findFileData->cFileName, true);
		}
		else
		{
			if( gPipeData.wfsMerge )
			{
				ByPassWFSBeg();

				findFiles ffds;

				// put all of portable file system's matches into the list

				CHAR       drv[_MAX_DRIVE], dir[_MAX_DIR];
				_splitpath(pathRedir, drv,  dir, NULL, NULL);

				FindFilePrepAppend(findFileData, ffds, drv, dir);

				while( FindNextFileA(ret, findFileData) )
					FindFilePrepAppend(findFileData, ffds, drv, dir);

				FindClose(ret);

				// put all of non-portable file system's matches into the list

				if( (ret = FindFirstFileA(fileName, findFileData)) != INVALID_HANDLE_VALUE )
				{
					LOGWFS("FindFilePrepList: added non-portable to list", findFileData->cFileName, true);
					ffds.append(*findFileData);

					while( FindNextFileA(ret, findFileData) )
					{
						LOGWFS("FindFilePrepList: added non-portable to list", findFileData->cFileName, true);
						ffds.append(*findFileData);
					}

					FindClose(ret);
				}

				ByPassWFSEnd();

//				ffds.sort  (); // order and remove the dups
//				ffds.unique();

				cfindFilesIt it = ffds.begin();
				ffds.wildCard   = CharToWChar(fileName);
//				ffds.wildCard   = CharToWChar(fileName, ffds.wildCard);

				if( it != ffds.end() )
					FindFileGet(it, *findFileData, ffds);

				gFindFiles.Lock();
				gFindFiles.push_front(ffds);
				findFilesListIt lit = gFindFiles.begin();
				gFindFiles.Unlock();

				ret = (HANDLE)&*lit;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
HANDLE FindFilePrepList(LPCWSTR fileName, LPCWSTR pathRedir, WIN32_FIND_DATAW* findFileData, HANDLE ret, bool redirected)
{
	if( ret != INVALID_HANDLE_VALUE && findFileData && redirected )
	{
		// check if we need to unchange a sub-directory name back from its redirected
		// name to its special directory name, e.g., change "Documents" back to
		// "My Documents" for "H:\PortableFS\User\Documents", which is the redirected
		// subdir for "C:\Documents and Settings\User\My Documents"

		if( (findFileData->cFileName[0] != L'.') &&
			(findFileData->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY &&
			(wcschr(fileName, L'*') == NULL) && (wcschr(fileName, L'?') == NULL) )
		{
			LOGWFS("***** Returned FileName for redirected subdirectory needs to be changed back", (LPCSTR)NULL, true);
			LOGWFS("***** old returning FileName", findFileData->cFileName, true);
			_wsplitpath(fileName, NULL, NULL,      findFileData->cFileName, NULL);
			LOGWFS("***** new returning FileName", findFileData->cFileName, true);
		}
		else
		{
			if( gPipeData.wfsMerge )
			{
				ByPassWFSBeg();

				findFiles ffds;

				// put all of portable file system's matches into the list

				WCHAR       drv[_MAX_DRIVE], dir[_MAX_DIR];
				_wsplitpath(pathRedir, drv,  dir, NULL, NULL);

				FindFilePrepAppend(findFileData, ffds, drv, dir);

				while( ntFindNextFileW(ret, findFileData) )
					FindFilePrepAppend(findFileData, ffds, drv, dir);

				FindClose(ret);

				// put all of non-portable file system's matches into the list

				if( (ret = ntFindFirstFileW(fileName, findFileData)) != INVALID_HANDLE_VALUE )
				{
					LOGWFS("FindFilePrepList: added non-portable to list", findFileData->cFileName, true);
					ffds.append(*findFileData);

					while( ntFindNextFileW(ret, findFileData) )
					{
						LOGWFS("FindFilePrepList: added non-portable to list", findFileData->cFileName, true);
						ffds.append(*findFileData);
					}

					FindClose(ret);
				}

				ByPassWFSEnd();

//				ffds.sort  (); // order and remove the dups
//				ffds.unique();

				cfindFilesIt it = ffds.begin();
				ffds.wildCard   = fileName;

				if( it != ffds.end() )
					FindFileGet(it, *findFileData, ffds);

				gFindFiles.Lock();
				gFindFiles.push_front(ffds);
				findFilesListIt lit = gFindFiles.begin();
				gFindFiles.Unlock();

				ret = (HANDLE)&*lit;
			}
		}
	}

	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileA(LPCSTR fileName, WIN32_FIND_DATAA* findFileData)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstFileA(fileName, findFileData);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileA, hookFindFirstFileA);
	LOGWFS(szFindFirstFileA, fileName, false);
	LogCaller();

	HANDLE ret  = INVALID_HANDLE_VALUE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szFindFirstFileA, fileName, newpath, ignoreIt, true, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstFileA(path, findFileData);
#else
		ret = drv::hookFindFirstFileA(path, findFileData);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstFileA(path, findFileData));

		ret = FindFilePrepList(fileName, path, findFileData, ret, path == newpath);

		if( ret == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileW(LPCWSTR fileName, WIN32_FIND_DATAW* findFileData)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstFileW(fileName, findFileData);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileW, hookFindFirstFileW);
	LOGWFS(szFindFirstFileW, fileName, false);
	LogCaller();

	HANDLE  ret  = INVALID_HANDLE_VALUE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szFindFirstFileW, fileName, newpath, ignoreIt, true, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstFileW(path, findFileData);
#else
		ret = drv::hookFindFirstFileW(path, findFileData);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstFileW(path, findFileData));

		ret = FindFilePrepList(fileName, path, findFileData, ret, path == newpath);

		if( ret == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileExA(LPCSTR fileName, FINDEX_INFO_LEVELS fiil, VOID* findFileData, FINDEX_SEARCH_OPS fiso, VOID* searchFilter, DWORD addFlags)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstFileExA(fileName, fiil, findFileData, fiso, searchFilter, addFlags);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileExA, hookFindFirstFileExA);
	LOGWFS(szFindFirstFileExA, fileName, false);
	LogCaller();

	HANDLE ret  = INVALID_HANDLE_VALUE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szFindFirstFileExA, fileName, newpath, ignoreIt, true, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstFileExA(path, fiil, findFileData, fiso, searchFilter, addFlags);
#else
		ret = drv::hookFindFirstFileExA(path, fiil, findFileData, fiso, searchFilter, addFlags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstFileExA(path, fiil, findFileData, fiso, searchFilter, addFlags));

		if( fiil == FindExInfoStandard )
			ret  =  FindFilePrepList(fileName, path, (WIN32_FIND_DATAA*)findFileData, ret, path == newpath);

		if( ret  == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileExW(LPCWSTR fileName, FINDEX_INFO_LEVELS fiil, VOID* findFileData, FINDEX_SEARCH_OPS fiso, VOID* searchFilter, DWORD addFlags)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstFileExW(fileName, fiil, findFileData, fiso, searchFilter, addFlags);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileExW, hookFindFirstFileExW);
	LOGWFS(szFindFirstFileExW, fileName, false);
	LogCaller();

	HANDLE  ret  = INVALID_HANDLE_VALUE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szFindFirstFileExW, fileName, newpath, ignoreIt, true, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifFindFirstFileExW(path, fiil, findFileData, fiso, searchFilter, addFlags);
#else
		ret = drv::hookFindFirstFileExW(path, fiil, findFileData, fiso, searchFilter, addFlags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, FindFirstFileExW(path, fiil, findFileData, fiso, searchFilter, addFlags));

		if( fiil == FindExInfoStandard )
			ret  =  FindFilePrepList(fileName, path, (WIN32_FIND_DATAW*)findFileData, ret, path == newpath);

		if( ret  == INVALID_HANDLE_VALUE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookFindNextFileA(HANDLE hFindFile, WIN32_FIND_DATAA* findFileData)
{
	if( gCallSyst || gByPassWFS )
		return apifFindNextFileA(hFindFile, findFileData);

	GetCaller();
	BEGSERIALIZE(szFindNextFileA, hookFindNextFileA);
	LOGWFS(szFindNextFileA, findFileData ? findFileData->cFileName : (LPCSTR)NULL, false);
	LogCaller();

	bool  ign = false;
	BOOL  ret = FALSE;
	DWORD err = ERROR_NO_MORE_FILES;

	if( gPipeData.wfsMerge )
	{
		gFindFiles.Lock();

		findFilesListIt lIt = gFindFiles.Find(hFindFile);

		if( findFileData && lIt != gFindFiles.end() )
		{
			CALLREDIRD();
			ign = true;

#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(0, lIt->wildCard.c_str(), szFindNextFileA, WFSACCESS, true);
#endif
/*			for( cfindFilesIt it = lIt->begin(); it != lIt->end(); ++it )
			{
				if( it->wfd.cFileName == lIt->prevFile )
				{
					it++;

					if( it != lIt->end() )
					{
						FindFileGet(it, *findFileData, *lIt);
						ret = TRUE;
						err = 0;
					}

					break;
				}
			}*/
			findFile ff;
			wcscpy  (ff.wfd.cFileName, lIt->prevFile.c_str());
			cfindFilesIt it = lIt->find(ff), eIt = lIt->end();

			if( it != eIt && ++it != eIt )
			{
				FindFileGet(it, *findFileData, *lIt);
				ret = TRUE;
				err = 0;
			}
		}

		gFindFiles.Unlock();
	}

	if( !ign )
	{
#ifdef DISCOVER
		if( gPipeData.discovery )
			DiscoverIt(0, (LPCSTR)NULL, szFindNextFileA, WFSACCESS);
#endif
		ByPassWFSBeg();
		ret = apifFindNextFileA(hFindFile, findFileData);
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindNextFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookFindNextFileW(HANDLE hFindFile, WIN32_FIND_DATAW* findFileData)
{
	if( gCallSyst || gByPassWFS )
		return apifFindNextFileW(hFindFile, findFileData);

	GetCaller();
	BEGSERIALIZE(szFindNextFileW, hookFindNextFileW);
	LOGWFS(szFindNextFileW, findFileData ? findFileData->cFileName : (LPCWSTR)NULL, false);
	LogCaller();

	bool  ign = false;
	BOOL  ret = FALSE;
	DWORD err = ERROR_NO_MORE_FILES;

	if( gPipeData.wfsMerge )
	{
		gFindFiles.Lock();

		findFilesListIt lIt = gFindFiles.Find(hFindFile);

		if( findFileData && lIt != gFindFiles.end() )
		{
			CALLREDIRD();
			ign = true;

#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(0, lIt->wildCard.c_str(), szFindNextFileW, WFSACCESS, true);
#endif
/*			for( cfindFilesIt it = lIt->begin(); it != lIt->end(); ++it )
			{
				if( it->wfd.cFileName == lIt->prevFile )
				{
					it++;

					if( it != lIt->end() )
					{
						FindFileGet(it, *findFileData, *lIt);
						ret = TRUE;
						err = 0;
					}

					break;
				}
			}*/
			findFile ff;
			wcscpy  (ff.wfd.cFileName, lIt->prevFile.c_str());
			cfindFilesIt it = lIt->find(ff), eIt = lIt->end();

			if( it != eIt && ++it != eIt )
			{
				FindFileGet(it, *findFileData, *lIt);
				ret = TRUE;
				err = 0;
			}
		}

		gFindFiles.Unlock();
	}

	if( !ign )
	{
#ifdef DISCOVER
		if( gPipeData.discovery )
			DiscoverIt(0, (LPCSTR)NULL, szFindNextFileW, WFSACCESS);
#endif
		ByPassWFSBeg();
		ret = apifFindNextFileW(hFindFile, findFileData);
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindNextFileW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookFindClose(HANDLE hFindFile)
{
	if( gCallSyst || gByPassWFS )
		return apifFindClose(hFindFile);

	GetCaller();
	BEGSERIALIZE(szFindClose, hookFindClose);
	LOGWFS(szFindClose, (LPCSTR)NULL, false);
	LogCaller();

	bool  ign = false;
	BOOL  ret = TRUE;
	DWORD err = 0;

	if( gPipeData.wfsMerge )
	{
		gFindFiles.Lock();

		findFilesListIt lIt = gFindFiles.Find(hFindFile);

		if( lIt != gFindFiles.end() )
		{
			CALLREDIRD();
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(0, lIt->wildCard.c_str(), szFindClose, WFSACCESS, true);
#endif
			gFindFiles.erase(lIt);
			ign = true;
			ret = TRUE;
			err = 0;
		}

		gFindFiles.Unlock();
	}

	if( !ign )
	{
#ifdef DISCOVER
		if( gPipeData.discovery )
			DiscoverIt(0, (LPCSTR)NULL, szFindClose, WFSACCESS);
#endif
		ByPassWFSBeg();
		ret = apifFindClose(hFindFile);
		err = GetLastError();
		ByPassWFSEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindClose);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetBinaryTypeA(LPCSTR fileName, DWORD* fileType)
{
	if( gCallSyst || gByPassWFS )
		return apifGetBinaryTypeA(fileName, fileType);

	GetCaller();
	BEGSERIALIZE(szGetBinaryTypeA, hookGetBinaryTypeA);
	LOGWFS(szGetBinaryTypeA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetBinaryTypeA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetBinaryTypeA(path, fileType);
#else
		ret = drv::hookGetBinaryTypeA(path, fileType);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetBinaryTypeA(path, fileType));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetBinaryTypeA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetBinaryTypeW(LPCWSTR fileName, DWORD* fileType)
{
	if( gCallSyst || gByPassWFS )
		return apifGetBinaryTypeW(fileName, fileType);

	GetCaller();
	BEGSERIALIZE(szGetBinaryTypeW, hookGetBinaryTypeW);
	LOGWFS(szGetBinaryTypeW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetBinaryTypeW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetBinaryTypeW(path, fileType);
#else
		ret = drv::hookGetBinaryTypeW(path, fileType);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetBinaryTypeW(path, fileType));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetBinaryTypeW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCompressedFileSizeA(LPCSTR fileName, DWORD* fileSizeHigh)
{
	if( gCallSyst || gByPassWFS )
		return apifGetCompressedFileSizeA(fileName, fileSizeHigh);

	GetCaller();
	BEGSERIALIZE(szGetCompressedFileSizeA, hookGetCompressedFileSizeA);
	LOGWFS(szGetCompressedFileSizeA, fileName, false);
	LogCaller();

	DWORD  ret  = 0xFFFFFFFF;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetCompressedFileSizeA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetCompressedFileSizeA(path, fileSizeHigh);
#else
		ret = drv::hookGetCompressedFileSizeA(path, fileSizeHigh);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetCompressedFileSizeA(path, fileSizeHigh));

		if( ret == 0xFFFFFFFF )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetCompressedFileSizeA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCompressedFileSizeW(LPCWSTR fileName, DWORD* fileSizeHigh)
{
	if( gCallSyst || gByPassWFS )
		return apifGetCompressedFileSizeW(fileName, fileSizeHigh);

	GetCaller();
	BEGSERIALIZE(szGetCompressedFileSizeW, hookGetCompressedFileSizeW);
	LOGWFS(szGetCompressedFileSizeW, fileName, false);
	LogCaller();

	DWORD   ret  = 0xFFFFFFFF;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetCompressedFileSizeW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetCompressedFileSizeW(path, fileSizeHigh);
#else
		ret = drv::hookGetCompressedFileSizeW(path, fileSizeHigh);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetCompressedFileSizeW(path, fileSizeHigh));

		if( ret == 0xFFFFFFFF )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetCompressedFileSizeW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCurrentDirectoryA(DWORD buflen, LPSTR buffer)
{
	if( gCallSyst || gByPassWFS )
		return apifGetCurrentDirectoryA(buflen, buffer);

	GetCaller();
	BEGSERIALIZE(szGetCurrentDirectoryA, hookGetCurrentDirectoryA);
	LOGWFS(szGetCurrentDirectoryA, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifGetCurrentDirectoryA(buflen, buffer);
#else
	DWORD ret = drv::hookGetCurrentDirectoryA(buflen, buffer);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, GetCurrentDirectoryA(buflen, buffer));

	LOGWFS("system ret", buffer, true);

#ifdef DISCOVER
	DWORD hash;
	CHAR  discopth[MAXPATH] = "";
	bool  ignoreIt          = false;

	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, buffer, szGetCurrentDirectoryA, WFSACCESS);
		if( buffer ) strcpy(discopth, buffer);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( ret && !ByPassModule() )
	{
		if( UnChangePath(buffer, false, buflen, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", buffer, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, discopth, szGetCurrentDirectoryA, WFSACCESS, true);
#endif
		}
	}
#ifdef DISCOVER
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szGetCurrentDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCurrentDirectoryW(DWORD buflen, LPWSTR buffer)
{
	if( gCallSyst || gByPassWFS )
		return apifGetCurrentDirectoryW(buflen, buffer);

	GetCaller();
	BEGSERIALIZE(szGetCurrentDirectoryW, hookGetCurrentDirectoryW);
	LOGWFS(szGetCurrentDirectoryW, (LPCWSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifGetCurrentDirectoryW(buflen, buffer);
#else
	DWORD ret = drv::hookGetCurrentDirectoryW(buflen, buffer);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, GetCurrentDirectoryW(buflen, buffer));

	LOGWFS("system ret", buffer, true);

#ifdef DISCOVER
	DWORD hash;
	WCHAR discopth[MAXPATH] = L"";
	bool  ignoreIt          = false;

	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, buffer, szGetCurrentDirectoryW, WFSACCESS);
		if( buffer ) wcscpy(discopth, buffer);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( ret && !ByPassModule() )
	{
		if( UnChangePath(buffer, false, buflen, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", buffer, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, discopth, szGetCurrentDirectoryW, WFSACCESS, true);
#endif
		}
	}
#ifdef DISCOVER
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szGetCurrentDirectoryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetDiskFreeSpaceExA(LPCSTR dirName, ULARGE_INTEGER* freeBytes, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFree)
{
	if( gCallSyst || gByPassWFS )
		return apifGetDiskFreeSpaceExA(dirName, freeBytes, totalBytes, totalFree);

	GetCaller();
	BEGSERIALIZE(szGetDiskFreeSpaceExA, hookGetDiskFreeSpaceExA);
	LOGWFS(szGetDiskFreeSpaceExA, dirName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = dirName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetDiskFreeSpaceExA, dirName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetDiskFreeSpaceExA(path, freeBytes, totalBytes, totalFree);
#else
		ret = drv::hookGetDiskFreeSpaceExA(path, freeBytes, totalBytes, totalFree);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetDiskFreeSpaceExA(path, freeBytes, totalBytes, totalFree));
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDiskFreeSpaceExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetDiskFreeSpaceExW(LPCWSTR dirName, ULARGE_INTEGER* freeBytes, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFree)
{
	if( gCallSyst || gByPassWFS )
		return apifGetDiskFreeSpaceExW(dirName, freeBytes, totalBytes, totalFree);

	GetCaller();
	BEGSERIALIZE(szGetDiskFreeSpaceExW, hookGetDiskFreeSpaceExW);
	LOGWFS(szGetDiskFreeSpaceExW, dirName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = dirName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetDiskFreeSpaceExW, dirName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetDiskFreeSpaceExW(path, freeBytes, totalBytes, totalFree);
#else
		ret = drv::hookGetDiskFreeSpaceExW(path, freeBytes, totalBytes, totalFree);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetDiskFreeSpaceExW(path, freeBytes, totalBytes, totalFree));
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDiskFreeSpaceExW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileAttributesA(LPCSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileAttributesA(fileName);

	GetCaller();
	BEGSERIALIZE(szGetFileAttributesA, hookGetFileAttributesA);
	LOGWFS(szGetFileAttributesA, fileName, false);
	LogCaller();

	DWORD  ret  = 0xFFFFFFFF;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetFileAttributesA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileAttributesA(path);
#else
		ret = drv::hookGetFileAttributesA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileAttributesA(path));

		if( ret == 0xFFFFFFFF )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileAttributesW(LPCWSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileAttributesW(fileName);

	GetCaller();
	BEGSERIALIZE(szGetFileAttributesW, hookGetFileAttributesW);
	LOGWFS(szGetFileAttributesW, fileName, false);
	LogCaller();

	DWORD   ret  = 0xFFFFFFFF;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetFileAttributesW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileAttributesW(path);
#else
		ret = drv::hookGetFileAttributesW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileAttributesW(path));

		if( ret == 0xFFFFFFFF )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileAttributesExA(LPCSTR fileName, GET_FILEEX_INFO_LEVELS gfil, VOID* fi)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileAttributesExA(fileName, gfil, fi);

	GetCaller();
	BEGSERIALIZE(szGetFileAttributesExA, hookGetFileAttributesExA);
	LOGWFS(szGetFileAttributesExA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetFileAttributesExA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileAttributesExA(path, gfil, fi);
#else
		ret = drv::hookGetFileAttributesExA(path, gfil, fi);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileAttributesExA(path, gfil, fi));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileAttributesExW(LPCWSTR fileName, GET_FILEEX_INFO_LEVELS gfil, VOID* fi)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileAttributesExW(fileName, gfil, fi);

	GetCaller();
	BEGSERIALIZE(szGetFileAttributesExW, hookGetFileAttributesExW);
	LOGWFS(szGetFileAttributesExW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetFileAttributesExW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileAttributesExW(path, gfil, fi);
#else
		ret = drv::hookGetFileAttributesExW(path, gfil, fi);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileAttributesExW(path, gfil, fi));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileSecurityA(LPCSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileSecurityA(fileName, si, sd, length, lenNeeded);

	GetCaller();
	BEGSERIALIZE(szGetFileSecurityA, hookGetFileSecurityA);
	LOGWFS(szGetFileSecurityA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetFileSecurityA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileSecurityA(path, si, sd, length, lenNeeded);
#else
		ret = drv::hookGetFileSecurityA(path, si, sd, length, lenNeeded);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileSecurityA(path, si, sd, length, lenNeeded));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileSecurityA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileSecurityW(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFileSecurityW(fileName, si, sd, length, lenNeeded);

	GetCaller();
	BEGSERIALIZE(szGetFileSecurityW, hookGetFileSecurityW);
	LOGWFS(szGetFileSecurityW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetFileSecurityW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetFileSecurityW(path, si, sd, length, lenNeeded);
#else
		ret = drv::hookGetFileSecurityW(path, si, sd, length, lenNeeded);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetFileSecurityW(path, si, sd, length, lenNeeded));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileSecurityW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFullPathNameA(LPCSTR fileName, DWORD buflen, LPSTR fpath, LPSTR* filePart)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFullPathNameA(fileName, buflen, fpath, filePart);

	GetCaller();
	BEGSERIALIZE(szGetFullPathNameA, hookGetFullPathNameA);
	LOGWFS(szGetFullPathNameA, fileName, false);
	LogCaller();

	DWORD  ret              = 0;
	DWORD  err              = ERROR_FILE_NOT_FOUND;
	LPCSTR path             = fileName;
	CHAR   newpath[MAXPATH] = "";
	bool   ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szGetFullPathNameA, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( fileName && *fileName )
		{
			strcpy(newpath, fileName);

			if( UnChangePath(newpath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(hash, path, szGetFullPathNameA, WFSACCESS, true);
#endif
				path = newpath;
			}
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	ret = apifGetFullPathNameA(path, buflen, fpath, filePart);
#else
	ret = drv::hookGetFullPathNameA(path, buflen, fpath, filePart);
#endif
	err = GetLastError();
	ByPassWFSEnd();*/
	WFSAPICALL(ret, err, GetFullPathNameA(path, buflen, fpath, filePart));

	LOGWFS("system ret", fpath, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetFullPathNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFullPathNameW(LPCWSTR fileName, DWORD buflen, LPWSTR fpath, LPWSTR* filePart)
{
	if( gCallSyst || gByPassWFS )
		return apifGetFullPathNameW(fileName, buflen, fpath, filePart);

	GetCaller();
	BEGSERIALIZE(szGetFullPathNameW, hookGetFullPathNameW);
	LOGWFS(szGetFullPathNameW, fileName, false);
	LogCaller();

	DWORD   ret              = 0;
	DWORD   err              = ERROR_FILE_NOT_FOUND;
	LPCWSTR path             = fileName;
	WCHAR   newpath[MAXPATH] = L"";
	bool    ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szGetFullPathNameW, WFSACCESS);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( fileName && *fileName )
		{
			wcscpy(newpath, fileName);

			if( UnChangePath(newpath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(hash, path, szGetFullPathNameW, WFSACCESS, true);
#endif
				path = newpath;
			}
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	ret = apifGetFullPathNameW(path, buflen, fpath, filePart);
#else
	ret = drv::hookGetFullPathNameW(path, buflen, fpath, filePart);
#endif
	err = GetLastError();
	ByPassWFSEnd();*/
	WFSAPICALL(ret, err, GetFullPathNameW(path, buflen, fpath, filePart));

	LOGWFS("system ret", fpath, true);

	LOGRET(ret);
	ENDSERIALIZE(szGetFullPathNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetLongPathNameA(LPCSTR shortPath, LPSTR longPath, DWORD buflen)
{
	if( gCallSyst || gByPassWFS )
		return apifGetLongPathNameA(shortPath, longPath, buflen);

	GetCaller();
	BEGSERIALIZE(szGetLongPathNameA, hookGetLongPathNameA);
	LOGWFS(szGetLongPathNameA, shortPath, false);
	LogCaller();

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = shortPath;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetLongPathNameA, shortPath, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetLongPathNameA(path, longPath, buflen);
#else
		ret = drv::hookGetLongPathNameA(path, longPath, buflen);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetLongPathNameA(path, longPath, buflen));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);

		LOGWFS("system ret", longPath, true);

#ifdef DISCOVER
		if( gPipeData.discovery != 1 )
		{
#endif
		if( ret )
		{
			if( UnChangePath(longPath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", longPath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(0, shortPath, szGetLongPathNameA, WFSACCESS, true);
#endif
			}
		}
#ifdef DISCOVER
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetLongPathNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetLongPathNameW(LPCWSTR shortPath, LPWSTR longPath, DWORD buflen)
{
	if( gCallSyst || gByPassWFS )
		return apifGetLongPathNameW(shortPath, longPath, buflen);

	GetCaller();
	BEGSERIALIZE(szGetLongPathNameW, hookGetLongPathNameW);
	LOGWFS(szGetLongPathNameW, shortPath, false);
	LogCaller();

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = shortPath;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetLongPathNameW, shortPath, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetLongPathNameW(path, longPath, buflen);
#else
		ret = drv::hookGetLongPathNameW(path, longPath, buflen);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetLongPathNameW(path, longPath, buflen));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);

		LOGWFS("system ret", longPath, true);

#ifdef DISCOVER
		if( gPipeData.discovery != 1 )
		{
#endif
		if( ret )
		{
			if( UnChangePath(longPath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", longPath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(0, shortPath, szGetLongPathNameW, WFSACCESS, true);
#endif
			}
		}
#ifdef DISCOVER
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetLongPathNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetModuleFileNameA(HMODULE hModule, LPSTR fileName, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetModuleFileNameA(hModule, fileName, size);

	GetCaller();
	BEGSERIALIZE(szGetModuleFileNameA, hookGetModuleFileNameA);
	LOGWFS(szGetModuleFileNameA, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifGetModuleFileNameA(hModule, fileName, size);
#else
	DWORD ret = drv::hookGetModuleFileNameA(hModule, fileName, size);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, GetModuleFileNameA(hModule, fileName, size));

	LOGWFS("system ret", fileName, true);

#ifdef DISCOVER
	DWORD hash;
	CHAR  discopth[MAXPATH] = "";
	bool  ignoreIt          = false;

	if( ret && gPipeData.discovery )
	{
		hash = DiscoverIt(0, fileName, szGetModuleFileNameA, WFSACCESS);
		if( fileName ) strcpy(discopth, fileName);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( ret && !ByPassModule() )
	{
		if( UnChangePath(fileName, true, size, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", fileName, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, discopth, szGetModuleFileNameA, WFSACCESS, true);
#endif
		}
	}
#ifdef DISCOVER
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szGetModuleFileNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetModuleFileNameW(HMODULE hModule, LPWSTR fileName, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetModuleFileNameW(hModule, fileName, size);

	GetCaller();
	BEGSERIALIZE(szGetModuleFileNameW, hookGetModuleFileNameW);
	LOGWFS(szGetModuleFileNameW, (LPCWSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifGetModuleFileNameW(hModule, fileName, size);
#else
	DWORD ret = drv::hookGetModuleFileNameW(hModule, fileName, size);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, GetModuleFileNameW(hModule, fileName, size));

	LOGWFS("system ret", fileName, true);

#ifdef DISCOVER
	DWORD hash;
	WCHAR discopth[MAXPATH] = L"";
	bool  ignoreIt          = false;

	if( ret && gPipeData.discovery )
	{
		hash = DiscoverIt(0, fileName, szGetModuleFileNameW, WFSACCESS);
		if( fileName ) wcscpy(discopth, fileName);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( ret && !ByPassModule() )
	{
		if( UnChangePath(fileName, true, size, ret) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", fileName, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, discopth, szGetModuleFileNameW, WFSACCESS, true);
#endif
		}
	}
#ifdef DISCOVER
	}
#endif

	LOGRET(ret);
	ENDSERIALIZE(szGetModuleFileNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HMODULE __stdcall hookGetModuleHandleA(LPCSTR moduleName)
{
	if( gCallSyst || gByPassWFS )
		return apifGetModuleHandleA(moduleName);

	GetCaller();
	BEGSERIALIZE(szGetModuleHandleA, hookGetModuleHandleA);
	LOGWFS(szGetModuleHandleA, moduleName, false);
	LogCaller();

	HMODULE ret  = NULL;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCSTR  path = moduleName;
	CHAR    newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetModuleHandleA, moduleName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetModuleHandleA(path);
#else
		ret = drv::hookGetModuleHandleA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetModuleHandleA(path));
	}

	LOGERR(ret, err);
	ENDSERIALIZE(szGetModuleHandleA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HMODULE __stdcall hookGetModuleHandleW(LPCWSTR moduleName)
{
	if( gCallSyst || gByPassWFS )
		return apifGetModuleHandleW(moduleName);

	GetCaller();
	BEGSERIALIZE(szGetModuleHandleW, hookGetModuleHandleW);
	LOGWFS(szGetModuleHandleW, moduleName, false);
	LogCaller();

	HMODULE ret  = NULL;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = moduleName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetModuleHandleW, moduleName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetModuleHandleW(path);
#else
		ret = drv::hookGetModuleHandleW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetModuleHandleW(path));
	}

	LOGERR(ret, err);
	ENDSERIALIZE(szGetModuleHandleW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetShortPathNameA(LPCSTR longPath, LPSTR shortPath, DWORD buflen)
{
	if( gCallSyst || gByPassWFS )
		return apifGetShortPathNameA(longPath, shortPath, buflen);

	GetCaller();
	BEGSERIALIZE(szGetShortPathNameA, hookGetShortPathNameA);
	LOGWFS(szGetShortPathNameA, longPath, false);
	LogCaller();

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = longPath;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szGetShortPathNameA, longPath, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetShortPathNameA(path, shortPath, buflen);
#else
		ret = drv::hookGetShortPathNameA(path, shortPath, buflen);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetShortPathNameA(path, shortPath, buflen));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);

		LOGWFS("system ret", shortPath, true);

#ifdef DISCOVER
		if( gPipeData.discovery != 1 )
		{
#endif
		if( ret )
		{
			if( UnChangePath(shortPath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", shortPath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(0, longPath, szGetShortPathNameA, WFSACCESS, true);
#endif
			}
		}
#ifdef DISCOVER
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetShortPathNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetShortPathNameW(LPCWSTR longPath, LPWSTR shortPath, DWORD buflen)
{
	if( gCallSyst || gByPassWFS )
		return apifGetShortPathNameW(longPath, shortPath, buflen);

	GetCaller();
	BEGSERIALIZE(szGetShortPathNameW, hookGetShortPathNameW);
	LOGWFS(szGetShortPathNameW, longPath, false);
	LogCaller();

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = longPath;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szGetShortPathNameW, longPath, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetShortPathNameW(path, shortPath, buflen);
#else
		ret = drv::hookGetShortPathNameW(path, shortPath, buflen);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetShortPathNameW(path, shortPath, buflen));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);

		LOGWFS("system ret", shortPath, true);

#ifdef DISCOVER
		if( gPipeData.discovery != 1 )
		{
#endif
		if( ret )
		{
			if( UnChangePath(shortPath, false, buflen, ret) )
			{
				CALLREDIRD();
				LOGWFS("***** Changing path *****", shortPath, true);
#ifdef DISCOVER
				if( gPipeData.discovery )
					DiscoverIt(0, longPath, szGetShortPathNameW, WFSACCESS, true);
#endif
			}
		}
#ifdef DISCOVER
		}
#endif
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetShortPathNameW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryA(LPCSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifLoadLibraryA(fileName);

	GetCaller();
	BEGSERIALIZE(szLoadLibraryA, hookLoadLibraryA);
	LOGWFS(szLoadLibraryA, fileName, false);
	LogCaller();

	HINSTANCE ret  = NULL;
	DWORD     err  = ERROR_FILE_NOT_FOUND;
	LPCSTR    path = fileName;
	CHAR      newpath[MAXPATH];
	bool      ignoreIt;

	if( RedirectPath(szLoadLibraryA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLoadLibraryA(path);
#else
		ret = drv::hookLoadLibraryA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LoadLibraryA(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szLoadLibraryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryW(LPCWSTR fileName)
{
	if( gCallSyst || gByPassWFS )
		return apifLoadLibraryW(fileName);

	GetCaller();
	BEGSERIALIZE(szLoadLibraryW, hookLoadLibraryW);
	LOGWFS(szLoadLibraryW, fileName, false);
	LogCaller();

	HINSTANCE ret  = NULL;
	DWORD     err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR   path = fileName;
	WCHAR     newpath[MAXPATH];
	bool      ignoreIt;

	if( RedirectPath(szLoadLibraryW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLoadLibraryW(path);
#else
		ret = drv::hookLoadLibraryW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LoadLibraryW(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szLoadLibraryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryExA(LPCSTR fileName, HANDLE hFile, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifLoadLibraryExA(fileName, hFile, flags);

	GetCaller();
	BEGSERIALIZE(szLoadLibraryExA, hookLoadLibraryExA);
	LOGWFS(szLoadLibraryExA, fileName, false);
	LogCaller();

	HINSTANCE ret  = NULL;
	DWORD     err  = ERROR_FILE_NOT_FOUND;
	LPCSTR    path = fileName;
	CHAR      newpath[MAXPATH];
	bool      ignoreIt;

	if( RedirectPath(szLoadLibraryExA, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLoadLibraryExA(path, hFile, flags);
#else
		ret = drv::hookLoadLibraryExA(path, hFile, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LoadLibraryExA(path, hFile, flags));
	}

	LOGRET(ret);
	ENDSERIALIZE(szLoadLibraryExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryExW(LPCWSTR fileName, HANDLE hFile, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifLoadLibraryExW(fileName, hFile, flags);

	GetCaller();
	BEGSERIALIZE(szLoadLibraryExW, hookLoadLibraryExW);
	LOGWFS(szLoadLibraryExW, fileName, false);
	LogCaller();

	HINSTANCE ret  = NULL;
	DWORD     err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR   path = fileName;
	WCHAR     newpath[MAXPATH];
	bool      ignoreIt;

	if( RedirectPath(szLoadLibraryExW, fileName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifLoadLibraryExW(path, hFile, flags);
#else
		ret = drv::hookLoadLibraryExW(path, hFile, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, LoadLibraryExW(path, hFile, flags));
	}

	LOGRET(ret);
	ENDSERIALIZE(szLoadLibraryExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileA(LPCSTR oldFileName, LPCSTR newFileName)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileA(oldFileName, newFileName);

	GetCaller();
	BEGSERIALIZE(szMoveFileA, hookMoveFileA);
	LOGWFS(szMoveFileA, oldFileName, false);
	LOGWFS(" ",         newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileA, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileA, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileA(opath, npath);
#else
		ret = drv::hookMoveFileA(opath, npath);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileA(opath, npath));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileW(LPCWSTR oldFileName, LPCWSTR newFileName)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileW(oldFileName, newFileName);

	GetCaller();
	BEGSERIALIZE(szMoveFileW, hookMoveFileW);
	LOGWFS(szMoveFileW, oldFileName, false);
	LOGWFS(" ",         newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileW, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileW, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileW(opath, npath);
#else
		ret = drv::hookMoveFileW(opath, npath);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileW(opath, npath));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileExA(LPCSTR oldFileName, LPCSTR newFileName, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileExA(oldFileName, newFileName, flags);

	GetCaller();
	BEGSERIALIZE(szMoveFileExA, hookMoveFileExA);
	LOGWFS(szMoveFileExA, oldFileName, false);
	LOGWFS(" ",           newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileExA, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileExA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileExA, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileExA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileExA(opath, npath, flags);
#else
		ret = drv::hookMoveFileExA(opath, npath, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileExA(opath, npath, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileExW(LPCWSTR oldFileName, LPCWSTR newFileName, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileExW(oldFileName, newFileName, flags);

	GetCaller();
	BEGSERIALIZE(szMoveFileExW, hookMoveFileExW);
	LOGWFS(szMoveFileExW, oldFileName, false);
	LOGWFS(" ",           newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileExW, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileExW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileExW, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileExW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileExW(opath, npath, flags);
#else
		ret = drv::hookMoveFileExW(opath, npath, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileExW(opath, npath, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileWithProgressA(LPCSTR oldFileName, LPCSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileWithProgressA(oldFileName, newFileName, progRoutine, data, flags);

	GetCaller();
	BEGSERIALIZE(szMoveFileWithProgressA, hookMoveFileWithProgressA);
	LOGWFS(szMoveFileWithProgressA, oldFileName, false);
	LOGWFS(" ",                     newFileName, false);
	LogCaller();

	BOOL   ret      = FALSE;
	DWORD  err      = ERROR_FILE_NOT_FOUND;
	LPCSTR opath    = oldFileName, npath = newFileName;
	CHAR   onewpath[MAXPATH] = "", nnewpath[MAXPATH] = "";
	bool   ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileWithProgressA, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileWithProgressA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileWithProgressA, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileWithProgressA, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileWithProgressA(opath, npath, progRoutine, data, flags);
#else
		ret = drv::hookMoveFileWithProgressA(opath, npath, progRoutine, data, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileWithProgressA(opath, npath, progRoutine, data, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileWithProgressA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookMoveFileWithProgressW(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMoveFileWithProgressW(oldFileName, newFileName, progRoutine, data, flags);

	GetCaller();
	BEGSERIALIZE(szMoveFileWithProgressW, hookMoveFileWithProgressW);
	LOGWFS(szMoveFileWithProgressW, oldFileName, false);
	LOGWFS(" ",                     newFileName, false);
	LogCaller();

	BOOL    ret      = FALSE;
	DWORD   err      = ERROR_FILE_NOT_FOUND;
	LPCWSTR opath    = oldFileName,  npath = newFileName;
	WCHAR   onewpath[MAXPATH] = L"", nnewpath[MAXPATH] = L"";
	bool    ignoreIt = false;

#ifdef DISCOVER
	DWORD hasho, hashn;
	if( gPipeData.discovery )
	{
		hasho = DiscoverIt(0, opath, szMoveFileWithProgressW, WFSDELETE);
		hashn = DiscoverIt(0, npath, szMoveFileWithProgressW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(oldFileName, onewpath, false, false) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of old file *****", onewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hasho, opath, szMoveFileWithProgressW, WFSDELETE, true);
#endif
			opath = onewpath;
		}
		else
		{
			if( oldFileName && IgnorePath(oldFileName) )
				ignoreIt = true;
		}

		if( ValidatePath(newFileName, nnewpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path of new file *****", nnewpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hashn, npath, szMoveFileWithProgressW, WFSCREATE, true);
#endif
			npath = nnewpath;

			if( !PathExists(npath) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(npath, NULL);
		}
		else
		{
			if( newFileName && IgnorePath(newFileName) )
				ignoreIt = true;
		}
	}
#ifdef DISCOVER
	}
#endif

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifMoveFileWithProgressW(opath, npath, progRoutine, data, flags);
#else
		ret = drv::hookMoveFileWithProgressW(opath, npath, progRoutine, data, flags);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, MoveFileWithProgressW(opath, npath, progRoutine, data, flags));

		if( ret == FALSE )
			VerifyPathNF(opath, onewpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileWithProgressW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HFILE __stdcall hookOpenFile(LPCSTR fileName, OFSTRUCT* ofs, UINT style)
{
	if( gCallSyst || gByPassWFS )
		return apifOpenFile(fileName, ofs, style);

	GetCaller();
	BEGSERIALIZE(szOpenFile, hookOpenFile);
	LOGWFS(szOpenFile, fileName, false);
	LogCaller();

#ifdef _LOGWFS
	{
		CHAR msg[256] = "style:";
		if( (style &  OF_CREATE)    == OF_CREATE    ) strcat(msg, " create");
		if( (style &  OF_DELETE)    == OF_DELETE    ) strcat(msg, " delete");
		if( (style &  OF_PROMPT)    == OF_PROMPT    ) strcat(msg, " prompt");
		if( (style &  OF_READ)      == OF_READ      ) strcat(msg, " read");
		if( (style &  OF_READWRITE) == OF_READWRITE ) strcat(msg, " readwrite");
		if( (style &  OF_WRITE)     == OF_WRITE     ) strcat(msg, " write");
		LOGWFS("", msg, true);
	}
#endif

	HFILE  ret    = HFILE_ERROR;
	DWORD  err    = ERROR_FILE_NOT_FOUND;
	LPCSTR path   = fileName;
	bool   modify = ((style & OF_CREATE)    == OF_CREATE)    ||
					((style & OF_DELETE)    == OF_DELETE)    ||
					((style & OF_PROMPT)    == OF_PROMPT)    ||
					((style & OF_READWRITE) == OF_READWRITE) ||
					((style & OF_WRITE)     == OF_WRITE);
	int    action = modify  ? WFSMODIFY : WFSACCESS;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szOpenFile, fileName, newpath, ignoreIt, false, action) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( modify && !PathExists(path) )
		{
			DWORD oattrs  = PathAttrs(fileName);
			bool  oexists = oattrs  !=   0xFFFFFFFF;
			bool  oisdir  = oexists && ((oattrs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY);

			if( !oisdir ) // ignore directory access attempts
			{
				CreateDirHierarchy(path, NULL); // redirected directory doesn't exist - do its ancestors exist?

				if( oexists && !IgnorePath(fileName) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					CopyFileA(fileName, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifOpenFile(path, ofs, style);
#else
		ret = drv::hookOpenFile(path, ofs, style);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, OpenFile(path, ofs, style));

		if( ret == HFILE_ERROR )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szOpenFile);
	SetLastError(err);
	return ret;
}
#endif

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryA(LPCSTR pathName)
{
	if( gCallSyst || gByPassWFS )
		return apifRemoveDirectoryA(pathName);

	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryA, hookRemoveDirectoryA);
	LOGWFS(szRemoveDirectoryA, pathName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = pathName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szRemoveDirectoryA, pathName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifRemoveDirectoryA(path);
#else
		ret = drv::hookRemoveDirectoryA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, RemoveDirectoryA(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryW(LPCWSTR pathName)
{
	if( gCallSyst || gByPassWFS )
		return apifRemoveDirectoryW(pathName);

	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryW, hookRemoveDirectoryW);
	LOGWFS(szRemoveDirectoryW, pathName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = pathName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szRemoveDirectoryW, pathName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifRemoveDirectoryW(path);
#else
		ret = drv::hookRemoveDirectoryW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, RemoveDirectoryW(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryW);
	SetLastError(err);
	return ret;
}
/*
// ----------------------------------------------------------------------------
BOOL __stdcall hookReplaceFileA(LPCSTR newFileName, LPCSTR oldFileName, LPCSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv)
{
	if( gCallSyst || gByPassWFS )
		return apifReplaceFileA(newFileName, oldFileName, bakFileName, flags, exclude, resv);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szReplaceFileA, hookReplaceFileA);
	LOGWFS(szReplaceFileA, newFileName, false);
	LOGWFS(" ",            oldFileName, false);
	LOGWFS(" ",            bakFileName, false);
	LogCaller();

#ifdef _LOGWFS
	CHAR exeName[MAXPATH];
	GetModuleFileNameA(NULL, exeName,  SIZEOF(exeName));
	astring msg = astring(exeName) + " is attempting a ReplaceFile call that " DLLNAMEA " is not yet equipped to properly redirect.";
	MessageBoxA(NULL, msg.c_str(), DLLNAMEA " Runtime Warning", MB_OK);
#endif

	BOOL  ret = apifReplaceFileA(newFileName, oldFileName, bakFileName, flags, exclude, resv);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szReplaceFileA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookReplaceFileW(LPCWSTR newFileName, LPCWSTR oldFileName, LPCWSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv)
{
	if( gCallSyst || gByPassWFS )
		return apifReplaceFileW(newFileName, oldFileName, bakFileName, flags, exclude, resv);

	// NOTE: not redirecting anything, just logging

	GetCaller();
	BEGSERIALIZE(szReplaceFileW, hookReplaceFileW);
	LOGWFS(szReplaceFileW, newFileName, false);
	LOGWFS(" ",            oldFileName, false);
	LOGWFS(" ",            bakFileName, false);
	LogCaller();

#ifdef _LOGWFS
	CHAR exeName[MAXPATH];
	GetModuleFileNameA(NULL, exeName,  SIZEOF(exeName));
	astring msg = astring(exeName) + " is attempting a ReplaceFile call that " DLLNAMEA " is not yet equipped to properly redirect.";
	MessageBoxA(NULL, msg.c_str(), DLLNAMEA " Runtime Warning", MB_OK);
#endif

	BOOL  ret = apifReplaceFileW(newFileName, oldFileName, bakFileName, flags, exclude, resv);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szReplaceFileW);
	SetLastError(err);
	return ret;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookSearchPathA(LPCSTR path, LPCSTR fileName, LPCSTR ext, DWORD buflen, LPSTR buffer, LPSTR* filePart)
{
	if( gCallSyst || gByPassWFS )
		return apifSearchPathA(path, fileName, ext, buflen, buffer, filePart);

	GetCaller();
	BEGSERIALIZE(szSearchPathA, hookSearchPathA);
	LOGWFS(szSearchPathA, path, false);
	LOGWFS(" ", fileName, false);
	LOGWFS(" ", ext,      false);
	LogCaller();

	DWORD  ret  = 0;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR srch = path;
	LPCSTR file = fileName;
	CHAR   newpath[MAXPATH], newfile[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szSearchPathA, path, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		srch = newpath;
	}

	if( RedirectPath(szSearchPathA, fileName, newfile, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing file *****", newfile, true);
		file = newfile;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSearchPathA(srch, file, ext, buflen, buffer, filePart);
#else
		ret = drv::hookSearchPathA(srch, file, ext, buflen, buffer, filePart);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SearchPathA(srch, file, ext, buflen, buffer, filePart));

		if( ret && UnChangePath(buffer, false, buflen, ret) )
		{
			if( filePart )
			{
				CHAR drv[_MAX_DRIVE], dir[_MAX_DIR];
				_splitpath(buffer, drv, dir, NULL, NULL);
				*filePart = buffer + strlen(drv) + strlen(dir);
			}
		}
	}

	LOGERR(ret,  err);
	ENDSERIALIZE(szSearchPathA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookSearchPathW(LPCWSTR path, LPCWSTR fileName, LPCWSTR ext, DWORD buflen, LPWSTR buffer, LPWSTR* filePart)
{
	if( gCallSyst || gByPassWFS )
		return apifSearchPathW(path, fileName, ext, buflen, buffer, filePart);

	GetCaller();
	BEGSERIALIZE(szSearchPathW, hookSearchPathW);
	LOGWFS(szSearchPathW, path, false);
	LOGWFS(" ", fileName, false);
	LOGWFS(" ", ext,      false);
	LogCaller();

	DWORD   ret  = 0;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR srch = path;
	LPCWSTR file = fileName;
	WCHAR   newpath[MAXPATH], newfile[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szSearchPathW, path, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		srch = newpath;
	}

	if( RedirectPath(szSearchPathW, fileName, newfile, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing file *****", newfile, true);
		file = newfile;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSearchPathW(srch, file, ext, buflen, buffer, filePart);
#else
		ret = drv::hookSearchPathW(srch, file, ext, buflen, buffer, filePart);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SearchPathW(srch, file, ext, buflen, buffer, filePart));

		if( ret && UnChangePath(buffer, false, buflen, ret) )
		{
			if( filePart )
			{
				WCHAR drv[_MAX_DRIVE], dir[_MAX_DIR];
				_wsplitpath(buffer, drv, dir, NULL, NULL);
				*filePart = buffer + wcslen(drv) + wcslen(dir);
			}
		}
	}

	LOGERR(ret,  err);
	ENDSERIALIZE(szSearchPathW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetCurrentDirectoryA(LPCSTR pathName)
{
	if( gCallSyst || gByPassWFS )
		return apifSetCurrentDirectoryA(pathName);

	GetCaller();
	BEGSERIALIZE(szSetCurrentDirectoryA, hookSetCurrentDirectoryA);
	LOGWFS(szSetCurrentDirectoryA, pathName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = pathName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szSetCurrentDirectoryA, pathName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetCurrentDirectoryA(path);
#else
		ret = drv::hookSetCurrentDirectoryA(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetCurrentDirectoryA(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetCurrentDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetCurrentDirectoryW(LPCWSTR pathName)
{
	if( gCallSyst || gByPassWFS )
		return apifSetCurrentDirectoryW(pathName);

	GetCaller();
	BEGSERIALIZE(szSetCurrentDirectoryW, hookSetCurrentDirectoryW);
	LOGWFS(szSetCurrentDirectoryW, pathName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = pathName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szSetCurrentDirectoryW, pathName, newpath, ignoreIt, false, WFSACCESS) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetCurrentDirectoryW(path);
#else
		ret = drv::hookSetCurrentDirectoryW(path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetCurrentDirectoryW(path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetCurrentDirectoryW);
	SetLastError(err);
	return ret;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileAttributesA(LPCSTR fileName, DWORD fileAttrs)
{
	if( gCallSyst || gByPassWFS )
		return apifSetFileAttributesA(fileName, fileAttrs);

	GetCaller();
	BEGSERIALIZE(szSetFileAttributesA, hookSetFileAttributesA);
	LOGWFS(szSetFileAttributesA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szSetFileAttributesA, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetFileAttributesA(path, fileAttrs);
#else
		ret = drv::hookSetFileAttributesA(path, fileAttrs);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetFileAttributesA(path, fileAttrs));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileAttributesA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileAttributesW(LPCWSTR fileName, DWORD fileAttrs)
{
	if( gCallSyst || gByPassWFS )
		return apifSetFileAttributesW(fileName, fileAttrs);

	GetCaller();
	BEGSERIALIZE(szSetFileAttributesW, hookSetFileAttributesW);
	LOGWFS(szSetFileAttributesW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szSetFileAttributesW, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetFileAttributesW(path, fileAttrs);
#else
		ret = drv::hookSetFileAttributesW(path, fileAttrs);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetFileAttributesW(path, fileAttrs));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileAttributesW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileSecurityA(LPCSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd)
{
	if( gCallSyst || gByPassWFS )
		return apifSetFileSecurityA(fileName, si, sd);

	GetCaller();
	BEGSERIALIZE(szSetFileSecurityA, hookSetFileSecurityA);
	LOGWFS(szSetFileSecurityA, fileName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = fileName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szSetFileSecurityA, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetFileSecurityA(path, si, sd);
#else
		ret = drv::hookSetFileSecurityA(path, si, sd);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetFileSecurityA(path, si, sd));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileSecurityA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileSecurityW(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd)
{
	if( gCallSyst || gByPassWFS )
		return apifSetFileSecurityW(fileName, si, sd);

	GetCaller();
	BEGSERIALIZE(szSetFileSecurityW, hookSetFileSecurityW);
	LOGWFS(szSetFileSecurityW, fileName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = fileName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szSetFileSecurityW, fileName, newpath, ignoreIt, false, WFSMODIFY) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;

		if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
			CreateDirHierarchy(path, NULL);
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifSetFileSecurityW(path, si, sd);
#else
		ret = drv::hookSetFileSecurityW(path, si, sd);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, SetFileSecurityW(path, si, sd));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileSecurityW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifndef _USENTDLL2
#ifdef REDIRPRF
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPCSTR GetProfilePath(LPCSTR iniFile, LPSTR path)
{
	CHAR drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];

	if( iniFile )
		_splitpath(iniFile, drv, dir, fnm, ext);

//	if( !iniFile || !(*drv) || !(*dir) || !(*fnm) || !(*ext) )
	if( !iniFile || !(*drv) || !(*dir) || !(*fnm) )
	{
		ByPassWFSBeg();
		GetCurrentDirectoryA(MAXPATH, path);
		ByPassWFSEnd();

		if( iniFile )
		{
			strcat(path, "\\");
			strcat(path, iniFile);
		}
		else
			strcat(path, "\\win.ini");

		bool exists = PathExists(path);

		if( !exists )
		{
			ByPassWFSBeg();
			GetWindowsDirectoryA(path, MAXPATH);
			ByPassWFSEnd();

			if( iniFile )
			{
				strcat(path, "\\");
				strcat(path, iniFile);
			}
			else
				strcat(path, "\\win.ini");
		}

		return path;
	}
	else
		strcpy(path, iniFile);

	return iniFile;
}
#endif

// ----------------------------------------------------------------------------
LPCWSTR GetProfilePath(LPCWSTR iniFile, LPWSTR path)
{
	WCHAR drv[_MAX_DRIVE], dir[_MAX_DIR], fnm[_MAX_FNAME], ext[_MAX_EXT];

	if( iniFile )
		_wsplitpath(iniFile, drv, dir, fnm, ext);

//	if( !iniFile || !(*drv) || !(*dir) || !(*fnm) || !(*ext) )
	if( !iniFile || !(*drv) || !(*dir) || !(*fnm) )
	{
		ByPassWFSBeg();
		ntGetCurrentDirectoryW(MAXPATH, path);
		ByPassWFSEnd();

		if( iniFile )
		{
			wcscat(path, L"\\");
			wcscat(path, iniFile);
		}
		else
			wcscat(path, L"\\win.ini");

		bool exists = PathExists(path);

		if( !exists )
		{
			ByPassWFSBeg();
			ntGetWindowsDirectoryW(path, MAXPATH);
			ByPassWFSEnd();

			if( iniFile )
			{
				wcscat(path, L"\\");
				wcscat(path, iniFile);
			}
			else
				wcscat(path, L"\\win.ini");
		}

		return path;
	}
	else
		wcscpy(path, iniFile);

	return iniFile;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool RedirectIniPath(LPCSTR func, LPCSTR sect, LPCSTR key, LPCSTR iniFile, bool write, LPSTR iniPath, LPSTR newpath, bool& ignore, LPCSTR& path)
{
	#ifdef _LOGWFS
	{
		CHAR    spac[64];
		strcpy (spac, func);
		_strset(spac, ' ' );
		LOGWFS (func, sect    ? sect    : "<null>", false);
		LOGWFS (spac, key     ? key     : "<null>", false);
		LOGWFS (spac, iniFile ? iniFile : "<null>", false);
		LogCaller();
	}
	#endif

	bool redir = false;
	ignore     = false;
	path       = iniFile;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
		hash = DiscoverIt(0, path, func, write ? WFSMODIFY : WFSACCESS);

	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		LPCSTR opath = path = GetProfilePath(iniFile, iniPath);
		redir = ValidatePath(path, newpath, false, write);

		if( redir )
		{
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, func, write ? WFSMODIFY : WFSACCESS, true);
#endif
			path = newpath;

			if( write && !PathExists(path) )
			{
				CreateDirHierarchy(path, NULL); // redirected directory doesn't exist - do its ancestors exist?

				if( PathExists(opath) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					CopyFileA(opath, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
		else
		{
			if( path   && IgnorePath(path) )
				ignore =  true;
		}
	}
#ifdef DISCOVER
	}
#endif

	return redir;
}
#endif

// ----------------------------------------------------------------------------
bool RedirectIniPath(LPCSTR func, LPCWSTR sect, LPCWSTR key, LPCWSTR iniFile, bool write, LPWSTR iniPath, LPWSTR newpath, bool& ignore, LPCWSTR& path)
{
	#ifdef _LOGWFS
	{
		WCHAR   spac[64];
		wcscpy (spac, CharToWChar(func).c_str());
		_wcsset(spac, ' ' );
		LOGWFS (func, sect    ? sect    : L"<null>", false);
		LOGWFS (spac, key     ? key     : L"<null>", false);
		LOGWFS (spac, iniFile ? iniFile : L"<null>", false);
		LogCaller();
	}
	#endif

	bool redir = false;
	ignore     = false;
	path       = iniFile;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
		hash = DiscoverIt(0, path, func, write ? WFSMODIFY : WFSACCESS);

	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		LPCWSTR opath = path = GetProfilePath(iniFile, iniPath);
		redir = ValidatePath(path, newpath, false, write);

		if( redir )
		{
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, func, write ? WFSMODIFY : WFSACCESS, true);
#endif
			path = newpath;

			if( write && !PathExists(path) )
			{
				CreateDirHierarchy(path, NULL); // redirected directory doesn't exist - do its ancestors exist?

				if( PathExists(opath) )
				{
					LOGWFS("copying system file to redirected file", (LPCSTR)NULL, true);
					ByPassWFSBeg();
					ntCopyFileW(opath, path, FALSE);
					ByPassWFSEnd();
				}
			}
		}
		else
		{
			if( path   && IgnorePath(path) )
				ignore =  true;
		}
	}
#ifdef DISCOVER
	}
#endif

	return redir;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT __stdcall hookGetPrivateProfileIntA(LPCSTR sect, LPCSTR key, INT def, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileIntA(sect, key, def, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileIntA, hookGetPrivateProfileIntA);

	UINT   ret  = def;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileIntA, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileIntA(sect, key, def, path);
#else
		ret = drv::hookGetPrivateProfileIntA(sect, key, def, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileIntA(sect, key, def, path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileIntA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookGetPrivateProfileIntW(LPCWSTR sect, LPCWSTR key, INT def, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileIntW(sect, key, def, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileIntW, hookGetPrivateProfileIntW);

	UINT    ret  = def;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileIntW, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileIntW(sect, key, def, path);
#else
		ret = drv::hookGetPrivateProfileIntW(sect, key, def, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileIntW(sect, key, def, path));
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileIntW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileSectionA(LPCSTR sect, LPSTR str, DWORD size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileSectionA(sect, str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionA, hookGetPrivateProfileSectionA);

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileSectionA, sect, NULL, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionA(sect, str, size, path);
#else
		ret = drv::hookGetPrivateProfileSectionA(sect, str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileSectionA(sect, str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileSectionA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileSectionW(LPCWSTR sect, LPWSTR str, DWORD size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileSectionW(sect, str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionW, hookGetPrivateProfileSectionW);

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileSectionW, sect, NULL, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionW(sect, str, size, path);
#else
		ret = drv::hookGetPrivateProfileSectionW(sect, str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileSectionW(sect, str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileSectionW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileSectionNamesA(LPSTR str, DWORD size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileSectionNamesA(str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionNamesA, hookGetPrivateProfileSectionNamesA);

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileSectionNamesA, NULL, NULL, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionNamesA(str, size, path);
#else
		ret = drv::hookGetPrivateProfileSectionNamesA(str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileSectionNamesA(str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileSectionNamesA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileSectionNamesW(LPWSTR str, DWORD size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileSectionNamesW(str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionNamesW, hookGetPrivateProfileSectionNamesW);

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileSectionNamesW, NULL, NULL, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionNamesW(str, size, path);
#else
		ret = drv::hookGetPrivateProfileSectionNamesW(str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileSectionNamesW(str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileSectionNamesW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileStringA(LPCSTR sect, LPCSTR key, LPCSTR def, LPSTR str, DWORD size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileStringA(sect, key, def, str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStringA, hookGetPrivateProfileStringA);

	DWORD  ret  = 0;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileStringA, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileStringA(sect, key, def, str, size, path);
#else
		ret = drv::hookGetPrivateProfileStringA(sect, key, def, str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileStringA(sect, key, def, str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileStringA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetPrivateProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileStringW(sect, key, def, str, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStringW, hookGetPrivateProfileStringW);

	DWORD   ret  = 0;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileStringW, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileStringW(sect, key, def, str, size, path);
#else
		ret = drv::hookGetPrivateProfileStringW(sect, key, def, str, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileStringW(sect, key, def, str, size, path));

		if( ret == 0 )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileStringW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetPrivateProfileStructA(LPCSTR sect, LPCSTR key, VOID* pStruct, UINT size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileStructA(sect, key, pStruct, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStructA, hookGetPrivateProfileStructA);

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileStructA, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileStructA(sect, key, pStruct, size, path);
#else
		ret = drv::hookGetPrivateProfileStructA(sect, key, pStruct, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileStructA(sect, key, pStruct, size, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileStructA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetPrivateProfileStructW(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifGetPrivateProfileStructW(sect, key, pStruct, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStructW, hookGetPrivateProfileStructW);

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szGetPrivateProfileStructW, sect, key, iniFile, false, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifGetPrivateProfileStructW(sect, key, pStruct, size, path);
#else
		ret = drv::hookGetPrivateProfileStructW(sect, key, pStruct, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, GetPrivateProfileStructW(sect, key, pStruct, size, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetPrivateProfileStructW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileSectionA(LPCSTR sect, LPCSTR str, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileSectionA(sect, str, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileSectionA, hookWritePrivateProfileSectionA);

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileSectionA, sect, NULL, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileSectionA(sect, str, path);
#else
		ret = drv::hookWritePrivateProfileSectionA(sect, str, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileSectionA(sect, str, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileSectionA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileSectionW(LPCWSTR sect, LPCWSTR str, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileSectionW(sect, str, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileSectionW, hookWritePrivateProfileSectionW);

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileSectionW, sect, NULL, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileSectionW(sect, str, path);
#else
		ret = drv::hookWritePrivateProfileSectionW(sect, str, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileSectionW(sect, str, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileSectionW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileStringA(LPCSTR sect, LPCSTR key, LPCSTR str, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileStringA(sect, key, str, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStringA, hookWritePrivateProfileStringA);

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileStringA, sect, key, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileStringA(sect, key, str, path);
#else
		ret = drv::hookWritePrivateProfileStringA(sect, key, str, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileStringA(sect, key, str, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStringA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR str, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileStringW(sect, key, str, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStringW, hookWritePrivateProfileStringW);

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileStringW, sect, key, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileStringW(sect, key, str, path);
#else
		ret = drv::hookWritePrivateProfileStringW(sect, key, str, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileStringW(sect, key, str, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStringW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileStructA(LPCSTR sect, LPCSTR key, VOID* pStruct, UINT size, LPCSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileStructA(sect, key, pStruct, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStructA, hookWritePrivateProfileStructA);

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_FILE_NOT_FOUND;
	LPCSTR path = iniFile;
	CHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileStructA, sect, key, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileStructA(sect, key, pStruct, size, path);
#else
		ret = drv::hookWritePrivateProfileStructA(sect, key, pStruct, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileStructA(sect, key, pStruct, size, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStructA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWritePrivateProfileStructW(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile)
{
	if( gCallSyst || gByPassWFS )
		return apifWritePrivateProfileStructW(sect, key, pStruct, size, iniFile);

	if( !gMyIniCall ) GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStructW, hookWritePrivateProfileStructW);

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_FILE_NOT_FOUND;
	LPCWSTR path = iniFile;
	WCHAR   iniPath[MAXPATH], newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectIniPath(szWritePrivateProfileStructW, sect, key, iniFile, true, iniPath, newpath, ignoreIt, path) )
	{
		CALLREDIRD();
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifWritePrivateProfileStructW(sect, key, pStruct, size, path);
#else
		ret = drv::hookWritePrivateProfileStructW(sect, key, pStruct, size, path);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, WritePrivateProfileStructW(sect, key, pStruct, size, path));

		if( ret == FALSE )
			VerifyPathNF(path, newpath, err);
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStructW);
	SetLastError(err);
	return ret;
}

#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPSTR GetWinIniPath(LPSTR iniPath)
{
	ByPassWFSBeg();
	GetWindowsDirectoryA(iniPath, MAXPATH);
	ByPassWFSEnd();
	strcat(iniPath, "\\win.ini");
	return iniPath;
}
#endif

// ----------------------------------------------------------------------------
LPWSTR GetWinIniPath(LPWSTR iniPath)
{
	ByPassWFSBeg();
	ntGetWindowsDirectoryW(iniPath, MAXPATH);
	ByPassWFSEnd();
	wcscat(iniPath, L"\\win.ini");
	return iniPath;
}

#ifndef _USENTDLL2
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT __stdcall hookGetProfileIntA(LPCSTR sect, LPCSTR key, INT def)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileIntA(sect, key, def);

	GetCaller();
	BEGSERIALIZE(szGetProfileIntA, hookGetProfileIntA);
	LOGWFS(szGetProfileIntA, sect ? sect : "<null>", false);
	LOGWFS(" ",              key  ? key  : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	UINT  ret  = GetPrivateProfileIntA(sect, key, def, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileIntA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookGetProfileIntW(LPCWSTR sect, LPCWSTR key, INT def)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileIntW(sect, key, def);

	GetCaller();
	BEGSERIALIZE(szGetProfileIntW, hookGetProfileIntW);
	LOGWFS(szGetProfileIntW, sect ? sect : L"<null>", false);
	LOGWFS(" ",              key  ? key  : L"<null>", false);
	LogCaller();


	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	UINT  ret  = ntGetPrivateProfileIntW(sect, key, def, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileIntW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetProfileSectionA(LPCSTR sect, LPSTR str, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileSectionA(sect, str, size);

	GetCaller();
	BEGSERIALIZE(szGetProfileSectionA, hookGetProfileSectionA);
	LOGWFS(szGetProfileSectionA, sect ? sect : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	DWORD ret  = GetPrivateProfileSectionA(sect, str, size, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileSectionA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetProfileSectionW(LPCWSTR sect, LPWSTR str, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileSectionW(sect, str, size);

	GetCaller();
	BEGSERIALIZE(szGetProfileSectionW, hookGetProfileSectionW);
	LOGWFS(szGetProfileSectionW, sect ? sect : L"<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	DWORD ret  = ntGetPrivateProfileSectionW(sect, str, size, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileSectionW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetProfileStringA(LPCSTR sect, LPCSTR key, LPCSTR def, LPSTR str, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileStringA(sect, key, def, str, size);

	GetCaller();
	BEGSERIALIZE(szGetProfileStringA, hookGetProfileStringA);
	LOGWFS(szGetProfileStringA, sect ? sect : "<null>", false);
	LOGWFS(" ",                 key  ? key  : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	DWORD ret  = GetPrivateProfileStringA(sect, key, def, str, size, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileStringA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size)
{
	if( gCallSyst || gByPassWFS )
		return apifGetProfileStringW(sect, key, def, str, size);

	GetCaller();
	BEGSERIALIZE(szGetProfileStringW, hookGetProfileStringW);
	LOGWFS(szGetProfileStringW, sect ? sect : L"<null>", false);
	LOGWFS(" ",                 key  ? key  : L"<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	DWORD ret  = ntGetPrivateProfileStringW(sect, key, def, str, size, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szGetProfileStringW);
	SetLastError(err);
	return ret;
}
#endif // _USENTDLL2

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteProfileSectionA(LPCSTR sect, LPCSTR str)
{
	if( gCallSyst || gByPassWFS )
		return apifWriteProfileSectionA(sect, str);

	GetCaller();
	BEGSERIALIZE(szWriteProfileSectionA, hookWriteProfileSectionA);
	LOGWFS(szWriteProfileSectionA, sect ? sect : "<null>", false);
	LOGWFS(" ",                    str  ? str  : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	BOOL  ret  = WritePrivateProfileSectionA(sect, str, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szWriteProfileSectionA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteProfileSectionW(LPCWSTR sect, LPCWSTR str)
{
	if( gCallSyst || gByPassWFS )
		return apifWriteProfileSectionW(sect, str);

	GetCaller();
	BEGSERIALIZE(szWriteProfileSectionW, hookWriteProfileSectionW);
	LOGWFS(szWriteProfileSectionW, sect ? sect : L"<null>", false);
	LOGWFS(" ",                    str  ? str  : L"<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	BOOL  ret  = ntWritePrivateProfileSectionW(sect, str, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szWriteProfileSectionW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteProfileStringA(LPCSTR sect, LPCSTR key, LPCSTR str)
{
	if( gCallSyst || gByPassWFS )
		return apifWriteProfileStringA(sect, key, str);

	GetCaller();
	BEGSERIALIZE(szWriteProfileStringA, hookWriteProfileStringA);
	LOGWFS(szWriteProfileStringA, sect ? sect : "<null>", false);
	LOGWFS(" ",                   key  ? key  : "<null>", false);
	LOGWFS(" ",                   str  ? str  : "<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	CHAR  iniPath[MAXPATH];
	BOOL  ret  = WritePrivateProfileStringA(sect, key, str, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szWriteProfileStringA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteProfileStringW(LPCWSTR sect, LPCWSTR key, LPCWSTR str)
{
	if( gCallSyst || gByPassWFS )
		return apifWriteProfileStringW(sect, key, str);

	GetCaller();
	BEGSERIALIZE(szWriteProfileStringW, hookWriteProfileStringW);
	LOGWFS(szWriteProfileStringW, sect ? sect : L"<null>", false);
	LOGWFS(" ",                   key  ? key  : L"<null>", false);
	LOGWFS(" ",                   str  ? str  : L"<null>", false);
	LogCaller();

	gMyIniCall = TRUE;
	WCHAR iniPath[MAXPATH];
	BOOL  ret  = ntWritePrivateProfileStringW(sect, key, str, GetWinIniPath(iniPath));
	DWORD err  = GetLastError();
	gMyIniCall = FALSE;

	LOGRET(ret);
	ENDSERIALIZE(szWriteProfileStringW);
	SetLastError(err);
	return ret;
}
#endif // REDIRPRF
#endif // _USENTDLL2

#ifdef WFSNOTIFY
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationA(LPCSTR pathName, BOOL watchTree, DWORD filter)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstChangeNotificationA(pathName, watchTree, filter);

	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationA, hookFindFirstChangeNotificationA);
	LOGWFS(szFindFirstChangeNotificationA, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	HANDLE ret = apifFindFirstChangeNotificationA(pathName, watchTree, filter);
#else
	HANDLE ret = drv::hookFindFirstChangeNotificationA(pathName, watchTree, filter);
#endif
	DWORD  err = GetLastError();
	ByPassWFSEnd();*/
	HANDLE     ret;
	DWORD           err;
	WFSAPICALL(ret, err, FindFirstChangeNotificationA(pathName, watchTree, filter));

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationW(LPCWSTR pathName, BOOL watchTree, DWORD filter)
{
	if( gCallSyst || gByPassWFS )
		return apifFindFirstChangeNotificationW(pathName, watchTree, filter);

	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationW, hookFindFirstChangeNotificationW);
	LOGWFS(szFindFirstChangeNotificationW, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	HANDLE ret = apifFindFirstChangeNotificationW(pathName, watchTree, filter);
#else
	HANDLE ret = drv::hookFindFirstChangeNotificationW(pathName, watchTree, filter);
#endif
	DWORD  err = GetLastError();
	ByPassWFSEnd();*/
	HANDLE     ret;
	DWORD           err;
	WFSAPICALL(ret, err, FindFirstChangeNotificationW(pathName, watchTree, filter));

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookFindNextChangeNotification(HANDLE hHandle)
{
	if( gCallSyst || gByPassWFS )
		return apifFindNextChangeNotification(hHandle);

	GetCaller();
	BEGSERIALIZE(szFindNextChangeNotification, hookFindNextChangeNotification);
	LOGWFS(szFindNextChangeNotification, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifFindNextChangeNotification(hHandle);
#else
	BOOL  ret = drv::hookFindNextChangeNotification(hHandle);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, FindNextChangeNotification(hHandle));

	LOGRET(ret);
	ENDSERIALIZE(szFindNextChangeNotification);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookFindCloseChangeNotification(HANDLE hHandle)
{
	if( gCallSyst || gByPassWFS )
		return apifFindCloseChangeNotification(hHandle);

	GetCaller();
	BEGSERIALIZE(szFindCloseChangeNotification, hookFindCloseChangeNotification);
	LOGWFS(szFindCloseChangeNotification, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifFindCloseChangeNotification(hHandle);
#else
	BOOL  ret = drv::hookFindCloseChangeNotification(hHandle);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, FindCloseChangeNotification(hHandle));

	LOGRET(ret);
	ENDSERIALIZE(szFindCloseChangeNotification);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookMsgWaitForMultipleObjects(DWORD count, LPHANDLE pHandles, BOOL waitAll, DWORD msecs, DWORD wakeMask)
{
	if( gCallSyst || gByPassWFS )
		return apifMsgWaitForMultipleObjects(count, pHandles, waitAll, msecs, wakeMask);

	GetCaller();
	BEGSERIALIZE(szMsgWaitForMultipleObjects, hookMsgWaitForMultipleObjects);
	LOGWFS(szMsgWaitForMultipleObjects, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifMsgWaitForMultipleObjects(count, pHandles, waitAll, msecs, wakeMask);
#else
	DWORD ret = drv::hookMsgWaitForMultipleObjects(count, pHandles, waitAll, msecs, wakeMask);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, MsgWaitForMultipleObjects(count, pHandles, waitAll, msecs, wakeMask));

	LOGRET(ret);
	ENDSERIALIZE(szMsgWaitForMultipleObjects);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookMsgWaitForMultipleObjectsEx(DWORD count, LPHANDLE pHandles, DWORD msecs, DWORD wakeMask, DWORD flags)
{
	if( gCallSyst || gByPassWFS )
		return apifMsgWaitForMultipleObjectsEx(count, pHandles, msecs, wakeMask, flags);

	GetCaller();
	BEGSERIALIZE(szMsgWaitForMultipleObjectsEx, hookMsgWaitForMultipleObjectsEx);
	LOGWFS(szMsgWaitForMultipleObjectsEx, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifMsgWaitForMultipleObjectsEx(count, pHandles, msecs, wakeMask, flags);
#else
	DWORD ret = drv::hookMsgWaitForMultipleObjectsEx(count, pHandles, msecs, wakeMask, flags);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, MsgWaitForMultipleObjectsEx(count, pHandles, msecs, wakeMask, flags));

	LOGRET(ret);
	ENDSERIALIZE(szMsgWaitForMultipleObjectsEx);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookSignalObjectAndWait(HANDLE hSignal, HANDLE hWaitOn, DWORD msecs, BOOL alert)
{
	if( gCallSyst || gByPassWFS )
		return apifSignalObjectAndWait(hSignal, hWaitOn, msecs, alert);

	GetCaller();
	BEGSERIALIZE(szSignalObjectAndWait, hookSignalObjectAndWait);
	LOGWFS(szSignalObjectAndWait, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifSignalObjectAndWait(hSignal, hWaitOn, msecs, alert);
#else
	DWORD ret = drv::hookSignalObjectAndWait(hSignal, hWaitOn, msecs, alert);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, SignalObjectAndWait(hSignal, hWaitOn, msecs, alert));

	LOGRET(ret);
	ENDSERIALIZE(szSignalObjectAndWait);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookWaitForMultipleObjects(DWORD count, CONST HANDLE *pHandles, BOOL waitAll, DWORD msecs)
{
	if( gCallSyst || gByPassWFS )
		return apifWaitForMultipleObjects(count, pHandles, waitAll, msecs);

	GetCaller();
	BEGSERIALIZE(szWaitForMultipleObjects, hookWaitForMultipleObjects);
	LOGWFS(szWaitForMultipleObjects, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifWaitForMultipleObjects(count, pHandles, waitAll, msecs);
#else
	DWORD ret = drv::hookWaitForMultipleObjects(count, pHandles, waitAll, msecs);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, WaitForMultipleObjects(count, pHandles, waitAll, msecs));

	LOGRET(ret);
	ENDSERIALIZE(szWaitForMultipleObjects);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookWaitForMultipleObjectsEx(DWORD count, CONST HANDLE *pHandles, BOOL waitAll, DWORD msecs, BOOL alert)
{
	if( gCallSyst || gByPassWFS )
		return apifWaitForMultipleObjectsEx(count, pHandles, waitAll, msecs, alert);

	GetCaller();
	BEGSERIALIZE(szWaitForMultipleObjectsEx, hookWaitForMultipleObjectsEx);
	LOGWFS(szWaitForMultipleObjectsEx, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifWaitForMultipleObjectsEx(count, pHandles, waitAll, msecs, alert);
#else
	DWORD ret = drv::hookWaitForMultipleObjectsEx(count, pHandles, waitAll, msecs, alert);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, WaitForMultipleObjectsEx(count, pHandles, waitAll, msecs, alert));

	LOGRET(ret);
	ENDSERIALIZE(szWaitForMultipleObjectsEx);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookWaitForSingleObject(HANDLE hHandle, DWORD msecs)
{
	if( gCallSyst || gByPassWFS )
		return apifWaitForSingleObject(hHandle, msecs);

	GetCaller();
	BEGSERIALIZE(szWaitForSingleObject, hookWaitForSingleObject);
	LOGWFS(szWaitForSingleObject, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifWaitForSingleObject(hHandle, msecs);
#else
	DWORD ret = drv::hookWaitForSingleObject(hHandle, msecs);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, WaitForSingleObject(hHandle, msecs));

	LOGRET(ret);
	ENDSERIALIZE(szWaitForSingleObject);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookWaitForSingleObjectEx(HANDLE hHandle, DWORD msecs, BOOL alert)
{
	if( gCallSyst || gByPassWFS )
		return apifWaitForSingleObjectEx(hHandle, msecs, alert);

	GetCaller();
	BEGSERIALIZE(szWaitForSingleObjectEx, hookWaitForSingleObjectEx);
	LOGWFS(szWaitForSingleObjectEx, (LPCSTR)NULL, false);
	LogCaller();

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	DWORD ret = apifWaitForSingleObjectEx(hHandle, msecs, alert);
#else
	DWORD ret = drv::hookWaitForSingleObjectEx(hHandle, msecs, alert);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	DWORD      ret, err;
	WFSAPICALL(ret, err, WaitForSingleObjectEx(hHandle, msecs, alert));

	LOGRET(ret);
	ENDSERIALIZE(szWaitForSingleObjectEx);
	SetLastError(err);
	return ret;
}
#endif // WFSNOTIFY

#ifdef _TGTVista
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryTransactedA(LPCSTR tmpltDir, LPCSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryTransactedA(tmpltDir, pathName, sa, hTransaction);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryTransactedA, hookCreateDirectoryTransactedA);
	LOGWFS(szCreateDirectoryTransactedA, pathName, false);
	LogCaller();

	LPCSTR path             = pathName;
	CHAR   newpath[MAXPATH] = "";
	bool   ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryTransactedA, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryTransactedA, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryTransactedA(tmpltDir, path, sa, hTransaction);
#else
	BOOL  ret = drv::hookCreateDirectoryTransactedA(tmpltDir, path, sa, hTransaction);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryTransactedA(tmpltDir, path, sa, hTransaction));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryTransactedA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryTransactedW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction)
{
	if( gCallSyst || gByPassWFS )
		return apifCreateDirectoryTransactedW(tmpltDir, pathName, sa, hTransaction);

	GetCaller();
	BEGSERIALIZE(szCreateDirectoryTransactedW, hookCreateDirectoryTransactedW);
	LOGWFS(szCreateDirectoryTransactedW, pathName, false);
	LogCaller();

	LPCWSTR path             = pathName;
	WCHAR   newpath[MAXPATH] = L"";
	bool    ignoreIt         = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
	{
		hash = DiscoverIt(0, path, szCreateDirectoryTransactedW, WFSCREATE);
	}
	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		if( ValidatePath(pathName, newpath, false, true) )
		{
			CALLREDIRD();
			LOGWFS("***** Changing path *****", newpath, true);
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, path, szCreateDirectoryTransactedW, WFSCREATE, true);
#endif
			path = newpath;

			if( !PathExists(path) ) // redirected directory doesn't exist - do its ancestors exist?
				CreateDirHierarchy(path, sa);
		}
	}
#ifdef DISCOVER
	}
#endif

/*	ByPassWFSBeg();
#ifndef MERGEDRV
	BOOL  ret = apifCreateDirectoryTransactedW(tmpltDir, path, sa, hTransaction);
#else
	BOOL  ret = drv::hookCreateDirectoryTransactedW(tmpltDir, path, sa, hTransaction);
#endif
	DWORD err = GetLastError();
	ByPassWFSEnd();*/
	BOOL       ret;
	DWORD           err;
	WFSAPICALL(ret, err, CreateDirectoryTransactedW(tmpltDir, path, sa, hTransaction));

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryTransactedW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryTransactedA(LPCSTR pathName, HANDLE hTransaction)
{
	if( gCallSyst || gByPassWFS )
		return apifRemoveDirectoryTransactedA(pathName, hTransaction);

	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryTransactedA, hookRemoveDirectoryTransactedA);
	LOGWFS(szRemoveDirectoryTransactedA, pathName, false);
	LogCaller();

	BOOL   ret  = FALSE;
	DWORD  err  = ERROR_PATH_NOT_FOUND;
	LPCSTR path = pathName;
	CHAR   newpath[MAXPATH];
	bool   ignoreIt;

	if( RedirectPath(szRemoveDirectoryTransactedA, pathName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifRemoveDirectoryTransactedA(path, hTransaction);
#else
		ret = drv::hookRemoveDirectoryTransactedA(path, hTransaction);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, RemoveDirectoryTransactedA(path, hTransaction));
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryTransactedA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryTransactedW(LPCWSTR pathName, HANDLE hTransaction)
{
	if( gCallSyst || gByPassWFS )
		return apifRemoveDirectoryTransactedW(pathName, hTransaction);

	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryTransactedW, hookRemoveDirectoryTransactedW);
	LOGWFS(szRemoveDirectoryTransactedW, pathName, false);
	LogCaller();

	BOOL    ret  = FALSE;
	DWORD   err  = ERROR_PATH_NOT_FOUND;
	LPCWSTR path = pathName;
	WCHAR   newpath[MAXPATH];
	bool    ignoreIt;

	if( RedirectPath(szRemoveDirectoryTransactedW, pathName, newpath, ignoreIt, false, WFSDELETE) )
	{
		CALLREDIRD();
		LOGWFS("***** Changing path *****", newpath, true);
		path = newpath;
	}

	if( !ignoreIt )
	{
/*		ByPassWFSBeg();
#ifndef MERGEDRV
		ret = apifRemoveDirectoryTransactedW(path, hTransaction);
#else
		ret = drv::hookRemoveDirectoryTransactedW(path, hTransaction);
#endif
		err = GetLastError();
		ByPassWFSEnd();*/
		WFSAPICALL(ret, err, RemoveDirectoryTransactedW(path, hTransaction));
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryTransactedW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileNameW(LPCWSTR fileName, DWORD flags, DWORD* strLength, WCHAR* linkName)
{
//	if( gCallSyst || gByPassWFS )
//		return apifFindFirstFileNameW(fileName, flags, strLength, linkName);

	GetCaller();
	BEGSERIALIZE(szFindFirstFileNameW, hookFindFirstFileNameW);
	LOGWFS(szFindFirstFileNameW, fileName, false);
	LogCaller();

	return apifFindFirstFileNameW(fileName, flags, strLength, linkName);
}

#endif // _TGTVista

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HHOOK __stdcall hookSetWindowsHookExA(int type, HOOKPROC hookProc, HINSTANCE hModule, DWORD tid)
{
	if( gCallSyst || gByPassWFS )
		return apifSetWindowsHookExA(type, hookProc, hModule, tid);

	// NOTE: not redirecting anything, just logging and bypassing lower-level redirection
	//       so that the passed in hModule is not "unredirected"

	GetCaller();
	BEGSERIALIZE(szSetWindowsHookExA, hookSetWindowsHookExA);
	LOGWFS(szSetWindowsHookExA, (LPCSTR)NULL, false);
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
		DiscoverIt(0, (LPCSTR)NULL, szSetWindowsHookExA, WFSACCESS);
#endif

	ByPassWFSBeg();
	HHOOK  ret = apifSetWindowsHookExA(type, hookProc, hModule, tid);
	DWORD  err = GetLastError();
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szSetWindowsHookExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HHOOK __stdcall hookSetWindowsHookExW(int type, HOOKPROC hookProc, HINSTANCE hModule, DWORD tid)
{
	if( gCallSyst || gByPassWFS )
		return apifSetWindowsHookExW(type, hookProc, hModule, tid);

	// NOTE: not redirecting anything, just logging and bypassing lower-level redirection
	//       so that the passed in hModule is not "unredirected"

	GetCaller();
	BEGSERIALIZE(szSetWindowsHookExW, hookSetWindowsHookExW);
	LOGWFS(szSetWindowsHookExW, (LPCSTR)NULL, false);
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
		DiscoverIt(0, (LPCSTR)NULL, szSetWindowsHookExW, WFSACCESS);
#endif

	ByPassWFSBeg();
	HHOOK  ret = apifSetWindowsHookExW(type, hookProc, hModule, tid);
	DWORD  err = GetLastError();
	ByPassWFSEnd();

	LOGRET(ret);
	ENDSERIALIZE(szSetWindowsHookExW);
	SetLastError(err);
	return ret;
}

#ifdef _USENTDLL
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static const ULONG UCSMAXLEN = 4096*sizeof(WCHAR) + sizeof(UNICODE_STRING);

// ----------------------------------------------------------------------------
OBJECT_ATTRIBUTES* NtRedirectNewObject(LPWSTR newName, OBJECT_ATTRIBUTES& newAttrs, UNICODE_STRING& newUCStr)
{
	LOGWFS("***** Changing path *****", newName, true);

	WCHAR  tmpName [MAXPATH];
	wcscpy(tmpName, newName);
	wcscpy(newName, L"\\??\\");
	wcscat(newName, tmpName);

	newAttrs.Length                   =  sizeof(OBJECT_ATTRIBUTES);
	newAttrs.RootDirectory            =  NULL;
	newAttrs.Attributes               =  0;
	newAttrs.SecurityDescriptor       =  NULL;
	newAttrs.SecurityQualityOfService =  NULL;
	newAttrs.ObjectName               = &newUCStr;
	newUCStr.Length                   =  wcslen(newName)*sizeof(WCHAR);
	newUCStr.MaximumLength            =  MAXPATH;
	newUCStr.Buffer                   =  newName;

	return &newAttrs;
}

// ----------------------------------------------------------------------------
LPWSTR NtRedirectGetPath(POBJECT_ATTRIBUTES& objAttrs, BYTE* objName)
{
	if( !objAttrs || !objName ) return NULL;

	*objName = '\0';

	if( objAttrs->RootDirectory )
	{
		typedef NTSTATUS (__stdcall *NTQueryObject)(HANDLE, int, VOID*, ULONG, PULONG);
		static  NTQueryObject pQueryObject = NULL;

		if( pQueryObject == NULL )
		{
			ByPassWFSBeg();
			pQueryObject = (NTQueryObject)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryObject");
			ByPassWFSEnd();
		}

		PUNICODE_STRING pstr = (PUNICODE_STRING)((BYTE*)objName + sizeof(UNICODE_STRING));
		ULONG           size = 0;
		pstr->Buffer         = NULL;

		if( pQueryObject )
			pQueryObject(objAttrs->RootDirectory, ObjectNameInformation, pstr, UCSMAXLEN, &size);

		if( size   <= UCSMAXLEN && pstr->Length && pstr->Buffer )
			objName = (BYTE*)pstr->Buffer;
	}

	LPWSTR objBuff = objAttrs->ObjectName && objAttrs->ObjectName->Length && objAttrs->ObjectName->Buffer ? objAttrs->ObjectName->Buffer : NULL;

	if( objBuff )
	{
		if( objAttrs->RootDirectory ) wcscat((LPWSTR)objName, L"\\");
		wcscat((LPWSTR)objName, objBuff);
	}

	static LPCWSTR      cdisk = L"\\Device\\HarddiskVolume";
	static const size_t ldisk = 22;
	static LPCWSTR      cunc1 = L"\\Device\\LanmanRedirector\\";
	static const size_t lunc1 = 25;
	static LPCWSTR      cunc2 = L"\\??\\UNC\\";
	static const size_t lunc2 = 8;
	LPWSTR bpth               = (LPWSTR)objName;

	if( _wcsnicmp(bpth, cdisk, ldisk) == 0 )
	{
		bpth     += ldisk;
		int dnum  = _wtoi(bpth);
		*(bpth-1) = L'B' + dnum;
		*(bpth+0) = L':';
		objName   = (BYTE*)(bpth-1);
	}
	else
	if( _wcsnicmp(bpth, cunc1, lunc1) == 0 )
	{
		bpth     += lunc1;
		*(bpth-2) = L'\\';
		objName   = (BYTE*)(bpth-2);
	}
	else
	if( _wcsnicmp(bpth, cunc2, lunc2) == 0 )
	{
		bpth     += lunc2;
		*(bpth-2) = L'\\';
		objName   = (BYTE*)(bpth-2);
	}
	else
	if( bpth[0]  == L'\\' && bpth[1] == L'?' && bpth[2] == L'?' && bpth[3] == L'\\' )
	{
		if( bpth[5] == L':' )
			objName = (BYTE*)(bpth+4);
		else
		{
			*(bpth+1) = L'\\';
			*(bpth+2) = L'.';
		}
	}

	return (LPWSTR)objName;
}

// ----------------------------------------------------------------------------
bool NtRedirect(LPCSTR apiName, void* apiHook, POBJECT_ATTRIBUTES& objAttrs, int action, OBJECT_ATTRIBUTES& newAttrs, UNICODE_STRING& newUCStr, LPWSTR newName, NTSTATUS& ret)
{
	BYTE   objPath[UCSMAXLEN] = { '\0' };
	bool   ignoreIt           = false;
	ret                       = STATUS_OBJECT_NAME_NOT_FOUND;
	LPWSTR objName            = NtRedirectGetPath(objAttrs, objPath);

	ByPassNTDBeg();

	GetCaller();
	BEGSERIALIZE(apiName, apiHook);
	LOGWFS(apiName, objName                 ? objName       : L"<unknown>", false);
	LOGWFS(apiName, objAttrs->RootDirectory ? L"<relative>" : L"<fullpth>", false);
	LogCaller();

#ifdef DISCOVER
	if( gPipeData.discovery )
		DiscoverIt(0, objName, apiName, action);
#endif

//	if( objName  && RedirectPath(apiName, objName, newName, ignoreIt, false, action) )
//		objAttrs =  NtRedirectNewObject(newName, newAttrs, newUCStr);

	ByPassNTDEnd();

	return !ignoreIt;
}

// ----------------------------------------------------------------------------
NTSTATUS NtRedirectRet(LPCSTR apiName, NTSTATUS ret)
{
	bool redirCall = false;
	ByPassNTDBeg();
	LOGRET(ret);
	ENDSERIALIZE(apiName);
	ByPassNTDEnd();
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtQueryAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT PFILE_BASIC_INFORMATION fileInfo)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtQueryAttributesFile(objAttrs, fileInfo);

	NTSTATUS          ret;
	UNICODE_STRING    newUCStr;
	OBJECT_ATTRIBUTES newAttrs, *pthAttrs = objAttrs;
	WCHAR             newName[MAXPATH];

	if( NtRedirect(szNtQueryAttributesFile, (void*)hookNtQueryAttributesFile, pthAttrs, WFSACCESS, newAttrs, newUCStr, newName, ret) )
		ret = apifNtQueryAttributesFile(pthAttrs, fileInfo);

	return NtRedirectRet(szNtQueryAttributesFile, ret);
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtQueryFullAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT PVOID fileAttrs)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtQueryFullAttributesFile(objAttrs, fileAttrs);

	NTSTATUS          ret;
	UNICODE_STRING    newUCStr;
	OBJECT_ATTRIBUTES newAttrs, *pthAttrs = objAttrs;
	WCHAR             newName[MAXPATH];

	if( NtRedirect(szNtQueryFullAttributesFile, (void*)hookNtQueryFullAttributesFile, pthAttrs, WFSACCESS, newAttrs, newUCStr, newName, ret) )
		ret = apifNtQueryFullAttributesFile(pthAttrs, fileAttrs);

	return NtRedirectRet(szNtQueryFullAttributesFile, ret);
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtOpenFile(OUT PHANDLE fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG shareAccess, IN ULONG options)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtOpenFile(fileHandle, access, objAttrs, ioStatusBlock, shareAccess, options);

	NTSTATUS          ret;
	UNICODE_STRING    newUCStr;
	OBJECT_ATTRIBUTES newAttrs, *pthAttrs = objAttrs;
	WCHAR             newName[MAXPATH];

	if( NtRedirect(szNtOpenFile, (void*)hookNtOpenFile, pthAttrs, WFSACCESS, newAttrs, newUCStr, newName, ret) )
		ret = apifNtOpenFile(fileHandle, access, pthAttrs, ioStatusBlock, shareAccess, options);

	return NtRedirectRet(szNtOpenFile, ret);
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtCreateFile(OUT PHANDLE  fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN PLARGE_INTEGER allocSize OPTIONAL, IN ULONG fileAttrs, IN ULONG shareAccess, IN ULONG disp, IN ULONG options, IN PVOID eaBuf OPTIONAL, IN ULONG eaLen)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtCreateFile(fileHandle, access, objAttrs, ioStatusBlock, allocSize, fileAttrs, shareAccess, disp, options, eaBuf, eaLen);

	bool create = (disp                     == FILE_CREATE)    ||
				  (disp                     == FILE_SUPERSEDE) ||
				  (disp                     == FILE_OPEN_IF)   ||
				  (disp                     == FILE_OVERWRITE_IF);
	bool modify = ((access & GENERIC_WRITE) == GENERIC_WRITE)  ||
				  ((access & GENERIC_ALL)   == GENERIC_ALL)    ||
				  (disp                     == FILE_OVERWRITE) ||
				  create;
	int  action = create   ? WFSCREATE : (modify ? WFSMODIFY : WFSACCESS);

	NTSTATUS          ret;
	UNICODE_STRING    newUCStr;
	OBJECT_ATTRIBUTES newAttrs, *pthAttrs = objAttrs;
	WCHAR             newName[MAXPATH];

	if( NtRedirect(szNtCreateFile, (void*)hookNtCreateFile, pthAttrs, action, newAttrs, newUCStr, newName, ret) )
		ret = apifNtCreateFile(fileHandle, access, pthAttrs, ioStatusBlock, allocSize, fileAttrs, shareAccess, disp, options, eaBuf, eaLen);

	return NtRedirectRet(szNtCreateFile, ret);
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtDeleteFile(IN POBJECT_ATTRIBUTES objAttrs)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtDeleteFile(objAttrs);

	NTSTATUS          ret;
	UNICODE_STRING    newUCStr;
	OBJECT_ATTRIBUTES newAttrs, *pthAttrs = objAttrs;
	WCHAR             newName[MAXPATH];

	if( NtRedirect(szNtDeleteFile, (void*)hookNtDeleteFile, pthAttrs, WFSDELETE, newAttrs, newUCStr, newName, ret) )
		ret = apifNtDeleteFile(pthAttrs);

	return NtRedirectRet(szNtDeleteFile, ret);
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtQueryDirectoryFile(IN HANDLE fileHandle, IN HANDLE event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, OUT PVOID fileInfo, IN ULONG len, IN FILE_INFORMATION_CLASS fileInfoClass, IN BOOLEAN retSingleEntry, IN PUNICODE_STRING fileMask OPTIONAL, IN BOOLEAN restartScan)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtQueryDirectoryFile(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fileInfo, len, fileInfoClass, retSingleEntry, fileMask, restartScan);

	NTSTATUS ret = apifNtQueryDirectoryFile(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fileInfo, len, fileInfoClass, retSingleEntry, fileMask, restartScan);

	if( fileHandle )
	{
		OBJECT_ATTRIBUTES  objAttrs;
		BYTE               objPath[UCSMAXLEN] = { '\0' };
		OBJECT_ATTRIBUTES* p                  = &objAttrs;
		objAttrs.RootDirectory                = fileHandle;
		objAttrs.ObjectName                   = NULL;
		LPWSTR             objName            = NtRedirectGetPath(p, objPath);

		if( objName && *objName )
		{
			ByPassNTDBeg();

			GetCaller();
			BEGSERIALIZE(szNtQueryDirectoryFile, hookNtQueryDirectoryFile);
			LOGWFS(szNtQueryDirectoryFile, objName, false);
			LOGWFS(szNtQueryDirectoryFile, fileMask && fileMask->Length && fileMask->Buffer ? fileMask->Buffer : L"<no file mask>", false);
			LOGWFS(szNtQueryDirectoryFile, retSingleEntry ? "Single entry: true" : "Single entry: false", false);
			LOGWFS(szNtQueryDirectoryFile, restartScan    ? "Restart scan: true" : "Restart scan: false", false);
			LogCaller();

			#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(0, objName, szNtQueryDirectoryFile, WFSACCESS);
			#endif

			LOGRET(ret);
			ENDSERIALIZE(szNtQueryDirectoryFile);

			ByPassNTDEnd();
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtOpenDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtOpenDirectoryObject(dirHandle, access, objAttrs);

	NTSTATUS          ret;
	UNICODE_STRING    newUCStr;
	OBJECT_ATTRIBUTES newAttrs, *pthAttrs = objAttrs;
	WCHAR             newName[MAXPATH];

	if( NtRedirect(szNtOpenDirectoryObject, (void*)hookNtOpenDirectoryObject, pthAttrs, WFSACCESS, newAttrs, newUCStr, newName, ret) )
		ret = apifNtOpenDirectoryObject(dirHandle, access, pthAttrs);

	return NtRedirectRet(szNtOpenDirectoryObject, ret);
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtCreateDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtCreateDirectoryObject(dirHandle, access, objAttrs);

	NTSTATUS          ret;
	UNICODE_STRING    newUCStr;
	OBJECT_ATTRIBUTES newAttrs, *pthAttrs = objAttrs;
	WCHAR             newName[MAXPATH];

	if( NtRedirect(szNtCreateDirectoryObject, (void*)hookNtCreateDirectoryObject, pthAttrs, WFSCREATE, newAttrs, newUCStr, newName, ret) )
		ret = apifNtCreateDirectoryObject(dirHandle, access, pthAttrs);

	return NtRedirectRet(szNtCreateDirectoryObject, ret);
}

#endif // _USENTDLL

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <lmcons.h> // for UNLEN

#define UPRFCHANGE 65533 // special folder # for user-added userprofile special folder paths
#define PROFCHANGE 65534 // special folder # for user-added profiles special folder paths
#define UNKNCHANGE 65535 // special folder # for user-added "unknown" special folders

struct sysFolder
{
	size_t  number;    // the special folder number (could be one of the above #defines)
	size_t  longLen;   // the length of the long  path string
	size_t  shrtLen;   // the length of the short path string
#ifdef _JPEANSI
	astring path;      //
#else
	wstring path;      //
#endif
	astring longPathA; //
	astring shrtPathA; //
	wstring longPathW; //
	wstring shrtPathW; //

	static bool greaterThan(const sysFolder& s1, const sysFolder& s2)
	{
#ifdef _JPEANSI
		int c = _stricmp(s1.longPathA.c_str(), s2.longPathA.c_str());
#else
		int c = _wcsicmp(s1.longPathW.c_str(), s2.longPathW.c_str());
#endif
		if( c == 0 ) c = s1.number - s2.number;
		return c > 0;
	};
};

class sysFolders : public std::vector<sysFolder>
{
public:
	void rsort() { std::sort(begin(), end(), sysFolder::greaterThan); };
};

typedef sysFolders::iterator        sysFolderIt;
typedef sysFolders::const_iterator csysFolderIt;

#ifdef _JPEANSI
astringsA  grelPathsLA, grelPathsSA;
#else
wstringsA  grelPathsLW, grelPathsSW;
#endif

sysFolders gsysFolders;

// The following maps a path to a bool that indicates the existence of the path.
// This helps speed up the "does a path exist in the redirected file system" test
// performed in the ValidatePath funcs. But it's not yet generically usable since
// the code to manage the map, re: the path rename, move, deletion, creation, and
// copy api calls, is not yet in place. Even if that code were in place there's
// still the issue of mods to the mapped paths outside of the running app.

#ifdef INMEMWFS
typedef std::map<astring, bool> redirPathsA;
typedef std::map<wstring, bool> redirPathsW;
redirPathsA gredPathsA;
redirPathsW gredPathsW;
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
CHAR   gshrtwfsA[MAXPATH] =  "";
WCHAR  gshrtwfsW[MAXPATH] = L"";
size_t gportwfsl          = 0;
size_t gshrtwfsl          = 0;

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void ShortPathInit()
{
	if( *gportwfsA && *gportwfsW )      // wait until these have been finalized
	{
		CHAR   temp[MAXPATH];
		strcpy(temp, gportwfsA);
		strcat(temp, "dummy.dum");

		CreateDirHierarchy(temp, NULL); // make sure dir exists before calls are made

		ByPassWFSBeg();
		  GetShortPathNameA(gportwfsA, gshrtwfsA, SIZEOF(gshrtwfsA));
		ntGetShortPathNameW(gportwfsW, gshrtwfsW, SIZEOF(gshrtwfsW));
		ByPassWFSEnd();

		gportwfsl = strlen(gportwfsA);
		gshrtwfsl = strlen(gshrtwfsA);
	}
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void ShortPathInit()
{
	if( *gportwfsA && *gportwfsW )      // wait until these have been finalized
	{
		WCHAR  temp[MAXPATH];
		wcscpy(temp, gportwfsW);
		wcscat(temp, L"dummy.dum");

		CreateDirHierarchy(temp, NULL); // make sure dir exists before calls are made

		ByPassWFSBeg();
		  GetShortPathNameA(gportwfsA, gshrtwfsA, SIZEOF(gshrtwfsA));
		ntGetShortPathNameW(gportwfsW, gshrtwfsW, SIZEOF(gshrtwfsW));
		ByPassWFSEnd();

		gportwfsl = wcslen(gportwfsW);
		gshrtwfsl = wcslen(gshrtwfsW);
	}
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void BuildSpecialsList(sysFolders& folders)
{
	if( folders.size() ) return;

	BEGINTFS();

	folders.reserve(256);

	HMODULE hShell = LoadLibraryA("shell32.dll");

	typedef HRES (__stdcall *tdSHGSFPA)(HWND hWnd, LPSTR  path, int folder, BOOL create);
	typedef HRES (__stdcall *tdSHGSFPW)(HWND hWnd, LPWSTR path, int folder, BOOL create);

	tdSHGSFPA pSHGetSpecialFolderPathA = hShell ? (tdSHGSFPA)GetProcAddress(hShell, "SHGetSpecialFolderPathA") : NULL;
	tdSHGSFPW pSHGetSpecialFolderPathW = hShell ? (tdSHGSFPW)GetProcAddress(hShell, "SHGetSpecialFolderPathW") : NULL;

	if( pSHGetSpecialFolderPathA || pSHGetSpecialFolderPathW )
	{
		LOGWFS("BuildSpecialsList: Building special folders list", (LPCSTR)NULL, true);

		sysFolder folder;
		CHAR      shlpathA[MAXPATH], shortieA[MAXPATH];
		WCHAR     shlpathW[MAXPATH], shortieW[MAXPATH];

		for( int f = 0; f < 256; f++ )
		{
			*shlpathA =  '\0';
			*shortieA =  '\0';
			*shlpathW = L'\0';
			*shortieW = L'\0';

			ByPassWFSBeg();
			if( pSHGetSpecialFolderPathW )
				pSHGetSpecialFolderPathW(NULL, shlpathW, f, FALSE);
			else
				pSHGetSpecialFolderPathA(NULL, shlpathA, f, FALSE);
			ByPassWFSEnd();

			if( *shlpathA || *shlpathW )
			{
				if( *shlpathW )
				{
					ByPassWFSBeg();
					ntGetShortPathNameW(shlpathW, shortieW, SIZEOF(shortieW));
					ByPassWFSEnd();

					folder.longPathW = shlpathW;
					folder.longPathA = WCharToChar(shlpathW);
//					folder.longPathA = WCharToChar(shlpathW, folder.longPathA);
					folder.shrtPathW = shortieW;
					folder.shrtPathA = WCharToChar(shortieW);
//					folder.shrtPathA = WCharToChar(shortieW, folder.shrtPathA);
				}
				else
				{
					ByPassWFSBeg();
					GetShortPathNameA(shlpathA, shortieA, SIZEOF(shortieA));
					ByPassWFSEnd();

					folder.longPathW = CharToWChar(shlpathA);
//					folder.longPathW = CharToWChar(shlpathA, folder.longPathW);
					folder.longPathA = shlpathA;
					folder.shrtPathW = CharToWChar(shortieA);
//					folder.shrtPathW = CharToWChar(shortieA, folder.shrtPathW);
					folder.shrtPathA = shortieA;
				}

				folder.number  = f;
//				folder.longLen = folder.longPathA.size();
//				folder.shrtLen = folder.shrtPathA.size();
				folder.longLen = folder.longPathW.size();
				folder.shrtLen = folder.shrtPathW.size();
				folders.push_back(folder);
			}
		}
	}

	if( hShell )
		FreeLibrary(hShell);

	ENDINTFS("*BuildSpecialsList");
}

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MakeFolderPathRel(csysFolderIt& it, LPCSTR pathIn, LPSTR pathOut, bool longUse)
{
	LPCSTR relFolder = "Unknown";
	size_t relFldLen = 7;
	size_t folder    = it->number;
	size_t count     = longUse ? grelPathsLA.size() : grelPathsSA.size();
	size_t length    = longUse ? it->longLen        : it->shrtLen;

	if( folder != (size_t)-1 && folder < count )
	{
		relFolder = longUse ? grelPathsLA[folder].c_str() : grelPathsSA[folder].c_str();
		relFldLen = longUse ? grelPathsLA[folder].size () : grelPathsSA[folder].size ();
	}

//	bool fullr = strlen(relFolder) > 2 && relFolder[1] == ':' && relFolder[2] == '\\';
	bool fullr = relFldLen > 2 && (
				(relFolder[1]  == ':'   && relFolder[2] == '\\') ||
				(relFolder[0]  == '\\'  && relFolder[1] == '\\'));

	if( longUse )
	strcpy(pathOut, fullr ? "" : gportwfsA);
	else
	strcpy(pathOut, fullr ? "" : gshrtwfsA);

	strcat(pathOut, relFolder);
	strcat(pathOut, pathIn+length);

#ifdef _LOGWFS
	if( strlen(pathOut) >= MAXPATH )
		MessageBoxA(NULL, "MakeFolderPathRelA - MAXPATH ERROR", DLLNAMEA " Runtime Warning", MB_OK);
#endif
}

// ----------------------------------------------------------------------------
void MakeFolderPathRel(csysFolderIt& it, LPCWSTR pathIn, LPWSTR pathOut, bool longUse)
{
	LPCSTR relFolder = "Unknown";
	size_t relFldLen = 7;
	size_t folder    = it->number;
	size_t count     = longUse ? grelPathsLA.size() : grelPathsSA.size();
	size_t length    = longUse ? it->longLen        : it->shrtLen;

	if( folder != (size_t)-1 && folder < count )
	{
		relFolder = longUse ? grelPathsLA[folder].c_str() : grelPathsSA[folder].c_str();
		relFldLen = longUse ? grelPathsLA[folder].size () : grelPathsSA[folder].size ();
	}

//	bool fullr = strlen(relFolder) > 2 && relFolder[1] == ':' && relFolder[2] == '\\';
	bool fullr = relFldLen > 2 && (
				(relFolder[1]  == ':'   && relFolder[2] == '\\') ||
				(relFolder[0]  == '\\'  && relFolder[1] == '\\'));

	if( longUse )
	wcscpy(pathOut, fullr ? L"" : gportwfsW);
	else
	wcscpy(pathOut, fullr ? L"" : gshrtwfsW);

	wcscat(pathOut, CharToWChar(relFolder).c_str());
	wcscat(pathOut, pathIn+length);

#ifdef _LOGWFS
	if( wcslen(pathOut) >= MAXPATH )
		MessageBoxA(NULL, "MakeFolderPathRelA - MAXPATH ERROR", DLLNAMEA " Runtime Warning", MB_OK);
#endif
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MakeFolderPathRel(csysFolderIt& it, LPCSTR pathIn, LPSTR pathOut, bool longUse)
{
	LPCWSTR relFolder = L"Unknown";
	size_t  relFldLen = 7;
	size_t  folder    = it->number;
	size_t  count     = longUse ? grelPathsLW.size() : grelPathsSW.size();
	size_t  length    = longUse ? it->longLen        : it->shrtLen;

	if( folder != (size_t)-1 && folder < count )
	{
		relFolder = longUse ? grelPathsLW[folder].c_str() : grelPathsSW[folder].c_str();
		relFldLen = longUse ? grelPathsLW[folder].size () : grelPathsSW[folder].size ();
	}

//	bool fullr = wcslen(relFolder) > 2 && relFolder[1] == L':' && relFolder[2] == L'\\';
	bool fullr = relFldLen > 2 && (
				(relFolder[1]  == L':'   && relFolder[2] == L'\\') ||
				(relFolder[0]  == L'\\'  && relFolder[1] == L'\\'));

	if( longUse )
	strcpy(pathOut, fullr ? "" : gportwfsA);
	else
	strcpy(pathOut, fullr ? "" : gshrtwfsA);

	strcat(pathOut, WCharToChar(relFolder).c_str());
	strcat(pathOut, pathIn+length);

#ifdef _LOGWFS
	if( strlen(pathOut) >= MAXPATH )
		MessageBoxA(NULL, "MakeFolderPathRelW - MAXPATH ERROR", DLLNAMEA " Runtime Warning", MB_OK);
#endif
}

// ----------------------------------------------------------------------------
void MakeFolderPathRel(csysFolderIt& it, LPCWSTR pathIn, LPWSTR pathOut, bool longUse)
{
	LPCWSTR relFolder = L"Unknown";
	size_t  relFldLen = 7;
	size_t  folder    = it->number;
	size_t  count     = longUse ? grelPathsLW.size() : grelPathsSW.size();
	size_t  length    = longUse ? it->longLen        : it->shrtLen;

	if( folder != (size_t)-1 && folder < count )
	{
		relFolder = longUse ? grelPathsLW[folder].c_str() : grelPathsSW[folder].c_str();
		relFldLen = longUse ? grelPathsLW[folder].size () : grelPathsSW[folder].size ();
	}

//	bool fullr = wcslen(relFolder) > 2 && relFolder[1] == L':' && relFolder[2] == L'\\';
	bool fullr = relFldLen > 2 && (
				(relFolder[1]  == L':'   && relFolder[2] == L'\\') ||
				(relFolder[0]  == L'\\'  && relFolder[1] == L'\\'));

	if( longUse )
	wcscpy(pathOut, fullr ? L"" : gportwfsW);
	else
	wcscpy(pathOut, fullr ? L"" : gshrtwfsW);

	wcscat(pathOut, relFolder);
	wcscat(pathOut, pathIn+length);

#ifdef _LOGWFS
	if( wcslen(pathOut) >= MAXPATH )
		MessageBoxA(NULL, "MakeFolderPathRelW - MAXPATH ERROR", DLLNAMEA " Runtime Warning", MB_OK);
#endif
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
astring MakeShortPath(LPCSTR lpth)
{
	// assume subdir paths longer than 8 chars will always have a ~1 at the end,
	// and will always be uppercase, to form the short form version of the long path's
	// subdirs that way - need to do this for each subdir piece in the long path's
	// path, e.g., Common\StartMenu\Programs\AdminTools
	// becomes     Common\STARTM~1\Programs\ADMINT~1
	// also need to get rid of trailing spaces, e.g.,
	// Local Settings becomes LOCALS~1

	CHAR    path[MAXPATH];
	strcpy (path, lpth);
	LPCSTR  delim = "\\";
	bool    unc   = path[0] && path[1] && path[0] == '\\' && path[1] == '\\';
	int     beg   = unc ? 2 : 0;
	astring spth  = unc ? "\\\\" : "";
	CHAR*   p     = strtok(path+beg, delim);
	astring tok;

	while( p )
	{
		tok = p;
		if( tok.size() > 8 )
		{
			_strupr(p);
			tok =   p;

			size_t  b = astring::npos;
			while( (b = tok.find(" ")) != astring::npos )
				tok.replace(b, 1, "");

			tok = tok.substr(0, 6) + "~1";
		}

		spth += tok;
		p     = strtok(NULL, delim);
		if( p ) spth += '\\';
	}

	return spth;
}

// ----------------------------------------------------------------------------
inline astring MakeShortPath(castring& lpth)
{
	return MakeShortPath(lpth.c_str());
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring MakeShortPath(LPCWSTR lpth)
{
	// assume subdir paths longer than 8 chars will always have a ~1 at the end,
	// and will always be uppercase, to form the short form version of the long path's
	// subdirs that way - need to do this for each subdir piece in the long path's
	// path, e.g., Common\StartMenu\Programs\AdminTools
	// becomes     Common\STARTM~1\Programs\ADMINT~1
	// also need to get rid of trailing spaces, e.g.,
	// Local Settings becomes LOCALS~1

	WCHAR   path[MAXPATH];
	wcscpy (path, lpth);
	LPCWSTR delim = L"\\";
	bool    unc   = path[0] && path[1] && path[0] == L'\\' && path[1] == L'\\';
	int     beg   = unc ? 2 : 0;
	wstring spth  = unc ? L"\\\\" : L"";
	WCHAR*  p     = wcstok(path+beg, delim);
	wstring tok;

	while( p )
	{
		tok = p;
		if( tok.size() > 8 )
		{
			_wcsupr(p);
			tok =   p;

			size_t  b = wstring::npos;
			while( (b = tok.find(L" ")) != wstring::npos )
				tok.replace(b, 1, L"");

			tok = tok.substr(0, 6) + L"~1";
		}

		spth += tok;
		p     = wcstok(NULL, delim);
		if( p ) spth += L'\\';
	}

	return spth;
}

// ----------------------------------------------------------------------------
inline wstring MakeShortPath(cwstring& lpth)
{
	return MakeShortPath(lpth.c_str());
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RectifyFolderList(astringsA& ielist)
{
	int        last;
	CHAR       fpath[MAX_PATH];
	astring    shrt;
	astringsA  adlist;
	astringAIt lbIt = ielist.begin(),  leIt = ielist.end(),  lIt;

	for( lIt = lbIt; lIt != leIt; ++lIt )
	{
		if( *lIt == "*" ) continue;
		if( GetFullPathA(gwfsprf2A, lIt->c_str(), fpath) && *fpath )
		{
			last = strlen(fpath) - 1;
			if( fpath[last] == '\\' ) fpath[last] = '\0';
			*lIt = fpath;
		}

		shrt = MakeShortPath(*lIt);
		adlist.push_back(shrt);
	}

	adlist.insert(adlist.end(), ielist.begin(), ielist.end());
	std::sort    (adlist.begin(), adlist.end(), str::astringLess);

	ielist.clear ();

	leIt = std::unique(adlist.begin(), adlist.end(), str::astringEqual);
	ielist.insert(ielist.end(), adlist.begin(), leIt);
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void RectifyFolderList(wstringsA& ielist)
{
	int        last;
	WCHAR      fpath[MAX_PATH];
	wstring    shrt;
	wstringsA  adlist;
	wstringAIt lbIt = ielist.begin(),  leIt = ielist.end(),  lIt;

	for( lIt = lbIt; lIt != leIt; ++lIt )
	{
		if( *lIt == L"*" ) continue;
		if( GetFullPathW(gwfsprf2W, lIt->c_str(), fpath) && *fpath )
		{
			last = wcslen(fpath) - 1;
			if( fpath[last] == L'\\' ) fpath[last] = L'\0';
			*lIt = fpath;
		}

		shrt = MakeShortPath(*lIt);
		adlist.push_back(shrt);
	}

	adlist.insert(adlist.end(), ielist.begin(), ielist.end());
	std::sort    (adlist.begin(), adlist.end(), str::wstringLess);

	ielist.clear ();

	leIt = std::unique(adlist.begin(), adlist.end(), str::wstringEqual);
	ielist.insert(ielist.end(), adlist.begin(), leIt);
}

#endif _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RectifyFolderList(astringsA& ielist, sysFolders& folders, LPCSTR listType)
{
	size_t       fnd;
	astring      shrt,   rpath;
	bool         chngd,  profl, userp;
	CHAR         nbr[8], fpath[MAX_PATH];
	astringAIt   lbIt =  ielist.begin(),  leIt = ielist.end(),  lIt;
	csysFolderIt fbIt =  folders.begin(), feIt = folders.end(), fIt;

	for( lIt = lbIt; lIt != leIt; ++lIt )
	{
		if( strspn(lIt->c_str(), "0123456789") == (size_t)lIt->size() )
		{
			size_t enbr = atoi(lIt->c_str());

			for( fIt = fbIt; fIt != feIt; ++fIt )
			{
				if( enbr == fIt->number )
				{
					*lIt =  fIt->longPathA;
					break;
				}
			}
		}
		else
		{
			chngd = profl = userp = false;
			rpath = *lIt;
			shrt  = "";

			for( size_t f = 0; f < 256; f++ )
			{
				sprintf(nbr, "%%%d%%", (int)f);

				if( (fnd = lIt->find(nbr)) != astring::npos )
				{
					for( fIt = fbIt; fIt != feIt; ++fIt )
					{
						if( fIt->number == f )
						{
							*lIt  = lIt->replace(fnd, strlen(nbr), fIt->longPathA);
							profl = f == CSIDL_PROFILE || f == CSIDL_PROFILES;
							userp = f == CSIDL_PROFILE;
							chngd = !profl;
							break;
						}
					}
					break;
				}
			}

			// only includes are added as temporary special folders (since excludes
			// and ignores don't result in paths being redirected into the portable
			// file system)

			// includes that do not use special folder number tokens, or includes that
			// use the userprofile or profiles special folder number tokens, are added to
			// the special folders list so that they can be matched on for redirection -
			// the userprofile and profiles entries are added since those special folder
			// entries are eventually removed from the list to avoid the redirection
			// complications they introduce by redirecting "to much stuff" that
			// shouldn't be redirected under normal conditions

			if( !chngd && ielist == gWFSIncludesA )
			{
				if( GetFullPathA(gwfsprf2A, lIt->c_str(), fpath) && *fpath )
				{
					int last = strlen(fpath) - 1;
					if( fpath[last] == '\\' ) fpath[last] = '\0';
					*lIt = fpath;
					shrt = MakeShortPath(fpath);
				}

				sysFolder f;
				f.number    = profl ? (userp ? UPRFCHANGE : PROFCHANGE) : UNKNCHANGE;
#ifdef _JPEANSI
				f.path      = rpath;
#else
				f.path      = CharToWChar(rpath);
#endif
				f.longPathA = *lIt;
				f.shrtPathA = shrt.size() ? shrt : MakeShortPath(f.longPathA); // really need to get short path and if not found then make it
				f.longPathW = CharToWChar(f.longPathA);
//				f.longPathW = CharToWChar(f.longPathA, f.longPathW);
				f.shrtPathW = CharToWChar(f.shrtPathA);
//				f.shrtPathW = CharToWChar(f.shrtPathA, f.shrtPathW);
				f.longLen   = f.longPathA.size();
				f.shrtLen   = f.shrtPathA.size();
				folders.push_back(f);
			}
		}
	}

	#ifdef _LOGWFS
	{
		CHAR    msg[1024];
		sprintf(msg, "***** RectifyFolderList: File system %s list *****", listType);
		LOGWFS (msg, (LPCSTR)NULL, false);

		castringAIt lbIt = ielist.begin(), leIt = ielist.end(), lIt;

		for( lIt = lbIt; lIt != leIt; ++lIt )
			LOGWFS(lIt->c_str(), (LPCSTR)NULL, true);

		LOGWFS("********************************************************", (LPCSTR)NULL, false);
	}
	#endif
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void RectifyFolderList(wstringsA& ielist, sysFolders& folders, LPCWSTR listType)
{
	size_t       fnd;
	wstring      shrt,   rpath;
	bool         chngd,  profl, userp;
	WCHAR        nbr[8], fpath[MAX_PATH];
	wstringAIt   lbIt =  ielist.begin(),  leIt = ielist.end(),  lIt;
	csysFolderIt fbIt =  folders.begin(), feIt = folders.end(), fIt;

	for( lIt = lbIt; lIt != leIt; ++lIt )
	{
		if( wcsspn(lIt->c_str(), L"0123456789") == (size_t)lIt->size() )
		{
			size_t enbr = _wtoi(lIt->c_str());

			for( fIt = fbIt; fIt != feIt; ++fIt )
			{
				if( enbr == fIt->number )
				{
					*lIt =  fIt->longPathW;
					break;
				}
			}
		}
		else
		{
			chngd = profl = userp = false;
			rpath = *lIt;
			shrt  = L"";

			for( size_t f = 0; f < 256; f++ )
			{
				swprintf(nbr, L"%%%d%%", (int)f);

				if( (fnd = lIt->find(nbr)) != astring::npos )
				{
					for( fIt = fbIt; fIt != feIt; ++fIt )
					{
						if( fIt->number == f )
						{
							*lIt  = lIt->replace(fnd, wcslen(nbr), fIt->longPathW);
							profl = f == CSIDL_PROFILE || f == CSIDL_PROFILES;
							userp = f == CSIDL_PROFILE;
							chngd = !profl;
							break;
						}
					}
					break;
				}
			}

			// only includes are added as temporary special folders (since excludes
			// and ignores don't result in paths being redirected into the portable
			// file system)

			// includes that do not use special folder number tokens, or includes that
			// use the userprofile or profiles special folder number tokens, are added to
			// the special folders list so that they can be matched on for redirection -
			// the userprofile and profiles entries are added since those special folder
			// entries are eventually removed from the list to avoid the redirection
			// complications they introduce by redirecting "to much stuff" that
			// shouldn't be redirected under normal conditions

			if( !chngd && ielist == gWFSIncludesW )
			{
				if( GetFullPathW(gwfsprf2W, lIt->c_str(), fpath) && *fpath )
				{
					int last = wcslen(fpath) - 1;
					if( fpath[last] == L'\\' ) fpath[last] = L'\0';
					*lIt = fpath;
					shrt = MakeShortPath(fpath);
				}

				sysFolder f;
				f.number    = profl ? (userp ? UPRFCHANGE : PROFCHANGE) : UNKNCHANGE;
				f.path      = rpath;
				f.longPathW = *lIt;
				f.shrtPathW = shrt.size() ? shrt : MakeShortPath(f.longPathW); // really need to get short path and if not found then make it
				f.longPathA = WCharToChar(f.longPathW);
//				f.longPathA = WCharToChar(f.longPathW, f.longPathA);
				f.shrtPathA = WCharToChar(f.shrtPathW);
//				f.shrtPathA = WCharToChar(f.shrtPathW, f.shrtPathA);
				f.longLen   = f.longPathW.size();
				f.shrtLen   = f.shrtPathW.size();
				folders.push_back(f);
			}
		}
	}

	#ifdef _LOGWFS
	{
		CHAR    msg[1024];
		sprintf(msg, "***** RectifyFolderList: File system %s list *****", listType);
		LOGWFS (msg, (LPCSTR)NULL, false);

		cwstringAIt lbIt = ielist.begin(), leIt = ielist.end(), lIt;

		for( lIt = lbIt; lIt != leIt; ++lIt )
			LOGWFS(lIt->c_str(), (LPCWSTR)NULL, true);

		LOGWFS("********************************************************", (LPCSTR)NULL, false);
	}
	#endif
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetWFSA()
{
	if( gportwfsA[0] && 
		gportwfsA[strlen(gportwfsA)-1] != '\\' )
		strcat(gportwfsA, "\\");

	SetPrfW(gportwfsA, gportwfsW);

	if( !gPipeData.redirWFS ) return;

	BEGINTFS();

	ShortPathInit();

	BuildSpecialsList(gsysFolders);

#ifdef _JPEANSI
	RectifyFolderList(gWFSExcludesA, gsysFolders, "excludes");
	RectifyFolderList(gWFSIncludesA, gsysFolders, "includes");
	RectifyFolderList(gWFSIgnoresA,  gsysFolders, "ignores ");
#else
	RectifyFolderList(gWFSExcludesW, gsysFolders, L"excludes");
	RectifyFolderList(gWFSIncludesW, gsysFolders, L"includes");
	RectifyFolderList(gWFSIgnoresW,  gsysFolders, L"ignores ");
#endif

	gsysFolders.rsort();

	#ifdef _LOGWFS
	{
		CHAR msg[MAXPATH*2];
		LOGWFS("*** Long Paths", (LPCSTR)NULL, false);

		for( csysFolderIt lit = gsysFolders.begin(); lit != gsysFolders.end(); ++lit )
		{
			sprintf(msg, "%5.5d: %s", lit->number, lit->longPathA.c_str());
			LOGWFS (msg, (LPCSTR)NULL, true);
		}

		LOGWFS("*** Short Paths", (LPCSTR)NULL, false);

		for( csysFolderIt sit = gsysFolders.begin(); sit != gsysFolders.end(); ++sit )
		{
			sprintf(msg, "%5.5d: %s", sit->number, sit->shrtPathA.c_str());
			LOGWFS (msg, (LPCSTR)NULL, true);
		}

		LOGWFS("***",    (LPCSTR)NULL, false);
	}
	#endif

	{
		static LPCSTR relPaths[] =
		{
			"User\\Desktop",							// 00  0
			"Internet",									// 01  1
			"User\\StartMenu\\Programs",				// 02  2
			"Computer\\Controls",						// 03  3
			"Computer\\Printers",						// 04  4
			"User\\Documents",							// 05  5
			"User\\Favorites",							// 06  6
			"User\\StartMenu\\Programs\\Startup",		// 07  7
			"User\\Recent",								// 08  8
			"User\\SendTo",								// 09  9
			"Desktop\\RecycleBin",						// 0a 10
			"User\\StartMenu",							// 0b 11
			"User\\Documents",							// 0c 12
			"User\\Documents\\Music",					// 0d 13
			"User\\Documents\\Video",					// 0e 14
			"Unknown",									// 0f 15
			"User\\Desktop",							// 10 16
			"Drives",									// 11 17
			"Network",									// 12 18
			"User\\NetHood",							// 13 19
			"Windows\\Fonts",							// 14 20
			"User\\Templates",							// 15 21
			"Common\\StartMenu",						// 16 22
			"Common\\StartMenu\\Programs",				// 17 23
			"Common\\StartMenu\\Programs\\Startup",		// 18 24
			"Common\\Desktop",							// 19 25
			"User\\AppData",							// 1a 26
			"User\\PrintHood",							// 1b 27
			"User\\Local\\AppData",						// 1c 28
			"Alt\\Startup",								// 1d 29
			"Common\\Alt\\Startup",						// 1e 30
			"Common\\Favorites",						// 1f 31
			"User\\Local\\INetCache",					// 20 32
			"User\\Cookies",							// 21 33
			"User\\Local\\History",						// 22 34
			"Common\\AppData",							// 23 35
			"Windows",									// 24 36
			"Windows\\System",							// 25 37
			"ProgramFiles",								// 26 38
			"User\\Documents\\Pictures",				// 27 39
			"User",										// 28 40
			"Windows\\System",							// 29 41
			"ProgramFiles",								// 2a 42
			"ProgramFiles\\Common",						// 2b 43
			"ProgramFiles\\Common",						// 2c 44
			"Common\\Templates",						// 2d 45
			"Common\\Documents",						// 2e 46
			"Common\\StartMenu\\Programs\\AdminTools",	// 2f 47
			"User\\StartMenu\\Programs\\AdminTools",	// 30 48
			"Connections",								// 31 49
			"Unknown",									// 32 50
			"Unknown",									// 33 51
			"Unknown",									// 34 52
			"Common\\Documents\\Music",					// 35 53
			"Common\\Documents\\Pictures",				// 36 54
			"Common\\Documents\\Video",					// 37 55
			"Windows\\Resources",						// 38 56
			"User\\Local\\Resources",					// 39 57
			"Common\\OEM",								// 3a 58
			"User\\Local\\AppData\\CDBurnArea",			// 3b 59
			"Unknown",									// 3c 60
			"ComputersNearMe",							// 3d 61
			""                                          // 3e 62
		};

		size_t p;
		for( p = 0; p < SIZEOF(relPaths); p++ )
		{
#ifdef _JPEANSI
			grelPathsLA.push_back(relPaths[p]);
			grelPathsSA.push_back(MakeShortPath(relPaths[p]));
#else
			grelPathsLW.push_back(CharToWChar(relPaths[p]));
			grelPathsSW.push_back(MakeShortPath(CharToWChar(relPaths[p])));
#endif
		}

		astringsA keys, vals;
		CHAR      edrv[_MAX_DRIVE], edir[_MAX_DIR], efnm[_MAX_FNAME], adir[MAX_PATH];
		astring::size_type npos = astring::npos;

		GetIniSectVals("SpecialFolders", keys, vals);

		_splitpath(gaexePath, edrv, edir, efnm, NULL);
		sprintf(adir, "%s%s", edrv, edir);
		adir[strlen(adir)-1] = '\0'; // get rid of trailing slash

		LOGWFS("* SetWFSA: Building portable special folders list", (LPCSTR)NULL, false);
		LOGWFS("*************************************************", (LPCSTR)NULL, false);

		for( p = 0; p < keys.size(); p++ )
		{
			Detokenize(edrv, adir, efnm, NULL, NULL, NULL, keys[p]);
			Detokenize(edrv, adir, efnm, NULL, NULL, NULL, vals[p]);

			size_t f = atoi(keys[p].c_str());

#ifdef _JPEANSI
			if( f < grelPathsLA.size() && strspn(keys[p].c_str(), "0123456789") == (size_t)keys[p].size() )
#else
			if( f < grelPathsLW.size() && wcsspn(CharToWChar(keys[p]).c_str(), L"0123456789") == (size_t)keys[p].size() )
#endif
			{
#ifdef _JPEANSI
				grelPathsLA[f] = vals[p];
				grelPathsSA[f] = MakeShortPath(vals[p]);
#else
				grelPathsLW[f] = CharToWChar(vals[p]);
				grelPathsSW[f] = MakeShortPath(CharToWChar(vals[p]));
#endif
				#ifdef _LOGWFS
				{
					#ifdef _JPEANSI
					CHAR     msg[MAXPATH*2];
					sprintf (msg,  "%5.5d: %s",  f, grelPathsLA[f].c_str());
					LOGWFS  (msg, (LPCSTR)NULL,  true);
					sprintf (msg,  "%5.5d: %s",  f, grelPathsSA[f].c_str());
					LOGWFS  (msg, (LPCSTR)NULL,  true);
					#else
					WCHAR    msg[MAXPATH*2];
					swprintf(msg, L"%5.5d: %s",  f, grelPathsLW[f].c_str());
					LOGWFS  (msg, (LPCWSTR)NULL, true);
					swprintf(msg, L"%5.5d: %s",  f, grelPathsSW[f].c_str());
					LOGWFS  (msg, (LPCWSTR)NULL, true);
					#endif
				}
				#endif
			}
			else
			{
				#ifdef _LOGWFS
				bool fnd = false;
				#endif

				for( sysFolderIt sit = gsysFolders.begin(); sit != gsysFolders.end(); ++sit )
				{
#ifdef _JPEANSI
					if( _stricmp(sit->path.c_str(), keys[p].c_str()) == 0 )
#else
					if( _wcsicmp(sit->path.c_str(), CharToWChar(keys[p]).c_str()) == 0 )
#endif
					{
#ifdef _JPEANSI
						int s        = grelPathsLA.size();
#else
						int s        = grelPathsLW.size();
#endif
						sit->number  = s;
#ifdef _JPEANSI
						grelPathsLA.push_back(vals[p]);
						grelPathsSA.push_back(MakeShortPath(vals[p]));
#else
						grelPathsLW.push_back(CharToWChar(vals[p]));
						grelPathsSW.push_back(MakeShortPath(CharToWChar(vals[p])));
#endif
						#ifdef _LOGWFS
						{
							fnd          = true;
							#ifdef _JPEANSI
							CHAR     msg[MAXPATH*2];
							sprintf (msg,  "%5.5d: %s",  s, grelPathsLA[s].c_str());
							LOGWFS  (msg, (LPCSTR)NULL,  true);
							sprintf (msg,  "%5.5d: %s",  s, grelPathsSA[s].c_str());
							LOGWFS  (msg, (LPCSTR)NULL,  true);
							#else
							WCHAR    msg[MAXPATH*2];
							swprintf(msg, L"%5.5d: %s",  s, grelPathsLW[s].c_str());
							LOGWFS  (msg, (LPCWSTR)NULL, true);
							swprintf(msg, L"%5.5d: %s",  s, grelPathsSW[s].c_str());
							LOGWFS  (msg, (LPCWSTR)NULL, true);
							#endif
						}
						#endif

						break;
					}
				}

				#ifdef _LOGWFS
				if( !fnd )
				{
					CHAR    msg[MAXPATH*2];
					sprintf(msg, "%5.5d: %s=%s", p, keys[p].c_str(), vals[p].c_str());
					LOGWFS (msg, (LPCSTR)NULL, true);
				}
				#endif
			}
		}

		for( sysFolderIt sit = gsysFolders.begin(); sit != gsysFolders.end(); ++sit )
		{
			if( sit->number == UPRFCHANGE || sit->number == PROFCHANGE )
			{
				for( sysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
				{
					if( (sit->number == UPRFCHANGE && fIt->number == CSIDL_PROFILE) ||
						(sit->number == PROFCHANGE && fIt->number == CSIDL_PROFILES) )
					{
#ifdef _JPEANSI
						int     s    = grelPathsLA.size();
						astring tmp  = sit->path;
#else
						int     s    = grelPathsLW.size();
						wstring tmp  = sit->path;
#endif
						sit->number  = s;
#ifdef _JPEANSI
//						sit->path    = grelPathsLA[fIt->number]+sit->path.substr(fIt->longPathA.size());
						sit->path    = grelPathsLA[fIt->number];
#else
						sit->path    = grelPathsLW[fIt->number];
#endif
#ifdef _JPEANSI
						if( tmp.size() > fIt->longPathA.size() )
							sit->path += tmp.substr(fIt->longPathA.size());

						grelPathsLA.push_back(sit->path);
						grelPathsSA.push_back(MakeShortPath(sit->path));
#else
						if( tmp.size() > fIt->longPathW.size() )
							sit->path += tmp.substr(fIt->longPathW.size());

						grelPathsLW.push_back(sit->path);
						grelPathsSW.push_back(MakeShortPath(sit->path));
#endif

						#ifdef _LOGWFS
						{
							#ifdef _JPEANSI
							CHAR     msg[MAXPATH*2];
							sprintf (msg,  "%5.5d: %s",  s, grelPathsLA[s].c_str());
							LOGWFS  (msg, (LPCSTR)NULL,  true);
							sprintf (msg,  "%5.5d: %s",  s, grelPathsSA[s].c_str());
							LOGWFS  (msg, (LPCSTR)NULL,  true);
							#else
							WCHAR    msg[MAXPATH*2];
							swprintf(msg, L"%5.5d: %s",  s, grelPathsLW[s].c_str());
							LOGWFS  (msg, (LPCWSTR)NULL, true);
							swprintf(msg, L"%5.5d: %s",  s, grelPathsSW[s].c_str());
							LOGWFS  (msg, (LPCWSTR)NULL, true);
							#endif
						}
						#endif
						break;
					}
				}
			}
		}

		LOGWFS("*************************************************", (LPCSTR)NULL, false);

		#ifdef _LOGWFS
		#ifdef _JPEANSI
		for( p = 0; p < grelPathsLA.size(); p++ )
		{
			CHAR     msg[MAXPATH*2];
			sprintf (msg,  "%5.5d: %s",  p, grelPathsLA[p].c_str());
			LOGWFS  (msg, (LPCSTR)NULL,  true);
			sprintf (msg,  "%5.5d: %s",  p, grelPathsSA[p].c_str());
			LOGWFS  (msg, (LPCSTR)NULL,  true);
		}
		#else
		for( p = 0; p < grelPathsLW.size(); p++ )
		{
			WCHAR    msg[MAXPATH*2];
			swprintf(msg, L"%5.5d: %s",  p, grelPathsLW[p].c_str());
			LOGWFS  (msg, (LPCWSTR)NULL, true);
			swprintf(msg, L"%5.5d: %s",  p, grelPathsSW[p].c_str());
			LOGWFS  (msg, (LPCWSTR)NULL, true);
		}
		#endif
		#endif

		LOGWFS("*************************************************", (LPCSTR)NULL, false);
	}

	// Remove the user profile directory from blanket redirection since not doing so
	// will cause problems in general since it's the parent directory of so many
	// possible redirected special folder directories

	std::list<sysFolderIt> its;
	sysFolderIt            fBIt = gsysFolders.begin(), fEIt = gsysFolders.end(), fIt;

	for( fIt = fBIt; fIt != fEIt; ++fIt )
	{
		if( fIt->number == CSIDL_PROFILE )
			its.push_back(fIt);
	}

	std::list<sysFolderIt>::const_iterator iBIt = its.begin(), iEIt = its.end(), iIt;

	for( iIt = iBIt; iIt != iEIt; ++iIt )
		gsysFolders.erase(*iIt);

#ifdef _JPEANSI
	RectifyFolderList(gWFSExcludesA);
	RectifyFolderList(gWFSIncludesA);
	RectifyFolderList(gWFSIgnoresA);
#else
	RectifyFolderList(gWFSExcludesW);
	RectifyFolderList(gWFSIncludesW);
	RectifyFolderList(gWFSIgnoresW);
#endif

	ENDINTFS("*SetWFSA");
}

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void SetWFSFonts(bool add)
{
	if( grelPathsLA.size() < CSIDL_FONTS ) return;

	ByPassWFSBeg();

	CHAR    path[MAX_PATH];
	sprintf(path, "%s%s\\*.*", gportwfsA, grelPathsLA[CSIDL_FONTS].c_str());

	WIN32_FIND_DATAA wfd;
	HANDLE           hFile = FindFirstFileA(path, &wfd);
	bool             okay  = hFile != INVALID_HANDLE_VALUE;
	if(              okay )  SetFontResource(NULL, false, true, false);

	while( okay )
	{
		if( *wfd.cFileName != '.' &&
			(wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY )
		{
			sprintf(path, "%s%s\\%s", gportwfsA, grelPathsLA[CSIDL_FONTS].c_str(), wfd.cFileName);
			SetFontResource(path, add, false, false);
		}

		okay = FindNextFileA(hFile, &wfd) == TRUE;
	}

	FindClose(hFile);

	SetFontResource(NULL, false, false, true);

	ByPassWFSEnd();
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void SetWFSFonts(bool add)
{
	if( grelPathsLW.size() < CSIDL_FONTS ) return;

	ByPassWFSBeg();

	WCHAR    path[MAX_PATH];
	swprintf(path, L"%s%s\\*.*", gportwfsW, grelPathsLW[CSIDL_FONTS].c_str());

	WIN32_FIND_DATAW wfd;
	HANDLE           hFile = FindFirstFileW(path, &wfd);
	bool             okay  = hFile != INVALID_HANDLE_VALUE;
	if(              okay )  SetFontResource(NULL, false, true, false);

	while( okay )
	{
		if( *wfd.cFileName != L'.' &&
			(wfd.dwFileAttributes  & FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY )
		{
			swprintf(path, L"%s%s\\%s", gportwfsW, grelPathsLW[CSIDL_FONTS].c_str(), wfd.cFileName);
			SetFontResource(path, add, false, false);
		}

		okay = FindNextFileW(hFile, &wfd) == TRUE;
	}

	FindClose(hFile);

	SetFontResource(NULL, false, false, true);

	ByPassWFSEnd();
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IgnorePath(LPCSTR fulpath)
{
	if( !gWFSCheckIgnore ) return false;

	int         itlen, pathlen = strlen(fulpath);
	bool        notme, ignore  = false;
	castringAIt bIt = gWFSIgnoresA.begin(), eIt = gWFSIgnoresA.end(), it;

	for( it = bIt; it != eIt; ++it )
	{
		itlen = it->size();
		notme = itlen > 4 && it->at(itlen-4) == '\\' && it->at(itlen-3) == '*' &&
							 it->at(itlen-2) == '.'  && it->at(itlen-1) == '*';
		if( notme ) itlen -= 4;

		if( pathlen >= itlen && _strnicmp(fulpath, it->c_str(), itlen) == 0 )
		{
			if( (pathlen == itlen) ||
				(pathlen >  itlen  && fulpath[itlen] == '\\') )
			{
//				ignore = true;
//				if( notme && pathlen == itlen ) ignore = false;
				ignore = !notme || pathlen != itlen;
				break;
			}
		}
	}

#ifdef _LOGWFS
	if(  ignore ) LOGWFS("IgnorePath: ignoring",     (LPCSTR)NULL, true);
//	if( !ignore ) LOGWFS("IgnorePath: not ignoring", (LPCSTR)NULL, true);
#endif

	return ignore;
}

// ----------------------------------------------------------------------------
bool IgnorePath(LPCWSTR fulpath)
{
	if( !gWFSCheckIgnore ) return false;

	int         itlen, pathlen = wcslen(fulpath);
	bool        notme, ignore  = false;
	cwstringAIt bIt = gWFSIgnoresW.begin(), eIt = gWFSIgnoresW.end(), it;

	for( it = bIt; it != eIt; ++it )
	{
		itlen = it->size();
		notme = itlen > 4 && it->at(itlen-4) == L'\\' && it->at(itlen-3) == L'*' &&
							 it->at(itlen-2) == L'.'  && it->at(itlen-1) == L'*';
		if( notme ) itlen -= 4;

		if( pathlen >= itlen && _wcsnicmp(fulpath, it->c_str(), itlen) == 0 )
		{
			if( (pathlen == itlen) ||
				(pathlen >  itlen  && fulpath[itlen] == L'\\') )
			{
//				ignore = true;
//				if( notme && pathlen == itlen ) ignore = false;
				ignore = !notme || pathlen != itlen;
				break;
			}
		}
	}

#ifdef _LOGWFS
	if(  ignore ) LOGWFS("IgnorePath: ignoring",     (LPCSTR)NULL, true);
//	if( !ignore ) LOGWFS("IgnorePath: not ignoring", (LPCSTR)NULL, true);
#endif

	return ignore;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool RedirectPath(LPCSTR func, LPCSTR pathIn, LPSTR pathOut, bool& ignore, bool find, int action)
{
	bool redir = false;
	ignore     = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
		hash = DiscoverIt(0, pathIn, func, action);

	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		redir = ValidatePath(pathIn, pathOut, find, action != 1); // action 1 is open

		if( redir )
		{
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, pathIn, func, action, true);
#endif
		}
		else
		{
			if( pathIn && IgnorePath(pathIn) )
				ignore =  true;
		}
	}
#ifdef DISCOVER
	}
#endif

	return redir;
}

// ----------------------------------------------------------------------------
bool RedirectPath(LPCSTR func, LPCWSTR pathIn, LPWSTR pathOut, bool& ignore, bool find, int action)
{
	bool redir = false;
	ignore     = false;

#ifdef DISCOVER
	DWORD hash;
	if( gPipeData.discovery )
		hash = DiscoverIt(0, pathIn, func, action);

	if( gPipeData.discovery != 1 )
	{
#endif
	if( !ByPassModule() )
	{
		redir = ValidatePath(pathIn, pathOut, find, action != 1); // action 1 is open

		if( redir )
		{
#ifdef DISCOVER
			if( gPipeData.discovery )
				DiscoverIt(hash, pathIn, func, action, true);
#endif
		}
		else
		{
			if( pathIn && IgnorePath(pathIn) )
				ignore =  true;
		}
	}
#ifdef DISCOVER
	}
#endif

	return redir;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool UnChangePathTest(LPSTR path, bool gmfnFix, bool useLong, DWORD buflen, DWORD& reqlen)
{
	bool   ret   = false;
	LPCSTR rest1 = path + (useLong ? gportwfsl : gshrtwfsl);

//	LOGWFS("UnChangePath",  path,                            true);
//	LOGWFS("******** long", useLong ? "yes"     : "no",      true);
//	LOGWFS("******** pwfs", useLong ? gportwfsA : gshrtwfsA, true);
//	LOGWFS("******** rst1", rest1,                           true);

	size_t  rplen;
	size_t  r     = (size_t)-1;
	size_t  rlen2 =  0;
	size_t  plen2 =  strlen(rest1);

#ifdef _JPEANSI
	LPCSTR  str;
	size_t  np    =  useLong ? grelPathsLA.size() : grelPathsSA.size();
#else
	LPCWSTR str;
	astring arelPathr;
	size_t  np    =  useLong ? grelPathsLW.size() : grelPathsSW.size();
#endif

	for( size_t rp = 0; rp < np; rp++ )
	{
#ifdef _JPEANSI
		rplen     = useLong ? grelPathsLA[rp].size()  : grelPathsSA[rp].size();
		str       = useLong ? grelPathsLA[rp].c_str() : grelPathsSA[rp].c_str();

		if( plen2 >= rplen && _strnicmp(rest1, str, rplen) == 0 )
#else
		rplen     = useLong ? grelPathsLW[rp].size()  : grelPathsSW[rp].size();
		str       = useLong ? grelPathsLW[rp].c_str() : grelPathsSW[rp].c_str();
		arelPathr = WCharToChar(str);

		if( plen2 >= rplen && _strnicmp(rest1, arelPathr.c_str(), rplen) == 0 )
#endif
		{
			if( rplen > rlen2 )
			{
				r     = rp;
				rlen2 = rplen;
			}
		}
	}

	if( r != (size_t)-1 && rlen2 )
	{
		bool   equal = plen2 == rlen2;
		LPCSTR rest2 = rest1 +  rlen2;

//		#ifdef _LOGWFS
//		CHAR   nbr[16];
//		LOGWFS("******** relp", useLong ? grelPathsLA[r].c_str() : grelPathsSA[r].c_str(), true);
//		LOGWFS("******** eqls", equal   ? "yes"                  : "no",                   true);
//		LOGWFS("******** rest", equal   ? ""                     : rest2,                  true);
//		LOGWFS("******** r = ", itoa(r, nbr, 10), true);
//		#endif

		for( csysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
		{
			if( fIt->number == r )
			{
				reqlen = useLong ? fIt->longLen : fIt->shrtLen;
				if( !equal ) reqlen += strlen(rest2);

//				LOGWFS("******** blen", itoa(buflen, nbr, 10), true);
//				LOGWFS("******** rlen", itoa(reqlen, nbr, 10), true);

				CHAR   temp[MAXPATH];
				strcpy(temp, useLong ? fIt->longPathA.c_str() : fIt->shrtPathA.c_str());
				if( !equal ) strcat(temp, rest2);

//				LOGWFS("******** temp", temp, true);

				if( SkipWFSRedir(temp, strlen(temp)) )
				{
					reqlen = max(strlen(path), strlen(temp));
					break;
				}

				if( buflen > reqlen )
				{
					strcpy(path, temp);
				}
				else
				{
					if( gmfnFix ) reqlen = buflen;
					if( buflen )
					{
						strncpy(path, temp, buflen-1);
						path[buflen-1] = '\0';
					}
				}

//				LOGWFS("******** shlp", useLong ? fIt->longPathA.c_str() : fIt->shrtPathA.c_str(), true);
//				LOGWFS("******** newp", path, true);

				ret = true;
				break;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool UnChangePathTest(LPWSTR path, bool gmfnFix, bool useLong, DWORD buflen, DWORD& reqlen)
{
	bool    ret   = false;
	LPCWSTR rest1 = path + (useLong ? gportwfsl : gshrtwfsl);

//	LOGWFS("UnChangePath",  path,                            true);
//	LOGWFS("******** long", useLong ? "yes"     : "no",      true);
//	LOGWFS("******** pwfs", useLong ? gportwfsA : gshrtwfsA, true);
//	LOGWFS("******** rst1", rest1,                           true);

	size_t  rplen;
	size_t  r     = (size_t)-1;
	size_t  rlen2 =  0;
	size_t  plen2 =  wcslen(rest1);

#ifdef _JPEANSI
	LPCSTR  str;
	wstring wrelPathr;
	size_t  np    = useLong ? grelPathsLA.size() : grelPathsSA.size();
#else
	LPCWSTR str;
	size_t  np    = useLong ? grelPathsLW.size() : grelPathsSW.size();
#endif

	for( size_t rp = 0; rp < np; rp++ )
	{
#ifdef _JPEANSI
		rplen     = useLong ? grelPathsLA[rp].size()  : grelPathsSA[rp].size();
		str       = useLong ? grelPathsLA[rp].c_str() : grelPathsSA[rp].c_str();
		wrelPathr = CharToWChar(str);

		if( plen2 >= rplen && _wcsnicmp(rest1, wrelPathr.c_str(), rplen) == 0 )
#else
		rplen     = useLong ? grelPathsLW[rp].size()  : grelPathsSW[rp].size();
		str       = useLong ? grelPathsLW[rp].c_str() : grelPathsSW[rp].c_str();

		if( plen2 >= rplen && _wcsnicmp(rest1, str, rplen) == 0 )
#endif
		{
			if( rplen > rlen2 )
			{
				r     = rp;
				rlen2 = rplen;
			}
		}
	}

	if( r != (size_t)-1 && rlen2 )
	{
		bool    equal = plen2 == rlen2;
		LPCWSTR rest2 = rest1 +  rlen2;

//		#ifdef _LOGWFS
//		WCHAR   nbr[16];
//		LOGWFS("******** relp", useLong ? grelPathsLA[r].c_str() : grelPathsSA[r].c_str(), true);
//		LOGWFS("******** eqls", equal   ? "yes"                  : "no",                   true);
//		LOGWFS("******** rest", equal   ? L""                    : rest2,                  true);
//		LOGWFS("******** r = ", _itow(r, nbr, 10), true);
//		#endif

		for( csysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
		{
			if( fIt->number == r )
			{
				reqlen = useLong ? fIt->longLen : fIt->shrtLen;
				if( !equal ) reqlen += wcslen(rest2);

//				LOGWFS("******** blen", _itow(buflen, nbr, 10), true);
//				LOGWFS("******** rlen", _itow(reqlen, nbr, 10), true);

				WCHAR  temp[MAXPATH];
				wcscpy(temp, useLong ? fIt->longPathW.c_str() : fIt->shrtPathW.c_str());
				if( !equal ) wcscat(temp, rest2);

//				LOGWFS("******** temp", temp, true);

				if( SkipWFSRedir(temp, wcslen(temp)) )
				{
					reqlen = max(wcslen(path), wcslen(temp));
					break;
				}

				if( buflen > reqlen )
				{
					wcscpy(path, temp);
				}
				else
				{
					if( gmfnFix ) reqlen = buflen;
					if( buflen )
					{
						wcsncpy(path, temp, buflen-1);
						path[buflen-1] = L'\0';
					}
				}

//				LOGWFS("******** shlp", useLong ? fIt->longPathW.c_str() : fIt->shrtPathW.c_str(), true);
//				LOGWFS("******** newp", path, true);

				ret = true;
				break;
			}
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool UnChangePath(LPSTR path, bool gmfnFix, DWORD buflen, DWORD& reqlen)
{
	if( !path || (buflen < reqlen) )
	{
		// just fake it for now - otherwise we HAVE to have our own path buffer in order
		// to get the resulting path from the api in order to see if it needs to be
		// un-redirected in order to get the valid return length

		reqlen = gmfnFix ? buflen : MAX_PATH;
		LOGWFS("UnChangePath - returning false due to nul path or buflen < reqlen", (LPCSTR)NULL, true);
		return false;
	}

	BEGINTFS();

	bool   ret    = false;
	size_t plen1  = strlen(path);
	bool   redirl = gportwfsl && (plen1 > gportwfsl+1) && (_strnicmp(path, gportwfsA, gportwfsl) == 0);
	bool   redirs = gshrtwfsl && (plen1 > gshrtwfsl+1) && (_strnicmp(path, gshrtwfsA, gshrtwfsl) == 0);

	if( !ret && redirl ) ret = UnChangePathTest(path, gmfnFix, true,  buflen, reqlen);
	if( !ret && redirs ) ret = UnChangePathTest(path, gmfnFix, false, buflen, reqlen);

	#ifdef _LOGWFS
	if( ret ) LOGWFS("UnChangePath - returning true - matching redir path found",     path, true);
	else      LOGWFS("UnChangePath - returning false - no matching redir path found", path, true);
	#endif

	ENDINTFS("*UnChangePathA");

	return ret;
}

// ----------------------------------------------------------------------------
bool UnChangePath(LPWSTR path, bool gmfnFix, DWORD buflen, DWORD& reqlen)
{
	if( !path || (buflen < reqlen) )
	{
		// just fake it for now - otherwise we HAVE to have our own path buffer in order
		// to get the resulting path from the api in order to see if it needs to be
		// un-redirected in order to get the valid return length

		reqlen = gmfnFix ? buflen : MAX_PATH;
		LOGWFS("UnChangePath - returning false due to nul path or buflen < reqlen", (LPCSTR)NULL, true);
		return false;
	}

	BEGINTFS();

	bool   ret    = false;
	size_t plen1  = wcslen(path);
	bool   redirl = gportwfsl && (plen1 > gportwfsl+1) && (_wcsnicmp(path, gportwfsW, gportwfsl) == 0);
	bool   redirs = gshrtwfsl && (plen1 > gshrtwfsl+1) && (_wcsnicmp(path, gshrtwfsW, gshrtwfsl) == 0);

	if( !ret && redirl ) ret = UnChangePathTest(path, gmfnFix, true,  buflen, reqlen);
	if( !ret && redirs ) ret = UnChangePathTest(path, gmfnFix, false, buflen, reqlen);

	#ifdef _LOGWFS
	if( ret ) LOGWFS("UnChangePath - returning true - matching redir path found",     path, true);
	else      LOGWFS("UnChangePath - returning false - no matching redir path found", path, true);
	#endif

	ENDINTFS("*UnChangePathW");

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SkipWFSRedir(LPCSTR fulpath, int pathlen)
{
	if( !gWFSCheckSkip ) return false;

	int  itlen;
	bool skip = gWFSExcludeAll;

	if( !skip )
	{
		castringAIt bIt = gWFSExcludesA.begin(), eIt = gWFSExcludesA.end(), it;

		for( it = bIt; it != eIt; ++it )
		{
			itlen = it->size();

			if( pathlen >= itlen && _strnicmp(fulpath, it->c_str(), itlen) == 0 )
			{
				if( (pathlen == itlen) ||
					(pathlen >  itlen  && fulpath[itlen] == '\\') )
				{
					skip = true;
					break;
				}
			}
		}
	}

	if( skip )
	{
		castringAIt bIt = gWFSIncludesA.begin(), eIt = gWFSIncludesA.end(), it;

		for( it = bIt; it != eIt; ++it )
		{
			itlen = it->size();

			if( pathlen >= itlen && _strnicmp(fulpath, it->c_str(), itlen) == 0 )
			{
				if( (pathlen == itlen) ||
					(pathlen >  itlen  && fulpath[itlen] == '\\') )
				{
					skip = false;
					break;
				}
			}
		}
	}

#ifdef _LOGWFS
	if( skip ) LOGWFS("SkipWFSRedir: skipping path", fulpath, true);
#endif

	return skip;
}

// ----------------------------------------------------------------------------
bool SkipWFSRedir(LPCWSTR fulpath, int pathlen)
{
	if( !gWFSCheckSkip ) return false;

	int  itlen;
	bool skip = gWFSExcludeAll;

	if( !skip )
	{
		cwstringAIt bIt = gWFSExcludesW.begin(), eIt = gWFSExcludesW.end(), it;

		for( it = bIt; it != eIt; ++it )
		{
			itlen = it->size();

			if( pathlen >= itlen && _wcsnicmp(fulpath, it->c_str(), itlen) == 0 )
			{
				if( (pathlen == itlen) ||
					(pathlen >  itlen  && fulpath[itlen] == L'\\') )
				{
					skip = true;
					break;
				}
			}
		}
	}

	if( skip )
	{
		cwstringAIt bIt = gWFSIncludesW.begin(), eIt = gWFSIncludesW.end(), it;

		for( it = bIt; it != eIt; ++it )
		{
			itlen = it->size();

			if( pathlen >= itlen && _wcsnicmp(fulpath, it->c_str(), itlen) == 0 )
			{
				if( (pathlen == itlen) ||
					(pathlen >  itlen  && fulpath[itlen] == L'\\') )
				{
					skip = false;
					break;
				}
			}
		}
	}

#ifdef _LOGWFS
	if( skip ) LOGWFS("SkipWFSRedir: skipping path", fulpath, true);
#endif

	return skip;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
csysFolderIt GetSysFolder(LPCSTR fulpath, size_t lenpath, bool& useLong, bool exact=true)
{
	csysFolderIt bIt = gsysFolders.begin(), eIt = gsysFolders.end(), fIt;

	useLong  = true;
	for( fIt = bIt; fIt != eIt; ++fIt )
	{
		if( lenpath < fIt->longLen )                                   continue;
		if( _strnicmp(fulpath, fIt->longPathA.c_str(), fIt->longLen) ) continue;

		if( !exact )                        return fIt;
		if( lenpath == fIt->longLen )       return fIt;
		if( fulpath[fIt->longLen] == '\\' ) return fIt;
	}

	useLong  = false;
	for( fIt = bIt; fIt != eIt; ++fIt )
	{
		if( lenpath < fIt->shrtLen )                                   continue;
		if( _strnicmp(fulpath, fIt->shrtPathA.c_str(), fIt->shrtLen) ) continue;

		if( !exact )                        return fIt;
		if( lenpath == fIt->shrtLen )       return fIt;
		if( fulpath[fIt->shrtLen] == '\\' ) return fIt;
	}

	return eIt;
}
// ----------------------------------------------------------------------------
csysFolderIt GetSysFolder(LPCWSTR fulpath, size_t lenpath, bool& useLong, bool exact=true)
{
	csysFolderIt bIt = gsysFolders.begin(), eIt = gsysFolders.end(), fIt;

	useLong  = true;
	for( fIt = bIt; fIt != eIt; ++fIt )
	{
		if( lenpath < fIt->longLen )                                   continue;
		if( _wcsnicmp(fulpath, fIt->longPathW.c_str(), fIt->longLen) ) continue;

		if( !exact )                         return fIt;
		if( lenpath == fIt->longLen )        return fIt;
		if( fulpath[fIt->longLen] == L'\\' ) return fIt;
	}

	useLong  = false;
	for( fIt = bIt; fIt != eIt; ++fIt )
	{
		if( lenpath < fIt->shrtLen )                                   continue;
		if( _wcsnicmp(fulpath, fIt->shrtPathW.c_str(), fIt->shrtLen) ) continue;

		if( !exact )                         return fIt;
		if( lenpath == fIt->shrtLen )        return fIt;
		if( fulpath[fIt->shrtLen] == L'\\' ) return fIt;
	}

	return eIt;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ValidatePath(LPCSTR pathIn, LPSTR pathOut, bool find, bool modify)
{
	if( pathOut )  *pathOut = '\0';
	if( !pathIn || !pathOut ) return false;

	BEGINTFS();

	bool redirit = false;
	bool skip    = IsDevicePath(pathIn);

#ifdef _LOGWFS
	if(  skip ) LOGWFS("ValidatePath: skipping non-file path", pathIn, true);
#endif

	if( !skip )
	{
		bool    uncpath;
		CHAR    fulpath[MAXPATH];
		astring modpath = CorrectPathWFS(pathIn, uncpath);

		if( uncpath || (modpath.size() > 2 && modpath[1] == ':' && modpath[2] == '\\') )
		{
			strcpy(fulpath, modpath.c_str());
		}
		else
		{
			CHAR* file;
			ByPassWFSBeg();
			GetFullPathNameA(modpath.c_str(), SIZEOF(fulpath), fulpath, &file);
			ByPassWFSEnd();
		}

		LOGWFS("ValidatePath: pathIn ", pathIn,  true);
		LOGWFS("              modpath", modpath.c_str(), true);
		LOGWFS("              fulpath", fulpath, true);

		size_t plen = strlen(fulpath);
		skip        = SkipWFSRedir(fulpath, plen);

		if( !skip )
		{
			bool         useLong = true;
			csysFolderIt gotIt   = GetSysFolder(fulpath, plen, useLong);

			if( gotIt != gsysFolders.end() )
			{
				#ifdef _LOGWFS
				LOGWFS(fulpath, (LPCSTR)NULL, true);
				if( useLong )
					LOGWFS(gotIt->longPathA.c_str(), (LPCSTR)NULL, true);
				else
					LOGWFS(gotIt->shrtPathA.c_str(), (LPCSTR)NULL, true);
				#endif

				bool fnd = false;
				MakeFolderPathRel(gotIt, fulpath, pathOut, useLong);

				if( !modify )
				{
#ifdef INMEMWFS
					redirPathsA::iterator it = gredPathsA.find(pathOut);
					fnd = it != gredPathsA.end();

					if( fnd )
					{
						fnd = it->second;
					}
					else
					{
#endif
						if( find )
						{
							ByPassWFSBeg();
							WIN32_FIND_DATAA wfd;
							HANDLE hFF  = FindFirstFileA(pathOut, &wfd);
							fnd =  hFF != INVALID_HANDLE_VALUE;
							if( fnd ) FindClose(hFF);
							ByPassWFSEnd();
						}
						else
						{
							fnd = PathExists(pathOut, false);
						}
#ifdef INMEMWFS
						gredPathsA.insert(redirPathsA::value_type(pathOut, fnd));
					}
#endif
					LOGWFS(fnd ? "redirected path found" : "redirected path not found", (LPCSTR)NULL, true);
				}

//				if( fnd || modify ) return true;
				redirit = fnd || modify;
			}
		}
	}

	if( !redirit )
	{
		// original access is allowed if the redirected path does not yet exist and
		// if the access request is not destructive (i.e., write or delete)
#ifdef _LOGWFS
		if( strlen(pathIn) >=  MAXPATH )
			MessageBoxA(NULL, "ValidatePathA - MAXPATH ERROR", DLLNAMEA " Runtime Warning", MB_OK);
#endif
		strcpy(pathOut, pathIn);
	}

	if( redirit )
	{
		ENDINTFS("*ValidatePathA(redir)");
/*		if( find )
			ENDINTFS("*ValidatePathA(redir::find)");
		else
			ENDINTFS("*ValidatePathA(redir::nofind)");*/
	}
	else
		ENDINTFS("*ValidatePathA(noredir)");

//	return false;
	return redirit;
}

// ----------------------------------------------------------------------------
bool ValidatePath(LPCWSTR pathIn, LPWSTR pathOut, bool find, bool modify)
{
	if( pathOut )  *pathOut = L'\0';
	if( !pathIn || !pathOut ) return false;

	BEGINTFS();

	bool redirit = false;
	bool skip    = IsDevicePath(pathIn);

#ifdef _LOGWFS
	if(  skip ) LOGWFS("ValidatePath: skipping non-file path", pathIn, true);
#endif

	if( !skip )
	{
		bool    uncpath;
		WCHAR   fulpath[MAXPATH];
		wstring modpath = CorrectPathWFS(pathIn, uncpath);

		if( uncpath || (modpath.size() > 2 && modpath[1] == L':' && modpath[2] == L'\\') )
		{
			wcscpy(fulpath, modpath.c_str());
		}
		else
		{
			WCHAR* file;
			ByPassWFSBeg();
			ntGetFullPathNameW(modpath.c_str(), SIZEOF(fulpath), fulpath, &file);
			ByPassWFSEnd();
		}

		LOGWFS("ValidatePath: pathIn ", pathIn,  true);
		LOGWFS("              modpath", modpath.c_str(), true);
		LOGWFS("              fulpath", fulpath, true);

		size_t plen = wcslen(fulpath);
		skip        = SkipWFSRedir(fulpath, plen);

		if( !skip )
		{
			bool         useLong = true;
			csysFolderIt gotIt   = GetSysFolder(fulpath, plen, useLong);

			if( gotIt != gsysFolders.end() )
			{
				#ifdef _LOGWFS
				LOGWFS(fulpath, (LPCWSTR)NULL, true);
				if( useLong )
					LOGWFS(gotIt->longPathW.c_str(), (LPCWSTR)NULL, true);
				else
					LOGWFS(gotIt->shrtPathW.c_str(), (LPCWSTR)NULL, true);
				#endif

				bool fnd = false;
				MakeFolderPathRel(gotIt, fulpath, pathOut, useLong);

				if( !modify )
				{
#ifdef INMEMWFS
					redirPathsW::iterator it = gredPathsW.find(pathOut);
					fnd = it != gredPathsW.end();

					if( fnd )
					{
						fnd = it->second;
					}
					else
					{
#endif
						if( find )
						{
							ByPassWFSBeg();
							WIN32_FIND_DATAW wfd;
							HANDLE hFF  = ntFindFirstFileW(pathOut, &wfd);
							fnd =  hFF != INVALID_HANDLE_VALUE;
							if( fnd ) FindClose(hFF);
							ByPassWFSEnd();
						}
						else
						{
							fnd = PathExists(pathOut, false);
						}
#ifdef INMEMWFS
						gredPathsW.insert(redirPathsW::value_type(pathOut, fnd));
					}
#endif
					LOGWFS(fnd ? "redirected path found" : "redirected path not found", (LPCSTR)NULL, true);
				}

//				if( fnd || modify ) return true;
				redirit = fnd || modify;
			}
		}
	}


	if( !redirit )
	{
		// original access is allowed if the redirected path does not yet exist and
		// if the access request is not destructive (i.e., write or delete)
#ifdef _LOGWFS
		if( wcslen(pathIn) >= MAXPATH )
			MessageBoxA(NULL, "ValidatePathW - MAXPATH ERROR", DLLNAMEA " Runtime Warning", MB_OK);
#endif
		wcscpy(pathOut, pathIn);
	}

	if( redirit )
	{
		ENDINTFS("*ValidatePathW(redir)");
/*		if( find )
			ENDINTFS("*ValidatePathW(redir::find)");
		else
		{
			if( modify )
				ENDINTFS("*ValidatePathW(redir::nofind::modify)");
			else
				ENDINTFS("*ValidatePathW(redir::nofind::nomodify)");
		}*/
	}
	else
		ENDINTFS("*ValidatePathW(noredir)");

//	return false;
	return redirit;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool VerifyPathNF(LPCSTR pathIn, LPSTR pathOut, DWORD& err)
{
	bool ret =  false;
	if(  err == ERROR_PATH_NOT_FOUND && pathIn && pathIn != pathOut )
	{
		CHAR   pth[MAXPATH] = "", dir[MAXPATH] = "";
		_splitpath(pathIn, pth, dir, NULL, NULL);
		strcat(pth, dir);

		if( ValidatePath(pth, pathOut, false, false) )
		{
			LOGWFS("***** Setting ret && last error to \"file not found\" since portable path exists but portable file doesn't *****", pathOut, true);
			err = ERROR_FILE_NOT_FOUND;
			ret = true;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool VerifyPathNF(LPCWSTR pathIn, LPWSTR pathOut, DWORD& err)
{
	bool ret =  false;
	if(  err == ERROR_PATH_NOT_FOUND && pathIn && pathIn != pathOut )
	{
		WCHAR   pth[MAXPATH] = L"", dir[MAXPATH] = L"";
		_wsplitpath(pathIn, pth, dir, NULL, NULL);
		wcscat (pth, dir);

		if( ValidatePath(pth, pathOut, false, false) )
		{
			LOGWFS("***** Setting ret && last error to \"file not found\" since portable path exists but portable file doesn't *****", pathOut, true);
			err = ERROR_FILE_NOT_FOUND;
			ret = true;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ValidateEnvP(LPCSTR pathIn, LPSTR pathOut)
{
	if(  pathOut )  *pathOut = '\0';
	if( !pathIn  || !pathOut ) return false;

	astringIt pIt;
	astrings  pathsIn, pathsOut;
	astring   valueIn = pathIn;
	bool      fnd     = false;
	size_t    beg     = 0;
	size_t    end;

	while( (end = valueIn.find(';', beg)) != astring::npos )
	{
		pathsIn.push_back(valueIn.substr(beg, end-beg));
		if( end+1 >= valueIn.size() ) break;
		beg = end + 1;
	}

	if( beg < valueIn.size() )
		pathsIn.push_back(valueIn.substr(beg, valueIn.size()-beg));


	for( pIt = pathsIn.begin(); pIt != pathsIn.end(); ++pIt )
	{
		for( csysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
		{
			if( _strnicmp(pIt->c_str(), fIt->longPathA.c_str(), fIt->longLen) == 0 )
			{
				CHAR relPath[MAXPATH];
				MakeFolderPathRel(fIt, pIt->c_str(), relPath, true);

				if( PathExists(relPath) )
				{
					pathsOut.push_back(relPath);
					fnd = true;
					break;
				}
			}
		}
	}

	for( pIt = pathsIn.begin(); pIt != pathsIn.end(); ++pIt )
		pathsOut.push_back(*pIt);

	*pathOut = '\0';

	for( pIt = pathsOut.begin(); pIt != pathsOut.end(); ++pIt )
	{
		if( pIt != pathsOut.begin() ) strcat(pathOut, ";");
		strcat(pathOut, pIt->c_str());
	}

	return fnd;
}

// ----------------------------------------------------------------------------
bool ValidateEnvP(LPCWSTR pathIn, LPWSTR pathOut)
{
	if(  pathOut )  *pathOut = L'\0';
	if( !pathIn  || !pathOut ) return false;

	wstringIt pIt;
	wstrings  pathsIn, pathsOut;
	wstring   valueIn = pathIn;
	bool      fnd     = false;
	size_t    beg     = 0;
	size_t    end;

	while( (end = valueIn.find(L';', beg)) != wstring::npos )
	{
		pathsIn.push_back(valueIn.substr(beg, end-beg));
		if( end+1 >= valueIn.size() ) break;
		beg = end + 1;
	}

	if( beg < valueIn.size() )
		pathsIn.push_back(valueIn.substr(beg, valueIn.size()-beg));


	for( pIt = pathsIn.begin(); pIt != pathsIn.end(); ++pIt )
	{
		for( csysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
		{
			if( _wcsnicmp(pIt->c_str(), fIt->longPathW.c_str(), fIt->longLen) == 0 )
			{
				WCHAR relPath[MAXPATH];
				MakeFolderPathRel(fIt, pIt->c_str(), relPath, true);

				if( PathExists(relPath) )
				{
					pathsOut.push_back(relPath);
					fnd = true;
					break;
				}
			}
		}
	}

	for( pIt = pathsIn.begin(); pIt != pathsIn.end(); ++pIt )
		pathsOut.push_back(*pIt);

	*pathOut = L'\0';

	for( pIt = pathsOut.begin(); pIt != pathsOut.end(); ++pIt )
	{
		if( pIt != pathsOut.begin() ) wcscat(pathOut, L";");
		wcscat(pathOut, pIt->c_str());
	}

	return fnd;
}

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void InitLogSpecialsOut(csysFolderIt& fIt, LPCSTR path, int plen, bool useLong, astrings& log, LPCSTR& fm1)
{
	if( !SkipWFSRedir(path, plen) )
	{
		LPCSTR  fmt  = "   %18.18s %s ==> %s";
		CHAR    msg[1024],            relPath[MAXPATH];
		MakeFolderPathRel (fIt, path, relPath, useLong);
		sprintf(msg,  fmt, fm1, path, relPath);
		log.push_back(msg);
		fm1 = " ";
	}
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void InitLogSpecialsOut(csysFolderIt& fIt, LPCWSTR path, int plen, bool useLong, wstrings& log, LPCWSTR& fm1)
{
	if( !SkipWFSRedir(path, plen) )
	{
		LPCWSTR fmt  = L"   %18.18s %s ==> %s";
		WCHAR   msg[1024],            relPath[MAXPATH];
		MakeFolderPathRel (fIt, path, relPath, useLong);
		swprintf(msg, fmt, fm1, path, relPath);
		log.push_back(msg);
		fm1 = L" ";
	}
}

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void InitLogSpecials(castring& ttl, astrings& log)
{
	CHAR         msg[1024];
	LPCSTR       fm1  = ttl.c_str();
	csysFolderIt bfIt = gsysFolders.begin(), efIt = gsysFolders.end(), fIt;
	LPSTR        ttl1 = "Special folders:";

	for( size_t f = 0; f < 256; f++ )
	{
		for( fIt = bfIt; fIt != efIt; ++fIt )
		{
			if( fIt->number == f )
			{
				sprintf(msg, "   %18.18s %2.2d - %s (%s)",
						ttl1, f, fIt->longPathA.c_str(), fIt->shrtPathA.c_str());
				log.push_back(msg);
				ttl1 = " ";
				break;
			}
		}
	}

	for( fIt = bfIt; fIt != efIt; ++fIt )
	{
		InitLogSpecialsOut(fIt, fIt->longPathA.c_str(), fIt->longLen, true,  log, fm1);
	}

	for( fIt = bfIt; fIt != efIt; ++fIt )
	{
		InitLogSpecialsOut(fIt, fIt->shrtPathA.c_str(), fIt->shrtLen, false, log, fm1);
	}

	astringAIt biIt = gWFSIncludesA.begin(), eiIt = gWFSIncludesA.end(), iIt;

	for( iIt = biIt; iIt != eiIt; ++iIt )
	{
		bool fnd = false;
		for( fIt = bfIt; fIt != efIt; ++fIt )
		{
			if( *iIt == fIt->longPathA || *iIt == fIt->shrtPathA )
			{
				fnd  =  true;
				break;
			}
		}

		if( !fnd )
		{
			bool useLong = false;
			fIt  = GetSysFolder(iIt->c_str(), strlen(iIt->c_str()), useLong);

			if( fIt != gsysFolders.end() )
				InitLogSpecialsOut(fIt, iIt->c_str(), iIt->size(), useLong, log, fm1);
		}
	}

	if( fm1 == ttl.c_str() )
	{
		sprintf(msg, "   %18.18s %s", fm1, "<nothing>");
		log.push_back(msg);
	}
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void InitLogSpecials(cwstring& ttl, wstrings& log)
{
	WCHAR        msg[1024];
	LPCWSTR      fm1  = ttl.c_str();
	csysFolderIt bfIt = gsysFolders.begin(), efIt = gsysFolders.end(), fIt;
	LPWSTR       ttl1 = L"Special folders:";

	for( size_t f = 0; f < 256; f++ )
	{
		for( fIt = bfIt; fIt != efIt; ++fIt )
		{
			if( fIt->number == f )
			{
				swprintf(msg, L"   %18.18s %2.2d - %s (%s)",
						 ttl1, f, fIt->longPathW.c_str(), fIt->shrtPathW.c_str());
				log.push_back(msg);
				ttl1 = L" ";
				break;
			}
		}
	}

	for( fIt = bfIt; fIt != efIt; ++fIt )
	{
		InitLogSpecialsOut(fIt, fIt->longPathW.c_str(), fIt->longLen, true,  log, fm1);
	}

	for( fIt = bfIt; fIt != efIt; ++fIt )
	{
		InitLogSpecialsOut(fIt, fIt->shrtPathW.c_str(), fIt->shrtLen, false, log, fm1);
	}

	wstringAIt biIt = gWFSIncludesW.begin(), eiIt = gWFSIncludesW.end(), iIt;

	for( iIt = biIt; iIt != eiIt; ++iIt )
	{
		bool fnd = false;
		for( fIt = bfIt; fIt != efIt; ++fIt )
		{
			if( *iIt == fIt->longPathW || *iIt == fIt->shrtPathW )
			{
				fnd  =  true;
				break;
			}
		}

		if( !fnd )
		{
			bool useLong = false;
			fIt  = GetSysFolder(iIt->c_str(), wcslen(iIt->c_str()), useLong);

			if( fIt != gsysFolders.end() )
				InitLogSpecialsOut(fIt, iIt->c_str(), iIt->size(), useLong, log, fm1);
		}
	}

	if( fm1 == ttl.c_str() )
	{
		swprintf(msg, L"   %18.18s %s", fm1, L"<nothing>");
		log.push_back(msg);
	}
}

#endif // _JPEANSI

} // namespace wfs

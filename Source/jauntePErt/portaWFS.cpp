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

#include "portaWFSHookNt.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _HOOKWFS9x
HOOKAPI(int  HOOKFNC(AddFontResourceA)(LPCSTR path), AddFontResourceA, wfsnsp);
HOOKAPI(HINS HOOKFNC(ShellExecuteA)(HWND hWnd, LPCSTR op, LPCSTR file, LPCSTR parms, LPCSTR dir, int showCmd), ShellExecuteA, wfsnsp);
HOOKAPI(BOOL HOOKFNC(ShellExecuteExA)(SHELLEXECUTEINFOA* sei), ShellExecuteExA, wfsnsp);
#ifndef _USENTDLL2
//HOOKAPI(int  HOOKFNC(SHFileOperationA)(SHFILEOPSTRUCTA* fileOp), SHFileOperationA, wfsnsp);
//HOOKAPI(DPTR HOOKFNC(SHGetFileInfoA)(LPCSTR path, DWORD attrs, SHFILEINFOA* sfi, UINT sizefi, UINT flags), SHGetFileInfoA, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetDataFromIDListA)(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size), SHGetDataFromIDListA, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(SHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path), SHGetPathFromIDListA, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetSpecialFolderPathA)(HWND hWnd, LPSTR path, int folder, BOOL create), SHGetSpecialFolderPathA, wfsnsp);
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
HOOKAPI(PSTR HOOKFNC(GetCommandLineA)(), GetCommandLineA, wfsnsp);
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
//HOOKAPI(HRES HOOKFNC(SHGetFolderPathA)(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPSTR  path), SHGetFolderPathA, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetFolderPathAndSubDirA)(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCSTR  subDir, LPSTR  path), SHGetFolderPathAndSubDirA, wfsnsp);
#endif
//HOOKAPI(int  HOOKFNC(SHFileOperationW)(SHFILEOPSTRUCTW* fileOp), SHFileOperationW, wfsnsp);
//HOOKAPI(DPTR HOOKFNC(SHGetFileInfoW)(LPCWSTR path, DWORD attrs, SHFILEINFOW* sfi, UINT sizefi, UINT flags), SHGetFileInfoW, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetFolderLocation)(HWND hWnd, int folder, HANDLE hToken, DWORD resv, LPITEMIDLIST* pPIDL), SHGetFolderLocation, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetFolderPathW)(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPWSTR path), SHGetFolderPathW, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetFolderPathAndSubDirW)(HWND hWnd, int folder, HANDLE hToken, DWORD flags, LPCWSTR subDir, LPWSTR path), SHGetFolderPathAndSubDirW, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetDataFromIDListW)(LPSHELLFOLDER pSF, LPCITEMIDLIST pIDL, int format, PVOID buffer, int size), SHGetDataFromIDListW, wfsnsp);
//HOOKAPI(BOOL HOOKFNC(SHGetPathFromIDListW)(const ITEMIDLIST* pIDL, LPWSTR path), SHGetPathFromIDListW, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetSpecialFolderLocation)(HWND hWnd, int folder, LPITEMIDLIST* pPIDL), SHGetSpecialFolderLocation, wfsnsp);
//HOOKAPI(HRES HOOKFNC(SHGetSpecialFolderPathW)(HWND hWnd, LPWSTR path, int folder, BOOL create), SHGetSpecialFolderPathW, wfsnsp);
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
HOOKAPI(PWSTR HOOKFNC(GetCommandLineW)(), GetCommandLineW, wfsnsp);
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

#ifdef _USENTDLL
HOOKAPI(BOOL HOOKFNC(CloseHandle)(HANDLE hObject), CloseHandle, wfsnsp);
#endif

// ----------------------------------------------------------------------------
bool IgnorePath  (LPCSTR  fulpath);
bool IgnorePath  (LPCWSTR fulpath);
bool RedirectPath(LPCSTR  func,    LPCSTR  pathIn,  LPSTR  pathOut, bool&  ignore, bool  find,   int  action);
bool RedirectPath(LPCSTR  func,    LPCWSTR pathIn,  LPWSTR pathOut, bool&  ignore, bool  find,   int  action);
bool RedirectPath(LPCSTR  func,    LPCSTR  pathIn,  LPSTR  pathOut, LPSTR  dirOut, bool& ignore, bool find, int action);
bool RedirectPath(LPCSTR  func,    LPCWSTR pathIn,  LPWSTR pathOut, LPWSTR dirOut, bool& ignore, bool find, int action);
bool UnChangePath(LPSTR   path,    bool    gmfnFix, DWORD  buflen,  DWORD& reqlen);
bool UnChangePath(LPWSTR  path,    bool    gmfnFix, DWORD  buflen,  DWORD& reqlen);
bool SkipWFSRedir(LPCSTR  fulpath, size_t  pathlen);
bool SkipWFSRedir(LPCWSTR fulpath, size_t  pathlen);
bool ValidatePath(LPCSTR  pathIn,  LPSTR   pathOut, bool   find,    bool   modify);
bool ValidatePath(LPCWSTR pathIn,  LPWSTR  pathOut, bool   find,    bool   modify);
bool ValidatePath(LPCSTR  pathIn,  LPSTR   pathOut, LPSTR  dirOut,  bool   find,   bool  modify);
bool ValidatePath(LPCWSTR pathIn,  LPWSTR  pathOut, LPWSTR dirOut,  bool   find,   bool  modify);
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
BOOL __stdcall hookReadDirectoryChangesW(HANDLE hDir, LPVOID pBuffer, DWORD bufLen, BOOL watchTree, DWORD filter, LPDWORD pBytesRet, LPOVERLAPPED pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE pCompletionRoutine);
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
PSTR __stdcall hookGetCommandLineA();
PWSTR __stdcall hookGetCommandLineW();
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

BOOL __stdcall hookCloseHandle(HANDLE hObject);

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
PVOID hookFuncWFS[] =
{
	(PVOID)hookShellExecuteA,                  (PVOID)hookShellExecuteW,
	(PVOID)hookShellExecuteExA,                (PVOID)hookShellExecuteExW,
//	(PVOID)hookSHFileOperationA,               (PVOID)hookSHFileOperationW,
//	(PVOID)hookSHGetFileInfoA,                 (PVOID)hookSHGetFileInfoW,
//	(PVOID)hookSHGetFolderLocation,
//	(PVOID)hookSHGetFolderPathA,               (PVOID)hookSHGetFolderPathW,
//	(PVOID)hookSHGetFolderPathAndSubDirA,      (PVOID)hookSHGetFolderPathAndSubDirW,
//	(PVOID)hookSHGetDataFromIDListA,           (PVOID)hookSHGetDataFromIDListW,
//	(PVOID)hookSHGetPathFromIDListA,           (PVOID)hookSHGetPathFromIDListW,
//	(PVOID)hookSHGetSpecialFolderLocation,
//	(PVOID)hookSHGetSpecialFolderPathA,        (PVOID)hookSHGetSpecialFolderPathW,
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
//	(PVOID*)&apifSHGetFileInfoA,                 (PVOID*)&apifSHGetFileInfoW,
//	(PVOID*)&apifSHGetFolderLocation,
//	(PVOID*)&apifSHGetFolderPathA,               (PVOID*)&apifSHGetFolderPathW,
//	(PVOID*)&apifSHGetFolderPathAndSubDirA,      (PVOID*)&apifSHGetFolderPathAndSubDirW,
//	(PVOID*)&apifSHGetDataFromIDListA,           (PVOID*)&apifSHGetDataFromIDListW,
//	(PVOID*)&apifSHGetPathFromIDListA,           (PVOID*)&apifSHGetPathFromIDListW,
//	(PVOID*)&apifSHGetSpecialFolderLocation,
//	(PVOID*)&apifSHGetSpecialFolderPathA,        (PVOID*)&apifSHGetSpecialFolderPathW,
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
	wcscpy(gwfsprf1W, CharToWChar(gwfsprf1A).c_str());
	wcscpy(gwfsprf2W, CharToWChar(gwfsprf2A).c_str());
	wcscpy(gportwfsW, CharToWChar(gportwfsA).c_str());
	#endif
	#if PIPEVERS == PIPEVERS5
	wcscpy(gwfsprf1W, gPipeData.wfsIni);
	wcscpy(gwfsprf2W, gPipeData.wfsIni);
	wcscpy(gportwfsW, gPipeData.wfsDat);
	strcpy(gwfsprf1A, WCharToChar(gwfsprf1W).c_str());
	strcpy(gwfsprf2A, WCharToChar(gwfsprf2W).c_str());
	strcpy(gportwfsA, WCharToChar(gportwfsW).c_str());
	#endif
	#if PIPEVERS == PIPEVERS2
	strcpy(gwfsprf1A, gPipeData.paths+gPipeData.wfsIni);
	strcpy(gwfsprf2A, gPipeData.paths+gPipeData.wfsIni);
	strcpy(gportwfsA, gPipeData.paths+gPipeData.wfsDat);
	wcscpy(gwfsprf1W, CharToWChar(gwfsprf1A).c_str());
	wcscpy(gwfsprf2W, CharToWChar(gwfsprf2A).c_str());
	wcscpy(gportwfsW, CharToWChar(gportwfsA).c_str());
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
	wcscpy(gwfsprf1W, CharToWChar(gwfsprf1A).c_str());
	wcscpy(gwfsprf2W, CharToWChar(gwfsprf2A).c_str());
	wcscpy(gportwfsW, CharToWChar(gportwfsA).c_str());
	#endif
	#if PIPEVERS == PIPEVERS5
	wcscpy(gwfsprf1W, gPipeData.wfsIni);
	wcscpy(gwfsprf2W, gPipeData.wfsIni);
	wcscpy(gportwfsW, gPipeData.wfsDat);
	strcpy(gwfsprf1A, WCharToChar(gwfsprf1W).c_str());
	strcpy(gwfsprf2A, WCharToChar(gwfsprf2W).c_str());
	strcpy(gportwfsA, WCharToChar(gportwfsW).c_str());
	#endif
	#if PIPEVERS == PIPEVERS2
	strcpy(gwfsprf1A, gPipeData.paths+gPipeData.wfsIni);
	strcpy(gwfsprf2A, gPipeData.paths+gPipeData.wfsIni);
	strcpy(gportwfsA, gPipeData.paths+gPipeData.wfsDat);
	wcscpy(gwfsprf1W, CharToWChar(gwfsprf1A).c_str());
	wcscpy(gwfsprf2W, CharToWChar(gwfsprf2A).c_str());
	wcscpy(gportwfsW, CharToWChar(gportwfsA).c_str());
	#endif

	#ifdef _LOGBUILD
	SetPrfA(skipIni, L"Filesystem", false, gregprf2W, gPipeData.redirWFS, gwfsprf1W, gwfsprf2W, gportwfsW, gWFSExcludesA, gWFSIncludesA, gWFSIgnoresA, gproflogW);
	#else
	SetPrfA(skipIni, L"Filesystem", false, gregprf2W, gPipeData.redirWFS, gwfsprf1W, gwfsprf2W, gportwfsW, gWFSExcludesA, gWFSIncludesA, gWFSIgnoresA);
	#endif

	InitMakeListW(gWFSExcludesA, gWFSExcludesW);
	InitMakeListW(gWFSIncludesA, gWFSIncludesW);
	InitMakeListW(gWFSIgnoresA,  gWFSIgnoresW);

	SetWFSA();

	InitMakeListA(gWFSExcludesW, gWFSExcludesA);
	InitMakeListA(gWFSIncludesW, gWFSIncludesA);
	InitMakeListA(gWFSIgnoresW,  gWFSIgnoresA);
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
#ifdef BASICLOG
void   InitLogSpecials(castring& ttl, astrings& log);
#endif

// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, astrings& log, bool skipIni)
{
#ifdef BASICLOG
	CHAR msg[1024], *yes = "yes", *no = "no";

	log.push_back("-- File system");
	_snprintf(msg,  SIZEOF(msg), "   Use:               %s",   pipedata.redirWFS  ? yes : no);
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   Exclude app dir:   %s",   pipedata.excAppDir ? yes : no);
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   Browse w/real wfs: %s",   pipedata.wfsMerge  ? yes : no);
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   PipeData ini:      %s",   pipedata.wfsIni);
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   PipeData dir:      %s",   pipedata.wfsDat);
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   Override ini1:     %s%s", gwfsprf1A, skipIni ? " <in shared memory>" : "");
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   Override ini2:     %s%s", gwfsprf2A, skipIni ? " <in shared memory>" : "");
	log.push_back(msg);
	_snprintf(msg,  SIZEOF(msg), "   Override dir:      %s",   gportwfsA);
	log.push_back(msg);
#endif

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

#ifdef BASICLOG
	prt::InitLog(incttl+": ", incmsg, gWFSIncludesA, incall, incsome, log);
	prt::InitLog(excttl+": ", excmsg, gWFSExcludesA, excall, excsome, log);
	prt::InitLog(ignttl+": ", "",     gWFSIgnoresA,  false,  ignsome, log);
#endif

#ifdef BASICLOG
	InitLogSpecials("Dirs to redir: ", log);
#endif

#ifdef BASICLOG
	log.push_back("\r\n");
#endif
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
#ifdef BASICLOG
void   InitLogSpecials(cwstring& ttl, wstrings& log);
#endif

// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, wstrings& log, bool skipIni)
{
#ifdef BASICLOG
	WCHAR   msg[1024];
	LPCWSTR yes = L"yes", no = L"no";

	log.push_back(L"-- File system");
	_snwprintf(msg, SIZEOF(msg), L"   Use:               %s",   pipedata.redirWFS  ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Exclude app dir:   %s",   pipedata.excAppDir ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Browse w/real wfs: %s",   pipedata.wfsMerge  ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   PipeData ini:      %s",   pipedata.wfsIni);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   PipeData dir:      %s",   pipedata.wfsDat);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Override ini1:     %s%s", gwfsprf1W, skipIni ? L" <in shared memory>" : L"");
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Override ini2:     %s%s", gwfsprf2W, skipIni ? L" <in shared memory>" : L"");
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Override dir:      %s",   gportwfsW);
	log.push_back(msg);
#endif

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

#ifdef BASICLOG
	prt::InitLog(incttl+L": ", incmsg, gWFSIncludesW, incall, incsome, log);
	prt::InitLog(excttl+L": ", excmsg, gWFSExcludesW, excall, excsome, log);
	prt::InitLog(ignttl+L": ", L"",    gWFSIgnoresW,  false,  ignsome, log);
#endif

#ifdef BASICLOG
	InitLogSpecials(L"Dirs to redir: ", log);
#endif

#ifdef BASICLOG
	log.push_back(L"\r\n");
#endif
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
//	SHLHKMD(SHGetFileInfoA, NULL, true, init);
//	SHLHKMD(SHGetDataFromIDListA, NULL, true, init);
//	SHLHKMD(SHGetPathFromIDListA, NULL, true, init);
//	SHLHKMD(SHGetSpecialFolderPathA, NULL, true, init);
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
	KERHKMD(GetCommandLineA, NULL, true, init);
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
//	SHLHKMD(SHGetSpecialFolderLocation, NULL, true, init);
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
//	SHLHKMD(SHGetFolderPathA, NULL, true, init);
//	SHLHKMD(SHGetFolderPathAndSubDirA, NULL, true, init);
#endif
//	SHLHKMD(SHFileOperationW, NULL, true, init);
//	SHLHKMD(SHGetFileInfoW, NULL, true, init);
//	SHLHKMD(SHGetFolderLocation, NULL, true, init);
//	SHLHKMD(SHGetFolderPathW, NULL, true, init);
//	SHLHKMD(SHGetFolderPathAndSubDirW, NULL, true, init);
//	SHLHKMD(SHGetDataFromIDListW, NULL, true, init);
//	SHLHKMD(SHGetPathFromIDListW, NULL, true, init);
//	SHLHKMD(SHGetSpecialFolderPathW, NULL, true, init);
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
	KERHKMD(GetCommandLineW, NULL, true, init);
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
	KERHKMD(CloseHandle, NULL, true, init);
//	NTDHKMD(NtClose, NULL, true, init);
	NTDHKMD(NtQueryAttributesFile, NULL, true, init);
	NTDHKMD(NtQueryFullAttributesFile, NULL, true, init);
	NTDHKMD(NtOpenFile, NULL, true, init);
	NTDHKMD(NtCreateFile, NULL, true, init);
	NTDHKMD(NtDeleteFile, NULL, true, init);
	NTDHKMD(NtQueryDirectoryFile, NULL, true, init);
	NTDHKMD(NtOpenDirectoryObject, NULL, true, init);
	NTDHKMD(NtCreateDirectoryObject, NULL, true, init);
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
//	ENDHOOK(SHGetFileInfoA);
//	ENDHOOK(SHGetDataFromIDListA);
//	ENDHOOK(SHGetPathFromIDListA);
//	ENDHOOK(SHGetSpecialFolderPathA);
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
	ENDHOOK(GetCommandLineA);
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
//	ENDHOOK(SHGetSpecialFolderLocation);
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
//	ENDHOOK(SHGetFolderPathA);
//	ENDHOOK(SHGetFolderPathAndSubDirA);
#endif
//	ENDHOOK(SHFileOperationW);
//	ENDHOOK(SHGetFileInfoW);
//	ENDHOOK(SHGetFolderLocation);
//	ENDHOOK(SHGetFolderPathW);
//	ENDHOOK(SHGetFolderPathAndSubDirW);
//	ENDHOOK(SHGetDataFromIDListW);
//	ENDHOOK(SHGetPathFromIDListW);
//	ENDHOOK(SHGetSpecialFolderPathW);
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
	ENDHOOK(GetCommandLineW);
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
	ENDHOOK(CloseHandle);
//	ENDHOOK(NtClose);
	ENDHOOK(NtQueryAttributesFile);
	ENDHOOK(NtQueryFullAttributesFile);
	ENDHOOK(NtOpenFile);
	ENDHOOK(NtCreateFile);
	ENDHOOK(NtDeleteFile);
	ENDHOOK(NtQueryDirectoryFile);
	ENDHOOK(NtOpenDirectoryObject);
	ENDHOOK(NtCreateDirectoryObject);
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
	utl::CritSect lock;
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
	CHAR  fpath[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
	DWORD len = SIZEOF(findFileData->cFileName);
	DWORD req = len;

	_snprintf   (fpath, SIZEOF(fpath), "%s%s%s", drv, dir, findFileData->cFileName);
	UnChangePath(fpath, false,      len,  req);
	_splitpath  (fpath, NULL, NULL, fnm,  ext);
	_snprintf   (findFileData->cFileName, SIZEOF(findFileData->cFileName), "%s%s", fnm, ext);
	LOGWFS("FindFilePrepList: added portable to list", findFileData->cFileName, true);
	ffds.append(*findFileData);
}

// ----------------------------------------------------------------------------
void FindFilePrepAppend(WIN32_FIND_DATAW* findFileData, findFiles& ffds, LPCWSTR drv, LPCWSTR dir)
{
	WCHAR fpath[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
	DWORD len = SIZEOF(findFileData->cFileName);
	DWORD req = len;

	_snwprintf  (fpath, SIZEOF(fpath), L"%s%s%s", drv, dir, findFileData->cFileName);
	UnChangePath(fpath, false,      len,  req);
	_wsplitpath (fpath, NULL, NULL, fnm,  ext);
	_snwprintf  (findFileData->cFileName, SIZEOF(findFileData->cFileName), L"%s%s", fnm, ext);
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

				CHAR       drv[MAXPATH], dir[MAXPATH];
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

				WCHAR       drv[MAXPATH], dir[MAXPATH];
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

#ifdef _USENTDLL
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class queryDirEntry
{
public:
	queryDirEntry() {}
	queryDirEntry(cwstring& _entry) { entry = _entry; }

	bool operator==(const queryDirEntry& p) const
	{
		return str::wstringEqual(entry, p.entry);
	}

	bool operator< (const queryDirEntry& p) const
	{
		return str::wstringLess(entry, p.entry);
	}

private:
	wstring entry;
};

// ----------------------------------------------------------------------------
class queryDirEntries : public std::set<queryDirEntry>
{
public:
	bool Add(cwstring& entry)
	{
		queryDirEntry qde(entry);
		return insert(qde).second; // true if added, false if already existed
	}
};

// ----------------------------------------------------------------------------
class queryDir
{
public:
	HANDLE          phandle; // the handle to the portable dir
	HANDLE          shandle; // the handle to the portable dir's equivalent system dir
	wstring         spath;   // the system dir path to be queried after the portable dir
	bool            port;    // currently querying the portable dir
	queryDirEntries entries; // current list of returned merged dir entries

	bool AddEntry(cwstring& entry)
	{
		return entries.Add(entry);
	}

	bool operator==(const queryDir& p) const
	{
		return phandle == p.phandle;
	}

	bool operator< (const queryDir& p) const
	{
		return phandle <  p.phandle;
	}
};

// ----------------------------------------------------------------------------
class queryDirs : public std::list<queryDir>
{
public:
	void Add(HANDLE _phandle, HANDLE _shandle, LPCWSTR _spath)
	{
		Lock();

		if( Find(_phandle) == end() )
		{
			queryDir qf;
			qf.phandle = _phandle;
			qf.shandle = _shandle;
			qf.spath   = _spath;
			qf.port    =  true;
			push_back(qf);
		}

		Unlock();
	}

	bool Delete(HANDLE _phandle)
	{
		bool deleted = false;

		Lock();

		iterator it = Find(_phandle);

		if( it != end() )
		{
			erase(it);
			deleted = true;
		}

		Unlock();

		return deleted;
	}

	bool Delete(HANDLE _phandle, wstring& path)
	{
		bool deleted = false;

		Lock();

		iterator it = Find(_phandle);

		if( it != end() )
		{
			if( it->shandle )
			{
				ByPassWFSBeg();
				CloseHandle(it->shandle);
				ByPassWFSEnd();
			}

			path = it->spath;
			erase(it);
			deleted = true;
		}

		Unlock();

		return deleted;
	}

	iterator Find(HANDLE _phandle)
	{
		Lock();

		queryDir qf;
		qf.phandle   = _phandle;
		iterator ret = std::find(begin(), end(), qf);

		Unlock();

		return ret;
	}

private:
#ifdef USELOCK
	inline void Lock  () { lock.Lock();   }
	inline void Unlock() { lock.Unlock(); }

	utl::CritSect lock;
#else
	inline void Lock  () {};
	inline void Unlock() {};
#endif
};

typedef queryDirs::iterator        queryDirsIt;
typedef queryDirs::const_iterator cqueryDirsIt;

queryDirs gQueryDirs;

#endif // _USENTDLL

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifndef _USENTDLL2
#ifdef   REDIRPRF
#ifdef  _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LPCSTR GetProfilePath(LPCSTR iniFile, LPSTR path)
{
	CHAR drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];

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
	WCHAR drv[MAXPATH], dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];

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
		CHAR   dirpath[MAXPATH];
		LPCSTR opath = path = GetProfilePath(iniFile, iniPath);
		redir = ValidatePath(path, newpath, dirpath, false, write);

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
				CreateDirHierarchy(dirpath, NULL); // redirected directory doesn't exist - do its ancestors exist?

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
		WCHAR   dirpath[MAXPATH];
		LPCWSTR opath = path = GetProfilePath(iniFile, iniPath);
		redir = ValidatePath(path, newpath, dirpath, false, write);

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
				CreateDirHierarchy(dirpath, NULL); // redirected directory doesn't exist - do its ancestors exist?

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
#endif // REDIRPRF
#endif // _USENTDLL2

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "portaWFSHook.cpp"
#include "portaWFSHookNt.cpp"

#include <lmcons.h> // for UNLEN

#define HASHOCHECK 65535 // special folder # for a hash only compare
#define UNKNCHANGE 65534 // special folder # for user-added "unknown" special folders
#define PROFCHANGE 65533 // special folder # for user-added profiles special folder paths
#define UPRFCHANGE 65532 // special folder # for user-added userprofile special folder paths

//moved these to main.cpp
//#undef  USENEWSFSEARCH1  // new algo using binary search to find the best match special folder
//#define USENEWSFSEARCH2  // new algo using std::map list to find the best match special folder
//#define USENEWINCMATCH   // new algo for exclude/include matching to only re-include subpaths of excluded

#ifdef USENEWSFSEARCH2

struct sysFolderK
{
	UINT    hash; // hash of case independent path
	size_t  fold; // the special folder number (could be one of the above #defines)

	bool operator ==(const sysFolderK& p) const
	{
//		return hash == p.hash;
		if( p.fold  == HASHOCHECK ) return hash == p.hash;
		if( hash    != p.hash     ) return false;
		return fold == p.fold;
	}

	bool operator  <(const sysFolderK& p) const
	{
//		return hash <  p.hash;
		if( p.fold  == HASHOCHECK ) return hash < p.hash;
		if( hash    != p.hash     ) return hash < p.hash;
		return fold <  p.fold;
	}
};

struct sysFolderD
{
//	size_t  fold; // the special folder number (could be one of the above #defines)
	size_t  plen; // the length of the special folder path string
	byte    flgs; // short form and/or long form path indicators
	wstring path; // the special folder path (long or short)
	wstring rpth; //

	enum { Unknown=0, LongForm=1, ShortForm=2 };
};

class sysFolders : public std::map<sysFolderK, sysFolderD>
{
public:
	void init() {}
	void sort() {}
};

typedef sysFolders::iterator         sysFolderIt;
typedef sysFolders::value_type       sysFolderVT;
typedef std::pair<sysFolderIt, bool> sysFolderP;

#else // USENEWSFSEARCH2

struct sysFolder
{
	size_t  number;    // the special folder number (could be one of the above #defines)
	size_t  longLen;   // the length of the long  path string
	size_t  shrtLen;   // the length of the short path string
#ifdef _JPEANSI
	astring relaPath;  //
#else
	wstring relaPath;  //
#endif
	astring longPathA; //
	astring shrtPathA; //
	wstring longPathW; //
	wstring shrtPathW; //

#ifdef USENEWSFSEARCH1
	int cmpLongPathA(const sysFolder& p) const
	{
		return _stricmp(longPathA.c_str(), p.longPathA.c_str());
	}

	int cmpLongPathW(const sysFolder& p) const
	{
		return _wcsicmp(longPathW.c_str(), p.longPathW.c_str());
	}

	int cmpShrtPathA(const sysFolder& p) const
	{
		return _stricmp(shrtPathA.c_str(), p.shrtPathA.c_str());
	}

	int cmpShrtPathW(const sysFolder& p) const
	{
		return _wcsicmp(shrtPathW.c_str(), p.shrtPathW.c_str());
	}

	int cmpnLongPathA(const sysFolder& p) const
	{
		return _strnicmp(longPathA.c_str(), p.longPathA.c_str(), longLen);
	}

	int cmpnLongPathW(const sysFolder& p) const
	{
		return _wcsnicmp(longPathW.c_str(), p.longPathW.c_str(), longLen);
	}

	int cmpnShrtPathA(const sysFolder& p) const
	{
		return _strnicmp(shrtPathA.c_str(), p.shrtPathA.c_str(), shrtLen);
	}

	int cmpnShrtPathW(const sysFolder& p) const
	{
		return _wcsnicmp(shrtPathW.c_str(), p.shrtPathW.c_str(), shrtLen);
	}

	bool eqLongPathA(const sysFolder& p) const
	{
		if( p.longLen < longLen )           return false;
		if( cmpnLongPathA(p) != 0 )         return false;
		if( p.longLen == longLen )          return true;
		if( p.longPathA[longLen] == '\\'  ) return true;
		return false;
	}

	bool eqLongPathW(const sysFolder& p) const
	{
		if( p.longLen < longLen )            return false;
		if( cmpnLongPathW(p) != 0 )          return false;
		if( p.longLen == longLen )           return true;
		if( p.longPathW[longLen] == L'\\'  ) return true;
		return false;
	}

	bool eqShrtPathA(const sysFolder& p) const
	{
		if( p.shrtLen < shrtLen )           return false;
		if( cmpnShrtPathA(p) != 0 )         return false;
		if( p.shrtLen == shrtLen )          return true;
		if( p.shrtPathA[shrtLen] == '\\'  ) return true;
		return false;
	}

	bool eqShrtPathW(const sysFolder& p) const
	{
		if( p.shrtLen < shrtLen )            return false;
		if( cmpnShrtPathW(p) != 0 )          return false;
		if( p.shrtLen == shrtLen )           return true;
		if( p.shrtPathW[shrtLen] == L'\\'  ) return true;
		return false;
	}

	static bool ltLongPathA(const sysFolder& sf, const sysFolder& path)
	{
		if( path.longLen >= sf.longLen )
			return sf.cmpnLongPathA(path) < 0;
		return sf.cmpLongPathA(path) < 0;
	}

	static bool ltLongPathW(const sysFolder& sf, const sysFolder& path)
	{
		if( path.longLen >= sf.longLen )
			return sf.cmpnLongPathW(path) < 0;
		return sf.cmpLongPathW(path) < 0;
	}

	static bool ltShrtPathA(const sysFolder& sf, const sysFolder& path)
	{
		if( path.shrtLen >= sf.shrtLen )
			return sf.cmpnShrtPathA(path) < 0;
		return sf.cmpShrtPathA(path) < 0;
	}

	static bool ltShrtPathW(const sysFolder& sf, const sysFolder& path)
	{
		if( path.shrtLen >= sf.shrtLen )
			return sf.cmpnShrtPathW(path) < 0;
		return sf.cmpShrtPathW(path) < 0;
	}

	static bool initSort(const sysFolder& s1, const sysFolder& s2)
	{
		#ifdef _JPEANSI
		int c =  s1.cmpLongPathA(s2);
		#else
		int c =  s1.cmpLongPathW(s2);
		#endif
		if( c == 0 )
			c = (int)s2.number - (int)s1.number;

		return c < 0; // ascending sort
	}

#else // USENEWSFSEARCH1

	static bool initSort(const sysFolder& s1, const sysFolder& s2)
	{
		#ifdef _JPEANSI
		int c = _stricmp(s1.longPathA.c_str(), s2.longPathA.c_str());
		#else
		int c = _wcsicmp(s1.longPathW.c_str(), s2.longPathW.c_str());
		#endif
		if( c == 0 )
			c = (int)s1.number - (int)s2.number;

		return c > 0; // descending sort
	}

#endif // USENEWSFSEARCH1
};

class sysFolders : public std::vector<sysFolder>
{
public:
	void init() { reserve(256); }
	void sort() { std::sort(begin(), end(), sysFolder::initSort); }
};

#endif // USENEWSFSEARCH2

typedef sysFolders::iterator        sysFolderIt;
typedef sysFolders::const_iterator csysFolderIt;

#ifdef _JPEANSI
astringsA  grelPathsLA, grelPathsSA;
#else
wstringsA  grelPathsLW, grelPathsSW;
#endif

sysFolders gsysFolders;

struct sysFolderMap
{
	int sysNumber;
	int mapNumber;
};

class sysFoldersMap : public std::vector<sysFolderMap>
{
public:
	int getMapFolder(int sysFolder)
	{
		for( iterator it = begin(); it != end(); ++it )
		{
			if( it->sysNumber == sysFolder )
				return it->mapNumber;
		}

		return sysFolder;
	}

	int getSysFolder(int mapFolder)
	{
		for( iterator it = begin(); it != end(); ++it )
		{
			if( it->mapNumber == mapFolder )
				return it->sysNumber;
		}

		return mapFolder;
	}

	void addMapping(astringsA& keys, astringsA& vals, const sysFolder& fold)
	{
#ifdef _LOGWFS
		CHAR    nbr[64];
		LOGWFS("sysFoldersMap::addMapping: Entry", fold.relaPath.c_str(), false);
		LOGWFS("folder #", _itoa((int)fold.number, nbr, 10), true);
#endif
		for( size_t m = 0; m < keys.size(); m++ )
		{
#ifdef _JPEANSI
			if( fold.relaPath == keys[m] )
#else
			if( fold.relaPath == CharToWChar(keys[m]) )
#endif
			{
				LOGWFS("Match found key", keys[m].c_str(), true);
				LOGWFS("Match found val", vals[m].c_str(), true);

				sysFolderMap  map;
				map.sysNumber = (int)fold.number;
				map.mapNumber = atoi(vals[m].c_str());
				push_back(map);
			}
		}

		LOGWFS("sysFoldersMap::addMapping: Exit", (LPCSTR)NULL, false);
	}
};

sysFoldersMap gsysFoldersMap;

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
/*
CHAR   gshrtwfsA[MAXPATH] =  "";
WCHAR  gshrtwfsW[MAXPATH] = L"";
size_t gportwfsl          = 0;
size_t gshrtwfsl          = 0;*/
CHAR   gshrtwfsA[MAXPATH];
WCHAR  gshrtwfsW[MAXPATH];
size_t gportwfsl = 0;
size_t gshrtwfsl = 0;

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

#ifdef USENEWSFSEARCH2
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void BuildSpecialsList(sysFolders& folders)
{
	if( folders.size() ) return;

	BEGINTFS();
	ByPassWFSBeg();

	folders.init();

	HMODULE hShell = LoadLibraryA("shell32.dll");

	typedef HRES (__stdcall *tdSHGSFPA)(HWND hWnd, LPSTR  path, int folder, BOOL create);
	typedef HRES (__stdcall *tdSHGSFPW)(HWND hWnd, LPWSTR path, int folder, BOOL create);

	tdSHGSFPA pSHGetSpecialFolderPathA = hShell ? (tdSHGSFPA)GetProcAddress(hShell, "SHGetSpecialFolderPathA") : NULL;
	tdSHGSFPW pSHGetSpecialFolderPathW = hShell ? (tdSHGSFPW)GetProcAddress(hShell, "SHGetSpecialFolderPathW") : NULL;

	if( pSHGetSpecialFolderPathA || pSHGetSpecialFolderPathW )
	{
		LOGWFS("BuildSpecialsList: Building special folders list", (LPCSTR)NULL, true);

		sysFolderK fk;
		sysFolderD fd;
		sysFolderP lp, sp;
		CHAR       shlpathA[MAXPATH], shortieA[MAXPATH];
		WCHAR      shlpathW[MAXPATH], shortieW[MAXPATH];

		for( int f = 0; f < 256; f++ )
		{
			*shlpathA =  '\0';
			*shortieA =  '\0';
			*shlpathW = L'\0';
			*shortieW = L'\0';

			if( pSHGetSpecialFolderPathW )
				pSHGetSpecialFolderPathW(NULL, shlpathW, f, FALSE);
			else
				pSHGetSpecialFolderPathA(NULL, shlpathA, f, FALSE);

			if( *shlpathW || *shlpathA )
			{
//				fd.fold = f;
				fd.path = *shlpathW ? shlpathW : CharToWChar(shlpathA);
				fd.plen = fd.path.size();
				fd.flgs = sysFolderD::LongForm;
				fk.hash = str::tcshash(fd.path.c_str());
				fk.fold = f;

				if( (lp = folders.insert(sysFolderVT(fk, fd))).second )
				{
					if( *shlpathW )
						ntGetShortPathNameW(shlpathW, shortieW, SIZEOF(shortieW));
					else
						  GetShortPathNameA(shlpathA, shortieA, SIZEOF(shortieA));

					if( *shortieW || *shortieA )
					{
						fd.path  = *shortieW ? shortieW : CharToWChar(shortieA);
						fd.plen  = fd.path.size();
						fd.flgs  = sysFolderD::ShortForm;
						fk.hash  = str::tcshash(fd.path.c_str());

						if( !(sp = folders.insert(sysFolderVT(fk, fd))).second )
							  sp.first->second.flgs |= fd.flgs;
					}
				}
			}
		}
	}

	if( hShell )
		FreeLibrary(hShell);

	ENDINTFS("*BuildSpecialsList");
	ByPassWFSEnd();
}

#else // USENEWSFSEARCH2

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void BuildSpecialsList(sysFolders& folders)
{
	if( folders.size() ) return;

	BEGINTFS();
	ByPassWFSBeg();

//	folders.reserve(256);
	folders.init();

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

//			ByPassWFSBeg();
			if( pSHGetSpecialFolderPathW )
				pSHGetSpecialFolderPathW(NULL, shlpathW, f, FALSE);
			else
				pSHGetSpecialFolderPathA(NULL, shlpathA, f, FALSE);
//			ByPassWFSEnd();

			if( *shlpathA || *shlpathW )
			{
				if( *shlpathW )
				{
//					ByPassWFSBeg();
					ntGetShortPathNameW(shlpathW, shortieW, SIZEOF(shortieW));
//					ByPassWFSEnd();

					folder.longPathW = shlpathW;
					folder.longPathA = WCharToChar(shlpathW);
//					folder.longPathA = WCharToChar(shlpathW, folder.longPathA);
					folder.shrtPathW = shortieW;
					folder.shrtPathA = WCharToChar(shortieW);
//					folder.shrtPathA = WCharToChar(shortieW, folder.shrtPathA);
				}
				else
				{
//					ByPassWFSBeg();
					GetShortPathNameA(shlpathA, shortieA, SIZEOF(shortieA));
//					ByPassWFSEnd();

					folder.longPathW = CharToWChar(shlpathA);
//					folder.longPathW = CharToWChar(shlpathA, folder.longPathW);
					folder.longPathA = shlpathA;
					folder.shrtPathW = CharToWChar(shortieA);
//					folder.shrtPathW = CharToWChar(shortieA, folder.shrtPathW);
					folder.shrtPathA = shortieA;
				}

				folder.number  =  f;
//				folder.longLen =  folder.longPathA.size();
//				folder.shrtLen =  folder.shrtPathA.size();
				folder.longLen =  folder.longPathW.size();
				folder.shrtLen =  folder.shrtPathW.size();
				folders.push_back(folder);
			}
		}
	}

	if( hShell )
		FreeLibrary(hShell);

	ENDINTFS("*BuildSpecialsList");
	ByPassWFSEnd();
}

#endif // USENEWSFSEARCH2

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

#ifdef USENEWSFSEARCH2
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void MakeFolderPathRel(csysFolderIt& it, LPCSTR pathIn, LPSTR pathOut, bool longUse)
{
	LPCWSTR relFolder = L"Unknown";
	size_t  relFldLen = 7;
//	size_t  folder    = it->second.fold;
	size_t  folder    = it->first.fold;
	size_t  count     = longUse ? grelPathsLW.size() : grelPathsSW.size();
	size_t  length    = longUse ? it->second.plen    : it->second.plen;

	if( folder != (size_t)-1 && folder < count )
	{
		relFolder = longUse ? grelPathsLW[folder].c_str() : grelPathsSW[folder].c_str();
		relFldLen = longUse ? grelPathsLW[folder].size () : grelPathsSW[folder].size ();
	}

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
//	size_t  folder    = it->second.fold;
	size_t  folder    = it->first.fold;
	size_t  count     = longUse ? grelPathsLW.size() : grelPathsSW.size();
	size_t  length    = longUse ? it->second.plen    : it->second.plen;

	if( folder != (size_t)-1 && folder < count )
	{
		relFolder = longUse ? grelPathsLW[folder].c_str() : grelPathsSW[folder].c_str();
		relFldLen = longUse ? grelPathsLW[folder].size () : grelPathsSW[folder].size ();
	}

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

#else // USENEWSFSEARCH2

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

#endif // USENEWSFSEARCH2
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
	CHAR       fpath[MAXPATH];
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
	size_t     last;
	WCHAR      fpath[MAXPATH];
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

#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RectifyFolderList(astringsA& ielist, sysFolders& folders, LPCSTR listType, bool isIncludes)
{
	size_t       fnd;
	astring      shrt,   rpath;
	bool         chngd,  profl, userp;
	CHAR         nbr[8], fpath[MAXPATH];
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
				_snprintf(nbr, SIZEOF(nbr), "%%%d%%", (int)f);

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
			// complications they introduce by redirecting too many subfolders that
			// shouldn't be redirected under normal conditions

//			if( !chngd && ielist == gWFSIncludesA )
			if( !chngd && isIncludes )
			{
				if( GetFullPathA(gwfsprf2A, lIt->c_str(), fpath) && *fpath )
				{
					size_t last = strlen(fpath) - 1;
					if( fpath[last] == '\\' ) fpath[last] = '\0';
					*lIt = fpath;
					shrt = MakeShortPath(fpath);
				}

				sysFolder f;
				f.number    = profl ? (userp ? UPRFCHANGE : PROFCHANGE) : UNKNCHANGE;
#ifdef _JPEANSI
				f.relaPath  = rpath;
#else
				f.relaPath  = CharToWChar(rpath);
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
		_snprintf(msg, SIZEOF(msg), "***** RectifyFolderList: File system %s list *****", listType);
		LOGWFS (msg, (LPCSTR)NULL, false);

		castringAIt lbIt = ielist.begin(), leIt = ielist.end(), lIt;

		for( lIt = lbIt; lIt != leIt; ++lIt )
			LOGWFS(lIt->c_str(), (LPCSTR)NULL, true);

		LOGWFS("********************************************************", (LPCSTR)NULL, false);
	}
	#endif
}

#else // _JPEANSI

#ifdef USENEWSFSEARCH2
// ----------------------------------------------------------------------------
void RectifyFolderList(wstringsA& ielist, sysFolders& folders, LPCSTR listType, bool isIncludes)
{
	size_t       fnd;
	sysFolderK   fk;
	sysFolderD   fd;
	wstring      shrt,   rpath;
	bool         chngd,  profl, userp;
	WCHAR        nbr[8], fpath[MAXPATH];
	wstringAIt   lbIt =  ielist.begin(),  leIt = ielist.end(),  lIt;
	csysFolderIt fbIt =  folders.begin(), feIt = folders.end(), fIt;

	for( lIt = lbIt; lIt != leIt; ++lIt )
	{
		if( wcsspn(lIt->c_str(), L"0123456789") == (size_t)lIt->size() )
		{
			size_t enbr = _wtoi(lIt->c_str());

			for( fIt = fbIt; fIt != feIt; ++fIt )
			{
//				if( enbr == fIt->second.fold )
				if( enbr == fIt->first.fold )
				{
					*lIt =  fIt->second.path;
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
				_snwprintf(nbr, SIZEOF(nbr), L"%%%d%%", (int)f);

				if( (fnd = lIt->find(nbr)) != astring::npos )
				{
					for( fIt = fbIt; fIt != feIt; ++fIt )
					{
//						if( fIt->second.fold == f )
						if( fIt->first.fold == f )
						{
							*lIt  = lIt->replace(fnd, wcslen(nbr), fIt->second.path);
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
			// complications they introduce by redirecting too many subfolders that
			// shouldn't be redirected under normal conditions

//			if( !chngd && ielist == gWFSIncludesW )
			if( !chngd && isIncludes )
			{
				if( GetFullPathW(gwfsprf2W, lIt->c_str(), fpath) && *fpath )
				{
					size_t last = wcslen(fpath) - 1;
					if( fpath[last] == L'\\' ) fpath[last] = L'\0';
					*lIt = fpath;
					shrt = MakeShortPath(fpath);
				}

//				fd.fold = profl ? (userp ? UPRFCHANGE : PROFCHANGE) : UNKNCHANGE;
				fd.rpth = rpath;
				fd.path = *lIt;
				fd.plen = fd.path.size();
				fd.flgs = sysFolderD::LongForm;
				fk.hash = str::tcshash(fd.path.c_str());
				fk.fold = profl ? (userp ? UPRFCHANGE : PROFCHANGE) : UNKNCHANGE;

				sysFolderP lp = folders.insert(sysFolderVT(fk, fd));

				if( lp.second )
				{
					fd.path = shrt.size() ? shrt : MakeShortPath(fd.path); // really need to get short path and if not found then make it
					fd.plen = fd.path.size();
					fd.flgs = sysFolderD::ShortForm;
					fk.hash = str::tcshash(fd.path.c_str());

					sysFolderP sp = folders.insert(sysFolderVT(fk, fd));

					if( !sp.second )
						 sp.first->second.flgs |= fd.flgs;
				}
			}
		}
	}

	#ifdef _LOGWFS
	{
		CHAR    msg[1024];
		_snprintf(msg, SIZEOF(msg), "***** RectifyFolderList: File system %s list *****", listType);
		LOGWFS (msg, (LPCSTR)NULL, false);

		cwstringAIt lbIt = ielist.begin(), leIt = ielist.end(), lIt;

		for( lIt = lbIt; lIt != leIt; ++lIt )
			LOGWFS(lIt->c_str(), (LPCWSTR)NULL, true);

		LOGWFS("********************************************************", (LPCSTR)NULL, false);
	}
	#endif
}

#else // USENEWSFSEARCH2

// ----------------------------------------------------------------------------
void RectifyFolderList(wstringsA& ielist, sysFolders& folders, LPCSTR listType, bool isIncludes)
{
	size_t       fnd;
	wstring      shrt,   rpath;
	bool         chngd,  profl, userp;
	WCHAR        nbr[8], fpath[MAXPATH];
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
				_snwprintf(nbr, SIZEOF(nbr), L"%%%d%%", (int)f);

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
			// complications they introduce by redirecting too many subfolders that
			// shouldn't be redirected under normal conditions

//			if( !chngd && ielist == gWFSIncludesW )
			if( !chngd && isIncludes )
			{
				if( GetFullPathW(gwfsprf2W, lIt->c_str(), fpath) && *fpath )
				{
					size_t last = wcslen(fpath) - 1;
					if( fpath[last] == L'\\' ) fpath[last] = L'\0';
					*lIt = fpath;
					shrt = MakeShortPath(fpath);
				}

				sysFolder f;
				f.number    = profl ? (userp ? UPRFCHANGE : PROFCHANGE) : UNKNCHANGE;
				f.relaPath  = rpath;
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
		_snprintf(msg, SIZEOF(msg), "***** RectifyFolderList: File system %s list *****", listType);
		LOGWFS (msg, (LPCSTR)NULL, false);

		cwstringAIt lbIt = ielist.begin(), leIt = ielist.end(), lIt;

		for( lIt = lbIt; lIt != leIt; ++lIt )
			LOGWFS(lIt->c_str(), (LPCWSTR)NULL, true);

		LOGWFS("********************************************************", (LPCSTR)NULL, false);
	}
	#endif
}

#endif // USENEWSFSEARCH2
#endif // _JPEANSI

#ifdef USENEWSFSEARCH2
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetWFSA()
{
	if( gportwfsW[0] &&
		gportwfsW[wcslen(gportwfsW)-1] != L'\\' )
		wcscat(gportwfsW, L"\\");

	SetPrfW(gportwfsW, gportwfsA);

	if( !gPipeData.redirWFS ) return;

	BEGINTFS();

	ShortPathInit();

	BuildSpecialsList(gsysFolders);

	RectifyFolderList(gWFSExcludesW, gsysFolders, "excludes", false);
	RectifyFolderList(gWFSIncludesW, gsysFolders, "includes", true);
	RectifyFolderList(gWFSIgnoresW,  gsysFolders, "ignores ", false);

	gsysFolders.sort();

	#ifdef _LOGWFS
	{
		WCHAR msg[MAXPATH*2];
		LOGWFS("*** Long Paths", (LPCSTR)NULL, false);

		for( csysFolderIt lit = gsysFolders.begin(); lit != gsysFolders.end(); ++lit )
		{
			if( lit->second.flgs & sysFolderD::LongForm )
			{
//				_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", lit->second.fold, lit->second.path.c_str());
				_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", lit->first.fold, lit->second.path.c_str());
				LOGWFS    (msg, (LPCWSTR)NULL, true);
			}
		}

		LOGWFS("*** Short Paths", (LPCSTR)NULL, false);

		for( csysFolderIt sit = gsysFolders.begin(); sit != gsysFolders.end(); ++sit )
		{
			if( sit->second.flgs & sysFolderD::ShortForm )
			{
//				_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", sit->second.fold, sit->second.path.c_str());
				_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", sit->first.fold, sit->second.path.c_str());
				LOGWFS    (msg, (LPCWSTR)NULL, true);
			}
		}

		LOGWFS("***",    (LPCSTR)NULL, false);
	}
	#endif

#ifdef USENEWSFMAPPING
	static LPCSTR relPaths[] =
	{
		"CDrive\\Users\\User\\Desktop",                           // 00  0
		"Internet",                                               // 01  1
		"CDrive\\Users\\User\\StartMenu\\Programs",               // 02  2
		"Computer\\Controls",                                     // 03  3
		"Computer\\Printers",                                     // 04  4
		"CDrive\\Users\\User\\Documents",                         // 05  5
		"CDrive\\Users\\User\\Favorites",                         // 06  6
		"CDrive\\Users\\User\\StartMenu\\Programs\\Startup",      // 07  7
		"CDrive\\Users\\User\\Recent",                            // 08  8
		"CDrive\\Users\\User\\SendTo",                            // 09  9
		"CDrive\\Users\\User\\Desktop\\RecycleBin",               // 0a 10
		"CDrive\\Users\\User\\StartMenu",                         // 0b 11
		"CDrive\\Users\\User\\Documents",                         // 0c 12
		"CDrive\\Users\\User\\Documents\\Music",                  // 0d 13
		"CDrive\\Users\\User\\Documents\\Video",                  // 0e 14
		"Unknown",                                                // 0f 15
		"CDrive\\Users\\User\\Desktop",                           // 10 16
		"Drives",                                                 // 11 17
		"Network",                                                // 12 18
		"CDrive\\Users\\User\\NetHood",                           // 13 19
		"CDrive\\Windows\\Fonts",                                 // 14 20
		"CDrive\\Users\\User\\Templates",                         // 15 21
		"CDrive\\Users\\Common\\StartMenu",                       // 16 22
		"CDrive\\Users\\Common\\StartMenu\\Programs",             // 17 23
		"CDrive\\Users\\Common\\StartMenu\\Programs\\Startup",    // 18 24
		"CDrive\\Users\\Common\\Desktop",                         // 19 25
		"CDrive\\Users\\User\\AppData",                           // 1a 26
		"CDrive\\Users\\User\\PrintHood",                         // 1b 27
		"CDrive\\Users\\User\\Local\\AppData",                    // 1c 28
		"CDrive\\Users\\Alt\\Startup",                            // 1d 29
		"CDrive\\Users\\Common\\Alt\\Startup",                    // 1e 30
		"CDrive\\Users\\Common\\Favorites",                       // 1f 31
		"CDrive\\Users\\User\\Local\\INetCache",                  // 20 32
		"CDrive\\Users\\User\\Cookies",                           // 21 33
		"CDrive\\Users\\User\\Local\\History",                    // 22 34
		"CDrive\\Users\\Common\\AppData",                         // 23 35
		"CDrive\\Windows",                                        // 24 36
		"CDrive\\Windows\\System",                                // 25 37
		"CDrive\\ProgramFiles",                                   // 26 38
		"CDrive\\Users\\User\\Documents\\Pictures",               // 27 39
		"CDrive\\Users\\User",                                    // 28 40
		"CDrive\\Windows\\System",                                // 29 41
		"CDrive\\ProgramFiles",                                   // 2a 42
		"CDrive\\ProgramFiles\\Common",                           // 2b 43
		"CDrive\\ProgramFiles\\Common",                           // 2c 44
		"CDrive\\Users\\Common\\Templates",                       // 2d 45
		"CDrive\\Users\\Common\\Documents",                       // 2e 46
		"CDrive\\Users\\Common\\StartMenu\\Programs\\AdminTools", // 2f 47
		"CDrive\\Users\\User\\StartMenu\\Programs\\AdminTools",   // 30 48
		"Connections",                                            // 31 49
		"Unknown",                                                // 32 50
		"Unknown",                                                // 33 51
		"Unknown",                                                // 34 52
		"CDrive\\Users\\Common\\Documents\\Music",                // 35 53
		"CDrive\\Users\\Common\\Documents\\Pictures",             // 36 54
		"CDrive\\Users\\Common\\Documents\\Video",                // 37 55
		"CDrive\\Windows\\Resources",                             // 38 56
		"CDrive\\Users\\User\\Local\\Resources",                  // 39 57
		"CDrive\\Users\\Common\\OEM",                             // 3a 58
		"CDrive\\Users\\User\\Local\\AppData\\CDBurnArea",        // 3b 59
		"Unknown",                                                // 3c 60
		"ComputersNearMe",                                        // 3d 61
		"CDrive\\Users"                                           // 3e 62
	};
#else // USENEWSFMAPPING
	static LPCSTR relPaths[] =
	{
		"User\\Desktop",                            // 00  0
		"Internet",                                 // 01  1
		"User\\StartMenu\\Programs",                // 02  2
		"Computer\\Controls",                       // 03  3
		"Computer\\Printers",                       // 04  4
		"User\\Documents",                          // 05  5
		"User\\Favorites",                          // 06  6
		"User\\StartMenu\\Programs\\Startup",       // 07  7
		"User\\Recent",                             // 08  8
		"User\\SendTo",                             // 09  9
		"Desktop\\RecycleBin",                      // 0a 10
		"User\\StartMenu",                          // 0b 11
		"User\\Documents",                          // 0c 12
		"User\\Documents\\Music",                   // 0d 13
		"User\\Documents\\Video",                   // 0e 14
		"Unknown",                                  // 0f 15
		"User\\Desktop",                            // 10 16
		"Drives",                                   // 11 17
		"Network",                                  // 12 18
		"User\\NetHood",                            // 13 19
		"Windows\\Fonts",                           // 14 20
		"User\\Templates",                          // 15 21
		"Common\\StartMenu",                        // 16 22
		"Common\\StartMenu\\Programs",              // 17 23
		"Common\\StartMenu\\Programs\\Startup",     // 18 24
		"Common\\Desktop",                          // 19 25
		"User\\AppData",                            // 1a 26
		"User\\PrintHood",                          // 1b 27
		"User\\Local\\AppData",                     // 1c 28
		"Alt\\Startup",                             // 1d 29
		"Common\\Alt\\Startup",                     // 1e 30
		"Common\\Favorites",                        // 1f 31
		"User\\Local\\INetCache",                   // 20 32
		"User\\Cookies",                            // 21 33
		"User\\Local\\History",                     // 22 34
		"Common\\AppData",                          // 23 35
		"Windows",                                  // 24 36
		"Windows\\System",                          // 25 37
		"ProgramFiles",                             // 26 38
		"User\\Documents\\Pictures",                // 27 39
		"User",                                     // 28 40
		"Windows\\System",                          // 29 41
		"ProgramFiles",                             // 2a 42
		"ProgramFiles\\Common",                     // 2b 43
		"ProgramFiles\\Common",                     // 2c 44
		"Common\\Templates",                        // 2d 45
		"Common\\Documents",                        // 2e 46
		"Common\\StartMenu\\Programs\\AdminTools",  // 2f 47
		"User\\StartMenu\\Programs\\AdminTools",    // 30 48
		"Connections",                              // 31 49
		"Unknown",                                  // 32 50
		"Unknown",                                  // 33 51
		"Unknown",                                  // 34 52
		"Common\\Documents\\Music",                 // 35 53
		"Common\\Documents\\Pictures",              // 36 54
		"Common\\Documents\\Video",                 // 37 55
		"Windows\\Resources",                       // 38 56
		"User\\Local\\Resources",                   // 39 57
		"Common\\OEM",                              // 3a 58
		"User\\Local\\AppData\\CDBurnArea",         // 3b 59
		"Unknown",                                  // 3c 60
		"ComputersNearMe",                          // 3d 61
		""                                          // 3e 62
	};
#endif // USENEWSFMAPPING

	size_t p, nrp = SIZEOF(relPaths);

	grelPathsLW.reserve(nrp);
	grelPathsSW.reserve(nrp);

	for( p = 0; p < nrp; p++ )
	{
		grelPathsLW.push_back(CharToWChar(relPaths[p]));
		grelPathsSW.push_back(MakeShortPath(CharToWChar(relPaths[p])));
	}

//	astringsA keys, vals;
	astringsA sfks, sfvs, smks, smvs;
	CHAR      edrv[MAXPATH], edir[MAXPATH], efnm[MAXPATH], adir[MAXPATH];
	astring::size_type npos = astring::npos;

//	GetIniSectVals("SpecialFolders", keys, vals);
	GetIniSectVals("SpecialFolders",    sfks, sfvs);
	GetIniSectVals("SpecialFoldersMap", smks, smvs);

	_splitpath(gaexePath, edrv, edir, efnm, NULL);
	_snprintf(adir, SIZEOF(adir), "%s%s", edrv, edir);
	adir[strlen(adir)-1] = '\0'; // get rid of trailing slash

	LOGWFS("* SetWFSA: Building portable special folders list", (LPCSTR)NULL, false);
	LOGWFS("*************************************************", (LPCSTR)NULL, false);

//	for( p = 0; p < keys.size(); p++ )
	for( p = 0; p < sfks.size(); p++ )
	{
//		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, keys[p]);
//		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, vals[p]);
		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, sfks[p]);
		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, sfvs[p]);
		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, smks[p]);

//		size_t f = atoi(keys[p].c_str());
		size_t f = atoi(sfks[p].c_str());

//		if( f < grelPathsLW.size() && wcsspn(CharToWChar(keys[p]).c_str(), L"0123456789") == (size_t)keys[p].size() )
		if( f < grelPathsLW.size() && wcsspn(CharToWChar(sfks[p]).c_str(), L"0123456789") == (size_t)sfks[p].size() )
		{
//			grelPathsLW[f] = CharToWChar(vals[p]);
//			grelPathsSW[f] = MakeShortPath(CharToWChar(vals[p]));
			grelPathsLW[f] = CharToWChar(sfvs[p]);
			grelPathsSW[f] = MakeShortPath(CharToWChar(sfvs[p]));

			#ifdef _LOGWFS
			{
				#ifdef _JPEANSI
				CHAR     msg[MAXPATH*2];
				_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", f, grelPathsLA[f].c_str());
				LOGWFS  (msg, (LPCSTR)NULL,  true);
				_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", f, grelPathsSA[f].c_str());
				LOGWFS  (msg, (LPCSTR)NULL,  true);
				#else
				WCHAR    msg[MAXPATH*2];
				_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", f, grelPathsLW[f].c_str());
				LOGWFS  (msg, (LPCWSTR)NULL, true);
				_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", f, grelPathsSW[f].c_str());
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

/*			for( sysFolderIt sit = gsysFolders.begin(); sit != gsysFolders.end(); ++sit )
			{
//				if( _wcsicmp(sit->second.rpth.c_str(), CharToWChar(keys[p]).c_str()) == 0 )
				if( _wcsicmp(sit->second.rpth.c_str(), CharToWChar(sfks[p]).c_str()) == 0 )
				{
					size_t s         = grelPathsLW.size();
//					sit->second.fold = s;
					sit->first.fold  = s;
//					grelPathsLW.push_back(CharToWChar(vals[p]));
//					grelPathsSW.push_back(MakeShortPath(CharToWChar(vals[p])));
					grelPathsLW.push_back(CharToWChar(sfvs[p]));
					grelPathsSW.push_back(MakeShortPath(CharToWChar(sfvs[p])));

					#ifdef _LOGWFS
					{
						fnd          = true;
						#ifdef _JPEANSI
						CHAR     msg[MAXPATH*2];
						_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", s, grelPathsLA[s].c_str());
						LOGWFS  (msg, (LPCSTR)NULL,  true);
						_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", s, grelPathsSA[s].c_str());
						LOGWFS  (msg, (LPCSTR)NULL,  true);
						#else
						WCHAR    msg[MAXPATH*2];
						_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", s, grelPathsLW[s].c_str());
						LOGWFS  (msg, (LPCWSTR)NULL, true);
						_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", s, grelPathsSW[s].c_str());
						LOGWFS  (msg, (LPCWSTR)NULL, true);
						#endif
					}
					#endif

					break;
				}
			}*/

			#ifdef _LOGWFS
			if( !fnd )
			{
				CHAR    msg[MAXPATH*2];
//				_snprintf(msg, SIZEOF(msg), "%5.5d: %s=%s", p, keys[p].c_str(), vals[p].c_str());
				_snprintf(msg, SIZEOF(msg), "%5.5d: %s=%s", p, sfks[p].c_str(), sfvs[p].c_str());
				LOGWFS (msg, (LPCSTR)NULL, true);
			}
			#endif
		}
	}

/*	for( sysFolderIt sit = gsysFolders.begin(); sit != gsysFolders.end(); ++sit )
	{
//		if( sit->second.fold == UPRFCHANGE || sit->second.fold == PROFCHANGE )
		if( sit->first.fold == UPRFCHANGE || sit->first.fold == PROFCHANGE )
		{
			for( sysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
			{
//				if( (sit->second.fold == UPRFCHANGE && fIt->second.fold == CSIDL_PROFILE) ||
//					(sit->second.fold == PROFCHANGE && fIt->second.fold == CSIDL_PROFILES) )
				if( (sit->first.fold == UPRFCHANGE && fIt->first.fold == CSIDL_PROFILE) ||
					(sit->first.fold == PROFCHANGE && fIt->first.fold == CSIDL_PROFILES) )
				{
					size_t  s        = grelPathsLW.size();
					wstring tmp      = sit->second.rpth;
//					sit->second.fold = s;
					sit->first.fold  = s;
//					sit->second.rpth = grelPathsLW[fIt->second.fold];
					sit->second.rpth = grelPathsLW[fIt->first.fold];
					if( tmp.size()   > fIt->second.path.size() )
						sit->second.rpth += tmp.substr(fIt->second.path.size());

					grelPathsLW.push_back(sit->second.rpth);
					grelPathsSW.push_back(MakeShortPath(sit->second.rpth));

					#ifdef _LOGWFS
					{
						#ifdef _JPEANSI
						CHAR     msg[MAXPATH*2];
						_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", s, grelPathsLA[s].c_str());
						LOGWFS  (msg, (LPCSTR)NULL,  true);
						_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", s, grelPathsSA[s].c_str());
						LOGWFS  (msg, (LPCSTR)NULL,  true);
						#else
						WCHAR    msg[MAXPATH*2];
						_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", s, grelPathsLW[s].c_str());
						LOGWFS  (msg, (LPCWSTR)NULL, true);
						_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", s, grelPathsSW[s].c_str());
						LOGWFS  (msg, (LPCWSTR)NULL, true);
						#endif
					}
					#endif

					break;
				}
			}
		}
	}*/

	LOGWFS("*************************************************", (LPCSTR)NULL, false);

	#ifdef _LOGWFS
	for( p = 0; p < grelPathsLW.size(); p++ )
	{
		WCHAR    msg[MAXPATH*2];
		_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s",  p, grelPathsLW[p].c_str());
		LOGWFS  (msg, (LPCWSTR)NULL, true);
		_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s",  p, grelPathsSW[p].c_str());
		LOGWFS  (msg, (LPCWSTR)NULL, true);
	}
	#endif

	LOGWFS("*************************************************", (LPCSTR)NULL, false);

	// Remove the user profile directory from blanket redirection since not doing so
	// will cause problems in general since it's the parent directory of so many
	// possible redirected special folder directories

	std::list<sysFolderIt> its;
	sysFolderIt            fBIt = gsysFolders.begin(), fEIt = gsysFolders.end(), fIt;

	for( fIt = fBIt; fIt != fEIt; ++fIt )
	{
//		if( fIt->second.fold == CSIDL_PROFILE )
		if( fIt->first.fold == CSIDL_PROFILE )
			its.push_back(fIt);
	}

	std::list<sysFolderIt>::const_iterator iBIt = its.begin(), iEIt = its.end(), iIt;

	for( iIt = iBIt; iIt != iEIt; ++iIt )
		gsysFolders.erase(*iIt);

	RectifyFolderList(gWFSExcludesW);
	RectifyFolderList(gWFSIncludesW);
	RectifyFolderList(gWFSIgnoresW);

	ENDINTFS("*SetWFSA");
}

#else // USENEWSFSEARCH2

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void SetWFSA()
{
#ifdef _JPEANSI
	if( gportwfsA[0] &&
		gportwfsA[strlen(gportwfsA)-1] !=  '\\' )
		strcat(gportwfsA,  "\\");

	SetPrfW(gportwfsA, gportwfsW);
#else
	if( gportwfsW[0] &&
		gportwfsW[wcslen(gportwfsW)-1] != L'\\' )
		wcscat(gportwfsW, L"\\");

	SetPrfW(gportwfsW, gportwfsA);
#endif

	if( !gPipeData.redirWFS ) return;

	BEGINTFS();

	ShortPathInit();

	BuildSpecialsList(gsysFolders);

#ifdef _JPEANSI
	RectifyFolderList(gWFSExcludesA, gsysFolders, "excludes", false);
	RectifyFolderList(gWFSIncludesA, gsysFolders, "includes", true);
	RectifyFolderList(gWFSIgnoresA,  gsysFolders, "ignores ", false);
#else
	RectifyFolderList(gWFSExcludesW, gsysFolders, "excludes", false);
	RectifyFolderList(gWFSIncludesW, gsysFolders, "includes", true);
	RectifyFolderList(gWFSIgnoresW,  gsysFolders, "ignores ", false);
#endif

	gsysFolders.sort();

	#ifdef _LOGWFS
	{
		CHAR msg[MAXPATH*2];
		LOGWFS("*** Long Paths", (LPCSTR)NULL, false);

		for( csysFolderIt lit = gsysFolders.begin(); lit != gsysFolders.end(); ++lit )
		{
			_snprintf(msg, SIZEOF(msg), "%5.5d: %s", lit->number, lit->longPathA.c_str());
			LOGWFS (msg, (LPCSTR)NULL, true);
		}

		LOGWFS("*** Short Paths", (LPCSTR)NULL, false);

		for( csysFolderIt sit = gsysFolders.begin(); sit != gsysFolders.end(); ++sit )
		{
			_snprintf(msg, SIZEOF(msg), "%5.5d: %s", sit->number, sit->shrtPathA.c_str());
			LOGWFS (msg, (LPCSTR)NULL, true);
		}

		LOGWFS("***",    (LPCSTR)NULL, false);
	}
	#endif

#ifdef USENEWSFMAPPING
	static LPCSTR relPaths[] =
	{
		"CDrive\\Users\\User\\Desktop",                           // 00  0
		"Internet",                                               // 01  1
		"CDrive\\Users\\User\\StartMenu\\Programs",               // 02  2
		"Computer\\Controls",                                     // 03  3
		"Computer\\Printers",                                     // 04  4
		"CDrive\\Users\\User\\Documents",                         // 05  5
		"CDrive\\Users\\User\\Favorites",                         // 06  6
		"CDrive\\Users\\User\\StartMenu\\Programs\\Startup",      // 07  7
		"CDrive\\Users\\User\\Recent",                            // 08  8
		"CDrive\\Users\\User\\SendTo",                            // 09  9
		"CDrive\\Users\\User\\Desktop\\RecycleBin",               // 0a 10
		"CDrive\\Users\\User\\StartMenu",                         // 0b 11
		"CDrive\\Users\\User\\Documents",                         // 0c 12
		"CDrive\\Users\\User\\Documents\\Music",                  // 0d 13
		"CDrive\\Users\\User\\Documents\\Video",                  // 0e 14
		"Unknown",                                                // 0f 15
		"CDrive\\Users\\User\\Desktop",                           // 10 16
		"Drives",                                                 // 11 17
		"Network",                                                // 12 18
		"CDrive\\Users\\User\\NetHood",                           // 13 19
		"CDrive\\Windows\\Fonts",                                 // 14 20
		"CDrive\\Users\\User\\Templates",                         // 15 21
		"CDrive\\Users\\Common\\StartMenu",                       // 16 22
		"CDrive\\Users\\Common\\StartMenu\\Programs",             // 17 23
		"CDrive\\Users\\Common\\StartMenu\\Programs\\Startup",    // 18 24
		"CDrive\\Users\\Common\\Desktop",                         // 19 25
		"CDrive\\Users\\User\\AppData",                           // 1a 26
		"CDrive\\Users\\User\\PrintHood",                         // 1b 27
		"CDrive\\Users\\User\\Local\\AppData",                    // 1c 28
		"CDrive\\Users\\Alt\\Startup",                            // 1d 29
		"CDrive\\Users\\Common\\Alt\\Startup",                    // 1e 30
		"CDrive\\Users\\Common\\Favorites",                       // 1f 31
		"CDrive\\Users\\User\\Local\\INetCache",                  // 20 32
		"CDrive\\Users\\User\\Cookies",                           // 21 33
		"CDrive\\Users\\User\\Local\\History",                    // 22 34
		"CDrive\\Users\\Common\\AppData",                         // 23 35
		"CDrive\\Windows",                                        // 24 36
		"CDrive\\Windows\\System",                                // 25 37
		"CDrive\\ProgramFiles",                                   // 26 38
		"CDrive\\Users\\User\\Documents\\Pictures",               // 27 39
		"CDrive\\Users\\User",                                    // 28 40
		"CDrive\\Windows\\System",                                // 29 41
		"CDrive\\ProgramFiles",                                   // 2a 42
		"CDrive\\ProgramFiles\\Common",                           // 2b 43
		"CDrive\\ProgramFiles\\Common",                           // 2c 44
		"CDrive\\Users\\Common\\Templates",                       // 2d 45
		"CDrive\\Users\\Common\\Documents",                       // 2e 46
		"CDrive\\Users\\Common\\StartMenu\\Programs\\AdminTools", // 2f 47
		"CDrive\\Users\\User\\StartMenu\\Programs\\AdminTools",   // 30 48
		"Connections",                                            // 31 49
		"Unknown",                                                // 32 50
		"Unknown",                                                // 33 51
		"Unknown",                                                // 34 52
		"CDrive\\Users\\Common\\Documents\\Music",                // 35 53
		"CDrive\\Users\\Common\\Documents\\Pictures",             // 36 54
		"CDrive\\Users\\Common\\Documents\\Video",                // 37 55
		"CDrive\\Windows\\Resources",                             // 38 56
		"CDrive\\Users\\User\\Local\\Resources",                  // 39 57
		"CDrive\\Users\\Common\\OEM",                             // 3a 58
		"CDrive\\Users\\User\\Local\\AppData\\CDBurnArea",        // 3b 59
		"Unknown",                                                // 3c 60
		"ComputersNearMe",                                        // 3d 61
		"CDrive\\Users"                                           // 3e 62
	};
#else // USENEWSFMAPPING
	static LPCSTR relPaths[] =
	{
		"User\\Desktop",                            // 00  0
		"Internet",                                 // 01  1
		"User\\StartMenu\\Programs",                // 02  2
		"Computer\\Controls",                       // 03  3
		"Computer\\Printers",                       // 04  4
		"User\\Documents",                          // 05  5
		"User\\Favorites",                          // 06  6
		"User\\StartMenu\\Programs\\Startup",       // 07  7
		"User\\Recent",                             // 08  8
		"User\\SendTo",                             // 09  9
		"Desktop\\RecycleBin",                      // 0a 10
		"User\\StartMenu",                          // 0b 11
		"User\\Documents",                          // 0c 12
		"User\\Documents\\Music",                   // 0d 13
		"User\\Documents\\Video",                   // 0e 14
		"Unknown",                                  // 0f 15
		"User\\Desktop",                            // 10 16
		"Drives",                                   // 11 17
		"Network",                                  // 12 18
		"User\\NetHood",                            // 13 19
		"Windows\\Fonts",                           // 14 20
		"User\\Templates",                          // 15 21
		"Common\\StartMenu",                        // 16 22
		"Common\\StartMenu\\Programs",              // 17 23
		"Common\\StartMenu\\Programs\\Startup",     // 18 24
		"Common\\Desktop",                          // 19 25
		"User\\AppData",                            // 1a 26
		"User\\PrintHood",                          // 1b 27
		"User\\Local\\AppData",                     // 1c 28
		"Alt\\Startup",                             // 1d 29
		"Common\\Alt\\Startup",                     // 1e 30
		"Common\\Favorites",                        // 1f 31
		"User\\Local\\INetCache",                   // 20 32
		"User\\Cookies",                            // 21 33
		"User\\Local\\History",                     // 22 34
		"Common\\AppData",                          // 23 35
		"Windows",                                  // 24 36
		"Windows\\System",                          // 25 37
		"ProgramFiles",                             // 26 38
		"User\\Documents\\Pictures",                // 27 39
		"User",                                     // 28 40
		"Windows\\System",                          // 29 41
		"ProgramFiles",                             // 2a 42
		"ProgramFiles\\Common",                     // 2b 43
		"ProgramFiles\\Common",                     // 2c 44
		"Common\\Templates",                        // 2d 45
		"Common\\Documents",                        // 2e 46
		"Common\\StartMenu\\Programs\\AdminTools",  // 2f 47
		"User\\StartMenu\\Programs\\AdminTools",    // 30 48
		"Connections",                              // 31 49
		"Unknown",                                  // 32 50
		"Unknown",                                  // 33 51
		"Unknown",                                  // 34 52
		"Common\\Documents\\Music",                 // 35 53
		"Common\\Documents\\Pictures",              // 36 54
		"Common\\Documents\\Video",                 // 37 55
		"Windows\\Resources",                       // 38 56
		"User\\Local\\Resources",                   // 39 57
		"Common\\OEM",                              // 3a 58
		"User\\Local\\AppData\\CDBurnArea",         // 3b 59
		"Unknown",                                  // 3c 60
		"ComputersNearMe",                          // 3d 61
		""                                          // 3e 62
	};
#endif // USENEWSFMAPPING

	size_t p, nrp = SIZEOF(relPaths);

	grelPathsLW.reserve(nrp);
	grelPathsSW.reserve(nrp);

	for( p = 0; p < nrp; p++ )
	{
#ifdef _JPEANSI
		grelPathsLA.push_back(relPaths[p]);
		grelPathsSA.push_back(MakeShortPath(relPaths[p]));
#else
		grelPathsLW.push_back(CharToWChar(relPaths[p]));
		grelPathsSW.push_back(MakeShortPath(CharToWChar(relPaths[p])));
#endif
	}

//	astringsA keys, vals;
	astringsA sfks, sfvs, smks, smvs;
	CHAR      edrv[MAXPATH], edir[MAXPATH], efnm[MAXPATH], adir[MAXPATH];
	astring::size_type npos = astring::npos;

//	GetIniSectVals("SpecialFolders", keys, vals);
	GetIniSectVals("SpecialFolders",    sfks, sfvs);
	GetIniSectVals("SpecialFoldersMap", smks, smvs);

	_splitpath(gaexePath, edrv, edir, efnm, NULL);
	_snprintf(adir, SIZEOF(adir), "%s%s", edrv, edir);
	adir[strlen(adir)-1] = '\0'; // get rid of trailing slash

	LOGWFS("* SetWFSA: Building portable special folders list", (LPCSTR)NULL, false);
	LOGWFS("*************************************************", (LPCSTR)NULL, false);

//	for( p = 0; p < keys.size(); p++ )
	for( p = 0; p < sfks.size(); p++ )
	{
//		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, keys[p]);
//		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, vals[p]);
		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, sfks[p]);
		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, sfvs[p]);
		Detokenize(edrv, adir, efnm, NULL, NULL, NULL, smks[p]);

//		size_t f = atoi(keys[p].c_str());
		size_t f = atoi(sfks[p].c_str());

#ifdef _JPEANSI
//		if( f < grelPathsLA.size() && strspn(keys[p].c_str(), "0123456789") == (size_t)keys[p].size() )
		if( f < grelPathsLA.size() && strspn(sfks[p].c_str(), "0123456789") == (size_t)sfks[p].size() )
		{
//			grelPathsLA[f] = vals[p];
//			grelPathsSA[f] = MakeShortPath(vals[p]);
			grelPathsLA[f] = sfvs[p];
			grelPathsSA[f] = MakeShortPath(sfvs[p]);
#else
//		if( f < grelPathsLW.size() && wcsspn(CharToWChar(keys[p]).c_str(), L"0123456789") == (size_t)keys[p].size() )
		if( f < grelPathsLW.size() && wcsspn(CharToWChar(sfks[p]).c_str(), L"0123456789") == (size_t)sfks[p].size() )
		{
//			grelPathsLW[f] = CharToWChar(vals[p]);
//			grelPathsSW[f] = MakeShortPath(CharToWChar(vals[p]));
			grelPathsLW[f] = CharToWChar(sfvs[p]);
			grelPathsSW[f] = MakeShortPath(CharToWChar(sfvs[p]));
#endif
			#ifdef _LOGWFS
			{
				#ifdef _JPEANSI
				CHAR     msg[MAXPATH*2];
				_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", f, grelPathsLA[f].c_str());
				LOGWFS  (msg, (LPCSTR)NULL,  true);
				_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", f, grelPathsSA[f].c_str());
				LOGWFS  (msg, (LPCSTR)NULL,  true);
				#else
				WCHAR    msg[MAXPATH*2];
				_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", f, grelPathsLW[f].c_str());
				LOGWFS  (msg, (LPCWSTR)NULL, true);
				_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", f, grelPathsSW[f].c_str());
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
//				if( _stricmp(sit->relaPath.c_str(), keys[p].c_str()) == 0 )
				if( _stricmp(sit->relaPath.c_str(), sfks[p].c_str()) == 0 )
				{
					size_t s     = grelPathsLA.size();
					sit->number  = s;
//					grelPathsLA.push_back(vals[p]);
//					grelPathsSA.push_back(MakeShortPath(vals[p]));
					grelPathsLA.push_back(sfvs[p]);
					grelPathsSA.push_back(MakeShortPath(sfvs[p]));
					gsysFoldersMap.addMapping(smks, smvs, *sit);
#else
//				if( _wcsicmp(sit->relaPath.c_str(), CharToWChar(keys[p]).c_str()) == 0 )
				if( _wcsicmp(sit->relaPath.c_str(), CharToWChar(sfks[p]).c_str()) == 0 )
				{
					size_t s     = grelPathsLW.size();
					sit->number  = s;
//					grelPathsLW.push_back(CharToWChar(vals[p]));
//					grelPathsSW.push_back(MakeShortPath(CharToWChar(vals[p])));
					grelPathsLW.push_back(CharToWChar(sfvs[p]));
					grelPathsSW.push_back(MakeShortPath(CharToWChar(sfvs[p])));
					gsysFoldersMap.addMapping(smks, smvs, *sit);
#endif
					#ifdef _LOGWFS
					{
						fnd          = true;
						#ifdef _JPEANSI
						CHAR     msg[MAXPATH*2];
						_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", s, grelPathsLA[s].c_str());
						LOGWFS  (msg, (LPCSTR)NULL,  true);
						_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", s, grelPathsSA[s].c_str());
						LOGWFS  (msg, (LPCSTR)NULL,  true);
						#else
						WCHAR    msg[MAXPATH*2];
						_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", s, grelPathsLW[s].c_str());
						LOGWFS  (msg, (LPCWSTR)NULL, true);
						_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", s, grelPathsSW[s].c_str());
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
//				_snprintf(msg, SIZEOF(msg), "%5.5d: %s=%s", p, keys[p].c_str(), vals[p].c_str());
				_snprintf(msg, SIZEOF(msg), "%5.5d: %s=%s", p, sfks[p].c_str(), sfvs[p].c_str());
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
					size_t  s      = grelPathsLA.size();
					astring tmp    = sit->relaPath;
					sit->number    = s;
					sit->relaPath  = grelPathsLA[fIt->number];
					if( tmp.size() > fIt->longPathA.size() )
						sit->relaPath += tmp.substr(fIt->longPathA.size());

					grelPathsLA.push_back(sit->relaPath);
					grelPathsSA.push_back(MakeShortPath(sit->relaPath));
					gsysFoldersMap.addMapping(smks, smvs, *sit);
#else
					size_t  s      = grelPathsLW.size();
					wstring tmp    = sit->relaPath;
					sit->number    = s;
					sit->relaPath  = grelPathsLW[fIt->number];
					if( tmp.size() > fIt->longPathW.size() )
						sit->relaPath += tmp.substr(fIt->longPathW.size());

					grelPathsLW.push_back(sit->relaPath);
					grelPathsSW.push_back(MakeShortPath(sit->relaPath));
					gsysFoldersMap.addMapping(smks, smvs, *sit);
#endif
					#ifdef _LOGWFS
					{
						#ifdef _JPEANSI
						CHAR     msg[MAXPATH*2];
						_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", s, grelPathsLA[s].c_str());
						LOGWFS  (msg, (LPCSTR)NULL,  true);
						_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", s, grelPathsSA[s].c_str());
						LOGWFS  (msg, (LPCSTR)NULL,  true);
						#else
						WCHAR    msg[MAXPATH*2];
						_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", s, grelPathsLW[s].c_str());
						LOGWFS  (msg, (LPCWSTR)NULL, true);
						_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", s, grelPathsSW[s].c_str());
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
		_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", p, grelPathsLA[p].c_str());
		LOGWFS  (msg, (LPCSTR)NULL,  true);
		_snprintf(msg,  SIZEOF(msg), "%5.5d: %s", p, grelPathsSA[p].c_str());
		LOGWFS  (msg, (LPCSTR)NULL,  true);
	}
	#else
	for( p = 0; p < grelPathsLW.size(); p++ )
	{
		WCHAR    msg[MAXPATH*2];
		_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", p, grelPathsLW[p].c_str());
		LOGWFS  (msg, (LPCWSTR)NULL, true);
		_snwprintf(msg, SIZEOF(msg), L"%5.5d: %s", p, grelPathsSW[p].c_str());
		LOGWFS  (msg, (LPCWSTR)NULL, true);
	}
	#endif
	#endif

	LOGWFS("*************************************************", (LPCSTR)NULL, false);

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

#endif // USENEWSFSEARCH2

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
void SetWFSFonts(bool add)
{
	if( grelPathsLA.size() < CSIDL_FONTS ) return;

	ByPassWFSBeg();

	CHAR path[MAXPATH];
	_snprintf(path, SIZEOF(path), "%s%s\\*.*", gportwfsA, grelPathsLA[CSIDL_FONTS].c_str());

	WIN32_FIND_DATAA wfd;
	HANDLE           hFile = FindFirstFileA(path, &wfd);
	bool             okay  = hFile != INVALID_HANDLE_VALUE;
	if(              okay )  SetFontResource(NULL, false, true, false);

	while( okay )
	{
		if( *wfd.cFileName != '.' &&
			(wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY )
		{
			_snprintf(path, SIZEOF(path), "%s%s\\%s", gportwfsA, grelPathsLA[CSIDL_FONTS].c_str(), wfd.cFileName);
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

	WCHAR    path[MAXPATH];
	_snwprintf(path, SIZEOF(path), L"%s%s\\*.*", gportwfsW, grelPathsLW[CSIDL_FONTS].c_str());

	WIN32_FIND_DATAW wfd;
	HANDLE           hFile = FindFirstFileW(path, &wfd);
	bool             okay  = hFile != INVALID_HANDLE_VALUE;
	if(              okay )  SetFontResource(NULL, false, true, false);

	while( okay )
	{
		if( *wfd.cFileName != L'.' &&
			(wfd.dwFileAttributes  & FILE_ATTRIBUTE_DIRECTORY) != FILE_ATTRIBUTE_DIRECTORY )
		{
			_snwprintf(path, SIZEOF(path), L"%s%s\\%s", gportwfsW, grelPathsLW[CSIDL_FONTS].c_str(), wfd.cFileName);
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

	size_t      itlen, pathlen = strlen(fulpath);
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

	size_t      itlen, pathlen = wcslen(fulpath);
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
bool RedirectPath(LPCSTR func, LPCSTR pathIn, LPSTR pathOut, LPSTR dirOut, bool& ignore, bool find, int action)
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
		redir = ValidatePath(pathIn, pathOut, dirOut, find, action != 1); // action 1 is open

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
bool RedirectPath(LPCSTR func, LPCWSTR pathIn, LPWSTR pathOut, LPWSTR dirOut, bool& ignore, bool find, int action)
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
		redir = ValidatePath(pathIn, pathOut, dirOut, find, action != 1); // action 1 is open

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

#ifdef USENEWSFSEARCH2
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool UnChangePathTest(LPSTR path, bool gmfnFix, bool useLong, DWORD buflen, DWORD& reqlen)
{
	bool   ret   = false;
	LPCSTR rest1 = path + (useLong ? gportwfsl : gshrtwfsl);

	LOGWFS("UnChangePathTest", path,                            true);
	LOGWFS("******** long",    useLong ? "yes"     : "no",      true);
	LOGWFS("******** pwfs",    useLong ? gportwfsA : gshrtwfsA, true);
	LOGWFS("******** rst1",    rest1,                           true);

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
//			if( rplen > rlen2 )
//			if( rplen > rlen2 && rp != 40 ) // need to bypass user since not in sysfolders list
			if( rplen > rlen2 && rp != 40 && rp != 62 ) // need to bypass user & users since not in sysfolders list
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

		#ifdef _LOGWFS
		CHAR   nbr[16];
		LOGWFS("******** relp", useLong ? grelPathsLA[r].c_str() : grelPathsSA[r].c_str(), true);
		LOGWFS("******** eqls", equal   ? "yes"                  : "no",                   true);
		LOGWFS("******** rest", equal   ? ""                     : rest2,                  true);
		LOGWFS("******** r = ", _itoa(r, nbr, 10), true);
		#endif

		for( csysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
		{
//			if( fIt->second.fold == r )
			if( fIt->first.fold == r )
			{
				if( useLong && !(fIt->second.flgs & sysFolderD::LongForm) ) continue;

				reqlen = fIt->second.plen;
				if( !equal ) reqlen += strlen(rest2);

				LOGWFS("******** blen", _itoa(buflen, nbr, 10), true);
				LOGWFS("******** rlen", _itoa(reqlen, nbr, 10), true);

				CHAR   temp[MAXPATH];
				strcpy(temp, WCharToChar(fIt->second.path).c_str());
				if( !equal ) strcat(temp, rest2);

				LOGWFS("******** temp", temp, true);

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
					if( gmfnFix ) reqlen = buflen; // GetModuleFileName bug workaround
					if( buflen )
					{
						strncpy(path, temp, buflen-1);
						path[buflen-1] = '\0';
					}
				}

				LOGWFS("******** shlp", useLong ? fIt->longPathA.c_str() : fIt->shrtPathA.c_str(), true);
				LOGWFS("******** newp", path, true);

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

	LOGWFS("UnChangePathTest", path,                            true);
	LOGWFS("******** long",    useLong ? "yes"     : "no",      true);
	LOGWFS("******** pwfs",    useLong ? gportwfsA : gshrtwfsA, true);
	LOGWFS("******** rst1",    rest1,                           true);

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
//			if( rplen > rlen2 )
//			if( rplen > rlen2 && rp != 40 ) // need to bypass user since not in sysfolders list
			if( rplen > rlen2 && rp != 40 && rp != 62 ) // need to bypass user & users since not in sysfolders list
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

		#ifdef _LOGWFS
		WCHAR   nbr[16];
		LOGWFS("******** relp", useLong ? grelPathsLA[r].c_str() : grelPathsSA[r].c_str(), true);
		LOGWFS("******** eqls", equal   ? "yes"                  : "no",                   true);
		LOGWFS("******** rest", equal   ? L""                    : rest2,                  true);
		LOGWFS("******** r = ", _itow(r, nbr, 10), true);
		#endif

		for( csysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
		{
//			if( fIt->second.fold == r )
			if( fIt->first.fold == r )
			{
				if( useLong && !(fIt->second.flgs & sysFolderD::LongForm) ) continue;

				reqlen = fIt->second.plen;
				if( !equal ) reqlen += wcslen(rest2);

				LOGWFS("******** blen", _itow(buflen, nbr, 10), true);
				LOGWFS("******** rlen", _itow(reqlen, nbr, 10), true);

				WCHAR  temp[MAXPATH];
				wcscpy(temp, fIt->second.path.c_str());
				if( !equal ) wcscat(temp, rest2);

				LOGWFS("******** temp", temp, true);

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
					if( gmfnFix ) reqlen = buflen; // GetModuleFileName bug workaround
					if( buflen )
					{
						wcsncpy(path, temp, buflen-1);
						path[buflen-1] = L'\0';
					}
				}

				LOGWFS("******** shlp", useLong ? fIt->longPathW.c_str() : fIt->shrtPathW.c_str(), true);
				LOGWFS("******** newp", path, true);

				ret = true;
				break;
			}
		}
	}

	return ret;
}

#else // USENEWSFSEARCH2

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool UnChangePathTest(LPSTR path, bool gmfnFix, bool useLong, DWORD buflen, DWORD& reqlen)
{
	bool   ret   = false;
	LPCSTR rest1 = path + (useLong ? gportwfsl : gshrtwfsl);

	LOGWFS("UnChangePathTest", path,                            true);
	LOGWFS("******** long",    useLong ? "yes"     : "no",      true);
	LOGWFS("******** pwfs",    useLong ? gportwfsA : gshrtwfsA, true);
	LOGWFS("******** rst1",    rest1,                           true);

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
//			if( rplen > rlen2 )
//			if( rplen > rlen2 && rp != 40 ) // need to bypass user since not in sysfolders list
			if( rplen > rlen2 && rp != 40 && rp != 62 ) // need to bypass user & users since not in sysfolders list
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

		#ifdef _LOGWFS
		CHAR   nbr[16];
#ifdef _JPEANSI
		LOGWFS("******** relp", useLong ? grelPathsLA[r].c_str() : grelPathsSA[r].c_str(), true);
#else
		LOGWFS("******** relp", useLong ? grelPathsLW[r].c_str() : grelPathsSW[r].c_str(), true);
#endif
		LOGWFS("******** eqls", equal   ? "yes"                  : "no",                   true);
		LOGWFS("******** rest", equal   ? ""                     : rest2,                  true);
		LOGWFS("******** r = ", _itoa(r, nbr, 10), true);
		#endif

		for( csysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
		{
			if( fIt->number == r )
			{
				reqlen = (DWORD)(useLong ? fIt->longLen : fIt->shrtLen);
				if( !equal ) reqlen += (DWORD)strlen(rest2);

				LOGWFS("******** blen", _itoa(buflen, nbr, 10), true);
				LOGWFS("******** rlen", _itoa(reqlen, nbr, 10), true);

				CHAR   temp[MAXPATH];
				strcpy(temp, useLong ? fIt->longPathA.c_str() : fIt->shrtPathA.c_str());
				if( !equal ) strcat(temp, rest2);

				LOGWFS("******** temp", temp, true);

				if( SkipWFSRedir(temp, strlen(temp)) )
				{
					reqlen = (DWORD)max(strlen(path), strlen(temp));
					break;
				}

				if( buflen > reqlen )
				{
					strcpy(path, temp);
				}
				else
				{
					if( gmfnFix ) reqlen = buflen; // GetModuleFileName bug workaround
					if( buflen )
					{
						strncpy(path, temp, buflen-1);
						path[buflen-1] = '\0';
					}
				}

				LOGWFS("******** shlp", useLong ? fIt->longPathA.c_str() : fIt->shrtPathA.c_str(), true);
				LOGWFS("******** newp", path, true);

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

	LOGWFS("UnChangePathTest", path,                            true);
	LOGWFS("******** long",    useLong ? "yes"     : "no",      true);
	LOGWFS("******** pwfs",    useLong ? gportwfsA : gshrtwfsA, true);
	LOGWFS("******** rst1",    rest1,                           true);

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
//			if( rplen > rlen2 )
//			if( rplen > rlen2 && rp != 40 ) // need to bypass user since not in sysfolders list
			if( rplen > rlen2 && rp != 40 && rp != 62 ) // need to bypass user & users since not in sysfolders list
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

		#ifdef _LOGWFS
		WCHAR   nbr[16];
#ifdef _JPEANSI
		LOGWFS("******** relp", useLong ? grelPathsLA[r].c_str() : grelPathsSA[r].c_str(), true);
#else
		LOGWFS("******** relp", useLong ? grelPathsLW[r].c_str() : grelPathsSW[r].c_str(), true);
#endif
		LOGWFS("******** eqls", equal   ? "yes"                  : "no",                   true);
		LOGWFS("******** rest", equal   ? L""                    : rest2,                  true);
		LOGWFS("******** r = ", _itow(r, nbr, 10), true);
		#endif

		for( csysFolderIt fIt = gsysFolders.begin(); fIt != gsysFolders.end(); ++fIt )
		{
			if( fIt->number == r )
			{
				reqlen = (DWORD)(useLong ? fIt->longLen : fIt->shrtLen);
				if( !equal ) reqlen += (DWORD)wcslen(rest2);

				LOGWFS("******** blen", _itow(buflen, nbr, 10), true);
				LOGWFS("******** rlen", _itow(reqlen, nbr, 10), true);

				WCHAR  temp[MAXPATH];
				wcscpy(temp, useLong ? fIt->longPathW.c_str() : fIt->shrtPathW.c_str());
				if( !equal ) wcscat(temp, rest2);

				LOGWFS("******** temp", temp, true);

				if( SkipWFSRedir(temp, wcslen(temp)) )
				{
					reqlen = (DWORD)max(wcslen(path), wcslen(temp));
					break;
				}

				if( buflen > reqlen )
				{
					wcscpy(path, temp);
				}
				else
				{
					if( gmfnFix ) reqlen = buflen; // GetModuleFileName bug workaround
					if( buflen )
					{
						wcsncpy(path, temp, buflen-1);
						path[buflen-1] = L'\0';
					}
				}

				LOGWFS("******** shlp", useLong ? fIt->longPathW.c_str() : fIt->shrtPathW.c_str(), true);
				LOGWFS("******** newp", path, true);

				ret = true;
				break;
			}
		}
	}

	return ret;
}

#endif // USENEWSFSEARCH2

// ----------------------------------------------------------------------------
//bool UnChangePath(LPSTR path, bool gmfnFix, DWORD buflen, DWORD& reqlen)
bool UnChangePath(LPSTR rpath, bool gmfnFix, DWORD buflen, DWORD& reqlen)
{
//	if( !path || (buflen < reqlen) )
//	if( !rpath || (buflen < reqlen) )
//	{
//		// just fake it for now - otherwise we HAVE to have our own path buffer in order
//		// to get the resulting path from the api in order to see if it needs to be
//		// un-redirected in order to get the valid return length
//
//		reqlen = gmfnFix ? buflen : MAX_PATH;
//		LOGWFS("UnChangePath - returning false due to nul path or buflen < reqlen", (LPCSTR)NULL, true);
//		return false;
//	}

	if( !rpath || !rpath[0] )
	{
		LOGWFS("UnChangePath - returning false due to nul path", (LPCSTR)NULL, true);
		return false;
	}

//	CHAR   path[4096];
//	strcpy(path,  rpath);
	CHAR*  path = rpath;

	BEGINTFS();

	bool   ret    = false;
	size_t plen1  = strlen(path);
	bool   redirl = gportwfsl && (plen1 > gportwfsl+1) && (_strnicmp(path, gportwfsA, gportwfsl) == 0);
	bool   redirs = gshrtwfsl && (plen1 > gshrtwfsl+1) && (_strnicmp(path, gshrtwfsA, gshrtwfsl) == 0);
//	bool   redirl = gportwfsl && (plen1 >= gportwfsl-1) && (_strnicmp(path, gportwfsA, gportwfsl-1) == 0);
//	bool   redirs = gshrtwfsl && (plen1 >= gshrtwfsl-1) && (_strnicmp(path, gshrtwfsA, gshrtwfsl-1) == 0);

	#ifdef _LOGWFS
	if( redirl ) LOGWFS("UnChangePath - will be making a long path test",  (LPCSTR)NULL, true);
	if( redirs ) LOGWFS("UnChangePath - will be making a short path test", (LPCSTR)NULL, true);
	#endif

	if( !ret && redirl ) ret = UnChangePathTest(path, gmfnFix, true,  buflen, reqlen);
	if( !ret && redirs ) ret = UnChangePathTest(path, gmfnFix, false, buflen, reqlen);

	#ifdef _LOGWFS
	if( ret ) LOGWFS("UnChangePath - returning true - matching redir path found",     path, true);
	else      LOGWFS("UnChangePath - returning false - no matching redir path found", path, true);
	#endif

	ENDINTFS("*UnChangePathA");

//	strncpy(rpath, path, buflen);

	return ret;
}

// ----------------------------------------------------------------------------
//bool UnChangePath(LPWSTR path, bool gmfnFix, DWORD buflen, DWORD& reqlen)
bool UnChangePath(LPWSTR rpath, bool gmfnFix, DWORD buflen, DWORD& reqlen)
{
//	if( !path || (buflen < reqlen) )
//	if( !rpath || (buflen < reqlen) )
//	{
//		// just fake it for now - otherwise we HAVE to have our own path buffer in order
//		// to get the resulting path from the api in order to see if it needs to be
//		// un-redirected in order to get the valid return length
//
//		reqlen = gmfnFix ? buflen : MAX_PATH;
//		LOGWFS("UnChangePath - returning false due to nul path or buflen < reqlen", (LPCSTR)NULL, true);
//		return false;
//	}

	if( !rpath || !rpath[0] )
	{
		LOGWFS("UnChangePath - returning false due to nul path", (LPCSTR)NULL, true);
		return false;
	}

//	WCHAR  path[4096];
//	wcscpy(path,  rpath);
	WCHAR* path = rpath;

	BEGINTFS();

	bool   ret    = false;
	size_t plen1  = wcslen(path);
	bool   redirl = gportwfsl && (plen1 > gportwfsl+1) && (_wcsnicmp(path, gportwfsW, gportwfsl) == 0);
	bool   redirs = gshrtwfsl && (plen1 > gshrtwfsl+1) && (_wcsnicmp(path, gshrtwfsW, gshrtwfsl) == 0);
//	bool   redirl = gportwfsl && (plen1 >= gportwfsl-1) && (_wcsnicmp(path, gportwfsW, gportwfsl-1) == 0);
//	bool   redirs = gshrtwfsl && (plen1 >= gshrtwfsl-1) && (_wcsnicmp(path, gshrtwfsW, gshrtwfsl-1) == 0);

	#ifdef _LOGWFS
	if( redirl ) LOGWFS("UnChangePath - will be making a long path test",  (LPCSTR)NULL, true);
	if( redirs ) LOGWFS("UnChangePath - will be making a short path test", (LPCSTR)NULL, true);
	#endif

	if( !ret && redirl ) ret = UnChangePathTest(path, gmfnFix, true,  buflen, reqlen);
	if( !ret && redirs ) ret = UnChangePathTest(path, gmfnFix, false, buflen, reqlen);

	#ifdef _LOGWFS
	if( ret ) LOGWFS("UnChangePath - returning true - matching redir path found",     path, true);
	else      LOGWFS("UnChangePath - returning false - no matching redir path found", path, true);
	#endif

	ENDINTFS("*UnChangePathW");

//	wcsncpy(rpath, path, buflen);

	return ret;
}

#ifdef USENEWINCMATCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SkipWFSRedir(LPCSTR fulpath, size_t pathlen)
{
	if( !gWFSCheckSkip ) return false;

	size_t      exitlen = 0;
	castringAIt exIt    = gWFSExcludesA.end();
	bool        skip    = gWFSExcludeAll;

	if( !skip )
	{
		for( exIt = gWFSExcludesA.begin(); exIt != gWFSExcludesA.end(); ++exIt )
		{
			exitlen = exIt->size();

			if( pathlen >= exitlen && _strnicmp(fulpath, exIt->c_str(), exitlen) == 0 )
			{
				if( (pathlen == exitlen) ||
					(pathlen >  exitlen  && fulpath[exitlen] == '\\') )
				{
					skip = true;
					break;
				}
			}
		}
	}

	if( skip )
	{
		size_t initlen;

		for( castringAIt inIt = gWFSIncludesA.begin(); inIt != gWFSIncludesA.end(); ++inIt )
		{
			initlen = inIt->size();

/* DON'T USE: IT'S CAUSING PROBLEMS FOR USER AND ALLUSERS REDIRECTION */

			if( !gWFSExcludeAll )
			{
				if( initlen < exitlen ) continue;
				if( _strnicmp(inIt->c_str(), exIt->c_str(), exitlen) != 0 ) continue;
				if( initlen > exitlen && inIt->at(exitlen) != '\\' ) continue;
			}

			if( pathlen >= initlen && _strnicmp(fulpath, inIt->c_str(), initlen) == 0 )
			{
				if( (pathlen == initlen) ||
					(pathlen >  initlen  && fulpath[initlen] == '\\') )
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
bool SkipWFSRedir(LPCWSTR fulpath, size_t pathlen)
{
	if( !gWFSCheckSkip ) return false;

	size_t      exitlen = 0;
	cwstringAIt exIt    = gWFSExcludesW.end();
	bool        skip    = gWFSExcludeAll;

	if( !skip )
	{
		for( exIt = gWFSExcludesW.begin(); exIt != gWFSExcludesW.end(); ++exIt )
		{
			exitlen = exIt->size();

			if( pathlen >= exitlen && _wcsnicmp(fulpath, exIt->c_str(), exitlen) == 0 )
			{
				if( (pathlen == exitlen) ||
					(pathlen >  exitlen  && fulpath[exitlen] == L'\\') )
				{
					skip = true;
					break;
				}
			}
		}
	}

	if( skip )
	{
		size_t initlen;

		for( cwstringAIt inIt = gWFSIncludesW.begin(); inIt != gWFSIncludesW.end(); ++inIt )
		{
			initlen = inIt->size();

/* DON'T USE: IT'S CAUSING PROBLEMS FOR USER AND ALLUSERS REDIRECTION */

			if( !gWFSExcludeAll )
			{
				if( initlen < exitlen ) continue;
				if( _wcsnicmp(inIt->c_str(), exIt->c_str(), exitlen) != 0 ) continue;
				if( initlen > exitlen && inIt->at(exitlen) != '\\' ) continue;
			}

			if( pathlen >= initlen && _wcsnicmp(fulpath, inIt->c_str(), initlen) == 0 )
			{
				if( (pathlen == initlen) ||
					(pathlen >  initlen  && fulpath[initlen] == L'\\') )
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

#else // USENEWINCMATCH

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SkipWFSRedir(LPCSTR fulpath, size_t pathlen)
{
	if( !gWFSCheckSkip ) return false;

	size_t itlen;
	bool   skip = gWFSExcludeAll;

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
bool SkipWFSRedir(LPCWSTR fulpath, size_t pathlen)
{
	if( !gWFSCheckSkip ) return false;

	size_t itlen;
	bool   skip = gWFSExcludeAll;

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

#endif // USENEWINCMATCH

#ifdef USENEWSFSEARCH2
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
csysFolderIt GetSysFolder(LPCSTR fulpath, size_t lenpath, bool& useLong)
{
	std::vector<UINT> hashs;
	size_t            cbeg = 0;
	UINT              hash = 0;
	size_t            size = lenpath;

	hashs.reserve(8);

	for( size_t cpos = 0; cpos < lenpath; cpos++ )
	{
		if( fulpath[cpos] == '\\' )
		{
			hash = str::tcshash(fulpath+cbeg, cpos-cbeg, hash);
			hashs.push_back(hash);
			cbeg = cpos;
		}
	}

	hashs.push_back(str::tcshash(fulpath));

	 sysFolderK  k;
	csysFolderIt it;

	for( int h = hashs.size()-1; h >= 0; h-- )
	{
		k.hash = hashs[h];
		k.fold = HASHOCHECK;

		if( (it = gsysFolders.find(k)) != gsysFolders.end() )
			return it;
	}

	return gsysFolders.end();
}

// ----------------------------------------------------------------------------
csysFolderIt GetSysFolder(LPCWSTR fulpath, size_t lenpath, bool& useLong)
{
	std::vector<UINT> hashs;
	size_t            cbeg = 0;
	UINT              hash = 0;
	size_t            size = lenpath;

	hashs.reserve(8);

	for( size_t cpos = 0; cpos < lenpath; cpos++ )
	{
		if( fulpath[cpos] == L'\\' )
		{
			hash = str::tcshash(fulpath+cbeg, cpos-cbeg, hash);
			hashs.push_back(hash);
			cbeg = cpos;
		}
	}

	hashs.push_back(str::tcshash(fulpath));

	 sysFolderK  k;
	csysFolderIt it;

	for( int h = hashs.size()-1; h >= 0; h-- )
	{
		k.hash = hashs[h];
		k.fold = HASHOCHECK;

		if( (it = gsysFolders.find(k)) != gsysFolders.end() )
			return it;
	}

	return gsysFolders.end();
}

#else // USENEWSFSEARCH2

#ifdef USENEWSFSEARCH1
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
csysFolderIt GetSysFolder(LPCSTR fulpath, size_t lenpath, bool& useLong)
{
	csysFolderIt bIt = gsysFolders.begin(), eIt = gsysFolders.end(), fIt, mIt;
	 sysFolder   path;

	useLong        = true;
	path.longPathA = fulpath;
	path.longLen   = lenpath;
	fIt            = std::lower_bound(bIt, eIt, path, sysFolder::ltLongPathA);

	if( fIt != eIt && fIt->eqLongPathA(path) )
	{
		mIt = fIt;
//		LOGWFS("GetSysFolderA: found long match", mIt->longPathA.c_str(), true);
		fIt++;
		while( fIt != eIt && mIt->eqLongPathA(*fIt) )
		{
			if( fIt->eqLongPathA(path) )
				mIt = fIt; // ret longest matched special folder
			fIt++;
		}
//		LOGWFS("GetSysFolderA: found long match", mIt->longPathA.c_str(), true);
		return mIt;
	}

	useLong        = false;
	path.shrtPathA = fulpath;
	path.shrtLen   = lenpath;
	fIt            = std::lower_bound(bIt, eIt, path, sysFolder::ltShrtPathA);

	if( fIt != eIt && fIt->eqShrtPathA(path) )
	{
		mIt = fIt;
//		LOGWFS("GetSysFolderA: found shrt match", mIt->shrtPathA.c_str(), true);
		fIt++;
		while( fIt != eIt && mIt->eqShrtPathA(*fIt) )
		{
			if( fIt->eqShrtPathA(path) )
				mIt = fIt; // ret longest matched special folder
			fIt++;
		}
//		LOGWFS("GetSysFolderA: found shrt match", mIt->shrtPathA.c_str(), true);
		return mIt;
	}

//	LOGWFS("GetSysFolderA: found no match", (LPCSTR)NULL, true);
	return eIt;
}

// ----------------------------------------------------------------------------
csysFolderIt GetSysFolder(LPCWSTR fulpath, size_t lenpath, bool& useLong)
{
	csysFolderIt bIt = gsysFolders.begin(), eIt = gsysFolders.end(), fIt, mIt;
	 sysFolder   path;

	useLong        = true;
	path.longPathW = fulpath;
	path.longLen   = lenpath;
	fIt            = std::lower_bound(bIt, eIt, path, sysFolder::ltLongPathW);

	if( fIt != eIt &&  fIt->eqLongPathW(path) )
	{
		mIt = fIt;
//		LOGWFS("GetSysFolderW: found long match", mIt->longPathW.c_str(), true);
		fIt++;
		while( fIt != eIt && mIt->eqLongPathW(*fIt) )
		{
			if( fIt->eqLongPathW(path) )
				mIt = fIt; // ret longest matched special folder
			fIt++;
		}
//		LOGWFS("GetSysFolderW: found long match", mIt->longPathW.c_str(), true);
		return mIt;
	}

	useLong        = false;
	path.shrtPathW = fulpath;
	path.shrtLen   = lenpath;
	fIt            = std::lower_bound(bIt, eIt, path, sysFolder::ltShrtPathW);

	if( fIt != eIt && fIt->eqShrtPathW(path) )
	{
		mIt = fIt;
//		LOGWFS("GetSysFolderW: found shrt match", mIt->shrtPathW.c_str(), true);
		fIt++;
		while( fIt != eIt && mIt->eqShrtPathW(*fIt) )
		{
			if( fIt->eqShrtPathW(path) )
				mIt = fIt; // ret longest matched special folder
			fIt++;
		}
//		LOGWFS("GetSysFolderW: found shrt match", mIt->shrtPathW.c_str(), true);
		return mIt;
	}

//	LOGWFS("GetSysFolderW: found no match", (LPCSTR)NULL, true);
	return eIt;
}

#else // USENEWSFSEARCH1

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
csysFolderIt GetSysFolder(LPCSTR fulpath, size_t lenpath, bool& useLong, bool exact=true)
{
	csysFolderIt bIt = gsysFolders.begin(), eIt = gsysFolders.end(), fIt;

	// ret longest matched special folder
	// since special folders list is sorted descending, the first matched is the longest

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

	// ret longest matched special folder
	// since special folders list is sorted descending, the first matched is the longest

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

#endif // USENEWSFSEARCH1
#endif // USENEWSFSEARCH2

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

//		if( uncpath || (modpath.size() > 2 && modpath[1] == ':' && modpath[2] == '\\') )
		if( (modpath.size() <  2) ||
			(modpath.size() == 2  && modpath[1] == ':') ||
			(modpath.size() >  2  && modpath[1] == ':'  && modpath[2] == '\\') || uncpath )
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
				#ifdef USENEWSFSEARCH2
				LOGWFS(gotIt->second.path.c_str(), (LPCWSTR)NULL, true);
				#else
				if( useLong )
					LOGWFS(gotIt->longPathA.c_str(), (LPCSTR)NULL, true);
				else
					LOGWFS(gotIt->shrtPathA.c_str(), (LPCSTR)NULL, true);
				#endif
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
	LOGWFS("ValidatePath: entry", (LPCSTR)NULL, true);

	if( pathOut )  *pathOut = L'\0';
	if( !pathIn || !pathOut )
	{
		LOGWFS("ValidatePath: exit(1)", (LPCSTR)NULL, true);
		return false;
	}

	BEGINTFS();

	LOGWFS("ValidatePath: before IsDevicePath call", (LPCSTR)NULL, true);

	bool redirit = false;
	bool skip    = IsDevicePath(pathIn);

	LOGWFS("ValidatePath: after  IsDevicePath call", (LPCSTR)NULL, true);

#ifdef _LOGWFS
	if(  skip ) LOGWFS("ValidatePath: skipping non-file path", pathIn, true);
#endif

	if( !skip )
	{
		LOGWFS("ValidatePath: before CorrectPathWFS call", (LPCSTR)NULL, true);

		bool    uncpath;
		WCHAR   fulpath[MAXPATH];
		wstring modpath = CorrectPathWFS(pathIn, uncpath);

		LOGWFS("ValidatePath: after  CorrectPathWFS call", (LPCSTR)NULL, true);

//		if( uncpath || (modpath.size() > 2 && modpath[1] == L':' && modpath[2] == L'\\') )
		if( (modpath.size() <  2) ||
			(modpath.size() == 2  && modpath[1] == L':') ||
			(modpath.size() >  2  && modpath[1] == L':'  && modpath[2] == L'\\') || uncpath )
		{
			wcscpy(fulpath, modpath.c_str());
		}
		else
		{
			LOGWFS("ValidatePath: before ntGetFullPathNameW call", (LPCSTR)NULL, true);

			WCHAR* file;
			ByPassWFSBeg();
			ntGetFullPathNameW(modpath.c_str(), SIZEOF(fulpath), fulpath, &file);
			ByPassWFSEnd();

			LOGWFS("ValidatePath: after  ntGetFullPathNameW call", (LPCSTR)NULL, true);
		}

		LOGWFS("ValidatePath: pathIn ", pathIn,  true);
		LOGWFS("              modpath", modpath.c_str(), true);
		LOGWFS("              fulpath", fulpath, true);

		LOGWFS("ValidatePath: before SkipWFSRedir call", (LPCSTR)NULL, true);

		size_t plen = wcslen(fulpath);
		skip        = SkipWFSRedir(fulpath, plen);

		LOGWFS("ValidatePath: after  SkipWFSRedir call", (LPCSTR)NULL, true);

		if( !skip )
		{
			LOGWFS("ValidatePath: before GetSysFolder call", (LPCSTR)NULL, true);

			bool         useLong = true;
			csysFolderIt gotIt   = GetSysFolder(fulpath, plen, useLong);

			LOGWFS("ValidatePath: after  GetSysFolder call", (LPCSTR)NULL, true);

			if( gotIt != gsysFolders.end() )
			{
				#ifdef _LOGWFS
				LOGWFS(fulpath, (LPCWSTR)NULL, true);
				#ifdef USENEWSFSEARCH2
				LOGWFS(gotIt->second.path.c_str(), (LPCWSTR)NULL, true);
				#else
				if( useLong )
					LOGWFS(gotIt->longPathW.c_str(), (LPCWSTR)NULL, true);
				else
					LOGWFS(gotIt->shrtPathW.c_str(), (LPCWSTR)NULL, true);
				#endif
				#endif

				LOGWFS("ValidatePath: before MakeFolderPathRel call", (LPCSTR)NULL, true);

				bool fnd = false;
				MakeFolderPathRel(gotIt, fulpath, pathOut, useLong);

				LOGWFS("ValidatePath: after  MakeFolderPathRel call", (LPCSTR)NULL, true);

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
							LOGWFS("ValidatePath: before ntFindFirstFileW call", (LPCSTR)NULL, true);

							ByPassWFSBeg();
							WIN32_FIND_DATAW wfd;
							HANDLE hFF  = ntFindFirstFileW(pathOut, &wfd);
							fnd =  hFF != INVALID_HANDLE_VALUE;
							if( fnd ) FindClose(hFF);
							ByPassWFSEnd();

							LOGWFS("ValidatePath: after  ntFindFirstFileW call", (LPCSTR)NULL, true);
						}
						else
						{
							LOGWFS("ValidatePath: before PathExists call", (LPCSTR)NULL, true);
							fnd = PathExists(pathOut, false);
							LOGWFS("ValidatePath: after  PathExists call", (LPCSTR)NULL, true);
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

	LOGWFS("ValidatePath: exit(2)", (LPCSTR)NULL, true);

//	return false;
	return redirit;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool ValidatePath(LPCSTR pathIn, LPSTR pathOut, LPSTR dirOut, bool find, bool modify)
{
	if(  pathOut ) *pathOut = '\0';
	if(  dirOut  ) *dirOut  = '\0';
	if( !pathIn || !pathOut || !dirOut ) return false;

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

//		if( uncpath || (modpath.size() > 2 && modpath[1] == ':' && modpath[2] == '\\') )
		if( (modpath.size() <  2) ||
			(modpath.size() == 2  && modpath[1] == ':') ||
			(modpath.size() >  2  && modpath[1] == ':'  && modpath[2] == '\\') || uncpath )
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
				#ifdef USENEWSFSEARCH2
				LOGWFS(gotIt->second.path.c_str(), (LPCWSTR)NULL, true);
				#else
				if( useLong )
					LOGWFS(gotIt->longPathA.c_str(), (LPCSTR)NULL, true);
				else
					LOGWFS(gotIt->shrtPathA.c_str(), (LPCSTR)NULL, true);
				#endif
				#endif

				bool fnd = false;
				MakeFolderPathRel(gotIt, fulpath, pathOut, useLong);

				if( useLong )
				{
					strcpy(dirOut, pathOut);
				}
				else
				{
					ByPassWFSBeg();
					CHAR                      lngpath [MAXPATH];
					GetLongPathNameA(fulpath, lngpath, MAXPATH);
					ByPassWFSEnd();
					MakeFolderPathRel(gotIt,  lngpath, dirOut, true);
				}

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
bool ValidatePath(LPCWSTR pathIn, LPWSTR pathOut, LPWSTR dirOut, bool find, bool modify)
{
	if(  pathOut ) *pathOut = L'\0';
	if(  dirOut  ) *dirOut  = L'\0';
	if( !pathIn || !pathOut || !dirOut ) return false;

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

//		if( uncpath || (modpath.size() > 2 && modpath[1] == L':' && modpath[2] == L'\\') )
		if( (modpath.size() <  2) ||
			(modpath.size() == 2  && modpath[1] == L':') ||
			(modpath.size() >  2  && modpath[1] == L':'  && modpath[2] == L'\\') || uncpath )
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
				#ifdef USENEWSFSEARCH2
				LOGWFS(gotIt->second.path.c_str(), (LPCWSTR)NULL, true);
				#else
				if( useLong )
					LOGWFS(gotIt->longPathW.c_str(), (LPCWSTR)NULL, true);
				else
					LOGWFS(gotIt->shrtPathW.c_str(), (LPCWSTR)NULL, true);
				#endif
				#endif

				bool fnd = false;
				MakeFolderPathRel(gotIt, fulpath, pathOut, useLong);

				if( useLong )
				{
					wcscpy(dirOut, pathOut);
				}
				else
				{
					ByPassWFSBeg();
					WCHAR                     lngpath [MAXPATH];
					GetLongPathNameW(fulpath, lngpath, MAXPATH);
					ByPassWFSEnd();
					MakeFolderPathRel(gotIt,  lngpath, dirOut, true);
				}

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
//		CHAR   pth[MAXPATH] = "", dir[MAXPATH] = "";
		CHAR   pth[MAXPATH], dir[MAXPATH];
		_splitpath(pathIn, pth, dir, NULL, NULL);
		strcat(pth, dir);

		if( ValidatePath(pth, pathOut, false, false) )
		{
			LOGWFS("***** Setting ret & last error to \"file not found\" since portable path exists but portable file doesn't *****", pathOut, true);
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
//		WCHAR   pth[MAXPATH] = L"", dir[MAXPATH] = L"";
		WCHAR   pth[MAXPATH], dir[MAXPATH];
		_wsplitpath(pathIn, pth, dir, NULL, NULL);
		wcscat (pth, dir);

		if( ValidatePath(pth, pathOut, false, false) )
		{
			LOGWFS("***** Setting ret & last error to \"file not found\" since portable path exists but portable file doesn't *****", pathOut, true);
			err = ERROR_FILE_NOT_FOUND;
			ret = true;
		}
	}

	return ret;
}

#ifdef USENEWSFSEARCH2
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
			if( _strnicmp(pIt->c_str(), WCharToChar(fIt->second.path).c_str(), fIt->second.plen) == 0 )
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
			if( _wcsnicmp(pIt->c_str(), fIt->second.path.c_str(), fIt->second.plen) == 0 )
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

#else // USENEWSFSEARCH2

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

#endif // USENEWSFSEARCH2

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef BASICLOG
void InitLogSpecialsOut(csysFolderIt& fIt, LPCSTR path, size_t plen, bool useLong, astrings& log, LPCSTR& fm1)
{
	if( !SkipWFSRedir(path, plen) )
	{
		LPCSTR  fmt  = "   %18.18s %s ==> %s";
		CHAR    msg[1024],            relPath[MAXPATH];
		MakeFolderPathRel (fIt, path, relPath, useLong);
		_snprintf(msg,  SIZEOF(msg), fmt, fm1, path, relPath);
		log.push_back(msg);
		fm1 = " ";
	}
}
#endif

#else // _JPEANSI

// ----------------------------------------------------------------------------
#ifdef BASICLOG
void InitLogSpecialsOut(csysFolderIt& fIt, LPCWSTR path, size_t plen, bool useLong, wstrings& log, LPCWSTR& fm1)
{
	if( !SkipWFSRedir(path, plen) )
	{
		LPCWSTR fmt  = L"   %18.18s %s ==> %s";
		WCHAR   msg[1024],            relPath[MAXPATH];
		MakeFolderPathRel (fIt, path, relPath, useLong);
		_snwprintf(msg, SIZEOF(msg), fmt, fm1, path, relPath);
		log.push_back(msg);
		fm1 = L" ";
	}
}
#endif
#endif // _JPEANSI

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
#ifdef BASICLOG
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
				_snprintf(msg, SIZEOF(msg), "   %18.18s %2.2d - %s (%s)",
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
//			fIt  = GetSysFolder(iIt->c_str(), strlen(iIt->c_str()), useLong);
			fIt  = GetSysFolder(iIt->c_str(), iIt->size(), useLong);

			if( fIt != gsysFolders.end() )
				InitLogSpecialsOut(fIt, iIt->c_str(), iIt->size(), useLong, log, fm1);
		}
	}

	if( fm1 == ttl.c_str() )
	{
		_snprintf(msg, SIZEOF(msg), "   %18.18s %s", fm1, "<nothing>");
		log.push_back(msg);
	}
}
#endif

#else // _JPEANSI

#ifdef USENEWSFSEARCH2
// ----------------------------------------------------------------------------
#ifdef BASICLOG
void InitLogSpecials(cwstring& ttl, wstrings& log)
{
	WCHAR        msg[1024];
	LPCWSTR      fm1  = ttl.c_str();
	csysFolderIt bfIt = gsysFolders.begin(), efIt = gsysFolders.end();
	LPWSTR       ttl1 = L"Special folders:";

	for( size_t f = 0; f < 256; f++ )
	{
		bool fnd = false;

		for( csysFolderIt lIt = bfIt; lIt != efIt; ++lIt )
		{
//			if( lIt->second.fold == f && (lIt->second.flgs & sysFolderD::LongForm) )
			if( lIt->first.fold == f && (lIt->second.flgs & sysFolderD::LongForm) )
			{
				for( csysFolderIt sIt = bfIt; sIt != efIt; ++sIt )
				{
//					if( sIt->second.fold == f && (sIt->second.flgs & sysFolderD::ShortForm) )
					if( sIt->first.fold == f && (sIt->second.flgs & sysFolderD::ShortForm) )
					{
						_snwprintf(msg, SIZEOF(msg), L"   %18.18s %2.2d - %s (%s)",
								 ttl1, f, lIt->second.path.c_str(), sIt->second.path.c_str());
						log.push_back(msg);
						ttl1 = L" ";
						fnd  = true;
						break;
					}
				}

				if( fnd )
					break;
			}
		}
	}

	for( csysFolderIt fIt = bfIt; fIt != efIt; ++fIt )
	{
		InitLogSpecialsOut(fIt, fIt->second.path.c_str(), fIt->second.plen, fIt->second.flgs & sysFolderD::LongForm, log, fm1);
	}

	wstringAIt biIt = gWFSIncludesW.begin(), eiIt = gWFSIncludesW.end();

	for( wstringAIt iIt = biIt; iIt != eiIt; ++iIt )
	{
		bool fnd = false;

		for( csysFolderIt fIt = bfIt; fIt != efIt; ++fIt )
		{
			if( *iIt == fIt->second.path )
			{
				fnd  =  true;
				break;
			}
		}

		if( !fnd )
		{
			bool         useLong = false;
			csysFolderIt fIt     = GetSysFolder(iIt->c_str(), iIt->size(), useLong);

			if( fIt != gsysFolders.end() )
				InitLogSpecialsOut(fIt, iIt->c_str(), iIt->size(), useLong, log, fm1);
		}
	}

	if( fm1 == ttl.c_str() )
	{
		_snwprintf(msg, SIZEOF(msg), L"   %18.18s %s", fm1, L"<nothing>");
		log.push_back(msg);
	}
}
#endif

#else // USENEWSFSEARCH2

// ----------------------------------------------------------------------------
#ifdef BASICLOG
void InitLogSpecials(cwstring& ttl, wstrings& log)
{
	WCHAR        msg[1024];
	LPCWSTR      fm1  = ttl.c_str();
	csysFolderIt bfIt = gsysFolders.begin(), efIt = gsysFolders.end(), fIt;
	LPCWSTR      ttl1 = L"Special folders:";

	for( size_t f = 0; f < 256; f++ )
	{
		for( fIt = bfIt; fIt != efIt; ++fIt )
		{
			if( fIt->number == f )
			{
				_snwprintf(msg, SIZEOF(msg), L"   %18.18s %2.2d - %s (%s)",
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
//			fIt  = GetSysFolder(iIt->c_str(), wcslen(iIt->c_str()), useLong);
			fIt  = GetSysFolder(iIt->c_str(), iIt->size(), useLong);

			if( fIt != gsysFolders.end() )
				InitLogSpecialsOut(fIt, iIt->c_str(), iIt->size(), useLong, log, fm1);
		}
	}

	if( fm1 == ttl.c_str() )
	{
		_snwprintf(msg, SIZEOF(msg), L"   %18.18s %s", fm1, L"<nothing>");
		log.push_back(msg);
	}
}
#endif

#endif // USENEWSFSEARCH2
#endif // _JPEANSI

} // namespace wfs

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

// Code for the "fake drives" functionality of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "fakeDrvs.h"

#ifdef DRVVIRTS
#define   fakeDrv
#include "fakeDir.cpp"
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace drv
{
#define drvnsp "drv"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef DRVVIRTS
HOOKAPI(BOOL HOOKFNC(CancelIo)(HANDLE hFile), CancelIo, drvnsp);
HOOKAPI(HNDL HOOKFNC(CreateIoCompletionPort)(HANDLE hFile, HANDLE hPort, DWORD key, DWORD concThreads), CreateIoCompletionPort, drvnsp);
HOOKAPI(BOOL HOOKFNC(DeviceIoControl)(HANDLE hDevice, DWORD ctlCode, LPVOID inBuffer, DWORD inBufSize, LPVOID outBuffer, DWORD outBufSize, LPDWORD bytesRet, LPOVERLAPPED pOverlapped), DeviceIoControl, drvnsp);
HOOKAPI(BOOL HOOKFNC(DuplicateHandle)(HANDLE hSrcProc, HANDLE hSource, HANDLE hDupProc, LPHANDLE phDup, DWORD access, BOOL inherit, DWORD opts), DuplicateHandle, drvnsp);
HOOKAPI(BOOL HOOKFNC(FindClose)(HANDLE hFindFile), FindClose, drvnsp);
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(FindNextFileA)(HANDLE hFindFile, WIN32_FIND_DATAA* pWFD), FindNextFileA, drvnsp);
#endif // _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(FindNextFileW)(HANDLE hFindFile, WIN32_FIND_DATAW* pWFD), FindNextFileW, drvnsp);
HOOKAPI(BOOL HOOKFNC(FlushFileBuffers)(HANDLE hFile), FlushFileBuffers, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileInformationByHandle)(HANDLE hFile, BY_HANDLE_FILE_INFORMATION* pFileInfo), GetFileInformationByHandle, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetFileSize)(HANDLE hFile, DWORD* pSizeHigh), GetFileSize, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileSizeEx)(HANDLE hFile, PLARGE_INTEGER pFileSize), GetFileSizeEx, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileTime)(HANDLE hFile, LPFILETIME pCreationTime, LPFILETIME pLastAccessTime, LPFILETIME pLastWriteTime), GetFileTime, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetFileType)(HANDLE hFile), GetFileType, drvnsp);
HOOKAPI(BOOL HOOKFNC(LockFile)(HANDLE hFile, DWORD offsetLow, DWORD offsetHigh, DWORD lockSizeLow, DWORD lockSizeHigh), LockFile, drvnsp);
HOOKAPI(BOOL HOOKFNC(LockFileEx)(HANDLE hFile, DWORD flags, DWORD resv, DWORD lockSizeLow, DWORD lockSizeHigh, LPOVERLAPPED pOverlapped), LockFileEx, drvnsp);
HOOKAPI(BOOL HOOKFNC(ReadDirectoryChangesW)(HANDLE hDir, LPVOID pBuffer, DWORD bufLen, BOOL watchSubtree, DWORD filter, LPDWORD pBytesRet, OVERLAPPED* pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB), ReadDirectoryChangesW, drvnsp);
HOOKAPI(DWRD HOOKFNC(SetFilePointer)(HANDLE hFile, LONG moveDist, PLONG pMoveHigh, DWORD method), SetFilePointer, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetFilePointerEx)(HANDLE hFile, LARGE_INTEGER moveDist, PLARGE_INTEGER pNewPos, DWORD method), SetFilePointerEx, drvnsp);
HOOKAPI(ULNG HOOKFNC(SHChangeNotifyRegister)(HWND hWnd, int sources, LONG events, UINT uMsg, int entries, const SHChangeNotifyEntry* pSHCNE), SHChangeNotifyRegister, drvnsp);
#endif // DRVVIRTS

#ifdef _HOOKWFS9x
HOOKAPI(HNDL HOOKFNC(CreateFileA)(LPCSTR  fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate), CreateFileA, drvnsp);
HOOKAPI(HNDL HOOKFNC(CreateFileMappingA)(HANDLE hFile, SECURITY_ATTRIBUTES* pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCSTR  name), CreateFileMappingA, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetDiskFreeSpaceA)(LPCSTR  rootPathName, DWORD* clusterSectors, DWORD* sectorBytes, DWORD* freeClusters, DWORD* numClusters), GetDiskFreeSpaceA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetLogicalDriveStringsA)(DWORD bufLen, LPSTR  pBuf), GetLogicalDriveStringsA, drvnsp);
HOOKAPI(UINT HOOKFNC(GetTempFileNameA)(LPCSTR  pathName, LPCSTR  prefix, UINT unique, LPSTR  tempFileName), GetTempFileNameA, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetVolumeInformationA)(LPCSTR  rootPathName, LPSTR  volNameBuffer, DWORD volNameSize, DWORD* pSerialNumber, DWORD* pMaxComponentLen, DWORD* pFlags, LPSTR  fsNameBuffer, DWORD fsNameSize), GetVolumeInformationA, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetVolumeLabelA)(LPCSTR  rootPathName, LPCSTR  volName), SetVolumeLabelA, drvnsp);
HOOKAPI(HFIL HOOKFNC(OpenFile)(LPCSTR fileName, OFSTRUCT* ofs, UINT style), OpenFile, drvnsp);
#endif // _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(CloseHandle)(HANDLE hObject), CloseHandle, drvnsp);
HOOKAPI(HNDL HOOKFNC(CreateFileW)(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate), CreateFileW, drvnsp);
HOOKAPI(HNDL HOOKFNC(CreateFileMappingW)(HANDLE hFile, SECURITY_ATTRIBUTES* pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name), CreateFileMappingW, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetDiskFreeSpaceW)(LPCWSTR rootPathName, DWORD* clusterSectors, DWORD* sectorBytes, DWORD* freeClusters, DWORD* numClusters), GetDiskFreeSpaceW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetLogicalDrives)(VOID), GetLogicalDrives, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetLogicalDriveStringsW)(DWORD bufLen, LPWSTR pBuf), GetLogicalDriveStringsW, drvnsp);
HOOKAPI(UINT HOOKFNC(GetTempFileNameW)(LPCWSTR pathName, LPCWSTR prefix, UINT unique, LPWSTR tempFileName), GetTempFileNameW, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetVolumeInformationW)(LPCWSTR rootPathName, LPWSTR volNameBuffer, DWORD volNameSize, DWORD* pSerialNumber, DWORD* pMaxComponentLen, DWORD* pFlags, LPWSTR fsNameBuffer, DWORD fsNameSize), GetVolumeInformationW, drvnsp);
HOOKAPI(LPVD HOOKFNC(MapViewOfFile)(HANDLE hMapping, DWORD access, DWORD offsetHigh, DWORD offsetLow, DWORD numBytesToMap), MapViewOfFile, drvnsp);
HOOKAPI(BOOL HOOKFNC(ReadFile)(HANDLE hFile, VOID* pBuffer, DWORD bytesToRead, DWORD* bytesRead, OVERLAPPED* pOverlapped), ReadFile, drvnsp);
HOOKAPI(BOOL HOOKFNC(ReadFileEx)(HANDLE hFile, VOID* pBuffer, DWORD bytesToRead, OVERLAPPED* pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB), ReadFileEx, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetVolumeLabelW)(LPCWSTR rootPathName, LPCWSTR volName), SetVolumeLabelW, drvnsp);
HOOKAPI(BOOL HOOKFNC(UnmapViewOfFile)(LPCVOID pBaseAddress), UnmapViewOfFile, drvnsp);
HOOKAPI(BOOL HOOKFNC(WriteFile)(HANDLE hFile, const VOID* pBuffer, DWORD bytesToWrite, DWORD* bytesWritten, OVERLAPPED* pOverlapped), WriteFile, drvnsp);

#ifndef MERGEDRV
#ifdef _HOOKWFS9x
HOOKAPI(INT  HOOKFNC(GetExpandedNameA)(LPSTR source, LPSTR buffer), GetExpandedNameA, drvnsp);
HOOKAPI(INT  HOOKFNC(LZOpenFileA)(LPSTR fileName, OFSTRUCT* OFStruct, WORD style), LZOpenFileA, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileVersionInfoA)(LPSTR fileName, DWORD handle, DWORD len, VOID* data), GetFileVersionInfoA, drvnsp);
//HOOKAPI(DWRD HOOKFNC(GetFileVersionInfoSizeA)(LPSTR  fileName, DWORD* pHandle), GetFileVersionInfoSizeA, drvnsp);
HOOKAPI(BOOL HOOKFNC(DecryptFileA)(LPCSTR fileName, DWORD resv), DecryptFileA, drvnsp);
HOOKAPI(BOOL HOOKFNC(EncryptFileA)(LPCSTR fileName), EncryptFileA, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetEnvironmentVariableA)(LPCSTR name, LPCSTR value), SetEnvironmentVariableA, drvnsp);
HOOKAPI(HFIL HOOKFNC(_lopen)(LPCSTR fileName, int access), _lopen, drvnsp);
HOOKAPI(HFIL HOOKFNC(_lcreat)(LPCSTR fileName, int attr), _lcreat, drvnsp);
HOOKAPI(BOOL HOOKFNC(CopyFileA)(LPCSTR oldFileName, LPCSTR  newFileName, BOOL failIfExists), CopyFileA, drvnsp);
HOOKAPI(BOOL HOOKFNC(CopyFileExA)(LPCSTR oldFileName, LPCSTR  newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags), CopyFileExA, drvnsp);
HOOKAPI(BOOL HOOKFNC(CreateDirectoryA)(LPCSTR pathName, SECURITY_ATTRIBUTES* sa), CreateDirectoryA, drvnsp);
HOOKAPI(BOOL HOOKFNC(CreateDirectoryExA)(LPCSTR tmpltDir, LPCSTR pathName, SECURITY_ATTRIBUTES* sa), CreateDirectoryExA, drvnsp);
HOOKAPI(BOOL HOOKFNC(CreateProcessA)(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR  currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi), CreateProcessA, drvnsp);
HOOKAPI(BOOL HOOKFNC(DeleteFileA)(LPCSTR fileName), DeleteFileA, drvnsp);
HOOKAPI(HNDL HOOKFNC(FindFirstChangeNotificationA)(LPCSTR pathName, BOOL watchTree, DWORD filter), FindFirstChangeNotificationA, drvnsp);
HOOKAPI(HNDL HOOKFNC(FindFirstFileA)(LPCSTR fileName, WIN32_FIND_DATAA* pWFD), FindFirstFileA, drvnsp);
HOOKAPI(HNDL HOOKFNC(FindFirstFileExA)(LPCSTR fileName, FINDEX_INFO_LEVELS infoLevel, VOID* ffd, FINDEX_SEARCH_OPS searchOp, VOID* filter, DWORD flags), FindFirstFileExA, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetBinaryTypeA)(LPCSTR fileName, DWORD* fileType), GetBinaryTypeA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetCompressedFileSizeA)(LPCSTR fileName, DWORD* fileSizeHigh), GetCompressedFileSizeA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetCurrentDirectoryA)(DWORD bufLen, LPSTR  pBuf), GetCurrentDirectoryA, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetDiskFreeSpaceExA)(LPCSTR dirName, ULARGE_INTEGER* pUserFreeBytes, ULARGE_INTEGER* pTotlBytes, ULARGE_INTEGER* pTotlFreeBytes), GetDiskFreeSpaceExA, drvnsp);
HOOKAPI(UINT HOOKFNC(GetDriveTypeA)(LPCSTR rootPathName), GetDriveTypeA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetFileAttributesA)(LPCSTR fileName), GetFileAttributesA, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileAttributesExA)(LPCSTR fileName, GET_FILEEX_INFO_LEVELS infoLevel, VOID* fileInfo), GetFileAttributesExA, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileSecurityA)(LPCSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded), GetFileSecurityA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetFullPathNameA)(LPCSTR fileName, DWORD bufLen, LPSTR  path, LPSTR*  filePart), GetFullPathNameA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetLongPathNameA)(LPCSTR shortPath, LPSTR longPath, DWORD buflen), GetLongPathNameA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetModuleFileNameA)(HMODULE hModule, LPSTR fileName, DWORD size), GetModuleFileNameA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetShortPathNameA)(LPCSTR longPath, LPSTR shortPath, DWORD buflen), GetShortPathNameA, drvnsp);
HOOKAPI(HINS HOOKFNC(LoadLibraryA)(LPCSTR fileName), LoadLibraryA, drvnsp);
HOOKAPI(HINS HOOKFNC(LoadLibraryExA)(LPCSTR fileName, HANDLE hFile, DWORD flags), LoadLibraryExA, drvnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileA)(LPCSTR oldFileName, LPCSTR newFileName), MoveFileA, drvnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileExA)(LPCSTR oldFileName, LPCSTR newFileName, DWORD flags), MoveFileExA, drvnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileWithProgressA)(LPCSTR oldFileName, LPCSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags), MoveFileWithProgressA, drvnsp);
HOOKAPI(BOOL HOOKFNC(RemoveDirectoryA)(LPCSTR pathName), RemoveDirectoryA, drvnsp);
HOOKAPI(BOOL HOOKFNC(ReplaceFileA)(LPCSTR newFileName, LPCSTR oldFileName, LPCSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv), ReplaceFileA, drvnsp);
HOOKAPI(DWRD HOOKFNC(SearchPathA)(LPCSTR path, LPCSTR fileName, LPCSTR ext, DWORD buflen, LPSTR buffer, LPSTR* filePart), SearchPathA, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetCurrentDirectoryA)(LPCSTR  pathName), SetCurrentDirectoryA, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetFileAttributesA)(LPCSTR  fileName, DWORD fileAttrs), SetFileAttributesA, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetFileSecurityA)(LPCSTR  fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd), SetFileSecurityA, drvnsp);
//HOOKAPI(BOOL HOOKFNC(SetVolumeLabelA)(LPCSTR  rootPathName, LPCSTR  volumeName), SetVolumeLabelA, drvnsp);
#ifdef REDIRPRF
HOOKAPI(UINT HOOKFNC(GetPrivateProfileIntA)(LPCSTR  sect, LPCSTR  key, INT def, LPCSTR  iniFile), GetPrivateProfileIntA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileSectionA)(LPCSTR  sect, LPSTR  str, DWORD size, LPCSTR  iniFile), GetPrivateProfileSectionA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileSectionNamesA)(LPSTR  str, DWORD size, LPCSTR  iniFile), GetPrivateProfileSectionNamesA, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileStringA)(LPCSTR  sect, LPCSTR  key, LPCSTR  def, LPSTR  str, DWORD size, LPCSTR  iniFile), GetPrivateProfileStringA, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetPrivateProfileStructA)(LPCSTR  sect, LPCSTR  key, VOID* pStruct, UINT size, LPCSTR  iniFile), GetPrivateProfileStructA, drvnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileSectionA)(LPCSTR  sect, LPCSTR  str, LPCSTR  iniFile), WritePrivateProfileSectionA, drvnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileStringA)(LPCSTR  sect, LPCSTR  key, LPCSTR  str, LPCSTR  iniFile), WritePrivateProfileStringA, drvnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileStructA)(LPCSTR  sect, LPCSTR  key, VOID* pStruct, UINT size, LPCSTR  iniFile), WritePrivateProfileStructA, drvnsp);
#endif // REDIRPRF
#endif // _HOOKWFS9x

HOOKAPI(INT  HOOKFNC(GetExpandedNameW)(LPWSTR source, LPWSTR buffer), GetExpandedNameW, drvnsp);
HOOKAPI(INT  HOOKFNC(LZOpenFileW)(LPWSTR fileName, OFSTRUCT* OFStruct, WORD style), LZOpenFileW, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileVersionInfoW)(LPWSTR fileName, DWORD handle, DWORD len, VOID* data), GetFileVersionInfoW, drvnsp);
//HOOKAPI(DWRD HOOKFNC(GetFileVersionInfoSizeW)(LPWSTR fileName, DWORD* pHandle), GetFileVersionInfoSizeW, drvnsp);
HOOKAPI(BOOL HOOKFNC(DecryptFileW)(LPCWSTR fileName, DWORD resv), DecryptFileW, drvnsp);
HOOKAPI(BOOL HOOKFNC(EncryptFileW)(LPCWSTR fileName), EncryptFileW, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetEnvironmentVariableW)(LPCWSTR name, LPCWSTR value), SetEnvironmentVariableW, drvnsp);
HOOKAPI(BOOL HOOKFNC(CopyFileW)(LPCWSTR oldFileName, LPCWSTR newFileName, BOOL failIfExists), CopyFileW, drvnsp);
HOOKAPI(BOOL HOOKFNC(CopyFileExW)(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags), CopyFileExW, drvnsp);
HOOKAPI(BOOL HOOKFNC(CreateDirectoryW)(LPCWSTR pathName, SECURITY_ATTRIBUTES* sa), CreateDirectoryW, drvnsp);
HOOKAPI(BOOL HOOKFNC(CreateDirectoryExW)(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa), CreateDirectoryExW, drvnsp);
HOOKAPI(BOOL HOOKFNC(CreateProcessW)(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi), CreateProcessW, drvnsp);
HOOKAPI(BOOL HOOKFNC(DeleteFileW)(LPCWSTR fileName), DeleteFileW, drvnsp);
HOOKAPI(HNDL HOOKFNC(FindFirstChangeNotificationW)(LPCWSTR pathName, BOOL watchTree, DWORD filter), FindFirstChangeNotificationW, drvnsp);
HOOKAPI(HNDL HOOKFNC(FindFirstFileW)(LPCWSTR fileName, WIN32_FIND_DATAW* pWFD), FindFirstFileW, drvnsp);
HOOKAPI(HNDL HOOKFNC(FindFirstFileExW)(LPCWSTR fileName, FINDEX_INFO_LEVELS infoLevel, VOID* ffd, FINDEX_SEARCH_OPS searchOp, VOID* filter, DWORD flags), FindFirstFileExW, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetBinaryTypeW)(LPCWSTR fileName, DWORD* fileType), GetBinaryTypeW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetCompressedFileSizeW)(LPCWSTR fileName, DWORD* fileSizeHigh), GetCompressedFileSizeW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetCurrentDirectoryW)(DWORD bufLen, LPWSTR pBuf), GetCurrentDirectoryW, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetDiskFreeSpaceExW)(LPCWSTR dirName, ULARGE_INTEGER* pUserFreeBytes, ULARGE_INTEGER* pTotlBytes, ULARGE_INTEGER* pTotlFreeBytes), GetDiskFreeSpaceExW, drvnsp);
HOOKAPI(UINT HOOKFNC(GetDriveTypeW)(LPCWSTR rootPathName), GetDriveTypeW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetFileAttributesW)(LPCWSTR fileName), GetFileAttributesW, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileAttributesExW)(LPCWSTR fileName, GET_FILEEX_INFO_LEVELS infoLevel, VOID* fileInfo), GetFileAttributesExW, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetFileSecurityW)(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded), GetFileSecurityW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetFullPathNameW)(LPCWSTR fileName, DWORD bufLen, LPWSTR path, LPWSTR* filePart), GetFullPathNameW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetLongPathNameW)(LPCWSTR shortPath, LPWSTR longPath, DWORD buflen), GetLongPathNameW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetModuleFileNameW)(HMODULE hModule, LPWSTR fileName, DWORD size), GetModuleFileNameW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetShortPathNameW)(LPCWSTR longPath, LPWSTR shortPath, DWORD buflen), GetShortPathNameW, drvnsp);
HOOKAPI(HINS HOOKFNC(LoadLibraryW)(LPCWSTR fileName), LoadLibraryW, drvnsp);
HOOKAPI(HINS HOOKFNC(LoadLibraryExW)(LPCWSTR fileName, HANDLE hFile, DWORD flags), LoadLibraryExW, drvnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileW)(LPCWSTR oldFileName, LPCWSTR newFileName), MoveFileW, drvnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileExW)(LPCWSTR oldFileName, LPCWSTR newFileName, DWORD flags), MoveFileExW, drvnsp);
HOOKAPI(BOOL HOOKFNC(MoveFileWithProgressW)(LPCWSTR oldFileName, LPCWSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, DWORD flags), MoveFileWithProgressW, drvnsp);
HOOKAPI(BOOL HOOKFNC(RemoveDirectoryW)(LPCWSTR pathName), RemoveDirectoryW, drvnsp);
HOOKAPI(BOOL HOOKFNC(ReplaceFileW)(LPCWSTR newFileName, LPCWSTR oldFileName, LPCWSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv), ReplaceFileW, drvnsp);
HOOKAPI(DWRD HOOKFNC(SearchPathW)(LPCWSTR path, LPCWSTR fileName, LPCWSTR ext, DWORD buflen, LPWSTR buffer, LPWSTR* filePart), SearchPathW, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetCurrentDirectoryW)(LPCWSTR pathName), SetCurrentDirectoryW, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetFileAttributesW)(LPCWSTR fileName, DWORD fileAttrs), SetFileAttributesW, drvnsp);
HOOKAPI(BOOL HOOKFNC(SetFileSecurityW)(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd), SetFileSecurityW, drvnsp);
//HOOKAPI(BOOL HOOKFNC(SetVolumeLabelW)(LPCWSTR rootPathName, LPCWSTR volumeName), SetVolumeLabelW, drvnsp);

#ifdef REDIRPRF
HOOKAPI(UINT HOOKFNC(GetPrivateProfileIntW)(LPCWSTR sect, LPCWSTR key, INT def, LPCWSTR iniFile), GetPrivateProfileIntW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileSectionW)(LPCWSTR sect, LPWSTR str, DWORD size, LPCWSTR iniFile), GetPrivateProfileSectionW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileSectionNamesW)(LPWSTR str, DWORD size, LPCWSTR iniFile), GetPrivateProfileSectionNamesW, drvnsp);
HOOKAPI(DWRD HOOKFNC(GetPrivateProfileStringW)(LPCWSTR sect, LPCWSTR key, LPCWSTR def, LPWSTR str, DWORD size, LPCWSTR iniFile), GetPrivateProfileStringW, drvnsp);
HOOKAPI(BOOL HOOKFNC(GetPrivateProfileStructW)(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile), GetPrivateProfileStructW, drvnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileSectionW)(LPCWSTR sect, LPCWSTR str, LPCWSTR iniFile), WritePrivateProfileSectionW, drvnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileStringW)(LPCWSTR sect, LPCWSTR key, LPCWSTR str, LPCWSTR iniFile), WritePrivateProfileStringW, drvnsp);
HOOKAPI(BOOL HOOKFNC(WritePrivateProfileStructW)(LPCWSTR sect, LPCWSTR key, VOID* pStruct, UINT size, LPCWSTR iniFile), WritePrivateProfileStructW, drvnsp);
#endif // REDIRPRF
#endif // MERGEDRV

#ifndef MERGEDRV
#ifdef _TGTVista
#ifdef _HOOKWFS9x
HOOKAPI(BOOL HOOKFNC(CreateDirectoryTransactedA)(LPCSTR  tmpltDir, LPCSTR  pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction), CreateDirectoryTransactedA, drvnsp);
HOOKAPI(BOOL HOOKFNC(RemoveDirectoryTransactedA)(LPCSTR  pathName, HANDLE hTransaction), RemoveDirectoryTransactedA, drvnsp);
#endif
HOOKAPI(BOOL HOOKFNC(CreateDirectoryTransactedW)(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction), CreateDirectoryTransactedW, drvnsp);
HOOKAPI(BOOL HOOKFNC(RemoveDirectoryTransactedW)(LPCWSTR pathName, HANDLE hTransaction), RemoveDirectoryTransactedW, drvnsp);
#endif // _TGTVista
#endif // MERGEDRV

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
PVOID hookFunc[] =
{
	(PVOID)hookCloseHandle,
	(PVOID)hookCreateFileA,                    (PVOID)hookCreateFileW,
	(PVOID)hookCreateFileMappingA,             (PVOID)hookCreateFileMappingW,
	(PVOID)hookGetFileSize,
	(PVOID)hookMapViewOfFile,
	(PVOID)hookOpenFile,
	(PVOID)hookReadFile,
	(PVOID)hookUnmapViewOfFile,
	(PVOID)hookWriteFile,
	(PVOID)hookGetDiskFreeSpaceA,              (PVOID)hookGetDiskFreeSpaceW,
	(PVOID)hookGetLogicalDrives,
	(PVOID)hookGetLogicalDriveStringsA,        (PVOID)hookGetLogicalDriveStringsW,
	(PVOID)hookGetTempFileNameA,               (PVOID)hookGetTempFileNameW,
	(PVOID)hookGetVolumeInformationA,          (PVOID)hookGetVolumeInformationW,
	(PVOID)hookSetVolumeLabelA,                (PVOID)hookSetVolumeLabelW
#ifndef MERGEDRV
	(PVOID)hookGetExpandedNameA,               (PVOID)hookGetExpandedNameW,
	(PVOID)hookLZOpenFileA,                    (PVOID)hookLZOpenFileW,
	(PVOID)hookGetFileVersionInfoA,            (PVOID)hookGetFileVersionInfoW,
//	(PVOID)hookGetFileVersionInfoSizeA,        (PVOID)hookGetFileVersionInfoSizeW,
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
	(PVOID)hookCreateProcessA,                 (PVOID)hookCreateProcessW,
	(PVOID)hookDeleteFileA,                    (PVOID)hookDeleteFileW,
	(PVOID)hookFindFirstChangeNotificationA,   (PVOID)hookFindFirstChangeNotificationW,
	(PVOID)hookFindFirstFileA,                 (PVOID)hookFindFirstFileW,
	(PVOID)hookFindFirstFileExA,               (PVOID)hookFindFirstFileExW,
	(PVOID)hookGetBinaryTypeA,                 (PVOID)hookGetBinaryTypeW,
	(PVOID)hookGetCompressedFileSizeA,         (PVOID)hookGetCompressedFileSizeW,
	(PVOID)hookGetCurrentDirectoryA,           (PVOID)hookGetCurrentDirectoryW,
	(PVOID)hookGetDiskFreeSpaceExA,            (PVOID)hookGetDiskFreeSpaceExW,
	(PVOID)hookGetDriveTypeA,                  (PVOID)hookGetDriveTypeW,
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
	(PVOID)hookRemoveDirectoryA,               (PVOID)hookRemoveDirectoryW,
	(PVOID)hookReplaceFileA,                   (PVOID)hookReplaceFileW,
//#ifdef _LOGBUILD
	(PVOID)hookSearchPathA,                    (PVOID)hookSearchPathW,
//#else
//	(PVOID)NULL,                               (PVOID)NULL,
//#endif
	(PVOID)hookSetCurrentDirectoryA,           (PVOID)hookSetCurrentDirectoryW,
	(PVOID)hookSetFileAttributesA,             (PVOID)hookSetFileAttributesW
	(PVOID)hookSetFileSecurityA,               (PVOID)hookSetFileSecurityW,
//	(PVOID)hookSetVolumeLabelA,                (PVOID)hookSetVolumeLabelW,
	(PVOID)NULL,                               (PVOID)NULL,
	(PVOID)hookGetPrivateProfileIntA,          (PVOID)hookGetPrivateProfileIntW,
	(PVOID)hookGetPrivateProfileSectionA,      (PVOID)hookGetPrivateProfileSectionW,
	(PVOID)hookGetPrivateProfileSectionNamesA, (PVOID)hookGetPrivateProfileSectionNamesW,
	(PVOID)hookGetPrivateProfileStringA,       (PVOID)hookGetPrivateProfileStringW,
	(PVOID)hookGetPrivateProfileStructA,       (PVOID)hookGetPrivateProfileStructW,
	(PVOID)hookWritePrivateProfileSectionA,    (PVOID)hookWritePrivateProfileSectionW,
	(PVOID)hookWritePrivateProfileStringA,     (PVOID)hookWritePrivateProfileStringW,
	(PVOID)hookWritePrivateProfileStructA,     (PVOID)hookWritePrivateProfileStructW
#endif
};

PVOID* apifFunc[] =
{
	(PVOID*)&apifCloseHandle,
	(PVOID*)&apifCreateFileA,                    (PVOID*)&apifCreateFileW,
	(PVOID*)&apifCreateFileMappingA,             (PVOID*)&apifCreateFileMappingW,
	(PVOID*)&apifGetFileSize,
	(PVOID*)&apifMapViewOfFile,
	(PVOID*)&apifOpenFile,
	(PVOID*)&apifReadFile,
	(PVOID*)&apifUnmapViewOfFile,
	(PVOID*)&apifWriteFile,
	(PVOID*)&apifGetDiskFreeSpaceA,              (PVOID*)&apifGetDiskFreeSpaceW,
	(PVOID*)&apifGetLogicalDrives,
	(PVOID*)&apifGetLogicalDriveStringsA,        (PVOID*)&apifGetLogicalDriveStringsW,
	(PVOID*)&apifGetTempFileNameA,               (PVOID*)&apifGetTempFileNameW,
	(PVOID*)&apifGetVolumeInformationA,          (PVOID*)&apifGetVolumeInformationW,
	(PVOID*)&apifSetVolumeLabelA,                (PVOID*)&apifSetVolumeLabelW
#ifndef MERGEDRV
	(PVOID*)&apifGetExpandedNameA,               (PVOID*)&apifGetExpandedNameW,
	(PVOID*)&apifLZOpenFileA,                    (PVOID*)&apifLZOpenFileW,
	(PVOID*)&apifGetFileVersionInfoA,            (PVOID*)&apifGetFileVersionInfoW,
//	(PVOID*)&apifGetFileVersionInfoSizeA,        (PVOID*)&apifGetFileVersionInfoSizeW,
	(PVOID*)NULL,                                (PVOID*)NULL,
	(PVOID*)&apifDecryptFileA,                   (PVOID*)&apifDecryptFileW,
	(PVOID*)&apifEncryptFileA,                   (PVOID*)&apifEncryptFileW,
	(PVOID*)&apifSetEnvironmentVariableA,        (PVOID*)&apifSetEnvironmentVariableW,
	(PVOID*)&apif_lopen,
	(PVOID*)&apif_lcreat,
	(PVOID*)&apifCopyFileA,                      (PVOID*)&apifCopyFileW,
	(PVOID*)&apifCopyFileExA,                    (PVOID*)&apifCopyFileExW,
	(PVOID*)&apifCreateDirectoryA,               (PVOID*)&apifCreateDirectoryW,
	(PVOID*)&apifCreateDirectoryExA,             (PVOID*)&apifCreateDirectoryExW,
	(PVOID*)&apifCreateProcessA,                 (PVOID*)&apifCreateProcessW,
	(PVOID*)&apifDeleteFileA,                    (PVOID*)&apifDeleteFileW,
	(PVOID*)&apifFindFirstChangeNotificationA,   (PVOID*)&apifFindFirstChangeNotificationW,
	(PVOID*)&apifFindFirstFileA,                 (PVOID*)&apifFindFirstFileW,
	(PVOID*)&apifFindFirstFileExA,               (PVOID*)&apifFindFirstFileExW,
	(PVOID*)&apifGetBinaryTypeA,                 (PVOID*)&apifGetBinaryTypeW,
	(PVOID*)&apifGetCompressedFileSizeA,         (PVOID*)&apifGetCompressedFileSizeW,
	(PVOID*)&apifGetCurrentDirectoryA,           (PVOID*)&apifGetCurrentDirectoryW,
	(PVOID*)&apifGetDiskFreeSpaceExA,            (PVOID*)&apifGetDiskFreeSpaceExW,
	(PVOID*)&apifGetDriveTypeA,                  (PVOID*)&apifGetDriveTypeW,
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
	(PVOID*)&apifRemoveDirectoryA,               (PVOID*)&apifRemoveDirectoryW,
	(PVOID*)&apifReplaceFileA,                   (PVOID*)&apifReplaceFileW,
//#ifdef _LOGBUILD
//	(PVOID*)&apifSearchPathA,                    (PVOID*)&apifSearchPathW,
//#else
//	(PVOID*)NULL,                                (PVOID*)NULL,
//#endif
	(PVOID*)&apifSetCurrentDirectoryA,           (PVOID*)&apifSetCurrentDirectoryW,
	(PVOID*)&apifSetFileAttributesA,             (PVOID*)&apifSetFileAttributesW
	(PVOID*)&apifSetFileSecurityA,               (PVOID*)&apifSetFileSecurityW,
//	(PVOID*)&apifSetVolumeLabelA,                (PVOID*)&apifSetVolumeLabelW,
	(PVOID*)NULL,                                (PVOID*)NULL,
	(PVOID*)&apifGetPrivateProfileIntA,          (PVOID*)&apifGetPrivateProfileIntW,
	(PVOID*)&apifGetPrivateProfileSectionA,      (PVOID*)&apifGetPrivateProfileSectionW,
	(PVOID*)&apifGetPrivateProfileSectionNamesA, (PVOID*)&apifGetPrivateProfileSectionNamesW,
	(PVOID*)&apifGetPrivateProfileStringA,       (PVOID*)&apifGetPrivateProfileStringW,
	(PVOID*)&apifGetPrivateProfileStructA,       (PVOID*)&apifGetPrivateProfileStructW,
	(PVOID*)&apifWritePrivateProfileSectionA,    (PVOID*)&apifWritePrivateProfileSectionW,
	(PVOID*)&apifWritePrivateProfileStringA,     (PVOID*)&apifWritePrivateProfileStringW,
	(PVOID*)&apifWritePrivateProfileStructA,     (PVOID*)&apifWritePrivateProfileStructW
#endif
};
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct CryptDrive
{
	char      drive;
	bool      ennames;
	UINT      drivetype;
	UINT      crypttype;
	DWORD     serialno;
	astring   pathA;
	wstring   pathW;
	astring   passwordA;
	wstring   passwordW;
	astring   volumeA;
	wstring   volumeW;
	astring   curdirA;
	wstring   curdirW;
#ifdef DRVVIRTS
	bool      virtdir;
	bool      virtro;
	DWORD     virtsz;
	fakeDirIt virtIt;
#endif
};

typedef std::list<CryptDrive>                  drives;
typedef std::list<CryptDrive>::iterator        driveIt;
typedef std::list<CryptDrive>::const_iterator cdriveIt;

// ----------------------------------------------------------------------------
struct CryptFile
{
	CryptFile() { hOpen = hMap = NULL; pMap = pMem = NULL; mAcc = mOff = mNum = 0; };

	HANDLE  hOpen; //handle of the opened file
	HANDLE  hMap;  // a map of the opened file (really need a list of these per hOpen)
	VOID*   pMap;  // view into the map (really need a list of these per hMap)
	VOID*   pMem;  // crypto memory buffer equivalent of pMap
	DWORD   mAcc;  // view's access type into the map
	DWORD   mOff;  // view's file offset into the map
	DWORD   mNum;  // view's size into the map
	driveIt iDrive;
};

// ----------------------------------------------------------------------------
class files : public std::list<CryptFile>
{
public:
	typedef std::list<CryptFile>::iterator fileIt;

	// ------------------------------------------------------------------------
	void AddOpen(HANDLE hHandle, driveIt& dIt)
	{
		CryptFile  f;
		f.hOpen  = hHandle;
		f.iDrive = dIt;
		PushBack(f);
	}

	// ------------------------------------------------------------------------
	bool FindOpen(HANDLE hHandle, fileIt& rIt)
	{
		Lock();

		fileIt fIt;
		fileIt eIt = end();
		bool   fnd = false;

		for( fIt = begin(); fIt != eIt; ++fIt )
		{
			fnd = fIt->hOpen == hHandle;
			if( fnd ) break;
		}

		Unlock();

		rIt =  fnd ? fIt : eIt;
		return fnd;
	}

	// ------------------------------------------------------------------------
	bool FindMap(HANDLE hHandle, fileIt& rIt)
	{
		Lock();

		fileIt fIt;
		fileIt eIt = end();
		bool   fnd = false;

		for( fIt = begin(); fIt != eIt; ++fIt )
		{
			fnd = fIt->hMap == hHandle;
			if( fnd ) break;
		}

		Unlock();

		rIt =  fnd ? fIt : eIt;
		return fnd;
	}

	// ------------------------------------------------------------------------
	bool FindMap(LPCVOID pMap, fileIt& rIt)
	{
		Lock();

		fileIt fIt;
		fileIt eIt = end();
		bool   fnd = false;

		for( fIt = begin(); fIt != eIt; ++fIt )
		{
			fnd = fIt->pMap == pMap || fIt->pMem == pMap;
			if( fnd ) break;
		}

		Unlock();

		rIt =  fnd ? fIt : eIt;
		return fnd;
	}

	// ------------------------------------------------------------------------
	void Erase(fileIt& it)
	{
		Lock();
		erase(it);
		Unlock();
	}

	// ------------------------------------------------------------------------
	void PushBack(const CryptFile& f)
	{
		Lock();
		push_back(f);
		Unlock();
	}

#ifdef USELOCK
private:
	// ------------------------------------------------------------------------
	inline void Lock()
	{
		lock.Lock();
	}

	// ------------------------------------------------------------------------
	inline void Unlock()
	{
		lock.Unlock();
	}

	utl::CritSect lock;
#else
	inline void Lock  () {}
	inline void Unlock() {}
#endif
};

typedef files::fileIt fileIt;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define SECTMAIN "CryptoDrive"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CheckMyDrive(LPCSTR  fileName, LPSTR  fullPath, driveIt& dIt, LPCSTR function);
bool CheckMyDrive(LPCWSTR fileName, LPWSTR fullPath, driveIt& dIt, LPCSTR function);

void CryptInit();
void CryptIt(LPCSTR  fileName, driveIt& dIt, bool encrypt);
void CryptIt(LPCWSTR fileName, driveIt& dIt, bool encrypt);
bool CryptIt(HANDLE  hFile,    driveIt& dIt, bool encrypt, bool virtFile);

void    CryptBuf(void*  buf, int buflen, int filpos, const void* pwd, int pwdlen, int type, bool encrypt);
void    CryptDir(void*  buf, int buflen, int filpos, const void* pwd, int pwdlen,           bool encrypt);
astring CryptHex(LPSTR  str,                         const void* pwd, int pwdlen, int type, bool encrypt);
wstring CryptHex(LPWSTR str,                         const void* pwd, int pwdlen, int type, bool encrypt);

INT_PTR CALLBACK PwdProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// ----------------------------------------------------------------------------
bool     gFakeDrvs = false;
bool     gEncrypts = false;
char     gCurDrv   = '?';
drives   gDrives;
driveIt  gDriveBegIt, gDriveEndIt;
files    gFiles;

#ifdef DRVVIRTS
fakeDirs gVirtDs;
#endif

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, astring& name, astrings& log)
{
	CHAR msg[1024], *yes = "yes", *no = "no", *dtype, *etype;

	name = "Fake drives";

	_snprintf(msg, SIZEOF(msg), "   Use:               %s", gFakeDrvs && gDrives.size() > 0 ? yes : no);
	log.push_back(msg);

	for( driveIt it = gDrives.begin(); it != gDrives.end(); ++it )
	{
		switch( it->drivetype )
		{
		case 2:  dtype = "removable"; break;
		case 3:  dtype = "fixed";     break;
		case 4:  dtype = "remote";    break;
		case 5:  dtype = "cdrom";     break;
		case 6:  dtype = "ramdisk";   break;
		default: dtype = "invalid";   break;
		}

		switch( it->crypttype )
		{
		case 0:  etype = "none";       break;
		case 1:  etype = "simple xor"; break;
		case 2:  etype = "RCA RS4";    break;
		case 3:  etype = "Rijndael";   break;
		default: etype = "invalid";    break;
		}

		_snprintf(msg, SIZEOF(msg), "   Drive %c:",                  it->drive);
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "     Path:            %s",      it->pathA.size() ? it->pathA.c_str() : "<none given>");
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "     Drive type:      %d (%s)", (int)it->drivetype, dtype);
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "     Volume name:     %s",      it->volumeA.size() ? it->volumeA.c_str() : "<none given>");
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "     Serial number:   %lu",     it->serialno);
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "     Encryption type: %d (%s)", (int)it->crypttype, etype);
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "     Password:        %s",      it->passwordA.size() ? "<given>" : "<none given>");
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "     Encrypt names:   %s",      it->ennames ? yes : no);
		log.push_back(msg);
#ifdef DRVVIRTS
		_snprintf(msg, SIZEOF(msg), "     Virtualized:     %s",      it->virtdir ? yes : no);
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "       Read-only:     %s",      it->virtro  ? yes : no);
		log.push_back(msg);
		_snprintf(msg, SIZEOF(msg), "        Size(MB):     %lu",     it->virtsz);
		log.push_back(msg);
#endif

		if( it->pathA[it->pathA.size()-1] ==  '\\' )
			it->pathA[it->pathA.size()-1] =   '\0';
		if( it->pathW[it->pathW.size()-1] == L'\\' )
			it->pathW[it->pathW.size()-1] =  L'\0';
	}

	log.push_back("\r\n");
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, wstring& name, wstrings& log)
{
#ifdef BASICLOG
	WCHAR msg[1024], *yes = L"yes", *no = L"no", *dtype, *etype;

	name = L"Fake drives";

	_snwprintf(msg, SIZEOF(msg), L"   Use:               %s", gFakeDrvs && gDrives.size() > 0 ? yes : no);
	log.push_back(msg);
#endif

	for( driveIt it = gDrives.begin(); it != gDrives.end(); ++it )
	{
#ifdef BASICLOG
		switch( it->drivetype )
		{
		case 2:  dtype = L"removable"; break;
		case 3:  dtype = L"fixed";     break;
		case 4:  dtype = L"remote";    break;
		case 5:  dtype = L"cdrom";     break;
		case 6:  dtype = L"ramdisk";   break;
		default: dtype = L"invalid";   break;
		}

		switch( it->crypttype )
		{
		case 0:  etype = L"none";       break;
		case 1:  etype = L"simple xor"; break;
		case 2:  etype = L"RCA RS4";    break;
		case 3:  etype = L"Rijndael";   break;
		default: etype = L"invalid";    break;
		}

		_snwprintf(msg, SIZEOF(msg), L"   Drive %c:",                  it->drive);
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"     Path:            %s",      it->pathA.size() ? it->pathA.c_str() : "<none given>");
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"     Drive type:      %d (%s)", (int)it->drivetype, dtype);
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"     Volume name:     %s",      it->volumeA.size() ? it->volumeA.c_str() : "<none given>");
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"     Serial number:   %lu",     it->serialno);
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"     Encryption type: %d (%s)", (int)it->crypttype, etype);
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"     Password:        %s",      it->passwordA.size() ? "<given>" : "<none given>");
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"     Encrypt names:   %s",      it->ennames ? yes : no);
		log.push_back(msg);
#ifdef DRVVIRTS
		_snwprintf(msg, SIZEOF(msg), L"     Virtualized:     %s",      it->virtdir ? yes : no);
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"       Read-only:     %s",      it->virtro  ? yes : no);
		log.push_back(msg);
		_snwprintf(msg, SIZEOF(msg), L"        Size(MB):     %lu",     it->virtsz);
		log.push_back(msg);
#endif
#endif
		if( it->pathA[it->pathA.size()-1] ==  '\\' )
			it->pathA[it->pathA.size()-1] =   '\0';
		if( it->pathW[it->pathW.size()-1] == L'\\' )
			it->pathW[it->pathW.size()-1] =  L'\0';
	}

#ifdef BASICLOG
	log.push_back(L"\r\n");
#endif
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
void HookAPIs(bool winNT, bool init)
{
	if( init )
	{
		gFakeDrvs = gPipeData.drvFakes;

		CryptInit();
	}

	if( !gFakeDrvs )      return;
	if( !gDrives.size() ) return;

#ifdef _USEJPEMCH
	JPEHookDrive(hookFunc, apifFunc);
	return;
#endif // _USEJPEMCH

	#ifdef _HOOKWFS9x
	KERHKMD(GetDiskFreeSpaceA, NULL, true, init);
	KERHKMD(GetLogicalDriveStringsA, NULL, true, init);
	KERHKMD(GetTempFileNameA, NULL, true, init);
	KERHKMD(GetVolumeInformationA, NULL, true, init);
	KERHKMD(SetVolumeLabelA, NULL, true, init);
	#endif // _HOOKWFS9x

	KERHKMD(GetLogicalDrives, NULL, true, init);

#ifndef MERGEDRV
	#ifdef _HOOKWFS9x
	KERHKMD(_lopen, NULL, true, init);
	KERHKMD(_lcreat, NULL, true, init);
	KERHKMD(CopyFileA, NULL, true, init);
	KERHKMD(CreateDirectoryA, NULL, true, init);
	KERHKMD(CreateDirectoryExA, NULL, true, init);
	KERHKMD(CreateFileA, NULL, true, init);
	KERHKMD(CreateProcessA, NULL, true, init);
	KERHKMD(DeleteFileA, NULL, true, init);
	KERHKMD(FindFirstChangeNotificationA, NULL, true, init);
	KERHKMD(FindFirstFileA, NULL, true, init);
	KERHKMD(GetCurrentDirectoryA, NULL, true, init);
	KERHKMD(GetDiskFreeSpaceExA, NULL, true, init);
	KERHKMD(GetDriveTypeA, NULL, true, init);
	LZWHKMD(GetExpandedNameA, NULL, true, init);
	KERHKMD(GetFileAttributesA, NULL, true, init);
	KERHKMD(GetFileAttributesExA, NULL, true, init);
	VERHKMD(GetFileVersionInfoA, NULL, true, init);
//	VERHKMD(GetFileVersionInfoSizeA, NULL, true, init);
	KERHKMD(GetFullPathNameA, NULL, true, init);
	KERHKMD(GetLongPathNameA, NULL, true, init);
	KERHKMD(GetModuleFileNameA, NULL, true, init);
	KERHKMD(GetShortPathNameA, NULL, true, init);
	KERHKMD(LoadLibraryA, NULL, true, init);
	KERHKMD(LoadLibraryExA, NULL, true, init);
	LZWHKMD(LZOpenFileA, NULL, true, init);
	KERHKMD(MoveFileA, NULL, true, init);
	KERHKMD(OpenFile, NULL, true, init);
	KERHKMD(RemoveDirectoryA, NULL, true, init);
	KERHKMD(SearchPathA, NULL, true, init);
	KERHKMD(SetCurrentDirectoryA, NULL, true, init);
	KERHKMD(SetEnvironmentVariableA, NULL, true, init);
	KERHKMD(SetFileAttributesA, NULL, true, init);
//	KERHKMD(SetVolumeLabelA, NULL, true, init);
	#ifdef REDIRPRF
	KERHKMD(GetPrivateProfileIntA, NULL, true, init);
	KERHKMD(GetPrivateProfileSectionA, NULL, true, init);
	KERHKMD(GetPrivateProfileSectionNamesA, NULL, true, init);
	KERHKMD(GetPrivateProfileStringA, NULL, true, init);
	KERHKMD(GetPrivateProfileStructA, NULL, true, init);
	KERHKMD(WritePrivateProfileSectionA, NULL, true, init);
	KERHKMD(WritePrivateProfileStringA, NULL, true, init);
	KERHKMD(WritePrivateProfileStructA, NULL, true, init);
	#endif // REDIRPRF
	#endif // _HOOKWFS9x
#endif // MERGEDRV

	if( winNT )
	{
		KERHKMD(CreateFileW, NULL, true, init);
		KERHKMD(GetDiskFreeSpaceW, NULL, true, init);
		KERHKMD(GetLogicalDriveStringsW, NULL, true, init);
		KERHKMD(GetTempFileNameW, NULL, true, init);
		KERHKMD(GetVolumeInformationW, NULL, true, init);
		KERHKMD(SetVolumeLabelW, NULL, true, init);

#ifndef MERGEDRV
		#ifdef _HOOKWFS9x
		KERHKMD(CopyFileExA, NULL, true, init);
		ADVHKMD(DecryptFileA, NULL, true, init);
		ADVHKMD(EncryptFileA, NULL, true, init);
		KERHKMD(FindFirstFileExA, NULL, true, init);
		KERHKMD(GetBinaryTypeA, NULL, true, init);
		KERHKMD(GetCompressedFileSizeA, NULL, true, init);
		ADVHKMD(GetFileSecurityA, NULL, true, init);
		KERHKMD(MoveFileExA, NULL, true, init);
		KERHKMD(MoveFileWithProgressA, NULL, true, init);
		KERHKMD(ReplaceFileA, NULL, true, init);
		ADVHKMD(SetFileSecurityA, NULL, true, init);
		#endif // _HOOKWFS9x

		KERHKMD(CopyFileW, NULL, true, init);
		KERHKMD(CopyFileExW, NULL, true, init);
		KERHKMD(CreateDirectoryW, NULL, true, init);
		KERHKMD(CreateDirectoryExW, NULL, true, init);
		KERHKMD(CreateProcessW, NULL, true, init);
		ADVHKMD(DecryptFileW, NULL, true, init);
		KERHKMD(DeleteFileW, NULL, true, init);
		ADVHKMD(EncryptFileW, NULL, true, init);
		KERHKMD(FindFirstChangeNotificationW, NULL, true, init);
		KERHKMD(FindFirstFileW, NULL, true, init);
		KERHKMD(FindFirstFileExW, NULL, true, init);
		KERHKMD(GetBinaryTypeW, NULL, true, init);
		KERHKMD(GetCompressedFileSizeW, NULL, true, init);
		KERHKMD(GetCurrentDirectoryW, NULL, true, init);
		KERHKMD(GetDiskFreeSpaceExW, NULL, true, init);
		KERHKMD(GetDriveTypeW, NULL, true, init);
		LZWHKMD(GetExpandedNameW, NULL, true, init);
		KERHKMD(GetFileAttributesW, NULL, true, init);
		KERHKMD(GetFileAttributesExW, NULL, true, init);
		ADVHKMD(GetFileSecurityW, NULL, true, init);
		VERHKMD(GetFileVersionInfoW, NULL, true, init);
//		VERHKMD(GetFileVersionInfoSizeW, NULL, true, init);
		KERHKMD(GetFullPathNameW, NULL, true, init);
		KERHKMD(GetLongPathNameW, NULL, true, init);
		KERHKMD(GetModuleFileNameW, NULL, true, init);
		KERHKMD(GetShortPathNameW, NULL, true, init);
		KERHKMD(LoadLibraryW, NULL, true, init);
		KERHKMD(LoadLibraryExW, NULL, true, init);
		LZWHKMD(LZOpenFileW, NULL, true, init);
		KERHKMD(MoveFileW, NULL, true, init);
		KERHKMD(MoveFileExW, NULL, true, init);
		KERHKMD(MoveFileWithProgressW, NULL, true, init);
		KERHKMD(RemoveDirectoryW, NULL, true, init);
		KERHKMD(ReplaceFileW, NULL, true, init);
		KERHKMD(SearchPathW, NULL, true, init);
		KERHKMD(SetCurrentDirectoryW, NULL, true, init);
		KERHKMD(SetEnvironmentVariableW, NULL, true, init);
		KERHKMD(SetFileAttributesW, NULL, true, init);
		ADVHKMD(SetFileSecurityW, NULL, true, init);
//		KERHKMD(SetVolumeLabelW, NULL, true, init);

		#ifdef REDIRPRF
		KERHKMD(GetPrivateProfileIntW, NULL, true, init);
		KERHKMD(GetPrivateProfileSectionW, NULL, true, init);
		KERHKMD(GetPrivateProfileSectionNamesW, NULL, true, init);
		KERHKMD(GetPrivateProfileStringW, NULL, true, init);
		KERHKMD(GetPrivateProfileStructW, NULL, true, init);
		KERHKMD(WritePrivateProfileSectionW, NULL, true, init);
		KERHKMD(WritePrivateProfileStringW, NULL, true, init);
		KERHKMD(WritePrivateProfileStructW, NULL, true, init);
		#endif // REDIRPRF
#endif // MERGEDRV
	}

#ifndef MERGEDRV
	#ifdef _TGTVista
	#ifdef _HOOKWFS9x
	KERHKMD(CreateDirectoryTransactedA, NULL, true, init);
	KERHKMD(RemoveDirectoryTransactedA, NULL, true, init);
	#endif // _HOOKWFS9x
	KERHKMD(CreateDirectoryTransactedW, NULL, true, init);
	KERHKMD(RemoveDirectoryTransactedW, NULL, true, init);
	#endif // _TGTVista
#endif // MERGEDRV

	if( gEncrypts )
	{
		#ifdef _HOOKWFS9x
		KERHKMD(CreateFileMappingA, NULL, true, init);
		#endif // _HOOKWFS9x
		KERHKMD(CloseHandle, NULL, true, init);
		KERHKMD(MapViewOfFile, NULL, true, init);
		KERHKMD(ReadFile, NULL, true, init);
		KERHKMD(ReadFileEx, NULL, true, init);
		KERHKMD(UnmapViewOfFile, NULL, true, init);
		KERHKMD(WriteFile, NULL, true, init);

#ifdef DRVVIRTS
		KERHKMD(CancelIo, NULL, true, init);
		KERHKMD(DeviceIoControl, NULL, true, init);
		KERHKMD(DuplicateHandle, NULL, true, init);
		KERHKMD(FindClose, NULL, true, init);
		KERHKMD(FlushFileBuffers, NULL, true, init);
		KERHKMD(GetFileInformationByHandle, NULL, true, init);
		KERHKMD(GetFileSize, NULL, true, init);
		KERHKMD(GetFileTime, NULL, true, init);
		KERHKMD(GetFileType, NULL, true, init);
		KERHKMD(LockFile, NULL, true, init);
		KERHKMD(LockFileEx, NULL, true, init);
		KERHKMD(SetFilePointer, NULL, true, init);
		KERHKMD(SetFilePointerEx, NULL, true, init);
		#ifdef _HOOKWFS9x
		KERHKMD(FindNextFileA, NULL, true, init);
		#endif // _HOOKWFS9x
#endif // DRVVIRTS

		if( winNT )
		{
			KERHKMD(CreateFileMappingW, NULL, true, init);
#ifdef DRVVIRTS
			KERHKMD(CreateIoCompletionPort, NULL, true, init);
			KERHKMD(FindNextFileW, NULL, true, init);
			KERHKMD(GetFileSizeEx, NULL, true, init);
			KERHKMD(ReadDirectoryChangesW, NULL, true, init);
			SHLHKMD(SHChangeNotifyRegister, NULL, true, init);
#endif // DRVVIRTS
		}
	}
}

// ----------------------------------------------------------------------------
void UnHookAPIs(bool winNT)
{
	if( !gFakeDrvs )      return;
	if( !gDrives.size() ) return;

#ifdef _USEJPEMCH
//	JPEUnhookDrive(apifFunc);
	return;
#endif // _USEJPEMCH

	#ifdef _HOOKWFS9x
	HOOKEND(GetDiskFreeSpaceA);
	HOOKEND(GetLogicalDriveStringsA);
	HOOKEND(GetTempFileNameA);
	HOOKEND(GetVolumeInformationA);
	HOOKEND(SetVolumeLabelA);
	#endif // _HOOKWFS9x

	HOOKEND(GetLogicalDrives);

#ifndef MERGEDRV
	#ifdef _HOOKWFS9x
	HOOKEND(_lopen);
	HOOKEND(_lcreat);
	HOOKEND(CopyFileA);
	HOOKEND(CreateDirectoryA);
	HOOKEND(CreateDirectoryExA);
	HOOKEND(CreateFileA);
	HOOKEND(CreateProcessA);
	HOOKEND(DeleteFileA);
	HOOKEND(FindFirstChangeNotificationA);
	HOOKEND(FindFirstFileA);
	HOOKEND(GetCurrentDirectoryA);
	HOOKEND(GetDiskFreeSpaceExA);
	HOOKEND(GetDriveTypeA);
	HOOKEND(GetExpandedNameA);
	HOOKEND(GetFileAttributesA);
	HOOKEND(GetFileAttributesExA);
	HOOKEND(GetFileVersionInfoA);
//	HOOKEND(GetFileVersionInfoSizeA);
	HOOKEND(GetFullPathNameA);
	HOOKEND(GetLongPathNameA);
	HOOKEND(GetModuleFileNameA);
	HOOKEND(GetShortPathNameA);
	HOOKEND(LoadLibraryA);
	HOOKEND(LoadLibraryExA);
	HOOKEND(LZOpenFileA);
	HOOKEND(MoveFileA);
	HOOKEND(OpenFile);
	HOOKEND(RemoveDirectoryA);
	HOOKEND(SearchPathA);
	HOOKEND(SetCurrentDirectoryA);
	HOOKEND(SetEnvironmentVariableA);
	HOOKEND(SetFileAttributesA);
//	HOOKEND(SetVolumeLabelA);
	#ifdef REDIRPRF
	HOOKEND(GetPrivateProfileIntA);
	HOOKEND(GetPrivateProfileSectionA);
	HOOKEND(GetPrivateProfileSectionNamesA);
	HOOKEND(GetPrivateProfileStringA);
	HOOKEND(GetPrivateProfileStructA);
	HOOKEND(WritePrivateProfileSectionA);
	HOOKEND(WritePrivateProfileStringA);
	HOOKEND(WritePrivateProfileStructA);
	#endif // REDIRPRF
	#endif // _HOOKWFS9x
#endif // MERGEDRV

	if( winNT )
	{
		HOOKEND(CreateFileW);
		HOOKEND(GetDiskFreeSpaceW);
		HOOKEND(GetLogicalDriveStringsW);
		HOOKEND(GetTempFileNameW);
		HOOKEND(GetVolumeInformationW);
		HOOKEND(SetVolumeLabelW);

#ifndef MERGEDRV
		#ifdef _HOOKWFS9x
		HOOKEND(CopyFileExA);
		HOOKEND(DecryptFileA);
		HOOKEND(EncryptFileA);
		HOOKEND(FindFirstFileExA);
		HOOKEND(GetBinaryTypeA);
		HOOKEND(GetCompressedFileSizeA);
		HOOKEND(GetFileSecurityA);
		HOOKEND(MoveFileExA);
		HOOKEND(MoveFileWithProgressA);
		HOOKEND(ReplaceFileA);
		HOOKEND(SetFileSecurityA);
		#endif // _HOOKWFS9x

		HOOKEND(CopyFileW);
		HOOKEND(CopyFileExW);
		HOOKEND(CreateDirectoryW);
		HOOKEND(CreateDirectoryExW);
		HOOKEND(CreateProcessW);
		HOOKEND(DecryptFileW);
		HOOKEND(DeleteFileW);
		HOOKEND(EncryptFileW);
		HOOKEND(FindFirstChangeNotificationW);
		HOOKEND(FindFirstFileW);
		HOOKEND(FindFirstFileExW);
		HOOKEND(GetBinaryTypeW);
		HOOKEND(GetCompressedFileSizeW);
		HOOKEND(GetCurrentDirectoryW);
		HOOKEND(GetDiskFreeSpaceExW);
		HOOKEND(GetDriveTypeW);
		HOOKEND(GetExpandedNameW);
		HOOKEND(GetFileAttributesW);
		HOOKEND(GetFileAttributesExW);
		HOOKEND(GetFileSecurityW);
		HOOKEND(GetFileVersionInfoW);
//		HOOKEND(GetFileVersionInfoSizeW);
		HOOKEND(GetFullPathNameW);
		HOOKEND(GetLongPathNameW);
		HOOKEND(GetModuleFileNameW);
		HOOKEND(GetShortPathNameW);
		HOOKEND(LoadLibraryW);
		HOOKEND(LoadLibraryExW);
		HOOKEND(LZOpenFileW);
		HOOKEND(MoveFileW);
		HOOKEND(MoveFileExW);
		HOOKEND(MoveFileWithProgressW);
		HOOKEND(RemoveDirectoryW);
		HOOKEND(ReplaceFileW);
		HOOKEND(SearchPathW);
		HOOKEND(SetCurrentDirectoryW);
		HOOKEND(SetEnvironmentVariableW);
		HOOKEND(SetFileAttributesW);
		HOOKEND(SetFileSecurityW);
//		HOOKEND(SetVolumeLabelW);

		#ifdef REDIRPRF
		HOOKEND(GetPrivateProfileIntW);
		HOOKEND(GetPrivateProfileSectionW);
		HOOKEND(GetPrivateProfileSectionNamesW);
		HOOKEND(GetPrivateProfileStringW);
		HOOKEND(GetPrivateProfileStructW);
		HOOKEND(WritePrivateProfileSectionW);
		HOOKEND(WritePrivateProfileStringW);
		HOOKEND(WritePrivateProfileStructW);
		#endif // REDIRPRF
#endif // MERGEDRV
	}

#ifndef MERGEDRV
	#ifdef _TGTVista
	HOOKEND(CreateDirectoryTransactedA);
	HOOKEND(CreateDirectoryTransactedW);
	HOOKEND(RemoveDirectoryTransactedA);
	HOOKEND(RemoveDirectoryTransactedW);
	#endif // _TGTVista
#endif // MERGEDRV

	if( gEncrypts )
	{
		#ifdef _HOOKWFS9x
		HOOKEND(CreateFileMappingA);
		#endif
		HOOKEND(CloseHandle);
		HOOKEND(MapViewOfFile);
		HOOKEND(ReadFile);
		HOOKEND(ReadFileEx);
		HOOKEND(UnmapViewOfFile);
		HOOKEND(WriteFile);

#ifdef DRVVIRTS
		HOOKEND(CancelIo);
		HOOKEND(DeviceIoControl);
		HOOKEND(DuplicateHandle);
		HOOKEND(FindClose);
		HOOKEND(FlushFileBuffers);
		HOOKEND(GetFileInformationByHandle);
		HOOKEND(GetFileSize);
		HOOKEND(GetFileTime);
		HOOKEND(GetFileType);
		HOOKEND(LockFile);
		HOOKEND(LockFileEx);
		HOOKEND(SetFilePointer);
		HOOKEND(SetFilePointerEx);
		#ifdef _HOOKWFS9x
		HOOKEND(FindNextFileA);
		#endif // _HOOKWFS9x
#endif // DRVVIRTS

		if( winNT )
		{
			HOOKEND(CreateFileMappingW);
#ifdef DRVVIRTS
			HOOKEND(CreateIoCompletionPort);
			HOOKEND(FindNextFileW);
			HOOKEND(GetFileSizeEx);
			HOOKEND(ReadDirectoryChangesW);
			HOOKEND(SHChangeNotifyRegister);
#endif // DRVVIRTS
		}
	}
}

#ifdef TLSBYPASS
// ----------------------------------------------------------------------------
inline void TLSInit()
{
	if( gDrives.size() )
		gByPassDrv.Init(0);
}

// ----------------------------------------------------------------------------
inline void TLSDeInit()
{
	if( gDrives.size() )
		gByPassDrv.DeInit(0);
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookCancelIo(HANDLE hFile)
{
	if( gCallSyst || gByPassDrv )
		return apifCancelIo(hFile);

	GetCaller();
	BEGSERIALIZE(szCancelIo, hookCancelIo);
	LOGWFS(szCancelIo, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = TRUE;
		err = 0;
	}
	else
	{
		ByPassDrvBeg();
		ret = apifCancelIo(hFile);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szCancelIo);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCloseHandle(HANDLE hObject)
{
	if( gCallSyst || gByPassDrv )
		return apifCloseHandle(hObject);

	GetCaller();
	BEGSERIALIZE(szCloseHandle, hookCloseHandle);
	LOGWFS(szCloseHandle, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt mIt,  oIt;
	bool   fakem = gFiles.FindMap (hObject, mIt);
	bool   fakeo = gFiles.FindOpen(hObject, oIt);
#ifdef DRVVIRTS
	bool   virtm = fakem && mIt->iDrive->virtdir;
	bool   virto = fakeo && oIt->iDrive->virtdir;

	if( virtm || virto )
	{
//		ret = virtm ? mIt->iDrive->virtIt->FindClose(hObject) :
//					  oIt->iDrive->virtIt->FindClose(hObject);
//		err = GetLastError();
		ret = TRUE;
		err = 0;
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifCloseHandle(hObject);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fakem )
	{
		if( mIt->hMap )
		{
			LOGWFS("nulling mapped file handle", (LPCSTR)NULL, true);
			mIt->hMap = NULL;

			if( !mIt->pMap && !mIt->hMap && !mIt->hOpen )
			{
				LOGWFS("removing file as an opened handle", (LPCSTR)NULL, true);
				gFiles.Erase(mIt);
			}
		}
	}

	if( fakeo )
	{
		if( oIt->hOpen )
		{
			LOGWFS("nulling opened file handle", (LPCSTR)NULL, true);
			oIt->hOpen = NULL;

			if( !oIt->pMap && !oIt->hMap && !oIt->hOpen )
			{
				LOGWFS("removing file as an opened handle", (LPCSTR)NULL, true);
				gFiles.Erase(oIt);
			}
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szCloseHandle);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileA(LPCSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate)
{
	if( gCallSyst || gByPassDrv )
		return apifCreateFileA(fileName, access, share, sa, disp, attrs, hTemplate);

	GetCaller();
	BEGSERIALIZE(szCreateFileA, hookCreateFileA);
	LOGWFS(szCreateFileA, fileName, false);
	LogCaller();

	HANDLE  ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szCreateFileA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->FileCreate(CharToWChar(fullPath).c_str(), access, share, disp, attrs, hTemplate);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifCreateFileA(fullPath, access, share, sa, disp, attrs, hTemplate);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fake && ret != INVALID_HANDLE_VALUE )
	{
		LOGWFS("adding file as an opened handle", (LPCSTR)NULL, true);
		gFiles.AddOpen(ret, dIt);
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
	if( gCallSyst || gByPassDrv )
		return apifCreateFileW(fileName, access, share, sa, disp, attrs, hTemplate);

	GetCaller();
	BEGSERIALIZE(szCreateFileW, hookCreateFileW);
	LOGWFS(szCreateFileW, fileName, false);
	LogCaller();

	HANDLE  ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szCreateFileW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->FileCreate(fullPath, access, share, disp, attrs, hTemplate);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifCreateFileW(fullPath, access, share, sa, disp, attrs, hTemplate);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fake && ret != INVALID_HANDLE_VALUE )
	{
		LOGWFS("adding file as an opened handle", (LPCSTR)NULL, true);
		gFiles.AddOpen(ret, dIt);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileMappingA(HANDLE hFile, SECURITY_ATTRIBUTES* pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCSTR name)
{
	if( gCallSyst || gByPassDrv )
		return apifCreateFileMappingA(hFile, pSA, protect, maxSizeHigh, maxSizeLow, name);

	GetCaller();
	BEGSERIALIZE(szCreateFileMappingA, hookCreateFileMappingA);
	LOGWFS(szCreateFileMappingA, (LPCSTR)NULL, false);
	LogCaller();

	HANDLE ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);

#ifdef DRVVIRTS
	if( fake && oIt->iDrive->virtdir )
	{
		ret = oIt->iDrive->virtIt->FileMapper(hFile, protect, maxSizeHigh, maxSizeLow, name ? CharToWChar(name).c_str() : NULL);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifCreateFileMappingA(hFile, pSA, protect, maxSizeHigh, maxSizeLow, name);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fake && ret )
		oIt->hMap = ret;

	LOGRET(ret);
	ENDSERIALIZE(szCreateFileMappingA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateFileMappingW(HANDLE hFile, SECURITY_ATTRIBUTES* pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name)
{
	if( gCallSyst || gByPassDrv )
		return apifCreateFileMappingW(hFile, pSA, protect, maxSizeHigh, maxSizeLow, name);

	GetCaller();
	BEGSERIALIZE(szCreateFileMappingW, hookCreateFileMappingW);
	LOGWFS(szCreateFileMappingW, (LPCSTR)NULL, false);
	LogCaller();

	HANDLE ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);

#ifdef DRVVIRTS
	if( fake && oIt->iDrive->virtdir )
	{
		ret = oIt->iDrive->virtIt->FileMapper(hFile, protect, maxSizeHigh, maxSizeLow, name);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifCreateFileMappingW(hFile, pSA, protect, maxSizeHigh, maxSizeLow, name);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fake && ret )
		oIt->hMap = ret;

	LOGRET(ret);
	ENDSERIALIZE(szCreateFileMappingW);
	SetLastError(err);
	return ret;
}

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
HANDLE __stdcall hookCreateIoCompletionPort(HANDLE hFile, HANDLE hPort, DWORD key, DWORD concThreads)
{
	if( gCallSyst || gByPassDrv )
		return apifCreateIoCompletionPort(hFile, hPort, key, concThreads);

	GetCaller();
	BEGSERIALIZE(szCreateIoCompletionPort, hookCreateIoCompletionPort);
	LOGWFS(szCreateIoCompletionPort, (LPCSTR)NULL, false);
	LogCaller();

	HANDLE ret = apifCreateIoCompletionPort(hFile, hPort, key, concThreads);
	DWORD  err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szCreateIoCompletionPort);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookDeviceIoControl(HANDLE hDevice, DWORD ctlCode, LPVOID inBuffer, DWORD inBufSize, LPVOID outBuffer, DWORD outBufSize, LPDWORD bytesRet, LPOVERLAPPED pOverlapped)
{
	if( gCallSyst || gByPassDrv )
		return apifDeviceIoControl(hDevice, ctlCode, inBuffer, inBufSize, outBuffer, outBufSize, bytesRet, pOverlapped);

	GetCaller();
	BEGSERIALIZE(szDeviceIoControl, hookDeviceIoControl);
	LOGWFS(szDeviceIoControl, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hDevice, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
	{
		ByPassDrvBeg();
		ret = apifDeviceIoControl(hDevice, ctlCode, inBuffer, inBufSize, outBuffer, outBufSize, bytesRet, pOverlapped);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szDeviceIoControl);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookDuplicateHandle(HANDLE hSrcProc, HANDLE hSource, HANDLE hDupProc, LPHANDLE phDup, DWORD access, BOOL inherit, DWORD opts)
{
	if( gCallSyst || gByPassDrv )
		return apifDuplicateHandle(hSrcProc, hSource, hDupProc, phDup, access, inherit, opts);

	GetCaller();
	BEGSERIALIZE(szDuplicateHandle, hookDuplicateHandle);
	LOGWFS(szDuplicateHandle, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hSource, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
	{
		ByPassDrvBeg();
		ret = apifDuplicateHandle(hSrcProc, hSource, hDupProc, phDup, access, inherit, opts);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szDuplicateHandle);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookFlushFileBuffers(HANDLE hFile)
{
	if( gCallSyst || gByPassDrv )
		return apifFlushFileBuffers(hFile);

	GetCaller();
	BEGSERIALIZE(szFlushFileBuffers, hookFlushFileBuffers);
	LOGWFS(szFlushFileBuffers, (LPCSTR)NULL, false);
	LogCaller();


	BOOL  ret = apifFlushFileBuffers(hFile);
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szFlushFileBuffers);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileInformationByHandle(HANDLE hFile, BY_HANDLE_FILE_INFORMATION* pFileInfo)
{
	if( gCallSyst || gByPassDrv )
		return apifGetFileInformationByHandle(hFile, pFileInfo);

	GetCaller();
	BEGSERIALIZE(szGetFileInformationByHandle, hookGetFileInformationByHandle);
	LOGWFS(szGetFileInformationByHandle, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = oIt->iDrive->virtIt->FileAttrs(hFile, pFileInfo);
		err = GetLastError();

		if( ret )
			pFileInfo->dwVolumeSerialNumber = oIt->iDrive->serialno;
	}
	else
	{
		ByPassDrvBeg();
		ret = apifGetFileInformationByHandle(hFile, pFileInfo);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileInformationByHandle);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileSize(HANDLE hFile, DWORD* pSizeHigh)
{
	if( gCallSyst || gByPassDrv )
		return apifGetFileSize(hFile, pSizeHigh);

	GetCaller();
	BEGSERIALIZE(szGetFileSize, hookGetFileSize);
	LOGWFS(szGetFileSize, (LPCSTR)NULL, false);
	LogCaller();

	DWORD  ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = oIt->iDrive->virtIt->FileSize(hFile, pSizeHigh);
		err = GetLastError();
	}
	else
	{
		ByPassDrvBeg();
		ret = apifGetFileSize(hFile, pSizeHigh);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileSize);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileSizeEx(HANDLE hFile, PLARGE_INTEGER pFileSize)
{
	if( gCallSyst || gByPassDrv )
		return apifGetFileSizeEx(hFile, pFileSize);

	GetCaller();
	BEGSERIALIZE(szGetFileSizeEx, hookGetFileSizeEx);
	LOGWFS(szGetFileSizeEx, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		if( pFileSize )
		{
			DWORD low, hih;
			low = oIt->iDrive->virtIt->FileSize(hFile, &hih);
			err = GetLastError();

			if( !err )
			{
				pFileSize->LowPart  = low;
				pFileSize->HighPart = hih;
				ret = TRUE;
			}
			else
				ret = FALSE;
		}
		else
		{
			ret = FALSE;
			err = ERROR_INVALID_PARAMETER;
		}
	}
	else
	{
		ByPassDrvBeg();
		ret = apifGetFileSizeEx(hFile, pFileSize);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileSizeEx);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileTime(HANDLE hFile, LPFILETIME pCreationTime, LPFILETIME pLastAccessTime, LPFILETIME pLastWriteTime)
{
	if( gCallSyst || gByPassDrv )
		return apifGetFileTime(hFile, pCreationTime, pLastAccessTime, pLastWriteTime);

	GetCaller();
	BEGSERIALIZE(szGetFileTime, hookGetFileTime);
	LOGWFS(szGetFileTime, (LPCSTR)NULL, false);
	LogCaller();

	DWORD  ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = oIt->iDrive->virtIt->FileTime(hFile, pCreationTime, pLastAccessTime, pLastWriteTime);
		err = GetLastError();
	}
	else
	{
		ByPassDrvBeg();
		ret = apifGetFileTime(hFile, pCreationTime, pLastAccessTime, pLastWriteTime);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileTime);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileType(HANDLE hFile)
{
	if( gCallSyst || gByPassDrv )
		return apifGetFileType(hFile);

	GetCaller();
	BEGSERIALIZE(szGetFileType, hookGetFileType);
	LOGWFS(szGetFileType, (LPCSTR)NULL, false);
	LogCaller();

	DWORD  ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = FILE_TYPE_DISK;
		err = 0;
	}
	else
	{
		ByPassDrvBeg();
		ret = apifGetFileType(hFile);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileType);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookLockFile(HANDLE hFile, DWORD offsetLow, DWORD offsetHigh, DWORD lockSizeLow, DWORD lockSizeHigh)
{
	if( gCallSyst || gByPassDrv )
		return apifLockFile(hFile, offsetLow, offsetHigh, lockSizeLow, lockSizeHigh);

	GetCaller();
	BEGSERIALIZE(szLockFile, hookLockFile);
	LOGWFS(szLockFile, (LPCSTR)NULL, false);
	LogCaller();

	DWORD  ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
	{
		ByPassDrvBeg();
		ret = apifLockFile(hFile, offsetLow, offsetHigh, lockSizeLow, lockSizeHigh);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szLockFile);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookLockFileEx(HANDLE hFile, DWORD flags, DWORD resv, DWORD lockSizeLow, DWORD lockSizeHigh, LPOVERLAPPED pOverlapped)
{
	if( gCallSyst || gByPassDrv )
		return apifLockFileEx(hFile, flags, resv, lockSizeLow, lockSizeHigh, pOverlapped);

	GetCaller();
	BEGSERIALIZE(szLockFileEx, hookLockFileEx);
	LOGWFS(szLockFileEx, (LPCSTR)NULL, false);
	LogCaller();

	DWORD  ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
	{
		ByPassDrvBeg();
		ret = apifLockFileEx(hFile, flags, resv, lockSizeLow, lockSizeHigh, pOverlapped);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szLockFileEx);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
LPVOID __stdcall hookMapViewOfFile(HANDLE hMapping, DWORD access, DWORD offsetHigh, DWORD offsetLow, DWORD numBytesToMap)
{
	if( gCallSyst || gByPassDrv )
		return apifMapViewOfFile(hMapping, access, offsetHigh, offsetLow, numBytesToMap);

	GetCaller();
	BEGSERIALIZE(szMapViewOfFile, hookMapViewOfFile);
	LOGWFS(szMapViewOfFile, (LPCSTR)NULL, false);
	LogCaller();

	LPVOID ret;
	DWORD  err;
	fileIt mIt;
	bool   fake = gFiles.FindMap(hMapping, mIt);
#ifdef DRVVIRTS
	bool   virt = fake && mIt->iDrive->virtdir;

	if( virt )
	{
		ret = mIt->iDrive->virtIt->FileView(hMapping, access, offsetHigh, offsetLow, numBytesToMap);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifMapViewOfFile(hMapping, access, offsetHigh, offsetLow, numBytesToMap);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fake && ret )
	{
		mIt->pMap = ret;

		if( mIt->iDrive->crypttype )
		{
			if( numBytesToMap == 0 )
			{
				ByPassDrvBeg();
#ifdef DRVVIRTS
				if( virt )
					numBytesToMap = mIt->iDrive->virtIt->FileSize(mIt->hOpen, NULL);
				else
#endif
					numBytesToMap = GetFileSize(mIt->hOpen, NULL);
				ByPassDrvEnd();
			}

			// for now, do things the easy way and assume that only this app, and only this
			// one view, are to be used against the requested portion of the file, at any
			// given point in time - can then re-encrypt the file portion when the view
			// is closed (unmapped)

			mIt->pMem = new char[numBytesToMap];
			mIt->mAcc = access;
			mIt->mOff = offsetLow;
			mIt->mNum = numBytesToMap;

			memcpy(mIt->pMem, (char*)ret, numBytesToMap);
			ret =  mIt->pMem;

			#ifdef _LOGWFS
			CHAR    msg[1024];
			_snprintf(msg, SIZEOF(msg), "CryptBuf - numBytesToMap=%d", (int)numBytesToMap);
			LOGWFS (msg, (LPCSTR)NULL, true);
			#endif

			CryptBuf((char*)ret, numBytesToMap, offsetLow, mIt->iDrive->passwordA.c_str(), mIt->iDrive->passwordA.size(), mIt->iDrive->crypttype, false);
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szMapViewOfFile);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HFILE __stdcall hookOpenFile(LPCSTR fileName, OFSTRUCT* ofs, UINT style)
{
	if( gCallSyst || gByPassDrv )
		return apifOpenFile(fileName, ofs, style);

	GetCaller();
	BEGSERIALIZE(szOpenFile, hookOpenFile);
	LOGWFS(szOpenFile, fileName, false);
	LogCaller();

	HFILE   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szOpenFile);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->FileOpen(CharToWChar(fullPath).c_str(), ofs, style);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifOpenFile(fullPath, ofs, style);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fake && ret != HFILE_ERROR )
	{
		LOGWFS("adding file as an opened handle", (LPCSTR)NULL, true);
		gFiles.AddOpen((HANDLE)ret, dIt);
	}

	LOGRET(ret);
	ENDSERIALIZE(szOpenFile);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookReadDirectoryChangesW(HANDLE hDir, LPVOID pBuffer, DWORD bufLen, BOOL watchSubtree, DWORD filter, LPDWORD pBytesRet, OVERLAPPED* pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB)
{
	if( gCallSyst || gByPassDrv )
		return apifReadDirectoryChangesW(hDir, pBuffer, bufLen, watchSubtree, filter, pBytesRet, pOverlapped, CompletionCB);

	GetCaller();
	BEGSERIALIZE(szReadDirectoryChangesW, hookReadDirectoryChangesW);
	LOGWFS(szReadDirectoryChangesW, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hDir, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = oIt->iDrive->virtIt->SDirGetChg(hDir, pBuffer, bufLen, watchSubtree, filter, pBytesRet, pOverlapped, CompletionCB);
		err = GetLastError();
	}
	else
	{
		ByPassDrvBeg();
		ret = apifReadDirectoryChangesW(hDir, pBuffer, bufLen, watchSubtree, filter, pBytesRet, pOverlapped, CompletionCB);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szReadDirectoryChangesW);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookReadFile(HANDLE hFile, VOID* pBuffer, DWORD bytesToRead, DWORD* bytesRead, OVERLAPPED* pOverlapped)
{
	if( gCallSyst || gByPassDrv )
		return apifReadFile(hFile, pBuffer, bytesToRead, bytesRead, pOverlapped);

	GetCaller();
	BEGSERIALIZE(szReadFile, hookReadFile);
	LOGWFS(szReadFile, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
#ifdef DRVVIRTS
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = oIt->iDrive->virtIt->FileRead(hFile, pBuffer, bytesToRead, bytesRead, pOverlapped);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifReadFile(hFile, pBuffer, bytesToRead, bytesRead, pOverlapped);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && fake && oIt->iDrive->crypttype )
	{
		ByPassDrvBeg();
		DWORD pos;
#ifdef DRVVIRTS
		if( virt )
			pos = oIt->iDrive->virtIt->FilePosit(hFile, 0, NULL, FILE_CURRENT);
		else
#endif
			pos = SetFilePointer(hFile, 0, NULL, FILE_CURRENT);
		ByPassDrvEnd();

		#ifdef _LOGWFS
		CHAR    msg[1024];
		_snprintf(msg, SIZEOF(msg), "CryptBuf - pos=%8.8x, toRead=%d, read=%d", pos, (int)bytesToRead, (int)*bytesRead);
		LOGWFS (msg, (LPCSTR)NULL, true);
		#endif

		CryptBuf(pBuffer, *bytesRead, pos-*bytesRead, oIt->iDrive->passwordA.c_str(), oIt->iDrive->passwordA.size(), oIt->iDrive->crypttype, false);
	}

	LOGRET(ret);
	ENDSERIALIZE(szReadFile);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookReadFileEx(HANDLE hFile, VOID* pBuffer, DWORD bytesToRead, OVERLAPPED* pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB)
{
	if( gCallSyst || gByPassDrv )
		return apifReadFileEx(hFile, pBuffer, bytesToRead, pOverlapped, CompletionCB);

	GetCaller();
	BEGSERIALIZE(szReadFileEx, hookReadFileEx);
	LOGWFS(szReadFileEx, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
#ifdef DRVVIRTS
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
//		ret = oIt->iDrive->virtIt->FileRead(hFile, pBuffer, bytesToRead, bytesRead, pOverlapped);
//		err = GetLastError();
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifReadFileEx(hFile, pBuffer, bytesToRead, pOverlapped, CompletionCB);
		err = GetLastError();
		ByPassDrvEnd();
	}

/*	if( ret && fake && oIt->iDrive->crypttype )
	{
		ByPassDrvBeg();
		DWORD pos;
#ifdef DRVVIRTS
		if( virt )
			pos = oIt->iDrive->virtIt->FilePosit(hFile, 0, NULL, FILE_CURRENT);
		else
#endif
			pos = SetFilePointer(hFile, 0, NULL, FILE_CURRENT);
		ByPassDrvEnd();

		#ifdef _LOGWFS
		CHAR    msg[1024];
		_snprintf(msg, SIZEOF(msg), "CryptBuf - pos=%8.8x, toRead=%d, read=%d", pos, (int)bytesToRead, (int)*bytesRead);
		LOGWFS (msg, (LPCSTR)NULL, true);
		#endif

		CryptBuf(pBuffer, *bytesRead, pos-*bytesRead, oIt->iDrive->passwordA.c_str(), oIt->iDrive->passwordA.size(), oIt->iDrive->crypttype, false);
	}*/

	LOGRET(ret);
	ENDSERIALIZE(szReadFileEx);
	SetLastError(err);
	return ret;
}

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
DWORD __stdcall hookSetFilePointer(HANDLE hFile, LONG moveDist, PLONG pMoveHigh, DWORD method)
{
	if( gCallSyst || gByPassDrv )
		return apifSetFilePointer(hFile, moveDist, pMoveHigh, method);

	GetCaller();
	BEGSERIALIZE(szSetFilePointer, hookSetFilePointer);
	LOGWFS(szSetFilePointer, (LPCSTR)NULL, false);
	LogCaller();

	DWORD  ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		ret = oIt->iDrive->virtIt->FilePosit(hFile, moveDist, pMoveHigh, method);
		err = GetLastError();
	}
	else
	{
		ByPassDrvBeg();
		ret = apifSetFilePointer(hFile, moveDist, pMoveHigh, method);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFilePointer);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFilePointerEx(HANDLE hFile, LARGE_INTEGER moveDist, PLARGE_INTEGER pNewPos, DWORD method)
{
	if( gCallSyst || gByPassDrv )
		return apifSetFilePointerEx(hFile, moveDist, pNewPos, method);

	GetCaller();
	BEGSERIALIZE(szSetFilePointerEx, hookSetFilePointerEx);
	LOGWFS(szSetFilePointerEx, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	bool   fake = gFiles.FindOpen(hFile, oIt);
	bool   virt = fake && oIt->iDrive->virtdir;

	if( virt )
	{
		LONG  hih;
		DWORD low, mov = (DWORD)moveDist.QuadPart;
		low = oIt->iDrive->virtIt->FilePosit(hFile, mov, &hih, method);
		err = GetLastError();

		if( !err )
		{
			if( pNewPos )
			{
				pNewPos->LowPart  = low;
				pNewPos->HighPart = hih;
			}

			ret = TRUE;
		}
		else
			ret = FALSE;
	}
	else
	{
		ByPassDrvBeg();
		ret = apifSetFilePointerEx(hFile, moveDist, pNewPos, method);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFilePointerEx);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
ULONG __stdcall hookSHChangeNotifyRegister(HWND hWnd, int sources, LONG events, UINT uMsg, int entries, const SHChangeNotifyEntry* pSHCNE)
{
	if( gCallSyst || gByPassDrv )
		return apifSHChangeNotifyRegister(hWnd, sources, events, uMsg, entries, pSHCNE);

	GetCaller();
	BEGSERIALIZE(szSHChangeNotifyRegister, hookSHChangeNotifyRegister);
	LOGWFS(szSHChangeNotifyRegister, (LPCSTR)NULL, false);
	LogCaller();

#ifdef _LOGWFS
	if( pSHCNE && entries && pSHCNE->pidl )
	{

		ByPassWFSBeg();
//		char    path[MAXPATH] =  "";
		char    path[MAXPATH];
		HMODULE hShell        =  GetModuleHandleA("shell32.dll");
		typedef HRES (__stdcall *tdSHGetPathFromIDListA)(const ITEMIDLIST* pIDL, LPSTR path);
		tdSHGetPathFromIDListA    pSHGetPathFromIDListA = hShell ? (tdSHGetPathFromIDListA)GetProcAddress(hShell, "SHGetPathFromIDListA") : NULL;

		*path = '\0';

		if( pSHGetPathFromIDListA )
			pSHGetPathFromIDListA(pSHCNE->pidl, path);
		if( *path )
			LOGWFS("SHCNE pIDL path", path, true);

		ByPassWFSEnd();
	}
#endif

	ByPassDrvBeg();
	ULONG ret = apifSHChangeNotifyRegister(hWnd, sources, events, uMsg, entries, pSHCNE);
	DWORD err = GetLastError();
	ByPassDrvEnd();

	LOGRET(ret);
	ENDSERIALIZE(szSHChangeNotifyRegister);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookUnmapViewOfFile(LPCVOID pBaseAddress)
{
	if( gCallSyst || gByPassDrv )
		return apifUnmapViewOfFile(pBaseAddress);

	GetCaller();
	BEGSERIALIZE(szUnmapViewOfFile, hookUnmapViewOfFile);
	LOGWFS(szUnmapViewOfFile, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt mIt;
	bool   fake = gFiles.FindMap(pBaseAddress, mIt);
#ifdef DRVVIRTS
	bool   virt = fake && mIt->iDrive->virtdir;
#endif

	if( fake )
	{
		if( mIt->iDrive->crypttype )
		{
			#ifdef _LOGWFS
			CHAR    msg[1024];
			_snprintf(msg, SIZEOF(msg), "UnmapViewOfFile: CryptBuf - mNum=%d", (int)mIt->mNum);
			LOGWFS (msg, (LPCSTR)NULL, false);
			#endif

			bool  writ = mIt->mAcc != FILE_MAP_READ;
			bool  buff = mIt->pMem && writ;
			char* cbuf = (char*)(buff ? mIt->pMem : mIt->pMap);

			if( writ )
				CryptBuf(cbuf, mIt->mNum, mIt->mOff, mIt->iDrive->passwordA.c_str(), mIt->iDrive->passwordA.size(), mIt->iDrive->crypttype, true);

			if( buff )
				memcpy(mIt->pMap, mIt->pMem, mIt->mNum);
		}

		if( mIt->pMem )
			delete [] (char*)mIt->pMem;

		mIt->pMap = mIt->pMem = NULL;
		mIt->mAcc = mIt->mOff = mIt->mNum = 0;

		if( !mIt->pMap && !mIt->hMap && !mIt->hOpen )
		{
			LOGWFS("removing file as an opened handle", (LPCSTR)NULL, true);
			gFiles.Erase(mIt);
		}
	}

#ifdef DRVVIRTS
	if( virt )
	{
		ret = TRUE;
		err = 0;
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifUnmapViewOfFile(pBaseAddress);
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szUnmapViewOfFile);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookWriteFile(HANDLE hFile, const VOID* pBuffer, DWORD bytesToWrite, DWORD* bytesWritten, OVERLAPPED* pOverlapped)
{
	if( gCallSyst || gByPassDrv )
		return apifWriteFile(hFile, pBuffer, bytesToWrite, bytesWritten, pOverlapped);

	GetCaller();
	BEGSERIALIZE(szWriteFile, hookWriteFile);
	LOGWFS(szWriteFile, (LPCSTR)NULL, false);
	LogCaller();

	BOOL   ret;
	DWORD  err;
	fileIt oIt;
	BYTE*  outbuf = (BYTE*)pBuffer;
	bool   fake   =  gFiles.FindOpen(hFile, oIt);
#ifdef DRVVIRTS
	bool   virt   =  fake && oIt->iDrive->virtdir;
#endif

	if( fake && oIt->iDrive->crypttype )
	{
		ByPassDrvBeg();
		DWORD pos;
#ifdef DRVVIRTS
		if( virt )
			pos = oIt->iDrive->virtIt->FilePosit(hFile, 0, NULL, FILE_CURRENT);
		else
#endif
			pos = SetFilePointer(hFile, 0, NULL, FILE_CURRENT);
		ByPassDrvEnd();

		outbuf = new BYTE[bytesToWrite];
		memcpy  (outbuf,  pBuffer, bytesToWrite);
		CryptBuf(outbuf,  bytesToWrite, pos, oIt->iDrive->passwordA.c_str(), oIt->iDrive->passwordA.size(), oIt->iDrive->crypttype, true);

		#ifdef _LOGWFS
		CHAR    msg[1024];
		_snprintf(msg, SIZEOF(msg), "CryptBuf - pos=%8.8x, toWrite=%d", pos, (int)bytesToWrite);
		LOGWFS (msg, (LPCSTR)NULL, true);
		#endif
	}

#ifdef DRVVIRTS
	if( virt )
	{
		ret = oIt->iDrive->virtIt->FileWrite(hFile, outbuf, bytesToWrite, bytesWritten, pOverlapped);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		ret = apifWriteFile(hFile, outbuf, bytesToWrite, bytesWritten, pOverlapped);
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( outbuf != pBuffer )
	{
		#ifdef _LOGWFS
		if( bytesWritten )
		{
			CHAR    msg[1024];
			_snprintf(msg, SIZEOF(msg), "written=%d", (int)*bytesWritten);
			LOGWFS (msg, (LPCSTR)NULL, true);
		}
		#endif

		delete [] outbuf;
	}

	LOGRET(ret);
	ENDSERIALIZE(szWriteFile);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
INT __stdcall hookGetExpandedNameA(LPSTR source, LPSTR buffer)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetExpandedNameA(source, buffer);
#endif
	GetCaller();
	BEGSERIALIZE(szGetExpandedNameA, hookGetExpandedNameA);
	LOGWFS(szGetExpandedNameA, source, false);
	LogCaller();

	INT     ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(source, fullPath, dIt, szGetExpandedNameA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetExpandedNameA(fullPath, buffer);
		#else
		ret = wfs::apifGetExpandedNameA(fullPath, buffer);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetExpandedNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
INT __stdcall hookGetExpandedNameW(LPWSTR source, LPWSTR buffer)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetExpandedNameW(source, buffer);
#endif
	GetCaller();
	BEGSERIALIZE(szGetExpandedNameW, hookGetExpandedNameW);
	LOGWFS(szGetExpandedNameW, source, false);
	LogCaller();

	INT     ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(source, fullPath, dIt, szGetExpandedNameW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetExpandedNameW(fullPath, buffer);
		#else
		ret = wfs::apifGetExpandedNameW(fullPath, buffer);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetExpandedNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
INT __stdcall hookLZOpenFileA(LPSTR fileName, OFSTRUCT* OFStruct, WORD style)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifLZOpenFileA(fileName, OFStruct, style);
#endif
	GetCaller();
	BEGSERIALIZE(szLZOpenFileA, hookLZOpenFileA);
	LOGWFS(szLZOpenFileA, fileName, false);
	LogCaller();

	INT     ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szLZOpenFileA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifLZOpenFileA(fullPath, OFStruct, style);
		#else
		ret = wfs::apifLZOpenFileA(fullPath, OFStruct, style);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifLZOpenFileW(fileName, OFStruct, style);
#endif
	GetCaller();
	BEGSERIALIZE(szLZOpenFileW, hookLZOpenFileW);
	LOGWFS(szLZOpenFileW, fileName, false);
	LogCaller();

	INT     ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szLZOpenFileW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifLZOpenFileW(fullPath, OFStruct, style);
		#else
		ret = wfs::apifLZOpenFileW(fullPath, OFStruct, style);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileVersionInfoA(fileName, handle, len, data);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileVersionInfoA, hookGetFileVersionInfoA);
	LOGWFS(szGetFileVersionInfoA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileVersionInfoA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileVersionInfoA(fullPath, handle, len, data);
		#else
		ret = wfs::apifGetFileVersionInfoA(fullPath, handle, len, data);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileVersionInfoW(fileName, handle, len, data);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileVersionInfoW, hookGetFileVersionInfoW);
	LOGWFS(szGetFileVersionInfoW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileVersionInfoW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileVersionInfoW(fullPath, handle, len, data);
		#else
		ret = wfs::apifGetFileVersionInfoW(fullPath, handle, len, data);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileVersionInfoW);
	SetLastError(err);
	return ret;
}
/*
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileVersionInfoSizeA(LPSTR fileName, DWORD* pHandle)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileVersionInfoSizeA(fileName, pHandle);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileVersionInfoSizeA, hookGetFileVersionInfoSizeA);
	LOGWFS(szGetFileVersionInfoSizeA, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileVersionInfoSizeA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileVersionInfoSizeA(fullPath, pHandle);
		#else
		ret = wfs::apifGetFileVersionInfoSizeA(fullPath, pHandle);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileVersionInfoSizeA);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileVersionInfoSizeW(LPWSTR fileName, DWORD* pHandle)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileVersionInfoSizeW(fileName, pHandle);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileVersionInfoSizeW, hookGetFileVersionInfoSizeW);
	LOGWFS(szGetFileVersionInfoSizeW, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileVersionInfoSizeW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileVersionInfoSizeW(fullPath, pHandle);
		#else
		ret = wfs::apifGetFileVersionInfoSizeW(fullPath, pHandle);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileVersionInfoSizeW);
	SetLastError(err);
	return ret;
}*/

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookDecryptFileA(LPCSTR fileName, DWORD resv)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifDecryptFileA(fileName, resv);
#endif
	GetCaller();
	BEGSERIALIZE(szDecryptFileA, hookDecryptFileA);
	LOGWFS(szDecryptFileA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szDecryptFileA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifDecryptFileA(fullPath, resv);
		#else
		ret = wfs::apifDecryptFileA(fullPath, resv);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifDecryptFileW(fileName, resv);
#endif
	GetCaller();
	BEGSERIALIZE(szDecryptFileW, hookDecryptFileW);
	LOGWFS(szDecryptFileW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szDecryptFileW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifDecryptFileW(fullPath, resv);
		#else
		ret = wfs::apifDecryptFileW(fullPath, resv);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifEncryptFileA(fileName);
#endif
	GetCaller();
	BEGSERIALIZE(szEncryptFileA, hookEncryptFileA);
	LOGWFS(szEncryptFileA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szEncryptFileA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifEncryptFileA(fullPath);
		#else
		ret = wfs::apifEncryptFileA(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifEncryptFileW(fileName);
#endif
	GetCaller();
	BEGSERIALIZE(szEncryptFileW, hookEncryptFileW);
	LOGWFS(szEncryptFileW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szEncryptFileW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifEncryptFileW(fullPath);
		#else
		ret = wfs::apifEncryptFileW(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szEncryptFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetEnvironmentVariableA(LPCSTR name, LPCSTR value)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetEnvironmentVariableA(name, value);
#endif
	GetCaller();
	BEGSERIALIZE(szSetEnvironmentVariableA, hookSetEnvironmentVariableA);
	LOGWFS(szSetEnvironmentVariableA, name, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
//	driveIt dIt;
	char    fullPath[MAXPATH];
//	bool    fake = CheckMyDrive(name, fullPath, dIt, szSetEnvironmentVariableA);
	bool    fake = false;
	strcpy (fullPath, name);

#ifdef DRVVIRTS
//	if( fake && dIt->virtdir )
//	{
//	}
//	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSetEnvironmentVariableA(fullPath, value);
		#else
		ret = wfs::apifSetEnvironmentVariableA(fullPath, value);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetEnvironmentVariableA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetEnvironmentVariableW(LPCWSTR name, LPCWSTR value)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetEnvironmentVariableW(name, value);
#endif
	GetCaller();
	BEGSERIALIZE(szSetEnvironmentVariableW, hookSetEnvironmentVariableW);
	LOGWFS(szSetEnvironmentVariableW, name, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
//	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
//	bool    fake = CheckMyDrive(name, fullPath, dIt, szSetEnvironmentVariableW);
	bool    fake = false;
	wcscpy (fullPath, name);

#ifdef DRVVIRTS
//	if( fake && dIt->virtdir )
//	{
//	}
//	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSetEnvironmentVariableW(fullPath, value);
		#else
		ret = wfs::apifSetEnvironmentVariableW(fullPath, value);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetEnvironmentVariableW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HFILE __stdcall hook_lcreat(LPCSTR fileName, int attr)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apif_lcreat(fileName, attr);
#endif
	GetCaller();
	BEGSERIALIZE(sz_lcreat, hook_lcreat);
	LOGWFS(sz_lcreat, fileName, false);
	LogCaller();

	HFILE   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, sz_lcreat);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = HFILE_ERROR;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apif_lcreat(fullPath, attr);
		#else
		ret = wfs::apif_lcreat(fullPath, attr);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apif_lopen(fileName, access);
#endif
	GetCaller();
	BEGSERIALIZE(sz_lopen, hook_lopen);
	LOGWFS(sz_lopen, fileName, false);
	LogCaller();

	HFILE   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, sz_lopen);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = HFILE_ERROR;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apif_lopen(fullPath, access);
		#else
		ret = wfs::apif_lopen(fullPath, access);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(sz_lopen);
	SetLastError(err);
	return ret;
}
#endif

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileA(LPCSTR oldFileName, LPCSTR newFileName, BOOL failIfExists)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCopyFileA(oldFileName, newFileName, failIfExists);
#endif
	GetCaller();
	BEGSERIALIZE(szCopyFileA, hookCopyFileA);
	LOGWFS(szCopyFileA, oldFileName, false);
	LOGWFS(szCopyFileA, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	char    oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szCopyFileA);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szCopyFileA);

#ifdef DRVVIRTS
	if( (oldfake && oIt->virtdir) || (newfake && nIt->virtdir) )
	{
		if( oldfake && oIt->virtdir )
			ret = oIt->virtIt->FileCopy(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str(), failIfExists);
		else
			ret = nIt->virtIt->FileCopy(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str(), failIfExists);

		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCopyFileA(oldfullPath, newfullPath, failIfExists);
		#else
		ret = wfs::apifCopyFileA(oldfullPath, newfullPath, failIfExists);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_stricmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCopyFileW(oldFileName, newFileName, failIfExists);
#endif
	GetCaller();
	BEGSERIALIZE(szCopyFileW, hookCopyFileW);
	LOGWFS(szCopyFileW, oldFileName, false);
	LOGWFS(szCopyFileW, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	WCHAR   oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szCopyFileW);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szCopyFileW);

#ifdef DRVVIRTS
	if( (oldfake && oIt->virtdir) || (newfake && nIt->virtdir) )
	{
		if( oldfake && oIt->virtdir )
			ret = oIt->virtIt->FileCopy(oldfullPath, newfullPath, failIfExists);
		else
			ret = nIt->virtIt->FileCopy(oldfullPath, newfullPath, failIfExists);

		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCopyFileW(oldfullPath, newfullPath, failIfExists);
		#else
		ret = wfs::apifCopyFileW(oldfullPath, newfullPath, failIfExists);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_wcsicmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
	}

	LOGRET(ret);
	ENDSERIALIZE(szCopyFileW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
void CopyFileExVirt(LPCWSTR oldfullPath, LPCWSTR newfullPath, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags, driveIt& dIt, BOOL& ret, DWORD& err)
{
	ret = dIt->virtIt->FileCopy(oldfullPath, newfullPath, (flags & COPY_FILE_FAIL_IF_EXISTS) == COPY_FILE_FAIL_IF_EXISTS);
	err = GetLastError();

	if( progRoutine && ret )
	{
		WIN32_FIND_DATAW wfd;

		dIt->virtIt->FileAttrs(oldfullPath, &wfd);

		LARGE_INTEGER tfs, tbt, tss, sbt;
		DWORD         sn,  cr,  rc;

		{
			tfs.QuadPart = wfd.nFileSizeLow;
			tbt.QuadPart = 0;
			tss.QuadPart = tfs.QuadPart;
			sbt.QuadPart = tbt.QuadPart;
			sn           = 1;
			cr           = CALLBACK_STREAM_SWITCH;
			rc           = progRoutine(tfs, tbt, tss, sbt, sn, cr, NULL, NULL, data);
		}

		if( rc == PROGRESS_CONTINUE )
		{
			tfs.QuadPart = wfd.nFileSizeLow;
			tbt.QuadPart = tfs.QuadPart;
			tss.QuadPart = tfs.QuadPart;
			sbt.QuadPart = tbt.QuadPart;
			sn           = 1;
			cr           = CALLBACK_CHUNK_FINISHED;
			rc           = progRoutine(tfs, tbt, tss, sbt, sn, cr, NULL, NULL, data);
		}
	}
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookCopyFileExA(LPCSTR oldFileName, LPCSTR newFileName, LPPROGRESS_ROUTINE progRoutine, VOID* data, BOOL* cancel, DWORD flags)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCopyFileExA(oldFileName, newFileName, progRoutine, data, cancel, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szCopyFileExA, hookCopyFileExA);
	LOGWFS(szCopyFileExA, oldFileName, false);
	LOGWFS(szCopyFileExA, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	char    oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szCopyFileExA);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szCopyFileExA);

#ifdef DRVVIRTS
	if( oldfake && oIt->virtdir && newfake && nIt->virtdir )
	{
		// what to do when copying from one virtual drive to another?

//		err = GetLastError();
		err = ERROR_NOT_SUPPORTED;
	}
	else
	if( oldfake && oIt->virtdir )
	{
//		ret = oIt->virtIt->FileCopy(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str(), (flags & COPY_FILE_FAIL_IF_EXISTS) == COPY_FILE_FAIL_IF_EXISTS);
//		err = GetLastError();
		CopyFileExVirt(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str(), progRoutine, data, cancel, flags, oIt, ret, err);
	}
	else
	if( newfake && nIt->virtdir )
	{
//		ret = nIt->virtIt->FileCopy(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str(), (flags & COPY_FILE_FAIL_IF_EXISTS) == COPY_FILE_FAIL_IF_EXISTS);
//		err = GetLastError();
		CopyFileExVirt(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str(), progRoutine, data, cancel, flags, nIt, ret, err);
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCopyFileExA(oldfullPath, newfullPath, progRoutine, data, cancel, flags);
		#else
		ret = wfs::apifCopyFileExA(oldfullPath, newfullPath, progRoutine, data, cancel, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_stricmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCopyFileExW(oldFileName, newFileName, progRoutine, data, cancel, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szCopyFileExW, hookCopyFileExW);
	LOGWFS(szCopyFileExW, oldFileName, false);
	LOGWFS(szCopyFileExW, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	WCHAR   oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szCopyFileExW);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szCopyFileExW);

#ifdef DRVVIRTS
	if( oldfake && oIt->virtdir && newfake && nIt->virtdir )
	{
		// what to do when copying from one virtual drive to another?

//		err = GetLastError();
		err = ERROR_NOT_SUPPORTED;
	}
	else
	if( oldfake && oIt->virtdir )
	{
/*		ret = oIt->virtIt->FileCopy(oldfullPath, newfullPath, (flags & COPY_FILE_FAIL_IF_EXISTS) == COPY_FILE_FAIL_IF_EXISTS);
		err = GetLastError();

		if( progRoutine && ret )
		{
			WIN32_FIND_DATAW wfd;

			oIt->virtIt->FileAttrs(oldfullPath, &wfd);

			LARGE_INTEGER tfs, tbt, tss, sbt;
			DWORD         sn,  cr,  rc;

			{
				tfs.QuadPart = wfd.nFileSizeLow;
				tbt.QuadPart = 0;
				tss.QuadPart = tfs.QuadPart;
				sbt.QuadPart = tbt.QuadPart;
				sn           = 1;
				cr           = CALLBACK_STREAM_SWITCH;
				rc           = progRoutine(tfs, tbt, tss, sbt, sn, cr, NULL, NULL, data);
			}

			if( rc == PROGRESS_CONTINUE )
			{
				tfs.QuadPart = wfd.nFileSizeLow;
				tbt.QuadPart = tfs.QuadPart;
				tss.QuadPart = tfs.QuadPart;
				sbt.QuadPart = tbt.QuadPart;
				sn           = 1;
				cr           = CALLBACK_CHUNK_FINISHED;
				rc           = progRoutine(tfs, tbt, tss, sbt, sn, cr, NULL, NULL, data);
			}
		}*/
		CopyFileExVirt(oldfullPath, newfullPath, progRoutine, data, cancel, flags, oIt, ret, err);
	}
	else
	if( newfake && nIt->virtdir )
	{
/*		ret = nIt->virtIt->FileCopy(oldfullPath, newfullPath, (flags & COPY_FILE_FAIL_IF_EXISTS) == COPY_FILE_FAIL_IF_EXISTS);
		err = GetLastError();

		if( progRoutine && ret )
		{
			WIN32_FIND_DATAW wfd;

			nIt->virtIt->FileAttrs(oldfullPath, &wfd);

			LARGE_INTEGER tfs, tbt, tss, sbt;
			DWORD         sn,  cr,  rc;

			{
				tfs.QuadPart = wfd.nFileSizeLow;
				tbt.QuadPart = 0;
				tss.QuadPart = tfs.QuadPart;
				sbt.QuadPart = tbt.QuadPart;
				sn           = 1;
				cr           = CALLBACK_STREAM_SWITCH;
				rc           = progRoutine(tfs, tbt, tss, sbt, sn, cr, NULL, NULL, data);
			}

			if( rc == PROGRESS_CONTINUE )
			{
				tfs.QuadPart = wfd.nFileSizeLow;
				tbt.QuadPart = tfs.QuadPart;
				tss.QuadPart = tfs.QuadPart;
				sbt.QuadPart = tbt.QuadPart;
				sn           = 1;
				cr           = CALLBACK_CHUNK_FINISHED;
				rc           = progRoutine(tfs, tbt, tss, sbt, sn, cr, NULL, NULL, data);
			}
		}*/
		CopyFileExVirt(oldfullPath, newfullPath, progRoutine, data, cancel, flags, nIt, ret, err);
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCopyFileExW(oldfullPath, newfullPath, progRoutine, data, cancel, flags);
		#else
		ret = wfs::apifCopyFileExW(oldfullPath, newfullPath, progRoutine, data, cancel, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_wcsicmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCreateDirectoryA(pathName, sa);
#endif
	GetCaller();
	BEGSERIALIZE(szCreateDirectoryA, hookCreateDirectoryA);
	LOGWFS(szCreateDirectoryA, pathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
//	char    fullPath[MAXPATH], dir[MAXPATH] = "";
	char    fullPath[MAXPATH], dir[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szCreateDirectoryA);

	*dir = '\0';

/*	if( crypt && dIt->ennames )
	{
		char* d   = strrchr(fullPath, '\\');

		if( d && *(d+1) )
		{
			strcpy  (dir, d+1);
			CryptDir(d+1, strlen(d+1)*sizeof(char), 0, dIt->passwordA.c_str(), dIt->passwordA.size(), true);
			LOGWFS  (dir, NULL, false);
		}
	}*/

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->SDirCreate(CharToWChar(fullPath).c_str());
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCreateDirectoryA(fullPath, sa);
		#else
		ret = wfs::apifCreateDirectoryA(fullPath, sa);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

/*	if( crypt && dIt->ennames && *dir )
	{
		ByPassDrvBeg();
		astring string  = CryptHex(dir, dIt->passwordA.c_str(), dIt->passwordA.size(), dIt->crypttype, true);
		astring profile = astring(fullPath) + "\\" DLLNAMEA ".ini";
		WritePrivateProfileStringA(DLLNAMEA,  "Name", string.c_str(), profile.c_str());
		ByPassDrvEnd();
	}*/

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryW(LPCWSTR pathName, SECURITY_ATTRIBUTES* sa)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCreateDirectoryW(pathName, sa);
#endif
	GetCaller();
	BEGSERIALIZE(szCreateDirectoryW, hookCreateDirectoryW);
	LOGWFS(szCreateDirectoryW, pathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
//	WCHAR   fullPath[MAXPATH], dir[MAXPATH] = L"";
	WCHAR   fullPath[MAXPATH], dir[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szCreateDirectoryW);

	*dir = L'\0';

/*	if( crypt && dIt->ennames )
	{
		WCHAR* d  = wcsrchr(fullPath, L'\\');

		if( d && *(d+1) )
		{
			wcscpy(dir, d+1);
			CryptDir(d+1, wcslen(d+1)*sizeof(WCHAR), 0, dIt->passwordA.c_str(), dIt->passwordA.size(), true);
			LOGWFS(dir, NULL, false);
		}
	}*/

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->SDirCreate(fullPath);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCreateDirectoryW(fullPath, sa);
		#else
		ret = wfs::apifCreateDirectoryW(fullPath, sa);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

/*	if( crypt && dIt->ennames && *dir )
	{
		ByPassDrvBeg();
		wstring string  = CryptHex(dir, dIt->passwordA.c_str(), dIt->passwordA.size(), dIt->crypttype, true);
		wstring profile = wstring(fullPath) + L"\\" DLLNAMEW L".ini";
		ntWritePrivateProfileStringW(DLLNAMEW,  L"Name", string.c_str(), profile.c_str());
		ByPassDrvEnd();
	}*/

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryExA(LPCSTR tmpltDir, LPCSTR pathName, SECURITY_ATTRIBUTES* sa)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCreateDirectoryExA(tmpltDir, pathName, sa);
#endif
	GetCaller();
	BEGSERIALIZE(szCreateDirectoryExA, hookCreateDirectoryExA);
	LOGWFS(szCreateDirectoryExA, pathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szCreateDirectoryExA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->SDirCreate(CharToWChar(fullPath).c_str());
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCreateDirectoryExA(tmpltDir, fullPath, sa);
		#else
		ret = wfs::apifCreateDirectoryExA(tmpltDir, fullPath, sa);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryExW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCreateDirectoryExW(tmpltDir, pathName, sa);
#endif
	GetCaller();
	BEGSERIALIZE(szCreateDirectoryExW, hookCreateDirectoryExW);
	LOGWFS(szCreateDirectoryExW, pathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szCreateDirectoryExW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->SDirCreate(fullPath);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCreateDirectoryExW(tmpltDir, fullPath, sa);
		#else
		ret = wfs::apifCreateDirectoryExW(tmpltDir, fullPath, sa);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateDirectoryExW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
astring ParseCmdLineA(LPCSTR cmdLine, LPSTR tmpPath, bool strip)
{
	astring ret = cmdLine;
	int     beg,  end;

	if( ((beg = ret.find('\"', 0))     != astring::npos) &&
		((end = ret.find('\"', beg+1)) != astring::npos) )
	{
		beg++; end--;

		if( strip )
		{
			astring cmd = ret.substr(0, beg) + "%path%" + ret.substr(end+1);
			astring pth = ret.substr(beg, end-beg+1);
			strcpy (tmpPath,  pth.c_str());
			ret =   cmd;
		}
		else
		{
			astring cmd = ret.substr(0, beg) + tmpPath + ret.substr(end+1);
			ret = cmd;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
wstring ParseCmdLineW(LPCWSTR cmdLine, LPWSTR tmpPath, bool strip)
{
	wstring ret = cmdLine;
	int     beg,  end;

	if( ((beg = ret.find(L'\"', 0))     != wstring::npos) &&
		((end = ret.find(L'\"', beg+1)) != wstring::npos) )
	{
		beg++; end--;

		if( strip )
		{
			wstring cmd = ret.substr(0, beg) + L"%path%" + ret.substr(end+1);
			wstring pth = ret.substr(beg, end-beg+1);
			wcscpy (tmpPath,  pth.c_str());
			ret = cmd;
		}
		else
		{
			wstring cmd = ret.substr(0, beg) + tmpPath + ret.substr(end+1);
			ret = cmd;
		}
	}

	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcessA(LPCSTR appName, LPSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCreateProcessA(appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi);
#endif
	GetCaller();
	BEGSERIALIZE(szCreateProcessA, hookCreateProcessA);
	LOGWFS(szCreateProcessA, appName, false);
	LogCaller();

	BOOL    ret = TRUE;
	DWORD   err = 0;
	driveIt aIt, cIt, rIt;
	char    appPath[MAXPATH], cmdPath[MAXPATH], curPath[MAXPATH], tmpPath[MAXPATH];
	astring tmpLine = ParseCmdLineA(cmdLine, tmpPath, true);
	bool    appfake = CheckMyDrive (appName, appPath, aIt, szCreateProcessA);
	bool    cmdfake = CheckMyDrive (tmpPath, cmdPath, cIt, szCreateProcessA);
	bool    curfake = CheckMyDrive (currDir, curPath, rIt, szCreateProcessA);

	astring resLine = ParseCmdLineA(cmdLine, cmdPath, false);
	LPCSTR  app     = appName ? appPath                : appName;
	LPSTR   cmd     = cmdLine ? (LPSTR)resLine.c_str() : cmdLine;
	LPCSTR  dir     = currDir ? curPath                : currDir;

#ifdef DRVVIRTS
	if( (appfake && aIt->virtdir) || (cmdfake && cIt->virtdir) )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}

	if( curfake && rIt->virtdir )
	{
		char dir[MAXPATH];
		_splitpath(rIt->pathA.c_str(), curPath, dir, NULL, NULL);
		strcat(curPath, dir);
	}
#endif

	LOGWFS("===== CreateProcessA =====================", (LPCSTR)NULL, false);
	LOGWFS(app ? app : "<null>",                         (LPCSTR)NULL, false);
	LOGWFS(cmd ? cmd : "<null>",                         (LPCSTR)NULL, false);
	LOGWFS(dir ? dir : "<null>",                         (LPCSTR)NULL, false);
	LOGWFS("==========================================", (LPCSTR)NULL, false);

	if( ret && !err )
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCreateProcessA(app, cmd, proc_sa, thrd_sa, useHandles, flags, env, dir, si, pi);
		#else
		ret = FALSE;
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateProcessA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateProcessW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCreateProcessW(appName, cmdLine, proc_sa, thrd_sa, useHandles, flags, env, currDir, si, pi);
#endif
	GetCaller();
	BEGSERIALIZE(szCreateProcessW, hookCreateProcessW);
	LOGWFS(szCreateProcessW, appName, false);
	LogCaller();

	BOOL    ret = TRUE;
	DWORD   err = 0;
	driveIt aIt, cIt, rIt;
	WCHAR   appPath[MAXPATH], cmdPath[MAXPATH], curPath[MAXPATH], tmpPath[MAXPATH];
	wstring tmpLine = ParseCmdLineW(cmdLine, tmpPath, true);
	bool    appfake = CheckMyDrive (appName, appPath, aIt, szCreateProcessW);
	bool    cmdfake = CheckMyDrive (tmpPath, cmdPath, cIt, szCreateProcessW);
	bool    curfake = CheckMyDrive (currDir, curPath, rIt, szCreateProcessW);

	wstring resLine = ParseCmdLineW(cmdLine, cmdPath, false);
	LPCWSTR app     = appName ? appPath                 : appName;
	LPWSTR  cmd     = cmdLine ? (LPWSTR)resLine.c_str() : cmdLine;
	LPCWSTR dir     = currDir ? curPath                 : currDir;

#ifdef DRVVIRTS
	if( (appfake && aIt->virtdir) || (cmdfake && cIt->virtdir) )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}

	if( curfake && rIt->virtdir )
	{
		WCHAR dir[MAXPATH];
		_wsplitpath(rIt->pathW.c_str(), curPath, dir, NULL, NULL);
		wcscat(curPath, dir);
	}
#endif

	LOGWFS("===== CreateProcessW =====================", (LPCSTR) NULL, false);
	LOGWFS(app ? app : L"<null>",                        (LPCWSTR)NULL, false);
	LOGWFS(cmd ? cmd : L"<null>",                        (LPCWSTR)NULL, false);
	LOGWFS(dir ? dir : L"<null>",                        (LPCWSTR)NULL, false);
	LOGWFS("==========================================", (LPCSTR) NULL, false);

	if( ret && !err )
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCreateProcessW(app, cmd, proc_sa, thrd_sa, useHandles, flags, env, dir, si, pi);
		#else
		ret = FALSE;
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szCreateProcessW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookDeleteFileA(LPCSTR fileName)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifDeleteFileA(fileName);
#endif
	GetCaller();
	BEGSERIALIZE(szDeleteFileA, hookDeleteFileA);
	LOGWFS(szDeleteFileA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szDeleteFileA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->FileDelete(CharToWChar(fullPath).c_str());
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifDeleteFileA(fullPath);
		#else
		ret = wfs::apifDeleteFileA(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifDeleteFileW(fileName);
#endif
	GetCaller();
	BEGSERIALIZE(szDeleteFileW, hookDeleteFileW);
	LOGWFS(szDeleteFileW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szDeleteFileW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->FileDelete(fullPath);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifDeleteFileW(fullPath);
		#else
		ret = wfs::apifDeleteFileW(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szDeleteFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstChangeNotificationA(LPCSTR pathName, BOOL watchTree, DWORD filter)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindFirstChangeNotificationA(pathName, watchTree, filter);
#endif
	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationA, hookFindFirstChangeNotificationA);
	LOGWFS(szFindFirstChangeNotificationA, pathName, false);
	LogCaller();

	HANDLE  ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szFindFirstChangeNotificationA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
			ret = dIt->virtIt->SDirGetChg(CharToWChar(fullPath).c_str(), watchTree, filter);
			err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindFirstChangeNotificationA(fullPath, watchTree, filter);
		#else
		ret = wfs::apifFindFirstChangeNotificationA(fullPath, watchTree, filter);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindFirstChangeNotificationW(pathName, watchTree, filter);
#endif
	GetCaller();
	BEGSERIALIZE(szFindFirstChangeNotificationW, hookFindFirstChangeNotificationW);
	LOGWFS(szFindFirstChangeNotificationW, pathName, false);
	LogCaller();

	HANDLE  ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szFindFirstChangeNotificationW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
			ret = dIt->virtIt->SDirGetChg(fullPath, watchTree, filter);
			err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindFirstChangeNotificationW(fullPath, watchTree, filter);
		#else
		ret = wfs::apifFindFirstChangeNotificationW(fullPath, watchTree, filter);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstChangeNotificationW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
void WFDWtoWFDA(WIN32_FIND_DATAA* pWFD, WIN32_FIND_DATAW& wfd, LPCSTR fname)
{
	pWFD->dwFileAttributes = wfd.dwFileAttributes;
	pWFD->dwReserved0      = wfd.dwReserved0;
	pWFD->dwReserved1      = wfd.dwReserved1;
	pWFD->ftCreationTime   = wfd.ftCreationTime;
	pWFD->ftLastAccessTime = wfd.ftLastAccessTime;
	pWFD->ftLastWriteTime  = wfd.ftLastWriteTime;
	pWFD->nFileSizeLow     = wfd.nFileSizeLow;
	pWFD->nFileSizeHigh    = wfd.nFileSizeHigh;
	strcpy(pWFD->cFileName,          WCharToChar(wfd.cFileName).c_str());
	strcpy(pWFD->cAlternateFileName, WCharToChar(wfd.cAlternateFileName).c_str());
	LOGWFS(fname,   pWFD->cFileName, true);
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileA(LPCSTR fileName, WIN32_FIND_DATAA* pWFD)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindFirstFileA(fileName, pWFD);
#endif
	GetCaller();
	BEGSERIALIZE(szFindFirstFileA, hookFindFirstFileA);
	LOGWFS(szFindFirstFileA, fileName, false);
	LogCaller();

	HANDLE  ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szFindFirstFileA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		if( fileName && pWFD )
		{
			WIN32_FIND_DATAW wfd;
			ret = dIt->virtIt->FindFirst(CharToWChar(fullPath).c_str(), &wfd);
			err = GetLastError();

			if( ret != INVALID_HANDLE_VALUE )
				WFDWtoWFDA(pWFD, wfd, szFindNextFileA);
		}
		else
		{
			ret = INVALID_HANDLE_VALUE;
			err = ERROR_INVALID_PARAMETER;
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindFirstFileA(fullPath, pWFD);
		#else
		ret = wfs::apifFindFirstFileA(fullPath, pWFD);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileW(LPCWSTR fileName, WIN32_FIND_DATAW* pWFD)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindFirstFileW(fileName, pWFD);
#endif
	GetCaller();
	BEGSERIALIZE(szFindFirstFileW, hookFindFirstFileW);
	LOGWFS(szFindFirstFileW, fileName, false);
	LogCaller();

	HANDLE  ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szFindFirstFileW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		if( fileName && pWFD )
		{
			ret = dIt->virtIt->FindFirst(fullPath, pWFD);
			err = GetLastError();
		}
		else
		{
			ret = INVALID_HANDLE_VALUE;
			err = ERROR_INVALID_PARAMETER;
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindFirstFileW(fullPath, pWFD);
		#else
		ret = wfs::apifFindFirstFileW(fullPath, pWFD);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileExA(LPCSTR fileName, FINDEX_INFO_LEVELS infoLevel, VOID* ffd, FINDEX_SEARCH_OPS searchOp, VOID* filter, DWORD flags)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindFirstFileExA(fileName, infoLevel, ffd, searchOp, filter, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szFindFirstFileExA, hookFindFirstFileExA);
	LOGWFS(szFindFirstFileExA, fileName, false);
	LogCaller();

	HANDLE  ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szFindFirstFileExA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		if( fileName && infoLevel == FindExInfoStandard && ffd )
		{
			WIN32_FIND_DATAW wfd;
			ret = dIt->virtIt->FindFirst(CharToWChar(fullPath).c_str(), &wfd);
			err = GetLastError();

			if( ret != INVALID_HANDLE_VALUE )
				WFDWtoWFDA((WIN32_FIND_DATAA*)ffd, wfd, szFindFirstFileExA);
		}
		else
		{
			ret = INVALID_HANDLE_VALUE;
			err = ERROR_INVALID_PARAMETER;
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindFirstFileExA(fullPath, infoLevel, ffd, searchOp, filter, flags);
		#else
		ret = wfs::apifFindFirstFileExA(fullPath, infoLevel, ffd, searchOp, filter, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HANDLE __stdcall hookFindFirstFileExW(LPCWSTR fileName, FINDEX_INFO_LEVELS infoLevel, VOID* ffd, FINDEX_SEARCH_OPS searchOp, VOID* filter, DWORD flags)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindFirstFileExW(fileName, infoLevel, ffd, searchOp, filter, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szFindFirstFileExW, hookFindFirstFileExW);
	LOGWFS(szFindFirstFileExW, fileName, false);
	LogCaller();

	HANDLE  ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szFindFirstFileExW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		if( fileName && infoLevel == FindExInfoStandard && ffd )
		{
			ret = dIt->virtIt->FindFirst(fullPath, (WIN32_FIND_DATAW*)ffd);
			err = GetLastError();
		}
		else
		{
			ret = INVALID_HANDLE_VALUE;
			err = ERROR_INVALID_PARAMETER;
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindFirstFileExW(fullPath, infoLevel, ffd, searchOp, filter, flags);
		#else
		ret = wfs::apifFindFirstFileExW(fullPath, infoLevel, ffd, searchOp, filter, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindFirstFileExW);
	SetLastError(err);
	return ret;
}

#ifdef DRVVIRTS
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookFindNextFileA(HANDLE hFindFile, WIN32_FIND_DATAA* pWFD)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindNextFileA(hFindFile, pWFD);
#endif
	GetCaller();
	BEGSERIALIZE(szFindNextFileA, hookFindNextFileA);
	LOGWFS(szFindNextFileA, (LPCSTR)NULL, false);
	LogCaller();

	BOOL  ret = FALSE;
	DWORD err = 0;

	for( driveIt dIt = gDrives.begin(); dIt != gDrives.end(); ++dIt )
	{
		if( dIt->virtdir )
		{
			if( pWFD )
			{
				WIN32_FIND_DATAW wfd;
				ret = dIt->virtIt->FindNext(hFindFile, &wfd);
				err = GetLastError();

				if( ret )
					WFDWtoWFDA(pWFD, wfd, szFindNextFileA);

				if( ret || err == ERROR_NO_MORE_FILES )
					break;
			}
			else
				err = ERROR_INVALID_PARAMETER;
		}
	}

	if( !ret && err != ERROR_NO_MORE_FILES )
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindNextFileA(hFindFile, pWFD);
		#else
		ret = wfs::apifFindNextFileA(hFindFile, pWFD);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindNextFileA);
	SetLastError(err);
	return ret;
}
#endif
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookFindNextFileW(HANDLE hFindFile, WIN32_FIND_DATAW* pWFD)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindNextFileW(hFindFile, pWFD);
#endif
	GetCaller();
	BEGSERIALIZE(szFindNextFileW, hookFindNextFileW);
	LOGWFS(szFindNextFileW, (LPCSTR)NULL, false);
	LogCaller();

	BOOL  ret = FALSE;
	DWORD err = 0;

	for( driveIt dIt = gDrives.begin(); dIt != gDrives.end(); ++dIt )
	{
		if( dIt->virtdir )
		{
			if( pWFD )
			{
				ret = dIt->virtIt->FindNext(hFindFile, pWFD);
				err = GetLastError();

				if( ret || err == ERROR_NO_MORE_FILES )
					break;
			}
			else
				err = ERROR_INVALID_PARAMETER;
		}
	}

	if( !ret && err != ERROR_NO_MORE_FILES )
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindNextFileW(hFindFile, pWFD);
		#else
		ret = wfs::apifFindNextFileW(hFindFile, pWFD);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindNextFileW);
	SetLastError(err);
	return ret;
}
#endif

#ifdef DRVVIRTS
// ----------------------------------------------------------------------------
BOOL __stdcall hookFindClose(HANDLE hFindFile)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifFindClose(hFindFile);
#endif
	GetCaller();
	BEGSERIALIZE(szFindClose, hookFindClose);
	LOGWFS(szFindClose, (LPCSTR)NULL, false);
	LogCaller();

	BOOL  ret = FALSE;
	DWORD err;

	for( driveIt dIt = gDrives.begin(); dIt != gDrives.end(); ++dIt )
	{
		if( dIt->virtdir )
		{
			ret = dIt->virtIt->FindClose(hFindFile);
			err = GetLastError();
			if( ret ) break;
		}
	}

	if( !ret )
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifFindClose(hFindFile);
		#else
		ret = wfs::apifFindClose(hFindFile);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szFindClose);
	SetLastError(err);
	return ret;
}
#endif

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetBinaryTypeA(LPCSTR fileName, DWORD* fileType)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetBinaryTypeA(fileName, fileType);
#endif
	GetCaller();
	BEGSERIALIZE(szGetBinaryTypeA, hookGetBinaryTypeA);
	LOGWFS(szGetBinaryTypeA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetBinaryTypeA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetBinaryTypeA(fullPath, fileType);
		#else
		ret = wfs::apifGetBinaryTypeA(fullPath, fileType);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetBinaryTypeW(fileName, fileType);
#endif
	GetCaller();
	BEGSERIALIZE(szGetBinaryTypeW, hookGetBinaryTypeW);
	LOGWFS(szGetBinaryTypeW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetBinaryTypeW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetBinaryTypeW(fullPath, fileType);
		#else
		ret = wfs::apifGetBinaryTypeW(fullPath, fileType);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetCompressedFileSizeA(fileName, fileSizeHigh);
#endif
	GetCaller();
	BEGSERIALIZE(szGetCompressedFileSizeA, hookGetCompressedFileSizeA);
	LOGWFS(szGetCompressedFileSizeA, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetCompressedFileSizeA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		WIN32_FIND_DATAW wfd;
		BOOL             oka = dIt->virtIt->FileAttrs(CharToWChar(fullPath).c_str(), &wfd);
		err                  = GetLastError();

		if(  fileSizeHigh )
			*fileSizeHigh = 0;

		if( oka )
			ret = wfd.nFileSizeHigh;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetCompressedFileSizeA(fullPath, fileSizeHigh);
		#else
		ret = wfs::apifGetCompressedFileSizeA(fullPath, fileSizeHigh);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetCompressedFileSizeW(fileName, fileSizeHigh);
#endif
	GetCaller();
	BEGSERIALIZE(szGetCompressedFileSizeW, hookGetCompressedFileSizeW);
	LOGWFS(szGetCompressedFileSizeW, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetCompressedFileSizeW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		WIN32_FIND_DATAW wfd;
		BOOL             oka = dIt->virtIt->FileAttrs(fullPath, &wfd);
		err                  = GetLastError();

		if(  fileSizeHigh )
			*fileSizeHigh = 0;

		if( oka )
			ret = wfd.nFileSizeHigh;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetCompressedFileSizeW(fullPath, fileSizeHigh);
		#else
		ret = wfs::apifGetCompressedFileSizeW(fullPath, fileSizeHigh);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetCompressedFileSizeW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCurrentDirectoryA(DWORD bufLen, LPSTR pBuf)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetCurrentDirectoryA(bufLen, pBuf);
#endif
	GetCaller();
	BEGSERIALIZE(szGetCurrentDirectoryA, hookGetCurrentDirectoryA);
	LOGWFS(szGetCurrentDirectoryA, (LPCSTR)NULL, false);
	LogCaller();

	DWORD ret = 0;
	DWORD err = 0;

	if( pBuf && bufLen )
	{
		for( driveIt dIt = gDriveBegIt; dIt != gDriveEndIt; ++dIt )
		{
			if( dIt->drive == gCurDrv )
			{
				strncpy(pBuf, dIt->curdirA.c_str(), bufLen);
				ret = dIt->curdirA.size();
				err = 0;

				#ifdef _LOGWFS
				CHAR    msg[1024];
				_snprintf(msg, SIZEOF(msg), "%s: called - curdir=\"%s\"", szGetCurrentDirectoryA, pBuf);
				LOGWFS (msg, (LPCSTR)NULL, false);
				#endif

				break;
			}
		}
	}

	if( ret == 0 )
	{
		ByPassDrvBeg();
#ifndef MERGEDRV
		ret     = apifGetCurrentDirectoryA(bufLen, pBuf);
#else
		ret     = wfs::apifGetCurrentDirectoryA(bufLen, pBuf);
#endif
		err     = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetCurrentDirectoryA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetCurrentDirectoryW(DWORD bufLen, LPWSTR pBuf)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetCurrentDirectoryW(bufLen, pBuf);
#endif
	GetCaller();
	BEGSERIALIZE(szGetCurrentDirectoryW, hookGetCurrentDirectoryW);
	LOGWFS(szGetCurrentDirectoryW, (LPCSTR)NULL, false);
	LogCaller();

	DWORD ret = 0;
	DWORD err = 0;

	if( pBuf && bufLen )
	{
		for( driveIt dIt = gDriveBegIt; dIt != gDriveEndIt; ++dIt )
		{
			if( dIt->drive == gCurDrv )
			{
				wcsncpy(pBuf, dIt->curdirW.c_str(), bufLen);
				ret = dIt->curdirW.size();
				err = 0;

				#ifdef _LOGWFS
				WCHAR    msg[1024];
				_snwprintf(msg, SIZEOF(msg), L"%S: called - curdir=\"%s\"", szGetCurrentDirectoryW, pBuf);
				LOGWFS  (msg, (LPCWSTR)NULL, false);
				#endif

				break;
			}
		}
	}

	if( ret == 0 )
	{
		ByPassDrvBeg();
#ifndef MERGEDRV
		ret     = apifGetCurrentDirectoryW(bufLen, pBuf);
#else
		ret     = wfs::apifGetCurrentDirectoryW(bufLen, pBuf);
#endif
		err     = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetCurrentDirectoryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetDiskFreeSpaceA(LPCSTR rootPathName, DWORD* clusterSectors, DWORD* sectorBytes, DWORD* freeClusters, DWORD* numClusters)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetDiskFreeSpaceA(rootPathName, clusterSectors, sectorBytes, freeClusters, numClusters);
//#endif
	GetCaller();
	BEGSERIALIZE(szGetDiskFreeSpaceA, hookGetDiskFreeSpaceA);
	LOGWFS(szGetDiskFreeSpaceA, rootPathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(rootPathName, fullPath, dIt, szGetDiskFreeSpaceA);

	fullPath[3]  = '\0';

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		dIt->virtIt->DiskInfo(clusterSectors, sectorBytes, freeClusters, numClusters);
	}
	else
#endif
	{
		ByPassDrvBeg();
//		#ifndef MERGEDRV
		ret = apifGetDiskFreeSpaceA(fullPath, clusterSectors, sectorBytes, freeClusters, numClusters);
//		#else
//		ret = wfs::apifGetDiskFreeSpaceA(fullPath, clusterSectors, sectorBytes, freeClusters, numClusters);
//		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDiskFreeSpaceA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetDiskFreeSpaceW(LPCWSTR rootPathName, DWORD* clusterSectors, DWORD* sectorBytes, DWORD* freeClusters, DWORD* numClusters)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetDiskFreeSpaceW(rootPathName, clusterSectors, sectorBytes, freeClusters, numClusters);
//#endif
	GetCaller();
	BEGSERIALIZE(szGetDiskFreeSpaceW, hookGetDiskFreeSpaceW);
	LOGWFS(szGetDiskFreeSpaceW, rootPathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(rootPathName, fullPath, dIt, szGetDiskFreeSpaceW);

	fullPath[3]  = L'\0';

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		dIt->virtIt->DiskInfo(clusterSectors, sectorBytes, freeClusters, numClusters);
	}
	else
#endif
	{
		ByPassDrvBeg();
//		#ifndef MERGEDRV
		ret = apifGetDiskFreeSpaceW(fullPath, clusterSectors, sectorBytes, freeClusters, numClusters);
//		#else
//		ret = wfs::apifGetDiskFreeSpaceW(fullPath, clusterSectors, sectorBytes, freeClusters, numClusters);
//		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDiskFreeSpaceW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetDiskFreeSpaceExA(LPCSTR dirName, ULARGE_INTEGER* pUserFreeBytes, ULARGE_INTEGER* pTotlBytes, ULARGE_INTEGER* pTotlFreeBytes)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetDiskFreeSpaceExA(dirName, pUserFreeBytes, pTotlBytes, pTotlFreeBytes);
#endif
	GetCaller();
	BEGSERIALIZE(szGetDiskFreeSpaceExA, hookGetDiskFreeSpaceExA);
	LOGWFS(szGetDiskFreeSpaceExA, dirName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(dirName, fullPath, dIt, szGetDiskFreeSpaceExA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		DWORD clusterSectors, sectorBytes, freeClusters, numClusters;
		dIt->virtIt->DiskInfo(&clusterSectors, &sectorBytes, &freeClusters, &numClusters);

		if( pUserFreeBytes )
			pUserFreeBytes->QuadPart = freeClusters*sectorBytes/clusterSectors;
		if( pTotlBytes )
			pTotlBytes->QuadPart     =  numClusters*sectorBytes/clusterSectors;
		if( pTotlFreeBytes )
			pTotlFreeBytes->QuadPart = freeClusters*sectorBytes/clusterSectors;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetDiskFreeSpaceExA(fullPath, pUserFreeBytes, pTotlBytes, pTotlFreeBytes);
		#else
		ret = wfs::apifGetDiskFreeSpaceExA(fullPath, pUserFreeBytes, pTotlBytes, pTotlFreeBytes);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDiskFreeSpaceExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetDiskFreeSpaceExW(LPCWSTR dirName, ULARGE_INTEGER* pUserFreeBytes, ULARGE_INTEGER* pTotlBytes, ULARGE_INTEGER* pTotlFreeBytes)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetDiskFreeSpaceExW(dirName, pUserFreeBytes, pTotlBytes, pTotlFreeBytes);
#endif
	GetCaller();
	BEGSERIALIZE(szGetDiskFreeSpaceExW, hookGetDiskFreeSpaceExW);
	LOGWFS(szGetDiskFreeSpaceExW, dirName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(dirName, fullPath, dIt, szGetDiskFreeSpaceExW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		DWORD clusterSectors, sectorBytes, freeClusters, numClusters;
		dIt->virtIt->DiskInfo(&clusterSectors, &sectorBytes, &freeClusters, &numClusters);

		if( pUserFreeBytes )
			pUserFreeBytes->QuadPart = freeClusters*sectorBytes/clusterSectors;
		if( pTotlBytes )
			pTotlBytes->QuadPart     =  numClusters*sectorBytes/clusterSectors;
		if( pTotlFreeBytes )
			pTotlFreeBytes->QuadPart = freeClusters*sectorBytes/clusterSectors;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetDiskFreeSpaceExW(fullPath, pUserFreeBytes, pTotlBytes, pTotlFreeBytes);
		#else
		ret = wfs::apifGetDiskFreeSpaceExW(fullPath, pUserFreeBytes, pTotlBytes, pTotlFreeBytes);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDiskFreeSpaceExW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
UINT __stdcall hookGetDriveTypeA(LPCSTR rootPathName)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetDriveTypeA(rootPathName);
#endif
	GetCaller();
	BEGSERIALIZE(szGetDriveTypeA, hookGetDriveTypeA);
	LOGWFS(szGetDriveTypeA, rootPathName, false);
	LogCaller();

	UINT    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(rootPathName, fullPath, dIt, szGetDriveTypeA);

	if( fake )
	{
		LOGWFS("GetDriveTypeA: returning the drive type for one of our drives", (LPCSTR)NULL, false);
		ret = dIt->drivetype;
		err = 0;
	}
	else
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetDriveTypeA(rootPathName);
		#else
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDriveTypeA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookGetDriveTypeW(LPCWSTR rootPathName)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetDriveTypeW(rootPathName);
#endif
	GetCaller();
	BEGSERIALIZE(szGetDriveTypeW, hookGetDriveTypeW);
	LOGWFS(szGetDriveTypeW, rootPathName, false);
	LogCaller();

	UINT    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(rootPathName, fullPath, dIt, szGetDriveTypeW);

	if( fake )
	{
		LOGWFS("GetDriveTypeW: returning the drive type for one of our drives", (LPCSTR)NULL, false);
		ret = dIt->drivetype;
		err = 0;
	}
	else
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetDriveTypeW(rootPathName);
		#else
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetDriveTypeW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFileAttributesA(LPCSTR fileName)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileAttributesA(fileName);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileAttributesA, hookGetFileAttributesA);
	LOGWFS(szGetFileAttributesA, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileAttributesA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->FileAttrs(CharToWChar(fullPath).c_str());
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileAttributesA(fullPath);
		#else
		ret = wfs::apifGetFileAttributesA(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileAttributesW(fileName);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileAttributesW, hookGetFileAttributesW);
	LOGWFS(szGetFileAttributesW, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileAttributesW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		if( fileName )
		{
			ret = dIt->virtIt->FileAttrs(fullPath);
			err = GetLastError();
		}
		else
		{
			ret = 0;
			err = ERROR_INVALID_PARAMETER;
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileAttributesW(fullPath);
		#else
		ret = wfs::apifGetFileAttributesW(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileAttributesExA(LPCSTR fileName, GET_FILEEX_INFO_LEVELS infoLevel, VOID* fileInfo)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileAttributesExA(fileName, infoLevel, fileInfo);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileAttributesExA, hookGetFileAttributesExA);
	LOGWFS(szGetFileAttributesExA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileAttributesExA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		if( infoLevel == GetFileExInfoStandard && fileInfo )
		{
			WIN32_FIND_DATAW wfd;
			ret = dIt->virtIt->FileAttrs(CharToWChar(fullPath).c_str(), &wfd);
			err = GetLastError();

			if( ret )
			{
				WIN32_FILE_ATTRIBUTE_DATA* pFAD = (WIN32_FILE_ATTRIBUTE_DATA*)fileInfo;
				pFAD->dwFileAttributes = wfd.dwFileAttributes;
				pFAD->ftCreationTime   = wfd.ftCreationTime;
				pFAD->ftLastAccessTime = wfd.ftLastAccessTime;
				pFAD->ftLastWriteTime  = wfd.ftLastWriteTime;
				pFAD->nFileSizeHigh    = wfd.nFileSizeHigh;
				pFAD->nFileSizeLow     = wfd.nFileSizeLow;
			}
		}
		else
		{
			ret = FALSE;
			err = ERROR_INVALID_PARAMETER;
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileAttributesExA(fullPath, infoLevel, fileInfo);
		#else
		ret = wfs::apifGetFileAttributesExA(fullPath, infoLevel, fileInfo);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileAttributesExA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetFileAttributesExW(LPCWSTR fileName, GET_FILEEX_INFO_LEVELS infoLevel, VOID* fileInfo)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileAttributesExW(fileName, infoLevel, fileInfo);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileAttributesExW, hookGetFileAttributesExW);
	LOGWFS(szGetFileAttributesExW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileAttributesExW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		if( fileName && infoLevel == GetFileExInfoStandard && fileInfo )
		{
			WIN32_FIND_DATAW wfd;
			ret = dIt->virtIt->FileAttrs(fullPath, &wfd);
			err = GetLastError();

			if( ret )
			{
				WIN32_FILE_ATTRIBUTE_DATA* pFAD = (WIN32_FILE_ATTRIBUTE_DATA*)fileInfo;
				pFAD->dwFileAttributes = wfd.dwFileAttributes;
				pFAD->ftCreationTime   = wfd.ftCreationTime;
				pFAD->ftLastAccessTime = wfd.ftLastAccessTime;
				pFAD->ftLastWriteTime  = wfd.ftLastWriteTime;
				pFAD->nFileSizeHigh    = wfd.nFileSizeHigh;
				pFAD->nFileSizeLow     = wfd.nFileSizeLow;
			}
		}
		else
		{
			ret = FALSE;
			err = ERROR_INVALID_PARAMETER;
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileAttributesExW(fullPath, infoLevel, fileInfo);
		#else
		ret = wfs::apifGetFileAttributesExW(fullPath, infoLevel, fileInfo);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileSecurityA(fileName, si, sd, length, lenNeeded);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileSecurityA, hookGetFileSecurityA);
	LOGWFS(szGetFileSecurityA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileSecurityA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileSecurityA(fullPath, si, sd, length, lenNeeded);
		#else
		ret = wfs::apifGetFileSecurityA(fullPath, si, sd, length, lenNeeded);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFileSecurityW(fileName, si, sd, length, lenNeeded);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFileSecurityW, hookGetFileSecurityW);
	LOGWFS(szGetFileSecurityW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFileSecurityW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFileSecurityW(fullPath, si, sd, length, lenNeeded);
		#else
		ret = wfs::apifGetFileSecurityW(fullPath, si, sd, length, lenNeeded);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFileSecurityW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFullPathNameA(LPCSTR fileName, DWORD bufLen, LPSTR path, LPSTR* filePart)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFullPathNameA(fileName, bufLen, path, filePart);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFullPathNameA, hookGetFullPathNameA);
	LOGWFS(szGetFullPathNameA, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFullPathNameA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;

		if( path && bufLen )
		{
			DWORD flen = strlen(fullPath);

			if( bufLen > flen )
			{
				strcpy(path, fullPath);

				if( filePart )
				   *filePart = strrchr(path, L'\\');

				ret = flen;
				err = 0;
			}
			else
			{
				ret = flen + 1;
				err = ERROR_INSUFFICIENT_BUFFER;
			}
		}
	}
	else
#endif
	{
//		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFullPathNameA(fileName, bufLen, path, filePart);
		#else
		ret = wfs::apifGetFullPathNameA(fileName, bufLen, path, filePart);
		#endif
		err = GetLastError();
//		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFullPathNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetFullPathNameW(LPCWSTR fileName, DWORD bufLen, LPWSTR path, LPWSTR* filePart)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetFullPathNameW(fileName, bufLen, path, filePart);
#endif
	GetCaller();
	BEGSERIALIZE(szGetFullPathNameW, hookGetFullPathNameW);
	LOGWFS(szGetFullPathNameW, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szGetFullPathNameW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;

		if( path && bufLen )
		{
			DWORD flen = wcslen(fullPath);

			if( bufLen > flen )
			{
				wcscpy(path, fullPath);

				if( filePart )
				   *filePart = wcsrchr(path, L'\\');

				ret = flen;
				err = 0;
			}
			else
			{
				ret = flen + 1;
				err = ERROR_INSUFFICIENT_BUFFER;
			}
		}
	}
	else
#endif
	{
//		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetFullPathNameW(fileName, bufLen, path, filePart);
		#else
		ret = wfs::apifGetFullPathNameW(fileName, bufLen, path, filePart);
		#endif
		err = GetLastError();
//		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetFullPathNameW);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetLogicalDrives(VOID)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetLogicalDrives();
//#endif
	GetCaller();
	BEGSERIALIZE(szGetLogicalDrives, hookGetLogicalDrives);
	LOGWFS(szGetLogicalDrives, (LPCSTR)NULL, false);
	LogCaller();

	ByPassDrvBeg();
//#ifndef MERGEDRV
	DWORD  ret = apifGetLogicalDrives();
//#else
//	DWORD  ret = wfs::apifGetLogicalDrives();
//#endif
	DWORD  err = GetLastError();
	ByPassDrvEnd();

	for( driveIt dIt = gDriveBegIt; dIt != gDriveEndIt; ++dIt )
		ret |= (0x00000001 << (dIt->drive - 'A'));

	LOGRET(ret);
	ENDSERIALIZE(szGetLogicalDrives);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetLogicalDriveStringsA(DWORD bufLen, LPSTR pBuf)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetLogicalDriveStringsA(bufLen, pBuf);
//#endif
	GetCaller();
	BEGSERIALIZE(szGetLogicalDriveStringsA, hookGetLogicalDriveStringsA);
	LOGWFS(szGetLogicalDriveStringsA, (LPCSTR)NULL, false);
	LogCaller();

	ByPassDrvBeg();
//#ifndef MERGEDRV
	DWORD ret = apifGetLogicalDriveStringsA(bufLen, pBuf);
//#else
//	DWORD ret = wfs::apifGetLogicalDriveStringsA(bufLen, pBuf);
//#endif
	DWORD err = GetLastError();
	ByPassDrvEnd();

	if( ret )
	{
		if( pBuf && bufLen )
		{
			while( *pBuf )
				pBuf += strlen(pBuf) + 1;
			bufLen   -= ret;
		}

		for( driveIt dIt = gDriveBegIt; dIt != gDriveEndIt; ++dIt )
		{
			if( pBuf && bufLen )
			{
				if( (int)bufLen-4 > 0 )
				{
					pBuf[0] = dIt->drive;
					pBuf[1] = ':';
					pBuf[2] = '\\';
					pBuf[3] = '\0';
					pBuf[4] = '\0';
					pBuf   += 4;
				}

				bufLen -= 4;
			}

			ret += 4;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetLogicalDriveStringsA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetLogicalDriveStringsW(DWORD bufLen, LPWSTR pBuf)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetLogicalDriveStringsW(bufLen, pBuf);
//#endif
	GetCaller();
	BEGSERIALIZE(szGetLogicalDriveStringsW, hookGetLogicalDriveStringsW);
	LOGWFS(szGetLogicalDriveStringsW, (LPCSTR)NULL, false);
	LogCaller();

	ByPassDrvBeg();
//#ifndef MERGEDRV
	DWORD ret = apifGetLogicalDriveStringsW(bufLen, pBuf);
//#else
//	DWORD ret = wfs::apifGetLogicalDriveStringsW(bufLen, pBuf);
//#endif
	DWORD err = GetLastError();
	ByPassDrvEnd();

	if( ret )
	{
		if( pBuf && bufLen )
		{
			while( *pBuf )
				pBuf += wcslen(pBuf) + 1;
			bufLen   -= ret;
		}

		for( driveIt dIt = gDriveBegIt; dIt != gDriveEndIt; ++dIt )
		{
			if( pBuf && bufLen )
			{
				if( (int)bufLen-4 > 0 )
				{
					pBuf[0] = (WCHAR)dIt->drive;
					pBuf[1] = L':';
					pBuf[2] = L'\\';
					pBuf[3] = L'\0';
					pBuf[4] = L'\0';
					pBuf   += 4;
				}

				bufLen -= 4;
			}

			ret += 4;
		}
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetLogicalDriveStringsW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetLongPathNameA(LPCSTR shortPath, LPSTR longPath, DWORD buflen)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetLongPathNameA(shortPath, longPath, buflen);
#endif
	GetCaller();
	BEGSERIALIZE(szGetLongPathNameA, hookGetLongPathNameA);
	LOGWFS(szGetLongPathNameA, shortPath, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(shortPath, fullPath, dIt, szGetLongPathNameA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetLongPathNameA(fullPath, longPath, buflen);
		#else
		ret = wfs::apifGetLongPathNameA(fullPath, longPath, buflen);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetLongPathNameW(shortPath, longPath, buflen);
#endif
	GetCaller();
	BEGSERIALIZE(szGetLongPathNameW, hookGetLongPathNameW);
	LOGWFS(szGetLongPathNameW, shortPath, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(shortPath, fullPath, dIt, szGetLongPathNameW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetLongPathNameW(fullPath, longPath, buflen);
		#else
		ret = wfs::apifGetLongPathNameW(fullPath, longPath, buflen);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetModuleFileNameA(hModule, fileName, size);
#endif
	GetCaller();
	BEGSERIALIZE(szGetModuleFileNameA, hookGetModuleFileNameA);
	LOGWFS(szGetModuleFileNameA, (LPCSTR)NULL, false);
	LogCaller();

#ifndef MERGEDRV
	DWORD ret = apifGetModuleFileNameA(hModule, fileName, size);
#else
	DWORD ret = wfs::apifGetModuleFileNameA(hModule, fileName, size);
#endif
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szGetModuleFileNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetModuleFileNameW(HMODULE hModule, LPWSTR fileName, DWORD size)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetModuleFileNameW(hModule, fileName, size);
#endif
	GetCaller();
	BEGSERIALIZE(szGetModuleFileNameW, hookGetModuleFileNameW);
	LOGWFS(szGetModuleFileNameW, (LPCSTR)NULL, false);
	LogCaller();

#ifndef MERGEDRV
	DWORD ret = apifGetModuleFileNameW(hModule, fileName, size);
#else
	DWORD ret = wfs::apifGetModuleFileNameW(hModule, fileName, size);
#endif
	DWORD err = GetLastError();

	LOGRET(ret);
	ENDSERIALIZE(szGetModuleFileNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetShortPathNameA(LPCSTR longPath, LPSTR shortPath, DWORD buflen)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetShortPathNameA(longPath, shortPath, buflen);
#endif
	GetCaller();
	BEGSERIALIZE(szGetShortPathNameA, hookGetShortPathNameA);
	LOGWFS(szGetShortPathNameA, longPath, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(longPath, fullPath, dIt, szGetShortPathNameA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
//		WCHAR spath[MAXPATH] = L"";
		WCHAR spath[MAXPATH];

		*spath = L'\0';

		ret = dIt->virtIt->FileSPath(CharToWChar(fullPath).c_str(), shortPath ? spath : NULL, buflen);
		err = GetLastError();

		if( ret &&  shortPath && buflen &&  *spath )
			strncpy(shortPath,   WCharToChar(spath).c_str(), buflen);
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetShortPathNameA(fullPath, shortPath, buflen);
		#else
		ret = wfs::apifGetShortPathNameA(fullPath, shortPath, buflen);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetShortPathNameW(longPath, shortPath, buflen);
#endif
	GetCaller();
	BEGSERIALIZE(szGetShortPathNameW, hookGetShortPathNameW);
	LOGWFS(szGetShortPathNameW, longPath, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(longPath, fullPath, dIt, szGetShortPathNameW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
//		WCHAR spath[MAXPATH] = L"";
		WCHAR spath[MAXPATH];

		*spath = L'\0';

		ret = dIt->virtIt->FileSPath(fullPath, shortPath ? spath : NULL, buflen);
		err = GetLastError();

		if( ret &&  shortPath && buflen &&  *spath )
			wcsncpy(shortPath,   spath, buflen);
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetShortPathNameW(fullPath, shortPath, buflen);
		#else
		ret = wfs::apifGetShortPathNameW(fullPath, shortPath, buflen);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetShortPathNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
UINT __stdcall hookGetTempFileNameA(LPCSTR pathName, LPCSTR prefix, UINT unique, LPSTR tempFileName)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetTempFileNameA(pathName, prefix, unique, tempFileName);
//#endif
	GetCaller();
	BEGSERIALIZE(szGetTempFileNameA, hookGetTempFileNameA);
	LOGWFS(szGetTempFileNameA, pathName, false);
	LogCaller();

	UINT    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szGetTempFileNameA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
//		#ifndef MERGEDRV
		ret = apifGetTempFileNameA(fullPath, prefix, unique, tempFileName);
//		#else
//		ret = wfs::apifGetTempFileNameA(fullPath, prefix, unique, tempFileName);
//		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetTempFileNameA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
UINT __stdcall hookGetTempFileNameW(LPCWSTR pathName, LPCWSTR prefix, UINT unique, LPWSTR tempFileName)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetTempFileNameW(pathName, prefix, unique, tempFileName);
//#endif
	GetCaller();
	BEGSERIALIZE(szGetTempFileNameW, hookGetTempFileNameW);
	LOGWFS(szGetTempFileNameW, pathName, false);
	LogCaller();

	UINT    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szGetTempFileNameW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
//		#ifndef MERGEDRV
		ret = apifGetTempFileNameW(fullPath, prefix, unique, tempFileName);
//		#else
//		ret = wfs::apifGetTempFileNameW(fullPath, prefix, unique, tempFileName);
//		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetTempFileNameW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetVolumeInformationA(LPCSTR rootPathName, LPSTR volNameBuffer, DWORD volNameSize, DWORD* pSerialNumber, DWORD* pMaxComponentLen, DWORD* pFlags, LPSTR fsNameBuffer, DWORD fsNameSize)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetVolumeInformationA(rootPathName, volNameBuffer, volNameSize, pSerialNumber, pMaxComponentLen, pFlags, fsNameBuffer, fsNameSize);
//#endif
	GetCaller();
	BEGSERIALIZE(szGetVolumeInformationA, hookGetVolumeInformationA);
	LOGWFS(szGetVolumeInformationA, rootPathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(rootPathName, fullPath, dIt, szGetVolumeInformationA);

	if( fake )
	{
#ifdef DRVVIRTS
		if( dIt->virtdir )
		{
			ret = TRUE;
			err = 0;
			if( pMaxComponentLen )
			   *pMaxComponentLen = MAX_PATH;
			if( pFlags )
			   *pFlags = FS_CASE_IS_PRESERVED | FS_UNICODE_STORED_ON_DISK;
			if( fsNameBuffer && fsNameSize )
				strncpy(fsNameBuffer, "JPEFS", fsNameSize);
		}
		else
#endif
			fullPath[3] = '\0';
	}


#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
	}
	else
#endif
	{
		ByPassDrvBeg();
//		#ifndef MERGEDRV
		ret = apifGetVolumeInformationA(fullPath, volNameBuffer, volNameSize, pSerialNumber, pMaxComponentLen, pFlags, fsNameBuffer, fsNameSize);
//		#else
//		ret = wfs::apifGetVolumeInformationA(fullPath, volNameBuffer, volNameSize, pSerialNumber, pMaxComponentLen, pFlags, fsNameBuffer, fsNameSize);
//		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fake && ret )
	{
		if( volNameBuffer && volNameSize )
			strncpy(volNameBuffer, dIt->volumeA.c_str(), volNameSize);

		if( pSerialNumber )
		   *pSerialNumber = dIt->serialno;
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetVolumeInformationA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetVolumeInformationW(LPCWSTR rootPathName, LPWSTR volNameBuffer, DWORD volNameSize, DWORD* pSerialNumber, DWORD* pMaxComponentLen, DWORD* pFlags, LPWSTR fsNameBuffer, DWORD fsNameSize)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetVolumeInformationW(rootPathName, volNameBuffer, volNameSize, pSerialNumber, pMaxComponentLen, pFlags, fsNameBuffer, fsNameSize);
//#endif
	GetCaller();
	BEGSERIALIZE(szGetVolumeInformationW, hookGetVolumeInformationW);
	LOGWFS(szGetVolumeInformationW, rootPathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(rootPathName, fullPath, dIt, szGetVolumeInformationW);

	if( fake )
	{
#ifdef DRVVIRTS
		if( dIt->virtdir )
		{
			ret = TRUE;
			err = 0;
			if( pMaxComponentLen )
			   *pMaxComponentLen = MAX_PATH;
			if( pFlags )
			   *pFlags = FS_CASE_IS_PRESERVED | FS_UNICODE_STORED_ON_DISK;
			if( fsNameBuffer && fsNameSize )
				wcsncpy(fsNameBuffer, L"JPEFS", fsNameSize);
		}
		else
#endif
			fullPath[3] = L'\0';
	}

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
	}
	else
#endif
	{
		ByPassDrvBeg();
//		#ifndef MERGEDRV
		ret = apifGetVolumeInformationW(fullPath, volNameBuffer, volNameSize, pSerialNumber, pMaxComponentLen, pFlags, fsNameBuffer, fsNameSize);
//		#else
//		ret = wfs::apifGetVolumeInformationW(fullPath, volNameBuffer, volNameSize, pSerialNumber, pMaxComponentLen, pFlags, fsNameBuffer, fsNameSize);
//		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( fake && ret )
	{
		if( volNameBuffer && volNameSize )
			wcsncpy(volNameBuffer, dIt->volumeW.c_str(), volNameSize);

		if( pSerialNumber )
		   *pSerialNumber = dIt->serialno;
	}

	LOGRET(ret);
	ENDSERIALIZE(szGetVolumeInformationW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
HINSTANCE __stdcall hookLoadLibraryA(LPCSTR fileName)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifLoadLibraryA(fileName);
#endif
	GetCaller();
	BEGSERIALIZE(szLoadLibraryA, hookLoadLibraryA);
	LOGWFS(szLoadLibraryA, fileName, false);
	LogCaller();

	HINSTANCE ret;
	DWORD     err;
	driveIt   dIt;
	char      fullPath[MAXPATH];
	bool      fake = CheckMyDrive(fileName, fullPath, dIt, szLoadLibraryA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = NULL;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifLoadLibraryA(fullPath);
		#else
		ret = wfs::apifLoadLibraryA(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifLoadLibraryW(fileName);
#endif
	GetCaller();
	BEGSERIALIZE(szLoadLibraryW, hookLoadLibraryW);
	LOGWFS(szLoadLibraryW, fileName, false);
	LogCaller();

	HINSTANCE ret;
	DWORD     err;
	driveIt   dIt;
	WCHAR     fullPath[MAXPATH];
	bool      fake = CheckMyDrive(fileName, fullPath, dIt, szLoadLibraryW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = NULL;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifLoadLibraryW(fullPath);
		#else
		ret = wfs::apifLoadLibraryW(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifLoadLibraryExA(fileName, hFile, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szLoadLibraryExA, hookLoadLibraryExA);
	LOGWFS(szLoadLibraryExA, fileName, false);
	LogCaller();

	HINSTANCE ret;
	DWORD     err;
	driveIt   dIt;
	char      fullPath[MAXPATH];
	bool      fake = CheckMyDrive(fileName, fullPath, dIt, szLoadLibraryExA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = NULL;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifLoadLibraryExA(fullPath, hFile, flags);
		#else
		ret = wfs::apifLoadLibraryExA(fullPath, hFile, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifLoadLibraryExW(fileName, hFile, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szLoadLibraryExW, hookLoadLibraryExW);
	LOGWFS(szLoadLibraryExW, fileName, false);
	LogCaller();

	HINSTANCE ret;
	DWORD     err;
	driveIt   dIt;
	WCHAR     fullPath[MAXPATH];
	bool      fake = CheckMyDrive(fileName, fullPath, dIt, szLoadLibraryExW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = NULL;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifLoadLibraryExW(fullPath, hFile, flags);
		#else
		ret = wfs::apifLoadLibraryExW(fullPath, hFile, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifMoveFileA(oldFileName, newFileName);
#endif
	GetCaller();
	BEGSERIALIZE(szMoveFileA, hookMoveFileA);
	LOGWFS(szMoveFileA, oldFileName, false);
	LOGWFS(szMoveFileA, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	char    oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szMoveFileA);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szMoveFileA);

#ifdef DRVVIRTS
	if( (oldfake && oIt->virtdir) || (newfake && nIt->virtdir) )
	{
		if( oldfake && oIt->virtdir )
			ret = oIt->virtIt->FileMove(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str());
		else
			ret = nIt->virtIt->FileMove(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str());

		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifMoveFileA(oldfullPath, newfullPath);
		#else
		ret = wfs::apifMoveFileA(oldfullPath, newfullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_stricmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifMoveFileW(oldFileName, newFileName);
#endif
	GetCaller();
	BEGSERIALIZE(szMoveFileW, hookMoveFileW);
	LOGWFS(szMoveFileW, oldFileName, false);
	LOGWFS(szMoveFileW, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	WCHAR   oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szMoveFileW);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szMoveFileW);

#ifdef DRVVIRTS
	if( (oldfake && oIt->virtdir) || (newfake && nIt->virtdir) )
	{
		if( oldfake && oIt->virtdir )
			ret = oIt->virtIt->FileMove(oldfullPath, newfullPath);
		else
			ret = nIt->virtIt->FileMove(oldfullPath, newfullPath);

		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifMoveFileW(oldfullPath, newfullPath);
		#else
		ret = wfs::apifMoveFileW(oldfullPath, newfullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_wcsicmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifMoveFileExA(oldFileName, newFileName, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szMoveFileExA, hookMoveFileExA);
	LOGWFS(szMoveFileExA, oldFileName, false);
	LOGWFS(szMoveFileExA, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	char    oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szMoveFileExA);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szMoveFileExA);

#ifdef DRVVIRTS
	if( (oldfake && oIt->virtdir) || (newfake && nIt->virtdir) )
	{
		if( oldfake && oIt->virtdir )
			ret = oIt->virtIt->FileMove(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str());
		else
			ret = nIt->virtIt->FileMove(CharToWChar(oldfullPath).c_str(), CharToWChar(newfullPath).c_str());

		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifMoveFileExA(oldfullPath, newfullPath, flags);
		#else
		ret = wfs::apifMoveFileExA(oldfullPath, newfullPath, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_stricmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifMoveFileExW(oldFileName, newFileName, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szMoveFileExW, hookMoveFileExW);
	LOGWFS(szMoveFileExW, oldFileName, false);
	LOGWFS(szMoveFileExW, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	WCHAR   oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szMoveFileExW);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szMoveFileExW);

#ifdef DRVVIRTS
	if( (oldfake && oIt->virtdir) || (newfake && nIt->virtdir) )
	{
		if( oldfake && oIt->virtdir )
			ret = oIt->virtIt->FileMove(oldfullPath, newfullPath);
		else
			ret = nIt->virtIt->FileMove(oldfullPath, newfullPath);

		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifMoveFileExW(oldfullPath, newfullPath, flags);
		#else
		ret = wfs::apifMoveFileExW(oldfullPath, newfullPath, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_wcsicmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifMoveFileWithProgressA(oldFileName, newFileName, progRoutine, data, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szMoveFileWithProgressA, hookMoveFileWithProgressA);
	LOGWFS(szMoveFileWithProgressA, oldFileName, false);
	LOGWFS(szMoveFileWithProgressA, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	char    oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szMoveFileWithProgressA);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szMoveFileWithProgressA);

#ifdef DRVVIRTS
	if( (oldfake && oIt->virtdir) || (newfake && nIt->virtdir) )
	{
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifMoveFileWithProgressA(oldfullPath, newfullPath, progRoutine, data, flags);
		#else
		ret = wfs::apifMoveFileWithProgressA(oldfullPath, newfullPath, progRoutine, data, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_stricmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifMoveFileWithProgressW(oldFileName, newFileName, progRoutine, data, flags);
#endif
	GetCaller();
	BEGSERIALIZE(szMoveFileWithProgressW, hookMoveFileWithProgressW);
	LOGWFS(szMoveFileWithProgressW, oldFileName, false);
	LOGWFS(szMoveFileWithProgressW, newFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt oIt, nIt;
	WCHAR   oldfullPath[MAXPATH], newfullPath[MAXPATH];
	bool    oldfake = CheckMyDrive(oldFileName, oldfullPath, oIt, szMoveFileWithProgressW);
	bool    newfake = CheckMyDrive(newFileName, newfullPath, nIt, szMoveFileWithProgressW);

#ifdef DRVVIRTS
	if( (oldfake && oIt->virtdir) || (newfake && nIt->virtdir) )
	{
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifMoveFileWithProgressW(oldfullPath, newfullPath, progRoutine, data, flags);
		#else
		ret = wfs::apifMoveFileWithProgressW(oldfullPath, newfullPath, progRoutine, data, flags);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	if( ret && (_wcsicmp(oldfullPath, newfullPath) != 0) )
	{
		if( oldfake && oIt->crypttype ) CryptIt(newfullPath, oIt, false);
		if( newfake && nIt->crypttype ) CryptIt(newfullPath, nIt, true);
	}

	LOGRET(ret);
	ENDSERIALIZE(szMoveFileWithProgressW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryA(LPCSTR pathName)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifRemoveDirectoryA(pathName);
#endif
	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryA, hookRemoveDirectoryA);
	LOGWFS(szRemoveDirectoryA, pathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szRemoveDirectoryA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->SDirDelete(CharToWChar(fullPath).c_str());
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifRemoveDirectoryA(fullPath);
		#else
		ret = wfs::apifRemoveDirectoryA(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifRemoveDirectoryW(pathName);
#endif
	GetCaller();
	BEGSERIALIZE(szRemoveDirectoryW, hookRemoveDirectoryW);
	LOGWFS(szRemoveDirectoryW, pathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szRemoveDirectoryW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->SDirDelete(fullPath);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifRemoveDirectoryW(fullPath);
		#else
		ret = wfs::apifRemoveDirectoryW(fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szRemoveDirectoryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookReplaceFileA(LPCSTR newFileName, LPCSTR oldFileName, LPCSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifReplaceFileA(newFileName, oldFileName, bakFileName, flags, exclude, resv);
#endif
	GetCaller();
	BEGSERIALIZE(szReplaceFileA, hookReplaceFileA);
	LOGWFS(szReplaceFileA, newFileName, false);
	LOGWFS(szReplaceFileA, oldFileName, false);
	LOGWFS(szReplaceFileA, bakFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt nIt, oIt, bIt;
	char    newFullPath[MAXPATH], oldFullPath[MAXPATH], bakFullPath[MAXPATH];
	bool    nfake = CheckMyDrive(newFileName, newFullPath, nIt, szReplaceFileA);
	bool    ofake = CheckMyDrive(oldFileName, oldFullPath, oIt, szReplaceFileA);
	bool    bfake = CheckMyDrive(bakFileName, bakFullPath, bIt, szReplaceFileA);

#ifdef DRVVIRTS
	if( (nfake && nIt->virtdir) || (ofake && oIt->virtdir) || (bfake && bIt->virtdir) )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifReplaceFileA(newFullPath, oldFullPath, bakFullPath, flags, exclude, resv);
		#else
		ret = wfs::apifReplaceFileA(newFullPath, oldFullPath, bakFullPath, flags, exclude, resv);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szReplaceFileA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookReplaceFileW(LPCWSTR newFileName, LPCWSTR oldFileName, LPCWSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifReplaceFileW(newFileName, oldFileName, bakFileName, flags, exclude, resv);
#endif
	GetCaller();
	BEGSERIALIZE(szReplaceFileW, hookReplaceFileW);
	LOGWFS(szReplaceFileW, newFileName, false);
	LOGWFS(szReplaceFileW, oldFileName, false);
	LOGWFS(szReplaceFileW, bakFileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt nIt, oIt, bIt;
	WCHAR   newFullPath[MAXPATH], oldFullPath[MAXPATH], bakFullPath[MAXPATH];
	bool    nfake = CheckMyDrive(newFileName, newFullPath, nIt, szReplaceFileW);
	bool    ofake = CheckMyDrive(oldFileName, oldFullPath, oIt, szReplaceFileW);
	bool    bfake = CheckMyDrive(bakFileName, bakFullPath, bIt, szReplaceFileW);

#ifdef DRVVIRTS
	if( (nfake && nIt->virtdir) || (ofake && oIt->virtdir) || (bfake && bIt->virtdir) )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifReplaceFileW(newFullPath, oldFullPath, bakFullPath, flags, exclude, resv);
		#else
		ret = wfs::apifReplaceFileW(newFullPath, oldFullPath, bakFullPath, flags, exclude, resv);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szReplaceFileW);
	SetLastError(err);
	return ret;
}

//#ifdef _LOGBUILD
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
DWORD __stdcall hookSearchPathA(LPCSTR path, LPCSTR fileName, LPCSTR ext, DWORD buflen, LPSTR buffer, LPSTR* filePart)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSearchPathA(path, fileName, ext, buflen, buffer, filePart);
#endif
	GetCaller();
	BEGSERIALIZE(szSearchPathA,     hookSearchPathA);
	LOGWFS(szSearchPathA, path,     false);
	LOGWFS(szSearchPathA, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szSearchPathA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;

		if( !path )
		{
			ret = GetFullPathNameA(fileName, buflen, buffer, filePart);
			err = GetLastError();
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSearchPathA(path, fullPath, ext, buflen, buffer, filePart);
		#else
		ret = wfs::apifSearchPathA(path, fullPath, ext, buflen, buffer, filePart);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSearchPathA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
DWORD __stdcall hookSearchPathW(LPCWSTR path, LPCWSTR fileName, LPCWSTR ext, DWORD buflen, LPWSTR buffer, LPWSTR* filePart)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSearchPathW(path, fileName, ext, buflen, buffer, filePart);
#endif
	GetCaller();
	BEGSERIALIZE(szSearchPathW,     hookSearchPathW);
	LOGWFS(szSearchPathW, path,     false);
	LOGWFS(szSearchPathW, fileName, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szSearchPathW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;

		if( !path )
		{
			ret = ntGetFullPathNameW(fileName, buflen, buffer, filePart);
			err = GetLastError();
		}
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSearchPathW(path, fullPath, ext, buflen, buffer, filePart);
		#else
		ret = wfs::apifSearchPathW(path, fullPath, ext, buflen, buffer, filePart);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSearchPathW);
	SetLastError(err);
	return ret;
}
//#endif

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetCurrentDirectoryA(LPCSTR pathName)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetCurrentDirectoryA(pathName);
#endif
	GetCaller();
	BEGSERIALIZE(szSetCurrentDirectoryA, hookSetCurrentDirectoryA);
	LOGWFS(szSetCurrentDirectoryA, pathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szSetCurrentDirectoryA);

	if( fake )
	{
		DWORD attrs;

		if( dIt->virtdir )
		{
			attrs = dIt->virtIt->FileAttrs(CharToWChar(fullPath).c_str());
		}
		else
		{
			ByPassDrvBeg();
			attrs = GetFileAttributesA(fullPath);
			ByPassDrvEnd();
		}

		if( attrs != 0xFFFFFFFF )
		{
			dIt->curdirA = fullPath;
			dIt->curdirW = CharToWChar(fullPath);
//			dIt->curdirW = CharToWChar(fullPath, dIt->curdirW);
			gCurDrv      = dIt->drive;
			ret          = TRUE;
			err          = 0;
		}
		else
		{
			ret         = FALSE;
			err         = ERROR_PATH_NOT_FOUND;
		}
	}
	else
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSetCurrentDirectoryA(pathName);
		#else
		ret = wfs::apifSetCurrentDirectoryA(pathName);
		#endif
		err = GetLastError();
		ByPassDrvEnd();

		if( ret )
			gCurDrv = *fullPath;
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetCurrentDirectoryW(pathName);
#endif
	GetCaller();
	BEGSERIALIZE(szSetCurrentDirectoryW, hookSetCurrentDirectoryW);
	LOGWFS(szSetCurrentDirectoryW, pathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szSetCurrentDirectoryW);

	if( fake )
	{
		DWORD attrs;

		if( dIt->virtdir )
		{
			attrs = dIt->virtIt->FileAttrs(fullPath);
		}
		else
		{
			ByPassDrvBeg();
			attrs = ntGetFileAttributesW(fullPath);
			ByPassDrvEnd();
		}

		if( attrs != 0xFFFFFFFF )
		{
			dIt->curdirA = WCharToChar(fullPath);
//			dIt->curdirA = WCharToChar(fullPath, dIt->curdirA);
			dIt->curdirW = fullPath;
			gCurDrv      = dIt->drive;
			ret          = TRUE;
			err          = 0;
		}
		else
		{
			ret         = FALSE;
			err         = ERROR_PATH_NOT_FOUND;
		}
	}
	else
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSetCurrentDirectoryW(pathName);
		#else
		ret = wfs::apifSetCurrentDirectoryW(pathName);
		#endif
		err = GetLastError();
		ByPassDrvEnd();

		if( ret )
			gCurDrv = (char)*fullPath;
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetCurrentDirectoryW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetFileAttributesA(LPCSTR fileName, DWORD fileAttrs)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetFileAttributesA(fileName, fileAttrs);
#endif
	GetCaller();
	BEGSERIALIZE(szSetFileAttributesA, hookSetFileAttributesA);
	LOGWFS(szSetFileAttributesA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szSetFileAttributesA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->FileAttrs(CharToWChar(fullPath).c_str(), fileAttrs);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSetFileAttributesA(fullPath, fileAttrs);
		#else
		ret = wfs::apifSetFileAttributesA(fullPath, fileAttrs);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetFileAttributesW(fileName, fileAttrs);
#endif
	GetCaller();
	BEGSERIALIZE(szSetFileAttributesW, hookSetFileAttributesW);
	LOGWFS(szSetFileAttributesW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szSetFileAttributesW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = dIt->virtIt->FileAttrs(fullPath, fileAttrs);
		err = GetLastError();
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSetFileAttributesW(fullPath, fileAttrs);
		#else
		ret = wfs::apifSetFileAttributesW(fullPath, fileAttrs);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetFileSecurityA(fileName, si, sd);
#endif
	GetCaller();
	BEGSERIALIZE(szSetFileSecurityA, hookSetFileSecurityA);
	LOGWFS(szSetFileSecurityA, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szSetFileSecurityA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSetFileSecurityA(fullPath, si, sd);
		#else
		ret = wfs::apifSetFileSecurityA(fullPath, si, sd);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetFileSecurityW(fileName, si, sd);
#endif
	GetCaller();
	BEGSERIALIZE(szSetFileSecurityW, hookSetFileSecurityW);
	LOGWFS(szSetFileSecurityW, fileName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(fileName, fullPath, dIt, szSetFileSecurityW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifSetFileSecurityW(fullPath, si, sd);
		#else
		ret = wfs::apifSetFileSecurityW(fullPath, si, sd);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetFileSecurityW);
	SetLastError(err);
	return ret;
}

#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetVolumeLabelA(LPCSTR rootPathName, LPCSTR volName)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetVolumeLabelA(rootPathName, volName);
//#endif
	GetCaller();
	BEGSERIALIZE(szSetVolumeLabelA, hookSetVolumeLabelA);
	LOGWFS(szSetVolumeLabelA, rootPathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(rootPathName, fullPath, dIt, szSetVolumeLabelA);

	if( fake )
	{
		dIt->volumeA = volName;
		dIt->volumeW = CharToWChar(volName);
//		dIt->volumeW = CharToWChar(volName, dIt->volumeW);
		ret          = TRUE;
		err          = 0;
	}
	else
	{
		ByPassDrvBeg();
//		#ifndef MERGEDRV
		ret = apifSetVolumeLabelA(rootPathName, volName);
//		#else
//		ret = wfs::apifSetVolumeLabelA(rootPathName, volName);
//		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetVolumeLabelA);
	SetLastError(err);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetVolumeLabelW(LPCWSTR rootPathName, LPCWSTR volName)
{
//#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifSetVolumeLabelW(rootPathName, volName);
//#endif
	GetCaller();
	BEGSERIALIZE(szSetVolumeLabelW, hookSetVolumeLabelW);
	LOGWFS(szSetVolumeLabelW, rootPathName, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(rootPathName, fullPath, dIt, szSetVolumeLabelW);

	if( fake )
	{
		dIt->volumeA = WCharToChar(volName);
//		dIt->volumeA = WCharToChar(volName, dIt->volumeA);
		dIt->volumeW = volName;
		ret          = TRUE;
		err          = 0;
	}
	else
	{
		ByPassDrvBeg();
//		#ifndef MERGEDRV
		ret = apifSetVolumeLabelW(rootPathName, volName);
//		#else
//		ret = wfs::apifSetVolumeLabelW(rootPathName, volName);
//		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szSetVolumeLabelW);
	SetLastError(err);
	return ret;
}

#ifdef  REDIRPRF
#ifdef _HOOKWFS9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
UINT __stdcall hookGetPrivateProfileIntA(LPCSTR sect, LPCSTR key, INT def, LPCSTR iniFile)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileIntA(sect, key, def, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileIntA, hookGetPrivateProfileIntA);
	LOGWFS(szGetPrivateProfileIntA, sect, false);
	LogCaller();

	UINT    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileIntA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileIntA(sect, key, def, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileIntA(sect, key, def, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileIntW(sect, key, def, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileIntW, hookGetPrivateProfileIntW);
	LOGWFS(szGetPrivateProfileIntW, sect, false);
	LogCaller();

	UINT    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileIntW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileIntW(sect, key, def, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileIntW(sect, key, def, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileSectionA(sect, str, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionA, hookGetPrivateProfileSectionA);
	LOGWFS(szGetPrivateProfileSectionA, sect, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileSectionA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionA(sect, str, size, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileSectionA(sect, str, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileSectionW(sect, str, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionW, hookGetPrivateProfileSectionW);
	LOGWFS(szGetPrivateProfileSectionW, sect, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileSectionW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionW(sect, str, size, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileSectionW(sect, str, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileSectionNamesA(str, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionNamesA, hookGetPrivateProfileSectionNamesA);
	LOGWFS(szGetPrivateProfileSectionNamesA, (LPCSTR)NULL, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileSectionNamesA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionNamesA(str, size, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileSectionNamesA(str, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileSectionNamesW(str, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileSectionNamesW, hookGetPrivateProfileSectionNamesW);
	LOGWFS(szGetPrivateProfileSectionNamesW, (LPCSTR)NULL, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileSectionNamesW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileSectionNamesW(str, size, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileSectionNamesW(str, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileStringA(sect, key, def, str, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStringA, hookGetPrivateProfileStringA);
	LOGWFS(szGetPrivateProfileStringA, sect, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileStringA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileStringA(sect, key, def, str, size, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileStringA(sect, key, def, str, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileStringW(sect, key, def, str, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStringW, hookGetPrivateProfileStringW);
	LOGWFS(szGetPrivateProfileStringW, sect, false);
	LogCaller();

	DWORD   ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileStringW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = 0;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileStringW(sect, key, def, str, size, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileStringW(sect, key, def, str, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileStructA(sect, key, pStruct, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStructA, hookGetPrivateProfileStructA);
	LOGWFS(szGetPrivateProfileStructA, sect, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileStructA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileStructA(sect, key, pStruct, size, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileStructA(sect, key, pStruct, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifGetPrivateProfileStructW(sect, key, pStruct, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szGetPrivateProfileStructW, hookGetPrivateProfileStructW);
	LOGWFS(szGetPrivateProfileStructW, sect, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szGetPrivateProfileStructW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifGetPrivateProfileStructW(sect, key, pStruct, size, fullPath);
		#else
		ret = wfs::apifGetPrivateProfileStructW(sect, key, pStruct, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifWritePrivateProfileSectionA(sect, str, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szWritePrivateProfileSectionA, hookWritePrivateProfileSectionA);
	LOGWFS(szWritePrivateProfileSectionA, sect, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szWritePrivateProfileSectionA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifWritePrivateProfileSectionA(sect, str, fullPath);
		#else
		ret = wfs::apifWritePrivateProfileSectionA(sect, str, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifWritePrivateProfileSectionW(sect, str, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szWritePrivateProfileSectionW, hookWritePrivateProfileSectionW);
	LOGWFS(szWritePrivateProfileSectionW, sect, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szWritePrivateProfileSectionW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifWritePrivateProfileSectionW(sect, str, fullPath);
		#else
		ret = wfs::apifWritePrivateProfileSectionW(sect, str, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifWritePrivateProfileStringA(sect, key, str, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStringA, hookWritePrivateProfileStringA);
	LOGWFS(szWritePrivateProfileStringA, sect, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szWritePrivateProfileStringA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifWritePrivateProfileStringA(sect, key, str, fullPath);
		#else
		ret = wfs::apifWritePrivateProfileStringA(sect, key, str, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifWritePrivateProfileStringW(sect, key, str, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStringW, hookWritePrivateProfileStringW);
	LOGWFS(szWritePrivateProfileStringW, sect, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szWritePrivateProfileStringW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifWritePrivateProfileStringW(sect, key, str, fullPath);
		#else
		ret = wfs::apifWritePrivateProfileStringW(sect, key, str, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifWritePrivateProfileStructA(sect, key, pStruct, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStructA, hookWritePrivateProfileStructA);
	LOGWFS(szWritePrivateProfileStructA, sect, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szWritePrivateProfileStructA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifWritePrivateProfileStructA(sect, key, pStruct, size, fullPath);
		#else
		ret = wfs::apifWritePrivateProfileStructA(sect, key, pStruct, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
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
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifWritePrivateProfileStructW(sect, key, pStruct, size, iniFile);
#endif
	GetCaller();
	BEGSERIALIZE(szWritePrivateProfileStructW, hookWritePrivateProfileStructW);
	LOGWFS(szWritePrivateProfileStructW, sect, false);
	LogCaller();

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(iniFile, fullPath, dIt, szWritePrivateProfileStructW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifWritePrivateProfileStructW(sect, key, pStruct, size, fullPath);
		#else
		ret = wfs::apifWritePrivateProfileStructW(sect, key, pStruct, size, fullPath);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	ENDSERIALIZE(szWritePrivateProfileStructW);
	SetLastError(err);
	return ret;
}

#endif // REDIRPRF

#ifdef _TGTVista
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryTransactedA(LPCSTR tmpltDir, LPCSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCreateDirectoryTransactedA(tmpltDir, pathName, sa, hTransaction);
#endif

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szCreateDirectoryTransactedA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCreateDirectoryTransactedA(tmpltDir, fullPath, sa, hTransaction);
		#else
		ret = wfs::apifCreateDirectoryTransactedA(tmpltDir, fullPath, sa, hTransaction);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookCreateDirectoryTransactedW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifCreateDirectoryTransactedW(tmpltDir, pathName, sa, hTransaction);
#endif

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szCreateDirectoryTransactedW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifCreateDirectoryTransactedW(tmpltDir, fullPath, sa, hTransaction);
		#else
		ret = wfs::apifCreateDirectoryTransactedW(tmpltDir, fullPath, sa, hTransaction);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryTransactedA(LPCSTR pathName, HANDLE hTransaction)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifRemoveDirectoryTransactedA(pathName, hTransaction);
#endif

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	char    fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szRemoveDirectoryTransactedA);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifRemoveDirectoryTransactedA(fullPath, hTransaction);
		#else
		ret = wfs::apifRemoveDirectoryTransactedA(fullPath, hTransaction);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookRemoveDirectoryTransactedW(LPCWSTR pathName, HANDLE hTransaction)
{
#ifndef MERGEDRV
	if( gCallSyst || gByPassDrv )
		return apifRemoveDirectoryTransactedW(pathName, hTransaction);
#endif

	BOOL    ret;
	DWORD   err;
	driveIt dIt;
	WCHAR   fullPath[MAXPATH];
	bool    fake = CheckMyDrive(pathName, fullPath, dIt, szRemoveDirectoryTransactedW);

#ifdef DRVVIRTS
	if( fake && dIt->virtdir )
	{
		ret = FALSE;
		err = ERROR_ACCESS_DENIED;
	}
	else
#endif
	{
		ByPassDrvBeg();
		#ifndef MERGEDRV
		ret = apifRemoveDirectoryTransactedW(fullPath, hTransaction);
		#else
		ret = wfs::apifRemoveDirectoryTransactedW(fullPath, hTransaction);
		#endif
		err = GetLastError();
		ByPassDrvEnd();
	}

	LOGRET(ret);
	SetLastError(err);
	return ret;
}
#endif // _TGTVista

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool CheckMyDrive(LPCSTR fileName, LPSTR fullPath, driveIt& dIt, LPCSTR function)
{
	*fullPath = '\0';
	ByPassDrvBeg();

	if( fileName )
	{
		LPSTR file;
		GetFullPathNameA(fileName, MAXPATH, fullPath, &file);
	}
	else
		GetCurrentDirectoryA(MAXPATH, fullPath);

	ByPassDrvEnd();

	if( strstr(fullPath, "\\\\.\\") == fullPath )
	{
		if( _strnicmp(fullPath+4, "pipe", 4) )
			strcpy(fullPath, fullPath+4);
	}

	#ifdef _LOGWFS
	{
		CHAR    msg1[2048], msg2[2048];
		_snprintf(msg1, SIZEOF(msg1), "%s: called  - fileName=\"%s\"", function, fileName ? fileName : "<null>");
		_snprintf(msg2, SIZEOF(msg2), "%s:           fullPath=\"%s\"", function, fullPath);
		LOGWFS (msg1, (LPCSTR)NULL, false);
		LOGWFS (msg2, (LPCSTR)NULL, false);
	}
	#endif

//	for( dIt = gDrives.begin(); dIt != gDrives.end(); ++dIt )
	for( dIt = gDriveBegIt; dIt != gDriveEndIt; ++dIt )
	{
		if( dIt->drive == *fullPath )
		{
#ifdef DRVVIRTS
			if( !dIt->virtdir )
#endif
			{
				char dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
				_splitpath(fullPath, NULL, dir, fnm, ext);
				_snprintf (fullPath, SIZEOF(fullPath), "%s%s%s%s", dIt->pathA.c_str(), dir, fnm, ext);

				#ifdef _LOGWFS
				CHAR    msg1[2048], msg2[2048];
				_snprintf(msg1, SIZEOF(msg1), "%s: changed - fileName=\"%s\"", function, fileName ? fileName : "<null>");
				_snprintf(msg2, SIZEOF(msg2), "%s:           fullPath=\"%s\"", function, fullPath);
				LOGWFS (msg1, (LPCSTR)NULL, false);
				LOGWFS (msg2, (LPCSTR)NULL, false);
				#endif
			}

			return true;
		}
	}

	if( fileName )
		strcpy(fullPath, fileName);
	else
		*fullPath = '\0';

	return false;
}

// ----------------------------------------------------------------------------
bool CheckMyDrive(LPCWSTR fileName, LPWSTR fullPath, driveIt& dIt, LPCSTR function)
{
	*fullPath = L'\0';
	ByPassDrvBeg();

	if( fileName )
	{
		LPWSTR file;
		ntGetFullPathNameW(fileName, MAXPATH, fullPath, &file);
	}
	else
		ntGetCurrentDirectoryW(MAXPATH, fullPath);

	ByPassDrvEnd();

	if( wcsstr(fullPath, L"\\\\.\\") == fullPath )
	{
		if( _wcsnicmp(fullPath+4, L"pipe", 4) )
			wcscpy(fullPath, fullPath+4);
	}

	#ifdef _LOGWFS
	{
		WCHAR    msg1[2048], msg2[2048];
		_snwprintf(msg1, SIZEOF(msg1), L"%S: called  - fileName=\"%s\"", function, fileName ? fileName : L"<null>");
		_snwprintf(msg2, SIZEOF(msg2), L"%S:           fullPath=\"%s\"", function, fullPath);
		LOGWFS  (msg1, (LPCWSTR)NULL,  false);
		LOGWFS  (msg2, (LPCWSTR)NULL,  false);
	}
	#endif

//	for( dIt = gDrives.begin(); dIt != gDrives.end(); ++dIt )
	for( dIt = gDriveBegIt; dIt != gDriveEndIt; ++dIt )
	{
		if( dIt->drive == (char)*fullPath )
		{
#ifdef DRVVIRTS
			if( !dIt->virtdir )
#endif
			{
				WCHAR dir[MAXPATH], fnm[MAXPATH], ext[MAXPATH];
				_wsplitpath(fullPath, NULL, dir, fnm, ext);
				_snwprintf (fullPath, SIZEOF(fullPath), L"%s%s%s%s", dIt->pathW.c_str(), dir, fnm, ext);

				#ifdef _LOGWFS
				WCHAR    msg1[2048], msg2[2048];
				_snwprintf(msg1, SIZEOF(msg1), L"%S: changed - fileName=\"%s\"", function, fileName ? fileName : L"<null>");
				_snwprintf(msg2, SIZEOF(msg2), L"%S:           fullPath=\"%s\"", function, fullPath);
				LOGWFS  (msg1, (LPCWSTR)NULL,  false);
				LOGWFS  (msg2, (LPCWSTR)NULL,  false);
				#endif
			}

			return true;
		}
	}

	if( fileName )
		wcscpy(fullPath, fileName);
	else
		*fullPath = L'\0';

	return false;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool GetPassword(astring* pwd, castring& vol, char drive);

// ----------------------------------------------------------------------------
void CryptInit()
{
	LOGWFS("fakeDrvs::CryptInit - entering", (LPCSTR)NULL, false);

#if PIPEVERS > PIPEVERS2
	if( !gPipeData.justPipeDat )
#endif
	{
		char    modPath[MAXPATH],   modDrv[MAXPATH], modDir[MAXPATH];
		char    curdir [MAXPATH],   pth   [MAXPATH], drv[] = "C";
		astring base,   sect,   vol, pwd, path;
		BYTE    type,   crypt;
		bool    use,    names;
		DWORD   sno;
#ifdef DRVVIRTS
		bool    virtd,  rdOnly, ramd;
		DWORD   size;
#endif
		#ifdef _LOGWFS
		astring msg;
		#endif

		strcpy(modPath, gwfsprf2A);
		_splitpath(modPath, modDrv, modDir, NULL, NULL);

		gCurDrv = *modPath;

		static jpeKeyVal jkvsBase[] =
		{
			jkvBool, "Use",  &gFakeDrvs,
			jkvAStr, "Path", &base
		};

		static jpeKeyVal jkvsDrive[] =
		{
			jkvBool,  "Use",          &use,
			jkvByte,  "CryptType",    &crypt,
			jkvByte,  "DriveType",    &type,
			jkvBool,  "EncryptNames", &names,
			jkvAStr,  "Password",     &pwd,
			jkvAStr,  "Path",         &path,
			jkvDword, "Serial#",      &sno,
			jkvAStr,  "Volume",       &vol,
#ifdef DRVVIRTS
			jkvBool,  "ReadOnly",     &rdOnly,
			jkvDword, "Size",         &size,
			jkvBool,  "Virtualize",   &virtd,
#endif
		};

		GetIniSectVals(SECTMAIN, jkvsBase, SIZEOF(jkvsBase));

		if( !gFakeDrvs || !base.size() )
		{
			LOGWFS("fakeDrvs::CryptInit - exiting(no drives)", (LPCSTR)NULL, false);
			return;
		}

		#ifdef _LOGWFS
		{
			astring msg = astring("CryptInit: Drive base=") + base;
			LOGWFS (msg.c_str(), (LPCSTR)NULL, false);
		}
		#endif

//		CryptDrive cd;

		for( char drive = 'A'; drive <= 'Z'; drive++ )
		{
			drv[0] = drive;
			use    = true;
			names  = false;
			sno    = type = crypt = 0;
			vol    = pwd  = path  = "";
			sect   = astring(SECTMAIN) + drv;
#ifdef DRVVIRTS
			rdOnly = true;
			virtd  = ramd = false;
			size   = 0;
#endif
			#ifdef _LOGWFS
			msg = "CryptInit0: sect=" + sect;
			LOGWFS(msg.c_str(), (LPCSTR)NULL, false);
			#endif

			GetIniSectVals(sect.c_str(), jkvsDrive, SIZEOF(jkvsDrive));

			#ifdef _LOGWFS
			char   nbr[16];
			msg  = "CryptInit0: sect="      + sect;
			msg += astring(", use=")        + (use   ? "yes" : "no");
			msg += astring(", volume=\"")   + vol  + "\"";
			msg += astring(", serial#=")    + _itoa(sno, nbr, 10);
			msg += astring(", path=\"")     + path + "\"";
#ifdef DRVVIRTS
			msg += astring(", virtualize=") + (virtd ? "yes" : "no");
#endif
			LOGWFS(msg.c_str(), (LPCSTR)NULL, false);
			#endif

			if( !use  || !sno || !vol.size() ) continue;
			if( crypt && !pwd.size() ) GetPassword(&pwd, vol, drive);

#ifdef DRVVIRTS
			if( type == 6 )
			{
				rdOnly = false;
				virtd  = ramd = true;
//				type   = 2;
			}
#endif

			CryptDrive cd;
			cd.drive     = drive;
			cd.ennames   = names;
#ifdef DRVVIRTS
			cd.virtdir   = virtd;
			cd.virtro    = rdOnly;
			cd.virtsz    = size && size < 2048 ? size : 2048;
#endif
			cd.pathA     = astring(modDrv) + modDir;
			cd.pathW     = CharToWChar(cd.pathA);
//			cd.pathW     = CharToWChar(cd.pathA, cd.pathW);
			cd.passwordA = pwd;
			cd.passwordW = CharToWChar(cd.passwordA);
//			cd.passwordW = CharToWChar(cd.passwordA, cd.passwordW);
			cd.volumeA   = vol;
			cd.volumeW   = CharToWChar(cd.volumeA);
//			cd.volumeW   = CharToWChar(cd.volumeA, cd.volumeW);
			cd.drivetype = type;
			cd.crypttype = crypt;
			cd.serialno  = sno;
			cd.curdirA   = astring(drv) + ":\\";
			cd.curdirW   = CharToWChar(cd.curdirA);
//			cd.curdirW   = CharToWChar(cd.curdirA, cd.curdirW);

			#ifdef _LOGWFS
			msg = "CryptInit cd.PathA=" + cd.pathA + ", cd.curdirA=" + cd.curdirA;
			LOGWFS(msg.c_str(), (LPCSTR)NULL, false);
			#endif

			LPCSTR gpth  = path.size() ? path.c_str() : drv;

			#ifdef _LOGWFS
			msg = "CryptInit cd.PathA=" + cd.pathA + ", cd.curdirA=" + cd.curdirA + ", gpth=" + gpth;
			LOGWFS(msg.c_str(), (LPCSTR)NULL, false);
			#endif

			if( GetDriveTypeA(cd.curdirA.c_str()) != DRIVE_NO_ROOT_DIR ) continue;

#ifdef DRVVIRTS
			if( !ramd )
#endif
			{
				GetCurrentDirectoryA(SIZEOF(curdir), curdir);
				SetCurrentDirectoryA(cd.pathA.c_str());
				SetCurrentDirectoryA(base.c_str());

#ifdef DRVVIRTS
				if( virtd )
				{
					LPSTR file;
					GetFullPathNameA(gpth, SIZEOF(pth), pth, &file);
				}
				else
#endif
				{
					SetCurrentDirectoryA(gpth);
					GetCurrentDirectoryA(SIZEOF(pth), pth);
				}

				SetCurrentDirectoryA(curdir);

				cd.pathA = pth;
				cd.pathW = CharToWChar(pth);
//				cd.pathW = CharToWChar(pth, cd.pathW);
			}

			#ifdef _LOGWFS
			msg = "CryptInit1: " + cd.curdirA + "(" + cd.volumeA + ")=" + cd.pathA;
			LOGWFS(msg.c_str(), (LPCSTR)NULL, false);
			#endif

			gEncrypts = gEncrypts || (cd.crypttype > 0) || cd.virtdir;

			gDrives.push_back(cd);

			#ifdef _LOGWFS
			msg = "CryptInit2: " + cd.curdirA + "(" + cd.volumeA + ")=" + cd.pathA;
			LOGWFS(msg.c_str(), (LPCSTR)NULL, false);
			#endif

#ifdef DRVVIRTS
			if( virtd )
			{
				fakeDir fd;
				gVirtDs.push_back(fd);
				driveIt   dIt = gDrives.end(); dIt--;
				fakeDirIt vIt = gVirtDs.end(); vIt--;
				wstring   dir = dIt->curdirW.substr(0, 2);
				dIt->virtIt   = vIt;
				bool      oka = dIt->virtIt->Init(ramd ? L"" : dIt->pathW, dir, rdOnly, cd.virtsz);

				if( !oka )
				{
					gVirtDs.erase(vIt);
					gDrives.erase(dIt);
				}
			}
#endif

			#ifdef _LOGWFS
			msg = "CryptInit3: " + cd.curdirA + "(" + cd.volumeA + ")=" + cd.pathA;
			LOGWFS(msg.c_str(), (LPCSTR)NULL, false);
			#endif
		}
	}

	LOGWFS("fakeDrvs::CryptInit - exiting(1)", (LPCSTR)NULL, false);

	gDriveBegIt = gDrives.begin();
	gDriveEndIt = gDrives.end  ();

	LOGWFS("fakeDrvs::CryptInit - exiting(2)", (LPCSTR)NULL, false);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CryptIt(LPCSTR fileName, driveIt& dIt, bool encrypt)
{
	ByPassDrvBeg();
	ByPassWFSBeg();

	if( !IsExecutable(fileName) )
	{
		HANDLE hFile;
		bool   vFile;

		if( dIt->virtdir )
		{
			hFile = dIt->virtIt->FileCreate(CharToWChar(fileName).c_str(), GENERIC_READ | GENERIC_WRITE, 0, OPEN_EXISTING, 0, NULL);
			vFile = true;
		}
		else
		{
			hFile = CreateFileA(fileName, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
			vFile = false;
		}

		if( hFile && hFile != INVALID_HANDLE_VALUE )
		{
			#ifdef _LOGWFS
			CHAR    msg[1024];
			LPCSTR  scr = encrypt ? "encrypting" : "decrypting";
			_snprintf(msg, SIZEOF(msg), "CryptIt: %s file \"%s\"", scr, fileName);
			LOGWFS (msg, (LPCSTR)NULL, false);
			#endif

			CryptIt(hFile, dIt, encrypt, vFile);

			if( !dIt->virtdir )
				CloseHandle(hFile);
		}
		#ifdef _LOGWFS
		else
		{
			CHAR    msg[1024];
			LPCSTR  scr = encrypt ? "encrypt" : "decrypt";
			_snprintf(msg, SIZEOF(msg), "CryptIt: can't %s file \"%s\" - couldn't open", scr, fileName);
			LOGWFS (msg, (LPCSTR)NULL, false);
		}
		#endif
	}

	ByPassWFSEnd();
	ByPassDrvEnd();
}

// ----------------------------------------------------------------------------
void CryptIt(LPCWSTR fileName, driveIt& dIt, bool encrypt)
{
	ByPassDrvBeg();
	ByPassWFSBeg();

	if( !IsExecutable(fileName) )
	{
		HANDLE hFile;
		bool   vFile;

		if( dIt->virtdir )
		{
			hFile = dIt->virtIt->FileCreate(fileName, GENERIC_READ | GENERIC_WRITE, 0, OPEN_EXISTING, 0, NULL);
			vFile = true;
		}
		else
		{
			hFile = ntCreateFileW(fileName, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
			vFile = false;
		}

		if( hFile && hFile != INVALID_HANDLE_VALUE )
		{
			#ifdef _LOGWFS
			WCHAR    msg[1024];
			LPCWSTR  scr = encrypt ? L"encrypting" : L"decrypting";
			_snwprintf(msg, SIZEOF(msg), L"CryptIt: %s file \"%s\"", scr, fileName);
			LOGWFS  (msg, (LPCWSTR)NULL, false);
			#endif

			CryptIt(hFile, dIt, encrypt, vFile);

			if( !dIt->virtdir )
				CloseHandle(hFile);
		}
		#ifdef _LOGWFS
		else
		{
			WCHAR    msg[1024];
			LPCWSTR  scr = encrypt ? L"encrypt" : L"decrypt";
			_snwprintf(msg, SIZEOF(msg), L"CryptIt: can't %s file \"%s\" - couldn't open", scr, fileName);
			LOGWFS  (msg, (LPCWSTR)NULL, false);
		}
		#endif
	}

	ByPassWFSEnd();
	ByPassDrvEnd();
}

// ----------------------------------------------------------------------------
bool CryptIt(HANDLE hFile, driveIt& dIt, bool encrypt, bool virtFile)
{
	DWORD done;
	DWORD size = virtFile ? dIt->virtIt->FileSize(hFile, NULL) : GetFileSize(hFile, NULL);

	if( size )
	{
		unsigned char* data = new unsigned char[size];

		if( virtFile )
		{
			dIt->virtIt->FileRead (hFile, data, size, &done, NULL);
			CryptBuf(data, size, 0, dIt->passwordA.c_str(), dIt->passwordA.size(), dIt->crypttype, encrypt);
			dIt->virtIt->FilePosit(hFile, 0, 0, FILE_BEGIN);
			dIt->virtIt->FileWrite(hFile, data, size, &done, NULL);
		}
		else
		{
			ByPassDrvBeg();
			ByPassWFSBeg();
			ReadFile (hFile, data, size, &done, NULL);
			CryptBuf (data, size, 0, dIt->passwordA.c_str(), dIt->passwordA.size(), dIt->crypttype, encrypt);
			SetFilePointer(hFile, 0, 0, FILE_BEGIN);
			WriteFile(hFile, data, size, &done, NULL);
			ByPassWFSEnd();
			ByPassDrvEnd();
		}

		delete [] data;
	}

	return size > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "rsa_rc4.c"
#include "rijndael.c"

void alfCrypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen);
void xorCrypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen);

// ----------------------------------------------------------------------------
void CryptBuf(void* buf, int buflen, int filpos, const void* pwd, int pwdlen, int type, bool encrypt)
{
	if( encrypt )
	{
		switch( type )
		{
		case 1: xorCrypt  (buf, buflen, filpos, pwd, pwdlen); break;
		case 2: rc4Crypt  (buf, buflen, filpos, pwd, pwdlen); break;
		case 3: reaEncrypt(buf, buflen, filpos, pwd, pwdlen); break;
		}
	}
	else
	{
		switch( type )
		{
		case 1: xorCrypt  (buf, buflen, filpos, pwd, pwdlen); break;
		case 2: rc4Crypt  (buf, buflen, filpos, pwd, pwdlen); break;
		case 3: reaDecrypt(buf, buflen, filpos, pwd, pwdlen); break;
		}
	}
}

// ----------------------------------------------------------------------------
void CryptDir(void* buf, int buflen, int filpos, const void* pwd, int pwdlen, bool encrypt)
{
	if( encrypt )
	{
		alfCrypt(buf, buflen, filpos, pwd, pwdlen);
	}
	else
	{
		alfCrypt(buf, buflen, filpos, pwd, pwdlen);
	}
}

// ----------------------------------------------------------------------------
astring CryptHex(LPSTR str, const void* pwd, int pwdlen, int type, bool encrypt)
{
	astring string;
	char    s[] = "00";
	int     len = (strlen(str)+1)*sizeof(char);
	char*   chr = (char*) str;

	CryptBuf(chr, len, 0, pwd, pwdlen, type, encrypt);

	for( int b = 0; b < len; b++ )
	{
		BtoHA(chr[b], s);
		string += s;
	}

	return string;
}

// ----------------------------------------------------------------------------
wstring CryptHex(LPWSTR str, const void* pwd, int pwdlen, int type, bool encrypt)
{
	wstring string;
	WCHAR   s[] = L"00";
	int     len = (wcslen(str)+1)*sizeof(WCHAR);
	char*   chr = (char*) str;

	CryptBuf(chr, len, 0, pwd, pwdlen, type, encrypt);

	for( int b = 0; b < len; b++ )
		string += BtoHW(chr[b], s);

	return string;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
char alfenc[] =
{
	'`', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-',
	'~', '!', '@', '#', '$', '%',                '(', ')', '_',
	'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p',
	'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}',
	'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'',
	'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L',
	'z', 'x', 'c', 'v', 'b', 'n', 'm',
	'Z', 'X', 'C', 'V', 'B', 'N', 'M'
};

// ----------------------------------------------------------------------------
void alfCrypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen)
{
	if( !buf || buflen < 1 || !pwd || pwdlen < 1 ) return;

	int            o =  filpos % pwdlen;
	unsigned char* b = (unsigned char*)buf;
	unsigned char* p = (unsigned char*)pwd + o;
	int            l =  pwdlen - o;

	while( buflen-- )
	{
		*b = *b == 0 ? *b : alfenc[((*b)+(*p))%sizeof(alfenc)];
		b++;
		p++;
		l--;

		if( l <= 0 )
		{
			p  = (unsigned char*)pwd;
			l  =  pwdlen;
		}
	}
}

// ----------------------------------------------------------------------------
void xorCrypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen)
{
	if( !buf || buflen < 1 || !pwd || pwdlen < 1 ) return;

	int            o =  filpos % pwdlen;
	unsigned char* b = (unsigned char*)buf;
	unsigned char* p = (unsigned char*)pwd + o;
	int            l =  pwdlen - o;

	while( buflen-- )
	{
		*b ^= *p;
		b++;
		p++;
		l--;

		if( l <= 0 )
		{
			p  = (unsigned char*)pwd;
			l  =  pwdlen;
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
INT_PTR CALLBACK PwdProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
astring GetDlgItemStr(HWND hDlg, int  item);

struct PwdProcParms
{
	astring* pwd;
	astring  vol;
	astring  drv;
};

// ----------------------------------------------------------------------------
bool GetPassword(astring* pwd, castring& vol, char drv)
{
	PwdProcParms parms;
	parms.pwd =  pwd;
	parms.vol =  vol;
	parms.drv =  drv;

	return DialogBoxParamA(ghInstance, MAKEINTRESOURCE(IDD_PASSWORD), NULL, PwdProc, (LPARAM)&parms) == IDOK;
}

// ----------------------------------------------------------------------------
INT_PTR CALLBACK PwdProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	static bool     pwdHide   = false;
	static astring* gPassword = NULL;

	switch( uMsg )
	{
	case WM_INITDIALOG:
		{
			if( lParam )
			{
				PwdProcParms* parms = (PwdProcParms*)lParam;
				gPassword =   parms->pwd;

				char    lbl[1024] = "", fmt[1024] = "&Pass phrase for drive %s (%s):";
				GetDlgItemTextA(hDlg, IDC_LABEL, fmt, SIZEOF(fmt));
				_snprintf(lbl, SIZEOF(lbl), fmt, parms->drv.c_str(), parms->vol.c_str());
				SetDlgItemTextA(hDlg, IDC_LABEL, lbl);
			}

			WPARAM pchar = pwdHide ? '*' : 0;
			CheckDlgButton(hDlg, IDC_HIDE, pwdHide ? BST_CHECKED : BST_UNCHECKED);
			SendDlgItemMessage (hDlg, IDC_PASSWORD, EM_SETPASSWORDCHAR, pchar, 0);

			if( gPassword )
				SetDlgItemTextA(hDlg, IDC_PASSWORD, gPassword->c_str());

			return TRUE;
		}
		break;

	case WM_COMMAND:
		{
			switch( LOWORD(wParam) )
			{
			case IDC_HIDE:
				{
					switch( HIWORD(wParam) )
					{
					case BN_CLICKED:
						{
							pwdHide       = IsDlgButtonChecked(hDlg, IDC_HIDE) == BST_CHECKED;
							WPARAM  pchar = pwdHide ? '*' : 0;
							SendDlgItemMessage(hDlg, IDC_PASSWORD, EM_SETPASSWORDCHAR, pchar, 0);
							astring pwd   = GetDlgItemStr(hDlg, IDC_PASSWORD);
							SetDlgItemTextA(hDlg, IDC_PASSWORD, pwd.c_str());
						}
						break;
					}
				}
				break;

			case IDOK:
				{
					astring pwd = GetDlgItemStr(hDlg, IDC_PASSWORD);

					if( pwd.size() && gPassword )
						*gPassword = pwd;
					else
						wParam     = IDCANCEL;
				}
				// fall through to close down the dialog box

			case IDCANCEL:
				{
					EndDialog(hDlg, LOWORD(wParam));
				}
				break;
			}
		}
		break;
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
astring GetDlgItemStr(HWND hDlg, int item)
{
	astring text;
	int     len = GetWindowTextLengthA(GetDlgItem(hDlg, item));

	if( len )
	{
		char* txt = new char[(++len)+1];
		GetDlgItemTextA(hDlg, item, txt, len);
		text      = txt;
		delete []   txt;
	}

	return text;
}

} // namespace drv

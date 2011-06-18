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

// Hooks for the "fake drives" functionality of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef  DRVVIRTS

// CodeBlocks 10.05 included mingw version

#if   __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
#ifndef SHChangeNotifyEntry
struct  SHChangeNotifyEntry
{
	LPCITEMIDLIST pidl;
	BOOL          fRecursive;
};
#endif
#endif
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace drv
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef DRVVIRTS
BOOL __stdcall hookCancelIo(HANDLE hFile);
HNDL __stdcall hookCreateIoCompletionPort(HANDLE hFile, HANDLE hPort, DWORD key, DWORD concThreads);
BOOL __stdcall hookDeviceIoControl(HANDLE hDevice, DWORD ctlCode, LPVOID inBuffer, DWORD inBufSize, LPVOID outBuffer, DWORD outBufSize, LPDWORD bytesRet, LPOVERLAPPED pOverlapped);
BOOL __stdcall hookDuplicateHandle(HANDLE hSrcProc, HANDLE hSource, HANDLE hDupProc, LPHANDLE phDup, DWORD access, BOOL inherit, DWORD opts);
BOOL __stdcall hookFindClose(HANDLE hFindFile);
BOOL __stdcall hookFindNextFileA(HANDLE hFindFile, WIN32_FIND_DATAA* findFileData);
BOOL __stdcall hookFindNextFileW(HANDLE hFindFile, WIN32_FIND_DATAW* findFileData);
BOOL __stdcall hookFlushFileBuffers(HANDLE hFile);
BOOL __stdcall hookGetFileInformationByHandle(HANDLE hFile, BY_HANDLE_FILE_INFORMATION* pFileInfo);
DWRD __stdcall hookGetFileSize(HANDLE hFile, DWORD* pFileSizeHigh);
BOOL __stdcall hookGetFileSizeEx(HANDLE hFile, PLARGE_INTEGER pFileSize);
BOOL __stdcall hookGetFileTime(HANDLE hFile, LPFILETIME pCreationTime, LPFILETIME pLastAccessTime, LPFILETIME pLastWriteTime);
DWRD __stdcall hookGetFileType(HANDLE hFile);
BOOL __stdcall hookLockFile(HANDLE hFile, DWORD offsetLow, DWORD offsetHigh, DWORD lockSizeLow, DWORD lockSizeHigh);
BOOL __stdcall hookLockFileEx(HANDLE hFile, DWORD flags, DWORD resv, DWORD lockSizeLow, DWORD lockSizeHigh, LPOVERLAPPED pOverlapped);
BOOL __stdcall hookReadDirectoryChangesW(HANDLE hDir, LPVOID pBuffer, DWORD bufLen, BOOL watchSubtree, DWORD filter, LPDWORD pBytesRet, OVERLAPPED* pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB);
DWRD __stdcall hookSetFilePointer(HANDLE hFile, LONG moveDist, PLONG pMoveHigh, DWORD method);
BOOL __stdcall hookSetFilePointerEx(HANDLE hFile, LARGE_INTEGER moveDist, PLARGE_INTEGER pNewPos, DWORD method);
ULNG __stdcall hookSHChangeNotifyRegister(HWND hWnd, int sources, LONG events, UINT uMsg, int entries, const SHChangeNotifyEntry* pSHCNE);
#endif

BOOL __stdcall hookCloseHandle(HANDLE hObject);
HNDL __stdcall hookCreateFileA(LPCSTR  fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate);
HNDL __stdcall hookCreateFileW(LPCWSTR fileName, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp, DWORD attrs, HANDLE hTemplate);
HFIL __stdcall hookOpenFile(LPCSTR fileName, OFSTRUCT* ofs, UINT style);
HNDL __stdcall hookCreateFileMappingA(HANDLE hFile, SECURITY_ATTRIBUTES* pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCSTR  name);
HNDL __stdcall hookCreateFileMappingW(HANDLE hFile, SECURITY_ATTRIBUTES* pSA, DWORD protect, DWORD maxSizeHigh, DWORD maxSizeLow, LPCWSTR name);
LPVD __stdcall hookMapViewOfFile(HANDLE hMapping, DWORD access, DWORD fileOffsetHigh, DWORD fileOffsetLow, DWORD numBytesToMap);
BOOL __stdcall hookReadFile(HANDLE hFile, VOID* pBuffer, DWORD bytesToRead, DWORD* bytesRead, OVERLAPPED* pOverlapped);
BOOL __stdcall hookReadFileEx(HANDLE hFile, VOID* pBuffer, DWORD bytesToRead, OVERLAPPED* pOverlapped, LPOVERLAPPED_COMPLETION_ROUTINE CompletionCB);
BOOL __stdcall hookUnmapViewOfFile(LPCVOID pBaseAddress);
BOOL __stdcall hookWriteFile(HANDLE hFile, const VOID* pBuffer, DWORD bytesToWrite, DWORD* bytesWritten, OVERLAPPED* pOverlapped);

BOOL __stdcall hookGetDiskFreeSpaceA(LPCSTR  rootPathName, DWORD* clusterSectors, DWORD* sectorBytes, DWORD* freeClusters, DWORD* numClusters);
BOOL __stdcall hookGetDiskFreeSpaceW(LPCWSTR rootPathName, DWORD* clusterSectors, DWORD* sectorBytes, DWORD* freeClusters, DWORD* numClusters);
DWRD __stdcall hookGetLogicalDrives(VOID);
DWRD __stdcall hookGetLogicalDriveStringsA(DWORD bufLen, LPSTR  pBuf);
DWRD __stdcall hookGetLogicalDriveStringsW(DWORD bufLen, LPWSTR pBuf);
UINT __stdcall hookGetTempFileNameA(LPCSTR  pathName, LPCSTR  prefix, UINT unique, LPSTR  tempFileName);
UINT __stdcall hookGetTempFileNameW(LPCWSTR pathName, LPCWSTR prefix, UINT unique, LPWSTR tempFileName);
BOOL __stdcall hookGetVolumeInformationA(LPCSTR  rootPathName, LPSTR  volNameBuffer, DWORD volNameSize, DWORD* pSerialNumber, DWORD* pMaxComponentLen, DWORD* pFlags, LPSTR  fsNameBuffer, DWORD fsNameSize);
BOOL __stdcall hookGetVolumeInformationW(LPCWSTR rootPathName, LPWSTR volNameBuffer, DWORD volNameSize, DWORD* pSerialNumber, DWORD* pMaxComponentLen, DWORD* pFlags, LPWSTR fsNameBuffer, DWORD fsNameSize);
BOOL __stdcall hookSetVolumeLabelA(LPCSTR  rootPathName, LPCSTR  volName);
BOOL __stdcall hookSetVolumeLabelW(LPCWSTR rootPathName, LPCWSTR volName);

INT  __stdcall hookGetExpandedNameA(LPSTR  source, LPSTR  buffer);
INT  __stdcall hookGetExpandedNameW(LPWSTR source, LPWSTR buffer);
INT  __stdcall hookLZOpenFileA(LPSTR  fileName, OFSTRUCT* OFStruct, WORD style);
INT  __stdcall hookLZOpenFileW(LPWSTR fileName, OFSTRUCT* OFStruct, WORD style);

BOOL __stdcall hookGetFileVersionInfoA(LPSTR  fileName, DWORD handle, DWORD len, VOID* data);
BOOL __stdcall hookGetFileVersionInfoW(LPWSTR fileName, DWORD handle, DWORD len, VOID* data);
//DWRD __stdcall hookGetFileVersionInfoSizeA(LPSTR  fileName, DWORD* pHandle);
//DWRD __stdcall hookGetFileVersionInfoSizeW(LPWSTR fileName, DWORD* pHandle);

BOOL __stdcall hookDecryptFileA(LPCSTR  fileName, DWORD resv);
BOOL __stdcall hookDecryptFileW(LPCWSTR fileName, DWORD resv);
BOOL __stdcall hookEncryptFileA(LPCSTR  fileName);
BOOL __stdcall hookEncryptFileW(LPCWSTR fileName);

BOOL __stdcall hookSetEnvironmentVariableA(LPCSTR  name, LPCSTR  value);
BOOL __stdcall hookSetEnvironmentVariableW(LPCWSTR name, LPCWSTR value);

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
BOOL __stdcall hookCreateProcessA(LPCSTR  appName, LPSTR  cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCSTR  currDir, STARTUPINFOA* si, PROCESS_INFORMATION* pi);
BOOL __stdcall hookCreateProcessW(LPCWSTR appName, LPWSTR cmdLine, SECURITY_ATTRIBUTES* proc_sa, SECURITY_ATTRIBUTES* thrd_sa, BOOL useHandles, DWORD flags, VOID* env, LPCWSTR currDir, STARTUPINFOW* si, PROCESS_INFORMATION* pi);
BOOL __stdcall hookDeleteFileA(LPCSTR  fileName);
BOOL __stdcall hookDeleteFileW(LPCWSTR fileName);
HNDL __stdcall hookFindFirstChangeNotificationA(LPCSTR  pathName, BOOL watchTree, DWORD filter);
HNDL __stdcall hookFindFirstChangeNotificationW(LPCWSTR pathName, BOOL watchTree, DWORD filter);
HNDL __stdcall hookFindFirstFileA(LPCSTR  fileName, WIN32_FIND_DATAA* pWFD);
HNDL __stdcall hookFindFirstFileW(LPCWSTR fileName, WIN32_FIND_DATAW* pWFD);
HNDL __stdcall hookFindFirstFileExA(LPCSTR  fileName, FINDEX_INFO_LEVELS infoLevel, VOID* ffd, FINDEX_SEARCH_OPS searchOp, VOID* filter, DWORD flags);
HNDL __stdcall hookFindFirstFileExW(LPCWSTR fileName, FINDEX_INFO_LEVELS infoLevel, VOID* ffd, FINDEX_SEARCH_OPS searchOp, VOID* filter, DWORD flags);
BOOL __stdcall hookGetBinaryTypeA(LPCSTR  fileName, DWORD* fileType);
BOOL __stdcall hookGetBinaryTypeW(LPCWSTR fileName, DWORD* fileType);
DWRD __stdcall hookGetCompressedFileSizeA(LPCSTR  fileName, DWORD* fileSizeHigh);
DWRD __stdcall hookGetCompressedFileSizeW(LPCWSTR fileName, DWORD* fileSizeHigh);
DWRD __stdcall hookGetCurrentDirectoryA(DWORD bufLen, LPSTR  pBuf);
DWRD __stdcall hookGetCurrentDirectoryW(DWORD bufLen, LPWSTR pBuf);
BOOL __stdcall hookGetDiskFreeSpaceExA(LPCSTR  dirName, ULARGE_INTEGER* pUserFreeBytes, ULARGE_INTEGER* pTotlBytes, ULARGE_INTEGER* pTotlFreeBytes);
BOOL __stdcall hookGetDiskFreeSpaceExW(LPCWSTR dirName, ULARGE_INTEGER* pUserFreeBytes, ULARGE_INTEGER* pTotlBytes, ULARGE_INTEGER* pTotlFreeBytes);
UINT __stdcall hookGetDriveTypeA(LPCSTR  rootPathName);
UINT __stdcall hookGetDriveTypeW(LPCWSTR rootPathName);
DWRD __stdcall hookGetFileAttributesA(LPCSTR  fileName);
DWRD __stdcall hookGetFileAttributesW(LPCWSTR fileName);
BOOL __stdcall hookGetFileAttributesExA(LPCSTR  fileName, GET_FILEEX_INFO_LEVELS infoLevel, VOID* fileInfo);
BOOL __stdcall hookGetFileAttributesExW(LPCWSTR fileName, GET_FILEEX_INFO_LEVELS infoLevel, VOID* fileInfo);
BOOL __stdcall hookGetFileSecurityA(LPCSTR  fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded);
BOOL __stdcall hookGetFileSecurityW(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd, DWORD length, DWORD* lenNeeded);
DWRD __stdcall hookGetFullPathNameA(LPCSTR  fileName, DWORD bufLen, LPSTR  path, LPSTR*  filePart);
DWRD __stdcall hookGetFullPathNameW(LPCWSTR fileName, DWORD bufLen, LPWSTR path, LPWSTR* filePart);
DWRD __stdcall hookGetLongPathNameA(LPCSTR  shortPath, LPSTR  longPath, DWORD buflen);
DWRD __stdcall hookGetLongPathNameW(LPCWSTR shortPath, LPWSTR longPath, DWORD buflen);
DWRD __stdcall hookGetModuleFileNameA(HMODULE hModule, LPSTR  fileName, DWORD size);
DWRD __stdcall hookGetModuleFileNameW(HMODULE hModule, LPWSTR fileName, DWORD size);
DWRD __stdcall hookGetShortPathNameA(LPCSTR  longPath, LPSTR  shortPath, DWORD buflen);
DWRD __stdcall hookGetShortPathNameW(LPCWSTR longPath, LPWSTR shortPath, DWORD buflen);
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
BOOL __stdcall hookRemoveDirectoryA(LPCSTR  pathName);
BOOL __stdcall hookRemoveDirectoryW(LPCWSTR pathName);
BOOL __stdcall hookReplaceFileA(LPCSTR  newFileName, LPCSTR  oldFileName, LPCSTR  bakFileName, DWORD flags, LPVOID exclude, LPVOID resv);
BOOL __stdcall hookReplaceFileW(LPCWSTR newFileName, LPCWSTR oldFileName, LPCWSTR bakFileName, DWORD flags, LPVOID exclude, LPVOID resv);
//#ifdef _LOGBUILD
DWRD __stdcall hookSearchPathA(LPCSTR  path, LPCSTR  fileName, LPCSTR  ext, DWORD buflen, LPSTR  buffer, LPSTR*  filePart);
DWRD __stdcall hookSearchPathW(LPCWSTR path, LPCWSTR fileName, LPCWSTR ext, DWORD buflen, LPWSTR buffer, LPWSTR* filePart);
//#endif
BOOL __stdcall hookSetCurrentDirectoryA(LPCSTR  pathName);
BOOL __stdcall hookSetCurrentDirectoryW(LPCWSTR pathName);
BOOL __stdcall hookSetFileAttributesA(LPCSTR  fileName, DWORD fileAttrs);
BOOL __stdcall hookSetFileAttributesW(LPCWSTR fileName, DWORD fileAttrs);
BOOL __stdcall hookSetFileSecurityA(LPCSTR  fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd);
BOOL __stdcall hookSetFileSecurityW(LPCWSTR fileName, SECURITY_INFORMATION si, SECURITY_DESCRIPTOR* sd);
//BOOL __stdcall hookSetVolumeLabelA(LPCSTR  rootPathName, LPCSTR  volumeName);
//BOOL __stdcall hookSetVolumeLabelW(LPCWSTR rootPathName, LPCWSTR volumeName);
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
#endif

#ifdef _TGTVista
BOOL __stdcall hookCreateDirectoryTransactedA(LPCSTR  tmpltDir, LPCSTR  pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction);
BOOL __stdcall hookCreateDirectoryTransactedW(LPCWSTR tmpltDir, LPCWSTR pathName, SECURITY_ATTRIBUTES* sa, HANDLE hTransaction);
BOOL __stdcall hookRemoveDirectoryTransactedA(LPCSTR  pathName, HANDLE hTransaction);
BOOL __stdcall hookRemoveDirectoryTransactedW(LPCWSTR pathName, HANDLE hTransaction);
#endif

} // namespace drv

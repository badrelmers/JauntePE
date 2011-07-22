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
#define _WIN95
#define _WIN98
#define _WIN2K
#define _WINXP

// for a Windows 95 build
#ifdef  _WIN95
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0400
#define _WIN32_WINNT   0x0400
#define _WIN32_WINDOWS 0x0400
#endif

// for a Windows 98 build
#ifdef  _WIN98
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0410
#define _WIN32_WINNT   0x0400
#define _WIN32_WINDOWS 0x0410
#endif

// for a Windows 2000 build
#ifdef  _WIN2K
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0500
#define _WIN32_WINNT   0x0500
#define _WIN32_WINDOWS 0x0500
#define _WINNT
#endif

// for a Windows XP build
#ifdef  _WINXP
#undef   WINVER
#undef  _WIN32_WINNT
#undef  _WIN32_WINDOWS
#undef  _WINNT
#define  WINVER        0x0501
#define _WIN32_WINNT   0x0501
#define _WIN32_WINDOWS 0x0501
#define _WINNT
#endif

#define _WIN32_IE      0x0600

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma  warning(disable:4251)
#pragma  warning(disable:4530)
#pragma  warning(disable:4786)

#define _CRT_SECURE_NO_WARNINGS       //
//#define _CRT_NON_CONFORMING_SWPRINTFS //

#include <windows.h>
//#include <winerror.h> to easily get at error codes
#include <shlobj.h>
#include <tchar.h>

#include <algorithm>
#include <vector>
#include <string>

// workaround for VC++ 6.0 "var scope in for statement" non-standard behavior

#if _MSC_VER == 1200
#define for if(0);else for
#endif

//#include "jauntePE.h"             // ADD THIS TO TEST JPE STATIC LIB USE
//#pragma  comment(lib, "jauntePE") // ADD THIS TO TEST JPE STATIC LIB USE

#define  array                      std::vector
#define  citerator                 const_iterator

typedef  std::string                astring;
typedef  std::wstring               wstring;

#ifdef  _UNICODE
typedef  wstring                    tstring;
#else
typedef  astring                    tstring;
#endif

#define  ctstring             const tstring

typedef  array<tstring>             tstrings;
typedef  array<tstring>::iterator   tstringIt;
typedef  array<tstring>::citerator ctstringIt;

#define  SIZEOF(a)                  sizeof(a)/sizeof(a[0])

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _MSC_VER
#include <winternl.h> // for Nt...Key use testing
#endif

#ifndef KEY_INFORMATION_CLASS
enum KEY_INFORMATION_CLASS
{
	KeyInfoClass0
};
#endif

HHOOK gHookFGI = 0;
LRESULT CALLBACK ForegroundIdleProc(int code, WPARAM wParam, LPARAM lParam)
{
	return CallNextHookEx(gHookFGI, code, wParam, lParam);
}

int Return(int rc, LPCTSTR ttl)
{
	if( rc )
	{
		LPVOID        err;
		TCHAR         msg[1024];
		DWORD         gle = GetLastError();
		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, gle, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&err, 0, NULL);
		_sntprintf   (msg, SIZEOF(msg), _T("Return code: %d\nLast error code: 0x%8.8X\nLast error msg:  %s"), rc, gle, err);
		MessageBox(0, msg, ttl, MB_OK);
		LocalFree    (err);
	}

	return rc;
}

TCHAR* tgets(TCHAR* string, int n, FILE* stream)
{
	TCHAR* ret = _fgetts(string, n, stream);
	int    len =  ret != NULL    ? _tcslen(string) : 0;
	if(    len )  string[len-1]  = _T('\0');
	return ret;
}

// ----------------------------------------------------------------------------
// Call each of the JauntePE hookable api functions at least once, so they all
// show up as being called in the log output's "Hooked API" table
// ----------------------------------------------------------------------------
#if  __MINGW32_MAJOR_VERSION == 3 && __MINGW32_MINOR_VERSION == 14
int WINAPI   WinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#elif _MSC_VER == 1200
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR  cmdLine, int cmdShow)
#else
int WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPTSTR cmdLine, int cmdShow)
#endif
{
	// ------------------------------------------------------------------------
	if( !GetModuleHandle(_T("jauntePE.dll")) )
	{
		#define APPNAMEA     "JPETester"
		#define APPNAMEW    L"JPETester"
		#define APPNAME   _T("JPETester")
		#define APPTITLE  _T("JPE Tester")

		if( MessageBox(0, _T("Are you ready to run the test?"), APPTITLE, MB_YESNO) != IDYES )
			return Return(0, APPTITLE);

		tstring endmsg = _T("The test is complete.\nThis information has been copied to your clipboard.\nPlease post it in the appropriate JPE SourceForge thread.\n\n");

		for( int l = 0; l < 2; l++ )
		{
			LPCTSTR cmdPath = _T("RUNTEST.cmd");
			LPCTSTR iniPath = _T("JauntePE_jauntePE.ini");
			FILE*   fpc     = _tfopen(cmdPath, _T("w"));
			if(    !fpc )      return Return(2, APPTITLE);

			if( l == 0 )
			{
				_fputts(_T("rd    JauntePE_Files /Q/S\n"), fpc);
				_fputts(_T("del   *.reg\n"),  fpc);
				_fputts(_T("del   *.log\n"),  fpc);
				_fputts(_T("ren   ") APPNAME _T("1.bin ") APPNAME _T("_portable.exe\n"), fpc);
				_fputts(_T("ren   ") APPNAME _T("2.bin ")         _T("jauntePE.dll\n"),  fpc);
				_fputts(_T("start ") APPNAME _T("_portable.exe\n"), fpc);
			}
			else
			{
//				_fputts(_T("rd    JauntePE_Files /Q/S\n"), fpc);
//				_fputts(_T("del   *.reg\n"),  fpc);
//				_fputts(_T("del   *.ini\n"),  fpc);
				_fputts(_T("ren   ") APPNAME _T("_portable.exe ") APPNAME _T("1.bin\n"), fpc);
				_fputts(_T("ren   ")         _T("jauntePE.dll  ") APPNAME _T("2.bin\n"), fpc);
			}

			fclose(fpc);

			if( l == 0 )
			{
				FILE* fpi = _tfopen(iniPath, _T("w"));
				if(  !fpi )  return Return(3, APPTITLE);

				_fputts(_T("[Launch]\n"), fpi);
				_fputts(_T("ExeDir=1\n"), fpi);
				_fputts(_T("MemIni=1\n"), fpi);
				_fputts(_T("RedirReg=1\n"), fpi);
//				_fputts(_T("RedirReg=0\n"), fpi);
				_fputts(_T("RedirWFS=1\n"), fpi);
//				_fputts(_T("RedirWFS=0\n"), fpi);
				_fputts(_T("JPERuntimeWFS=JauntePE_Files\\\n"), fpi);
				_fputts(_T("\n"), fpi);
				_fputts(_T("[Redirection]\n"), fpi);
				_fputts(_T("UseSEH=0\n"), fpi);
				_fputts(_T("RedirMSI=0\n"), fpi);
				_fputts(_T("RedirMisc=1\n"), fpi);
//				_fputts(_T("RedirMisc=0\n"), fpi);
				_fputts(_T("FillRegistry=1\n"), fpi);
				_fputts(_T("MemRegistry=2\n"), fpi);
				_fputts(_T("RegIgnDel=1\n"), fpi);
				_fputts(_T("RegMerge=1\n"), fpi);
				_fputts(_T("RegTokens=1\n"), fpi);
				_fputts(_T("ExcludeAppDir=1\n"), fpi);
				_fputts(_T("WFSMerge=1\n"), fpi);
				_fputts(_T("IdentMode=3\n"), fpi);
				_fputts(_T("Logging=1\n"), fpi);
//				_fputts(_T("Logging=2\n"), fpi);
				_fputts(_T("LogFuncs=1\n"), fpi);
				_fputts(_T("LogPath=%appname%%pid%.log\n"), fpi);
				fclose (fpi);
			}

//			if( l == 0 )
			{
			STARTUPINFO         si = { sizeof(si), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
			PROCESS_INFORMATION pi = { 0, 0, 0, 0 };

			si.dwFlags     = STARTF_USESHOWWINDOW;
			si.wShowWindow = SW_HIDE;

			bool okay = CreateProcess(cmdPath, 0, 0, 0, FALSE, 0, 0, 0, &si, &pi) == TRUE;
			if( !okay ) return Return(4, APPTITLE);

			WaitForSingleObject(pi.hProcess, 8000);
			CloseHandle(pi.hProcess);
			CloseHandle(pi.hThread);
			DeleteFile(cmdPath);
			}

			if( l == 0 )
			{
				WIN32_FIND_DATA wfd;
				HANDLE          hFind;
				int             lmax = 16;
				bool            okay = false;

				while( --lmax )
				{
					Sleep(250);
					FindClose(hFind = FindFirstFile(APPNAME _T("*.log"), &wfd));
					if(  (okay = hFind != INVALID_HANDLE_VALUE) ) break;
				}

				if(   !okay )  return Return(5, APPTITLE);

				DWORD   pid = _ttoi(wfd.cFileName+SIZEOF(APPNAME)-1);
				if(   ! pid )  return Return(6, APPTITLE);

				HANDLE hPID =  OpenProcess(SYNCHRONIZE, FALSE, pid);
				if(   !hPID && GetLastError() != ERROR_INVALID_PARAMETER ) return Return(7, APPTITLE);

				if( hPID )
				{
					WaitForSingleObject(hPID, 8000);
					CloseHandle(hPID);
				}

//				MessageBox(0, _T("About to parse log file."), APPTITLE, MB_OK);

				while( true )
				{
					Sleep(250);
					HANDLE hFile = CreateFile(wfd.cFileName, GENERIC_READ, 0, 0, OPEN_EXISTING, 0, 0);
					if(    hFile != INVALID_HANDLE_VALUE )
					{
						CloseHandle(hFile);
						break;
					}
				}

				FILE* fp = _tfopen(wfd.cFileName, _T("rb"));
				if(  !fp )  return Return(8, APPTITLE);

				TCHAR line[1024];
				okay = true;
#ifdef _UNICODE
				BYTE ucmarker[] = { 0xFF, 0xFE };
				if( fread(line, sizeof(BYTE), SIZEOF(ucmarker), fp) != SIZEOF(ucmarker) ) return Return(8, APPTITLE);
				if( *(((BYTE*)line)+0) != ucmarker[0] ) return Return(8, APPTITLE);
				if( *(((BYTE*)line)+1) != ucmarker[1] ) return Return(8, APPTITLE);
#endif
				for( int l = 0; l < 8; l++ )
				{
					if( !(okay = tgets(line, SIZEOF(line), fp) != NULL) )
						break;
				}

				if( okay )
				{
					if( (okay = tgets(line, SIZEOF(line), fp) != NULL) )
					{
						endmsg += tstring(line) + _T("\n\n");

						while( okay = feof(fp) == 0 )
						{
							if( !(okay = tgets(line, SIZEOF(line), fp) != NULL) ) break;

							if( _tcsstr(line, _T("requested api functions successfully hooked")) )
							{
								endmsg += tstring(line) + _T(".\n");
								break;
							}
						}
					}
				}

				if( okay )
				{
					if( !(okay = tgets(line, SIZEOF(line), fp) != NULL) )
						break;

					static LPCTSTR delays[] =
					{
						_T("           lz32::GetExpandedNameA (was eventually hooked)"),
						_T("           lz32::GetExpandedNameW (was eventually hooked)"),
						_T("           lz32::LZOpenFileA (was eventually hooked)"),
						_T("           lz32::LZOpenFileW (was eventually hooked)"),
						_T("           shell32::ShellExecuteA (was eventually hooked)"),
						_T("           shell32::ShellExecuteExA (was eventually hooked)"),
						_T("           shell32::ShellExecuteExW (was eventually hooked)"),
						_T("           shell32::ShellExecuteW (was eventually hooked)"),
						_T("           shell32::SHGetDataFromIDListA (was eventually hooked)"),
						_T("           shell32::SHGetDataFromIDListW (was eventually hooked)"),
//						_T("           shell32::SHGetFileInfoA (was eventually hooked)"),
//						_T("           shell32::SHGetFileInfoW (was eventually hooked)"),
						_T("           shell32::SHGetFolderLocation (was eventually hooked)"),
						_T("           shell32::SHGetFolderPathA (was eventually hooked)"),
						_T("           shell32::SHGetFolderPathAndSubDirA (was eventually hooked)"),
						_T("           shell32::SHGetFolderPathAndSubDirW (was eventually hooked)"),
						_T("           shell32::SHGetFolderPathW (was eventually hooked)"),
						_T("           shell32::SHGetPathFromIDListA (was eventually hooked)"),
						_T("           shell32::SHGetPathFromIDListW (was eventually hooked)"),
						_T("           shell32::SHGetSpecialFolderLocation (was eventually hooked)"),
						_T("           shell32::SHGetSpecialFolderPathA (was eventually hooked)"),
						_T("           shell32::SHGetSpecialFolderPathW (was eventually hooked)"),
						_T("           version::GetFileVersionInfoA (was eventually hooked)"),
						_T("           version::GetFileVersionInfoW (was eventually hooked)"),
					};

					size_t   d;
					tstrings delaysA;

					for( d = 0; d < SIZEOF(delays); d++ )
						delaysA.push_back(delays[d]);

//					for( d = 0; d < delaysA.size(); d++ )
					d = 0;
					while( okay && d < SIZEOF(delays) )
					{
						if( !(okay = tgets(line, SIZEOF(line), fp) != NULL) )
							break;
						if( !(okay = std::find(delaysA.begin(), delaysA.end(), line) != delaysA.end()) )
						{
							if( _tcslen(line) == 0 )
								break;
							okay = true;
						}
						else
							d++;
					}

					if( okay && d == SIZEOF(delays) )
					{
						endmsg += _T("   All delay loaded module api functions were eventually hooked.\n\n");
					}
					else
					{
						TCHAR      msg[1024];
						_sntprintf(msg, SIZEOF(msg), _T("   At least %d delay loaded module api functions were eventually hooked.\n\n"), d);
						endmsg +=  msg;
						okay    =  true;
					}
				}

				if( okay )
				{
					static LPCTSTR funcs[] =
					{
/*						_T("prcCreateProcessA"),
						_T("prcCreateProcessAsUserA"),
						_T("prcLoadModule"),
						_T("prcWinExec"),*/

						_T("prcCreateProcessAsUserW"),
						_T("prcCreateProcessW"),
						_T("prcCreateProcessWithLogonW"),

						_T("regDuplicateHandle"),
						_T("regNtClose"),
						_T("regNtCreateKey"),
						_T("regNtEnumerateKey"),
						_T("regNtNotifyChangeKey"),
						_T("regNtOpenKey"),
						_T("regNtQueryKey"),

						_T("regRegCloseKey"),
						_T("regRegConnectRegistryA"),
						_T("regRegConnectRegistryW"),
						_T("regRegCreateKeyA"),
						_T("regRegCreateKeyExA"),
						_T("regRegCreateKeyExW"),
						_T("regRegCreateKeyW"),
						_T("regRegDeleteKeyA"),
						_T("regRegDeleteKeyW"),
						_T("regRegDeleteValueA"),
						_T("regRegDeleteValueW"),
						_T("regRegEnumKeyA"),
						_T("regRegEnumKeyExA"),
						_T("regRegEnumKeyExW"),
						_T("regRegEnumKeyW"),
						_T("regRegEnumValueA"),
						_T("regRegEnumValueW"),
						_T("regRegFlushKey"),
						_T("regRegGetKeySecurity"),
						_T("regRegLoadKeyA"),
						_T("regRegLoadKeyW"),
						_T("regRegNotifyChangeKeyValue"),
						_T("regRegOpenCurrentUser"),
						_T("regRegOpenKeyA"),
						_T("regRegOpenKeyExA"),
						_T("regRegOpenKeyExW"),
						_T("regRegOpenKeyW"),
						_T("regRegOpenUserClassesRoot"),
						_T("regRegQueryInfoKeyA"),
						_T("regRegQueryInfoKeyW"),
						_T("regRegQueryMultipleValuesA"),
						_T("regRegQueryMultipleValuesW"),
						_T("regRegQueryValueA"),
						_T("regRegQueryValueExA"),
						_T("regRegQueryValueExW"),
						_T("regRegQueryValueW"),
						_T("regRegReplaceKeyA"),
						_T("regRegReplaceKeyW"),
						_T("regRegRestoreKeyA"),
						_T("regRegRestoreKeyW"),
						_T("regRegSaveKeyA"),
						_T("regRegSaveKeyW"),
						_T("regRegSetKeySecurity"),
						_T("regRegSetValueA"),
						_T("regRegSetValueExA"),
						_T("regRegSetValueExW"),
						_T("regRegSetValueW"),
						_T("regRegUnLoadKeyA"),
						_T("regRegUnLoadKeyW"),

/*						_T("wfs_lcreat"),
						_T("wfs_lopen"),
						_T("wfsAddFontResourceA"),
						_T("wfsCopyFileA"),
						_T("wfsCopyFileExA"),
						_T("wfsCreateDirectoryA"),
						_T("wfsCreateDirectoryExA"),
						_T("wfsCreateFileA"),
						_T("wfsDecryptFileA"),
						_T("wfsDeleteFileA"),
						_T("wfsEncryptFileA"),
						_T("wfsFindFirstChangeNotificationA"),
						_T("wfsFindFirstFileA"),
						_T("wfsFindFirstFileExA"),
						_T("wfsFindNextFileA"),
						_T("wfsGetBinaryTypeA"),
						_T("wfsGetCompressedFileSizeA"),
						_T("wfsGetCurrentDirectoryA"),
						_T("wfsGetDiskFreeSpaceExA"),
						_T("wfsGetExpandedNameA"),
						_T("wfsGetFileAttributesA"),
						_T("wfsGetFileAttributesExA"),
						_T("wfsGetFileSecurityA"),
						_T("wfsGetFileVersionInfoA"),
						_T("wfsGetFullPathNameA"),
						_T("wfsGetLongPathNameA"),
						_T("wfsGetModuleFileNameA"),
						_T("wfsGetModuleHandleA"),
						_T("wfsGetPrivateProfileIntA"),
						_T("wfsGetPrivateProfileSectionA"),
						_T("wfsGetPrivateProfileSectionNamesA"),
						_T("wfsGetPrivateProfileStringA"),
						_T("wfsGetPrivateProfileStructA"),
						_T("wfsGetProfileIntA"),
						_T("wfsGetProfileSectionA"),
						_T("wfsGetProfileStringA"),
						_T("wfsGetShortPathNameA"),
						_T("wfsLoadLibraryA"),
						_T("wfsLoadLibraryExA"),
						_T("wfsLZOpenFileA"),
						_T("wfsMoveFileA"),
						_T("wfsMoveFileExA"),
						_T("wfsMoveFileWithProgressA"),
						_T("wfsOpenFile"),
						_T("wfsRemoveDirectoryA"),
						_T("wfsSearchPathA"),
						_T("wfsSetCurrentDirectoryA"),
						_T("wfsSetEnvironmentVariableA"),
						_T("wfsSetFileAttributesA"),
						_T("wfsSetFileSecurityA"),
						_T("wfsSetWindowsHookExA"),
						_T("wfsShellExecuteA"),
						_T("wfsShellExecuteExA"),
						_T("wfsSHGetDataFromIDListA"),
//						_T("wfsSHGetFileInfoA"),
						_T("wfsSHGetFolderPathA"),
						_T("wfsSHGetFolderPathAndSubDirA"),
						_T("wfsSHGetPathFromIDListA"),
						_T("wfsSHGetSpecialFolderPathA"),
						_T("wfsWritePrivateProfileSectionA"),
						_T("wfsWritePrivateProfileStringA"),
						_T("wfsWritePrivateProfileStructA"),
						_T("wfsWriteProfileSectionA"),
						_T("wfsWriteProfileStringA"),*/

						_T("wfsAddFontResourceW"),
						_T("wfsCopyFileExW"),
						_T("wfsCopyFileW"),
						_T("wfsCreateDirectoryExW"),
						_T("wfsCreateDirectoryW"),
						_T("wfsCreateFileW"),
						_T("wfsDecryptFileW"),
						_T("wfsDeleteFileW"),
						_T("wfsEncryptFileW"),
						_T("wfsFindClose"),
						_T("wfsFindFirstChangeNotificationW"),
						_T("wfsFindFirstFileExW"),
						_T("wfsFindFirstFileW"),
						_T("wfsFindNextFileW"),
						_T("wfsGetBinaryTypeW"),
						_T("wfsGetCompressedFileSizeW"),
						_T("wfsGetCurrentDirectoryW"),
						_T("wfsGetDiskFreeSpaceExW"),
						_T("wfsGetExpandedNameW"),
						_T("wfsGetFileAttributesExW"),
						_T("wfsGetFileAttributesW"),
						_T("wfsGetFileSecurityW"),
						_T("wfsGetFileVersionInfoW"),
						_T("wfsGetFullPathNameW"),
						_T("wfsGetLongPathNameW"),
						_T("wfsGetModuleFileNameW"),
						_T("wfsGetModuleHandleW"),
						_T("wfsGetPrivateProfileIntW"),
						_T("wfsGetPrivateProfileSectionNamesW"),
						_T("wfsGetPrivateProfileSectionW"),
						_T("wfsGetPrivateProfileStringW"),
						_T("wfsGetPrivateProfileStructW"),
						_T("wfsGetProfileIntW"),
						_T("wfsGetProfileSectionW"),
						_T("wfsGetProfileStringW"),
						_T("wfsGetShortPathNameW"),
						_T("wfsLoadLibraryExW"),
						_T("wfsLoadLibraryW"),
						_T("wfsLZOpenFileW"),
						_T("wfsMoveFileExW"),
						_T("wfsMoveFileW"),
						_T("wfsMoveFileWithProgressW"),
						_T("wfsReadDirectoryChangesW"),
						_T("wfsRemoveDirectoryW"),
						_T("wfsSearchPathW"),
						_T("wfsSetCurrentDirectoryW"),
						_T("wfsSetEnvironmentVariableW"),
						_T("wfsSetFileAttributesW"),
						_T("wfsSetFileSecurityW"),
						_T("wfsSetWindowsHookExW"),
						_T("wfsShellExecuteExW"),
						_T("wfsShellExecuteW"),
						_T("wfsSHGetDataFromIDListW"),
//						_T("wfsSHGetFileInfoW"),
						_T("wfsSHGetFolderLocation"),
						_T("wfsSHGetFolderPathAndSubDirW"),
						_T("wfsSHGetFolderPathW"),
						_T("wfsSHGetPathFromIDListW"),
						_T("wfsSHGetSpecialFolderLocation"),
						_T("wfsSHGetSpecialFolderPathW"),
						_T("wfsWritePrivateProfileSectionW"),
						_T("wfsWritePrivateProfileStringW"),
						_T("wfsWritePrivateProfileStructW"),
						_T("wfsWriteProfileSectionW"),
						_T("wfsWriteProfileStringW"),
					};

					static LPCTSTR divider1 = _T("===============================================================================================");
					static LPCTSTR divider2 = _T("-------------------------------------------");
					bool   fndFuncs         =  false;

					while( okay = feof(fp) == 0 )
					{
						if( !(okay = tgets(line, SIZEOF(line), fp) != NULL) ) break;

						if( _tcscmp(line, divider1) == 0 )
						{
							fndFuncs = true;
							break;
						}
					}

					if( okay && fndFuncs )
					{
						size_t            f;
						tstrings          funcsA;
						std::vector<bool> callsA;

						for( f = 0; f < SIZEOF(funcs); f++ )
							funcsA.push_back(funcs[f]);

						callsA.resize(funcsA.size());
						std::fill(callsA.begin(), callsA.end(), false);

						f = 0;
						while( okay && f < SIZEOF(funcs) )
						{
							if( !(okay = tgets(line, SIZEOF(line), fp) != NULL) )
								break;

							if(  _tcschr(line, _T(' ')) )
								*_tcschr(line, _T(' ')) = 0;

							if( !(okay = std::find(funcsA.begin(), funcsA.end(), line) != funcsA.end()) )
							{
								if( _tcscmp(line, divider2) != 0 )
									break;
								okay = true;
							}
							else
							{
								for( size_t c = 0; c < callsA.size(); c++ )
								{
									if( funcsA[c] == line )
									{
										callsA[c] = true;
										break;
									}
								}

								f++;
							}
						}

						if( okay && f == SIZEOF(funcs) )
						{
							endmsg += _T("   All to-be-hooked api functions were eventually called.\n");
						}
						else
						{
							TCHAR      msg[1024];
							_sntprintf(msg, SIZEOF(msg), _T("   At least %d to-be-hooked api functions were eventually called.\n\n   The following to-be-hooked api functions were never called:\n"), f);
//							_sntprintf(msg, SIZEOF(msg), _T("   At least %d to-be-hooked api functions were eventually called.\n\n   The following to-be-hooked api functions were never called:\n\n"), f);
							endmsg +=  msg;

							for( size_t c = 0; c < callsA.size(); c++ )
							{
								if( !callsA[c] )
								{
									endmsg += _T("     ") + funcsA[c] + _T("\n");
//									if( c > 0 )
//										endmsg += _T(" ");
//									endmsg += funcsA[c];
//									if( c < callsA.size()-1 )
//										endmsg += _T(",");
								}
							}

							endmsg += _T("\n");
							okay = false;
						}
					}
				}

				fclose(fp);
			}
			else
			{
				if( OpenClipboard(0) )
				{
					EmptyClipboard();

					int    nbytes = (endmsg.size()+1)*sizeof(TCHAR);
					HANDLE hMsg   =  GlobalAlloc(GMEM_MOVEABLE | GMEM_DDESHARE, nbytes+8);
					LPVOID pMsg   =  GlobalLock(hMsg);

					if( pMsg )
						memcpy(pMsg, endmsg.c_str(), nbytes);

					GlobalUnlock(hMsg);
#ifdef _UNICODE
					SetClipboardData(CF_UNICODETEXT, hMsg);
#else
					SetClipboardData(CF_TEXT, hMsg);
#endif
					CloseClipboard();
				}

				MessageBox(0, endmsg.c_str(), APPTITLE, MB_OK);
			}
		}

		return Return(0, APPTITLE);
	}

//	return 0;

	// ------------------------------------------------------------------------
	astring tpathA  =  "JauntePETest";
	wstring tpathW  = L"JauntePETest";
	LPCSTR  tpathAC =   tpathA.c_str();
	LPCWSTR tpathWC =   tpathW.c_str();

	HANDLE  hToken;
	HKEY    hKey,       hDup;
	HKEY    hKeyBG  =   HKEY_CURRENT_USER;
	astring rpathA  =  "Software\\" + tpathA;
	wstring rpathW  = L"Software\\" + tpathW;
	LPCSTR  rpathAC =   rpathA.c_str();
	LPCWSTR rpathWC =   rpathW.c_str();

	// ------------------------------------------------------------------------
	#pragma comment(lib, "advapi32")

/*	{
		RegCreateKeyA(hKeyBG, rpathAC, &(hKey=0));
		RegCloseKey(hKey);

		for( size_t i = 0; i < 10000; i++ )
		{
			RegOpenKeyA(hKeyBG, rpathAC, &(hKey=0));
//			RegSetValueA(hKey, 0, REG_SZ, "Default", 8);
//			RegQueryValueA(hKey, 0, 0, 0);
//			RegDeleteValueA(hKey, 0);
			RegCloseKey(hKey);
		}

		RegDeleteKeyA(hKeyBG, rpathAC);
		return 0;
	}*/

	HMODULE hNTDLL = GetModuleHandleA("ntdll.dll");

#ifdef _MSC_VER
	typedef NTSTATUS (__stdcall *tdNtClose)(IN HANDLE handle);
	tdNtClose pNtClose = (tdNtClose)GetProcAddress(hNTDLL, "NtClose");

	typedef NTSTATUS (__stdcall *tdNtCreateKey)(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, IN ULONG ttlIndex, IN PUNICODE_STRING clss OPTIONAL, IN ULONG opts, OUT PULONG disp OPTIONAL);
	tdNtCreateKey pNtCreateKey = (tdNtCreateKey)GetProcAddress(hNTDLL, "NtCreateKey");

	typedef NTSTATUS (__stdcall *tdNtEnumerateKey)(IN HANDLE hKey, IN ULONG index, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength);
	tdNtEnumerateKey pNtEnumerateKey = (tdNtEnumerateKey)GetProcAddress(hNTDLL, "NtEnumerateKey");

	typedef NTSTATUS (__stdcall *tdNtNotifyChangeKey)(IN HANDLE hKey, IN HANDLE Event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG compFilter, IN BOOLEAN watchTree, OUT PVOID buffer OPTIONAL, IN ULONG buffSize, IN BOOLEAN asynch);
	tdNtNotifyChangeKey pNtNotifyChangeKey = (tdNtNotifyChangeKey)GetProcAddress(hNTDLL, "NtNotifyChangeKey");

	typedef NTSTATUS (__stdcall *tdNtOpenKey)(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);
	tdNtOpenKey pNtOpenKey = (tdNtOpenKey)GetProcAddress(hNTDLL, "NtOpenKey");

	typedef NTSTATUS (__stdcall *tdNtQueryKey)(IN HANDLE hKey, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength);
	tdNtQueryKey pNtQueryKey = (tdNtQueryKey)GetProcAddress(hNTDLL, "NtQueryKey");

	if( pNtClose )
		pNtClose(0);

	if( pNtCreateKey )
		pNtCreateKey(0, 0, 0, 0, 0, 0, 0);

	if( pNtEnumerateKey )
		pNtEnumerateKey(0, 0, KeyInfoClass0, 0, 0, 0);

	if( pNtNotifyChangeKey )
		pNtNotifyChangeKey(0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

	if( pNtOpenKey )
		pNtOpenKey(0, 0, 0);

	if( pNtQueryKey )
		pNtQueryKey(0, KeyInfoClass0, 0, 0, 0);
#endif

	RegConnectRegistryA(0, HKEY_LOCAL_MACHINE, &(hKey=0));
	RegLoadKeyA(HKEY_LOCAL_MACHINE, 0, 0);
	RegUnLoadKeyA(HKEY_LOCAL_MACHINE, 0);
	RegCloseKey(hKey);

	RegConnectRegistryW(0, HKEY_LOCAL_MACHINE, &(hKey=0));
	RegLoadKeyW(HKEY_LOCAL_MACHINE, 0, 0);
	RegUnLoadKeyW(HKEY_LOCAL_MACHINE, 0);
	RegCloseKey(hKey);

#ifdef _MSC_VER
	RegOpenCurrentUser(KEY_ALL_ACCESS, &hKey);
#endif
	RegCloseKey(hKey);

	OpenProcessToken(GetCurrentProcess(), TOKEN_ALL_ACCESS, &(hToken=0));
#ifdef _MSC_VER
	RegOpenUserClassesRoot(hToken, 0, KEY_ALL_ACCESS, &hKey);
#endif
	CloseHandle(hToken);
	RegCloseKey(hKey);

	RegCreateKeyExA(hKeyBG, rpathAC, 0,  "JauntePEClass", 0, 0, 0, &(hKey=0), 0);
	RegCloseKey(hKey);

	RegCreateKeyExW(hKeyBG, rpathWC, 0, L"JauntePEClass", 0, 0, 0, &(hKey=0), 0);
	RegCloseKey(hKey);

	RegCreateKeyA(hKeyBG, rpathAC, &(hKey=0));
	RegCloseKey(hKey);

	RegCreateKeyW(hKeyBG, rpathWC, &(hKey=0));
	DuplicateHandle(GetCurrentProcess(), hKey, GetCurrentProcess(), (HANDLE*)&(hDup=0), 0, FALSE, DUPLICATE_SAME_ACCESS);
	RegCloseKey(hKey);
	RegCloseKey(hDup);

	RegOpenKeyExA(hKeyBG, rpathAC, 0, KEY_ALL_ACCESS, &(hKey=0));
	RegCloseKey(hKey);

	RegOpenKeyExW(hKeyBG, rpathWC, 0, KEY_ALL_ACCESS, &(hKey=0));
	RegCloseKey(hKey);

	RegOpenKeyA(hKeyBG, rpathAC, &(hKey=0));
	RegSetValueA(hKey, 0, 0, 0, 0);
	RegSetValueExA(hKey, 0, 0, 0, 0, 0);
	RegEnumKeyA(hKey, 0, 0, 0);
	RegEnumKeyExA(hKey, 0, 0, 0, 0, 0, 0, 0);
	RegEnumValueA(hKey, 0, 0, 0, 0, 0, 0, 0);
	RegQueryInfoKeyA(hKey, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
	RegQueryMultipleValuesA(hKey, 0, 0, 0, 0);
	RegQueryValueA(hKey, 0, 0, 0);
	RegQueryValueExA(hKey, 0, 0, 0, 0, 0);
	RegReplaceKeyA(hKey, 0, 0, 0);
	RegRestoreKeyA(hKey, 0, 0);
	RegSaveKeyA(hKey, 0, 0);
	RegDeleteValueA(hKey, 0);
	RegCloseKey(hKey);

	RegOpenKeyW(hKeyBG, rpathWC, &(hKey=0));
	RegSetValueW(hKey, 0, 0, 0, 0);
	RegSetValueExW(hKey, 0, 0, 0, 0, 0);
	RegEnumKeyW(hKey, 0, 0, 0);
	RegEnumKeyExW(hKey, 0, 0, 0, 0, 0, 0, 0);
	RegEnumValueW(hKey, 0, 0, 0, 0, 0, 0, 0);
	RegFlushKey(hKey);
	RegGetKeySecurity(hKey, 0, 0, 0);
	RegSetKeySecurity(hKey, 0, 0);
	RegNotifyChangeKeyValue(hKey, FALSE, 0, 0, TRUE);
	RegQueryInfoKeyW(hKey, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
	RegQueryMultipleValuesW(hKey, 0, 0, 0, 0);
	RegQueryValueW(hKey, 0, 0, 0);
	RegQueryValueExW(hKey, 0, 0, 0, 0, 0);
	RegReplaceKeyW(hKey, 0, 0, 0);
	RegRestoreKeyW(hKey, 0, 0);
	RegSaveKeyW(hKey, 0, 0);
	RegDeleteValueW(hKey, 0);
	RegCloseKey(hKey);

	RegDeleteKeyA(hKeyBG, rpathAC);
	RegDeleteKeyW(hKeyBG, rpathWC);

//	return 0;

	// ------------------------------------------------------------------------
	#pragma comment(lib,    "delayimp")
	#pragma comment(lib,    "lz32")
	#pragma comment(lib,    "shell32")
	#pragma comment(lib,    "version")
	#pragma comment(linker, "/delayload:lz32.dll")
	#pragma comment(linker, "/delayload:shell32.dll")

//	struct MSCRAP1
//	{
//		WORD msc1;
//		WORD msc2;
//	};
//
//	struct MSCRAP2
//	{
//		LPSTR lpEnvAddress;  // address of environment strings
//		LPSTR lpCmdLine;     // address of command line
//		LPSTR lpCmdShow;     // how to show new program
//		DWORD dwReserved;    // must be zero
//	};

	DWORD                     dword;
	HANDLE                    handle;
	PROCESS_INFORMATION       pi;
	WIN32_FILE_ATTRIBUTE_DATA wfad;
	ULARGE_INTEGER            fb,  tb, tfb;
//	CHAR                      sfpA[4096], buffA[4096], *fileA;
	WCHAR                     sfpW[4096], buffW[4096], *fileW;
//	MSCRAP1                   msc1   =  { 2, SW_HIDE };
//	MSCRAP2                   msc2   =  { 0, "", (LPSTR)&msc1, 0 };
	OFSTRUCT                  ofs    =  { sizeof(ofs), 0, 0, 0, 0, 0 };
	LPITEMIDLIST              pIDLDT =    0;
	BOOL                      stop   =    FALSE;

//	SHGetSpecialFolderPathA   (0, sfpA, CSIDL_DESKTOP,  FALSE);
	SHGetSpecialFolderPathW   (0, sfpW, CSIDL_DESKTOP,  FALSE);
	SHGetSpecialFolderLocation(0,       CSIDL_DESKTOP, &pIDLDT);
	SHGetFolderLocation       (0,       CSIDL_DESKTOP,  0, 0, &pIDLDT);

//	UnhookWindowsHookEx(gHookFGI = SetWindowsHookExA(WH_FOREGROUNDIDLE, ForegroundIdleProc, 0, GetCurrentThreadId()));
	UnhookWindowsHookEx(gHookFGI = SetWindowsHookExW(WH_FOREGROUNDIDLE, ForegroundIdleProc, 0, GetCurrentThreadId()));

//	bool    doGFPAS =   GetProcAddress(GetModuleHandleA("shell32.dll"), "SHGetFolderPathAndSubDirA") != NULL;

//	astring dpathA  = sfpA + astring( "\\") + tpathA;
	wstring dpathW  = sfpW + wstring(L"\\") + tpathW;
//	astring fpathA  = sfpA + astring( "\\") + tpathA +  "\\" + tpathA;
	wstring fpathW  = sfpW + wstring(L"\\") + tpathW + L"\\" + tpathW;
//	astring spathA  = sfpA + astring( "\\") + tpathA +  "\\*.*";
	wstring spathW  = sfpW + wstring(L"\\") + tpathW + L"\\*.*";
//	LPCSTR  dpathAC = dpathA.c_str();
	LPCWSTR dpathWC = dpathW.c_str();
//	LPCSTR  fpathAC = fpathA.c_str();
	LPCWSTR fpathWC = fpathW.c_str();
//	LPCSTR  spathAC = spathA.c_str();
	LPCWSTR spathWC = spathW.c_str();
//	LPCSTR  sectA   = APPNAMEA  "Sect";
	LPCWSTR sectW   = APPNAMEW L"Sect";
//	LPCSTR  keyA    = APPNAMEA  "Key";
	LPCWSTR keyW    = APPNAMEW L"Key";

//	HMODULE hGDI = LoadLibraryA("gdi32.dll");
//	HMODULE hDLG = LoadLibraryW(L"comdlg32.dll");
//	HMODULE hVER = LoadLibraryExA("version.dll", 0, 0);

//	typedef int (__stdcall *tdAddFontResourceA)(LPCSTR  filename);
//	typedef int (__stdcall *tdAddFontResourceW)(LPCWSTR filename);

//	tdAddFontResourceA pAddFontResourceA = (tdAddFontResourceA)GetProcAddress(hGDI, "AddFontResourceA");
//	tdAddFontResourceW pAddFontResourceW = (tdAddFontResourceW)GetProcAddress(hGDI, "AddFontResourceW");
//	tdAddFontResourceA pAddFontResourceA = (tdAddFontResourceA)NULL;
//	tdAddFontResourceW pAddFontResourceW = (tdAddFontResourceW)NULL;

//	typedef BOOL (__stdcall *tdGetFileVersionInfoA)(LPSTR  fileName, DWORD handle, DWORD len, VOID* data);
//	typedef BOOL (__stdcall *tdGetFileVersionInfoW)(LPWSTR fileName, DWORD handle, DWORD len, VOID* data);

//	tdGetFileVersionInfoA pGetFileVersionInfoA = (tdGetFileVersionInfoA)GetProcAddress(hVER, "GetFileVersionInfoA");
//	tdGetFileVersionInfoW pGetFileVersionInfoW = (tdGetFileVersionInfoW)GetProcAddress(hVER, "GetFileVersionInfoW");
//	tdGetFileVersionInfoA pGetFileVersionInfoA = (tdGetFileVersionInfoA)NULL;
//	tdGetFileVersionInfoW pGetFileVersionInfoW = (tdGetFileVersionInfoW)NULL;

//	typedef BOOL (__stdcall *tdGetOpenFileNameA)(LPOPENFILENAMEA pOFN);
//	typedef BOOL (__stdcall *tdGetOpenFileNameW)(LPOPENFILENAMEW pOFN);
//
//	tdGetOpenFileNameA pGetOpenFileNameA = (tdGetOpenFileNameA)GetProcAddress(hDLG, "GetOpenFileNameA");
//	tdGetOpenFileNameW pGetOpenFileNameW = (tdGetOpenFileNameW)GetProcAddress(hDLG, "GetOpenFileNameW");
//
//	typedef BOOL (__stdcall *tdGetSaveFileNameA)(LPOPENFILENAMEA pOFN);
//	typedef BOOL (__stdcall *tdGetSaveFileNameW)(LPOPENFILENAMEW pOFN);
//
//	tdGetSaveFileNameA pGetSaveFileNameA = (tdGetSaveFileNameA)GetProcAddress(hDLG, "GetSaveFileNameA");
//	tdGetSaveFileNameW pGetSaveFileNameW = (tdGetSaveFileNameW)GetProcAddress(hDLG, "GetSaveFileNameW");

/*	SHFILEINFOA       sfiA;
	WIN32_FIND_DATAA  wfdA;
	SHELLEXECUTEINFOA seiA = { sizeof(seiA), SEE_MASK_FLAG_NO_UI, 0, "pickleIt", fpathAC, 0, dpathAC, SW_HIDE };
	STARTUPINFOA      siA  = { sizeof(siA), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//	SHFILEOPSTRUCTA   sfoA = { 0, FO_COPY, fpathAC, tpathAC, FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT, 0, 0, 0 };
//	OPENFILENAMEA     ofnA = { sizeof(ofnA), 0, GetModuleHandleA(0), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	CreateDirectoryA(dpathAC, 0);
	SetCurrentDirectoryA(dpathAC);
	GetCurrentDirectoryA(SIZEOF(buffA), buffA);
	GetDiskFreeSpaceExA(dpathAC, &fb, &tb, &tfb);
	CloseHandle(CreateFileA(fpathAC, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0));
	_lclose(_lopen(fpathAC, OF_WRITE));
	_lclose(_lcreat(fpathAC, 0));
	_lclose(OpenFile(fpathAC, &ofs, OF_CREATE));
	if( pAddFontResourceA )
		pAddFontResourceA(fpathAC);
//		 AddFontResourceA(fpathAC);
	CopyFileA(fpathAC, tpathAC, FALSE);
	CopyFileExA(fpathAC, tpathAC, 0, 0, &stop, 0);
//	CreateHardLinkA(fpathAC, fpathAC, 0);
	CreateProcessA(fpathAC, 0, 0, 0, FALSE, 0, 0, dpathAC, &siA, &pi);
	CreateProcessAsUserA(0, fpathAC, 0, 0, 0, FALSE, 0, 0, dpathAC, &siA, &pi);
	LoadModule(fpathAC, &msc2);
	EncryptFileA(fpathAC);
	DecryptFileA(fpathAC, 0);
	MoveFileA(fpathAC, tpathAC);
	MoveFileExA(fpathAC, tpathAC, MOVEFILE_REPLACE_EXISTING);
	MoveFileWithProgressA(fpathAC, tpathAC, 0, 0, MOVEFILE_REPLACE_EXISTING);
	FreeLibrary(LoadLibraryA(fpathAC));
	FreeLibrary(LoadLibraryExA(fpathAC, 0, 0));
	FindNextFileA(handle = FindFirstFileA(spathAC, &wfdA), &wfdA);
	FindClose(handle);
	FindClose(FindFirstFileExA(spathAC, FindExInfoStandard, &wfdA, FindExSearchNameMatch, 0, 0));
	FindNextChangeNotification(handle = FindFirstChangeNotificationA(dpathAC, TRUE, FILE_NOTIFY_CHANGE_LAST_WRITE));
	FindCloseChangeNotification(handle);
	GetBinaryTypeA(fpathAC, &dword);
	GetCompressedFileSizeA(fpathAC, 0);
	GetExpandedNameA((LPSTR)fpathAC, buffA);
	GetFileAttributesA(fpathAC);
	GetFileAttributesExA(fpathAC, GetFileExInfoStandard, &wfad);
	GetFileSecurityA(fpathAC, OWNER_SECURITY_INFORMATION, 0, 0, &dword);
	if( pGetFileVersionInfoA )
		pGetFileVersionInfoA((LPSTR)fpathAC, 0, sizeof(buffW), buffW);
//		 GetFileVersionInfoA((LPSTR)fpathAC, 0, sizeof(buffW), buffW);
	GetFullPathNameA(fpathAC, SIZEOF(buffA), buffA, &fileA);
	GetModuleFileNameA(NULL, buffA, SIZEOF(buffA));
	GetPrivateProfileIntA(sectA, keyA, 0, fpathAC);
	GetPrivateProfileSectionA(sectA, 0, 0, fpathAC);
	GetPrivateProfileSectionNamesA(0, 0, fpathAC);
	GetPrivateProfileStringA(sectA, keyA, "", 0, 0, fpathAC);
	GetPrivateProfileStructA(sectA, keyA, 0, 0, fpathAC);
	GetProfileIntA(sectA, keyA, 0);
	GetProfileSectionA(sectA, 0, 0);
	GetProfileStringA(sectA, keyA, "", 0, 0);
	GetShortPathNameA(fpathAC, buffA, SIZEOF(buffA));
	GetLongPathNameA(fpathAC, buffA, SIZEOF(buffA));
	LZClose(LZOpenFileA((LPSTR)fpathAC, &ofs, OF_READ));
//	ReplaceFileA(fpathAC, fpathAC, 0, 0, 0, 0);
	SearchPathA(dpathAC, tpathAC, 0, 0, 0, &fileA);
	SetFileAttributesA(fpathAC, FILE_ATTRIBUTE_NORMAL);
	SetFileSecurityA(fpathAC, OWNER_SECURITY_INFORMATION, 0);
	ShellExecuteA(0, "pickleIt", fpathAC, 0, dpathAC, 0);
	ShellExecuteExA(&seiA);
//	SHFileOperationA(&sfoA);
	SHGetDataFromIDListA(0, pIDLDT, SHGDFIL_FINDDATA, &wfdA, sizeof(wfdA));
//	SHGetFileInfoA(fpathAC, 0, &sfiA, sizeof(sfiA), 0);
	SHGetFolderPathA(0, CSIDL_DESKTOP, 0, SHGFP_TYPE_CURRENT, buffA);
	if( doGFPAS )
		SHGetFolderPathAndSubDirA(0, CSIDL_DESKTOP, 0, SHGFP_TYPE_CURRENT, tpathAC, buffA);
	SHGetPathFromIDListA(pIDLDT, buffA);
	WinExec(fpathAC, SW_HIDE);
	WritePrivateProfileSectionA(sectA, "Key=value\0", fpathAC);
	WritePrivateProfileStringA(sectA, keyA, 0, fpathAC);
	WritePrivateProfileStructA(sectA, keyA, "Key=value\0", 10, fpathAC);
	WriteProfileSectionA(sectA, "Key=value\0");
	WriteProfileStringA(sectA, keyA, 0);
	DeleteFileA(fpathAC);
//	if( pGetOpenFileNameA )
//		pGetOpenFileNameA(&ofnA);
//	if( pGetSaveFileNameA )
//		pGetSaveFileNameA(&ofnA);
	SetCurrentDirectoryA(sfpA);
	RemoveDirectoryA(dpathAC);
	CreateDirectoryExA(sfpA, dpathAC, 0);
	SetEnvironmentVariableA( "PATH", dpathAC);
	RemoveDirectoryA(dpathAC);*/

//	SHFILEINFOW       sfiW;
	WIN32_FIND_DATAW  wfdW;
	SHELLEXECUTEINFOW seiW = { sizeof(seiW), SEE_MASK_FLAG_NO_UI, 0, L"pickleIt", fpathWC, 0, dpathWC, SW_HIDE, 0, 0, 0, 0, 0, 0, 0 };
	STARTUPINFOW      siW  = { sizeof(siW), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//	SHFILEOPSTRUCTW   sfoW = { 0, FO_COPY, fpathWC, tpathWC, FOF_NOCONFIRMATION | FOF_NOERRORUI | FOF_SILENT, 0, 0, 0 };
//	OPENFILENAMEW     ofnW = { sizeof(ofnA), 0, GetModuleHandleW(0), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

	CreateDirectoryW(dpathWC, 0);
	SetCurrentDirectoryW(dpathWC);
	GetCurrentDirectoryW(SIZEOF(buffW), buffW);
	GetDiskFreeSpaceExW(dpathWC, &fb, &tb, &tfb);
	CloseHandle(CreateFileW(fpathWC, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0));
//	if( pAddFontResourceW )
//		pAddFontResourceW(fpathWC);
		 AddFontResourceW(fpathWC);
	CopyFileW(fpathWC, tpathWC, FALSE);
	CopyFileExW(fpathWC, tpathWC, 0, 0, &stop, 0);
//	CreateHardLinkW(fpathWC, fpathWC, 0);
	CreateProcessW(fpathWC, 0, 0, 0, FALSE, 0, 0, dpathWC, &siW, &pi);
	CreateProcessAsUserW(0, fpathWC, 0, 0, 0, FALSE, 0, 0, dpathWC, &siW, &pi);
	CreateProcessWithLogonW(0, 0, 0, 0, fpathWC, 0, 0, 0, dpathWC, &siW, &pi);
	EncryptFileW(fpathWC);
#ifdef _MSC_VER
	DecryptFileW(fpathWC, 0);
#endif
	MoveFileW(fpathWC, tpathWC);
	MoveFileExW(fpathWC, tpathWC, MOVEFILE_REPLACE_EXISTING);
#ifdef _MSC_VER
	MoveFileWithProgressW(fpathWC, tpathWC, 0, 0, MOVEFILE_REPLACE_EXISTING);
#endif
	ReadDirectoryChangesW(0, 0, 0, 0, 0, 0, 0, 0);
	FreeLibrary(LoadLibraryW(fpathWC));
	FreeLibrary(LoadLibraryExW(fpathWC, 0, 0));
	FindNextFileW(handle = FindFirstFileW(spathWC, &wfdW), &wfdW);
	FindClose(handle);
	FindClose(FindFirstFileExW(spathWC, FindExInfoStandard, &wfdW, FindExSearchNameMatch, 0, 0));
	FindNextChangeNotification(handle = FindFirstChangeNotificationW(dpathWC, TRUE, FILE_NOTIFY_CHANGE_LAST_WRITE));
	FindCloseChangeNotification(handle);
	GetBinaryTypeW(fpathWC, &dword);
	GetCompressedFileSizeW(fpathWC, 0);
	GetExpandedNameW((LPWSTR)fpathWC, buffW);
	GetFileAttributesW(fpathWC);
	GetFileAttributesExW(fpathWC, GetFileExInfoStandard, &wfad);
	GetFileSecurityW(fpathWC, OWNER_SECURITY_INFORMATION, 0, 0, &dword);
//	if( pGetFileVersionInfoW )
//		pGetFileVersionInfoW((LPWSTR)fpathWC, 0, sizeof(buffW), buffW);
		 GetFileVersionInfoW((LPWSTR)fpathWC, 0, sizeof(buffW), buffW);
	GetFullPathNameW(fpathWC, SIZEOF(buffW), buffW, &fileW);
	GetModuleFileNameW(NULL, buffW, SIZEOF(buffW));
	GetPrivateProfileIntW(sectW, keyW, 0, fpathWC);
	GetPrivateProfileSectionW(sectW, 0, 0, fpathWC);
	GetPrivateProfileSectionNamesW(0, 0, fpathWC);
	GetPrivateProfileStringW(sectW, keyW, L"", 0, 0, fpathWC);
	GetPrivateProfileStructW(sectW, keyW, 0, 0, fpathWC);
/*	GetProfileIntW(sectW, keyW, 0);
	GetProfileSectionW(sectW, 0, 0);
	GetProfileStringW(sectW, keyW, L"", 0, 0);*/
	GetShortPathNameW(fpathWC, buffW, SIZEOF(buffW));
	GetLongPathNameW(fpathWC, buffW, SIZEOF(buffW));
	LZClose(LZOpenFileW((LPWSTR)fpathWC, &ofs, OF_READ));
//	ReplaceFileW(fpathWC, fpathWC, 0, 0, 0, 0);
	SearchPathW(dpathWC, tpathWC, 0, 0, 0, &fileW);
	SetFileAttributesW(fpathWC, FILE_ATTRIBUTE_NORMAL);
	SetFileSecurityW(fpathWC, OWNER_SECURITY_INFORMATION, 0);
	ShellExecuteW(0, L"pickleIt", fpathWC, 0, dpathWC, 0);
	ShellExecuteExW(&seiW);
//	SHFileOperationW(&sfoW);
	SHGetDataFromIDListW(0, pIDLDT, SHGDFIL_FINDDATA, &wfdW, sizeof(wfdW));

/*	// TODO: THIS CALL CRASHES THE APP - WHAT'S WRONG AND CAN IT BE FIXED?
	//       BTW, THIS IS THE API FUNC THAT CALLS CREATEFILE TO OPEN A win32 DIR-FLAGGED
	//       FILE HANDLE FOR EACH OF THE DIRS IN THE GIVEN PATH (STARTING AT ROOT) AND PASSES
	//       THAT HANDLE TO A ntdll FUNC (NtQueryDirectoryFile?) FOR INFO RETRIEVAL
	SHGetFileInfoW(fpathWC, 0, &sfiW, sizeof(sfiW), 0);*/

	SHGetFolderPathW(0, CSIDL_DESKTOP, 0, SHGFP_TYPE_CURRENT, buffW);
//	if( doGFPAS )
		SHGetFolderPathAndSubDirW(0, CSIDL_DESKTOP, 0, SHGFP_TYPE_CURRENT, tpathWC, buffW);
	SHGetPathFromIDListW(pIDLDT, buffW);
	WritePrivateProfileSectionW(sectW, L"Key=value\0", fpathWC);
	WritePrivateProfileStringW(sectW, keyW, 0, fpathWC);
	WritePrivateProfileStructW(sectW, keyW, (LPVOID)L"Key=value\0", 10, fpathWC);

/*	WriteProfileSectionW(sectW, L"Key=value\0");
	WriteProfileStringW(sectW, keyW, 0);*/

	DeleteFileW(fpathWC);
//	if( pGetOpenFileNameW )
//		pGetOpenFileNameW(&ofnW);
//	if( pGetSaveFileNameW )
//		pGetSaveFileNameW(&ofnW);
	SetCurrentDirectoryW(sfpW);
	RemoveDirectoryW(dpathWC);
	CreateDirectoryExW(sfpW, dpathWC, 0);
	SetEnvironmentVariableW(L"PATH", dpathWC);
	RemoveDirectoryW(dpathWC);

	if( pIDLDT )
	{
		LPMALLOC     pMalloc = 0;
		SHGetMalloc(&pMalloc);

		if( pMalloc )
		{
			pMalloc->Free(pIDLDT);
			pMalloc->Release();
		}
	}

	return 0;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define APPNAME _T("ApiDLLTest")

void FindFilesTest      ();
void FileRedirROPerfTest();
void FileRedirRWPerfTest();
void GetWFSTests        ();
void NULLGFPNTest       ();
void OldFileFuncsTest   ();
int  ProcessEndRCTest   ();
void RegDelKeyLoopTest  ();
void RegEnumKeyTest     (HKEY rkey, LPCTSTR skey);
void RegEnumValueTest   (HKEY rkey, LPCTSTR skey);
void RegExpandSZTest    ();
void RegKeyNameTest     ();
void RegMultiSZTest     ();
void RegNotifyChangeTest(HKEY rkey, LPCTSTR skey);
void RegQueryInfoKeyTest(HKEY rkey, LPCTSTR skey);
void ShellDocAppTest    ();
void ShellFilePathsTests();
void ShellFileRedirTests();

HKEY    rkey1 =  HKEY_CURRENT_USER;
HKEY    rkey2 =  HKEY_CURRENT_USER;
HKEY    rkey3 =  HKEY_CURRENT_USER;
HKEY    rkey4 =  HKEY_LOCAL_MACHINE;
LPCTSTR skey1 = _T("Software\\Future Pinball");
//LPCTSTR skey2 = _T("Software\\Future Pinball\\Editor");
LPCTSTR skey2 = _T("Software\\Microsoft\\Notepad");
//LPCTSTR skey3 = _T("Software\\Heidi Computers Ltd\\Eraser\\5.5");
LPCTSTR skey3 = _T("Software\\Sysinternals\\Process Explorer");
//LPCTSTR skey3 = _T("Software\\Sysinternals");
//LPCTSTR skey3 = _T("Software");
//LPCTSTR skey4 = _T("System\\CurrentControlSet\\Services\\LanmanWorkstation\\NetworkProvider");
LPCTSTR skey4 = _T("Software\\Microsoft\\Windows NT\\CurrentVersion");

// ----------------------------------------------------------------------------
bool tstringGreater(const tstring& s1, const tstring& s2)
{
	return _tcsicmp(s1.c_str(), s2.c_str()) <  0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//class RegCreateKeyTest
//{
//	struct iniKeyW
//	{
//		DWORD   magic;
//		HKEY    hKey;
//		HKEY    hPar;
//		wstring subKey;
//		wstring path;
//	};
//
//	#define MAGICNUM 0x506F7274
//
//public:
//	RegCreateKeyTest()
//	{
//		ghookd    = false;
//		HKEY hKey = NULL;
//
//		RegCreateKey(rkey1, skey1, &hKey);
//
//		if( hKey )
//		{
//			iniKeyW* pKey = (iniKeyW*)hKey;
//			ghookd        = pKey->magic == MAGICNUM;
//
//			RegCloseKey(hKey);
//			RegDeleteKey(rkey1, skey1);
//		}
//	}
//
//	void Result()
//	{
//		tstring msg   = _T("No error(s) encountered.");
//		bool    error = !ghookd;
//
//		if( error )
//			msg    += _T("\n\nUnable to hook the creation of key ***") + tstring(skey1) + _T("*** in a C++ object's constructor.");
//
//		tstring ttl = tstring(APPNAME _T("::RegCreateKey - ")) + (error ? _T("Errors encountered") : _T("No errors encountered"));
//
//		MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
//	}
//
//private:
//	bool ghookd;
//};
//
//RegCreateKeyTest rckt;

//#pragma comment(linker, "/subsystem:console")

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void TestStupidMSBug()
{
	HKEY hKey = NULL;
	RegOpenKey(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\ODBC\\ODBCINST.INI\\ODBC Drivers"), &hKey);

	if(  hKey )
	{
		TCHAR name[MAX_PATH];
		DWORD i    = 0;
		DWORD left = SIZEOF(name) - 16;
		DWORD size;
		LONG  retc;

		while( true )
		{
			*name = _T('\0');
			size  = left;
			retc  = RegEnumValue(hKey, i, name, &size, NULL, NULL, NULL, NULL);
			if( retc != ERROR_SUCCESS ) break;
			if( !name[0] ) break;
			left -= size;
			i++;
		}

		int j = i;
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
WINAPI _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInst, LPSTR cmdLine, int cmdShow)
//int main()
{
//	TestStupidMSBug();

//	LoadLibrary(_T("jauntePE.dll"));

//	rckt.Result();

//	FindFilesTest      ();
//	FileRedirROPerfTest();
//	FileRedirRWPerfTest();
	GetWFSTests        ();
//	NULLGFPNTest       ();
//	OldFileFuncsTest   ();
//	RegDelKeyLoopTest  ();
//	RegEnumKeyTest     (rkey3, skey3);
//	RegEnumKeyTest     (rkey4, skey4);
//	RegEnumValueTest   (rkey2, skey2);
//	RegEnumValueTest   (rkey3, skey3);
//	RegEnumValueTest   (rkey4, skey4);
//	RegEnumValueTest   (HKEY_CURRENT_USER,  _T("Software\\Sysinternals\\Autoruns"));
//	RegEnumValueTest   (HKEY_LOCAL_MACHINE, _T("System\\CurrentControlSet\\Control\\MediaResources\\DirectSound\\Speaker Configuration"));
//	RegExpandSZTest    ();
//	RegKeyNameTest     ();
//	RegMultiSZTest     ();
//	RegNotifyChangeTest(rkey3, skey3);
//	RegQueryInfoKeyTest(rkey1, skey1);
//	RegQueryInfoKeyTest(rkey2, skey2);
//	RegQueryInfoKeyTest(rkey3, skey3);
//	RegQueryInfoKeyTest(rkey4, skey4);
//	ShellDocAppTest    ();
//	ShellFilePathsTests();
//	ShellFileRedirTests();

//	return ProcessEndRCTest();

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void tcsset(LPTSTR b, int l)
{
	for( int i = 0; i < l; i++ )
		b[i] = (i % 10) + _T('0');

	b[l-1] = _T('\0');
}

// ----------------------------------------------------------------------------
tstring FormatMessage(DWORD ec)
{
	LPVOID  msg;
	FormatMessage (FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				   NULL, ec, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&msg, 0, NULL);
	tstring ret = (LPTSTR)msg;
	LocalFree(msg);
	return  ret.substr(0, ret.size()-2);
}

// ----------------------------------------------------------------------------
void GetWFSTests()
{
	tstring ttl, msg;
	TCHAR   dir[MAX_PATH];
	TCHAR   res[1024];
//	TCHAR   buf[MAX_PATH];
//	TCHAR   buf[128];
	TCHAR   buf[80];

	GetCurrentDirectory(SIZEOF(dir), dir);
	SetCurrentDirectory(_T("C:\\Program Files"));

	{
		DWORD s = SIZEOF(buf);
		ttl     = APPNAME _T("::GetWFSTests");
		ttl    += _T(" - GetCurrentDirectory");
		msg     = _T("");

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l1 = _tcslen(buf);
		DWORD   r1 = GetCurrentDirectory(0, NULL);
		DWORD   e1 = GetLastError();
		tstring m1 = FormatMessage(e1);
		wsprintf(res, _T("Test1: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l1, r1, e1, m1.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l2 = _tcslen(buf);
		DWORD   r2 = GetCurrentDirectory(1, NULL);
		DWORD   e2 = GetLastError();
		tstring m2 = FormatMessage(e2);
		wsprintf(res, _T("\n\nTest2: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l2, r2, e2, m2.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l3 = _tcslen(buf);
		DWORD   r3 = GetCurrentDirectory(0, buf);
		DWORD   e3 = GetLastError();
		tstring m3 = FormatMessage(e3);
		wsprintf(res, _T("\n\nTest3: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l3, r3, e3, m3.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l4 = _tcslen(buf);
		DWORD   r4 = GetCurrentDirectory(16, buf);
		DWORD   e4 = GetLastError();
		tstring m4 = FormatMessage(e4);
		wsprintf(res, _T("\n\nTest4: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l4, r4, e4, m4.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l5 = _tcslen(buf);
		DWORD   r5 = GetCurrentDirectory(s, buf);
		DWORD   e5 = GetLastError();
		tstring m5 = FormatMessage(e5);
		wsprintf(res, _T("\n\nTest5: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l5, r5, e5, m5.c_str(), buf);
		msg += res;

		MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
	}

	{
		PTSTR f;
		TCHAR p[MAX_PATH];
		DWORD s = SIZEOF(buf);
		ttl     = APPNAME _T("::GetWFSTests");
		ttl    += _T(" - GetFullPathName");
		msg     = _T("");

		_tcscpy(p, _T("Internet Explorer"));

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l1 = _tcslen(buf);
		DWORD   r1 = GetFullPathName(NULL, 0, NULL, &f);
		DWORD   e1 = GetLastError();
		tstring m1 = FormatMessage(e1);
		wsprintf(res, _T("Test1: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l1, r1, e1, m1.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l2 = _tcslen(buf);
		DWORD   r2 = GetFullPathName(NULL, 1, NULL, &f);
		DWORD   e2 = GetLastError();
		tstring m2 = FormatMessage(e2);
		wsprintf(res, _T("\n\nTest2: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l2, r2, e2, m2.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l3 = _tcslen(buf);
		DWORD   r3 = GetFullPathName(NULL, 0, buf, &f);
		DWORD   e3 = GetLastError();
		tstring m3 = FormatMessage(e3);
		wsprintf(res, _T("\n\nTest3: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l3, r3, e3, m3.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l4 = _tcslen(buf);
		DWORD   r4 = GetFullPathName(NULL, 16, buf, &f);
		DWORD   e4 = GetLastError();
		tstring m4 = FormatMessage(e4);
		wsprintf(res, _T("\n\nTest4: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l4, r4, e4, m4.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l5 = _tcslen(buf);
		DWORD   r5 = GetFullPathName(NULL, s, buf, &f);
		DWORD   e5 = GetLastError();
		tstring m5 = FormatMessage(e5);
		wsprintf(res, _T("\n\nTest5: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l5, r5, e5, m5.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l6 = _tcslen(buf);
		DWORD   r6 = GetFullPathName(p, 0, NULL, &f);
		DWORD   e6 = GetLastError();
		tstring m6 = FormatMessage(e6);
		wsprintf(res, _T("\n\nTest6: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l6, r6, e6, m6.c_str(), buf);
		msg += res;

//		tcsset(buf, s);
//		SetLastError(0);
//		DWORD   l7 = _tcslen(buf);
//		DWORD   r7 = GetFullPathName(p, 16, NULL, &f);
//		DWORD   e7 = GetLastError();
//		tstring m7 = FormatMessage(e7);
//		wsprintf(res, _T("\n\nTest7: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l7, r7, e7, m7.c_str(), buf);
//		msg += res;
		msg += _T("\n\nTest7: CRASHES THE APP ON 2K WITH AN ACCESS VIOLATION");

//		tcsset(buf, s);
//		SetLastError(0);
//		DWORD   l8 = _tcslen(buf);
//		DWORD   r8 = GetFullPathName(p, s, NULL, &f);
//		DWORD   e8 = GetLastError();
//		tstring m8 = FormatMessage(e8);
//		wsprintf(res, _T("\n\nTest8: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l8, r8, e8, m8.c_str(), buf);
//		msg += res;
		msg += _T("\n\nTest8: CRASHES THE APP ON 2K WITH AN ACCESS VIOLATION");

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l9 = _tcslen(buf);
		DWORD   r9 = GetFullPathName(p, 0, buf, &f);
		DWORD   e9 = GetLastError();
		tstring m9 = FormatMessage(e9);
		wsprintf(res, _T("\n\nTest9: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l9, r9, e9, m9.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   lA = _tcslen(buf);
		DWORD   rA = GetFullPathName(p, 16, buf, &f);
		DWORD   eA = GetLastError();
		tstring mA = FormatMessage(eA);
		wsprintf(res, _T("\n\nTestA: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), lA, rA, eA, mA.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   lB = _tcslen(buf);
		DWORD   rB = GetFullPathName(p, s, buf, &f);
		DWORD   eB = GetLastError();
		tstring mB = FormatMessage(eB);
		wsprintf(res, _T("\n\nTestB: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), lB, rB, eB, mB.c_str(), buf);
		msg += res;

		MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
	}

	{
		DWORD s = SIZEOF(buf);
		ttl     = APPNAME _T("::GetWFSTests");
		ttl    += _T(" - GetModuleFileName");
		msg     = _T("");

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l1 = _tcslen(buf);
		DWORD   r1 = GetModuleFileName(NULL, NULL, 0);
		DWORD   e1 = GetLastError();
		tstring m1 = FormatMessage(e1);
		wsprintf(res, _T("Test1: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l1, r1, e1, m1.c_str(), buf);
		msg += res;

//		tcsset(buf, s);
//		SetLastError(0);
//		DWORD   l2 = _tcslen(buf);
//		DWORD   r2 = GetModuleFileName(NULL, NULL, 1);
//		DWORD   e2 = GetLastError();
//		tstring m2 = FormatMessage(e2);
//		wsprintf(res, _T("\n\nTest2: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l2, r2, e2, m2.c_str(), buf);
//		msg += res;
		msg += _T("\n\nTest2: CRASHES THE APP ON 2K WITH AN ACCESS VIOLATION");

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l3 = _tcslen(buf);
		DWORD   r3 = GetModuleFileName(NULL, buf, 0);
		DWORD   e3 = GetLastError();
		tstring m3 = FormatMessage(e3);
		wsprintf(res, _T("\n\nTest3: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l3, r3, e3, m3.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l4 = _tcslen(buf);
		DWORD   r4 = GetModuleFileName(NULL, buf, 16);
		DWORD   e4 = GetLastError();
		tstring m4 = FormatMessage(e4);
		wsprintf(res, _T("\n\nTest4: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l4, r4, e4, m4.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l5 = _tcslen(buf);
		DWORD   r5 = GetModuleFileName(NULL, buf, s);
		DWORD   e5 = GetLastError();
		tstring m5 = FormatMessage(e5);
		wsprintf(res, _T("\n\nTest5: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l5, r5, e5, m5.c_str(), buf);
		msg += res;

		MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
	}

	{
		TCHAR p[MAX_PATH];
		DWORD s = SIZEOF(buf);
		ttl     = APPNAME _T("::GetWFSTests");
		ttl    += _T(" - GetLongPathName");
		msg     = _T("");

		GetShortPathName(_T("C:\\Program Files\\Internet Explorer"), p, SIZEOF(p));

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l1 = _tcslen(buf);
		DWORD   r1 = GetLongPathName(NULL, NULL, 0);
		DWORD   e1 = GetLastError();
		tstring m1 = FormatMessage(e1);
		wsprintf(res, _T("Test1: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l1, r1, e1, m1.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l2 = _tcslen(buf);
		DWORD   r2 = GetLongPathName(NULL, NULL, 1);
		DWORD   e2 = GetLastError();
		tstring m2 = FormatMessage(e2);
		wsprintf(res, _T("\n\nTest2: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l2, r2, e2, m2.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l3 = _tcslen(buf);
		DWORD   r3 = GetLongPathName(NULL, buf, 0);
		DWORD   e3 = GetLastError();
		tstring m3 = FormatMessage(e3);
		wsprintf(res, _T("\n\nTest3: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l3, r3, e3, m3.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l4 = _tcslen(buf);
		DWORD   r4 = GetLongPathName(NULL, buf, 16);
		DWORD   e4 = GetLastError();
		tstring m4 = FormatMessage(e4);
		wsprintf(res, _T("\n\nTest4: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l4, r4, e4, m4.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l5 = _tcslen(buf);
		DWORD   r5 = GetLongPathName(NULL, buf, s);
		DWORD   e5 = GetLastError();
		tstring m5 = FormatMessage(e5);
		wsprintf(res, _T("\n\nTest5: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l5, r5, e5, m5.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l6 = _tcslen(buf);
		DWORD   r6 = GetLongPathName(p, NULL, 0);
		DWORD   e6 = GetLastError();
		tstring m6 = FormatMessage(e6);
		wsprintf(res, _T("\n\nTest6: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l6, r6, e6, m6.c_str(), buf);
		msg += res;

//		tcsset(buf, s);
//		SetLastError(0);
//		DWORD   l7 = _tcslen(buf);
//		DWORD   r7 = GetLongPathName(p, NULL, 16);
//		DWORD   e7 = GetLastError();
//		tstring m7 = FormatMessage(e7);
//		wsprintf(res, _T("\n\nTest7: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l7, r7, e7, m7.c_str(), buf);
//		msg += res;
		msg += _T("\n\nTest7: CRASHES THE APP ON 2K WITH AN ACCESS VIOLATION");

//		tcsset(buf, s);
//		SetLastError(0);
//		DWORD   l8 = _tcslen(buf);
//		DWORD   r8 = GetLongPathName(p, NULL, s);
//		DWORD   e8 = GetLastError();
//		tstring m8 = FormatMessage(e8);
//		wsprintf(res, _T("\n\nTest8: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l8, r8, e8, m8.c_str(), buf);
//		msg += res;
		msg += _T("\n\nTest8: CRASHES THE APP ON 2K WITH AN ACCESS VIOLATION");

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l9 = _tcslen(buf);
		DWORD   r9 = GetLongPathName(p, buf, 0);
		DWORD   e9 = GetLastError();
		tstring m9 = FormatMessage(e9);
		wsprintf(res, _T("\n\nTest9: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l9, r9, e9, m9.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   lA = _tcslen(buf);
		DWORD   rA = GetLongPathName(p, buf, 16);
		DWORD   eA = GetLastError();
		tstring mA = FormatMessage(eA);
		wsprintf(res, _T("\n\nTestA: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), lA, rA, eA, mA.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   lB = _tcslen(buf);
		DWORD   rB = GetLongPathName(p, buf, s);
		DWORD   eB = GetLastError();
		tstring mB = FormatMessage(eB);
		wsprintf(res, _T("\n\nTestB: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), lB, rB, eB, mB.c_str(), buf);
		msg += res;

		MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
	}

	{
		TCHAR p[MAX_PATH];
		DWORD s = SIZEOF(buf);
		ttl     = APPNAME _T("::GetWFSTests");
		ttl    += _T(" - GetShortPathName");
		msg     = _T("");

		GetLongPathName(_T("C:\\Program Files\\Internet Explorer"), p, SIZEOF(p));

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l1 = _tcslen(buf);
		DWORD   r1 = GetShortPathName(NULL, NULL, 0);
		DWORD   e1 = GetLastError();
		tstring m1 = FormatMessage(e1);
		wsprintf(res, _T("Test1: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l1, r1, e1, m1.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l2 = _tcslen(buf);
		DWORD   r2 = GetShortPathName(NULL, NULL, 1);
		DWORD   e2 = GetLastError();
		tstring m2 = FormatMessage(e2);
		wsprintf(res, _T("\n\nTest2: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l2, r2, e2, m2.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l3 = _tcslen(buf);
		DWORD   r3 = GetShortPathName(NULL, buf, 0);
		DWORD   e3 = GetLastError();
		tstring m3 = FormatMessage(e3);
		wsprintf(res, _T("\n\nTest3: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l3, r3, e3, m3.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l4 = _tcslen(buf);
		DWORD   r4 = GetShortPathName(NULL, buf, 16);
		DWORD   e4 = GetLastError();
		tstring m4 = FormatMessage(e4);
		wsprintf(res, _T("\n\nTest4: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l4, r4, e4, m4.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l5 = _tcslen(buf);
		DWORD   r5 = GetShortPathName(NULL, buf, s);
		DWORD   e5 = GetLastError();
		tstring m5 = FormatMessage(e5);
		wsprintf(res, _T("\n\nTest5: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l5, r5, e5, m5.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l6 = _tcslen(buf);
		DWORD   r6 = GetShortPathName(p, NULL, 0);
		DWORD   e6 = GetLastError();
		tstring m6 = FormatMessage(e6);
		wsprintf(res, _T("\n\nTest6: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l6, r6, e6, m6.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l7 = _tcslen(buf);
		DWORD   r7 = GetShortPathName(p, NULL, 16);
		DWORD   e7 = GetLastError();
		tstring m7 = FormatMessage(e7);
		wsprintf(res, _T("\n\nTest7: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l7, r7, e7, m7.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l8 = _tcslen(buf);
		DWORD   r8 = GetShortPathName(p, NULL, s);
		DWORD   e8 = GetLastError();
		tstring m8 = FormatMessage(e8);
		wsprintf(res, _T("\n\nTest8: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l8, r8, e8, m8.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   l9 = _tcslen(buf);
		DWORD   r9 = GetShortPathName(p, buf, 0);
		DWORD   e9 = GetLastError();
		tstring m9 = FormatMessage(e9);
		wsprintf(res, _T("\n\nTest9: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), l9, r9, e9, m9.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   lA = _tcslen(buf);
		DWORD   rA = GetShortPathName(p, buf, 16);
		DWORD   eA = GetLastError();
		tstring mA = FormatMessage(eA);
		wsprintf(res, _T("\n\nTestA: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), lA, rA, eA, mA.c_str(), buf);
		msg += res;

		tcsset(buf, s);
		SetLastError(0);
		DWORD   lB = _tcslen(buf);
		DWORD   rB = GetShortPathName(p, buf, s);
		DWORD   eB = GetLastError();
		tstring mB = FormatMessage(eB);
		wsprintf(res, _T("\n\nTestB: len=%d, ret=%d, err=0x%8.8X, msg=\"%s\", buf=\n\"%s\""), lB, rB, eB, mB.c_str(), buf);
		msg += res;

		MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
	}

	SetCurrentDirectory(dir);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ShellDocAppTest()
{
	TCHAR   cdir[MAX_PATH];
	GetCurrentDirectory(SIZEOF(cdir), cdir);

	tstring ppath  =   tstring(cdir) + _T("\\test.");
	LPCTSTR exts[] = { _T("doc"), _T("txt"), _T("htm"), _T("html") };
	tstring fpath;

	for( int e = 0; e < SIZEOF(exts); e++ )
	{
		fpath  = ppath + exts[e];
		ShellExecute(NULL, NULL, fpath.c_str(), NULL, NULL, SW_NORMAL);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void FindFilesTest()
{
	#pragma comment(lib, "shell32")

	TCHAR path[MAX_PATH];
	SHGetSpecialFolderPath(NULL, path, CSIDL_DESKTOPDIRECTORY, FALSE);
	MessageBox(NULL, path, _T("FindFileTest::SpecialFolderPath User Desktop Path"), MB_OK);

	_tcscat(path, _T("\\*.*"));

	bool            dir;
	WIN32_FIND_DATA wfd;
	tstring         msg  = _T("The following were found with ") + tstring(path) + _T(":\n\n");
	HANDLE          hFF  = FindFirstFile(path, &wfd);
	bool            okay = hFF != INVALID_HANDLE_VALUE;

	while( okay )
	{
		dir  = (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;
		msg += tstring(wfd.cFileName);
		msg += dir ? _T(" (D)") : _T(" (F)");
		msg += _T("\n");
		okay = FindNextFile(hFF, &wfd) == TRUE;
	}

	FindClose(hFF);

	MessageBox(NULL, msg.c_str(), _T("FindFileTest::Found Files"), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void NULLGFPNTest()
{
	CHAR* file = NULL, fulpath[MAX_PATH] = "";
	DWORD size = GetFullPathNameA("", SIZEOF(fulpath), fulpath, &file);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RegKeyNameTest()
{
	tstring base  = _T("RegKeyNameTest");
	tstring title = APPNAME _T("::") + base;
	tstring sbase = _T("Software\\") + base + _T("\\");
	tstring sbad  = _T("x") + sbase;
//	tstring subs  = _T("~`!@#$%^&*()_-+={[}]|:;\"'<,>.?/");
	tstring subs  = _T("~`!@#$%^&*()_-+={[}|:;\"'<,>.?/");   // can't use ]
//	tstring vals  = _T("~`!@#$%^&*()_-+={[}]|\\:;\"'<,>.?/");
	tstring vals  = _T("~`!@#$%^&*()_-+{[}]|\\:;\"'<,>.?/"); // can't use =
	tstring sval  = _T("a value");
	__int64 qval  = 0x7fffffffffffffff;
	tstring clas  = APPNAME;
	bool    ok    = false;
	DWORD   opts  = 0;
//	DWORD   opts  = REG_OPTION_VOLATILE;
	DWORD   disp;

	TCHAR   rval[1024], nbr[16], snam[] = _T(" ");
	tstring skey, err,  msg;
	LONG    lval, rc;
	DWORD   uval;
	HKEY    hKey;

	for( size_t s = 0; s < subs.size(); s++ )
	{
		skey = sbase + subs[s];
		hKey = (HKEY)0xBBBBBBBB;
//		ok   = ((rc = RegCreateKey(HKEY_CURRENT_USER, skey.c_str(), &hKey)) == ERROR_SUCCESS) && (hKey != NULL);
		ok   = ((rc = RegCreateKeyEx(HKEY_CURRENT_USER, skey.c_str(), 0, (LPTSTR)clas.c_str(), opts, KEY_ALL_ACCESS, NULL, &hKey, &disp)) == ERROR_SUCCESS) && (hKey != NULL);
		if( !ok ) break;

		if( hKey )
		{
			if( disp == REG_CREATED_NEW_KEY )
			{
				RegCloseKey(hKey);

				hKey = (HKEY)0xBBBBBBBB;
//				rc   = RegOpenKey(0,                 NULL,         &hKey);
//				rc   = RegOpenKey((HKEY)0x12345678,  sbad.c_str(), &hKey);
//				rc   = RegOpenKey(HKEY_CURRENT_USER, sbad.c_str(), &hKey);
				rc   = RegOpenKey(HKEY_CURRENT_USER, skey.c_str(), &hKey);
				ok   = (rc == ERROR_SUCCESS) && (hKey != NULL);
				if( !ok ) break;

				ok = (rc = RegSetValueEx(hKey, NULL, 0, REG_SZ, (LPBYTE)clas.c_str(), (clas.size()+1)*sizeof(TCHAR))) == ERROR_SUCCESS;
				if( !ok ) break;

				for( size_t sv = 0; sv < vals.size(); sv++ )
				{
					snam[0] = vals[sv];
//					ok      = (rc = RegSetValueEx(hKey, snam, 0, REG_SZ,    (LPBYTE)sval.c_str(), (sval.size()+1)*sizeof(TCHAR))) == ERROR_SUCCESS;
					ok      = (rc = RegSetValueEx(hKey, snam, 0, REG_QWORD, (LPBYTE)&qval,                        sizeof(qval)))  == ERROR_SUCCESS;
					if( !ok ) break;
				}
				if( !ok ) break;

//				if( ok )
//				{
//					HKEY   hDup     = (HKEY)0xBBBBBBBB;
//					HANDLE hProcess = GetCurrentProcess();
//					BOOL   ok2      = DuplicateHandle(hProcess, hKey, hProcess, (HANDLE*)&hDup, 0, FALSE, 0);
//					rc              = ok2 ? rc : GetLastError();
//					ok              = ok2 == TRUE;
//
//					if( ok && hDup )
//						RegCloseKey(hDup);
//				}
			}

			rval[0]  = _T('\0');
			lval     = sizeof(rval);
			ok = (rc = RegQueryValue(hKey, _T(""), rval, &lval)) == ERROR_SUCCESS;
			if( !ok ) break;
			if( rval != clas )
			{
				ok = false;
				break;
			}
			if( lval/sizeof(TCHAR) != clas.size()+1 )
			{
				ok = false;
				break;
			}

			for( size_t rv = 0; rv < vals.size(); rv++ )
			{
				snam[0] = vals[rv];
				rval[0] = _T('\0');
				uval    = sizeof(rval);
				ok      = (rc = RegQueryValueEx(hKey, snam, 0, NULL, (LPBYTE)rval, &uval)) == ERROR_SUCCESS;
				if( !ok ) break;
//				if( rval != sval )
				if( *(__int64*)rval != qval )
				{
					ok = false;
					break;
				}
//				if( uval/sizeof(TCHAR) != sval.size()+1 )
				if( uval != sizeof(qval) )
				{
					ok = false;
					break;
				}
			}
			if( !ok ) break;

			if( hKey )
				RegCloseKey(hKey);
		}
	}

	if( !ok )
	{
		LPVOID msg;
		FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
					  NULL, rc, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
					  (LPTSTR)&msg, 0, NULL);
		err = tstring(_itot(rc, nbr, 10)) + _T(" - ") + (LPCTSTR)msg;
		if( err[err.size()-1] == '\n' ) err[err.size()-1] = '\0';
		LocalFree(msg);
	}

	if( ok ) msg = _T("Passed the test.");
	else     msg = _T("Didn't pass the test: rc=") + err + _T(".");

	// rc results:
	// NULL hKey:     rc == 0 (ERROR_SUCCESS) but NULL phkResult
	// bad hKey:      rc == 6 (ERROR_INVALID_HANDLE)
	// lpSubKey NF:   rc == 2 (ERROR_FILE_NOT_FOUND)
	// NULL lpSubKey: rc == 0 (ERROR_SUCCESS)

	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DWORD WINAPI RegNotifyChangeTest2(LPVOID parm);
DWORD WINAPI RegNotifyChangeTest4(LPVOID parm);
DWORD WINAPI RegNotifyChangeTest5(LPVOID parm);

// ----------------------------------------------------------------------------
void RegNotifyChangeTest(HKEY rkey, LPCTSTR skey)
{
	tstring title  = APPNAME _T("::RegNotifyChangeTest");
	HANDLE  hEvent = CreateEvent(NULL, TRUE, FALSE, title.c_str());
	DWORD   flags  = 0;
	tstring rstr, msg;
	HKEY    hKey, hSub;

	RegOpenKey(rkey, skey, &hKey);

	flags |= REG_NOTIFY_CHANGE_NAME;
	flags |= REG_NOTIFY_CHANGE_ATTRIBUTES;
	flags |= REG_NOTIFY_CHANGE_LAST_SET;
	flags |= REG_NOTIFY_CHANGE_SECURITY;

	switch( (UINT)rkey )
	{
	case HKEY_CURRENT_USER:  rstr = _T("HKCU"); break;
	case HKEY_LOCAL_MACHINE: rstr = _T("HKLM"); break;
	default:                 rstr = _T("UNKN"); break;
	}

//	// ------------------------------------------------------------------------
//	msg = _T("Testing to see if making a registry key change causes a\n")
//		  _T("non-asynchronous notification return.\n\n")
//		  _T("You will need to make a change in a subkey of:\n\n") +
//		  rstr + _T("\\") + tstring(skey);
//
//	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
//
//	RegNotifyChangeKeyValue(hKey, TRUE, flags, NULL, FALSE);
//
//	msg = _T("The 1st test is done, which means the change notification worked.");
//	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
//
//	// ------------------------------------------------------------------------
//	msg = _T("Testing to see if closing the registry key handle causes a\n")
//		  _T("non-asynchronous notification return.\n\n")
//		  _T("A pop up should appear in a few seconds after you dismiss this one.");
//
//	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
//
//	CloseHandle(CreateThread(NULL, 0, RegNotifyChangeTest2, hKey, 0, NULL));
//	RegNotifyChangeKeyValue(hKey, TRUE, flags, NULL, FALSE);
//
//	msg = _T("The 2nd test is done, which means the change notification worked.");
//	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
//
//	// ------------------------------------------------------------------------
//
//	RegOpenKey(rkey, skey, &hKey); // re-open the key that was just closed
//
//	// ------------------------------------------------------------------------
//	msg = _T("Testing to see if making a registry key change causes an\n")
//		  _T("asynchronous notification return.\n\n")
//		  _T("You will need to make a change in a subkey of:\n\n") +
//		  rstr + _T("\\") + tstring(skey);
//
//	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
//
//	RegNotifyChangeKeyValue(hKey, TRUE, flags, hEvent, TRUE);
//	WaitForSingleObject(hEvent, INFINITE);
//
//	msg = _T("The 3rd test is done, which means the change notification worked.");
//	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);

	// ------------------------------------------------------------------------

	ResetEvent(hEvent);                          // re-set event that was signaled
	RegOpenKey(hKey, _T("DllColumnMap"), &hSub); // open sub-key to make change in

	// ------------------------------------------------------------------------
	msg = _T("Testing to see if making a portable registry key change causes a\n")
		  _T("non-asynchronous notification return on a subkey change.\n\n")
		  _T("A pop up should appear in a few seconds after you dismiss this one.");

	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);

	CloseHandle(CreateThread(NULL, 0, RegNotifyChangeTest4, hSub, 0, NULL));
	RegNotifyChangeKeyValue(hKey, TRUE, flags, NULL, FALSE);

	msg = _T("The 4th test is done, which means the change notification worked.");
	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);

	// ------------------------------------------------------------------------
	msg = _T("Testing to see if making a portable registry key change causes an\n")
		  _T("asynchronous notification return on a subkey change.\n\n")
		  _T("A pop up should appear in a few seconds after you dismiss this one.");
		  rstr + _T("\\") + tstring(skey);

	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);

	CloseHandle(CreateThread(NULL, 0, RegNotifyChangeTest5, hSub, 0, NULL));
	RegNotifyChangeKeyValue(hKey, TRUE, flags, hEvent, TRUE);
	WaitForSingleObject(hEvent, INFINITE);

	msg = _T("The 5th test is done, which means the change notification worked.");
	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);

	// ------------------------------------------------------------------------
	RegCloseKey(hSub);
	RegCloseKey(hKey);
	CloseHandle(hEvent);
}

// ----------------------------------------------------------------------------
DWORD WINAPI RegNotifyChangeTest2(LPVOID parm)
{
	Sleep(2000);
	HKEY hKey = (HKEY)parm;
	RegCloseKey(hKey);
	return 0;
}

// ----------------------------------------------------------------------------
DWORD WINAPI RegNotifyChangeTest4(LPVOID parm)
{
	Sleep(2000);

	HKEY   hKey = (HKEY)parm;
	LPCSTR msg  = "This is a test of the emergency broadcast system.";
	bool   okay = RegSetValueA(hKey, NULL, REG_SZ, msg, strlen(msg))   == ERROR_SUCCESS;

	if( !okay )
	{
		MessageBox(NULL, _T("The RegSetValue called failed.\n\nThe app will be killed."), APPNAME _T("Test4 Thread"), MB_OK);
		exit(1);
	}
	return 0;
}

// ----------------------------------------------------------------------------
DWORD WINAPI RegNotifyChangeTest5(LPVOID parm)
{
	Sleep(2000);

	HKEY    hKey = (HKEY)parm;
	LPCWSTR msg  = L"Testing, testing, testing...";
	bool    okay = RegSetValueW(hKey, NULL, REG_SZ, msg, wcslen(msg)*2)   == ERROR_SUCCESS;

	if( !okay )
	{
		MessageBox(NULL, _T("The RegSetValue called failed.\n\nThe app will be killed."), APPNAME _T("Test4 Thread"), MB_OK);
		exit(1);
	}
	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RegMultiSZTest()
{
	tstring  title = APPNAME _T("::RegMultiSZTest");
	tstring  skey  = _T("SYSTEM\\CurrentControlSet\\Services\\lanmanworkstation\\Linkage");
//	tstring  sval  = _T("Route");
//	tstring  sval  = _T("Export");
	tstring  sval  = _T("Bind");
	tstrings valus;
	tstring  msg;
	HKEY     hKey  = NULL;

	RegOpenKey(HKEY_LOCAL_MACHINE, skey.c_str(), &hKey);

	if( hKey )
	{
		DWORD type = 0, size = 0;
		RegQueryValueEx(hKey, sval.c_str(), NULL, &type, (LPBYTE)NULL, &size);

		if( type == REG_MULTI_SZ )
		{
			LPTSTR data = new TCHAR[size];
			LPTSTR valu = data;

			RegQueryValueEx(hKey, sval.c_str(), NULL, &type, (LPBYTE)data, &size);

			while( *valu )
			{
				valus.push_back(valu);
				valu += _tcslen(valu) + 1;
			}

			delete [] data;
		}

		RegCloseKey(hKey);

		msg  = _T("Retrieved ") + sval + _T(" values of:\n\n");
		for( size_t v = 0; v < valus.size(); v++ )
		{
			if( v )
			msg += _T("\n");
			msg += valus[v];
		}

		MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RegExpandSZTest()
{
	tstring title = APPNAME _T("::RegExpandSZTest");
	tstring skey  = _T("SYSTEM\\CurrentControlSet\\Services\\lanmanworkstation\\NetworkProvider");
	tstring msg;
	HKEY    hKey  = NULL;

	RegOpenKey(HKEY_LOCAL_MACHINE, skey.c_str(), &hKey);

	if( hKey )
	{
		TCHAR data[MAX_PATH];
//		DWORD size = SIZEOF(data);
		LONG  size = SIZEOF(data);
		RegQueryValue  (hKey, _T(""), data, &size);
//		RegQueryValueEx(hKey, _T(""),             NULL, NULL, (LPBYTE)data, &size);
//		RegQueryValueEx(hKey, _T("ProviderPath"), NULL, NULL, (LPBYTE)data, &size);
		RegCloseKey    (hKey);

		msg  = _T("Retrieved ProviderPath value of \"");
		msg += data;
		msg += _T("\".");

		MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RegDelKeyLoopTest()
{
	tstring title = APPNAME _T("::RegDelKeyLoopTest");
	tstring skey  = _T("Software\\") APPNAME;
	tstring msg;

//	while( RegDeleteKey(HKEY_CURRENT_USER, skey.c_str()) == ERROR_SUCCESS )
//	{
//		msg = _T("In deletion loop for HKEY_CURRENT_USER\\") + skey + _T(". Continue?");
//
//		if( MessageBox(NULL, msg.c_str(), title.c_str(), MB_YESNO) == IDNO )
//			break;
//	}

	HKEY   hKey = NULL;
	while( RegOpenKey(HKEY_CURRENT_USER, skey.c_str(), &hKey) == ERROR_SUCCESS )
	{
		RegCloseKey  (hKey);
		RegDeleteKey (HKEY_CURRENT_USER, skey.c_str());

		msg = _T("In deletion loop for HKEY_CURRENT_USER\\") + skey + _T(". Continue?");

		if( MessageBox(NULL, msg.c_str(), title.c_str(), MB_YESNO) == IDNO )
			break;
	}

	msg = _T("Out of deletion loop for HKEY_CURRENT_USER\\") + skey + _T(".");

	MessageBox(NULL, msg.c_str(), title.c_str(), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int ProcessEndRCTest()
{
	tstring title  = APPNAME _T("::ProcessEndRCTest");
	HANDLE  hMutex = CreateMutex(NULL, TRUE, title.c_str());

	if( hMutex )
	{
		if( GetLastError() == ERROR_ALREADY_EXISTS )
		{
			MessageBox(NULL, _T("Child process ending with return code of 87654321."), title.c_str(), MB_OK);
			return 87654321;
		}

		STARTUPINFO         si;
		PROCESS_INFORMATION pi;
		TCHAR               exe[MAX_PATH];

		ZeroMemory(&si, sizeof(si));
		ZeroMemory(&pi, sizeof(pi));
		si.cb =         sizeof(si);

		GetModuleFileName(NULL, exe, SIZEOF(exe));

		if( CreateProcess(exe, NULL, NULL, NULL, FALSE, NORMAL_PRIORITY_CLASS, NULL, NULL, &si, &pi) )
		{
			WaitForSingleObject(pi.hProcess, INFINITE);

			DWORD ec = 0;

			if( GetExitCodeProcess(pi.hProcess, &ec) )
			{
				TCHAR    msg[1024];
				wsprintf(msg, _T("Child process ended with return code of %lu."), ec);
				MessageBox(NULL, msg, title.c_str(), MB_OK);
			}
			else
				MessageBox(NULL, _T("Unable to get child process return code."), title.c_str(), MB_OK);

			CloseHandle(pi.hThread);
			CloseHandle(pi.hProcess);
		}
	}
	else
		MessageBox(NULL, _T("Unable to create mutex."), title.c_str(), MB_OK);

	return 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ShellFilePathsTests()
{
	LPTSTR       file;
	tstring      titl;
	LPMALLOC     pMalloc;
	LPITEMIDLIST pidl;
	SHFILEINFO   sfi;
	TCHAR        path[MAX_PATH], buff[MAX_PATH];

	int          cidl = CSIDL_APPDATA;
	tstring      bttl = APPNAME _T("::ShellFilePathsTests - ");

	SHGetMalloc(&pMalloc);

	#pragma comment(lib, "shell32")

	SHGetSpecialFolderPath(NULL, path, cidl, FALSE);
	titl = bttl + _T("SHGetSpecialFolderPath");
	MessageBox(NULL, path, titl.c_str(), MB_OK);

	GetFullPathName(path, SIZEOF(buff), buff, &file);
	titl = bttl + _T("SHGetSpecialFolderPath+GetFullPathName");
	MessageBox(NULL, buff, titl.c_str(), MB_OK);

	SHGetFolderPath(NULL, cidl, NULL, SHGFP_TYPE_CURRENT, path);
	titl = bttl + _T("SHGetFolderPath(current)");
	MessageBox(NULL, path, titl.c_str(), MB_OK);

	SHGetFolderPath(NULL, cidl, NULL, SHGFP_TYPE_DEFAULT, path);
	titl = bttl + _T("SHGetFolderPath(default)");
	MessageBox(NULL, path, titl.c_str(), MB_OK);

	SHGetSpecialFolderLocation(NULL, cidl, &pidl);
	SHGetPathFromIDList(pidl, path);
	titl = bttl + _T("SHGetSpecialFolderLocation+SHGetPathFromIDList");
	MessageBox(NULL, path, titl.c_str(), MB_OK);

	SHGetFileInfo((LPCTSTR)pidl, 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME | SHGFI_PIDL);
	titl = bttl + _T("SHGetSpecialFolderLocation+SHGetFileInfo");
	MessageBox(NULL, sfi.szDisplayName, titl.c_str(), MB_OK);

	pMalloc->Free(pidl);
	pMalloc->Release();

	SHGetFolderLocation(NULL, cidl, NULL, 0, &pidl);
	SHGetPathFromIDList(pidl, path);
	titl = bttl + _T("SHGetFolderLocation+SHGetPathFromIDList");
	MessageBox(NULL, path, titl.c_str(), MB_OK);

	SHGetFileInfo((LPCTSTR)pidl, 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME | SHGFI_PIDL);
	titl = bttl + _T("SHGetFolderLocation+SHGetFileInfo");
	MessageBox(NULL, sfi.szDisplayName, titl.c_str(), MB_OK);

	pMalloc->Free(pidl);
	pMalloc->Release();

	// only for XP or newer
//	SHGetFolderPathAndSubDir(NULL, cidl, NULL, SHGFP_TYPE_CURRENT, _T("Mozilla\\Firefox\\Profiles"), path);
//	MessageBox(NULL, path, titl.c_str(), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void ShellFileRedirTests()
{
	LPCTSTR path1 = _T("C:\\Program Files\\test.txt\0");
	LPCTSTR path2 = _T("C:\\Program Files\\test copy.txt\0");
	LPCTSTR path3 = _T("C:\\Program Files\\test move.txt\0");
	LPCTSTR path4 = _T("C:\\Program Files\\test rename.txt\0");

	#pragma comment(lib, "shell32")

	bool           ok, ok1, ok2, ok3, ok4;
	SHFILEOPSTRUCT fo = { NULL, 0, NULL, NULL, FOF_MULTIDESTFILES };

	MessageBox(NULL, _T("Before the copy test."), APPNAME _T("::ShellFileRedirTests"), MB_OK);

	fo.pFrom = path1;
	fo.pTo   = path2;
	fo.wFunc = FO_COPY;
	ok1      = SHFileOperation(&fo) == 0;

	MessageBox(NULL, _T("After the copy test."), APPNAME _T("::ShellFileRedirTests"), MB_OK);

	fo.pFrom = path2;
	fo.pTo   = path3;
	fo.wFunc = FO_MOVE;
	ok2      = SHFileOperation(&fo) == 0;

	MessageBox(NULL, _T("After the move test."), APPNAME _T("::ShellFileRedirTests"), MB_OK);

	fo.pFrom = path3;
	fo.pTo   = path4;
	fo.wFunc = FO_RENAME;
	ok3      = SHFileOperation(&fo) == 0;

	MessageBox(NULL, _T("After the rename test."), APPNAME _T("::ShellFileRedirTests"), MB_OK);

	fo.pFrom = path4;
	fo.wFunc = FO_DELETE;
	ok4      = SHFileOperation(&fo) == 0;

	MessageBox(NULL, _T("After the delete test."), APPNAME _T("::ShellFileRedirTests"), MB_OK);

	ok       = ok1 && ok2 && ok3 && ok4;

	if( ok ) MessageBox(NULL, _T("Passed the test."),      APPNAME _T("::ShellFileRedirTests"), MB_OK);
	else     MessageBox(NULL, _T("Didn't pass the test."), APPNAME _T("::ShellFileRedirTests"), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void FileRedirROPerfTest()
{
	HFILE  hFile;
	int    max   =  100000;
	int    count =  0;
	LPCSTR patht = "C:\\Program Files\\test.txt";
//	LPCSTR patht = "conin$";
	bool   error = false;

	unsigned int t1 = GetTickCount();

	while( max-- )
	{
		hFile = _lopen(patht, OF_READ);

		if( hFile != HFILE_ERROR )
			_lclose(hFile);
		else
			error = true;
	}

	TCHAR    msg[1024];
	unsigned int t2 = GetTickCount() - t1;

	wsprintf(msg, _T("%d"), t2);

	tstring ttl = tstring(APPNAME _T("::FileRedirROPerfTest - ")) + (error ? _T("Errors encountered") : _T("No errors encountered"));

	MessageBox(NULL, msg, ttl.c_str(), MB_OK);
}

// ----------------------------------------------------------------------------
void FileRedirRWPerfTest()
{
	HFILE  hFile;
	int    max   =  100000;
	int    count =  0;
	LPCSTR patht = "C:\\Program Files\\test.txt";
//	LPCSTR patht = "conin$";
	bool   error = false;

	unsigned int t1 = GetTickCount();

	while( max-- )
	{
		hFile = _lopen(patht, OF_READWRITE);

		if( hFile != HFILE_ERROR )
			_lclose(hFile);
		else
			error = true;
	}

	TCHAR    msg[1024];
	unsigned int t2 = GetTickCount() - t1;

	wsprintf(msg, _T("%d"), t2);

	tstring ttl = tstring(APPNAME _T("::FileRedirRWPerfTest - ")) + (error ? _T("Errors encountered") : _T("No errors encountered"));

	MessageBox(NULL, msg, ttl.c_str(), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void OldFileFuncsTest()
{
	HFILE  hFile;
	LPCSTR patht = "C:\\Program Files\\test.txt";
//	LPCSTR pathe = "C:\\Program Files\\jauntePE.dll";

	hFile = _lcreat(patht, 0);

	if( hFile != HFILE_ERROR )
		_lclose(hFile);

	hFile = _lopen (patht, OF_READWRITE);

	if( hFile != HFILE_ERROR )
		_lwrite(hFile, "test", 5);

	if( hFile != HFILE_ERROR )
		_lclose(hFile);

//	DWORD hand;
//	DWORD size = GetFileVersionInfoSize(pathe, &hand);

//	if( size ) MessageBox(NULL, _T("Passed the test."),      APPNAME _T("::OldFileFuncsTest"), MB_OK);
//	else       MessageBox(NULL, _T("Didn't pass the test."), APPNAME _T("::OldFileFuncsTest"), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RegQueryInfoKeyTest(HKEY rkey, LPCTSTR skey)
{
	DWORD   numSubKeys, maxSubKeyNameLen, numValues, maxValueNameLen, maxValueDataLen;

	tstring msg   = _T("Errors encountered.");
	HKEY    hKey  = NULL;
	bool    error = false;
	int     i     = 0;

	RegOpenKey(rkey, skey, &hKey);

	if( hKey )
	{
		LONG res = RegQueryInfoKey(hKey, NULL, NULL, NULL, &numSubKeys, &maxSubKeyNameLen,
								   NULL, &numValues, &maxValueNameLen, &maxValueDataLen,
								   NULL, NULL);
		RegCloseKey(hKey);
	}
	else
	{
		error = true;
		msg  += _T("\n\nUnable to open the key ***") + tstring(skey) + _T("***.");
	}

	tstring ttl = tstring(APPNAME _T("::RegQueryInfoKey - ")) + (error ? _T("Errors encountered") : _T("No errors encountered"));

	if( !error )
	{
		TCHAR nbr[16];
		msg  = tstring(_itot(numSubKeys, nbr, 10))     + _T(" subkeys found.\n");
		msg += _T("The longest subkey name is ")       + tstring(_itot(maxSubKeyNameLen, nbr, 10)) + _T(" characters long.\n");
		msg += tstring(_itot(numValues, nbr, 10))      + _T(" values found.\n");
		msg += _T("The longest value name is ")        + tstring(_itot(maxValueNameLen, nbr, 10))  + _T(" characters long.\n");
		msg += _T("The longest value data length is ") + tstring(_itot(maxValueDataLen, nbr, 10))  + _T(" bytes long.\n");
	}

	MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RegEnumKeyTest(HKEY rkey, LPCTSTR skey)
{
	tstrings list;
	tstring  msg   = _T("Errors encountered.");
	HKEY     hKey  = NULL;
	HKEY     hSub  = NULL;
	bool     error = false;
	int      i     = 0;

	RegOpenKey(rkey, skey, &hKey);

	if( hKey )
	{
		tstring sname;
		TCHAR   name[MAX_PATH], nbr[16];
		DWORD   size = SIZEOF(name);
		int     ns   = 0;

		while( RegEnumKey(hKey, i, name, size) == ERROR_SUCCESS )
		{
			ns     =    0;
			sname  =    name;
			sname +=   _T(" (");
			hSub   =    NULL;

			RegOpenKey (hKey, name, &hSub);

			if( hSub )
			{
				while( RegEnumKey(hSub, ns, name, size) == ERROR_SUCCESS )
					ns++;
			}

			sname +=    hSub == NULL ? _T("can't open") : _T("can open: ");
			sname +=    hSub == NULL ? _T("")           : _itot(ns, nbr, 10);
			sname +=    hSub == NULL ? _T(")")          : _T(" subkeys found)");

			RegCloseKey(hSub);

			list.push_back(sname);
			i++;
		}

		std::sort(list.begin(), list.end(), tstringGreater);

		RegCloseKey(hKey);
	}
	else
	{
		error = true;
		msg  += _T("\n\nUnable to open the key ***") + tstring(skey) + _T("***.");
	}

	tstring ttl = tstring(APPNAME _T("::RegEnumKey - ")) + (error ? _T("Errors encountered") : _T("No errors encountered"));

	if( !error )
	{
		TCHAR nbr[16];
		int   num = min(list.size(), 20);
		msg       = tstring(_itot(list.size(), nbr, 10)) + _T(" keys enumerated. First 20 are:\n\n");

		for( int i = 0; i < num; i++ )
			msg += _T("***") + list[i] + _T("***\n");
	}

	MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RegEnumValueTest(HKEY rkey, LPCTSTR skey)
{
	tstrings list;
	tstring  msg   = _T("Errors encountered.");
	HKEY     hKey  = NULL;
	bool     error = false;
	DWORD    mlen  = 0;
	int      i     = 0;

	RegOpenKey(rkey, skey, &hKey);

	if( hKey )
	{
		TCHAR   numb[16];
		TCHAR   name[MAX_PATH] = _T("\0"), snam[MAX_PATH];
		DWORD   nmsz = SIZEOF(name);
		DWORD   type = 0;

//		RegSetValueEx(hKey, NULL, 0, REG_SZ, (const BYTE*)name, 1024);

		RegQueryInfoKey(hKey, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &mlen, NULL, NULL);

		DWORD   dasz = mlen;
		BYTE*   data = new BYTE [mlen];
		LPTSTR  line = new TCHAR[mlen+MAX_PATH+1024];
		LPCTSTR styp;

		while( RegEnumValue(hKey, i++, name, &nmsz, NULL, &type, data, &dasz) == ERROR_SUCCESS )
		{
			switch( type )
			{
				case REG_SZ:     styp = _T("string");  break;
				case REG_DWORD:  styp = _T("dword");   break;
				case REG_BINARY: styp = _T("binary");  break;
				default:         styp = _T("unknown"); break;
			}

			if( *name ) _sntprintf(snam, SIZEOF(snam), _T("name=\"%s\""), name);
			else        _tcscpy   (snam, _T("<default> value"));

			_sntprintf(line, SIZEOF(line), _T("%s, type=%lu(%s), size=%lu"), snam, type, styp, dasz);

			if( type == REG_SZ )
			{
				_tcscat(line, _T(", data=\""));
				_tcscat(line,  (LPTSTR)data);
				_tcscat(line, _T("\""));
			}
			else if( type == REG_DWORD )
			{
				_sntprintf(numb,  SIZEOF(numb), _T("%lu"), *((DWORD*)data));
				_tcscat   (line, _T(", data="));
				_tcscat   (line,  (LPTSTR)numb);
			}

			list.push_back(line);

			*name = _T('\0');
			nmsz  = SIZEOF(name);
			type  = 0;
			dasz  = mlen;
		}

		std::sort(list.begin(), list.end(), tstringGreater);
		RegCloseKey(hKey);
		delete [] line;
		delete [] data;
	}
	else
	{
		error = true;
		msg  += _T("\n\nUnable to open the key ***") + tstring(skey) + _T("***.");
	}

	tstring ttl = tstring(APPNAME _T("::RegEnumValue - ")) + (error ? _T("Errors encountered") : _T("No errors encountered"));

	if( !error )
	{
		TCHAR nbr[16];
		int   num = min(list.size(), 20);
		msg       = tstring(_itot(list.size(), nbr, 10)) +
					_T(" values enumerated. Maximum data length is ") +
					tstring(_itot(mlen, nbr, 10)) +
					_T(". First 20 are:\n\n");

		for( int i = 0; i < num; i++ )
		{
//			msg += _T("***") + list[i] + _T("***\n");
			msg += list[i] + _T("\n");
		}
	}

	MessageBox(NULL, msg.c_str(), ttl.c_str(), MB_OK);
}*/

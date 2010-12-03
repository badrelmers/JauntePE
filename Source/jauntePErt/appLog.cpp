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

// Code for the logging facilities of the dll

#ifdef BASICLOG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include <cstdio>
#include <share.h>
#include <stdarg.h>

#undef  _LOGMSLOT
#undef  _LOGTOREG

class AppLog
{
public:
	static void  Init(BYTE _logRun, bool firstTime=true);
	static void  Exit();

#ifdef _JPEANSI
	static void  Start(LPCSTR  path, bool _logToLog=true, bool logInit=true);
#else
	static void  Start(LPCWSTR path, bool _logToLog=true, bool logInit=true);
#endif
	static void  Stop ();

	static void  __cdecl Logv(LPCSTR  line, ...);
	static void  __cdecl Logv(LPCWSTR line, ...);

#ifdef _LOGBUILD
//	static void  Log(LPCSTR  line, bool logDebug=true, bool logFile=false);
//	static void  Log(LPCWSTR line, bool logDebug=true, bool logFile=false);
	static void  Log(LPCSTR  line, bool logDebug, bool logFile);
	static void  Log(LPCWSTR line, bool logDebug, bool logFile);
	static void  LogLines(FILE* file);
#else
	static void  Log(LPCSTR  line);
	static void  Log(LPCWSTR line);
#endif

private:
#ifdef _JPEANSI
	static CHAR   logFile[MAX_PATH];
#else
	static WCHAR  logFile[MAX_PATH];
#endif
	static bool   logToLog;
	static FILE*  logFP;
#ifdef _LOGMSLOT
	static HANDLE logSlot;
#endif
#ifdef _LOGTOREG
	static HKEY   loghKey;
	static int    logLine;
#endif
#ifdef _LOGBUILD
	static BYTE          logRun;
#ifdef _JPEANSI
	static astringsA     logLines;
#else
	static wstringsA     logLines;
#endif
	static utl::CritSect logLinesCS;
#endif
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _JPEANSI
CHAR   AppLog::logFile[MAX_PATH] =  "applog.log";
#else
WCHAR  AppLog::logFile[MAX_PATH] = L"applog.log";
#endif
bool   AppLog::logToLog          = false;
FILE*  AppLog::logFP             = NULL;

#ifdef _LOGMSLOT
HANDLE AppLog::logSlot           = NULL;
#endif

#ifdef _LOGTOREG
HKEY   AppLog::loghKey           = NULL;
int    AppLog::logLine           = 0;
#endif

#ifdef _LOGBUILD
BYTE          AppLog::logRun     = 0;
#ifdef _JPEANSI
astringsA     AppLog::logLines;
#else
wstringsA     AppLog::logLines;
#endif
utl::CritSect AppLog::logLinesCS;
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _LOGMSLOT
void AppLog::Init(BYTE _logRun, bool firstTime)
{
	if( firstTime )
	{
		ByPassNTDBeg();
		ByPassDrvBeg();
		ByPassWFSBeg();
		ByPassRegBeg();
		logSlot = CreateFileA("\\\\.\\mailslot\\JPELogger", GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
		OutputDebugStringA(logSlot != NULL ? "AppLog::Init - successfully opened log mailslot\n" : "AppLog::Init - failed to open log mailslot\n");
		ByPassRegEnd();
		ByPassWFSEnd();
		ByPassDrvEnd();
		ByPassNTDEnd();
	}

	#ifdef _LOGBUILD
	logRun = _logRun;
	#endif
}

// ----------------------------------------------------------------------------
void AppLog::Exit()
{
	if( logSlot )
		ext::CloseHandle(logSlot);
	logSlot = NULL;
}
#endif // _LOGMSLOT

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _LOGTOREG
void AppLog::Init(BYTE _logRun, bool firstTime)
{
	if( firstTime )
	{
		ByPassNTDBeg();
		ByPassDrvBeg();
		ByPassWFSBeg();
		ByPassRegBeg();
		CHAR    skey[MAXPATH];
		sprintf(skey, "Software\\JauntePE\\RunLog\\%lu", GetCurrentProcessId());
		RegCreateKeyA(HKEY_CURRENT_USER, skey, &loghKey);
//		OutputDebugStringA(loghKey != NULL ? "AppLog::Init - successfully opened log registry key\n" : "AppLog::Init - failed to open log registry key\n");
		ByPassRegEnd();
		ByPassWFSEnd();
		ByPassDrvEnd();
		ByPassNTDEnd();
	}

#ifdef _LOGBUILD
	logRun  = _logRun;
#endif
}

// ----------------------------------------------------------------------------
void AppLog::Exit()
{
	if( loghKey )
		RegCloseKey(loghKey);
	loghKey = NULL;
}
#endif // _LOGTOREG

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _LOGMSLOT
#else
#ifdef _LOGTOREG
#else

#ifdef _LOGBUILD
void AppLog::Init(BYTE _logRun, bool firstTime) { logRun = _logRun; }
#else
void AppLog::Init(BYTE _logRun, bool firstTime) {}
#endif
void AppLog::Exit() {}

#endif // _LOGTOREG
#endif // _LOGMSLOT

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void AppLog::Start(LPCSTR path, bool _logToLog, bool logInit)
{
	strcpy(logFile, path);

	logToLog = _logToLog;

	if( logToLog )
	{
		FILE* tmpFP =  fopen (logFile, "w");
		if(   tmpFP )  fclose(tmpFP);
		logFP       = _fsopen(logFile, "ac", _SH_DENYNO);
	}

	#ifdef _LOGBUILD
	if( logInit )
		Log("AppLog::Init - Initializing log file\n", true, false);
	#else
	if( logInit )
		Log("AppLog::Init - Initializing log file\n");
	#endif
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
void AppLog::Start(LPCWSTR path, bool _logToLog, bool logInit)
{
	wcscpy(logFile, path);

	logToLog = _logToLog;

	if( logToLog )
	{
		FILE* tmpFP = _wfopen (logFile, L"wb");
		if(   tmpFP )  fclose (tmpFP);
		logFP       = _wfsopen(logFile, L"acb", _SH_DENYNO);

		BYTE   ucmarker[] = { 0xFF, 0xFE };
		fwrite(ucmarker, sizeof(BYTE), SIZEOF(ucmarker), logFP);
	}

	#ifdef _LOGBUILD
	if( logInit )
		Log("AppLog::Init - Initializing log file\n", true, false);
	#else
	if( logInit )
		Log("AppLog::Init - Initializing log file\n");
	#endif
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
void AppLog::Stop()
{
	if( logFP )
	{
		fclose(logFP);
		logFP = NULL;
	}
}

// ----------------------------------------------------------------------------
void __cdecl AppLog::Logv(LPCSTR line, ...)
{
	va_list  args;
	va_start(args, line);

	CHAR* message = new CHAR[65535];
	vsprintf(message, line, args);

	va_end(args);

	#ifdef _LOGBUILD
	Log(message, true, false);
	#else
	Log(message);
	#endif

	delete [] message;
}

// ----------------------------------------------------------------------------
void __cdecl AppLog::Logv(LPCWSTR line, ...)
{
	va_list  args;
	va_start(args, line);

	WCHAR* message = new WCHAR[65535];
	vswprintf(message, line, args);

	va_end(args);

	#ifdef _LOGBUILD
	Log(message, true, false);
	#else
	Log(message);
	#endif

	delete [] message;
}

// ----------------------------------------------------------------------------
#ifdef _LOGBUILD
void AppLog::Log(LPCSTR line, bool logDebug, bool logFile)
#else
void AppLog::Log(LPCSTR line)
#endif
{
//	astring aline = line ? line : "<empty>";
	LPCSTR  aline = line ? line : "<empty>";

#ifdef _LOGBUILD
	if( logDebug )
	{
		ByPassNTDBeg();
		ByPassDrvBeg();
		ByPassWFSBeg();
		ByPassRegBeg();
		OutputDebugStringA(line);
		ByPassRegEnd();
		ByPassWFSEnd();
		ByPassDrvEnd();
		ByPassNTDEnd();

/*		logLinesCS.Lock();
		ByPassNTDBeg();
		ByPassDrvBeg();
		ByPassWFSBeg();
		ByPassRegBeg();*/

/*		#ifdef _LOGMSLOT
		if( logSlot )
		{
			DWORD     write;
			WriteFile(logSlot, line, strlen(line)+1, &write, NULL);
		}
		#endif*/

/*		#ifdef _LOGTOREG
		if( loghKey )
		{
//			logLinesCS.Lock();
			static CHAR nbr[16];
//			static CHAR nbr[16] = "Line0000A";
			sprintf(nbr, "Line%5.5d", ++logLine);
//			RegSetValueExA(loghKey, nbr, 0, REG_SZ, (BYTE*) line, (strlen( line)+1)*sizeof(CHAR));
			RegSetValueExA(loghKey, nbr, 0, REG_SZ, (BYTE*)aline, (strlen(aline)+1)*sizeof(CHAR));
//			logLinesCS.Unlock();
		}
		#endif*/

/*		ByPassRegEnd();
		ByPassWFSEnd();
		ByPassDrvEnd();
		ByPassNTDEnd();
		logLinesCS.Unlock();*/
	}

	if( logFile && logFP )
#else
	if( logFP )
#endif
	{
//		fputs ( line, logFP);
		fputs (aline, logFP);
//		fflush(logFP);
	}
#ifdef _LOGBUILD
	else if( logRun > 1 )
	{
#ifdef _JPEANSI
		logLinesCS.Lock();
//		logLines.push_back( line);
		logLines.push_back(aline);
		logLinesCS.Unlock();
#else
		int      size   = strlen(aline);
		wchar_t* wline  = new wchar_t[size+2];
		for( int c   = 0; c < size; c++ )
			wline[c] = (wchar_t)aline[c];
		wline[size]  = L'\0';
		logLinesCS.Lock();
		logLines.push_back(wline);
		logLinesCS.Unlock();
		delete [] wline;
#endif
	}
#endif
}

// ----------------------------------------------------------------------------
#ifdef _LOGBUILD
void AppLog::Log(LPCWSTR line, bool logDebug, bool logFile)
#else
void AppLog::Log(LPCWSTR line)
#endif
{
//	wstring wline = line ? line : L"<empty>";
	LPCWSTR wline = line ? line : L"<empty>";

#ifdef _LOGBUILD
	if( logDebug )
	{
		ByPassNTDBeg();
		ByPassDrvBeg();
		ByPassWFSBeg();
		ByPassRegBeg();
		OutputDebugStringW(line);
		ByPassRegEnd();
		ByPassWFSEnd();
		ByPassDrvEnd();
		ByPassNTDEnd();

/*		logLinesCS.Lock();
		ByPassNTDBeg();
		ByPassDrvBeg();
		ByPassWFSBeg();
		ByPassRegBeg();*/

/*		#ifdef _LOGMSLOT
		if( logSlot )
		{
			DWORD     write;
			int       size  = wcslen(line);
			char*     aline = new char[size+2];
			for( int c = 0; c < size+1; c++ )
				aline[c] = (char)line[c];
			WriteFile(logSlot, aline, size+1, &write, NULL);
			delete [] aline;
		}
		#endif*/

/*		#ifdef _LOGTOREG
		if( loghKey )
		{
//			logLinesCS.Lock();
			static WCHAR nbr[16];
//			static WCHAR nbr[16] = L"Line0000W";
			swprintf(nbr, L"Line%5.5d", ++logLine);
//			RegSetValueExW(loghKey, nbr, 0, REG_SZ, (BYTE*) line, (wcslen( line)+1)*sizeof(WCHAR));
			RegSetValueExW(loghKey, nbr, 0, REG_SZ, (BYTE*)wline, (wcslen(wline)+1)*sizeof(WCHAR));
//			logLinesCS.Unlock();
/*			int   size   = wcslen(wline);
			char* aline  = new char[size+2];
			for( int c   = 0; c < size; c++ )
			{
//				aline[c] = (char) line[c];
				aline[c] = (char)wline[c];
			}
			aline[size]  = '\0';
			static CHAR nbr[16] = "Line0000W";
			RegSetValueExA(loghKey, nbr, 0, REG_SZ, (BYTE*)aline, (size+1)*sizeof(CHAR));
			delete [] aline;*/
/*		}
		#endif*/

/*		ByPassRegEnd();
		ByPassWFSEnd();
		ByPassDrvEnd();
		ByPassNTDEnd();
		logLinesCS.Unlock();*/
	}

	if( logFile && logFP )
#else
	if( logFP )
#endif
	{
//		fputws( line, logFP);
		fputws(wline, logFP);
//		fflush(logFP);
	}
#ifdef _LOGBUILD
	else if( logRun > 1 )
	{
#ifdef _JPEANSI
//		int   size   = wcslen( line);
		int   size   = wcslen(wline);
		char* aline  = new char[size+2];
		for( int c   = 0; c < size; c++ )
		{
//			aline[c] = (char) line[c];
			aline[c] = (char)wline[c];
		}
		aline[size]  = '\0';
		logLinesCS.Lock();
		logLines.push_back(aline);
		logLinesCS.Unlock();
		delete [] aline;
#else
		logLinesCS.Lock();
		logLines.push_back(wline);
		logLinesCS.Unlock();
#endif
	}
#endif
}

#ifdef _LOGBUILD
// ----------------------------------------------------------------------------
void AppLog::LogLines(FILE* file)
{
	size_t n = logLines.size();

#ifdef _JPEANSI
	for( size_t l = 0; l < n; l++ )
		fputs(logLines[l].c_str(), file);
#else
	for( size_t l = 0; l < n; l++ )
		fputws(logLines[l].c_str(), file);
#endif
}
#endif

#endif // BASICLOG

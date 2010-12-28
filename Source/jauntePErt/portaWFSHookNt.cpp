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

// NT-based Native Hook functions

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
NTSTATUS __stdcall hookNtQueryAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT FILE_BASIC_INFORMATION* fileInfo)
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
NTSTATUS __stdcall hookNtQueryDirectoryFile(IN HANDLE fileHandle, IN HANDLE event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, OUT PVOID fileInfo, IN ULONG fileInfoLen, IN FILE_INFORMATION_CLASS fileInfoClass, IN BOOLEAN retSingleEntry, IN PUNICODE_STRING fileMask OPTIONAL, IN BOOLEAN restartScan)
{
//	if( gCallSyst || gByPassWFS || gByPassNTD )
	if( gCallSyst || gByPassNTD )
		return apifNtQueryDirectoryFile(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fileInfo, fileInfoLen, fileInfoClass, retSingleEntry, fileMask, restartScan);

	NTSTATUS ret = apifNtQueryDirectoryFile(fileHandle, event, apcRoutine, apcContext, ioStatusBlock, fileInfo, fileInfoLen, fileInfoClass, retSingleEntry, fileMask, restartScan);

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
			bool hasMask = fileMask && fileMask->Length && fileMask->Buffer;
#ifdef _LOGWFS
			char   fileInfoMsg[1024];
			LPCSTR fileInfoClassStr = "<unknown>";

//			switch( fileInfoClass )
//			{
//			case FileBothDirectoryInformation:   fileInfoClassStr = "FileBothDirectoryInformation";   break;
//			case FileDirectoryInformation:       fileInfoClassStr = "FileDirectoryInformation";       break;
//			case FileFullDirectoryInformation:   fileInfoClassStr = "FileFullDirectoryInformation";   break;
//			case FileIdBothDirectoryInformation: fileInfoClassStr = "FileIdBothDirectoryInformation"; break;
//			case FileIdFullDirectoryInformation: fileInfoClassStr = "FileIdFullDirectoryInformation"; break;
//			case FileNamesInformation:           fileInfoClassStr = "FileNamesInformation";           break;
//			case FileObjectIdInformation:        fileInfoClassStr = "FileObjectIdInformation";        break;
//			case FileReparsePointInformation:    fileInfoClassStr = "FileReparsePointInformation";    break;
//			}

			LOGWFS(szNtQueryDirectoryFile, objName, false);
			LOGWFS(szNtQueryDirectoryFile, hasMask        ? fileMask->Buffer        : L"<no file mask>",         false);
			LOGWFS(szNtQueryDirectoryFile, retSingleEntry ? "Single entry:   true"  :  "Single entry:   false",  false);
			LOGWFS(szNtQueryDirectoryFile, restartScan    ? "Restart scan:   true"  :  "Restart scan:   false",  false);
			LOGWFS(szNtQueryDirectoryFile, event          ? "Event:          given" :  "Event:          <null>", false);
			LOGWFS(szNtQueryDirectoryFile, apcRoutine     ? "APC Routine:    given" :  "APC Routine:    <null>", false);
			LOGWFS(szNtQueryDirectoryFile, apcContext     ? "APC Context:    given" :  "APC Context:    <null>", false);
			LOGWFS(szNtQueryDirectoryFile, ioStatusBlock  ? "IOStatBlock:    given" :  "IOStatBlock:    <null>", false);
			LOGWFS(szNtQueryDirectoryFile, fileInfo       ? "FileInfo:       given" :  "FileInfo:       <null>", false);

			sprintf(fileInfoMsg, "FileInfo Len:   %d",       fileInfoLen);
			LOGWFS(szNtQueryDirectoryFile, fileInfoMsg,      false);

			sprintf(fileInfoMsg, "FileInfo Class: %d - %s",  fileInfoClass, fileInfoClassStr);
			LOGWFS(szNtQueryDirectoryFile, fileInfoMsg,      false);
#endif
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

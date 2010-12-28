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

// NT-based Native Hook functions

#ifdef _USENTDLL
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtClose(IN HANDLE handle)
{
	if( JUSTCALLNTDLL )
		return apifNtClose(handle);

	GetCaller();
	BEGSERIALIZE(szNtClose, hookNtClose);

	NTSTATUS ret  = STATUS_SUCCESS;
	regKey*  pKey = NULL;

	if( (pKey = GetKeyIt((HKEY)handle)) != NULL )
	{
		CALLREDIRD();

		LogCaller();

		HKEY hKey = pKey->hKey;

		gRegKeys.Close(pKey);

		if( hKey != INVALID_HKEY && hKey )
		{
			ByPassNTDBeg();
			ret   = apifNtClose(hKey);
			ByPassNTDEnd();
		}

		LOGRET(ret);
	}
	else
	{
		ByPassNTDBeg();
		ret = apifNtClose(handle);
		ByPassNTDEnd();
	}

	ENDSERIALIZE(szNtClose);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtCreateKey(PHANDLE phKey, ACCESS_MASK access, POBJECT_ATTRIBUTES objAttrs, ULONG ttlIndx, PUNICODE_STRING clss, ULONG opts, PULONG disp)
{
	if( JUSTCALLNTDLL )
		return apifNtCreateKey(phKey, access, objAttrs, ttlIndx, clss, opts, disp);

	GetCaller();
	BEGSERIALIZE(szNtCreateKey, hookNtCreateKey);

	OBJECT_ATTRIBUTES lclAttrs;
	OBJECT_ATTRIBUTES*  pAttrs = objAttrs;

	if( objAttrs && objAttrs->RootDirectory )
	{
		regKey* pKey;

		if( (pKey = GetKeyIt((HKEY)objAttrs->RootDirectory)) != NULL )
		{
			CALLREDIRD();

			if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			{
				pAttrs = &lclAttrs;
				memcpy  (&lclAttrs, objAttrs, sizeof(lclAttrs));
				lclAttrs.RootDirectory = pKey->hKey;
			}
		}
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtCreateKey(phKey, access, pAttrs, ttlIndx, clss, opts, disp);
	ByPassNTDEnd();

	if( phKey )
	{
//	LOGREG(szNtCreateKey, (HKEY)objAttrs->RootDirectory, objAttrs->ObjectName->Buffer, false);
	LOGREG(szNtCreateKey, (HKEY)*phKey, (LPCSTR)NULL, false);
	}
	else
	{
//	LOGREG(szNtCreateKey, (HKEY)objAttrs->RootDirectory, objAttrs->ObjectName->Buffer, false);
	LOGREG(szNtCreateKey, (HKEY)NULL, (LPCSTR)NULL, false);
	}

	LogCaller();

	LOGRET(ret);
	ENDSERIALIZE(szNtCreateKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtEnumerateKey(IN HANDLE hKey, IN ULONG index, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength)
{
	if( JUSTCALLNTDLL )
		return apifNtEnumerateKey(hKey, index, keyInfoClass, keyInfo, length, resLength);

	GetCaller();
	BEGSERIALIZE(szNtEnumerateKey, hookNtEnumerateKey);

	LOGREG(szNtEnumerateKey, (HKEY)hKey, (LPCSTR)NULL, false);
	LogCaller();

	regKey* pKey;

	if( (pKey = GetKeyIt((HKEY)hKey)) != NULL )
	{
		CALLREDIRD();

		if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			hKey = pKey->hKey;
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtEnumerateKey(hKey, index, keyInfoClass, keyInfo, length, resLength);
	ByPassNTDEnd();

	LOGRET(ret);
	ENDSERIALIZE(szNtEnumerateKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtNotifyChangeKey(IN HANDLE hKey, IN HANDLE Event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG compFilter, IN BOOLEAN watchTree, OUT PVOID buffer OPTIONAL, IN ULONG buffSize, IN BOOLEAN asynch)
{
	if( JUSTCALLNTDLL )
		return apifNtNotifyChangeKey(hKey, Event, apcRoutine, apcContext, ioStatusBlock, compFilter, watchTree, buffer, buffSize, asynch);

	GetCaller();
	BEGSERIALIZE(szNtNotifyChangeKey, hookNtNotifyChangeKey);

	LOGREG(szNtNotifyChangeKey, (HKEY)hKey, (LPCSTR)NULL, false);
	LogCaller();

	regKey* pKey;

	if( (pKey = GetKeyIt((HKEY)hKey)) != NULL )
	{
		CALLREDIRD();

		if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			hKey = pKey->hKey;
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtNotifyChangeKey(hKey, Event, apcRoutine, apcContext, ioStatusBlock, compFilter, watchTree, buffer, buffSize, asynch);
	ByPassNTDEnd();

	LOGRET(ret);
	ENDSERIALIZE(szNtNotifyChangeKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtOpenKey(OUT PHANDLE phKey, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs)
{
	if( JUSTCALLNTDLL )
		return apifNtOpenKey(phKey, access, objAttrs);

	GetCaller();
	BEGSERIALIZE(szNtOpenKey, hookNtOpenKey);

	OBJECT_ATTRIBUTES lclAttrs;
	OBJECT_ATTRIBUTES*  pAttrs = objAttrs;

	if( objAttrs && objAttrs->RootDirectory )
	{
		regKey* pKey;

		if( (pKey = GetKeyIt((HKEY)objAttrs->RootDirectory)) != NULL )
		{
			CALLREDIRD();

			if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			{
				pAttrs = &lclAttrs;
				memcpy  (&lclAttrs, objAttrs, sizeof(lclAttrs));
				lclAttrs.RootDirectory = pKey->hKey;
			}
		}
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtOpenKey(phKey, access, pAttrs);
	ByPassNTDEnd();

	if( phKey )
	{
//	LOGREG(szNtOpenKey, (HKEY)objAttrs->RootDirectory, objAttrs->ObjectName->Buffer, false);
	LOGREG(szNtOpenKey, (HKEY)*phKey, (LPCSTR)NULL, false);
	}
	else
	{
//	LOGREG(szNtOpenKey, (HKEY)objAttrs->RootDirectory, objAttrs->ObjectName->Buffer, false);
	LOGREG(szNtOpenKey, (HKEY)NULL, (LPCSTR)NULL, false);
	}

	LogCaller();

	LOGRET(ret);
	ENDSERIALIZE(szNtOpenKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtQueryKey(IN HANDLE hKey, IN KEY_INFORMATION_CLASS keyInfoClass, OUT PVOID keyInfo OPTIONAL, IN ULONG length, OUT PULONG resLength)
{
	if( JUSTCALLNTDLL )
		return apifNtQueryKey(hKey, keyInfoClass, keyInfo, length, resLength);

	GetCaller();
	BEGSERIALIZE(szNtQueryKey, hookNtQueryKey);

	LOGREG(szNtQueryKey, (HKEY)hKey, (LPCSTR)NULL, false);
	LogCaller();

	regKey* pKey;

	if( (pKey = GetKeyIt((HKEY)hKey)) != NULL )
	{
		CALLREDIRD();

		if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			hKey = pKey->hKey;
	}

	ByPassNTDBeg();
	NTSTATUS ret = apifNtQueryKey(hKey, keyInfoClass, keyInfo, length, resLength);
	ByPassNTDEnd();

	LOGRET(ret);
	ENDSERIALIZE(szNtQueryKey);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookNtSetValueKey(IN HANDLE hKey, IN PUNICODE_STRING valName, IN ULONG ttlIndex OPTIONAL, IN ULONG type, IN PVOID data, IN ULONG dataSize)
{
	if( JUSTCALLNTDLL )
		return apifNtSetValueKey(hKey, valName, ttlIndex, type, data, dataSize);

	GetCaller();
	BEGSERIALIZE(szNtSetValueKey, hookNtSetValueKey);

	LOGREG(szNtSetValueKey, (HKEY)hKey, valName ? valName->Buffer : L"<default>", false);
	LogCaller();

	regKey* pKey;

	if( (pKey = GetKeyIt((HKEY)hKey)) != NULL )
	{
		CALLREDIRD();

		if( pKey->hKey && pKey->hKey != INVALID_HKEY )
			hKey = pKey->hKey;
	}

//	REGDISCVOPN((HKEY)hKey, (LPCSTR)NULL, szNtSetValueKey);

	ByPassNTDBeg();
	NTSTATUS ret = apifNtSetValueKey(hKey, valName, ttlIndex, type, data, dataSize);
	ByPassNTDEnd();

	LOGRET(ret);
	ENDSERIALIZE(szNtSetValueKey);
	return ret;
}
/*
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookZwSetValueKey(IN HANDLE KeyHandle, IN PUNICODE_STRING ValueName, IN ULONG TitleIndex OPTIONAL, IN ULONG Type, IN PVOID Data, IN ULONG DataSize)
{
	if( gCallSyst )
		return apifZwSetValueKey(KeyHandle, ValueName, TitleIndex, Type, Data, DataSize);

	GetCaller();
	BEGSERIALIZE(szZwSetValueKey);
	LOGREG(szZwSetValueKey, (HKEY)KeyHandle, ValueName ? ValueName->Buffer : L"<default>", false);
	LogCaller();

	REGDISCVOPN((HKEY)KeyHandle, (LPCSTR)NULL, szZwSetValueKey);

	NTSTATUS ret = apifZwSetValueKey(KeyHandle, ValueName, TitleIndex, Type, Data, DataSize);

	LOGRET(ret);
	ENDSERIALIZE(szZwSetValueKey);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookZwCreateKey(PHANDLE hKey, ACCESS_MASK access, POBJECT_ATTRIBUTES attrs, ULONG ttlndx, PUNICODE_STRING Class, ULONG opts, PULONG disp)
{
	if( gCallSyst || gByPassReg )
		return apifZwCreateKey(hKey, access, attrs, ttlndx, Class, opts, disp);

	LOGREG(szZwCreateKey, (HKEY)attrs->RootDirectory, attrs->ObjectName->Buffer, false);

	NTSTATUS ret = apifZwCreateKey(hKey, access, attrs, ttlndx, Class, opts, disp);

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
NTSTATUS __stdcall hookZwOpenKey(PHANDLE hKey, ACCESS_MASK access, POBJECT_ATTRIBUTES attrs)
{
	if( gCallSyst || gByPassReg )
		return apifZwOpenKey(hKey, access, attrs);

	LOGREG(szZwOpenKey, (HKEY)attrs->RootDirectory, attrs->ObjectName->Buffer, false);

	NTSTATUS ret = apifZwOpenKey(hKey, access, attrs);

	LOGRET(ret);
	return ret;
}*/

#endif // _USENTDLL

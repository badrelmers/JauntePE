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

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _USENTDLL

#ifndef _USENTDDK
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// As taken from the About page of the ntundoc.chm file, which was downloaded
// from http://undocumented.ntinternals.net:
//
// This software and/or documentation is provided as free and it's freely
// avaiable and redisributable, in a entirety or in a parts as long as a Copyright
// and author's name are included. You are hereby permited to use, view, read, copy,
// print, publish, redistribute and modify this software and/or documentation.
//
// The software/documentation is provided to you "as is" without warranty of any kind.
// The entire risk of usage and all it's consequences including data loss and hardware
// damage are with you.
//
// If you do not agree to this license conditions please do not use our software
// and/or documentation.

// Written entirely by Tomasz Nowak <tommy@ntinternals.net>
// Sources of a informations and materials noticed inside
// Web release by Antek Sawicki <tenox@tenox.tc>
// Copyright © 2000 C4 Corporation
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
enum KEY_INFORMATION_CLASS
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
};
// ----------------------------------------------------------------------------
#endif // _USENTDDK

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

NTSTATUS APIENTRY NtSetValueKey(IN HANDLE hKey, IN PUNICODE_STRING valName, IN ULONG ttlIndex OPTIONAL, IN ULONG type, IN PVOID data, IN ULONG dataSize);
HOOKAPI(NTST HOOKFNC(NtSetValueKey)(IN HANDLE hKey, IN PUNICODE_STRING valName, IN ULONG ttlIndex OPTIONAL, IN ULONG type, IN PVOID data, IN ULONG dataSize), NtSetValueKey, regnsp);
NTSTATUS __stdcall hookNtSetValueKey(IN HANDLE hKey, IN PUNICODE_STRING valName, IN ULONG ttlIndex OPTIONAL, IN ULONG type, IN PVOID data, IN ULONG dataSize);

#endif // _USENTDLL

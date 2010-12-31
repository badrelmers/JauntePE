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
#define FILE_SUPERSEDE            0x00000000
#define FILE_OPEN                 0x00000001
#define FILE_CREATE               0x00000002
#define FILE_OPEN_IF              0x00000003
#define FILE_OVERWRITE            0x00000004
#define FILE_OVERWRITE_IF         0x00000005
#define FILE_MAXIMUM_DISPOSITION  0x00000005

enum FILE_INFORMATION_CLASS
{
	FileBothDirectoryInformation   = 3, // FindFirstFile/FindNextFile api functions use this
	FileIdBothDirectoryInformation = 37 // Vista shell functions use this
};

enum OBJECT_INFORMATION_CLASS
{
	ObjectNameInformation = 1,
};

struct FILE_BASIC_INFORMATION
{
	LARGE_INTEGER CreationTime;
	LARGE_INTEGER LastAccessTime;
	LARGE_INTEGER LastWriteTime;
	LARGE_INTEGER ChangeTime;
	ULONG         FileAttributes;
};

struct FILE_BOTH_DIR_INFORMATION
{
	ULONG         NextEntryOffset;
	ULONG         FileIndex;
	LARGE_INTEGER CreationTime;
	LARGE_INTEGER LastAccessTime;
	LARGE_INTEGER LastWriteTime;
	LARGE_INTEGER ChangeTime;
	LARGE_INTEGER EndOfFile;
	LARGE_INTEGER AllocationSize;
	ULONG         FileAttributes;
	ULONG         FileNameLength;
	ULONG         EaSize;
	CCHAR         ShortNameLength;
	WCHAR         ShortName[12];
	WCHAR         FileName[1];
};

struct FILE_ID_BOTH_DIR_INFORMATION
{
	ULONG         NextEntryOffset;
	ULONG         FileIndex;
	LARGE_INTEGER CreationTime;
	LARGE_INTEGER LastAccessTime;
	LARGE_INTEGER LastWriteTime;
	LARGE_INTEGER ChangeTime;
	LARGE_INTEGER EndOfFile;
	LARGE_INTEGER AllocationSize;
	ULONG         FileAttributes;
	ULONG         FileNameLength;
	ULONG         EaSize;
	CCHAR         ShortNameLength;
	WCHAR         ShortName[12];
	LARGE_INTEGER FileId;
	WCHAR         FileName[1];
};
// ----------------------------------------------------------------------------
#endif // _USENTDDK

// ----------------------------------------------------------------------------
//NTSTATUS APIENTRY NtClose(IN HANDLE handle);
//HOOKAPI(NTST HOOKFNC(NtClose)(IN HANDLE handle), NtClose, wfsnsp);
//NTSTATUS __stdcall hookNtClose(IN HANDLE handle);

//NTSTATUS APIENTRY NtQueryAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT FILE_BASIC_INFORMATION* fileInfo);
//HOOKAPI(NTST HOOKFNC(NtQueryAttributesFile)(IN POBJECT_ATTRIBUTES objAttrs, OUT FILE_BASIC_INFORMATION* fileInfo), NtQueryAttributesFile, wfsnsp);
//NTSTATUS __stdcall hookNtQueryAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT FILE_BASIC_INFORMATION* fileInfo);

//NTSTATUS APIENTRY NtQueryFullAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT PVOID fileAttrs);
//HOOKAPI(NTST HOOKFNC(NtQueryFullAttributesFile)(IN POBJECT_ATTRIBUTES objAttrs, OUT PVOID fileAttrs), NtQueryFullAttributesFile, wfsnsp);
//NTSTATUS __stdcall hookNtQueryFullAttributesFile(IN POBJECT_ATTRIBUTES objAttrs, OUT PVOID fileAttrs);

//NTSTATUS APIENTRY NtOpenFile(OUT PHANDLE fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG shareAccess, IN ULONG options);
//HOOKAPI(NTST HOOKFNC(NtOpenFile)(OUT PHANDLE fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG shareAccess, IN ULONG options), NtOpenFile, wfsnsp);
//NTSTATUS __stdcall hookNtOpenFile(OUT PHANDLE fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN ULONG shareAccess, IN ULONG options);

//NTSTATUS APIENTRY NtCreateFile(OUT PHANDLE  fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN PLARGE_INTEGER allocSize OPTIONAL, IN ULONG fileAttrs, IN ULONG shareAccess, IN ULONG disp, IN ULONG options, IN PVOID eaBuf OPTIONAL, IN ULONG eaLen);
//HOOKAPI(NTST HOOKFNC(NtCreateFile)(OUT PHANDLE  fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN PLARGE_INTEGER allocSize OPTIONAL, IN ULONG fileAttrs, IN ULONG shareAccess, IN ULONG disp, IN ULONG options, IN PVOID eaBuf OPTIONAL, IN ULONG eaLen), NtCreateFile, wfsnsp);
//NTSTATUS __stdcall hookNtCreateFile(OUT PHANDLE  fileHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs, OUT PIO_STATUS_BLOCK ioStatusBlock, IN PLARGE_INTEGER allocSize OPTIONAL, IN ULONG fileAttrs, IN ULONG shareAccess, IN ULONG disp, IN ULONG options, IN PVOID eaBuf OPTIONAL, IN ULONG eaLen);

//NTSTATUS APIENTRY NtDeleteFile(IN POBJECT_ATTRIBUTES objAttrs);
//HOOKAPI(NTST HOOKFNC(NtDeleteFile)(IN POBJECT_ATTRIBUTES objAttrs), NtDeleteFile, wfsnsp);
//NTSTATUS __stdcall hookNtDeleteFile(IN POBJECT_ATTRIBUTES objAttrs);

NTSTATUS APIENTRY NtQueryDirectoryFile(IN HANDLE fileHandle, IN HANDLE event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, OUT PVOID fileInfo, IN ULONG fileInfoLen, IN FILE_INFORMATION_CLASS fileInfoClass, IN BOOLEAN retSingleEntry, IN PUNICODE_STRING fileMask OPTIONAL, IN BOOLEAN restartScan);
HOOKAPI(NTST HOOKFNC(NtQueryDirectoryFile)(IN HANDLE fileHandle, IN HANDLE event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, OUT PVOID fileInfo, IN ULONG fileInfoLen, IN FILE_INFORMATION_CLASS fileInfoClass, IN BOOLEAN retSingleEntry, IN PUNICODE_STRING fileMask OPTIONAL, IN BOOLEAN restartScan), NtQueryDirectoryFile, wfsnsp);
NTSTATUS __stdcall hookNtQueryDirectoryFile(IN HANDLE fileHandle, IN HANDLE event OPTIONAL, IN PIO_APC_ROUTINE apcRoutine OPTIONAL, IN PVOID apcContext OPTIONAL, OUT PIO_STATUS_BLOCK ioStatusBlock, OUT PVOID fileInfo, IN ULONG fileInfoLen, IN FILE_INFORMATION_CLASS fileInfoClass, IN BOOLEAN retSingleEntry, IN PUNICODE_STRING fileMask OPTIONAL, IN BOOLEAN restartScan);

//NTSTATUS APIENTRY NtOpenDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);
//HOOKAPI(NTST HOOKFNC(NtOpenDirectoryObject)(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs), NtOpenDirectoryObject, wfsnsp);
//NTSTATUS __stdcall hookNtOpenDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);

//NTSTATUS APIENTRY NtCreateDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);
//HOOKAPI(NTST HOOKFNC(NtCreateDirectoryObject)(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs), NtCreateDirectoryObject, wfsnsp);
//NTSTATUS __stdcall hookNtCreateDirectoryObject(OUT PHANDLE dirHandle, IN ACCESS_MASK access, IN POBJECT_ATTRIBUTES objAttrs);

#endif // _USENTDLL

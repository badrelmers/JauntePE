// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
/*
 * Memory DLL loading code
 * Version 0.0.2
 *
 * Copyright (c) 2004-2005 by Joachim Bauch / mail@joachim-bauch.de
 * http://www.joachim-bauch.de
 *
 * The contents of this file are subject to the Mozilla Public License Version
 * 1.1 (the "License"); you may not use this file except in compliance with
 * the License. You may obtain a copy of the License at
 * http://www.mozilla.org/MPL/
 *
 * Software distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTY OF ANY KIND, either express or implied. See the License
 * for the specific language governing rights and limitations under the
 * License.
 *
 * The Original Code is MemoryModule.c
 *
 * The Initial Developer of the Original Code is Joachim Bauch.
 *
 * Portions created by Joachim Bauch are Copyright (C) 2004-2005
 * Joachim Bauch. All Rights Reserved.
 *
 */

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma warning(disable:4311 4312) // disable warnings about pointer <-> DWORD conversions

#include <windows.h>
#include <winnt.h>

#define CCHAR  const    char
#define UCHAR  unsigned char
#define USHORT unsigned short
#define CUCHAR const    UCHAR

#ifdef DEBUG_OUTPUT
#include <stdio.h>

#define     OUTPUTDEBUG(s) OutputDebugStringA(s)
static void OutputLastError(CCHAR* msg);
#else
#define OUTPUTDEBUG(s)
#define OutputLastError(s)
#endif

#include "MemoryModule.h"

// ----------------------------------------------------------------------------
#define GET_HEADER_DICTIONARY(module, idx)	&(module)->headers->OptionalHeader.DataDirectory[idx]
#define CALCULATE_ADDRESS(base, offset) (((DWORD)(base)) + (offset))

typedef struct
{
	PIMAGE_NT_HEADERS headers;
	UCHAR*            codeBase;
	HMODULE*          modules;
	int               numModules;
	int               initialized;
}
	MEMORYMODULE, *PMEMORYMODULE;

typedef BOOL (WINAPI* DllEntryProc)(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved);

static void CopySections(CUCHAR* data, PIMAGE_NT_HEADERS old_headers, PMEMORYMODULE module);
static void PerformBaseRelocation(PMEMORYMODULE module, DWORD delta);
static int  BuildImportTable(PMEMORYMODULE module);
static void FinalizeSections(PMEMORYMODULE module);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//HMEMORYMODULE LoadMemoryLibrary(const void* data)
HMEMORYMODULE LoadMemoryLibrary(HINSTANCE hModule, const void* data)
{
	PMEMORYMODULE     result;
	PIMAGE_DOS_HEADER dos_header;
	PIMAGE_NT_HEADERS old_header;
	UCHAR*            code;
	UCHAR*            headers;
	DWORD             locationDelta;
	DllEntryProc      DllEntry;
	BOOL              success;

	dos_header = (PIMAGE_DOS_HEADER)data;

	if( dos_header->e_magic != IMAGE_DOS_SIGNATURE )
	{
		OUTPUTDEBUG("MemoryModule::LoadMemoryLibrary: Not a valid executable file.\n");
		return NULL;
	}

	old_header = (PIMAGE_NT_HEADERS)&((CUCHAR*)(data))[dos_header->e_lfanew];

	if( old_header->Signature != IMAGE_NT_SIGNATURE )
	{
		OUTPUTDEBUG("MemoryModule::LoadMemoryLibrary: No PE header found.\n");
		return NULL;
	}

	// reserve memory for image of library

	code = (UCHAR*)VirtualAlloc((LPVOID)(old_header->OptionalHeader.ImageBase),
										 old_header->OptionalHeader.SizeOfImage,
										 MEM_RESERVE, PAGE_READWRITE);
    if( code == NULL )
	{
        // try to allocate memory at arbitrary position

        code = (UCHAR*)VirtualAlloc(NULL, old_header->OptionalHeader.SizeOfImage,
									MEM_RESERVE, PAGE_READWRITE);
	}

	if( code == NULL )
	{
		OutputLastError("MemoryModule::LoadMemoryLibrary: Can't reserve memory");
		return NULL;
	}

	result              = (PMEMORYMODULE)HeapAlloc(GetProcessHeap(), 0, sizeof(MEMORYMODULE));
	result->codeBase    = code;
	result->numModules  = 0;
	result->modules     = HeapAlloc(GetProcessHeap(), 0, 4);
	result->initialized = 0;

	// XXX: is it correct to commit the complete memory region at once?
    //      calling DllEntry raises an exception if we don't...

	VirtualAlloc(code, old_header->OptionalHeader.SizeOfImage, MEM_COMMIT, PAGE_READWRITE);

	// commit memory for headers

	headers = (UCHAR*)VirtualAlloc(code, old_header->OptionalHeader.SizeOfHeaders,
								   MEM_COMMIT, PAGE_READWRITE);
	
	// copy PE header to code

	CopyMemory(headers, dos_header, dos_header->e_lfanew + old_header->OptionalHeader.SizeOfHeaders);

	result->headers = (PIMAGE_NT_HEADERS)&((CUCHAR*)(headers))[dos_header->e_lfanew];

	// update position
	result->headers->OptionalHeader.ImageBase = (DWORD)code;

	// copy sections from DLL file block to new memory location
	CopySections(data, old_header, result);

	// adjust base address of imported data
	locationDelta = (DWORD)(code - old_header->OptionalHeader.ImageBase);

	if( locationDelta != 0 )
		PerformBaseRelocation(result, locationDelta);

	// load required dlls and adjust function table of imports

	if( !BuildImportTable(result) ) goto error;

	// mark memory pages depending on section headers and release
	// sections that are marked as "discardable"

	FinalizeSections(result);

	// get entry point of loaded library

	if( result->headers->OptionalHeader.AddressOfEntryPoint != 0 )
	{
		DllEntry = (DllEntryProc)CALCULATE_ADDRESS(code, result->headers->OptionalHeader.AddressOfEntryPoint);

		if( DllEntry == 0 )
		{
			OUTPUTDEBUG("MemoryModule::LoadMemoryLibrary: Library has no entry point.\n");
			goto error;
		}

		// notify library about attaching to process
//		success = (*DllEntry)((HINSTANCE)code, DLL_PROCESS_ATTACH, 0);
		success = (*DllEntry)(hModule, DLL_PROCESS_ATTACH, 0);

		if( !success )
		{
			OUTPUTDEBUG("MemoryModule::LoadMemoryLibrary: Can't attach library.\n");
			goto error;
		}

		result->initialized = 1;
	}

	return (HMEMORYMODULE)result;

error:
	// cleanup
//	FreeMemoryLibrary(result);
	FreeMemoryLibrary(hModule, result);
	return NULL;
}

// ----------------------------------------------------------------------------
FARPROC GetMemoryProcAddress(HMEMORYMODULE module, CCHAR* name)
{
	DWORD                   i;
	DWORD*                  nameRef;
	WORD*                   ordinal;
	PIMAGE_EXPORT_DIRECTORY exports;
	UCHAR*                  codeBase  = ((PMEMORYMODULE)module)->codeBase;
	PIMAGE_DATA_DIRECTORY   directory = GET_HEADER_DICTIONARY((PMEMORYMODULE)module, IMAGE_DIRECTORY_ENTRY_EXPORT);
	int                     idx       = -1;

	if( directory->Size == 0 ) return NULL; // no export table found

	exports = (PIMAGE_EXPORT_DIRECTORY)CALCULATE_ADDRESS(codeBase, directory->VirtualAddress);

	if( exports->NumberOfNames == 0 || exports->NumberOfFunctions == 0 )
		return NULL; // DLL doesn't export anything

	// search function name in list of exported names

	nameRef = (DWORD*)CALCULATE_ADDRESS(codeBase, exports->AddressOfNames);
	ordinal = (WORD *)CALCULATE_ADDRESS(codeBase, exports->AddressOfNameOrdinals);

	for( i = 0; i < exports->NumberOfNames; i++, nameRef++, ordinal++ )
	{
		if( lstrcmpiA(name, (CCHAR*)CALCULATE_ADDRESS(codeBase, *nameRef)) == 0 )
		{
			idx = *ordinal;
			break;
		}
	}

	if( idx == -1 ) return NULL; // exported symbol not found

	if( (DWORD)idx > exports->NumberOfFunctions )
		return NULL; // name <-> ordinal number don't match

	// AddressOfFunctions contains the RVAs to the "real" functions

	return (FARPROC)CALCULATE_ADDRESS(codeBase, *(DWORD*)CALCULATE_ADDRESS(codeBase, exports->AddressOfFunctions + (idx*4)));
}

// ----------------------------------------------------------------------------
//void FreeMemoryLibrary(HMEMORYMODULE mod)
void FreeMemoryLibrary(HINSTANCE hModule, HMEMORYMODULE mod)
{
	if( mod )
	{
		int           i;
		PMEMORYMODULE module = (PMEMORYMODULE)mod;

		if( module->initialized )
		{
			// notify library about detaching from process
			DllEntryProc DllEntry = (DllEntryProc)CALCULATE_ADDRESS(module->codeBase, module->headers->OptionalHeader.AddressOfEntryPoint);
//			(*DllEntry)((HINSTANCE)module->codeBase, DLL_PROCESS_DETACH, 0);
			(*DllEntry)(hModule, DLL_PROCESS_DETACH, 0);
			module->initialized = 0;
		}

		if( module->modules != NULL )
		{
			// free previously opened libraries
			for( i = 0; i < module->numModules; i++ )
			{
				if( module->modules[i] != INVALID_HANDLE_VALUE )
					FreeLibrary(module->modules[i]);
			}

			HeapFree(GetProcessHeap(), 0, module->modules);
		}

		if( module->codeBase != NULL )
		{
			// release memory of library
			VirtualFree(module->codeBase, 0, MEM_RELEASE);
		}

		HeapFree(GetProcessHeap(), 0, mod);
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static void CopySections(CUCHAR* data, PIMAGE_NT_HEADERS old_headers, PMEMORYMODULE module)
{
	int                   i;
	int                   size;
	UCHAR*                dest;
	UCHAR*                codeBase = module->codeBase;
	PIMAGE_SECTION_HEADER section  = IMAGE_FIRST_SECTION(module->headers);

	for( i = 0; i < module->headers->FileHeader.NumberOfSections; i++, section++ )
	{
		if( section->SizeOfRawData == 0 )
		{
			// section doesn't contain data in the dll itself, but may define
			// uninitialized data

			size = old_headers->OptionalHeader.SectionAlignment;

			if( size > 0 )
			{
				dest = (UCHAR*)VirtualAlloc((UCHAR*)CALCULATE_ADDRESS(codeBase, section->VirtualAddress),
											size, MEM_COMMIT, PAGE_READWRITE);

				section->Misc.PhysicalAddress = (DWORD)dest;
				ZeroMemory(dest, size);
			}

			// section is empty
			continue;
		}

		// commit memory block and copy data from dll
		dest = (UCHAR*)VirtualAlloc((UCHAR*)CALCULATE_ADDRESS(codeBase, section->VirtualAddress),
									section->SizeOfRawData, MEM_COMMIT, PAGE_READWRITE);

		memcpy(dest, (UCHAR*)CALCULATE_ADDRESS(data, section->PointerToRawData), section->SizeOfRawData);
		section->Misc.PhysicalAddress = (DWORD)dest;
	}
}

// Protection flags for memory pages (Executable, Readable, Writeable)

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static int ProtectionFlags[2][2][2] =
{
	{
		// not executable
		{ PAGE_NOACCESS, PAGE_WRITECOPY },
		{ PAGE_READONLY, PAGE_READWRITE },
	},
	{
		// executable
		{ PAGE_EXECUTE,      PAGE_EXECUTE_WRITECOPY },
		{ PAGE_EXECUTE_READ, PAGE_EXECUTE_READWRITE },
	},
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static void FinalizeSections(PMEMORYMODULE module)
{
	int                   i;
	PIMAGE_SECTION_HEADER section = IMAGE_FIRST_SECTION(module->headers);
	
	// loop through all sections and change access flags

	for( i = 0; i < module->headers->FileHeader.NumberOfSections; i++, section++ )
	{
		DWORD protect, oldProtect, size;
		int   executable = (section->Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0;
		int   readable   = (section->Characteristics & IMAGE_SCN_MEM_READ)    != 0;
		int   writeable  = (section->Characteristics & IMAGE_SCN_MEM_WRITE)   != 0;

		if( section->Characteristics & IMAGE_SCN_MEM_DISCARDABLE )
		{
			// section is not needed any more and can safely be freed
			VirtualFree((LPVOID)section->Misc.PhysicalAddress, section->SizeOfRawData, MEM_DECOMMIT);
			continue;
		}

		// determine protection flags based on characteristics

		protect = ProtectionFlags[executable][readable][writeable];

		if( section->Characteristics & IMAGE_SCN_MEM_NOT_CACHED )
			protect |= PAGE_NOCACHE;

		// determine size of region
		size = section->SizeOfRawData;

		if( size == 0 )
		{
			if( section->Characteristics & IMAGE_SCN_CNT_INITIALIZED_DATA )
				size = module->headers->OptionalHeader.SizeOfInitializedData;
			else
				if( section->Characteristics & IMAGE_SCN_CNT_UNINITIALIZED_DATA )
					size = module->headers->OptionalHeader.SizeOfUninitializedData;
		}

		if( size > 0 )
		{
			// change memory access flags

			if( VirtualProtect((LPVOID)section->Misc.PhysicalAddress, section->SizeOfRawData, protect, &oldProtect) == 0 )
			{
				OutputLastError("MemoryModule::FinalizeSections: Error protecting memory page")
			}
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static void PerformBaseRelocation(PMEMORYMODULE module, DWORD delta)
{
	DWORD  i;
	UCHAR* codeBase = module->codeBase;

	PIMAGE_DATA_DIRECTORY directory = GET_HEADER_DICTIONARY(module, IMAGE_DIRECTORY_ENTRY_BASERELOC);

	if( directory->Size > 0 )
	{
		PIMAGE_BASE_RELOCATION relocation = (PIMAGE_BASE_RELOCATION)CALCULATE_ADDRESS(codeBase, directory->VirtualAddress);

		for( ; relocation->VirtualAddress > 0; )
		{
			UCHAR*  dest    = (UCHAR*)CALCULATE_ADDRESS(codeBase, relocation->VirtualAddress);
			USHORT* relInfo = (USHORT*)((UCHAR*)relocation + IMAGE_SIZEOF_BASE_RELOCATION);

			for( i = 0; i < ((relocation->SizeOfBlock-IMAGE_SIZEOF_BASE_RELOCATION)/2); i++, relInfo++ )
			{
				DWORD* patchAddrHL;
				int    type, offset;

				type   = *relInfo >> 12;    // the upper 4 bits define the type of relocation
				offset = *relInfo &  0xfff; // the lower 12 bits define the offset
				
				switch( type )
				{
				case IMAGE_REL_BASED_ABSOLUTE: // skip relocation
					break;

				case IMAGE_REL_BASED_HIGHLOW:  // change complete 32 bit address
					patchAddrHL   = (DWORD*)CALCULATE_ADDRESS(dest, offset);
					*patchAddrHL += delta;
					break;

				default:
					//printf("Unknown relocation: %d\n", type);
					break;
				}
			}

			// advance to next relocation block
			relocation = (PIMAGE_BASE_RELOCATION)CALCULATE_ADDRESS(relocation, relocation->SizeOfBlock);
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static int BuildImportTable(PMEMORYMODULE module)
{
	int    result   = 1;
	UCHAR* codeBase = module->codeBase;

	PIMAGE_DATA_DIRECTORY directory = GET_HEADER_DICTIONARY(module, IMAGE_DIRECTORY_ENTRY_IMPORT);

	if( directory->Size > 0 )
	{
		PIMAGE_IMPORT_DESCRIPTOR importDesc = (PIMAGE_IMPORT_DESCRIPTOR)CALCULATE_ADDRESS(codeBase, directory->VirtualAddress);

		for( ; !IsBadReadPtr(importDesc, sizeof(IMAGE_IMPORT_DESCRIPTOR)) && importDesc->Name; importDesc++ )
		{
			DWORD*  thunkRef;
			DWORD*  funcRef;
			HANDLE  hHeap  = GetProcessHeap();
			HMODULE handle = LoadLibrary((LPCSTR)CALCULATE_ADDRESS(codeBase, importDesc->Name));

			if( handle == INVALID_HANDLE_VALUE )
			{
				OutputLastError("MemoryModule::BuildImportTable: Can't load library");
				result = 0;
				break;
			}

			module->modules = (HMODULE*)HeapReAlloc(hHeap, 0, module->modules, (module->numModules+1)*(sizeof(HMODULE)));

			if( module->modules == NULL )
			{
				result = 0;
				break;
			}

			module->modules[module->numModules++] = handle;

			if( importDesc->OriginalFirstThunk )
			{
				thunkRef = (DWORD*)CALCULATE_ADDRESS(codeBase, importDesc->OriginalFirstThunk);
				funcRef  = (DWORD*)CALCULATE_ADDRESS(codeBase, importDesc->FirstThunk);
			}
			else
			{
				// no hint table
				thunkRef = (DWORD*)CALCULATE_ADDRESS(codeBase, importDesc->FirstThunk);
				funcRef  = (DWORD*)CALCULATE_ADDRESS(codeBase, importDesc->FirstThunk);
			}

			for( ; *thunkRef; thunkRef++, funcRef++ )
			{
				if( IMAGE_SNAP_BY_ORDINAL(*thunkRef) )
					*funcRef = (DWORD)GetProcAddress(handle, (LPCSTR)IMAGE_ORDINAL(*thunkRef));
				else
				{
					PIMAGE_IMPORT_BY_NAME thunkData = (PIMAGE_IMPORT_BY_NAME)CALCULATE_ADDRESS(codeBase, *thunkRef);
					*funcRef = (DWORD)GetProcAddress(handle, (LPCSTR)&thunkData->Name);
				}

				if( *funcRef == 0 )
				{
					result = 0;
					break;
				}
			}

			if( !result )
				break;
		}
	}

	return result;
}

#ifdef DEBUG_OUTPUT
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
static void OutputLastError(CCHAR* msg)
{
	LPVOID tmp;
	char*  tmpmsg;

	FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&tmp, 0, NULL);

	tmpmsg = (char*)LocalAlloc(LPTR, lstrlen(msg) + lstrlen(tmp) + 3);
	wsprintfA(tmpmsg, "%s: %s", msg, tmp);

	OutputDebugStringA(tmpmsg);

	LocalFree(tmpmsg);
	LocalFree(tmp);
}
#endif

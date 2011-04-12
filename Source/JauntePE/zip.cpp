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
#include "zip.h"
#include "unzip.h"
#include "structs.h"
#include "string.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#pragma comment(lib, "unzip32")

//#ifdef _DELAYLOAD
#if _MSC_VER == 1200
	#pragma comment(lib,    "delayimp")
	#pragma comment(linker, "/DELAYLOAD:unzip32.dll")
#endif
//#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
extern "C" int WINAPI Wiz_SingleEntryUnzip(int ifnc, char** ifnv, int xfnc, char** xfnv, LPDCL pDCL, LPUSERFUNCTIONS pUserFuncs);
extern "C" int WINAPI Wiz_Validate(LPCSTR archive, int AllCodes);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool zip::IsValid(LPCTSTR zip)
{
#ifdef _UNICODE
	astring tz =  string::WCharToChar(zip);
	int     rc =  Wiz_Validate(tz.c_str(), FALSE);
#else
	int     rc =  Wiz_Validate(zip, FALSE);
#endif
	return  rc == 1;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool zip::UnZipToDirectory(LPCTSTR zip, LPCTSTR dir, bool expDir, int numInFiles, LPCSTR* inFiles, int numExFiles, LPCSTR* exFiles)
{
	DCL           dcl;
	USERFUNCTIONS ufs;
#ifdef _UNICODE
	astring       tz      = string::WCharToChar(zip);
	astring       td      = string::WCharToChar(dir);
	LPSTR         Zip     = (LPSTR) tz.c_str();
	LPSTR         Dir     = (LPSTR) td.c_str();
#else
	LPSTR         Zip     = (LPSTR) zip;
	LPSTR         Dir     = (LPSTR) dir;
#endif
	char**        InFiles = (char**)inFiles;
	char**        ExFiles = (char**)exFiles;

//	_tcscpy(Zip, zip);
//	_tcscpy(Dir, dir);

	ZeroMemory(&dcl, sizeof(dcl));
	ZeroMemory(&ufs, sizeof(ufs));

	dcl.ExtractOnlyNewer  = 0;   // extract all, not just newer
	dcl.SpaceToUnderscore = 0;   // don't convert spaces in filenames to underscores
	dcl.PromptToOverwrite = 0;   // don't prompt on overwrite
	dcl.fQuiet            = 2;   // no messages output
	dcl.ncflag            = 0;   // don't write to stdout
	dcl.ntflag            = 0;   // extracting, not testing
	dcl.nvflag            = 0;   // no verbose comments
	dcl.nfflag            = 0;   // full extract, not just a freshening
	dcl.nzflag            = 0;   // no zip file comments
	dcl.ndflag            = expDir ? 1 : 0; // 0 == do not recreate directory structure
	dcl.noflag            = 1;   // overwrite all files
	dcl.naflag            = 0;   // convert CR to CRLF
	dcl.nZIflag           = 0;   // no zip info
	dcl.C_flag            = 1;   // case-insensitive filename-against-wildcards testing
	dcl.fPrivilege        = 0;   // don't restore ACLs/privileges
	dcl.lpszZipFN         = Zip; //
	dcl.lpszExtractDir    = Dir; //

	ufs.password               = Password;
	ufs.print                  = DisplayBuf;
	ufs.sound                  = NULL;
	ufs.replace                = GetReplaceDlgRetVal;
	ufs.SendApplicationMessage = ReceiveDllMessage;
	ufs.ServCallBk             = ServiceCB;

	int    rc =  Wiz_SingleEntryUnzip(numInFiles, InFiles, numExFiles, ExFiles, &dcl, &ufs);
	return rc == 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int  WINAPI zip::DisplayBuf(LPSTR buf, unsigned long size)
{
	return (unsigned int)size;
}

// ----------------------------------------------------------------------------
int  WINAPI zip::GetReplaceDlgRetVal(LPSTR filename)
{
	return 1;
}
// ----------------------------------------------------------------------------
int  WINAPI zip::Password(LPSTR p, int n, LPCSTR m, LPCSTR name)
{
	return 1;
}

// ----------------------------------------------------------------------------
void WINAPI zip::ReceiveDllMessage(unsigned long ucsize, unsigned long csiz, unsigned cfactor,
								   unsigned mo, unsigned dy, unsigned yr, unsigned hh, unsigned mm,
								   char c, LPSTR filename, LPSTR methbuf, unsigned long crc, char fCrypt)
{
	int i = 1;
}

// ----------------------------------------------------------------------------
int WINAPI zip::ServiceCB(LPCSTR filename, unsigned long osiz)
{
	return 0;
}

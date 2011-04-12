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
#include "Framework.h"
#include "TxtFile.h"
#include "System.h"
#include <stdio.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
TxtFile::TxtFile()
{
	Init();
}

// ----------------------------------------------------------------------------
TxtFile::TxtFile(LPCTSTR path)
{
	Init(path);
}

// ----------------------------------------------------------------------------
void TxtFile::Init()
{
	ansi    = false;
	utf8    = false;
	unicode = false;
	size    = 0;
}

// ----------------------------------------------------------------------------
void TxtFile::Init(LPCTSTR path)
{
	Init();
	file = path;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool TxtFile::Load(LPCTSTR path, bool init)
{
	if( init ) Init();

	file = path;
	return Load();
}

// ----------------------------------------------------------------------------
bool TxtFile::Load()
{
	bool    ok = false;
	FILE*   f  = NULL;
	long    m;

	lines.clear();

	if( !(ok = GetType()) )                       return ok;
	if( !(f  = _tfopen(file.c_str(), _T("rb"))) ) return false;
	if(   fseek(f, 0, SEEK_END) )                 return false;
	if(  (m  = ftell(f)) == -1 )                  return false;

	fseek(f, 0, SEEK_SET);

	m        += 4;             // some dummy space in case the file is empty
	BYTE*   b = new BYTE[m];
	long    bn;
	tstring s;

	if( utf8 || unicode )
	{
		WCHAR*       d = (WCHAR*)b;
		const size_t l = m/sizeof(WCHAR);

		fread(d, 1, utf8 ? 4 : 2, f);

		while( fgetws(d, l, f) )
		{
			s     = _T("");
			bn    = wcslen(d);
			size += bn;

			while(  bn )
			{
				if( d[bn-1] > L' ' ) break;
				bn--;
			}

			d[bn] = L'\0';

			#ifdef _UNICODE
			s     = wstring(d);
			#else
			s     = WCharToChar(d);
			#endif

			lines.push_back(s);
		}
	}
	else
	{
		CHAR*        d = (CHAR*)b;
		const size_t l = m/sizeof(CHAR);

		while( fgets(d, l, f) )
		{
			s     = _T("");
			bn    = strlen(d);
			size += bn;

			while(  bn )
			{
				if( d[bn-1] > ' ' ) break;
				bn--;
			}

			d[bn] = '\0';

			#ifdef _UNICODE
			s     = CharToWChar(d);
			#else
			s     = astring(d);
			#endif

			lines.push_back(s);
		}
	}

	delete [] b;
	fclose(f);

	return ok;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool TxtFile::Unload(LPCTSTR path)
{
	file = path;
	return Unload();
}

// ----------------------------------------------------------------------------
bool TxtFile::Unload()
{
	bool  ok = false;
	FILE* f  = NULL;

	if( !(ok = PutType()) ) return ok;
	if(  (f  = _tfopen(file.c_str(), _T("ab"))) == NULL ) return false;

	for( tstringIt lIt = lines.begin(); lIt != lines.end(); ++lIt )
	{
		tstring line = *lIt + _T("\r\n");

		if( utf8 || unicode )
		{
			#ifdef _UNICODE
			fputws ( line.c_str(), f);
			#else
			wstring wline = CharToWChar(line.c_str());
			fputws (wline.c_str(), f);
			#endif
		}
		else
		{
			#ifdef _UNICODE
			astring sline = WCharToChar(line.c_str());
			fputs  (sline.c_str(), f);
			#else
			fputs  ( line.c_str(), f);
			#endif
		}
	}

	fclose(f);

	return ok;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool TxtFile::GetType()
{
	BYTE  b[8];
	bool  ok = false;
	FILE* f  = NULL;
	int   nr;

	if( f = _tfopen(file.c_str(), _T("rb")) )
	{
		if( nr = fread(b, 1, sizeof(b), f) )
		{
			utf8    =  nr >= 4 && b[0] == 0xff && b[1] == 0xfe && b[2] == 0x09 && b[3] == 0x00;
			unicode =  nr >= 2 && b[0] == 0xff && b[1] == 0xfe;
			ansi    = !utf8 && !unicode;
			ok      =  true;
		}

		fclose(f);
	}

	return ok;
}

// ----------------------------------------------------------------------------
bool TxtFile::PutType()
{
	BYTE   b[8];
	bool   ok = false;
	FILE*  f  = NULL;
	size_t nr;

	if( f = _tfopen(file.c_str(), _T("wb")) )
	{
		if( utf8 || unicode )
		{
			nr   = 2;
			b[0] = 0xff;
			b[1] = 0xfe;

			if( utf8 )
			{
				nr   = 4;
				b[2] = 0x09;
				b[3] = 0x00;
			}

			ok = fwrite(b, 1, nr, f) == nr;
		}
		else
			ok = true;

		fclose(f);
	}

	return ok;
}

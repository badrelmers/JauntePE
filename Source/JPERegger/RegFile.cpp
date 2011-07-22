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
#include "RegFile.h"
//#include "System.h"
#include <stdio.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void RegFile::OpenFile(LPCTSTR file)
{
	if( file && *file && GetFileAttributes(file) != 0xFFFFFFFF )
	{
		Load(file);

		regType = 0;

		if( lines.size() )
		{
			if( lines[0] == _T("REGEDIT4") )
				regType  =   4;
			if( lines[0] == _T("Windows Registry Editor Version 5.00") )
				regType  =   5;
		}
	}
}

// ----------------------------------------------------------------------------
void RegFile::SaveFile(LPCTSTR file)
{
	if( file && *file )
		Unload(file);
}

// ----------------------------------------------------------------------------
void RegFile::CombineLines()
{
	tstring    line = _T("");
	ctstringIt bit  =  lines.begin(), eit = lines.end(), it;
	size_t     bpos, size;
	tstrings   nlines;
	tstring    sbuf;

	for( it = bit; it != eit; ++it )
	{
		sbuf = *it;

		if( (bpos = sbuf.find_first_not_of(_T(' '))) != tstring::npos )
			sbuf  = sbuf.substr(bpos);

		size = sbuf.size();

		if( size && sbuf[size-1] == _T('\\') )
		{
			line += sbuf.substr(0, size-2) + _T(",");
		}
		else
		{
			nlines.push_back(line+sbuf);
			line  = _T("");
		}
	}

	if( line.size() )
		nlines.push_back(line);

	lines = nlines;
}

// ----------------------------------------------------------------------------
void RegFile::ContinueLines()
{
	tstring    line = _T("");
	ctstringIt bit  =  lines.begin(), eit = lines.end(), it;
	tstrings   nlines;
	tstring    sbuf;
	bool       onel;
	size_t     bpos;

	for( it = bit; it != eit; ++it )
	{
		sbuf = *it;
		onel = true;
		bpos = sbuf.find_last_of(_T(','));

		while( bpos != tstring::npos && bpos > 80 )
		{
			onel = false;
			line = sbuf.substr(0, bpos);
			sbuf = sbuf.substr(bpos);
			bpos = sbuf.find_last_of(_T(','));

			nlines.push_back(line);
		}

		if( onel || sbuf.size() )
			nlines.push_back(sbuf);
	}

	lines = nlines;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
/*
#define REG_NONE                       ( 0) // No value type
#define REG_SZ                         ( 1) // Unicode nul terminated string
#define REG_EXPAND_SZ                  ( 2) // Unicode nul terminated string
                                            // (with environment variable references)
#define REG_BINARY                     ( 3) // Free form binary
#define REG_DWORD                      ( 4) // 32-bit number
#define REG_DWORD_LITTLE_ENDIAN        ( 4) // 32-bit number (same as REG_DWORD)
#define REG_DWORD_BIG_ENDIAN           ( 5) // 32-bit number
#define REG_LINK                       ( 6) // Symbolic Link (unicode)
#define REG_MULTI_SZ                   ( 7) // Multiple Unicode strings
#define REG_RESOURCE_LIST              ( 8) // Resource list in the resource map
#define REG_FULL_RESOURCE_DESCRIPTOR   ( 9) // Resource list in the hardware description
#define REG_RESOURCE_REQUIREMENTS_LIST (10) //
#define REG_QWORD                      (11) // 64-bit number
#define REG_QWORD_LITTLE_ENDIAN        (11) // 64-bit number (same as REG_QWORD)
*/
#define REG_DWORDBE                    REG_DWORD_BIG_ENDIAN
#define REG_QWORDNF                    (94)
#define REG_NONE10                     (95)
#define REG_BINARY10                   (96)
#define REG_DWORD10                    (97)
#define REG_DWORDBE10                  (98)
#define REG_QWORD10                    (99)

// ----------------------------------------------------------------------------
void RegFile::ConvertLines(bool toString, bool onlyJPE)
{
	int        rt[] = {  REG_NONE10,     REG_SZ,         REG_EXPAND_SZ,     REG_BINARY,     REG_BINARY10,     REG_DWORD,      REG_DWORD10,     REG_DWORDBE,    REG_DWORDBE10,   REG_MULTI_SZ,     REG_QWORD,       REG_QWORDNF,    REG_QWORD10    };
	bool       ok[] = {  !onlyJPE,       true,           !onlyJPE,          true,           !onlyJPE,         true,           !onlyJPE,        !onlyJPE,       !onlyJPE,        !onlyJPE,         true,            !onlyJPE,       !onlyJPE       };
	tstring    hs[] = { _T("=hex(0):"), _T("=hex(1):"), _T("=hex(2):"),    _T("=hex(3):"), _T("=hex:"),      _T("=hex(4):"), _T("=dword:"),   _T("=hex(5):"), _T("=dwdbe:"),   _T("=hex(7):"),   _T("=hex(11):"), _T("=hex(b):"), _T("=qword:")   };
//	tstring    ss[] = { _T("=none10:"), _T("=\""),      _T("=expandz:\""), _T("=hex:"),    _T("=binary10:"), _T("=dword:"),  _T("=dword10:"), _T("=dwdbe:"),  _T("=dwdbe10:"), _T("=multiz:\""), _T("=hex(b):"),  _T("=qword:"),  _T("=qword10:") };
	tstring    ss[] = { _T("=none:"),   _T("=\""),      _T("=expandz:\""), _T("=hex:"),    _T("=binary:"),   _T("=dword:"),  _T("=dword10:"), _T("=dwdbe:"),  _T("=dwdbe10:"), _T("=multiz:\""), _T("=hex(b):"),  _T("=qword:"),  _T("=quad:")    };
	ctstringIt bit  =    lines.begin(), eit = lines.end(), it;
	tstring    s1, s2, s3, s4;
	LPCTSTR    cs;
	size_t      p;

	for( size_t s = 0; s < SIZEOF(rt); s++ )
	{
		if( !ok[s] ) continue;

		for( it = bit; it != eit; ++it )
		{
			s1 = toString ? hs[s] : ss[s];

			if( (p = it->find(s1)) != tstring::npos )
			{
				s2 = toString ? ss[s] : hs[s];
				s3 = it->c_str() + p  + s1.size();
				cs = s3.c_str();

				switch( rt[s] )
				{
				case REG_NONE10:    s4 = s3; break;
				case REG_SZ:        s4 = toString ? HexToString(cs) : StringToHex(cs); break;
				case REG_EXPAND_SZ: s4 = toString ? HexToString(cs) : StringToHex(cs); break;
				case REG_BINARY:    s4 = s3; break;
				case REG_BINARY10:  s4 = s3; break;
				case REG_DWORD:     s4 = toString ? HexToDword (cs) : DwordToHex (cs); break;
				case REG_DWORD10:   s4 = toString ? DwdToDwd10 (cs) : Dwd10ToDwd (cs); break;
				case REG_DWORDBE:   s4 = toString ? HexToDwdBE (cs) : DwdBEToHex (cs); break;
				case REG_DWORDBE10: s4 = s3; break;
				case REG_MULTI_SZ:  s4 = toString ? HexToMultiz(cs) : MultizToHex(cs); break;
				case REG_QWORD:     s4 = s3; break;
				case REG_QWORDNF:   s4 = toString ? HexToQword (cs) : QwordToHex (cs); break;
				case REG_QWORD10:   s4 = s3; break;
				default:            s4 = s3; break;
				}

				*it = it->substr(0, p) + s2 + s4;
			}
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring RegFile::HexToString(LPCTSTR str)
{
	tstring string;
	LPCTSTR eos = regType == 4 ? _T("00") : _T("00,00");
	int     inc = regType == 4 ?  3       :  6;

	if( _tcscmp(str, eos) != 0 )
	{
		while( *str && *str != _T('0') )
		{
			string += HexToChar(str);
			str    += inc;
		}
	}

	string += _T("\"");

	return string;
}

// ----------------------------------------------------------------------------
tstring RegFile::StringToHex(LPCTSTR str)
{
	tstring string;
	tstring substr = str;

	for( size_t c = 0; c < substr.size()-1; c++ )
	{
		string += CharToHex(substr.c_str()+c);
		string += _T(",00,");
	}

	string += _T("00,00");

	return string;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring RegFile::HexToDword(LPCTSTR str)
{
	DWORD dword    = 0;
	TCHAR string[] =
	{
		str[ 9], str[10],
		str[ 6], str[ 7],
		str[ 3], str[ 4],
		str[ 0], str[ 1],
		_T('\0')
	};

	_stscanf  (string, _T("%x"), &dword);
	_sntprintf(string, SIZEOF(string), _T("%8.8x"), dword);
	return     string;
}

// ----------------------------------------------------------------------------
tstring RegFile::DwordToHex(LPCTSTR str)
{
	tstring string =
		CharToHex(str+ 6) + _T(",") +
		CharToHex(str+ 4) + _T(",") +
		CharToHex(str+ 2) + _T(",") +
		CharToHex(str+ 0);
	return  string;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring RegFile::HexToDwdBE(LPCTSTR str)
{
	DWORD dword    = 0;
	TCHAR string[] =
	{
		str[ 0], str[ 1],
		str[ 3], str[ 4],
		str[ 6], str[ 7],
		str[ 9], str[10],
		_T('\0')
	};

	_stscanf  (string, _T("%x"), &dword);
	_sntprintf(string, SIZEOF(string), _T("%8.8x"), dword);
	return     string;
}

// ----------------------------------------------------------------------------
tstring RegFile::DwdBEToHex(LPCTSTR str)
{
	tstring string =
		CharToHex(str+ 0) + _T(",") +
		CharToHex(str+ 2) + _T(",") +
		CharToHex(str+ 4) + _T(",") +
		CharToHex(str+ 6);
	return  string;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring RegFile::DwdToDwd10(LPCTSTR str)
{
	DWORD      dword;
	TCHAR      string[16];
	_stscanf  (str,    _T("%x"), &dword);
	_sntprintf(string, SIZEOF(string), _T("%lu"), dword);
	return     string;
}

// ----------------------------------------------------------------------------
tstring RegFile::Dwd10ToDwd(LPCTSTR str)
{
	DWORD      dword;
	TCHAR      string[16];
	_stscanf  (str,    _T("%lu"), &dword);
	_sntprintf(string, SIZEOF(string), _T("%8.8x"), dword);
	return     string;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring RegFile::HexToMultiz(LPCTSTR str)
{
	tstring string;
	LPCTSTR eos = regType == 4 ? _T("00,00") : _T("00,00,00,00");
	int     inc = regType == 4 ?  3       :  6;

	if( _tcscmp(str, eos) != 0 )
	{
		while( true )
		{
			while( *str && *str != _T('0') )
			{
				string += HexToChar(str);
				str    += inc;
			}

			if( _tcscmp(str, eos) == 0 )
				break;

			string += _T("\",\"");
			str    += inc;
		}
	}

	string += _T("\"");

	return string;
}

// ----------------------------------------------------------------------------
tstring RegFile::MultizToHex(LPCTSTR str)
{
	tstring string;
	tstring substr = str;

	for( size_t c = 0; c < substr.size()-1; c++ )
	{
		string += CharToHex(substr.c_str()+c);
		string += _T(",00,");
	}

	string += _T("00,00");

	return string;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring RegFile::HexToQword(LPCTSTR str)
{
	QWORD qword    = 0;
	TCHAR string[] =
	{
		str[21], str[22],
		str[18], str[19],
		str[15], str[16],
		str[12], str[13],

		str[ 9], str[10],
		str[ 6], str[ 7],
		str[ 3], str[ 4],
		str[ 0], str[ 1],
		_T('\0')
	};

	_stscanf  (string, _T("%I64x"), &qword);
	_sntprintf(string, SIZEOF(string), _T("%16.16I64x"), qword);
	return     string;
}

// ----------------------------------------------------------------------------
tstring RegFile::QwordToHex(LPCTSTR str)
{
	tstring string =
		CharToHex(str+14) + _T(",") +
		CharToHex(str+12) + _T(",") +
		CharToHex(str+10) + _T(",") +
		CharToHex(str+ 8) + _T(",") +

		CharToHex(str+ 6) + _T(",") +
		CharToHex(str+ 4) + _T(",") +
		CharToHex(str+ 2) + _T(",") +
		CharToHex(str+ 0);
	return  string;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
tstring RegFile::HexToChar(LPCTSTR chr)
{
	TCHAR ret[] = _T("?");
	TCHAR alf1  = chr[0] >= _T('A') && chr[0] <= _T('Z') ? _T('A') : _T('a');
	TCHAR alf2  = chr[1] >= _T('A') && chr[1] <= _T('Z') ? _T('A') : _T('a');
	BYTE  n1    = chr[0] <  alf1 ? chr[0] - _T('0') : chr[0] - alf1 + 10;
	BYTE  n2    = chr[1] <  alf2 ? chr[1] - _T('0') : chr[1] - alf2 + 10;
	ret[0]      = (n1 << 4) + n2;
	return ret;
}

// ----------------------------------------------------------------------------
tstring RegFile::CharToHex(LPCTSTR chr)
{
	TCHAR ret[] = _T("00");
	ret[0]      = *chr >> 4; if( ret[0] < 10 ) ret[0] += _T('0'); else ret[0] += _T('a') - 10;
	ret[1]      = *chr & 15; if( ret[1] < 10 ) ret[1] += _T('0'); else ret[1] += _T('a') - 10;
	return ret;
}

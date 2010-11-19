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

// Code for ?

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#include "crypt.h"
#include "rsa_rc4.c"
#include "rijndael.c"

void alfCrypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen);
void xorCrypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void CryptBuf(void* buf, int buflen, int filpos, const void* pwd, int pwdlen, int type, bool encrypt)
{
	if( encrypt )
	{
		switch( type )
		{
		case 1: xorCrypt  (buf, buflen, filpos, pwd, pwdlen); break;
		case 2: rc4Crypt  (buf, buflen, filpos, pwd, pwdlen); break;
		case 3: reaEncrypt(buf, buflen, filpos, pwd, pwdlen); break;
		}
	}
	else
	{
		switch( type )
		{
		case 1: xorCrypt  (buf, buflen, filpos, pwd, pwdlen); break;
		case 2: rc4Crypt  (buf, buflen, filpos, pwd, pwdlen); break;
		case 3: reaDecrypt(buf, buflen, filpos, pwd, pwdlen); break;
		}
	}
}

// ----------------------------------------------------------------------------
void CryptDir(void* buf, int buflen, int filpos, const void* pwd, int pwdlen, bool encrypt)
{
	if( encrypt )
	{
		alfCrypt(buf, buflen, filpos, pwd, pwdlen);
	}
	else
	{
		alfCrypt(buf, buflen, filpos, pwd, pwdlen);
	}
}
/*
// ----------------------------------------------------------------------------
astring CryptHex(LPSTR str, const void* pwd, int pwdlen, int type, bool encrypt)
{
	astring string;
	char    s[] = "00";
	int     len = (strlen(str)+1)*sizeof(char);
	char*   chr = (char*) str;

	CryptBuf(chr, len, 0, pwd, pwdlen, type, encrypt);

	for( int b = 0; b < len; b++ )
	{
		BtoHA(chr[b], s);
		string += s;
	}

	return string;
}

// ----------------------------------------------------------------------------
wstring CryptHex(LPWSTR str, const void* pwd, int pwdlen, int type, bool encrypt)
{
	wstring string;
	WCHAR   s[] = L"00";
	int     len = (wcslen(str)+1)*sizeof(WCHAR);
	char*   chr = (char*) str;

	CryptBuf(chr, len, 0, pwd, pwdlen, type, encrypt);

	for( int b = 0; b < len; b++ )
		string += BtoHW(chr[b], s);

	return string;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
char alfenc[] =
{
	'`', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-',
	'~', '!', '@', '#', '$', '%',                '(', ')', '_',
	'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p',
	'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}',
	'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'',
	'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L',
	'z', 'x', 'c', 'v', 'b', 'n', 'm',
	'Z', 'X', 'C', 'V', 'B', 'N', 'M'
};

// ----------------------------------------------------------------------------
void alfCrypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen)
{
	if( !buf || buflen < 1 || !pwd || pwdlen < 1 ) return;

	int            o =  filpos % pwdlen;
	unsigned char* b = (unsigned char*)buf;
	unsigned char* p = (unsigned char*)pwd + o;
	int            l =  pwdlen - o;

	while( buflen-- )
	{
		*b = *b == 0 ? *b : alfenc[((*b)+(*p))%sizeof(alfenc)];
		b++;
		p++;
		l--;

		if( l <= 0 )
		{
			p  = (unsigned char*)pwd;
			l  =  pwdlen;
		}
	}
}

// ----------------------------------------------------------------------------
void xorCrypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen)
{
	if( !buf || buflen < 1 || !pwd || pwdlen < 1 ) return;

	int            o =  filpos % pwdlen;
	unsigned char* b = (unsigned char*)buf;
	unsigned char* p = (unsigned char*)pwd + o;
	int            l =  pwdlen - o;

	while( buflen-- )
	{
		*b ^= *p;
		b++;
		p++;
		l--;

		if( l <= 0 )
		{
			p  = (unsigned char*)pwd;
			l  =  pwdlen;
		}
	}
}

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

// Code for the RSA-RC4-compatible crypto algorithm for the "fake drives"
// functionality of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
/*
This Crypt routine uses an algorithm created by Rodney Thayer. This algorithm
can use keys of various sizes. With a 40-bit key (5 characters) it can be
freely exported from the U.S. The cipher is considered robust with 128 bits of
key material but can use up to 2048 bits. It is compatible with RSA’s RC4
algorithm.
*/

#define KEYSIZE 256
#define uchar   unsigned char
#define ulong   unsigned long

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void rc4Crypt(void* buf, int buflen, int filpos, const void* pwd, int pwdlen)
{
	if( !buf || buflen < 1 || !buf || buflen < 1 ) return;

	{ // put everything in {} to keep the c compiler from having a hissy fit

	uchar  sbox1[KEYSIZE+1], sbox2[KEYSIZE+1], tbox;
	int    i, j, x;

	uchar* b = (uchar*)buf;
	uchar* p = (uchar*)pwd;
	int    l =  pwdlen;

	sbox1[KEYSIZE] = sbox2[KEYSIZE] = 0;

	for( i = 0; i < KEYSIZE; i++ )
	{
		sbox1[i] = i;  // initialize sbox1
		sbox2[i] = *p; // initialize sbox2 with key (as many times as necessary)

		p++; l--;

		if( l <= 0 )
		{
			l  = pwdlen;
			p  = (uchar*)pwd;
		}
	}	 

	// scramble sbox1 with sbox2

	for( i = j = 0; i < KEYSIZE; i++ )
	{
		j    = (j + (ulong)sbox1[i] + (ulong)sbox2[i]) % KEYSIZE;
		tbox =  sbox1[i]; sbox1[i] = sbox1[j]; sbox1[j] = tbox;
	}

	// a temporary but very, very, bad kludge - but it works
	// position the algorithm's variables up to the file position

	for( x = i = j = 0; x < filpos; x++ )
	{
		i = (i + 1)               % KEYSIZE;
		j = (j + (ulong)sbox1[i]) % KEYSIZE;

		// scramble sbox1 further so the encryption only repeats after large intervals

		tbox = sbox1[i]; sbox1[i] = sbox1[j]; sbox1[j] = tbox;
	}

	// finally, scramble the data

	for( x = 0; x < buflen; x++ )
	{
		i = (i + 1)               % KEYSIZE;
		j = (j + (ulong)sbox1[i]) % KEYSIZE;

		// scramble sbox1 further so the encryption only repeats after large intervals

		tbox  = sbox1[i]; sbox1[i] = sbox1[j]; sbox1[j] = tbox;

		b[x] ^= sbox1[((ulong)sbox1[i] + (ulong)sbox1[j]) % KEYSIZE];
	}

	}
}

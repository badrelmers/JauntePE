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
#include "frameWork.h"
#include <algorithm>
#include "system.h"

#define  wchar                      WCHAR
#define  cwstring             const wstring
typedef  array<wstring>             wstrings;
typedef  array<wstring>::iterator   wstringIt;
typedef  array<wstring>::citerator cwstringIt;
#define  cwstrings            const wstrings

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring GetUserSidStr();
wstring BinToHex(BYTE byt);
bool    SetPrivilege(HANDLE hToken, LPCTSTR lpszPrivilege, bool bEnablePrivilege);

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace regsnap
{

// ----------------------------------------------------------------------------
enum estrs
{
	eKeyAdds=0,
	eValAdds,
	eKeyMods,
	eValMods,
	eKeyDels,
	eValDels,
	eMaxStrs
};

// ----------------------------------------------------------------------------
//#define _REGSET // slower than properly sized and sorted vector

#ifdef  _REGSET
#include <set>
#define  stdset                  std::set
#define  regcon                  stdset
#else
#define  regcon                  array
#endif

// ----------------------------------------------------------------------------
struct regmem
{
	 regmem();
	~regmem();

	bool  create (size_t size, bool ownMem);
	void  destroy();
	void  reset  ();
	void* alloc  (size_t size);
	void* realloc(void*  p, size_t prev, size_t size);
	void  free   (void*  p);

	bool   useOwnMem;
	HANDLE hHeap;
	BYTE*  pHeap;
	size_t iHeap;
	size_t nHeap;
	size_t sHeap;
};

regmem memmgr;

// ----------------------------------------------------------------------------
struct regval
{
	wchar* name;
	BYTE   type;
	BYTE*  data;
	DWORD  dlen;

	int  cmp       (const regval& p) const;
	bool operator==(const regval& p) const;
	bool operator <(const regval& p) const;

	wstring Name() const;
	wstring HexS(cwstring& key) const;
};

// ----------------------------------------------------------------------------
struct regvals : regcon<regval>
{
	iterator Add (regval& v);
	void     Resv(size_t  r);
	void     Sort();
};

#define cregval       const regval
typedef regvals::iterator   regvalIt;
typedef regvals::citerator cregvalIt;
#define cregvals      const regvals

// ----------------------------------------------------------------------------
struct regkeys;
struct regkey
{
	wchar*   name;
	regkey*  pare;
	regkeys* subs;
	regvals  vals;

	int  cmp       (const regkey& p) const;
	bool operator==(const regkey& p) const;
	bool operator <(const regkey& p) const;

	wstring Name() const;
	void    Dump();
	void    Shot(HKEY hKey, DWORD& tk, DWORD& tv);
};

// ----------------------------------------------------------------------------
struct regkeys : regcon<regkey>
{
	iterator Add (regkey& k);
	void     Resv(size_t  r);
	void     Sort();

	void Dump();
	void Pars();
	void Shot(DWORD& td, DWORD& kt, DWORD& vt);
};

#define  cregkey       const regkey
typedef  regkeys::iterator   regkeyIt;
typedef  regkeys::citerator cregkeyIt;
#define  cregkeys      const regkeys

// ----------------------------------------------------------------------------
size_t Comp(regkeys& bef, regkeys& aft, wstrings* strs);

}; // regsnap namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring BuildMessage(LPCWSTR label, cwstrings& strs, size_t div=1);

// ----------------------------------------------------------------------------
wstring RegSnapshot(HWND hWnd, int mode, bool ownMem)
{
	static regsnap::regkeys keys[2];
	static wstring          msgs[4];
	static wstrings         strs[regsnap::eMaxStrs];

	if( mode == 1 )
	{
		regsnap::memmgr.create(64*1024*1024, ownMem);
	}

	if( mode <  1 || mode >  5 ) return L"";
	if( mode == 1 || mode == 2 )
	{
		DWORD td, kt, vt;
		keys[mode-1].Dump();
		keys[mode-1].Shot(td, kt, vt);

		msgs[mode-1]  = L"";
		msgs[mode-1] += mode == 1  ? L"1st Reg snapshot - " : L"2nd Reg snapshot - ";
		msgs[mode-1] += L"Time: "  + IntToStr(td, 5) + L" (ms), ";
		msgs[mode-1] += L"Keys: "  + IntToStr(kt, 6) + L", ";
		msgs[mode-1] += L"Vals:  " + IntToStr(vt, 6);

		if( mode == 1 ) msgs[1] = L"";
		msgs[2] = msgs[3] = L"";
	}
	else
	if( mode == 3 )
	{
		size_t chgs = regsnap::Comp(keys[0], keys[1], strs);

		keys[0].Dump();
		keys[1].Dump();
		regsnap::memmgr.reset();
		regsnap::memmgr.destroy();

		msgs[mode-1] = L"";
		msgs[3]      = L"";

		if( chgs )
			msgs[mode-1] += L"\nReg changes recorded: " + IntToStr(chgs) + L"\n";
		else
			msgs[mode-1] += L"\nNo Reg changes recorded.\n";

		LPCWSTR lbls[] = { L"Keys added: ",    L"Values added: ",
						   L"Keys modified: ", L"Values modified: ",
						   L"Keys deleted: ",  L"Values deleted: " };
		int     divs[] = { 1, 1, 2, 2, 1, 1 };

		for( size_t s = 0; s < SIZEOF(strs); s++ )
		{
			msgs[mode-1] += BuildMessage(lbls[s], strs[s], divs[s]);
			strs[s].clear();
		}
	}
	else
	if( mode == 4 )
	{
		keys[0].Dump();
		keys[1].Dump();
		regsnap::memmgr.reset();
		regsnap::memmgr.destroy();

		for( size_t s = 0; s < SIZEOF(strs); s++ )
			strs[s].clear();

		msgs[0] = msgs[1] = msgs[2] = L"";
		msgs[3] = L"Reg snapshots cleared.";
	}
	else
	if( mode == 5 )
	{
		keys[1].Dump();

		for( size_t s = 0; s < SIZEOF(strs); s++ )
			strs[s].clear();

		msgs[0] = msgs[1] = msgs[2] = L"";
		msgs[3] = L"Reg snapshot 2 (only) cleared.";
	}

	wstring fmsg;

	for( int m = 0; m < mode; m++ )
		fmsg += msgs[m] + (msgs[m].size() ? L"\n" : L"");

	return  fmsg;
}

// ----------------------------------------------------------------------------
wstring BuildMessage(LPCWSTR label, cwstrings& strs, size_t div)
{
	const   wstring lnew = L"\n";
	const   wstring lsep = L"----------------------------------\n";
	wstring ret;

	if( strs.size() )
	{
		ret      =  lnew + lsep + label + IntToStr(strs.size()/div) + L"\n" + lsep;
		cwstringIt  bIt  = strs.begin(), eIt = strs.end(), dIt;
		for( dIt =  bIt;   dIt != eIt; ++dIt )
			ret += *dIt + L"\n";
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace regsnap
{
// ----------------------------------------------------------------------------
#ifdef _REGSET
	regkeyIt regkeys::Add (regkey& k) { return insert(k).first; }
	void     regkeys::Resv(size_t  r) {}
	void     regkeys::Sort()          {}
#else
	regkeyIt regkeys::Add (regkey& k) { push_back(k); iterator it = end(); --it; return it; }
	void     regkeys::Resv(size_t  r) { reserve(r); }
	void     regkeys::Sort()          { std::sort(begin(), end()); }
#endif

// ----------------------------------------------------------------------------
void regkeys::Dump()
{
	iterator pIt = begin(), peIt = end();

	for( ; pIt != peIt; ++pIt )
		 pIt->Dump();

	clear();
}

// ----------------------------------------------------------------------------
void regkeys::Pars()
{
#ifndef _REGSET
	iterator pIt = begin(), peIt = end(), sIt, seIt;

	for( ; pIt != peIt; ++pIt )
	{
		if( pIt->subs && pIt->subs->size() )
		{
			sIt = pIt->subs->begin(), seIt = pIt->subs->end();

			for( ; sIt != seIt; ++sIt )
				sIt->pare = &*pIt;
		}
	}
#endif
}

// ----------------------------------------------------------------------------
void regkeys::Shot(DWORD& td, DWORD& kt, DWORD& vt)
{
	static HKEY    hkys[2] = {   HKEY_LOCAL_MACHINE,    HKEY_USERS  };
	static LPCWSTR knms[2] = { L"HKEY_LOCAL_MACHINE", L"HKEY_USERS" };
//	static HKEY    hkys[2] = {   HKEY_CURRENT_USER  };
//	static LPCWSTR knms[2] = { L"HKEY_CURRENT_USER" };

	regkey key;
	HKEY  hKey;
	DWORD  tb = GetTickCount();
	td =   kt = vt = 0;
	DWORD  nlen;

	Resv(2);

//	HANDLE hToken = NULL;
//	bool   ok1    = OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES, &hToken);
//	bool   ok2    = SetPrivilege(hToken, SE_BACKUP_NAME, TRUE);

	for( size_t k = 0; k < SIZEOF(hkys); k++ )
	{
		hKey = NULL;
		if( RegOpenKeyExW(hkys[k], NULL, 0, KEY_READ, &hKey) == ERROR_SUCCESS && hKey )
		{
			nlen     = lstrlenW(knms[k]);
//			key.name = new wchar[nlen+1];
			key.name = (wchar*)memmgr.alloc((nlen+1)*sizeof(wchar));
			key.pare = NULL;
			key.subs = new regkeys;

			lstrcpyW(key.name, knms[k]);
			Add(key)->Shot(hKey, kt, vt);
//			LONG rc = RegSaveKeyW(hKey, knms[k], NULL);
			RegCloseKey(hKey);
		}
	}

	td = GetTickCount() - tb;

//	if( hToken )
//		CloseHandle(hToken);
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool regkey::operator==(cregkey& p) const
{
	return cmp(p) == 0;
}

// ----------------------------------------------------------------------------
bool regkey::operator <(cregkey& p) const
{
	return cmp(p) < 0;
}

// ----------------------------------------------------------------------------
int regkey::cmp(cregkey& p) const
{
//	return wcsicmp(name, p.name);
	return  wcscmp(name, p.name);
}

// ----------------------------------------------------------------------------
wstring regkey::Name() const
{
	wstring nam = name;
	regkey* par = pare;

	while( par )
	{
		nam = wstring(par->name) + L"\\" + nam;
		par = par->pare;
	}

	static wstring hklm = L"HKEY_LOCAL_MACHINE";
	static wstring hku  = L"HKEY_USERS";
	static wstring hkcu = L"";

	if( hkcu.size()                == 0    ) hkcu = L"HKEY_USERS\\" + GetUserSidStr();
	if( nam.substr(0, hklm.size()) == hklm ) nam  = L"HKLM"         + nam.substr(hklm.size());
	if( nam.substr(0, hkcu.size()) == hkcu ) nam  = L"HKCU"         + nam.substr(hkcu.size());
	if( nam.substr(0, hku.size())  == hku  ) nam  = L"HKU"          + nam.substr(hku.size());

	return nam;
}

// ----------------------------------------------------------------------------
void regkey::Dump()
{
//	delete [] name;
	memmgr.free(name);

	regvalIt bvIt = vals.begin(), evIt = vals.end(), vIt;

	for( vIt = bvIt; vIt != evIt; ++vIt )
	{
//		delete [] vIt->name;
		memmgr.free(vIt->name);
//		delete [] vIt->data;
		memmgr.free(vIt->data);
	}

	vals.clear();

	if( subs && subs->size() )
	{
		regkeyIt bsIt = subs->begin(), esIt = subs->end(), sIt;

		for( sIt = bsIt; sIt != esIt; ++sIt )
		{
			sIt->Dump();
		}

		subs->clear();
		delete subs;
	}
}

// ----------------------------------------------------------------------------
void regkey::Shot(HKEY hKey, DWORD& tk, DWORD& tv)
{
	static wchar name[8192+1];

	LONG  rc;
	DWORD ns = 0, ms = 0, nv = 0, mv = 0, md = 0;

	if( RegQueryInfoKey(hKey, NULL, NULL, NULL, &ns, &ms, NULL, &nv, &mv, &md, NULL, NULL) != ERROR_SUCCESS )
		return;

	if( ns && subs ) subs->Resv(ns);
	if( nv ) vals.Resv(nv);

	ms = max(ms+1, MAX_PATH);
	mv = max(mv+1, MAX_PATH);

	if( ns )
	{
		regkey rk;
		DWORD  k = 0;
		DWORD  nlen;
//		LPWSTR name = new wchar[ms+1];

		while( true )
		{
			name[0] = L'\0';
			nlen    = ms;
//			rk.name = (wchar*)memmgr.alloc((nlen+1)*sizeof(wchar));
//			rk.name[0] = L'\0';
			rc      = RegEnumKeyExW(hKey, k++, name, &nlen, NULL, NULL, NULL, NULL);
//			rc      = RegEnumKeyExW(hKey, k++, rk.name, &nlen, NULL, NULL, NULL, NULL);

			if( rc == ERROR_SUCCESS )
			{
//				rk.name = new wchar[nlen+1];
				rk.name = (wchar*)memmgr.alloc((nlen+1)*sizeof(wchar));
//				rk.name = (wchar*)memmgr.realloc(rk.name, (ms+1)*sizeof(wchar), (nlen+1)*sizeof(wchar));
				rk.pare = this;
				rk.subs = new regkeys;
				lstrcpyW(rk.name, name);
				subs->Add(rk);
				continue;
			}

			if( rc == ERROR_NO_MORE_ITEMS ) break;
		}

//		delete [] name;
	}

	if( nv )
	{
		regval rv;
		DWORD  v = 0, type;
		DWORD  nlen;
//		LPWSTR name = new wchar[mv+1];
		LPBYTE data = new BYTE[md+1];

		while( true )
		{
			name[0] = L'\0';
			nlen    = mv;
			rv.dlen = md;
//			rv.name = (wchar*)memmgr.alloc((nlen+1)*sizeof(wchar));
//			rv.data = (BYTE *)memmgr.alloc(rv.dlen+1);
//			rv.name[0] = L'\0';
			rc      = RegEnumValueW(hKey, v++, name, &nlen, NULL, &type, data, &rv.dlen);
//			rc      = RegEnumValueW(hKey, v++, rv.name, &nlen, NULL, &type, rv.data, &rv.dlen);

			if( rc == ERROR_SUCCESS )
			{
//				rv.name = new wchar[nlen+1];
//				rv.data = new BYTE [rv.dlen+1];
				rv.name = (wchar*)memmgr.alloc((nlen+1)*sizeof(wchar));
				rv.data = (BYTE *)memmgr.alloc(rv.dlen+1);
//				rv.name = (wchar*)memmgr.realloc(rv.name, (mv+1)*sizeof(wchar), (nlen+1)*sizeof(wchar));
//				rv.data = (BYTE *)memmgr.realloc(rv.data, md+1, rv.dlen+1);
				rv.type = (BYTE)  type;
				lstrcpyW(rv.name, name);
				memcpy  (rv.data, data, rv.dlen);
				vals.Add(rv);
				continue;
			}

			if( rc == ERROR_NO_MORE_ITEMS ) break;
		}

//		delete [] name;
		delete [] data;
	}

	if( subs && subs->size() )
	{
		HKEY     hNew;
		regkeyIt bIt = subs->begin(), eIt = subs->end(), kIt;

		for( kIt = bIt; kIt != eIt; ++kIt )
		{
			hNew = NULL;
			if( RegOpenKeyExW(hKey, kIt->name, 0, KEY_READ, &hNew) == ERROR_SUCCESS && hNew )
			{
				kIt->Shot(hNew, tk, tv);
				RegCloseKey(hNew);
			}
		}
	}

	tk += subs->size();
	tv += vals.size();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _REGSET
regvalIt regvals::Add (regval& v) { return insert(v).first; }
void     regvals::Resv(size_t  r) {}
void     regvals::Sort()          {}
#else
regvalIt regvals::Add (regval& v) { push_back(v); iterator it = end(); --it; return it; }
void     regvals::Resv(size_t  r) { reserve(r); }
void     regvals::Sort()          { std::sort(begin(), end()); }
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool regval::operator==(cregval& p) const
{
	return cmp(p) == 0;
}

// ----------------------------------------------------------------------------
bool regval::operator <(cregval& p) const
{
	return cmp(p) < 0;
}

// ----------------------------------------------------------------------------
int regval::cmp(cregval& p) const
{
//	return wcsicmp(name, p.name);
	return  wcscmp(name, p.name);
}

// ----------------------------------------------------------------------------
wstring regval::Name() const
{
	return *name ? (L"\"" + wstring(name) + L"\"") : L"@";
}

// ----------------------------------------------------------------------------
wstring regval::HexS(cwstring& key) const
{
	wstring ret = key + L"\\" + Name();
	ret        += L"=hex("    + IntToStr(type) + L"):";
	BYTE*   dat = data;
	DWORD   len = dlen;

	while(  len )
	{
		if( len < dlen ) ret += L",";
		ret += BinToHex(*dat);
		dat++;
		len--;
	}

	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
regmem::regmem()
{
	useOwnMem = false;
	hHeap     = NULL;
	pHeap     = NULL;
	iHeap     = 0;
	nHeap     = 0;
	sHeap     = 0;
}

// ----------------------------------------------------------------------------
regmem::~regmem()
{
	destroy();
}

// ----------------------------------------------------------------------------
bool regmem::create(size_t size, bool ownMem)
{
	useOwnMem = ownMem;
	hHeap     = HeapCreate(HEAP_NO_SERIALIZE | HEAP_GENERATE_EXCEPTIONS, size+1024, 0);

	if( useOwnMem )
	{
		pHeap = hHeap ? (BYTE*)HeapAlloc(hHeap, HEAP_NO_SERIALIZE | HEAP_GENERATE_EXCEPTIONS, size) : NULL;
		iHeap = 0;
		nHeap = 0;
		sHeap = hHeap ?  size : 0;
	}

	return hHeap != NULL;
}

// ----------------------------------------------------------------------------
void regmem::destroy()
{
	if( hHeap )
	{
		if( useOwnMem && pHeap )
			HeapFree(hHeap, HEAP_NO_SERIALIZE, pHeap);

		HeapDestroy(hHeap);
	}

	hHeap = NULL;
	pHeap = NULL;
	iHeap = 0;
	nHeap = 0;
	sHeap = 0;
}

// ----------------------------------------------------------------------------
void regmem::reset()
{
	if( useOwnMem )
	{
		iHeap = 0;
		nHeap = 0;
	}
}

// ----------------------------------------------------------------------------
void* regmem::alloc(size_t size)
{
	void* p = NULL;

	if( useOwnMem )
	{
		size  = (size+3)/4;
		size *= 4;

		if( pHeap && (size < sHeap - iHeap) )
		{
			p      = pHeap + iHeap;
			iHeap += size;
			nHeap++;
		}
	}
	else
	{
		p = hHeap ? HeapAlloc(hHeap, HEAP_NO_SERIALIZE | HEAP_GENERATE_EXCEPTIONS, size) : NULL;
	}

	return p;
}

// ----------------------------------------------------------------------------
void* regmem::realloc(void* p, size_t prev, size_t size)
{
	if( useOwnMem )
	{
		prev   = (prev+3)/4;
		prev  *= 4;
		size   = (size+3)/4;
		size  *= 4;
		iHeap += size - prev;
	}
	else
	{
		p = hHeap ? HeapReAlloc(hHeap, HEAP_NO_SERIALIZE | HEAP_GENERATE_EXCEPTIONS | HEAP_REALLOC_IN_PLACE_ONLY, p, size) : NULL;
	}

	return p;
}

// ----------------------------------------------------------------------------
void regmem::free(void* p)
{
	if( hHeap && p )
	{
		if( useOwnMem )
		{
			nHeap--;
//			iHeap -= ?;
		}
		else
		{
			HeapFree(hHeap, HEAP_NO_SERIALIZE, p);
		}
	}
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
size_t compkeyadd(regkeyIt& k2It, regvalIt& v2It, regvalIt& ev2It, wstrings& keyadds, wstrings& valadds);
size_t compkeymod(regkeyIt& k1It, regkeyIt& k2It, regvalIt&  v1It, regvalIt& ev1It,   regvalIt& v2It, regvalIt& ev2It, wstrings* strs);
size_t compkeydel(regkeyIt& k1It, regvalIt& v1It, regvalIt& ev1It, wstrings& keydels, wstrings& valdels);
size_t compvaladd(regkeyIt& k2It, regvalIt& v2It,                  wstrings& valadds);
size_t compvalmod(regkeyIt& k1It, regkeyIt& k2It, regvalIt&  v1It, regvalIt&  v2It,   wstrings& valmods);
size_t compvaldel(regkeyIt& k1It, regvalIt& v1It, wstrings& valdels);

// ----------------------------------------------------------------------------
size_t Comp(regkeys& bef, regkeys& aft, wstrings* strs)
{
	bef.Sort(); bef.Pars();
	aft.Sort(); aft.Pars();

	int      cmp;
	regvalIt v1It,  ev1It, v2It, ev2It;
	regkeyIt k1It = bef.begin(), ek1It = bef.end();
	regkeyIt k2It = aft.begin(), ek2It = aft.end();
	size_t   chgs = 0;

	while( k1It != ek1It && k2It != ek2It )
	{
		k1It->vals.Sort(); v1It = k1It->vals.begin(); ev1It = k1It->vals.end();
		k2It->vals.Sort(); v2It = k2It->vals.begin(); ev2It = k2It->vals.end();

		cmp = k1It->cmp(*k2It);

		if( cmp  == 0 ) // log key modification, if any
			chgs += compkeymod(k1It, k2It, v1It, ev1It, v2It, ev2It, strs);
		else
		if( cmp  <  0 ) // log key deletion
			chgs += compkeydel(k1It, v1It, ev1It, strs[eKeyDels], strs[eValDels]);
		else            // log key addition
			chgs += compkeyadd(k2It, v2It, ev2It, strs[eKeyAdds], strs[eValAdds]);
	}

	while( k1It != ek1It ) // log key deletions
	{
		k1It->vals.Sort(); v1It = k1It->vals.begin(); ev1It = k1It->vals.end();
		chgs += compkeydel(k1It, v1It, ev1It, strs[eKeyDels], strs[eValDels]);
	}

	while( k2It != ek2It ) // log key additions
	{
		k2It->vals.Sort(); v2It = k2It->vals.begin(); ev2It = k2It->vals.end();
		chgs += compkeyadd(k2It, v2It, ev2It, strs[eKeyAdds], strs[eValAdds]);
	}

	return chgs;
}

// ----------------------------------------------------------------------------
size_t compkeyadd(regkeyIt& k2It, regvalIt& v2It, regvalIt& ev2It, wstrings& keyadds, wstrings& valadds)
{
	size_t  chgs = 1;
	keyadds.push_back(k2It->Name());

	while( v2It != ev2It )
	{
		valadds.push_back(v2It->HexS(k2It->Name()));
		chgs++;
		v2It++; // skip to next "after" value, if any
	}

	if( k2It->subs && k2It->subs->size() )
	{
		k2It->subs->Sort();

		regvalIt sv2It, sev2It;
		regkeyIt s2It = k2It->subs->begin(), es2It = k2It->subs->end();

		while( s2It != es2It )
		{
			sv2It  = s2It->vals.begin();
			sev2It = s2It->vals.end();
			chgs  += compkeyadd(s2It, sv2It, sev2It, keyadds, valadds);
			s2It++;
		}
	}

	k2It++; // skip to next "after" key, if any

	return chgs;
}

// ----------------------------------------------------------------------------
size_t compkeymod(regkeyIt& k1It, regkeyIt& k2It, regvalIt& v1It, regvalIt& ev1It, regvalIt& v2It, regvalIt& ev2It, wstrings* strs)
{
	int    cmp;
	size_t chgs = 0;

	while( v1It != ev1It && v2It != ev2It )
	{
		cmp = v1It->cmp(*v2It);

		if( cmp  == 0 ) // log value modification, if any
			chgs += compvalmod(k1It, k2It, v1It, v2It, strs[eValMods]);
		else
		if( cmp  <  0 ) // log value deletion
			chgs += compvaldel(k1It, v1It, strs[eValDels]);
		else            // log value addition
			chgs += compvaladd(k2It, v2It, strs[eValAdds]);
	}

	while( v1It != ev1It ) // log value deletions
		chgs += compvaldel(k1It, v1It, strs[eValDels]);

	while( v2It != ev2It ) // log value additions
		chgs += compvaladd(k2It, v2It, strs[eValAdds]);

	if( k1It->subs && k2It->subs )
		chgs += Comp(*k1It->subs, *k2It->subs, strs);

	k1It++; // skip to next "before" key, if any
	k2It++; // skip to next "after"  key, if any

	return chgs;
}

// ----------------------------------------------------------------------------
size_t compkeydel(regkeyIt& k1It, regvalIt& v1It, regvalIt& ev1It, wstrings& keydels, wstrings& valdels)
{
	keydels.push_back(k1It->Name());
	size_t  chgs = 1;

	while( v1It != ev1It )
	{
		valdels.push_back(v1It->HexS(k1It->Name()));
		chgs++;
		v1It++; // skip to next "before" value, if any
	}

	if( k1It->subs && k1It->subs->size() )
	{
		k1It->subs->Sort();

		regvalIt sv1It, sev1It;
		regkeyIt s1It = k1It->subs->begin(), es1It = k1It->subs->end();

		while( s1It != es1It )
		{
			sv1It  = s1It->vals.begin();
			sev1It = s1It->vals.end();
			chgs  += compkeydel(s1It, sv1It, sev1It, keydels, valdels);
			s1It++;
		}
	}

	k1It++; // skip to next "before" key, if any

	return chgs;
}

// ----------------------------------------------------------------------------
size_t compvaladd(regkeyIt& k2It, regvalIt& v2It, wstrings& valadds)
{
	valadds.push_back(v2It->HexS(k2It->Name()));
	v2It++; // skip to next "after" value, if any
	return 1;
}

// ----------------------------------------------------------------------------
size_t compvalmod(regkeyIt& k1It, regkeyIt& k2It, regvalIt& v1It, regvalIt& v2It, wstrings& valmods)
{
	bool   dif = (v1It->type != v2It->type) ||
				 (v1It->dlen != v2It->dlen) ||
				 (memcmp(v1It->data, v2It->data, v1It->dlen) != 0);
	size_t chg = 0;

	if( dif )
	{
		valmods.push_back(v1It->HexS(k1It->Name()));
		valmods.push_back(v2It->HexS(k2It->Name()));
		chg++;
	}

	v1It++; // skip to next "before" value, if any
	v2It++; // skip to next "after"  value, if any

	return chg;
}

// ----------------------------------------------------------------------------
size_t compvaldel(regkeyIt& k1It, regvalIt& v1It, wstrings& valdels)
{
	valdels.push_back(v1It->HexS(k1It->Name()));
	v1It++; // skip to next "before" value, if any
	return 1;
}

}; // regsnap namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// taken from MSDN's "Converting a Binary SID to String Format" and reworked
// ----------------------------------------------------------------------------
wstring GetSidStr(PSID pSid);

// ----------------------------------------------------------------------------
wstring GetUserSidStr()
{
	BYTE         sid[1024];
	wchar        cun[1024], rdn[1024];
	DWORD        cunsz = SIZEOF(cun), sidsz = SIZEOF(sid), rdnsz = SIZEOF(rdn);
	SID_NAME_USE snu   = SidTypeUnknown;

	bool okay1 = GetUserNameW(cun, &cunsz) == TRUE;
	bool okay2 = LookupAccountNameW(NULL, cun, &sid, &sidsz, rdn, &rdnsz, &snu) == TRUE;
	if(  okay1 && okay2 ) return GetSidStr(&sid);
	return L"";
}

// ----------------------------------------------------------------------------
wstring GetSidStr(PSID pSid)
{
	if( !IsValidSid(pSid) ) return L"";

	wchar                     str[32];
	PSID_IDENTIFIER_AUTHORITY pSIA        =  GetSidIdentifierAuthority(pSid);
	DWORD                     numSubAuths = *GetSidSubAuthorityCount  (pSid);

	wsprintfW(str, L"S-%lu-", (DWORD)SID_REVISION);
	wstring   ret = str;

	if( !pSIA->Value[0] && !pSIA->Value[1] )
	{
		wsprintfW(str, L"%lu",
				 (ULONG)(pSIA->Value[5] <<  0) + (ULONG)(pSIA->Value[4] <<  8) +
				 (ULONG)(pSIA->Value[3] << 16) + (ULONG)(pSIA->Value[2] << 24));
	}
	else
	{
		wsprintfW(str, L"0x%02hx%02hx%02hx%02hx%02hx%02hx",
				 (USHORT)pSIA->Value[0], (USHORT)pSIA->Value[1], (USHORT)pSIA->Value[2],
				 (USHORT)pSIA->Value[3], (USHORT)pSIA->Value[4], (USHORT)pSIA->Value[5]);
	}

	ret += str;

	for( DWORD ssa = 0; ssa < numSubAuths; ssa++ )
	{
		wsprintfW(str, L"-%lu", *GetSidSubAuthority(pSid, ssa));
		ret +=    str;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring BinToHex(BYTE byt)
{
	static   wchar ret[] = L"00";
	ret[0] = byt >> 4; if( ret[0] < 10 ) ret[0] += L'0'; else ret[0] += L'a' - 10;
	ret[1] = byt & 15; if( ret[1] < 10 ) ret[1] += L'0'; else ret[1] += L'a' - 10;
	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool SetPrivilege(HANDLE hToken, LPCTSTR lpszPrivilege, bool bEnablePrivilege)
{
	TOKEN_PRIVILEGES tp;
	LUID             luid;

	if( !LookupPrivilegeValue(NULL, lpszPrivilege, &luid) ) return false;

	tp.PrivilegeCount     = 1;
	tp.Privileges[0].Luid = luid;

	if( bEnablePrivilege ) tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	else                   tp.Privileges[0].Attributes = 0;

	AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), (PTOKEN_PRIVILEGES)NULL, (PDWORD)NULL);

	return GetLastError() == ERROR_SUCCESS;
}

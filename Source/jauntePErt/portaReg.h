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
#ifndef HKEY_CURRENT_USER_LOCAL_SETTINGS
#define HKEY_CURRENT_USER_LOCAL_SETTINGS ((HKEY)(ULONG_PTR)((LONG)0x80000007))
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define MAGICNUM        0x4A504552  // JPER - indicator for a JPE created open reg key handle
#define MAGIC_HKEY      0x4A504500  // JPE? - indicator for a JPE created open reg key handle
//#define MAGIC_HKEY      0x4A500000  // JP?? - indicator for a JPE created open reg key handle
#define INVALID_HKEY   ((HKEY)(-1))
#define REG_CLASSNM     0x4A504543  // JPEC - "pointer" for a key's class value name
#define REG_DEFAULT     0x4A504544  // JPED - "pointer" for a default value name
#define REG_CLASSNMSZA  "!"
#define REG_DEFAULTSZA  "@"
#define REG_CLASSNMSZW L"!"
#define REG_DEFAULTSZW L"@"

#define BAD_TYPE         65535
#define BAD_TYPE_STRA   "65535"
#define BAD_TYPE_STRW  L"65535"

#ifdef REGNOTIFY
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class regWatch
{
public:
	HKEY    hKey;   // watcher key (defines path to watch for changes)
	DWORD   flags;  // changes to be watched
	HANDLE  hEvent; // notification event for asynchronous signaling
	bool    async;  // true if notification event is to be used
	bool    subs;   // true if watching subtree changes
	wstring path;   // this is the full path for ini key lookups
};

class regWatchs : public std::list<regWatch>
{
public:
	bool Create(HKEY hKey, DWORD flags, HANDLE& hEvent, bool async, bool subs, LONG& ret);
	void Close (HKEY hKey, bool  signal);
	void Wait  (HKEY hKey);

	inline void NotifyAddChgDelVal(HKEY hKey) { Notify(hKey, REG_NOTIFY_CHANGE_LAST_SET);   }
	inline void NotifyAddDelSubKey(HKEY hKey) { Notify(hKey, REG_NOTIFY_CHANGE_NAME);       }
	inline void NotifyChgAttribute(HKEY hKey) { Notify(hKey, REG_NOTIFY_CHANGE_ATTRIBUTES); }
	inline void NotifyChgSecurity (HKEY hKey) { Notify(hKey, REG_NOTIFY_CHANGE_SECURITY);   }

private:
	bool GetWatcherIt(HKEY hKey, iterator& it);
	void Notify(HKEY hKey, DWORD flags); // hKey is the key that changed - not a watcher key
	void Signal(const iterator& it);

#ifdef USELOCK
	inline void Lock  () { lock.Lock();   }
	inline void Unlock() { lock.Unlock(); }

private:
	utl::CritSect lock;
#else
	inline void Lock  () {}
	inline void Unlock() {}
#endif
};

typedef regWatchs::iterator regWatchIt;

#endif // REGNOTIFY

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class regKeyInfo
{
	wstring name;
	wstring clss;
};

typedef std::vector<regKeyInfo> subKeysA;

// ----------------------------------------------------------------------------
class regKey
{
public:
//	 regKey() { handle = NULL; magic = 0; hKey = NULL; hPar = NULL; ekeys = NULL; evals = NULL; port = false; }
	 regKey() { hKey = INVALID_HKEY; hPar = NULL; ekeys = evals = NULL; port = open = false; index = 0; }
	~regKey() { if( ekeys ) delete ekeys; if( evals ) delete evals; }

	HKEY Handle() const
	{
		return hKey && hKey != INVALID_HKEY ? hKey : (HKEY)UlongToPtr(MAGIC_HKEY | index);
//		return (HKEY)UlongToPtr(MAGIC_HKEY | index);
	}

public:
//	HKEY       handle; // returned handle
//	DWORD      magic;  // unique identifier for an ini key - set to MAGICNUM
	HKEY       hKey;   // this is either INVALID_HKEY for a "created" ini key or a real registry key returned via an "open" call
	HKEY       hPar;   // this is the parent regKey handle
	wstring    subKey; // this is the child path off of the hPar path for this key
	astring    pathA;  // this is the full path for ini key lookups
	wstring    pathW;  // this is the full path for ini key lookups
//	wstring    clss;   // this is the key's class
	wstringsA* ekeys;  // list of enumerated subkeys
//	subKeysA*  ekeys;  // list of enumerated subkeys
	wstringsA* evals;  // list of enumerated values
	bool       port;   // true if found in portable registry when opened or created
	bool       open;   // true if the key is in use - otherwise it's available for use
	UINT8      index;  // index into its container list
//	UINT16     index;  // index into its container list
};

//class regKeys : public std::list<regKey>
class regKeys : public std::vector<regKey>
{
public:
	regKeys() { maxIndex = 0; maxhKey = 0; }

	void Reserve(size_t n)
	{
		Lock();

		n = 256;
//		n = 4096;
//		size_t s = size();
		resize(n);
//		resize(s);
//		reserve(n);

		Unlock();
	}

//	iterator Open(const regKey& key, HKEY hOpn)
	regKey* Open(const regKey& key, HKEY hOpn)
	{
		Lock();

//		push_front(key);

//		iterator kIt = begin();
//		kIt->handle  = (HKEY)&front();

//		push_back(key);

//		iterator kIt = end();
//		kIt--;
//		kIt->handle  = (HKEY)&back();

		UINT8    index =  0;
//		UINT16   index = (size_t)hOpn;
//		iterator kIt   =  end();
		regKey*  kIt   =  NULL;

/*		if( hOpn != INVALID_HKEY && index < size() && !at(index).open )
		{
			kIt   = &at(index);

		}
		else*/
		{
//			index = 0;
			for( iterator it = begin(); it != end(); ++it, ++index )
			{
				if( !it->open )
				{
//					*it       = key;
//					it->open  = true;
//					it->index = index;
//					kIt       = it;
					kIt       = &*it;
					break;
				}
			}
		}

		if( kIt )
		{
			*kIt         =  key;
			 kIt->open   =  true;
			 kIt->index  =  index;

			if( maxIndex <  index )
				maxIndex =  index;

			size_t hKey  = (size_t)(hOpn != INVALID_HKEY ? hOpn : 0);

			if( maxhKey  <  hKey && hKey < 99999 )
				maxhKey  =  hKey;
		}

		Unlock();

		return kIt;
//		return kIt == end() ? NULL : &*kIt;
	}

//	void Close(const iterator& kIt)
//	void Close(const regKey* kIt)
	void Close(regKey* kIt)
	{
		if( !kIt ) return;

		Lock();

//		erase(kIt);

//		for( iterator it = begin(); it != end(); ++it )
		{
//			if( &*it == kIt )
			{
//				erase(it);
//				it->open = false;
				kIt->open = false;
//				break;
			}
		}

		Unlock();
	}

//	iterator Find(HKEY hKey, iterator& eIt)
	regKey* Find(HKEY hKey)
	{
		Lock();

//		iterator kIt = eIt = end();
		iterator eIt = end();
//		iterator kIt = eIt;
		regKey*  kIt = NULL;

		if( hKey && hKey != INVALID_HKEY )
		{
			DWORD dKey = (DWORD)PtrToUlong(hKey);
//			WORD  wKey = HIWORD(dKey);

//			if( wKey > 0x00ff && wKey != 0x8000 ) // assume it's probably a JPE "handle"
			if( (dKey & 0xffffff00) == MAGIC_HKEY )
//			if( (dKey & 0xffff0000) == MAGIC_HKEY )
			{
//				regKey* pKey = (regKey*)dKey;
				regKey* pKey = &at(dKey & 0x000000ff);
//				regKey* pKey = &at(dKey & 0x0000ffff);

//				if( pKey->handle == hKey && pKey->magic == MAGICNUM )
//				if( dKey != 0xfffffffe ) // why is this func sometimes called with a key set to this?
				if( pKey->open )
				{
					Unlock();
					return pKey;
//					return &at(dKey & 0x000000ff);
//					return &at(dKey & 0x0000ffff);
				}
			}

/*			if( dKey < size() && at(dKey).hKey == hKey )
			{
				regKey* pKey = &at(dKey);

				if( pKey->open )
				{
					Unlock();
					return pKey;
				}
			}*/

			for( iterator oIt = begin(); oIt != eIt; ++oIt )
			{
//				if( (oIt->magic  == MAGICNUM) &&
//					(oIt->handle == hKey      || oIt->hKey == hKey) )
//				if( &*oIt == (regKey*)hKey || oIt->hKey == hKey )
//				if( oIt->hKey == hKey )
				if( oIt->hKey == hKey && oIt->open )
				{
//					kIt = oIt;
					kIt = &*oIt;
					break;
				}
			}
		}

		Unlock();

		return kIt;
//		return kIt == eIt ? NULL : &*kIt;
	}

	HKEY Handle(const regKey* kIt) const
	{
//		return kIt->hKey != INVALID_HKEY ? kIt->hKey : (HKEY)&*kIt;
		return kIt->Handle();
	}

	size_t MaxhKey () const { return maxhKey;  }
	size_t MaxIndex() const { return maxIndex; }

private:
	size_t maxIndex;
	size_t maxhKey;

public:
#ifdef USELOCK
	inline void Lock  () { lock.Lock();   }
	inline void Unlock() { lock.Unlock(); }
private:
	utl::CritSect lock;
#else
	inline void Lock  () {};
	inline void Unlock() {};
#endif
};

typedef regKeys::iterator        regKeyIt;
typedef regKeys::const_iterator cregKeyIt;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef    REGNOTIFY
regWatchs gRegWatchs;
#define   REGNOTIFYCHGATT(hKey) gRegWatchs.NotifyChgAttribute(hKey)
#define   REGNOTIFYCHGKEY(hKey) gRegWatchs.NotifyAddDelSubKey(hKey)
#define   REGNOTIFYCHGSEC(hKey) gRegWatchs.NotifyChgSecurity (hKey)
#define   REGNOTIFYCHGVAL(hKey) gRegWatchs.NotifyAddChgDelVal(hKey)
#else
#define   REGNOTIFYCHGATT(hKey)
#define   REGNOTIFYCHGKEY(hKey)
#define   REGNOTIFYCHGSEC(hKey)
#define   REGNOTIFYCHGVAL(hKey)
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// from misc - needed in lvl1 & lvl2 functions
// ----------------------------------------------------------------------------
namespace KeyName
{
void    Init();
astring GetA(HKEY hKey);
wstring GetW(HKEY hKey);
};

bool    IgnoreRegKey(HKEY hKey, LPCSTR  subKey);
bool    IgnoreRegKey(HKEY hKey, LPCWSTR subKey);
bool    IgnoreRegKey(castring& sect);
bool    IgnoreRegKey(cwstring& sect);

bool    TmpDotRegKey(castring& sect);
bool    TmpDotRegKey(cwstring& sect);
bool    TokensRegKey(castring& sect, castring& value);
bool    TokensRegKey(cwstring& sect, cwstring& value);

BYTE*   TokenizeRegVal  (castring& sect, castring& value, CONST BYTE* data, DWORD& size);
BYTE*   TokenizeRegVal  (cwstring& sect, cwstring& value, CONST BYTE* data, DWORD& size);
astring DeTokenizeRegVal(castring& sect, castring& value, LPSTR       data, DWORD  bsiz, DWORD osiz, DWORD& size);
wstring DeTokenizeRegVal(cwstring& sect, cwstring& value, LPWSTR      data, DWORD  bsiz, DWORD osiz, DWORD& size);

void    SethKey(HKEY hPar, LPCWSTR subKey, HKEY hKey, cwstring& path, LPCWSTR clss, regKey& rk, bool port);

// ----------------------------------------------------------------------------
// from misc - needed in lvl4 & lvl5 functions
// ----------------------------------------------------------------------------
inline LPCSTR  GetPrfA();
inline LPCWSTR GetPrfW();
inline LPCSTR  GetKeyBaseA(HKEY hKey);
inline LPCWSTR GetKeyBaseW(HKEY hKey);

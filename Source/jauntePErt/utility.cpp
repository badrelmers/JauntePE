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

// Code for the utility namespace functions of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace str
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline bool astringLess(const astring& s1, const astring& s2)
{
	return _stricmp(s1.c_str(), s2.c_str()) <  0;
}

// ----------------------------------------------------------------------------
inline bool astringEqual(const astring& s1, const astring& s2)
{
	return _stricmp(s1.c_str(), s2.c_str()) == 0;
}

// ----------------------------------------------------------------------------
inline bool wstringLess(const wstring& s1, const wstring& s2)
{
	return _wcsicmp(s1.c_str(), s2.c_str()) <  0;
}

// ----------------------------------------------------------------------------
inline bool wstringEqual(const wstring& s1, const wstring& s2)
{
	return _wcsicmp(s1.c_str(), s2.c_str()) == 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline astring strb2f(castring& str)
{
	astring ret = str;
	std::replace(ret.begin(), ret.end(), '\\', '/');
	return  ret;
}

// ----------------------------------------------------------------------------
inline wstring wcsb2f(cwstring& str)
{
	wstring ret = str;
	std::replace(ret.begin(), ret.end(), L'\\', L'/');
	return  ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
int strneol(const char* string, int max)
{
	char chr;
	int  len = 0;

	while( len < max )
	{
		chr = *(string+len);

		if( chr == 0x0d )
		{
			len++;
			if( len < max && *(string+len) == 0x0a ) len++;
			break;
		}
		else
		{
			if( chr == 0x0a)
			{
				len++;
				break;
			}
		}

		len++;
	}

	return len;
};

// ----------------------------------------------------------------------------
int wcsneol(const wchar_t* string, int max)
{
	wchar_t chr;
	int     len = 0;

	while( len < max )
	{
		chr = *(string+len);

		if( chr == 0x0d00 )
		{
			len++;
			if( len < max && *(string+len) == 0x0a00 ) len++;
			break;
		}
		else
		{
			if( chr == 0x0a00)
			{
				len++;
				break;
			}
		}

		len++;
	}

	return len;
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
unsigned int tcshash(const char* string)
{
	unsigned int ret = 0;

	if( string )
	{
		while( *string )
		{
			ret = 5*ret + tolower(*string);
			string++;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
unsigned int tcshash(const char* string, unsigned int cnt, unsigned int ret)
{
	if( string && cnt > 0 )
	{
		while( *string && cnt-- )
		{
			ret = 5*ret + tolower(*string);
			string++;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
unsigned int tcshash(const wchar_t* string)
{
	unsigned int ret = 0;

	if( string )
	{
		while( *string )
		{
			ret = 5*ret + towlower(*string);
			string++;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
unsigned int tcshash(const wchar_t* string, unsigned int cnt, unsigned int ret)
{
	if( string && cnt > 0 )
	{
		while( *string && cnt-- )
		{
			ret = 5*ret + towlower(*string);
			string++;
		}
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
inline char* tcsmaxcpy(char* dest, const char* sorc, DWORD slen, DWORD dmax)
{
	if( dest && dmax )
	{
		dmax--;
		DWORD ncpy  =  slen < dmax ? slen : dmax;
		if(   ncpy  && sorc ) memcpy(dest,  sorc, ncpy*sizeof(char));
		dest [ncpy] =  '\0';
	}

	return dest;
}

// ----------------------------------------------------------------------------
inline wchar_t* tcsmaxcpy(wchar_t* dest, const wchar_t* sorc, DWORD slen, DWORD dmax)
{
	if( dest && dmax )
	{
		dmax--;
		DWORD ncpy  =  slen < dmax ? slen : dmax;
		if(   ncpy  && sorc ) memcpy(dest,  sorc, ncpy*sizeof(wchar_t));
		dest [ncpy] = L'\0';
	}

	return dest;
}

// ----------------------------------------------------------------------------
char* toHex(char* str, const BYTE* chr, size_t size)
{
	if( str )
	{
		str[0] = '\0';

		if( chr && size )
		{
			str[size*2] = '\0';
			size_t nyb  =   0;

			while( size-- )
			{
				BYTE byte      = *chr;
				     str[nyb]  = byte >>  4;
				if(  str[nyb]  < 10 )
					 str[nyb] += '0';
				else str[nyb] += 'A'  -  10;
				nyb++;
				     str[nyb]  = byte &  15;
				if(  str[nyb]  < 10 )
					 str[nyb] += '0';
				else str[nyb] += 'A'  -  10;
				nyb++;
				chr++;
			}
		}
	}

	return str;
}

}; // namespace str

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace utl
{
#ifdef TLSBYPASS
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// make sure calls are made when/where appropriate
// as there's no guarding against out-of-sequence use

template <class T>
	class ThreadLocalStorage
{
public:
	ThreadLocalStorage(int _size=0, DWORD _defval=0)
	{
		index  =  TlsAlloc();
		size   = _size;
		defval =  UlongToPtr(_defval);
	};

	~ThreadLocalStorage()
	{
		TlsFree(index);
	};

	void  Init  (const T v) const { Set(v); };
	void  DeInit(const T v) const { Set(v); };

	  operator T()    const { LPVOID v = Get();  return (T)PtrToUlong(v);  };
	T operator =(const T v) {            Set(v); return *this; };
	T operator++(int) const {            Set((((int)PtrToUlong(Get()))+1)); return *this; };
	T operator--(int) const {            Set((((int)PtrToUlong(Get()))-1)); return *this; };

	DWORD Index ()          { return index; };

private:
	LPVOID Get() const
	{
		DWORD  ec = GetLastError();
		LPVOID v  = TlsGetValue(index);

		if( size && !v )
		{
			v = new BYTE[size];
			*(BYTE*)v = 0;
			TlsSetValue(index, v);
		}

		if( v == 0 && GetLastError() != NO_ERROR )
			v =  defval;

		SetLastError(ec);
		return v;
	};

	void Set(T v) const
	{
		DWORD ec = GetLastError();
//		TlsSetValue(index, UlongToPtr(v));
		TlsSetValue(index, (void*)v);
		SetLastError(ec);
	};

	DWORD  index;
	int    size;
	LPVOID defval;
};
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class CritSect
{
public:
//	 CritSect() { InitializeCriticalSection(&cs); }
	 CritSect() { InitializeCriticalSectionAndSpinCount(&cs, 4000); }
	~CritSect() { DeleteCriticalSection    (&cs); }

	inline void Lock()
	{
//		EnterCriticalSection(&cs);

		int     maxTry = 1000;
		while( !TryEnterCriticalSection(&cs) )
		{
			if( --maxTry > 0 )
				Sleep(30);
		}

		if( maxTry <= 0 )
		{
//			EnterCriticalSection(&cs);

			bool error;
			ShowErrorMsg("An unrecoverable deadlock has occurred.", NULL, false, error);

			ExitProcess(1);
		}
	}

	inline void Unlock()
	{
		LeaveCriticalSection(&cs);
	}

private:
	CRITICAL_SECTION cs;
};
/*
// ----------------------------------------------------------------------------
class SpinLock
{
public:
	SpinLock() { lock = 0; }

//	inline void Lock()   { while( InterlockedExchange(&lock, 1) != 0 ) Sleep(0); }
	inline void Lock()   { while( InterlockedExchange(&lock, 1) != 0 ) SwitchToThread(); }
	inline void Unlock() {        InterlockedExchange(&lock, 0); }

private:
	LONG lock;
};*/

// ----------------------------------------------------------------------------
class Mutex
{
public:
	Mutex()
	{
		hMutex = 0;
		uses   = 0;
	}

	~Mutex()
	{
		Destroy();
	}

	inline void Create(LPCSTR  name)
	{
		if( hMutex == 0 )
			hMutex =  CreateMutexA(0, FALSE, name);
		uses = 0;
	}

	inline void Create(LPCWSTR name)
	{
		if( hMutex == 0 )
			hMutex =  CreateMutexW(0, FALSE, name);
		uses = 0;
	}

	inline void Destroy()
	{
		if( hMutex )
		{
			ext::CloseHandle(hMutex);
			hMutex = 0;
			uses   = 0;
		}
	}

	inline void Lock()
	{
		if( hMutex && !uses )
			WaitForSingleObject(hMutex, INFINITE);
		uses++;
	}

	inline void Unlock()
	{
		uses--;
		if( hMutex && !uses )
			ReleaseMutex(hMutex);
	}

private:
	HANDLE hMutex;
	DWORD  uses;
};

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class bfile
{
public:
	bfile() {};
//	virtual bool open (LPCSTR  path) { return false; };
//	virtual bool open (LPCWSTR path) { return false; };
	virtual bool open (LPCSTR  path,   bool read, bool write) { return false; };
	virtual bool open (LPCWSTR path,   bool read, bool write) { return false; };
	virtual bool read (LPVOID  buffer, UINT size) { return false; };
	virtual bool gets (LPSTR   string, UINT size) { return false; };
	virtual bool gets (LPWSTR  string, UINT size) { return false; };
	virtual bool write(LPCVOID buffer, UINT size) { return false; }
	virtual UINT curpos() const { return 0; };
	virtual void close () {};
};

// read  write
// -----------
// true  true  - open for read+write after truncate
// true  false - open for read - file must exist
// false true  - open for write after truncate
// false false - open for read+write

// ----------------------------------------------------------------------------
class ffile : public bfile
{
public:
	ffile() { pFile = 0; };

//	bool open(LPCSTR path)
	bool open(LPCSTR path, bool read, bool write)
	{
		char*   mode = read ? (write ? "w+b" : "rb") : (write ? "wb" : "r+b");
//		pFile = fopen(path, "rb");
		pFile = fopen(path, mode);
//		if( pFile ) setvbuf(pFile, 0, _IOFBF, 32766);
		if( pFile ) setvbuf(pFile, 0, _IOFBF, 16384);
		return pFile != 0;
	}

//	bool open(LPCWSTR path)
	bool open(LPCWSTR path, bool read, bool write)
	{
		wchar_t* mode = read ? (write ? L"w+b" : L"rb") : (write ? L"wb" : L"r+b");
//		pFile = _wfopen(path, L"rb");
		pFile = _wfopen(path, mode);
//		if( pFile ) setvbuf(pFile, 0, _IOFBF, 32766);
		if( pFile ) setvbuf(pFile, 0, _IOFBF, 16384);
		return pFile != 0;
	}

	bool read(LPVOID buffer, UINT size)
	{
		return fread(buffer, size, 1, pFile) == (size_t)size;
	}

	bool gets(LPSTR string, UINT size)
	{
		return fgets(string, size, pFile) == string;
	}

	bool gets(LPWSTR string, UINT size)
	{
		return fgetws(string, size, pFile) == string;
	}

	bool write(LPCVOID buffer, UINT size)
	{
		return fwrite(buffer, size, 1, pFile) == (size_t)size;
	}

	UINT curpos() const { fpos_t ret = 0; fgetpos(pFile, &ret); return (UINT)ret; }

	void close()
	{
		if( pFile )
			fclose(pFile);
		pFile = NULL;
	}

private:
	FILE* pFile;
};

//#define MINREGMAPSZ (1024*128) // taken from JPE Loader - replace with stored-in-map max get

// ----------------------------------------------------------------------------
class mfile : public bfile
{
public:
	mfile() { reset(); };

//	bool open(LPCSTR path)
	bool open(LPCSTR path, bool read, bool write)
	{
//		hMap  = OpenFileMappingA(FILE_MAP_READ, FALSE, path);
//		pData = ext::MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
		bool    trunc  = read &  write || !read && write;
		DWORD   access = read ? (write ?   FILE_MAP_READ | FILE_MAP_WRITE : FILE_MAP_READ) : (write ? FILE_MAP_WRITE : FILE_MAP_READ | FILE_MAP_WRITE);
		hMap  = OpenFileMappingA(access, FALSE, path);
		pData = ext::MapViewOfFile(hMap, access, 0, 0, 0);
		size  = pData ? *(UINT*)pData : 0;
		pos   = pData ? sizeof(UINT)  : 0;
		left  = size;

//		if( write && size < MINREGMAPSZ && pData )
//			left  =  size = MINREGMAPSZ;

		#ifdef _LOGBUILD
		CHAR      msg[1024];
		_snprintf(msg, SIZEOF(msg), "mfile::open - opened & view mapped file=\"%s\"", path);
		LogToIni (msg, true);
		_snprintf(msg, SIZEOF(msg), "              file size=%d", size);
		LogToIni (msg, true);
		#endif

		return pData != 0;
	}

//	bool open(LPCWSTR path)
	bool open(LPCWSTR path, bool read, bool write)
	{
//		hMap  = OpenFileMappingW(FILE_MAP_READ, FALSE, path);
//		pData = ext::MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
		bool    trunc  = read &  write || !read && write;
		DWORD   access = read ? (write ?   FILE_MAP_READ | FILE_MAP_WRITE : FILE_MAP_READ) : (write ? FILE_MAP_WRITE : FILE_MAP_READ | FILE_MAP_WRITE);
		hMap  = OpenFileMappingW(access, FALSE, path);
		pData = ext::MapViewOfFile(hMap, access, 0, 0, 0);
		size  = pData ? *(UINT*)pData : 0;
		pos   = pData ? sizeof(UINT)  : 0;
		left  = size;

//		if( write && size < MINREGMAPSZ && pData )
//			left  =  size = MINREGMAPSZ;

		#ifdef _LOGBUILD
		WCHAR      msg[1024];
		_snwprintf(msg, SIZEOF(msg), L"mfile::open - opened & view mapped file=\"%s\"", path);
		LogToIni  (msg, true);
		_snwprintf(msg, SIZEOF(msg), L"              file size=%d", size);
		LogToIni  (msg, true);
		#endif

		return pData != 0;
	}

	UINT length() { return size; }

	bool read(LPVOID buffer, UINT want)
	{
		bool done = left < 1;
		UINT used = done ? left : (want < left ? want : left);

//		#ifdef _LOGBUILD
//		CHAR      msg[1024];
//		_snprintf(msg, SIZEOF(msg), "mfile::read - size=%d, pos=%d, left=%d, want=%d, used=%d, done=%s",
//				  size, pos, left, want, used, done ? "yes" : "no");
//		LogToIni (msg, false);
//		#endif

		if( used )
			memcpy(buffer, (BYTE*)pData+pos, used);

		pos  += used;
		left -= used;

		return !done;
	}

	bool gets(LPSTR string, UINT want)
	{
		UINT eol  = str::strneol((const char*)pData+pos, left);
		bool done = left < 1;
		UINT used = done ? left : (want < eol ? want : eol);

//		#ifdef _LOGBUILD
//		CHAR      msg[1024];
//		_snprintf(msg, SIZEOF(msg), "mfile::gets - size=%d, pos=%d, left=%d, want=%d, eol=%d, used=%d, done=%s",
//				  size, pos, left, want, eol, used, done ? "yes" : "no");
//		LogToIni (msg, false);
//		#endif

		if( used )
			memcpy(string, (const char*)pData+pos, used);

		*(string+used) = '\0';

		pos  += used;
		left -= used;

		return !done;
	}

	bool gets(LPWSTR string, UINT want)
	{
		UINT eol  = str::wcsneol((const wchar_t*)pData+pos, left);
		bool done = left < 1;
		UINT used = done ? left : (want < eol ? want : eol);

//		#ifdef _LOGBUILD
//		CHAR      msg[1024];
//		_snprintf(msg, SIZEOF(msg), "mfile::gets - size=%d, pos=%d, left=%d, want=%d, eol=%d, used=%d, done=%s",
//				  size, pos, left, want, eol, used, done ? "yes" : "no");
//		LogToIni (msg, false);
//		#endif

		if( used )
			memcpy(string, (const wchar_t*)pData+pos, used);

		*(string+used) = L'\0';

		pos  += used;
		left -= used;

		return !done;
	}

	bool write(LPCVOID buffer, UINT want)
	{
//		bool done = left < 1;
//		UINT used = done ? left : (want < left ? want : left);
		UINT used = want;
//
//		if( used )
			memcpy((BYTE*)pData+pos, buffer, used);

		pos  += used;
//		left -= used;

		if( size < (pos - sizeof(UINT)) )
			size =  pos - sizeof(UINT);

//		return !done;
		return true;
	}

	void updateSize() const { *(UINT*)pData = size; }

	UINT curpos() const { return pos; }

	void close()
	{
		if( pData )
			ext::UnmapViewOfFile(pData);

		if( hMap )
			ext::CloseHandle(hMap);

		reset();
	}

private:
	void reset() { hMap = 0; pData = 0; size = pos = left = 0; };

	HANDLE hMap;
	LPVOID pData;
	UINT   size;
	UINT   pos;
	UINT   left;
};

} // namespace utl

/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HMODULE myGetCallingModule(DWORD callerAddr);

// ----------------------------------------------------------------------------
fnline HMODULE HookLibGetCaller()
{
	DWORD retAddr;

	__asm push [ebp+4]
	__asm pop  retAddr

	return myGetCallingModule(retAddr);
}

// ----------------------------------------------------------------------------
bool me32Greater(MODULEENTRY32& me1, MODULEENTRY32& me2)
{
	return me1.modBaseAddr < me2.modBaseAddr;
}

// ----------------------------------------------------------------------------
HMODULE myGetCallingModule(DWORD callerAddr)
{
	{
		CHAR    msg[1024];
		_snprintf(msg, SIZEOF(msg), "myGetCallingModule: ENTRY - callerAddr=%8.8lx", callerAddr);
		OutputDebugStringA(msg);
	}

	static std::vector<MODULEENTRY32> me32list;

	HMODULE hModule = 0;

	for( std::vector<MODULEENTRY32>::iterator it = me32list.begin(); it != me32list.end(); ++it )
	{
		if( (BYTE*)callerAddr >= it->modBaseAddr &&
			(BYTE*)callerAddr <= it->modBaseAddr+it->modBaseSize )
		{
			{
				CHAR    msg[1024];
				_snprintf(msg, SIZEOF(msg), "\tModule=", it->szModule);
				OutputDebugStringA(msg);
			}

			hModule = it->hModule;
			break;
		}
	}

	if( hModule == 0 )
	{
		MODULEENTRY32              me32;
		me32.dwSize   = sizeof(MODULEENTRY32);
		HANDLE hmSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
		bool   gotmod = hmSnap != (HANDLE)-1 && Module32First(hmSnap, &me32) == TRUE;

		me32list.clear();

		while( gotmod )
		{
			me32list.push_back(me32);
			gotmod = Module32Next(hmSnap, &me32) == TRUE;
		}

		if( hmSnap != (HANDLE)-1 )
			ext::CloseHandle(hmSnap);

		std::sort(me32list.begin(), me32list.end(), me32Greater);

		{
			for( std::vector<MODULEENTRY32>::iterator it = me32list.begin(); it != me32list.end(); ++it )
			{
				CHAR    msg[1024];
				_snprintf(msg, SIZEOF(msg), "\tModule beg=%8.8lx, end=%8.8lx, name=%s",
					(DWORD)it->modBaseAddr, (DWORD)it->modBaseAddr+me32.modBaseSize, it->szModule);
				OutputDebugStringA(msg);
			}
		}

		for( std::vector<MODULEENTRY32>::iterator it = me32list.begin(); it != me32list.end(); ++it )
		{
			if( (BYTE*)callerAddr >= it->modBaseAddr &&
				(BYTE*)callerAddr <= it->modBaseAddr+it->modBaseSize )
			{
				{
					CHAR    msg[1024];
					_snprintf(msg, SIZEOF(msg), "\tModule=", it->szModule);
					OutputDebugStringA(msg);
				}

				hModule = it->hModule;
				break;
			}
		}
	}

	return hModule;
}*/
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef struct STACK_FRAME
{
    STACK_FRAME* ebp;          //address of the calling function frame
    PBYTE        retAddr;      //return address
    DWORD        param[0];     //parameter list - could be empty
} STACK_FRAME,  *PSTACK_FRAME;*/
/*
//fnline void GetCaller(void* param=0)
fnline void GetCaller()
{
	if( gModGetCaller )
	{
		LPVOID*  ppvSp;
		_asm mov ppvSp, ebp;
//		PSTACK_FRAME pSF = (PSTACK_FRAME)&param - 1;
//		PSTACK_FRAME pSF = (PSTACK_FRAME)ppvSp;
		MEMORY_BASIC_INFORMATION mbi;
		HMODULE                  hModule = 0;
		if( VirtualQuery(ppvSp[1], &mbi, sizeof(mbi)) )
//		if( VirtualQuery((LPCVOID)pSF->ebp, &mbi, sizeof(mbi)) )
//		if( VirtualQuery((LPCVOID)pSF->retAddr, &mbi, sizeof(mbi)) )
		{
			hModule = (HMODULE)mbi.AllocationBase;
		}

		SetCaller(hModule);
	}
};*/
/*
// ----------------------------------------------------------------------------
inline HMODULE __stdcall myGetCallingModule()
{
	// doesn't work yet - always returns the jauntePE.dll module handle

	LPVOID*  ppvSp;
	_asm mov ppvSp, ebp; // need the stack base to access the return address

	// get the module containing the return address via its region base address

	MEMORY_BASIC_INFORMATION mbi;
	HMODULE                  hModule = 0;

	if( VirtualQuery(ppvSp[1], &mbi, sizeof(mbi)) )
		hModule = (HMODULE)mbi.AllocationBase;

	return hModule;
}*/

#ifdef BASICLOG
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// taken from http://support.microsoft.com/kb/q118626/ and reworked
// ----------------------------------------------------------------------------
bool IAmAdmin(bool onNT)
{
	const DWORD ACCESS_READ  = 1;
	const DWORD ACCESS_WRITE = 2;
	const DWORD ACCESS_TOKEN = TOKEN_DUPLICATE | TOKEN_QUERY;

	BOOL                 ret       = onNT ? FALSE : TRUE;
	PACL                 pACL      = 0;
	PSID                 pSidAdmin = 0;
	HANDLE               hToken    = 0;
	HANDLE               hImposter = 0;
	PSECURITY_DESCRIPTOR pSDAdmin  = 0;

	while( onNT ) // so we don't have to use gotos, nested ifs, SEH, or C++ exception handling
	{
		if( !OpenThreadToken(GetCurrentThread(), ACCESS_TOKEN, TRUE, &hToken) )
		{
			if( GetLastError() != ERROR_NO_TOKEN ) break;
			if( !OpenProcessToken(GetCurrentProcess(), ACCESS_TOKEN, &hToken) ) break;
		}

		SID_IDENTIFIER_AUTHORITY sysSidAuth = SECURITY_NT_AUTHORITY;

		if( !DuplicateToken(hToken, SecurityImpersonation, &hImposter) ) break;
		if( !AllocateAndInitializeSid(&sysSidAuth, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &pSidAdmin) ) break;

		pSDAdmin = (PSECURITY_DESCRIPTOR)LocalAlloc(LPTR, SECURITY_DESCRIPTOR_MIN_LENGTH);

		if( pSDAdmin == 0 ) break;
		if( !InitializeSecurityDescriptor(pSDAdmin, SECURITY_DESCRIPTOR_REVISION) ) break;

		DWORD aclSize = sizeof(ACL) + sizeof(ACCESS_ALLOWED_ACE) + GetLengthSid(pSidAdmin) - sizeof(DWORD);
		pACL          = (PACL)LocalAlloc(LPTR, aclSize);

		if( pACL == 0 ) break;
		if( !InitializeAcl(pACL, aclSize, ACL_REVISION2) ) break;

		DWORD am = ACCESS_READ | ACCESS_WRITE;

		if( !AddAccessAllowedAce(pACL, ACL_REVISION2, am, pSidAdmin) ) break;
		if( !SetSecurityDescriptorDacl(pSDAdmin, TRUE, pACL, FALSE) )  break;

		SetSecurityDescriptorGroup(pSDAdmin, pSidAdmin, FALSE);
		SetSecurityDescriptorOwner(pSDAdmin, pSidAdmin, FALSE);

		if( !IsValidSecurityDescriptor(pSDAdmin) ) break;

		PRIVILEGE_SET   ps;
		GENERIC_MAPPING gm;
		DWORD           ad = ACCESS_READ,  psSize = sizeof(ps), stat;

		gm.GenericRead     = ACCESS_READ;
		gm.GenericWrite    = ACCESS_WRITE;
		gm.GenericExecute  = 0;
		gm.GenericAll      = ACCESS_READ | ACCESS_WRITE;

		if( !AccessCheck(pSDAdmin, hImposter, ad, &gm, &ps, &psSize, &stat, &ret) )
			ret = FALSE;

		break;
	}

	if( pACL )      LocalFree(pACL);
	if( pSDAdmin )  LocalFree(pSDAdmin);
	if( pSidAdmin ) FreeSid(pSidAdmin);
	if( hImposter ) ext::CloseHandle(hImposter);
	if( hToken )    ext::CloseHandle(hToken);

	return ret == TRUE;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
// taken from MSDN's "Converting a Binary SID to String Format" and reworked
// ----------------------------------------------------------------------------
astring GetSidStr(PSID pSid);

// ----------------------------------------------------------------------------
astring GetUserSidStr()
{
	BYTE         sid[1024];
	char         cun[1024], rdn[1024];
	DWORD        cunsz = SIZEOF(cun), sidsz = SIZEOF(sid), rdnsz = SIZEOF(rdn);
	SID_NAME_USE snu   = SidTypeUnknown;

	bool okay1 = GetUserNameA(cun, &cunsz) == TRUE;
	bool okay2 = LookupAccountNameA(0, cun, &sid, &sidsz, rdn, &rdnsz, &snu) == TRUE;
	if(  okay1 && okay2 ) return GetSidStr(&sid);
	return "";
}

// ----------------------------------------------------------------------------
astring GetSidStr(PSID pSid)
{
	if( !IsValidSid(pSid) ) return "";

	char                      str[32];
	PSID_IDENTIFIER_AUTHORITY pSIA        =  GetSidIdentifierAuthority(pSid);
	DWORD                     numSubAuths = *GetSidSubAuthorityCount  (pSid);

	_snprintf(str, SIZEOF(str), "S-%lu-", (DWORD)SID_REVISION);
	astring   ret = str;

	if( !pSIA->Value[0] && !pSIA->Value[1] )
	{
		_snprintf(str, SIZEOF(str), "%lu",
				 (ULONG)(pSIA->Value[5] <<  0) + (ULONG)(pSIA->Value[4] <<  8) +
				 (ULONG)(pSIA->Value[3] << 16) + (ULONG)(pSIA->Value[2] << 24));
	}
	else
	{
		_snprintf(str, SIZEOF(str), "0x%02hx%02hx%02hx%02hx%02hx%02hx",
				 (USHORT)pSIA->Value[0], (USHORT)pSIA->Value[1], (USHORT)pSIA->Value[2],
				 (USHORT)pSIA->Value[3], (USHORT)pSIA->Value[4], (USHORT)pSIA->Value[5]);
	}

	ret += str;

	for( DWORD ssa = 0; ssa < numSubAuths; ssa++ )
	{
		_snprintf(str, SIZEOF(str), "-%lu", *GetSidSubAuthority(pSid, ssa));
		ret +=    str;
	}

	return ret;
}

#endif // BASICLOG

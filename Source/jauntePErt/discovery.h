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

// Code for the system registry and file system usage discovery functionality
// of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace dsc
{
#ifdef DISCOVER

	void Init();

#ifdef _JPEANSI
	void Stat(int stat, DWORD pid=0, LPCSTR  dpath=NULL, LPCSTR  lpath=NULL);
#else
	void Stat(int stat, DWORD pid=0, LPCWSTR dpath=NULL, LPCWSTR lpath=NULL);
#endif

	inline void Load(DWORD pid);
	inline void Exec();
	inline void Exit();

	void KeyPath(LPCSTR  path, BYTE type);
	void KeyPath(LPCWSTR path, BYTE type);

#ifdef _JPEANSI
	DWORD LogUse(DWORD hash, LPCSTR  path, LPCSTR func, BYTE type, BYTE action, bool redir, BYTE valtyp, LPCSTR  valnam, CONST BYTE* valval, DWORD valsiz, bool before, bool ansi=true);
	DWORD LogUse(DWORD hash, LPCWSTR path, LPCSTR func, BYTE type, BYTE action, bool redir, BYTE valtyp, LPCWSTR valnam, CONST BYTE* valval, DWORD valsiz, bool before);
#else
	DWORD LogUse(DWORD hash, LPCWSTR path, LPCSTR func, BYTE type, BYTE action, bool redir, BYTE valtyp, LPCWSTR valnam, CONST BYTE* valval, DWORD valsiz, bool before, bool ansi=false);
	DWORD LogUse(DWORD hash, LPCSTR  path, LPCSTR func, BYTE type, BYTE action, bool redir, BYTE valtyp, LPCSTR  valnam, CONST BYTE* valval, DWORD valsiz, bool before);
#endif

	void SetHasChild();
	void DumpLog();

#else  // DISCOVER

	inline void Init() {}
	inline void Stat(int stat, DWORD pid=0, LPCSTR dpath=NULL, LPCSTR lpath=NULL) {}
	inline void Load(DWORD pid) {}
	inline void Exec() {}
	inline void Exit() {}

	inline void KeyPath(LPCSTR  path, BYTE type) {}
	inline void KeyPath(LPCWSTR path, BYTE type) {}

	inline void LogUse(LPCSTR  path, LPCSTR func, BYTE type, BYTE action, bool redir) {}
	inline void LogUse(LPCWSTR path, LPCSTR func, BYTE type, BYTE action, bool redir) {}

	inline void SetHasChild() {}
	inline void DumpLog() {}

#endif // DISCOVER

} // namespace dsc

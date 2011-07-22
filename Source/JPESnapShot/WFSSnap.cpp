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
#include <shlobj.h>
#include "system.h"

#define  wchar                      WCHAR
#define  cwstring             const wstring
typedef  array<wstring>             wstrings;
typedef  array<wstring>::iterator   wstringIt;
typedef  array<wstring>::citerator cwstringIt;
#define  cwstrings            const wstrings

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace wfssnap
{

// ----------------------------------------------------------------------------
enum estrs
{
	eDirAdds=0,
	eFileAdds,
	eDirMods,
	eFileMods,
	eDirDels,
	eFileDels,
	eMaxStrs
};

// ----------------------------------------------------------------------------
//#define _WFSSET // slower than properly sized and sorted vector

#ifdef  _WFSSET
#include <set>
#define  stdset                  std::set
#define  wfscon                  stdset
#else
#define  wfscon                  array
#endif

// ----------------------------------------------------------------------------
struct wfad
{
	wstring                      name;
	WIN32_FILE_ATTRIBUTE_DATA    fad;
	wfscon<wfad>*                subs;
};

#define cwfad              const wfad
typedef wfscon<wfad>             wfads;
typedef wfscon<wfad>::iterator   wfadIt;
typedef wfscon<wfad>::citerator cwfadIt;

// ----------------------------------------------------------------------------
void   Init(wstrings& folders);
void   Collapse(wstrings& folders);
void   Debug(cwstrings& folders, LPCWSTR hdr);
void   Dump(wfads& nfos);
void   Shot(cwstrings& folders, wfads& nfos, DWORD& td, DWORD& dt, DWORD& ft);
size_t Comp(wfads& bef, wfads& aft, wstrings* strs, cwstring& befp, cwstring& aftp);

}; // wfssnap namespace

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
wstring BuildMessage(LPCWSTR label, cwstrings& strs, size_t div=1);

// ----------------------------------------------------------------------------
wstring WFSSnapshot(HWND hWnd, int mode)
{
	static wstrings       folders;
	static wfssnap::wfads nfos[2];
	static wstring        msgs[4];
	static wstrings       strs[wfssnap::eMaxStrs];

	if( mode == 0 )
	{
		wfssnap::Init    (folders);
		wfssnap::Debug   (folders, L"\nSpecial Folders (ALL)\n");
		wfssnap::Collapse(folders);
		wfssnap::Debug   (folders, L"\nSpecial Folders (COLLAPSED)\n");
	}

	if( mode <  1 || mode >  4 ) return L"";
	if( mode == 1 || mode == 2 )
	{
		DWORD td, dt, ft;
		wfssnap::Dump(nfos[mode-1]);
		wfssnap::Shot(folders, nfos[mode-1], td, dt, ft);

		msgs[mode-1]  = L"";
		msgs[mode-1] += mode == 1  ? L"1st WFS snapshot - " : L"2nd WFS snapshot - ";
		msgs[mode-1] += L"Time: "  + IntToStr(td, 5) + L" (ms), ";
		msgs[mode-1] += L"Dirs: "  + IntToStr(dt, 6) + L", ";
		msgs[mode-1] += L"Files: " + IntToStr(ft, 6);

		if( mode == 1 ) msgs[1] = L"";
		msgs[2] = msgs[3] = L"";
	}
	else
	if( mode == 3 )
	{
		size_t chgs = wfssnap::Comp(nfos[0], nfos[1], strs, L"", L"");

		wfssnap::Dump(nfos[0]);
		wfssnap::Dump(nfos[1]);

		msgs[mode-1] = L"";
		msgs[3]      = L"";

		if( chgs )
			msgs[mode-1] += L"\nWFS changes recorded: " + IntToStr(chgs) + L"\n";
		else
			msgs[mode-1] += L"\nNo WFS changes recorded.\n";

		LPCWSTR lbls[] = { L"Dirs added: ",    L"Files added: ",
						   L"Dirs modified: ", L"Files modified: ",
						   L"Dirs deleted: ",  L"Files deleted: " };
		int     divs[] = { 1, 1, 1, 1, 1, 1 };

		for( size_t s = 0; s < SIZEOF(strs); s++ )
		{
			msgs[mode-1] += BuildMessage(lbls[s], strs[s], divs[s]);
			strs[s].clear();
		}
	}
	else
	if( mode == 4 )
	{
		wfssnap::Dump(nfos[0]);
		wfssnap::Dump(nfos[1]);

		for( size_t s = 0; s < SIZEOF(strs); s++ )
			strs[s].clear();

		msgs[0] = msgs[1] = msgs[2] = L"";
		msgs[3] = L"WFS snapshots cleared.";
	}
	else
	if( mode == 5 )
	{
		wfssnap::Dump(nfos[1]);

		for( size_t s = 0; s < SIZEOF(strs); s++ )
			strs[s].clear();

		msgs[0] = msgs[1] = msgs[2] = L"";
		msgs[3] = L"WFS snapshot 2 (only) cleared.";
	}

	wstring fmsg;

	for( int m = 0; m < mode; m++ )
		fmsg += msgs[m] + (msgs[m].size() ? L"\n" : L"");

	return  fmsg;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace wfssnap
{

// ----------------------------------------------------------------------------
bool wfadLessThan(cwfad& p1, cwfad& p2)
{
	return p1.name < p2.name;
}

// ----------------------------------------------------------------------------
wstring wfadName(cwstring& dp, cwfad& p)
{
	static cwstring s = L"\\", e = L"";
	return dp + (dp.size() ? s : e) + p.name;
}

// ----------------------------------------------------------------------------
void wfadsSort(wfads& p)
{
	std::sort(p.begin(), p.end(), wfadLessThan);
}

// ----------------------------------------------------------------------------
void Init(wstrings& folders)
{
	wchar path[MAX_PATH];

	for( int f = 0; f < 256; f++ )
	{
		if( SHGetSpecialFolderPathW(NULL, path, f, FALSE) )
		{
			folders.push_back(path);
		}
	}

	std::sort(folders.begin(), folders.end());
}

// ----------------------------------------------------------------------------
void Collapse(wstrings& folders)
{
	wstrings  rems;
	wstringIt f1It = folders.begin(), efIt = folders.end(), ef1It = efIt, f2It;

	--ef1It;

	for( ; f1It != ef1It; ++f1It )
	{
		if( std::find(rems.begin(), rems.end(), *f1It) == rems.end() )
		{
			f2It = f1It; ++f2It;

			while( f2It != efIt )
			{
				if( f2It->size() > f1It->size() &&
					_wcsnicmp(f2It->c_str(), f1It->c_str(), f1It->size()) == 0 )
				{
					rems.push_back(*f2It);
				}

				++f2It;
			}
		}
	}

	f1It = rems.begin(), ef1It = rems.end();

	for( ; f1It != ef1It; ++f1It )
	{
		f2It = std::find(folders.begin(), folders.end(), *f1It);

		if( f2It != folders.end() )
			folders.erase(f2It);
	}
}

#ifdef _DEBUG
// ----------------------------------------------------------------------------
void Debug(cwstrings& folders, LPCWSTR hdr)
{
	cwstringIt fIt = folders.begin(), fEIt = folders.end();
	 wstring   msg;

	OutputDebugStringW(hdr);

	for( ; fIt != fEIt; ++fIt )
	{
		msg = *fIt + L"\n";
		OutputDebugStringW(msg.c_str());
	}
}
#else
// ----------------------------------------------------------------------------
void Debug(cwstrings& folders, LPCWSTR hdr) {}
#endif

// ----------------------------------------------------------------------------
void Dump(wfads& nfos)
{
	for( wfadIt fIt = nfos.begin(); fIt != nfos.end(); ++fIt )
	{
		if( fIt->subs )
		{
			Dump (*fIt->subs);
			delete fIt->subs;
		}
	}

	nfos.clear();
}

// ----------------------------------------------------------------------------
void Shot(cwstring& dir, wfads& nfos, DWORD& dt, DWORD& ft)
{
	wfad             fi;
	WIN32_FIND_DATAW wfd;
	array<size_t>    subs;
	wstring          mask  = wstring(dir) + L"\\*.*";
	LPCWSTR          finds = mask.c_str();
	HANDLE           hFind = FindFirstFileW(finds, &wfd);
	bool             okay  = hFind != INVALID_HANDLE_VALUE;
	DWORD            tt    = 0;

	while( okay )
	{
		if( wcscmp(wfd.cFileName, L".") && wcscmp(wfd.cFileName, L"..") )
		{
			fi.name                 = wfd.cFileName;
			fi.fad.dwFileAttributes = wfd.dwFileAttributes;
			fi.fad.ftCreationTime   = wfd.ftCreationTime;
			fi.fad.ftLastWriteTime  = wfd.ftLastWriteTime;
			fi.fad.nFileSizeHigh    = wfd.nFileSizeHigh;
			fi.fad.nFileSizeLow     = wfd.nFileSizeLow;
			fi.subs                 = new wfads;
			nfos.push_back(fi);

			if( (wfd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
			{
				subs.push_back(nfos.size()-1);
			}

			tt++;
		}

		okay = FindNextFileW(hFind, &wfd) == TRUE;
	}

	FindClose(hFind);

	dt +=      subs.size();
	ft += tt - subs.size();

	if( subs.size() )
	{
		size_t i;

		for( array<size_t>::iterator iIt = subs.begin(); iIt != subs.end(); ++iIt )
		{
			i = *iIt;
			Shot(dir + L"\\" + nfos[i].name, *nfos[i].subs, dt, ft);
		}
	}
}

// ----------------------------------------------------------------------------
void Shot(cwstrings& folders, wfads& nfos, DWORD& td, DWORD& dt, DWORD& ft)
{
	nfos.reserve(folders.size());

	wfad  fi;
	DWORD tb = GetTickCount();
	td =  dt = ft = 0;

	for( cwstringIt fIt = folders.begin(); fIt != folders.end(); ++fIt )
	{
		if( !GetFileAttributesExW(fIt->c_str(), GetFileExInfoStandard, &fi.fad) ) continue;
		fi.name = *fIt;
		fi.subs = new wfads;
		nfos.push_back(fi);
	}

	dt += nfos.size();

	for( wfadIt iIt = nfos.begin(); iIt != nfos.end(); ++iIt )
	{
		Shot(iIt->name, *iIt->subs, dt, ft);
	}

	td = GetTickCount() - tb;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
size_t compadd(wfadIt& d2It, wfadIt& s2It, wfadIt& es2It, wstrings& diradds, wstrings& fileadds, cwstring& d2p);
size_t compmod(wfadIt& d1It, wfadIt& d2It, wfadIt&  s1It, wfadIt&   es1It,   wfadIt&   s2It, wfadIt& es2It, wstrings* strs, cwstring& d1p, cwstring& d2p);
size_t compdel(wfadIt& d1It, wfadIt& s1It, wfadIt& es1It, wstrings& dirdels, wstrings& filedels, cwstring& d1p);

// ----------------------------------------------------------------------------
size_t Comp(wfads& bef, wfads& aft, wstrings* strs, cwstring& befp, cwstring& aftp)
{
	wfadsSort(bef);
	wfadsSort(aft);

	int     cmp;
	wstring d1p,   d2p;
	wfadIt  s1It,  es1It, s2It, es2It;
	wfadIt  d1It = bef.begin(), ed1It = bef.end();
	wfadIt  d2It = aft.begin(), ed2It = aft.end();
	size_t  chgs = 0;

	while( d1It != ed1It && d2It != ed2It )
	{
		wfadsSort(*d1It->subs);     wfadsSort(*d2It->subs);
		s1It = d1It->subs->begin(); es1It = d1It->subs->end();
		s2It = d2It->subs->begin(); es2It = d2It->subs->end();

		cmp = wcscmp(d1It->name.c_str(), d2It->name.c_str());

		if( cmp  == 0 )    // log modification, if any
			chgs += compmod(d1It, d2It, s1It, es1It, s2It, es2It, strs, befp, aftp);
		else
		if( cmp  <  0 )    // log deletion
			chgs += compdel(d1It, s1It, es1It, strs[eDirDels], strs[eFileDels], befp);
		else               // log addition
			chgs += compadd(d2It, s2It, es2It, strs[eDirAdds], strs[eFileAdds], aftp);
	}

	while( d1It != ed1It ) // log deletions
	{
		wfadsSort(*d1It->subs);
		s1It  =    d1It->subs->begin(); es1It = d1It->subs->end();
		chgs +=    compdel(d1It, s1It,  es1It,  strs[eDirDels], strs[eFileDels], befp);
	}

	while( d2It != ed2It ) // log additions
	{
		wfadsSort(*d2It->subs);
		s2It  =    d2It->subs->begin(); es2It = d2It->subs->end();
		chgs +=    compadd(d2It, s2It, es2It,  strs[eDirAdds], strs[eFileAdds], aftp);
	}

	return chgs;
}

// ----------------------------------------------------------------------------
size_t compadd(wfadIt& d2It, wfadIt& s2It, wfadIt& es2It, wstrings& diradds, wstrings& fileadds, cwstring& d2p)
{
	size_t  chgs = 1;
	wstring pd2  = wfadName(d2p, *d2It);
	wfadIt  ss2It, ses2It;

	if( (d2It->fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
		diradds.push_back(pd2);
	else
		fileadds.push_back(pd2);

	while( s2It != es2It )
	{
		if( (s2It->fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
		{
			if( s2It->subs->size() )
			{
				wfadsSort(*s2It->subs);
				ss2It  =   s2It->subs->begin();
				ses2It =   s2It->subs->end();
				chgs  +=   compadd(s2It, ss2It, ses2It, diradds, fileadds, pd2);
			}
		}
		else
		{
			fileadds.push_back(wfadName(pd2, *s2It));
			chgs++;
			s2It++; // skip to next "after" sub-entry, if any
		}
	}

	d2It++; // skip to next "after" entry, if any

	return chgs;
}

// ----------------------------------------------------------------------------
size_t compmod(wfadIt& d1It, wfadIt& d2It, wfadIt& s1It, wfadIt& es1It, wfadIt& s2It, wfadIt& es2It, wstrings* strs, cwstring& d1p, cwstring& d2p)
{
	size_t  chgs = 0;
	bool    dir1 = (d1It->fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;
	bool    dir2 = (d2It->fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY;
	wstring pd1  = wfadName(d1p, *d1It);
	wstring pd2  = wfadName(d2p, *d2It);

	if( (d1It->fad.ftLastWriteTime.dwLowDateTime  != d2It->fad.ftLastWriteTime.dwLowDateTime)  ||
		(d1It->fad.ftLastWriteTime.dwHighDateTime != d2It->fad.ftLastWriteTime.dwHighDateTime) ||
		(d1It->fad.nFileSizeLow                   != d2It->fad.nFileSizeLow)                   ||
		(d1It->fad.nFileSizeHigh                  != d2It->fad.nFileSizeHigh)                  ||
		(d1It->fad.dwFileAttributes               != d2It->fad.dwFileAttributes)               ||
		(d1It->fad.ftCreationTime.dwLowDateTime   != d2It->fad.ftCreationTime.dwLowDateTime)   ||
		(d1It->fad.ftCreationTime.dwHighDateTime  != d2It->fad.ftCreationTime.dwHighDateTime) )
	{
		if( dir1 == dir2 )
		{
			strs[dir1 ? eDirMods : eFileMods].push_back(pd1);
			chgs++;
		}
		else
		{
			chgs += compdel(d1It, s1It, es1It, strs[eDirDels], strs[eFileDels], pd1);
			chgs += compadd(d2It, s2It, es2It, strs[eDirAdds], strs[eFileAdds], pd2);
		}
	}

	if( dir1 && dir2 )
		chgs += Comp(*d1It->subs, *d2It->subs, strs, pd1, pd2);

	d1It++; // skip to next "before" entry, if any
	d2It++; // skip to next "after"  entry, if any

	return chgs;
}

// ----------------------------------------------------------------------------
size_t compdel(wfadIt& d1It, wfadIt& s1It, wfadIt& es1It, wstrings& dirdels, wstrings& filedels, cwstring& d1p)
{
	size_t  chgs = 1;
	wstring pd1  = wfadName(d1p, *d1It);
	wfadIt  ss1It, ses1It;

	if( (d1It->fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
		dirdels.push_back(pd1);
	else
		filedels.push_back(pd1);

	while( s1It != es1It )
	{
		if( (s1It->fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY )
		{
			if( s1It->subs->size() )
			{
				wfadsSort(*s1It->subs);
				ss1It  =   s1It->subs->begin();
				ses1It =   s1It->subs->end();
				chgs  +=   compdel(s1It, ss1It, ses1It, dirdels, filedels, pd1);
			}
		}
		else
		{
			filedels.push_back(wfadName(pd1, *s1It));
			chgs++;
			s1It++; // skip to next "before" sub-entry, if any
		}
	}

	d1It++; // skip to next "before" entry, if any

	return chgs;
}

}; // wfssnap namespace

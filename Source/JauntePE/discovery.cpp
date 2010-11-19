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
#include "discovery.h"
#include "main.h"
#include "path.h"

#include <shlobj.h>

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace discovery
{

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool JobResults(ctstring& qwikdir, LPCTSTR appname, job& runs, bool getExtra)
{
	run       arun;
	tstrings  sects;
	DWORD     sIni    = 0;
	tstring   inidir  = gRuntime.dir + CHILDDIR + qwikdir +  JPESHPTH;
	tstring   inipath = inidir       + CHILDDIR + appname + _T("_job.ini");
	BYTE*     pIni    = main::ReadFile(inipath, sIni);
	jpeKeyVal jkvs[]  =
	{
		jkvDword, _T("Job"),       &arun.job,
		jkvByte,  _T("Stat"),      &arun.stat,
		jkvDword, _T("Load"),      &arun.load,
		jkvDword, _T("Init"),      &arun.init,
		jkvDword, _T("Start"),     &arun.start,
		jkvDword, _T("Stop"),      &arun.stop,
		jkvTStr,  _T("Discovery"), &arun.dscini,
		jkvTStr,  _T("Log"),       &arun.logini
	};

	runs.clear();

	if( pIni && sIni )
	{
		main::GetIniSects(pIni, sIni, NULL, sects);

		for( tstringIt sIt = sects.begin(); sIt != sects.end(); ++sIt )
		{
			if( sIt->size() > 4 && sIt->substr(0, 4) == _T("PID=") )
			{
				if( arun.pid = _tcstoul(sIt->c_str()+4, NULL, 10) )
				{
					arun.stat   = 0;
					arun.job    = arun.load   = arun.init = arun.start = arun.stop = 0;
					arun.dscini = arun.logini = _T("");

					main::GetIniSectVals(sIt->c_str(), pIni, sIni, NULL, jkvs, SIZEOF(jkvs));

//					if( arun.job == 0 )
//						arun.job =  _tcstoul(sIt->c_str()+sIt->find('-')+1, NULL, 10);

					if( arun.dscini.size() )
						arun.dscini = path::RelPathToAbs(inidir, arun.dscini);

					if( arun.logini.size() )
						arun.logini = path::RelPathToAbs(inidir, arun.logini);

					if( getExtra )
					{
						DWORD sLog = 0;
						BYTE* pLog = main::ReadFile(arun.logini, sLog);

						if( pLog && sLog )
						{
							LPCTSTR lines = (LPCTSTR)pLog;
							int     nLog  = 3;
							tchar*  eol;

							while( nLog-- )
							{
								if( !(eol = _tcsstr(lines, _T("\r\n"))) ) break;
								lines = eol + 2;
							}

							if( nLog == -1 && (eol = _tcsstr(lines, _T("\r\n"))) )
							{
								*eol = _T('\0');
								tstring line = lines;
								tstring strb = _T("Executable:   ");
								tstring stre = _T("(JPE launched & injected)");
								size_t  begp = line.find(strb);
								size_t  endp = line.find(stre);

								if( begp != tstring::npos && endp != tstring::npos &&
									line.size()-begp-strb.size()-stre.size() > 0 )
								{
									arun.apppth = line.substr(begp+strb.size(), line.size()-begp-strb.size()-stre.size());
									size_t bns  = arun.apppth.find_first_not_of(_T(' '));
									size_t ens  = arun.apppth.find_last_not_of (_T(' '));
									if( bns != tstring::npos && ens != tstring::npos && ens >= bns )
										arun.apppth = arun.apppth.substr(bns, ens-bns+1);
								}
							}
						}

						if( pLog )
							delete [] pLog;
					}

					runs.push_back(arun);
				}
			}
		}
	}

	if( pIni )
		delete [] pIni;

	return runs.size() > 0;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void LoadDiscovery(BYTE* pBuff, DWORD fSize,   ctstrings& regexcs, ctstrings& wfsexcs, iniData& discv, captures& warns);
bool CheckRegDiscv(LPCTSTR appname, ctstrings& excludes, const captures& _discvs, captures& _probs);
bool CheckWFSDiscv(LPCTSTR appname, ctstrings& excludes, const captures& _discvs, captures& _probs, bool exctemp);

// ----------------------------------------------------------------------------
bool CheckDiscovery(ctstring& qwikdir, LPCTSTR appname, ctstrings& regexcs, ctstrings& wfsexcs, iniData& discv, captures& probs, bool exctemp)
{
	discv.clear();
	probs.clear();

	job  runs;
//	if( !JobResults(main::QuickDir(), appname, runs) ) return false;
	if( !JobResults(qwikdir, appname, runs, false) ) return false;

	captures warns;

	for( runIt rIt = runs.begin(); rIt != runs.end(); ++rIt )
	{
		if( rIt->dscini.size() && rIt->stat == 3 )
		{
			DWORD sLog = 0;
			BYTE* pLog = main::ReadFile(rIt->dscini, sLog);

			if( pLog )
			{
				if( sLog )
				{
					LoadDiscovery(pLog, sLog, regexcs, wfsexcs, discv, warns);
				}

				delete [] pLog;
			}
		}
	}

	if( !warns.size() ) return false;

	bool   badRegs =  CheckRegDiscv(appname, regexcs, warns, probs);
	bool   badWFSs =  CheckWFSDiscv(appname, wfsexcs, warns, probs, exctemp);

	return badRegs || badWFSs;
}

// ----------------------------------------------------------------------------
void LoadDiscovery(BYTE* pBuff, DWORD fSize, ctstrings& regexcs, ctstrings& wfsexcs, iniData& discv, captures& warns)
{
	iniData   bdscv;
	tstrings  wvals;
	sectValIt vIt, vbIt, veIt;
	iniDataIt dIt, dbIt, deIt;
	bool      fr = false, fw = false, f1 = false, r, w, o;
	size_t    d  = 0,     n1 = 0;

	main::GetIniSectsVals(pBuff, fSize, bdscv);

	dbIt = bdscv.begin();
	deIt = bdscv.end();

	for( dIt = dbIt; dIt != deIt; ++dIt, d++ )
	{
		r = dIt->sect == _T("RegWarns");
		w = dIt->sect == _T("WFSWarns");
		o = dIt->sect == _T("1");

		if( r || w || o )
		{
			if( r || w )
			{
				vbIt = dIt->data.begin();
				veIt = dIt->data.end();

				for( vIt = vbIt; vIt != veIt; ++vIt )
					wvals.push_back(vIt->val);
			}
			else
				n1 = d;

			fr = fr || r;
			fw = fw || w;
			f1 = f1 || o;

			if( fr && fw && f1 ) break;
		}
	}

	capture   capt;
	tstring   key, val;
	tstringIt wIt, wbIt = wvals.begin(), weIt = wvals.end();

	for( wIt = wbIt; wIt != weIt; ++wIt )
	{
		d = n1 + _ttoi(wIt->c_str()) - 1;
		if( d < 0 || d >= bdscv.size() ) continue;

		capt.reset();

		vbIt = bdscv.at(d).data.begin();
		veIt = bdscv.at(d).data.end();

		for( vIt = vbIt; vIt != veIt; ++vIt )
		{
			key = vIt->key;
			val = vIt->val;

			if( key == _T("path")   ) capt.path   = val;
			if( key == _T("full")   ) capt.full   = val;
			if( key == _T("func")   ) capt.func   = val;
			if( key == _T("call")   ) capt.call   = val;
			if( key == _T("type")   ) capt.type   = _ttoi(val.c_str());
			if( key == _T("action") ) capt.action = _ttoi(val.c_str());
			if( key == _T("redir")  ) capt.redir  = val == _T("1");
			if( key == _T("valtyp") ) capt.valtyp = _ttoi(val.c_str());;
			if( key == _T("valnam") ) capt.valnam = val;
			if( key == _T("valbef") ) capt.valbef = val;
			if( key == _T("valaft") ) capt.valaft = val;
		}

		warns.push_back(capt);
	}

	for( dIt = dbIt; dIt != deIt; ++dIt, d++ )
	{
		discv.push_back(*dIt);
	}
}

// ----------------------------------------------------------------------------
bool CheckRegDiscv(LPCTSTR appname, ctstrings& excludes, const captures& _discvs, captures& _probs)
{
	// process system registry discovery entries

	captures probs, discvs;

	for( ccaptureIt dIt = _discvs.begin(); dIt != _discvs.end(); ++dIt )
	{
		if( dIt->type == 0 && !dIt->redir && dIt->action != 1 )
			probs.push_back(*dIt);
	}

	if( !probs.size() ) return false;

	bool xclude;
	int  xlen, plen;

	for( ccaptureIt pIt = probs.begin(); pIt != probs.end(); ++pIt )
	{
		xclude = false;
		plen   = pIt->path.size();

		for( ctstringIt xIt = excludes.begin(); xIt != excludes.end(); ++xIt )
		{
			xlen = xIt->size();

			if( _tcsnicmp(pIt->path.c_str(), xIt->c_str(), xlen) == 0 )
			{
				if( (plen == xlen) ||
					(plen >  xlen  && pIt->path[xlen] == _T('\\')) )
				{
					xclude = true;
					break;
				}
			}
		}

		if( !xclude )
			discvs.push_back(*pIt);
	}

	if( !discvs.size() ) return false;

	ccaptureIt bdIt = discvs.begin();
	ccaptureIt edIt = discvs.end();
	std::sort (bdIt,  edIt);
	edIt = std::unique(bdIt, edIt);

	for( ccaptureIt idIt = bdIt; idIt != edIt; ++idIt )
		_probs.push_back(*idIt);

	return true;
}

// ----------------------------------------------------------------------------
bool CheckWFSMatch(LPCTSTR mpth, int mlen, LPCTSTR dpth, int dlen)
{
	return (_tcsnicmp(dpth, mpth, mlen) == 0) &&
		((dlen == mlen) || (dlen > mlen && dpth[mlen] == _T('\\')));
}

// ----------------------------------------------------------------------------
bool CheckWFSDiscv(LPCTSTR appname, ctstrings& excludes, const captures& _discvs, captures& _probs, bool exctemp)
{
	// process file system discovery entries

	captures probs, discvs;

	int     dlen;
	LPCTSTR dstr;
	tchar   ltmp[MAX_PATH], stmp[MAX_PATH];
	GetTempPath     (SIZEOF(ltmp),        ltmp);
	GetShortPathName(ltmp,  stmp,  SIZEOF(stmp));
	GetLongPathName (stmp,  ltmp,  SIZEOF(ltmp));
	int  ltlen    = _tcslen(ltmp);
	int  stlen    = _tcslen(stmp);
	ltmp[ltlen-1] = _T('\0');
	stmp[stlen-1] = _T('\0');
	ltlen--;
	stlen--;

	for( ccaptureIt dIt = _discvs.begin(); dIt != _discvs.end(); ++dIt )
	{
		if( dIt->type == 1 && !dIt->redir && dIt->action != 1 )
		{
			dlen = dIt->path.size ();
			dstr = dIt->path.c_str();

			if( exctemp )
			{
				if( CheckWFSMatch(ltmp, ltlen, dstr, dlen) ) continue;
				if( CheckWFSMatch(stmp, stlen, dstr, dlen) ) continue;
			}

			probs.push_back(*dIt);
		}
	}

	if( !probs.size() ) return false;

	LPCTSTR pstr, xstr;
	bool    xclud, match;
	tchar   lfold[MAX_PATH], sfold[MAX_PATH];
	int     lflen, sflen, plen, xlen;

	for( int s = 0; s < 256; s++ )
	{
		*lfold = _T('\0');
		*sfold = _T('\0');
		SHGetSpecialFolderPath(NULL, lfold, s, FALSE);

		if( !(*lfold) ) continue;

		GetShortPathName(lfold, sfold, SIZEOF(sfold));
		lflen = _tcslen (lfold);
		sflen = _tcslen (sfold);

		for( captureIt pIt = probs.begin(); pIt != probs.end(); ++pIt )
		{
			xclud  = false;
			plen   = pIt->path.size ();
			pstr   = pIt->path.c_str();
			match  = CheckWFSMatch(lfold, lflen, pstr, plen) ||
					 CheckWFSMatch(sfold, sflen, pstr, plen);

			if( !match ) continue;

			for( ctstringIt xIt = excludes.begin(); xIt != excludes.end(); ++xIt )
			{
				xlen   = xIt->size ();
				xstr   = xIt->c_str();
				xclud  = CheckWFSMatch(xstr, xlen, pstr, plen);
				if( xclud ) break;
			}

			if( !xclud )
			{
				pIt->folder = s;
				discvs.push_back(*pIt);
			}
		}
	}

	if( !discvs.size() ) return false;

	for( ccaptureIt eIt = discvs.begin(); eIt != discvs.end(); ++eIt )
		_probs.push_back(*eIt);

	return true;
}

}; // namespace discovery

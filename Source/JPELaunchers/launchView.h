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
#ifndef _launchView_h_
#define _launchView_h_

#include "frameWork.h"
#include "listView.h"
#include "appList.h"
#include "profile.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
class launchView : public listView
{
public:
	launchView();

	void Init(bool _smallicon, bool _showicon, bool _showlist, bool _showsmall, bool _showtext, bool _showreport, bool _showmenu, bool _showpanel, bool _showscrl);
	void Create(HWND hPar, appList* _pApps, profile* _gpIni, int id, int x, int y, int w, int h);
	void Delete();

	int  Add(LPCTSTR spath, bool grouper);
	void Add(int item, int image, listApp& la, int lParam);
	void Context(HWND hPar, int icon, POINT p, int id) const;
	bool Notify(HWND hPar, WPARAM wParam, LPARAM lParam, int& selRet, bool& launch, bool& discover, bool& build, bool& back);
	void Select(int item) const;
	void Sort();

	void SetDisplayMode(bool _smallicon, bool _showicon, bool _showlist, bool _showsmall, bool _showtext, bool _showreport, bool _showmenu, bool _showpanel, bool _showscrl);

	int  SetIcon(LPCTSTR icoPath, int i, LPCTSTR vol, LPCTSTR ser) const;
	void SetIcon(int item, LPCTSTR icoPath, LPCTSTR vol, LPCTSTR ser);

	bool GetTargetPaths(LPCTSTR tgtPath, LPTSTR appPath, LPTSTR cmdPath);

	void LoadStart();
	void LoadStop ();

	void DisplayGroup(int newGroup);

private:
	static int CALLBACK SortCB(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
	static LRESULT CALLBACK SubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	bool      smallicon;
	bool      showicon;
	bool      showlist;
	bool      showsmall;
	bool      showtext;
	bool      showreport;
	bool      showmenu;
	bool      showpanel;
	bool      showscrl;
	appList*  pApps;
	profile*  gpIni;
	int       selApp;
	bool      loading;
	int       group;

	imageDrag dragIcon;
};

#endif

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
// o make resizable
// o allow text editing
// x allow mouse cursor click to position caret
// o allow selecting?

// ----------------------------------------------------------------------------
#include "hexEdit.h"
#include "resource.h"
#include <windowsX.h> // for GET_X_LPARAM and GET_X_LPARAM
//#include "Locale.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define HEXEDITCLASS _T("HexEditClass")

#ifdef  _UNICODE
#define _ttoupper(x) towupper(x)
#else
#define _ttoupper(x) _toupper(x)
#endif

const int   nc  =  24;      // # of char cols for window
const int   nr  =  13;      // # of char rows for window
const int   xd1 =   8;      // horz spacing for hex  chars
const int   xd2 =  11;      // horz spacing for ansi chars
const int   yd  =  12;      // vert spacing for chars
const int   xb  =   2;      // beginning of hex address
const int   xm  =  45 + xb; // beginning of hex chars
const int   cm  = 250;      // start of ansi chars
const int   cd  =   5;      // ? (not used yet)
const TCHAR dot = _T('.');

static bool     startUp;
static tstring* pRetValue =   NULL;
static HFONT    hHexFont  =   NULL;
static POINT    hexPos    = { 0, 0 };
static int      hexStop   =   0;
static int      hexStart  =   0;
static int      hexLines  =   0;
static int      hexCount  =   0;
static int      hexChar   =   0;
static TCHAR    hexFill   =  _T(' ');
static bool     hexInsert =   false;
static tstring  hexValue;
static bool     hexAdjLen;
static bool     hexView;

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool hexEdit::Init(HWND hDlg, UINT idPlacemat, UINT idControl, tstring* str, bool canAdjLen, bool view, TCHAR fill)
{
	hexAdjLen        = canAdjLen;
	hexView          = view;
	hexFill          = fill;

	WNDCLASSEX wc;
	wc.cbSize        = sizeof(wc);
	wc.style         = CS_DBLCLKS;
	wc.lpfnWndProc   = Proc;
	wc.cbClsExtra    = 0;
	wc.cbWndExtra    = 0;
	wc.hInstance     = (HINSTANCE)GetWindowLong(hDlg, GWL_HINSTANCE);
	wc.hIcon         = NULL;
	wc.hIconSm       = NULL;
	wc.hCursor       = LoadCursor(NULL, IDC_IBEAM);
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
	wc.lpszMenuName  = NULL;
	wc.lpszClassName = HEXEDITCLASS;

	RegisterClassEx(&wc);

	RECT r;
	GetWindowRect(GetDlgItem(hDlg, idPlacemat), &r);
	MapWindowPoints(NULL, hDlg, (POINT*)&r, 2);

	int x = r.left;
	int y = r.top;
	int w = r.right  - r.left;
	int h = r.bottom - r.top;
	int m = GetSystemMetrics(SM_CXEDGE);

	x += m; y += m; w -= m*2; h -= m*2;

	HWND hWnd = CreateWindowEx(WS_EX_NOPARENTNOTIFY, HEXEDITCLASS,
							   NULL, WS_CHILD | WS_GROUP | WS_TABSTOP | WS_VISIBLE | WS_VSCROLL,
							   x, y, w, h, hDlg, (HMENU)idControl, wc.hInstance, str);
	if( hWnd )
	{
		SCROLLINFO si = { sizeof(si), SIF_ALL | SIF_DISABLENOSCROLL, 0, 0, 0, 0, 0 };
		SetScrollInfo(hWnd, SB_VERT, &si, TRUE);

		LOGFONT lf;
		hHexFont = (HFONT)SendDlgItemMessage(hDlg, idPlacemat, WM_GETFONT, 0, 0);
		GetObject(hHexFont, sizeof(lf), &lf);
		hHexFont = CreateFontIndirect  (&lf);

		SetWindowPos(hWnd, GetDlgItem(hDlg, idPlacemat), 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
	}

	return true;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void hexEdit::Caret(HWND hWnd)
{
	DestroyCaret();

	if( hexInsert )
		CreateCaret(hWnd, NULL,  1, 12);
	else
		CreateCaret(hWnd, NULL,  8, 12);

	SetCaretPos(xm - xb + hexPos.x*xd1, hexPos.y*yd);
	ShowCaret(hWnd);
}

// ----------------------------------------------------------------------------
void hexEdit::GetData()
{
	*pRetValue = hexValue;
}

// ----------------------------------------------------------------------------
LRESULT hexEdit::HandleMouseWheel(HWND hWnd, WPARAM wParam, LPARAM lParam, bool checkMP)
{
	if( checkMP )
	{
		POINT mp     = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
		HWND  hWndMP =   WindowFromPoint(mp);

		if( GetWindowThreadProcessId(hWndMP, NULL) == GetCurrentThreadId() )
			hWnd = hWndMP;
	}

	int  z = GET_WHEEL_DELTA_WPARAM(wParam);
	int  n = z / WHEEL_DELTA;
	bool d = n < 0;
	WORD c = d ? SB_LINEDOWN : SB_LINEUP;

	n      = abs(n);

	while( n-- )
		PostMessage(hWnd, WM_VSCROLL, c, 0);

	return 0; // so that the msg does not get propagated to the parent
}

// ----------------------------------------------------------------------------
bool hexEdit::KeyIsDown(UINT keyCode)
{
	return (GetAsyncKeyState(keyCode) & 0x8000) == 0x8000;
}

// ----------------------------------------------------------------------------
void hexEdit::PaintCaret(HDC hDC)
{
//	SetCaretPos(xm - xb + hexPos.x*xd1, hexPos.y*yd);
	int  l = cm + hexPos.x/3*xd2;
	int  t =      hexPos.y  *yd;
	RECT r = { l, t, l+xd2, t+yd };
//	FrameRect (hDC, &r, (HBRUSH)GetStockObject(LTGRAY_BRUSH));
//	FrameRect (hDC, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
//	FrameRect (hDC, &r, (HBRUSH)GetStockObject(GRAY_BRUSH));
//	HPEN    hPen     = CreatePen(PS_SOLID, 0, RGB(0, 0, 255));
//	HGDIOBJ hDCBrush = SelectObject(hDC, (HBRUSH)GetStockObject(NULL_BRUSH));
//	HGDIOBJ hDCPen   = SelectObject(hDC, hPen);
//	Rectangle (hDC, r.left, r.top, r.right, r.bottom);
//	SelectObject(hDC, hDCBrush);
//	SelectObject(hDC, hDCPen);
//	DeleteObject(hPen);
	InvertRect(hDC, &r);
//	DrawFocusRect(hDC, &r);
}

// ----------------------------------------------------------------------------
void hexEdit::Paint(HDC hWC, HWND hWnd)
{
	int     b10;
	RECT    r;
	TCHAR   hex[5], asc;
	bool    end    = false;
	int     chr    = 0;
	bool    doIt   = hexValue.size() > 0;
	HDC     hDC    = CreateCompatibleDC(hWC);
	HGDIOBJ hDCFnt = SelectObject(hDC, hHexFont);
	int     xl     = 0;
	int     y      = 0;
	bool    ascIt;
	WORD    type;

	GetClientRect(hWnd, &r);
	HBITMAP hBkBuf = CreateCompatibleBitmap(hWC, r.right, r.bottom);
	HGDIOBJ hDCBmp = SelectObject(hDC, hBkBuf);

	FillRect    (hDC, &r, GetSysColorBrush(COLOR_WINDOW));
	SetTextColor(hDC,     GetTextColor(hWC));
	SetBkColor  (hDC,     GetBkColor(hWC));
	SetBkMode   (hDC,     TRANSPARENT);

	hexStop  = 0;
	hexLines = 0;
	hexCount = 0;

	while( doIt )
	{
		hexStop++;

		if( y >= hexStart && y < hexStart+nr )
		{
			hexLines++;

			_sntprintf(hex, SIZEOF(hex), _T("%4.4x"), y*8);
			TextOut(hDC, xb, (y-hexStart)*yd, hex, 4);
		}

		for( int x = 0; x < nc; x += 3 )
		{
			xl = x;

			if( y >= hexStart && y < hexStart+nr )
			{
				hex[0] = _istalpha(hexValue[chr+0]) ? _ttoupper(hexValue[chr+0]) : hexValue[chr+0];
				hex[1] = _istalpha(hexValue[chr+1]) ? _ttoupper(hexValue[chr+1]) : hexValue[chr+1];
				hex[2] = _T('\0');

				TextOut(hDC, xm + x*xd1, (y-hexStart)*yd, hex, 2);

				_stscanf(hex, _T("%x"), &b10);
				asc   =  b10;
//				ascIt = (b10 >= 0x20 && b10 <= 0x7f) || (b10 >= 0xa0 && b10 <= 0xff);
//				ascIt = (b10 >= 0x20);
				GetStringTypeEx(LOCALE_USER_DEFAULT, CT_CTYPE1, &asc, 1, &type);
				ascIt = !((type & C1_CNTRL) == C1_CNTRL);

				TextOut(hDC, cm + x/3*xd2, (y-hexStart)*yd, ascIt ? &asc : &dot, 1);

				hexCount += 3;
			}

			chr = chr  +  3;
			end = chr >= (int)hexValue.size();

			if( end ) break;
		}

		if( end ) break;

		y++;
	}

	if( !doIt )
	{
		xl = nc - 3;
		y  = -1;
	}

	PaintCaret(hDC);

	if( xl == (nc - 3) )
	{
		_sntprintf(hex, SIZEOF(hex), _T("%4.4x"), (y+1)*8);
		TextOut  (hDC, xb, (y-hexStart+1)*yd, hex, 4);
	}

	BitBlt(hWC, 0, 0, r.right, r.bottom, hDC, 0, 0, SRCCOPY);

	SCROLLINFO si;
	si.cbSize = sizeof(si);
	si.fMask  = SIF_ALL | SIF_DISABLENOSCROLL;
	si.nMin   = 0;
	si.nMax   = hexStop;
	si.nPage  = nr;
	si.nPos   = hexStart;

	SetScrollInfo(hWnd, SB_VERT, &si, TRUE);

	SelectObject(hDC, hDCFnt);
	SelectObject(hDC, hDCBmp);
	DeleteObject(hBkBuf);
	DeleteDC    (hDC);
}

// ----------------------------------------------------------------------------
void hexEdit::Pos(bool right)
{
	hexChar = hexPos.x + hexPos.y*nc;

	if( hexChar >= hexCount-1 )
	{
		if( hexChar  == hexCount-1 )
		{
			hexPos.x += right ? 1 : -1;
			hexChar  += right ? 1 : -1;

			if( hexPos.x >= nc-2 )
			{
				hexPos.x  = 0;
				hexPos.y++;
			}
		}
	}
	else
	{
		if( hexValue[hexStart*nc + hexChar] == hexFill )
		{
			hexPos.x += right ? 1 : -1;
			hexChar  += right ? 1 : -1;
		}
	}

	SetCaretPos(xm - xb + hexPos.x*xd1, hexPos.y*yd);
}

// ----------------------------------------------------------------------------
LRESULT CALLBACK hexEdit::Proc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch( uMsg )
	{
	case WM_CREATE:
		{
			LPCREATESTRUCT pCS = (LPCREATESTRUCT)lParam;
			pRetValue = (tstring*)pCS->lpCreateParams;
			hexValue  = *pRetValue;
			hexPos.x  = 0;
			hexPos.y  = 0;
			hexStop   = 0;
			hexStart  = 0;
			hexLines  = 0;
			hexCount  = 0;
			hexChar   = 0;
			hexInsert = false;
			startUp   = true;
		}
		break;

	case WM_ACTIVATE:
		{
			if( LOWORD(wParam) != WA_INACTIVE )
				SetFocus(hWnd);
		}
		break;

	case WM_CHAR:
		{
			if( hexView ) break;

			TCHAR chr =  wParam;

			if( (chr >= _T('0') && chr <= _T('9')) ||
				(chr >= _T('a') && chr <= _T('f')) ||
				(chr >= _T('A') && chr <= _T('F')) )
			{
				if( hexInsert || (hexChar >= hexCount && hexAdjLen) )
				{
					switch( hexChar % 3 )
					{
					case 0:
						if( (hexChar     <  hexCount) ||
							(hexChar     == hexCount  &&
							(hexStart*nc +  hexChar)  <= (int)hexValue.size()) )
						{
							hexValue.insert(hexStart*nc + hexChar++, 1, wParam);
							hexValue.insert(hexStart*nc + hexChar++, 1, _T('0'));
							if( hexValue.size() > 2 )
							hexValue.insert(hexStart*nc + hexChar++, 1, hexFill);
						}
						else
						{
							hexValue.append(1, hexFill);
							hexValue.append(1, wParam);
							hexValue.append(1, _T('0'));
							hexChar = hexValue.size() - 1;
						}
						break;

					case 1:
						if( hexChar < hexCount )
						{
							hexValue[hexStart*nc + hexChar++] = wParam;
							hexChar++;
						}
						else
						{
							hexValue[hexStart*nc + hexChar++] = wParam;
						}
						break;
					}
				}
				else
				{
					if( hexChar < hexCount )
						hexValue[hexStart*nc + hexChar] = wParam;
					else
						break;
				}

				InvalidateRect(hWnd, NULL, TRUE);

				if( hexPos.x < nc-2 )
				{
					hexPos.x++;
				}
				else
				{
					if( hexPos.y < hexLines-1 )
					{
						if( (hexPos.y+1)*nc < hexCount )
						{
							hexPos.x = 0;
							hexPos.y++;
						}
					}
					else
					{
						if( hexStart < hexStop-nr+1 )
						{
							hexStart++;
							hexPos.x = 0;
							InvalidateRect(hWnd, NULL, TRUE);
						}
						else
						{
							hexPos.x = 0;
							hexPos.y++;
						}
					}
				}

				Pos(true);
			}
		}
		break;

	case WM_DESTROY:
		{
			if( hHexFont )
			{
				DeleteObject(hHexFont);
				hHexFont = NULL;
			}
		}
		break;

	case WM_ERASEBKGND:
		return 1;

	case WM_GETDLGCODE:
		{
			return DLGC_WANTARROWS | DLGC_WANTCHARS;
		}
		break;

	case WM_KEYDOWN:
		{
			switch( wParam )
			{
			case VK_DELETE:
				{
					if( !hexView )
					{
						int pos = hexStart*nc + hexChar;
						int len = hexValue.size();

						if( hexAdjLen && (pos < len-1) )
						{
							if( pos == len-2 )
							{
								pos =  max(0, pos-1);
								len =  pos == 0 ? 2 : 3;
							}
							else
								len =  3;

							hexValue.erase(pos, len);
							InvalidateRect(hWnd, NULL, TRUE);
						}
					}
				}
				break;

			case VK_DOWN:
				{
					if( KeyIsDown(VK_CONTROL) )
					{
						if( !hexPos.y ) hexPos.y++;
						SendMessage(hWnd, WM_VSCROLL, SB_LINEDOWN, 0);
						break;
					}

					if( hexPos.y < hexLines-1 )
					{
						if( (hexPos.x + (hexPos.y+1)*nc) < hexCount )
						{
							hexPos.y++;
							Pos(true);
							InvalidateRect(hWnd, NULL, TRUE);
						}
/*						else
						{
							bool breakIt = true;
						}*/
					}
					else
					{
						if( hexStart < hexStop-nr+1 )
						{
							if( hexStart == hexStop-nr )
							{
//								hexPos.x = 0;
							}
							else
							{
								hexStart++;
								InvalidateRect(hWnd, NULL, TRUE);
							}
						}
/*						else
						{
							bool breakIt = true;
						}*/
					}
				}
				break;

			case VK_END:
				{
					bool eos =  KeyIsDown(VK_CONTROL);
					int  beg =  hexStart*nc;
					int  len =  hexValue.size();
					int  pag =  nr  * nc;
					int  end =  min(pag-2, len - beg);
					int  eny =  end / nc;
					int  enx =  end % nc;
					hexPos.x =  eos ? nc - 3 : enx;
					hexPos.y =  eos ? nr - 1 : eny;
					Pos(true);

					if( eos ) hexStart = hexStop - nr;

					InvalidateRect(hWnd, NULL, TRUE);
				}
				break;

			case VK_HOME:
				{
					bool eos = KeyIsDown(VK_CONTROL);
					hexPos.x = 0;
					hexPos.y = 0;
					Pos(true);

					if( eos ) hexStart = 0;

					InvalidateRect(hWnd, NULL, TRUE);
				}
				break;

			case VK_INSERT:
				{
					if( hexAdjLen && !hexView )
					{
						hexInsert = !hexInsert;
						Caret(hWnd);
					}
				}
				break;

			case VK_BACK:
				{
					if( hexPos.x > 2 || hexPos.y )
					{
						int nl = hexPos.x % 3 + 2;

						while( nl-- )
							PostMessage(hWnd, WM_KEYDOWN, VK_LEFT, 0);

						PostMessage(hWnd, WM_KEYDOWN, VK_DELETE, 0);
					}
				}
				break;

			case VK_LEFT:
				{
//					if( Locale::IsRTL() ) ToNextChar(hWnd);
//					else                  ToPrevChar(hWnd);
					ToPrevChar(hWnd);
				}
				break;

			case VK_NEXT:
				{
					int beg = hexStart*nc;
					int len = hexValue.size();
					int pag = nr  * nc;
					int end = len - beg;

					if( end >  pag )
					{
						end -= pag - 1;

						if( hexChar > end )
						{
							int eny  = end / nc;
							int enx  = end % nc;
							hexPos.x = enx;
							hexPos.y = eny;
							Pos(true);
						}

						hexStart += nr;
						InvalidateRect(hWnd, NULL, TRUE);
					}
				}
				break;

			case VK_PRIOR:
				{
					if( hexStart >= nr )
					{
						hexStart -= nr;
						InvalidateRect(hWnd, NULL, TRUE);
					}
					else
					{
						if( hexStart > 0 || hexPos.y > 0 )
						{
							hexStart = 0;
							hexPos.y = 0;
							Pos(true);
							InvalidateRect(hWnd, NULL, TRUE);
						}
					}
				}
				break;

			case VK_RIGHT:
				{
//					if( Locale::IsRTL() ) ToPrevChar(hWnd);
//					else                  ToNextChar(hWnd);
					ToNextChar(hWnd);
				}
				break;

			case VK_UP:
				{
					if( KeyIsDown(VK_CONTROL) )
					{
						if( hexPos.y == nr-1 ) hexPos.y--;
						SendMessage(hWnd, WM_VSCROLL, SB_LINEUP, 0);
						break;
					}

					if( hexPos.y )
					{
						hexPos.y--;
						Pos(true);
						InvalidateRect(hWnd, NULL, TRUE);
					}
					else
					{
						if( hexStart )
						{
							hexStart--;
							InvalidateRect(hWnd, NULL, TRUE);
						}
					}
				}
				break;
			}
		}
		break;

	case WM_KILLFOCUS:
		{
			DestroyCaret();
		}
		break;

	case WM_LBUTTONUP:
		{
			if( startUp )
			{
				startUp = false;
				break;
			}

			if( GetFocus() == hWnd )
			{
				int x   =  LOWORD(lParam) - xm;
				int y   =  HIWORD(lParam);
				int col =  x/xd1;
				int row =  y/yd;
				if( col > -1 && col < nc )
				{
					hexPos.x = col;
					hexPos.y = row;
					Pos(true);
					InvalidateRect(hWnd, NULL, TRUE);
				}
			}
			else
			{
				SetFocus(hWnd);
			}
		}
		break;

	case WM_MOUSEWHEEL:
		{
			return HandleMouseWheel(hWnd, wParam, lParam, false);
		}
		break;

	case WM_PAINT:
		{
			PAINTSTRUCT ps;
			BeginPaint(hWnd, &ps);
			Paint(ps.hdc, hWnd);
			EndPaint(hWnd, &ps);
		}
		break;

	case WM_SETFOCUS:
		{
			Caret(hWnd);
		}
		break;

	case WM_VSCROLL:
		{
			int ns = hexStart;

			switch( LOWORD(wParam) )
			{
			case SB_BOTTOM:
				{
					ns = hexStop - nr;
				}
				break;

			case SB_LINEDOWN:
				{
					if( ns < hexStop-nr+1 ) ns++;
				}
				break;

			case SB_LINEUP:
				{
					if( ns ) ns--;
				}
				break;

			case SB_PAGEDOWN:
				{
					if( ns < hexStop ) ns += nr;
				}
				break;

			case SB_PAGEUP:
				{
					if( ns >= nr )
						ns -= nr;
					else
						ns  = 0;
				}
				break;

			case SB_THUMBPOSITION:
			case SB_THUMBTRACK:
				{
					ns = HIWORD(wParam);
				}
				break;

			case SB_TOP:
				{
					ns = 0;
				}
				break;
			}

			if( hexStart != ns )
			{
				hexPos.y += hexStart - ns;
				hexStart  = ns;

				Pos(true);
				InvalidateRect(hWnd, NULL, TRUE);
			}
		}
		break;
	}

	return DefWindowProc(hWnd, uMsg, wParam, lParam);
}

// ----------------------------------------------------------------------------
void hexEdit::ToNextChar(HWND hWnd)
{
	if( hexChar < hexCount )
	{
		if( hexPos.x < nc-2 )
		{
			hexPos.x++;
			InvalidateRect(hWnd, NULL, TRUE);
		}
		else
		{
			if( hexPos.y < hexLines-1 )
			{
				hexPos.x = 0;
				hexPos.y++;
				hexPos.y = min(hexPos.y, hexLines-1);
				InvalidateRect(hWnd, NULL, TRUE);
			}
			else
			{
				if( hexStart < hexStop-nr+1 )
				{
					hexStart++;
					hexPos.x = 0;
					InvalidateRect(hWnd, NULL, TRUE);
				}
				else
				{
					hexPos.x = 0;
					hexPos.y++;
					InvalidateRect(hWnd, NULL, TRUE);
				}
			}
		}

		Pos(true);
	}
}

// ----------------------------------------------------------------------------
void hexEdit::ToPrevChar(HWND hWnd)
{
	if( hexPos.x )
	{
		hexPos.x--;
		InvalidateRect(hWnd, NULL, TRUE);
	}
	else
	{
		if( hexPos.y )
		{
			hexPos.y--;
			hexPos.x = nc - 2;
			InvalidateRect(hWnd, NULL, TRUE);
		}
		else
		{
//			hexPos.x = 0;
//			hexPos.y = 0;

			if( hexStart )
			{
				hexStart--;
				hexPos.x = nc - 2;
				InvalidateRect(hWnd, NULL, TRUE);
			}
		}
	}

	Pos(false);
}

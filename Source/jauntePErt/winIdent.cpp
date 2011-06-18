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

// Code for the on-top-level-window identification functionality of the dll

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifndef __MINGW32_VERSION
#ifndef HDEVNOTIFY
typedef PVOID        HDEVNOTIFY;
typedef HDEVNOTIFY *PHDEVNOTIFY;
#endif
#endif

#include <dbt.h> // for WM_DEVICECHANGE processing

#define WIDMETHOD1
#define WIDMETHOD2
#define WIDMETHOD3
//#define WIDMETHOD4 // unfinished

#ifdef _LRGBUILD
#undef  WIDMETHOD1
#undef  WIDMETHOD2
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
namespace wid
{
#define widnsp "wid"

#ifdef  _LOGBUILD
//#define _D3DBUILD
#endif

#ifdef  _D3DBUILD
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define D3D_OK 0
#define D3DCLEAR_TARGET  0x00000001l
#define D3DCLEAR_ZBUFFER 0x00000002l
#define D3DCLEAR_STENCIL 0x00000004l

typedef DWORD D3DCOLOR;

struct D3DCOLORVALUE
{
	float r, g, b, a;
};

struct D3DLINEPATTERN
{
	WORD wRepeatFactor;
	WORD wLinePattern;
};

struct D3DRECT
{
	long x1, y1, x2, y2;
};

struct D3DVECTOR
{
	float x, y, z;
};

enum D3DLIGHTTYPE
{
	D3DLIGHT_POINT       = 1,
	D3DLIGHT_SPOT        = 2,
	D3DLIGHT_DIRECTIONAL = 3,
	D3DLIGHT_FORCE_DWORD = 0x7fffffff
};

struct D3DLIGHT9
{
	D3DLIGHTTYPE  Type;
	D3DCOLORVALUE Diffuse;
	D3DCOLORVALUE Specular;
	D3DCOLORVALUE Ambient;
	D3DVECTOR     Position;
	D3DVECTOR     Direction;
	float         Range;
	float         Falloff;
	float         Attenuation0;
	float         Attenuation1;
	float         Attenuation2;
	float         Theta;
	float         Phi;
};

struct D3DMATERIAL9
{
	D3DCOLORVALUE Diffuse;
	D3DCOLORVALUE Ambient;
	D3DCOLORVALUE Specular;
	D3DCOLORVALUE Emissive;
	float         Power;
};

struct D3DMATRIX
{
	union
	{
		struct
		{
			float _11, _12, _13, _14;
			float _21, _22, _23, _24;
			float _31, _32, _33, _34;
			float _41, _42, _43, _44;
		};

		float m[4][4];
	};
};

enum D3DPRIMITIVETYPE
{
	D3DPT_POINTLIST     = 1,
	D3DPT_LINELIST      = 2,
	D3DPT_LINESTRIP     = 3,
	D3DPT_TRIANGLELIST  = 4,
	D3DPT_TRIANGLESTRIP = 5,
	D3DPT_TRIANGLEFAN   = 6,
	D3DPT_FORCE_DWORD   = 0x7fffffff
};

interface IDirect3D9;
interface IDirect3DDevice9;

typedef interface IDirect3D9            IDirect3D9;
typedef interface IDirect3DDevice9      IDirect3DDevice9;
typedef interface IDirect3DBaseTexture9 IDirect3DBaseTexture9;

IDirect3D9* WINAPI Direct3DCreate9(UINT SDKVersion);

HOOKAPI(IDirect3D9* HOOKFNC(Direct3DCreate9)(UINT SDKVersion), Direct3DCreate9, widnsp);

HRESULT(WINAPI *codeCreateDevice9)(PVOID pThis, DWORD Adapter, DWORD devType, HWND hFocusWnd, DWORD flags, PVOID pPresentParams, IDirect3DDevice9** ppInterface) = NULL;
LPCSTR            szCreateDevice9 = "IDirect3D9::CreateDevice9";

HRESULT(WINAPI *codeBeginScene)(PVOID pThis) = NULL;
LPCSTR            szBeginScene = "IDirect3DDevice9::BeginScene";

HRESULT(WINAPI *codeClear)(PVOID pThis, DWORD Count, CONST D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil) = NULL;
LPCSTR            szClear = "IDirect3DDevice9::Clear";

HRESULT(WINAPI *codeDrawIndexedPrimitive)(PVOID pThis, D3DPRIMITIVETYPE Type, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount) = NULL;
LPCSTR            szDrawIndexedPrimitive = "IDirect3DDevice9::DrawIndexedPrimitive";

HRESULT(WINAPI *codeEndScene)(PVOID pThis) = NULL;
LPCSTR            szEndScene = "IDirect3DDevice9::EndScene";

HRESULT(WINAPI *codePresent)(PVOID pThis, CONST RECT* pSorcRect, CONST RECT* pDestRect, HWND hDestWnd, CONST RGNDATA* pDirtyRgn) = NULL;
LPCSTR            szPresent = "IDirect3DDevice9::Present";

HRESULT(WINAPI *codeSetLight)(PVOID pThis, DWORD index, CONST D3DLIGHT9* pLight) = NULL;
LPCSTR            szSetLight = "IDirect3DDevice9::SetLight";

HRESULT(WINAPI *codeSetMaterial)(PVOID pThis, CONST D3DMATERIAL9* pMaterial) = NULL;
LPCSTR            szSetMaterial = "IDirect3DDevice9::SetMaterial";

HRESULT(WINAPI *codeSetRenderState)(PVOID pThis, DWORD type, DWORD state) = NULL;
LPCSTR            szSetRenderState = "IDirect3DDevice9::SetRenderState";

HRESULT(WINAPI *codeSetTexture)(PVOID pThis, DWORD stage, IDirect3DBaseTexture9* pTexture) = NULL;
LPCSTR            szSetTexture = "IDirect3DDevice9::SetTexture";

HRESULT(WINAPI* codeSetTextureStageState)(PVOID pThis, DWORD stage, DWORD type, DWORD value) = NULL;
LPCSTR            szSetTextureStageState = "IDirect3DDevice9::SetTextureStageState";

HRESULT(WINAPI *codeSetTransform)(PVOID pThis, DWORD state, D3DMATRIX* pMatrix) = NULL;
LPCSTR            szSetTransform = "IDirect3DDevice9::SetTransform";

// ----------------------------------------------------------------------------
IDirect3D9*       pD3D        = NULL;
IDirect3DDevice9 *pD3DDevice9 = NULL;

// ----------------------------------------------------------------------------
PVOID GetInterfaceMethod(PVOID pInterface, DWORD methodIndex)
{
  return *(PVOID*)(*(DWORD*)pInterface + methodIndex * 4);
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookBeginScene(PVOID pThis)
{
	if( gCallSyst )
		return codeBeginScene(pThis);

	GETCALLER();

	HRESULT ret = codeBeginScene(pThis);

	LOGWID(szBeginScene, NULL, (LPCSTR)NULL, false);
	LogCaller();

/*	codeClear(pThis, 0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);

	D3DLINEPATTERN lp = { 1, 0xFFFF };

	codeSetRenderState(pThis,  8, 2);
	codeSetRenderState(pThis, 10, *((LPDWORD)&lp));

//	while( (GetAsyncKeyState(VK_PAUSE) & 0x8000) == 0x8000 )
	while( GetAsyncKeyState(VK_PAUSE) )
		Sleep(1000);*/

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookClear(PVOID pThis, DWORD Count, CONST D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
{
	if( gCallSyst )
		return codeClear(pThis, Count, pRects, Flags, Color, Z, Stencil);

	GETCALLER();

	HRESULT ret = codeClear(pThis, Count, pRects, Flags, Color, Z, Stencil);

	LOGWID(szClear, NULL, (LPCSTR)NULL, false);
	LogCaller();

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookDrawIndexedPrimitive(PVOID pThis, D3DPRIMITIVETYPE Type, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount)
{
	if( gCallSyst )
		return codeDrawIndexedPrimitive(pThis, Type, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);

	GETCALLER();

	HRESULT ret = codeDrawIndexedPrimitive(pThis, Type, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);

	LOGWID(szDrawIndexedPrimitive, NULL, (LPCSTR)NULL, false);
	LogCaller();

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookEndScene(PVOID pThis)
{
	if( gCallSyst )
		return codeEndScene(pThis);

	GETCALLER();

	HRESULT ret = codeEndScene(pThis);

	LOGWID(szEndScene, NULL, (LPCSTR)NULL, false);
	LogCaller();

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookPresent(PVOID pThis, CONST RECT* pSorcRect, CONST RECT* pDestRect, HWND hDestWnd, CONST RGNDATA* pDirtyRgn)
{
	if( gCallSyst )
		return codePresent(pThis, pSorcRect, pDestRect, hDestWnd, pDirtyRgn);

	GETCALLER();

	HRESULT ret = codePresent(pThis, pSorcRect, pDestRect, hDestWnd, pDirtyRgn);

	LOGWID(szPresent, NULL, (LPCSTR)NULL, false);
	LogCaller();

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookSetLight(PVOID pThis, DWORD index, CONST D3DLIGHT9* pLight)
{
	if( gCallSyst )
		return codeSetLight(pThis, index, pLight);

	GETCALLER();

	HRESULT ret = codeSetLight(pThis, index, pLight);

	LOGWID(szSetLight, NULL, (LPCSTR)NULL, false);
	LogCaller();

#ifdef _LOGBUILD
	char msg[1024];
	LOGWID(szSetLight, index, "Index", true);
	_snprintf(msg, SIZEOF(msg), "Type:      %d",             pLight->Type);
	LOGWID(szSetLight, NULL,  msg,     true);
	_snprintf(msg, SIZEOF(msg), "Position:  %g, %g, %g",     pLight->Position.x,  pLight->Position.y,  pLight->Position.z);
	LOGWID(szSetLight, NULL,  msg,     true);
	_snprintf(msg, SIZEOF(msg), "Direction: %g, %g, %g",     pLight->Direction.x, pLight->Direction.y, pLight->Direction.z);
	LOGWID(szSetLight, NULL,  msg,     true);
	_snprintf(msg, SIZEOF(msg), "Diffuse:   %g, %g, %g, %g", pLight->Diffuse.r,   pLight->Diffuse.g,   pLight->Diffuse.b,  pLight->Diffuse.a);
	LOGWID(szSetLight, NULL,  msg,     true);
	_snprintf(msg, SIZEOF(msg), "Specular:  %g, %g, %g, %g", pLight->Specular.r,  pLight->Specular.g,  pLight->Specular.b, pLight->Specular.a);
	LOGWID(szSetLight, NULL,  msg,     true);
	_snprintf(msg, SIZEOF(msg), "Ambient:   %g, %g, %g, %g", pLight->Ambient.r,   pLight->Ambient.g,   pLight->Ambient.b,  pLight->Ambient.a);
	LOGWID(szSetLight, NULL,  msg,     true);
#endif

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookSetMaterial(PVOID pThis, CONST D3DMATERIAL9* pMaterial)
{
	if( gCallSyst )
		return codeSetMaterial(pThis, pMaterial);

	GETCALLER();

	HRESULT ret = codeSetMaterial(pThis, pMaterial);

	LOGWID(szSetMaterial, NULL, (LPCSTR)NULL, false);
	LogCaller();

#ifdef _LOGBUILD
	char msg[1024];
	LOGWID(szSetMaterial, pMaterial, "pMaterial", true);
	_snprintf(msg, SIZEOF(msg), "Diffuse:  %g, %g, %g, %g", pMaterial->Diffuse.r,  pMaterial->Diffuse.g,  pMaterial->Diffuse.b,  pMaterial->Diffuse.a);
	LOGWID(szSetMaterial, NULL, msg, true);
	_snprintf(msg, SIZEOF(msg), "Ambient:  %g, %g, %g, %g", pMaterial->Ambient.r,  pMaterial->Ambient.g,  pMaterial->Ambient.b,  pMaterial->Ambient.a);
	LOGWID(szSetMaterial, NULL, msg, true);
	_snprintf(msg, SIZEOF(msg), "Specular: %g, %g, %g, %g", pMaterial->Specular.r, pMaterial->Specular.g, pMaterial->Specular.b, pMaterial->Specular.a);
	LOGWID(szSetMaterial, NULL, msg, true);
	_snprintf(msg, SIZEOF(msg), "Emissive: %g, %g, %g, %g", pMaterial->Emissive.r, pMaterial->Emissive.g, pMaterial->Emissive.b, pMaterial->Emissive.a);
	LOGWID(szSetMaterial, NULL, msg, true);
	_snprintf(msg, SIZEOF(msg), "Power:    %g",             pMaterial->Power);
	LOGWID(szSetMaterial, NULL, msg, true);
#endif

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookSetRenderState(PVOID pThis, DWORD type, DWORD state)
{
	if( gCallSyst )
		return codeSetRenderState(pThis, type, state);

	GETCALLER();

//	if( type  == 8 )
//		state =  2;

	HRESULT ret = codeSetRenderState(pThis, type, state);

	LOGWID(szSetRenderState, NULL,  (LPCSTR)NULL, false);
	LOGWID(szSetRenderState, type,  "Type",  true);
	LOGWID(szSetRenderState, state, "State", true);
	LogCaller();

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookSetTexture(PVOID pThis, DWORD stage, IDirect3DBaseTexture9* pTexture)
{
	if( gCallSyst )
		return codeSetTexture(pThis, stage, pTexture);

	GETCALLER();

	HRESULT ret = codeSetTexture(pThis, stage, pTexture);
//	HRESULT ret = D3D_OK;

	LOGWID(szSetTexture, stage,    "Stage",    false);
	LOGWID(szSetTexture, pTexture, "pTexture", true);
	LogCaller();

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookSetTextureStageState(PVOID pThis, DWORD stage, DWORD type, DWORD value)
{
	if( gCallSyst )
		return codeSetTextureStageState(pThis, stage, type, value);

	GETCALLER();

	HRESULT ret = codeSetTextureStageState(pThis, stage, type, value);

	LOGWID(szSetTextureStageState, stage, "Stage", false);
	LOGWID(szSetTextureStageState, type,  "Type",  true);
	LOGWID(szSetTextureStageState, value, "Value", true);
	LogCaller();

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookSetTransform(PVOID pThis, DWORD state, D3DMATRIX* pMatrix)
{
	if( gCallSyst )
		return codeSetTransform(pThis, state, pMatrix);

	GETCALLER();

	HRESULT ret = codeSetTransform(pThis, state, pMatrix);

	LOGWID(szSetTransform, NULL,  (LPCSTR)NULL, false);
	LOGWID(szSetTransform, state, "State", true);
	LogCaller();

#ifdef _LOGBUILD
	if( ret == D3D_OK && pMatrix )
	{
		if( state == 2 || state == 3 || (state >= 256 && state <= 511) )
		{
			char   msg[1024];
			LPCSTR mat = "UNKNOWN MATRIX";

			if( state ==   2 )                 mat = "VIEW MATRIX";
			if( state ==   3 )                 mat = "PROJECTION MATRIX";
			if( state == 256 )                 mat = "WORLD(0) MATRIX";
			if( state >  256 && state <= 511 ) mat = "WORLD(1+) MATRIX";

			LOGWID (szSetTransform, NULL, mat, true);
			_snprintf(msg, SIZEOF(msg), "|%f, %f, %f, %f|", pMatrix->_11, pMatrix->_12, pMatrix->_13, pMatrix->_14);
			LOGWID (szSetTransform, NULL, msg, true);
			_snprintf(msg, SIZEOF(msg), "|%f, %f, %f, %f|", pMatrix->_21, pMatrix->_22, pMatrix->_23, pMatrix->_24);
			LOGWID (szSetTransform, NULL, msg, true);
			_snprintf(msg, SIZEOF(msg), "|%f, %f, %f, %f|", pMatrix->_31, pMatrix->_32, pMatrix->_33, pMatrix->_34);
			LOGWID (szSetTransform, NULL, msg, true);
			_snprintf(msg, SIZEOF(msg), "|%f, %f, %f, %f|", pMatrix->_41, pMatrix->_42, pMatrix->_43, pMatrix->_44);
			LOGWID (szSetTransform, NULL, msg, true);
		}
	}
#endif

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
void HookDeviceMethod(LPCSTR szMethod, PVOID hookMethod, PVOID* codeMethod, int method)
{
#ifdef _LOGBUILD
	char msg[1024];
#endif

	if( *codeMethod == NULL )
	{
		bool ok = HookCode(GetInterfaceMethod(pD3DDevice9, method), hookMethod, codeMethod) != FALSE;
#ifdef _LOGBUILD
		if(  ok ) _snprintf(msg, SIZEOF(msg), "Successfully hooked %s",      szMethod);
		if( !ok ) _snprintf(msg, SIZEOF(msg), "Didn't successfully hook %s", szMethod);
#endif
	}
#ifdef _LOGBUILD
	else
	{
		_snprintf(msg, SIZEOF(msg), "Didn't attempt to hook %s since it was already hooked", szMethod);
	}

	LOGWID(szCreateDevice9, NULL, msg, true);
#endif
}

// ----------------------------------------------------------------------------
HRESULT WINAPI hookCreateDevice9(PVOID pThis, DWORD Adapter, DWORD devType, HWND hFocusWnd, DWORD flags, PVOID pPresentParams, IDirect3DDevice9** ppInterface)
{
	if( gCallSyst )
		return codeCreateDevice9(pThis, Adapter, devType, hFocusWnd, flags, pPresentParams, ppInterface);

	GETCALLER();

	HRESULT ret = codeCreateDevice9(pThis, Adapter, devType, hFocusWnd, flags, pPresentParams, ppInterface);

	LOGWID(szCreateDevice9, NULL, (LPCSTR)NULL, false);
	LogCaller();

	if( ret == D3D_OK )
	{
		pD3DDevice9 = *ppInterface;

		HookDeviceMethod(szBeginScene,           hookBeginScene,           (PVOID*)&codeBeginScene,           41);
		HookDeviceMethod(szClear,                hookClear,                (PVOID*)&codeClear,                43);
		HookDeviceMethod(szDrawIndexedPrimitive, hookDrawIndexedPrimitive, (PVOID*)&codeDrawIndexedPrimitive, 82);
		HookDeviceMethod(szEndScene,             hookEndScene,             (PVOID*)&codeEndScene,             42);
		HookDeviceMethod(szPresent,              hookPresent,              (PVOID*)&codePresent,              17);
		HookDeviceMethod(szSetLight,             hookSetLight,             (PVOID*)&codeSetLight,             51);
		HookDeviceMethod(szSetMaterial,          hookSetMaterial,          (PVOID*)&codeSetMaterial,          49);
		HookDeviceMethod(szSetRenderState,       hookSetRenderState,       (PVOID*)&codeSetRenderState,       57);
		HookDeviceMethod(szSetTexture,           hookSetTexture,           (PVOID*)&codeSetTexture,           65);
		HookDeviceMethod(szSetTextureStageState, hookSetTextureStageState, (PVOID*)&codeSetTextureStageState, 67);
		HookDeviceMethod(szSetTransform,         hookSetTransform,         (PVOID*)&codeSetTransform,         44);
	}
	else
	{
		LOGWID(szCreateDevice9, NULL, "Didn't attempt to hook any IDirect3DDevice9 methods due to bad return code", true);
	}

	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
IDirect3D9* __stdcall hookDirect3DCreate9(UINT SDKVersion)
{
	if( gCallSyst )
		return apifDirect3DCreate9(SDKVersion);

	GETCALLER();

	IDirect3D9* ret = apifDirect3DCreate9(SDKVersion);

	LOGWID(szDirect3DCreate9, NULL, (LPCSTR)NULL, false);
	LogCaller();

	if( ret != NULL && codeCreateDevice9 == NULL )
	{
		pD3D = ret;
		bool ok = HookCode(GetInterfaceMethod(ret, 16), hookCreateDevice9, (PVOID*)&codeCreateDevice9) != FALSE;
		LOGWID(szDirect3DCreate9, NULL, ok ? "Successfully hooked IDirect3D9::CreateDevice9" : "Didn't successfully hook IDirect3D9::CreateDevice9", true);
	}
#ifdef _LOGIDENT
	else
	{
		if( ret == NULL )
			LOGWID(szDirect3DCreate9, NULL, "Didn't attempt to hook IDirect3D9::CreateDevice9 due to bad return code", true);
		if( codeCreateDevice9 != NULL )
			LOGWID(szDirect3DCreate9, NULL, "Didn't attempt to hook IDirect3D9::CreateDevice9 since it was already hooked", true);
	}
#endif

	LOGRET(ret);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef WIDMETHOD1
#ifdef _HOOK9x
HOOKAPI(LRES HOOKFNC(CallWindowProcA)(WNDPROC wndProc, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam), CallWindowProcA, widnsp);
HOOKAPI(LRES HOOKFNC(DefDlgProcA)(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam), DefDlgProcA, widnsp);
HOOKAPI(LRES HOOKFNC(DefFrameProcA)(HWND hWnd, HWND hMDI, UINT uMsg, WPARAM wParam, LPARAM lParam), DefFrameProcA, widnsp);
HOOKAPI(LRES HOOKFNC(DefWindowProcA)(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam), DefWindowProcA, widnsp);
HOOKAPI(LONG HOOKFNC(DispatchMessageA)(CONST MSG* pMsg), DispatchMessageA, widnsp);
//HOOKAPI(BOOL HOOKFNC(SetConsoleTitleA)(LPCSTR  title), SetConsoleTitleA, widnsp);
HOOKAPI(BOOL HOOKFNC(SetWindowTextA)(HWND hWnd, LPCSTR  text), SetWindowTextA, widnsp);
//HOOKAPI(HDC  HOOKFNC(CreateDCA)(LPCSTR  driver, LPCSTR  device, LPCSTR  output, CONST DEVMODEA* pInitData), CreateDCA, widnsp);
#endif

HOOKAPI(LRES HOOKFNC(CallWindowProcW)(WNDPROC wndProc, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam), CallWindowProcW, widnsp);
HOOKAPI(LRES HOOKFNC(DefDlgProcW)(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam), DefDlgProcW, widnsp);
HOOKAPI(LRES HOOKFNC(DefFrameProcW)(HWND hWnd, HWND hMDI, UINT uMsg, WPARAM wParam, LPARAM lParam), DefFrameProcW, widnsp);
HOOKAPI(LRES HOOKFNC(DefWindowProcW)(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam), DefWindowProcW, widnsp);
HOOKAPI(LONG HOOKFNC(DispatchMessageW)(CONST MSG* pMsg), DispatchMessageW, widnsp);
HOOKAPI(BOOL HOOKFNC(EnableWindow)(HWND hWnd, BOOL enable), EnableWindow, widnsp);
HOOKAPI(HWND HOOKFNC(SetActiveWindow)(HWND hWnd), SetActiveWindow, widnsp);
//HOOKAPI(BOOL HOOKFNC(SetConsoleTitleW)(LPCWSTR title), SetConsoleTitleW, widnsp);

HOOKAPI(HWND HOOKFNC(SetFocus)(HWND hWnd), SetFocus, widnsp);
HOOKAPI(BOOL HOOKFNC(SetForegroundWindow)(HWND hWnd), SetForegroundWindow, widnsp);
HOOKAPI(BOOL HOOKFNC(SetWindowPos)(HWND hWnd, HWND hAfter, int x, int y, int w, int h, UINT flags), SetWindowPos, widnsp);
HOOKAPI(BOOL HOOKFNC(SetWindowTextW)(HWND hWnd, LPCWSTR text), SetWindowTextW, widnsp);
HOOKAPI(BOOL HOOKFNC(ShowWindow)(HWND hWnd, int showCmd), ShowWindow, widnsp);
HOOKAPI(BOOL HOOKFNC(ShowWindowAsync)(HWND hWnd, int showCmd), ShowWindowAsync, widnsp);
//HOOKAPI(HDC  HOOKFNC(CreateDCW)(LPCWSTR driver, LPCWSTR device, LPCWSTR output, CONST DEVMODEW* pInitData), CreateDCW, widnsp);
HOOKAPI(HDC  HOOKFNC(GetDCEx)(HWND hWnd, HRGN hRgn, DWORD flags), GetDCEx, widnsp);
HOOKAPI(HDC  HOOKFNC(GetWindowDC)(HWND hWnd), GetWindowDC, widnsp);
HOOKAPI(int  HOOKFNC(ReleaseDC)(HWND hWnd, HDC hDC), ReleaseDC, widnsp);
#endif

#ifdef WIDMETHOD2
#ifdef _HOOK9x
HOOKAPI(HWND HOOKFNC(CreateDialogParamA)(HINSTANCE hInstance, LPCSTR  tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), CreateDialogParamA, widnsp);
HOOKAPI(HWND HOOKFNC(CreateDialogIndirectParamA)(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), CreateDialogIndirectParamA, widnsp);
HOOKAPI(HWND HOOKFNC(CreateWindowExA)(DWORD exStyle, LPCSTR  clsName, LPCSTR  wndName, DWORD style, int x, int y, int w, int h, HWND hPar, HMENU hMenu, HINSTANCE hInstance, LPVOID pParam), CreateWindowExA, widnsp);
HOOKAPI(int  HOOKFNC(DialogBoxIndirectParamA)(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), DialogBoxIndirectParamA, widnsp);
HOOKAPI(int  HOOKFNC(DialogBoxParamA)(HINSTANCE hInstance, LPCSTR  tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), DialogBoxParamA, widnsp);
HOOKAPI(int  HOOKFNC(MessageBoxA)(HWND hWnd, LPCSTR  text, LPCSTR  title, UINT type), MessageBoxA, widnsp);
HOOKAPI(int  HOOKFNC(MessageBoxExA)(HWND hWnd, LPCSTR  text, LPCSTR  title, UINT type, WORD langId), MessageBoxExA, widnsp);
HOOKAPI(int  HOOKFNC(MessageBoxIndirectA)(MSGBOXPARAMSA* params), MessageBoxIndirectA, widnsp);
#endif
HOOKAPI(HWND HOOKFNC(CreateDialogParamW)(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), CreateDialogParamW, widnsp);
HOOKAPI(HWND HOOKFNC(CreateDialogIndirectParamW)(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), CreateDialogIndirectParamW, widnsp);
HOOKAPI(HWND HOOKFNC(CreateWindowExW)(DWORD exStyle, LPCWSTR clsName, LPCWSTR wndName, DWORD style, int x, int y, int w, int h, HWND hPar, HMENU hMenu, HINSTANCE hInstance, LPVOID pParam), CreateWindowExW, widnsp);
HOOKAPI(int  HOOKFNC(DialogBoxIndirectParamW)(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), DialogBoxIndirectParamW, widnsp);
HOOKAPI(int  HOOKFNC(DialogBoxParamW)(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam), DialogBoxParamW, widnsp);
HOOKAPI(int  HOOKFNC(MessageBoxW)(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type), MessageBoxW, widnsp);
HOOKAPI(int  HOOKFNC(MessageBoxExW)(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type, WORD langId), MessageBoxExW, widnsp);
HOOKAPI(int  HOOKFNC(MessageBoxIndirectW)(MSGBOXPARAMSW* params), MessageBoxIndirectW, widnsp);
#ifndef _USEDETOURS
HOOKAPI(HWND HOOKFNC(CreateDialogIndirectParamAorW)(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam, DWORD flags), CreateDialogIndirectParamAorW, widnsp);
HOOKAPI(int  HOOKFNC(DialogBoxIndirectParamAorW)(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam, DWORD flags), DialogBoxIndirectParamAorW, widnsp);
#endif
#endif

#ifdef WIDMETHOD4
#ifdef _HOOK9x
HOOKAPI(ATOM HOOKFNC(RegisterClassA)(CONST WNDCLASSA *pWC), RegisterClassA, widnsp);
HOOKAPI(ATOM HOOKFNC(RegisterClassExA)(CONST WNDCLASSEXA *pWC), RegisterClassExA, widnsp);
//HOOKAPI(BOOL HOOKFNC(GetClassInfoA)(HINSTANCE hInst, LPCSTR  wndClass, LPWNDCLASSA pWC), GetClassInfoA, widnsp);
//HOOKAPI(DWRD HOOKFNC(GetClassLongA)(HWND hWnd, int index), GetClassLongA, widnsp);
//HOOKAPI(DWRD HOOKFNC(SetClassLongA)(HWND hWnd, int index, LONG value), SetClassLongA, widnsp);
//HOOKAPI(LONG HOOKFNC(GetWindowLongA)(HWND hWnd, int index), GetWindowLongA, widnsp);
//HOOKAPI(LONG HOOKFNC(SetWindowLongA)(HWND hWnd, int index, LONG value), SetWindowLongA, widnsp);
#endif
HOOKAPI(ATOM HOOKFNC(RegisterClassW)(CONST WNDCLASSW *pWC), RegisterClassW, widnsp);
HOOKAPI(ATOM HOOKFNC(RegisterClassExW)(CONST WNDCLASSEXW *pWC), RegisterClassExW, widnsp);
//HOOKAPI(BOOL HOOKFNC(GetClassInfoW)(HINSTANCE hInst, LPCWSTR wndClass, LPWNDCLASSW pWC), GetClassInfoW, widnsp);
//HOOKAPI(DWRD HOOKFNC(GetClassLongW)(HWND hWnd, int index), GetClassLongW, widnsp);
//HOOKAPI(DWRD HOOKFNC(SetClassLongW)(HWND hWnd, int index, LONG value), SetClassLongW, widnsp);
//HOOKAPI(LONG HOOKFNC(GetWindowLongW)(HWND hWnd, int index), GetWindowLongW, widnsp);
//HOOKAPI(LONG HOOKFNC(SetWindowLongW)(HWND hWnd, int index, LONG value), SetWindowLongW, widnsp);
#endif

// ----------------------------------------------------------------------------
#ifdef WIDMETHOD1
LRES __stdcall hookCallWindowProcA(WNDPROC wndProc, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRES __stdcall hookCallWindowProcW(WNDPROC wndProc, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRES __stdcall hookDefDlgProcA(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRES __stdcall hookDefDlgProcW(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRES __stdcall hookDefFrameProcA(HWND hWnd, HWND hMDI, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRES __stdcall hookDefFrameProcW(HWND hWnd, HWND hMDI, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRES __stdcall hookDefWindowProcA(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRES __stdcall hookDefWindowProcW(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LONG __stdcall hookDispatchMessageA(CONST MSG* pMsg);
LONG __stdcall hookDispatchMessageW(CONST MSG* pMsg);
BOOL __stdcall hookEnableWindow(HWND hWnd, BOOL enable);
HWND __stdcall hookSetActiveWindow(HWND hWnd);
//BOOL __stdcall hookSetConsoleTitleA(LPCSTR  title);
//BOOL __stdcall hookSetConsoleTitleW(LPCWSTR title);
HWND __stdcall hookSetFocus(HWND hWnd);
BOOL __stdcall hookSetForegroundWindow(HWND hWnd);
BOOL __stdcall hookSetWindowPos(HWND hWnd, HWND hAfter, int x, int y, int w, int h, UINT flags);
BOOL __stdcall hookSetWindowTextA(HWND hWnd, LPCSTR  text);
BOOL __stdcall hookSetWindowTextW(HWND hWnd, LPCWSTR text);
BOOL __stdcall hookShowWindow(HWND hWnd, int showCmd);
BOOL __stdcall hookShowWindowAsync(HWND hWnd, int showCmd);
//HDC  __stdcall hookCreateDCA(LPCSTR  driver, LPCSTR  device, LPCSTR  output, CONST DEVMODEA* pInitData);
//HDC  __stdcall hookCreateDCW(LPCWSTR driver, LPCWSTR device, LPCWSTR output, CONST DEVMODEW* pInitData);
HDC  __stdcall hookGetDCEx(HWND hWnd, HRGN hRgn, DWORD flags);
HDC  __stdcall hookGetWindowDC(HWND hWnd);
int  __stdcall hookReleaseDC(HWND hWnd, HDC hDC);
#endif

#ifdef WIDMETHOD2
HWND __stdcall hookCreateDialogParamA(HINSTANCE hInstance, LPCSTR  tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
HWND __stdcall hookCreateDialogParamW(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
HWND __stdcall hookCreateDialogIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
HWND __stdcall hookCreateDialogIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
HWND __stdcall hookCreateWindowExA(DWORD exStyle, LPCSTR  clsName, LPCSTR  wndName, DWORD style, int x, int y, int w, int h, HWND hPar, HMENU hMenu, HINSTANCE hInstance, LPVOID pParam);
HWND __stdcall hookCreateWindowExW(DWORD exStyle, LPCWSTR clsName, LPCWSTR wndName, DWORD style, int x, int y, int w, int h, HWND hPar, HMENU hMenu, HINSTANCE hInstance, LPVOID pParam);
int  __stdcall hookDialogBoxIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
int  __stdcall hookDialogBoxIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
int  __stdcall hookDialogBoxParamA(HINSTANCE hInstance, LPCSTR  tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
int  __stdcall hookDialogBoxParamW(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam);
int  __stdcall hookMessageBoxA(HWND hWnd, LPCSTR  text, LPCSTR  title, UINT type);
int  __stdcall hookMessageBoxW(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type);
int  __stdcall hookMessageBoxExA(HWND hWnd, LPCSTR  text, LPCSTR  title, UINT type, WORD langId);
int  __stdcall hookMessageBoxExW(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type, WORD langId);
int  __stdcall hookMessageBoxIndirectA(MSGBOXPARAMSA* params);
int  __stdcall hookMessageBoxIndirectW(MSGBOXPARAMSW* params);
#ifndef _USEDETOURS
HWND __stdcall hookCreateDialogIndirectParamAorW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam, DWORD flags);
int  __stdcall hookDialogBoxIndirectParamAorW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam, DWORD flags);
#endif
#endif

#ifdef WIDMETHOD4
ATOM __stdcall hookRegisterClassA(CONST WNDCLASSA *pWC);
ATOM __stdcall hookRegisterClassW(CONST WNDCLASSW *pWC);
ATOM __stdcall hookRegisterClassExA(CONST WNDCLASSEXA *pWC);
ATOM __stdcall hookRegisterClassExW(CONST WNDCLASSEXW *pWC);
//BOOL __stdcall hookGetClassInfoA(HINSTANCE hInst, LPCSTR  wndClass, LPWNDCLASSA pWC);
//BOOL __stdcall hookGetClassInfoW(HINSTANCE hInst, LPCWSTR wndClass, LPWNDCLASSW pWC);
//DWRD __stdcall hookGetClassLongA(HWND hWnd, int index);
//DWRD __stdcall hookGetClassLongW(HWND hWnd, int index);
//DWRD __stdcall hookSetClassLongA(HWND hWnd, int index, LONG value);
//DWRD __stdcall hookSetClassLongW(HWND hWnd, int index, LONG value);
//LONG __stdcall hookGetWindowLongA(HWND hWnd, int index);
//LONG __stdcall hookGetWindowLongW(HWND hWnd, int index);
//LONG __stdcall hookSetWindowLongA(HWND hWnd, int index, LONG value);
//LONG __stdcall hookSetWindowLongW(HWND hWnd, int index, LONG value);
#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void HookIdent  (bool winNT);
void UnHookIdent(bool winNT);
void ProcCurrs  (bool winNT, bool hook);

#ifdef WIDMETHOD4
void HookClassProc(HWND hWnd, WNDPROC clssProc);
#endif

bool    FixWndPos  (LPCVOID clsName, bool ansi, int& wx, int& wy, int& ww, int& wh);

//void    DrawFrame  (HWND hWnd, HDC    hDC,   int    nb,      bool hasCap);
void    DrawFrame  (HWND hWnd, HDC    hDC,   int    nb,      bool hasCap, bool isTool);
void    DrawFrame  (HWND hWnd, DWORD  style, DWORD  exStyle, HDC  hDC=NULL);
bool    IsTopWnd   (HWND hWnd);
bool    IsTopWnd   (HWND hWnd, DWORD& style, DWORD& exStyle);
bool    IsTopWnd   (           DWORD  style, DWORD  exStyle);
LRESULT PreProcMsg (HWND hWnd, UINT   uMsg,  WPARAM wParam,  LPARAM lParam);
LRESULT PostProcMsg(HWND hWnd, UINT   uMsg,  WPARAM wParam,  LPARAM lParam, DWORD style, DWORD exStyle, LRESULT ret);
//LRESULT WndProcMsg (HWND hWnd, UINT   uMsg,  WPARAM wParam,  LPARAM lParam);

LRESULT __stdcall WndProcMsg(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef HRGN   (__stdcall *tdCRR)(int  left, int  top,  int    right, int bottom);
typedef HBRUSH (__stdcall *tdCSB)(COLORREF   color);
typedef BOOL   (__stdcall *tdDO) (HGDIOBJ    handle);
typedef BOOL   (__stdcall *tdFR) (HDC  dc,   HRGN rgn,  HBRUSH brush, int width, int height);
typedef BOOL   (__stdcall *tdSR) (HRGN rgn,  int  left, int    top,   int right, int bottom);

HMODULE hGDI              = NULL;
tdCRR   pCreateRectRgn    = NULL;
tdCSB   pCreateSolidBrush = NULL;
tdDO    pDeleteObject     = NULL;
tdFR    pFrameRgn         = NULL;
tdSR    pSetRectRgn       = NULL;

BYTE    gIdentMode    = 3;

#ifdef  USETOTRAY
bool    gMinToTray    = false;
UINT    gMinToTrayMsg = 0;
#endif

#ifdef  USEREDUCE
BYTE    gReduceMem    = 0;
#endif

HICON   ghIcon = NULL;
HICON   ghDisc = NULL;
HICON   ghIcoR = NULL;
HICON   ghIcoF = NULL;
HICON   ghIcoH = NULL;
bool    gConnd = true;

HANDLE  gDeferThread = NULL;

#ifdef WIDMETHOD3
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct threadHook
{
	DWORD    tid;
	HHOOK    hHook;
	HOOKPROC pProc;
	int      type;
};

class threadHooks
{
public:
	static bool HookThread(DWORD tid, bool winNT)
	{
		int        h;
		bool       okay    = true;
		threadHook htemp[] =
		{
			tid, NULL, ShlMsgProc, WH_SHELL,
//			tid, NULL, CalWndProc, WH_CALLWNDPROC,
			tid, NULL, WndRetProc, WH_CALLWNDPROCRET,
//			tid, NULL, GetMsgProc, WH_GETMESSAGE
		};

		for( h = 0; h < SIZEOF(htemp); h++ )
			if( GetHook(tid, htemp[h].type) ) return true;

		ByPassWFSBeg();

		for( h = 0; h < SIZEOF(htemp); h++ )
		{
			if( winNT )
			{
//				htemp[h].hHook = ntSetWindowsHookExW(htemp[h].type, htemp[h].pProc, NULL, tid);
				htemp[h].hHook =   SetWindowsHookExA(htemp[h].type, htemp[h].pProc, NULL, tid);
			}
			else
				htemp[h].hHook =   SetWindowsHookExA(htemp[h].type, htemp[h].pProc, NULL, tid);
			if( !(okay = htemp[h].hHook != NULL) ) break;
		}

		ByPassWFSEnd();

		if( okay )
		{
			LOGWID("threadHook::HookThread", tid, "hook insertion successful", true);

			lock.Lock();
			for( h = 0; h < SIZEOF(htemp); h++ )
				hooks.push_back(htemp[h]);
			lock.Unlock();
		}
		else
		{
			LOGWID("threadHook::HookThread", tid, "hook insertion failed", true);

			for( h = 0; h < SIZEOF(htemp); h++ )
				if( htemp[h].hHook ) UnhookWindowsHookEx(htemp[h].hHook);
		}

		return okay;
	}

	static bool UnHookThread(DWORD tid)
	{
		int        h;
		bool       okay    = true;
		threadHook htemp[] =
		{
			tid, NULL, ShlMsgProc, WH_SHELL,
//			tid, NULL, CalWndProc, WH_CALLWNDPROC,
			tid, NULL, WndRetProc, WH_CALLWNDPROCRET,
//			tid, NULL, GetMsgProc, WH_GETMESSAGE
		};

		for( h = 0; h < SIZEOF(htemp); h++ )
			if( !(htemp[h].hHook = GetHook(tid, htemp[h].type)) ) return true;

		ByPassWFSBeg();

		for( h = 0; h < SIZEOF(htemp); h++ )
		{
			okay = UnhookWindowsHookEx(htemp[h].hHook) == TRUE;
			if( !okay ) break;
		}

		ByPassWFSEnd();

		if( okay )
		{
			LOGWID("threadHook::UnHookThread", tid, "hook removal successful", true);

			lock.Lock();

			std::vector<threadHook>::iterator it;

			for( h = 0; h < SIZEOF(htemp); h++ )
			{
				for( it = hooks.begin(); it != hooks.end(); ++it )
				{
					if( it->hHook == htemp[h].hHook )
					{
						hooks.erase(it);
						break;
					}
				}
			}

			lock.Unlock();
		}
		else
		{
			LOGWID("threadHook::HookThread", tid, "hook removal failed", true);
		}

		return okay;
	}

private:
	static LRESULT CALLBACK ShlMsgProc(int code, WPARAM wParam, LPARAM lParam)
	{
		HHOOK   hHook = GetHook(GetCurrentThreadId(), WH_SHELL);
		LRESULT ret   = CallNextHookEx(hHook, code, wParam, lParam);
		if(     code  < 0 ) return ret;

		if( code == HSHELL_GETMINRECT || code == HSHELL_LANGUAGE        ||
			code == HSHELL_REDRAW     || code == HSHELL_WINDOWACTIVATED ||
			code == HSHELL_WINDOWCREATED )
		{
			DWORD style, exStyle;
			HWND  hWnd = (HWND)wParam;

			LOGWID("threadHook::ShlMsgProc", hWnd, "top-level window created", false);

			if( IsTopWnd (hWnd, style, exStyle) )
			{
				DrawFrame(hWnd, style, exStyle);

				LOGWID("threadHook::ShlMsgProc", hWnd, "flagged as 'topWnd' by jpe runtime", true);

				if( code == HSHELL_WINDOWCREATED )
				{
					RECT r;
					CHAR clsName[MAXPATH];

					GetWindowRect(hWnd, &r);
					GetClassNameA(hWnd, clsName, SIZEOF(clsName));

					LOGWID("threadHook::ShlMsgProc - class name", hWnd, clsName, true);

					int x = r.left,           y = r.top;
					int w = r.right - r.left, h = r.bottom - r.top;

					if( FixWndPos(clsName, true, x, y, w, h) )
						SetWindowPos(hWnd, NULL, x, y, w, h, SWP_NOZORDER);
				}
			}
		}

		return  ret;
	}

/*	static LRESULT CALLBACK CalWndProc(int code, WPARAM wParam, LPARAM lParam)
	{
		HHOOK   hHook = GetHook(GetCurrentThreadId(), WH_CALLWNDPROC);
		LRESULT ret   = CallNextHookEx(hHook, code, wParam, lParam);
		if(     code  < 0 ) return ret;

		DWORD      style, exStyle;
		CWPSTRUCT* pCWPS = (CWPSTRUCT*)lParam;

		if( IsTopWnd(pCWPS->hwnd, style, exStyle) )
			PostProcMsg(pCWPS->hwnd, pCWPS->message, pCWPS->wParam, pCWPS->lParam, style, exStyle, ret);

		return  ret;
	}*/

	static LRESULT CALLBACK WndRetProc(int code, WPARAM wParam, LPARAM lParam)
	{
		HHOOK   hHook = GetHook(GetCurrentThreadId(), WH_CALLWNDPROCRET);
		LRESULT ret   = CallNextHookEx(hHook, code, wParam, lParam);
		if(     code  < 0 ) return ret;

		DWORD         style, exStyle;
		CWPRETSTRUCT* pCWPRS = (CWPRETSTRUCT*)lParam;

		if( IsTopWnd(pCWPRS->hwnd, style, exStyle) )
		{
			PostProcMsg(pCWPRS->hwnd, pCWPRS->message, pCWPRS->wParam, pCWPRS->lParam, style, exStyle, ret);
		}

		return  ret;
	}

/*	static LRESULT CALLBACK GetMsgProc(int code, WPARAM wParam, LPARAM lParam)
	{
		HHOOK   hHook = GetHook(GetCurrentThreadId(), WH_GETMESSAGE);
		LRESULT ret   = CallNextHookEx(hHook, code, wParam, lParam);
		if(     code  < 0 ) return ret;

		DWORD style, exStyle;
		MSG*  pMSG = (MSG*)lParam;

		if( IsTopWnd(pMSG->hwnd, style, exStyle) )
			PostProcMsg(pMSG->hwnd, pMSG->message, pMSG->wParam, pMSG->lParam, style, exStyle, ret);

		return  ret;
	}*/

private:
	static HHOOK GetHook(DWORD tid, BYTE type)
	{
		lock.Lock();

		HHOOK  hHook = NULL;
		size_t nh    = hooks.size();

		for( size_t h = 0; h < nh; h++ )
		{
			if( tid  == hooks[h].tid && type == hooks[h].type )
			{
				hHook = hooks[h].hHook;
				break;
			}
		}

		lock.Unlock();

		return hHook;
	}

	static std::vector<threadHook> hooks;
	static utl::CritSect           lock;
};

std::vector<threadHook> threadHooks::hooks;
utl::CritSect           threadHooks::lock;
threadHooks             gThreadHooks;

#endif

#ifdef _JPEANSI
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, astring& name, astrings& log)
{
#ifdef BASICLOG
	CHAR msg[1024], *yes = "yes", *no = "no";

	name = "Identifying";

	_snprintf(msg, SIZEOF(msg), "   Mode:              %d", gIdentMode);
	log.push_back(msg);
#ifdef USETOTRAY
	_snprintf(msg, SIZEOF(msg), "   Minimize to tray:  %d", gMinToTray);
	log.push_back(msg);
#endif
#ifdef USEREDUCE
	_snprintf(msg, SIZEOF(msg), "   Reduce mem on min: %d", gReduceMem);
	log.push_back(msg);
#endif
	_snprintf(msg, SIZEOF(msg), "   Border frame:      %s", pipedata.drawFrame ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Titlebar icons:    %s", pipedata.drawIcon  ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Disconnect flash:  %s", pipedata.flashDisc ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Disconnect icon:   %s", pipedata.iconDisc  ? yes : no);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Inner border RGB:  %3.3d, %3.3d, %3.3d (%lu)",
			GetRValue(pipedata.frameInner),
			GetGValue(pipedata.frameInner),
			GetBValue(pipedata.frameInner),
			pipedata.frameInner);
	log.push_back(msg);
	_snprintf(msg, SIZEOF(msg), "   Outer border RGB:  %3.3d, %3.3d, %3.3d (%lu)",
			GetRValue(pipedata.frameOuter),
			GetGValue(pipedata.frameOuter),
			GetBValue(pipedata.frameOuter),
			pipedata.frameOuter);
	log.push_back(msg);
	log.push_back("\r\n");
#endif
}

#else // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
void Init(const pipeData& pipedata, wstring& name, wstrings& log)
{
#ifdef BASICLOG
	WCHAR msg[1024], *yes = L"yes", *no = L"no";

	name = L"Identifying";

	_snwprintf(msg, SIZEOF(msg), L"   Mode:              %d", gIdentMode);
	log.push_back(msg);
#ifdef USETOTRAY
	_snwprintf(msg, SIZEOF(msg), L"   Minimize to tray:  %d", gMinToTray);
	log.push_back(msg);
#endif
#ifdef USEREDUCE
	_snwprintf(msg, SIZEOF(msg), L"   Reduce mem on min: %d", gReduceMem);
	log.push_back(msg);
#endif
	_snwprintf(msg, SIZEOF(msg), L"   Border frame:      %s", pipedata.drawFrame ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Titlebar icons:    %s", pipedata.drawIcon  ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Disconnect flash:  %s", pipedata.flashDisc ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Disconnect icon:   %s", pipedata.iconDisc  ? yes : no);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Inner border RGB:  %3.3d, %3.3d, %3.3d (%lu)",
			GetRValue(pipedata.frameInner),
			GetGValue(pipedata.frameInner),
			GetBValue(pipedata.frameInner),
			pipedata.frameInner);
	log.push_back(msg);
	_snwprintf(msg, SIZEOF(msg), L"   Outer border RGB:  %3.3d, %3.3d, %3.3d (%lu)",
			GetRValue(pipedata.frameOuter),
			GetGValue(pipedata.frameOuter),
			GetBValue(pipedata.frameOuter),
			pipedata.frameOuter);
	log.push_back(msg);
	log.push_back(L"\r\n");
#endif
}

#endif // _JPEANSI

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef WIDMETHOD4
/*// ----------------------------------------------------------------------------
void HookDlgProc()
{
	static bool gotIt = false;

	if( !gotIt )
	{
		WNDCLASSEXA wca = { sizeof(wca), 0, 0 };
		WNDCLASSEXW wcw = { sizeof(wcw), 0, 0 };
		BOOL        oka =  GetClassInfoExA(NULL,  "#32770", &wca);
		BOOL        okw =  GetClassInfoExW(NULL, L"#32770", &wcw);
		if(         oka)   HookClassProc(NULL, wca.lpfnWndProc);
		if(         okw)   HookClassProc(NULL, wcw.lpfnWndProc);
//		if(  oka || okw)   gotIt = true;
	}
}*/
#endif

// ----------------------------------------------------------------------------
void HookAPIs(bool winNT)
{
	if( gIdentMode == 0 ) return;

	if( gPipeData.drawIcon )
	{
		CHAR dp[] = { gaexePath[0], gaexePath[1], gaexePath[2], '\0' };
		int  iw   =   GetSystemMetrics(SM_CXSMICON);
		int  ih   =   GetSystemMetrics(SM_CYSMICON);
		UINT dt   =   GetDriveType(dp);
		bool rd   =   dt == DRIVE_REMOVABLE;
		ghIcon    =  (HICON)LoadImage(ghInstance, MAKEINTRESOURCE(rd ? IDI_USB : IDI_MAIN), IMAGE_ICON, iw, ih, LR_DEFAULTCOLOR | LR_SHARED);

		if( gPipeData.iconDisc )
			ghDisc = (HICON)LoadImage(ghInstance, MAKEINTRESOURCE(IDI_DISCON),   IMAGE_ICON, iw, ih, LR_DEFAULTCOLOR | LR_SHARED);
		if( gPipeData.redirReg )
			ghIcoR = (HICON)LoadImage(ghInstance, MAKEINTRESOURCE(IDI_REGISTRY), IMAGE_ICON, iw, ih, LR_DEFAULTCOLOR | LR_SHARED);
		if( gPipeData.redirWFS )
			ghIcoF = (HICON)LoadImage(ghInstance, MAKEINTRESOURCE(IDI_FILESYS),  IMAGE_ICON, iw, ih, LR_DEFAULTCOLOR | LR_SHARED);
		#ifdef DRVPLUGIN
		if( drv::gFakeDrvs && drv::gDrives.size() > 0 )
			ghIcoH = (HICON)LoadImage(ghInstance, MAKEINTRESOURCE(IDI_FAKEHDD),  IMAGE_ICON, iw, ih, LR_DEFAULTCOLOR | LR_SHARED);
		#endif
	}

	if( gPipeData.drawFrame )
	{
		ByPassWFSBeg();
		hGDI              = LoadLibraryA("gdi32.dll");
//		hGDI              = GetModuleHandleA("gdi32.dll");
		pCreateRectRgn    = hGDI ? (tdCRR)GetProcAddress(hGDI, "CreateRectRgn")    : NULL;
		pCreateSolidBrush = hGDI ? (tdCSB)GetProcAddress(hGDI, "CreateSolidBrush") : NULL;
		pDeleteObject     = hGDI ? (tdDO) GetProcAddress(hGDI, "DeleteObject")     : NULL;
		pFrameRgn         = hGDI ? (tdFR) GetProcAddress(hGDI, "FrameRgn")         : NULL;
		pSetRectRgn       = hGDI ? (tdSR) GetProcAddress(hGDI, "SetRectRgn")       : NULL;
		ByPassWFSEnd();
	}

#ifdef USETOTRAY
	if( gMinToTray )
		gMinToTrayMsg = RegisterWindowMessageA(DLLNAMEA "MinToTray");
#endif

	HookIdent(winNT);

#ifdef WIDMETHOD4
//	HookDlgProc();
#endif

//	if( !gPipeData.launchApp ) // inject only - apply "hooks" differently
//		ProcCurrs(winNT, true);
}

// ----------------------------------------------------------------------------
void UnHookAPIs(bool winNT)
{
	if( gIdentMode == 0 ) return;

	if( !gPipeData.launchApp ) // inject only - remove "hooks" differently
		ProcCurrs(winNT, false);

	if( ghIcon )
	{
		DestroyIcon(ghIcon);
		ghIcon = NULL;
	}

	if( ghDisc )
	{
		DestroyIcon(ghDisc);
		ghDisc = NULL;
	}

	if( ghIcoR )
	{
		DestroyIcon(ghIcoR);
		ghIcoR = NULL;
	}

	if( ghIcoF )
	{
		DestroyIcon(ghIcoF);
		ghIcoF = NULL;
	}

	if( ghIcoH )
	{
		DestroyIcon(ghIcoH);
		ghIcoH = NULL;
	}

	UnHookIdent(winNT);

	pCreateRectRgn    = NULL;
	pCreateSolidBrush = NULL;
	pDeleteObject     = NULL;
	pFrameRgn         = NULL;
	pSetRectRgn       = NULL;

	if( hGDI )
		FreeLibrary(hGDI);
}

#ifdef _USEJPEMCH
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
PVOID hookFuncIdent[] =
{
	(PVOID)hookCallWindowProcA,     (PVOID)hookCallWindowProcW,
	(PVOID)hookDefDlgProcA,         (PVOID)hookDefDlgProcW,
	(PVOID)hookDefFrameProcA,       (PVOID)hookDefFrameProcW,
	(PVOID)hookDefWindowProcA,      (PVOID)hookDefWindowProcW,
//	(PVOID)hookDispatchMessageA,    (PVOID)hookDispatchMessageW,
	(PVOID)NULL,                    (PVOID)NULL,
	(PVOID)hookEnableWindow,
	(PVOID)hookSetActiveWindow,
//	(PVOID)hookSetConsoleTitleA,    (PVOID)hookSetConsoleTitleW,
	(PVOID)NULL,                    (PVOID)NULL,
	(PVOID)hookSetFocus,
	(PVOID)hookSetForegroundWindow,
	(PVOID)hookSetWindowPos,
	(PVOID)hookSetWindowTextA,      (PVOID)hookSetWindowTextW,
	(PVOID)hookShowWindow,
	(PVOID)hookShowWindowAsync,
//	(PVOID)hookCreateDCA,           (PVOID)hookCreateDCW,
	(PVOID)NULL,                    (PVOID)NULL,
	(PVOID)hookGetDCEx,
	(PVOID)hookGetWindowDC,
	(PVOID)hookReleaseDC
};

PVOID* apifFuncIdent[] =
{
	(PVOID*)&apifCallWindowProcA,     (PVOID*)&apifCallWindowProcW,
	(PVOID*)&apifDefDlgProcA,         (PVOID*)&apifDefDlgProcW,
	(PVOID*)&apifDefFrameProcA,       (PVOID*)&apifDefFrameProcW,
	(PVOID*)&apifDefWindowProcA,      (PVOID*)&apifDefWindowProcW,
//	(PVOID*)&apifDispatchMessageA,    (PVOID*)&apifDispatchMessageW,
	(PVOID*)NULL,                     (PVOID*)NULL,
	(PVOID*)&apifEnableWindow,
	(PVOID*)&apifSetActiveWindow,
//	(PVOID*)&apifSetConsoleTitleA,    (PVOID*)&apifSetConsoleTitleW,
	(PVOID*)NULL,                     (PVOID*)NULL,
	(PVOID*)&apifSetFocus,
	(PVOID*)&apifSetForegroundWindow,
	(PVOID*)&apifSetWindowPos,
	(PVOID*)&apifSetWindowTextA,      (PVOID*)&apifSetWindowTextW,
	(PVOID*)&apifShowWindow,
	(PVOID*)&apifShowWindowAsync,
//	(PVOID*)&apifCreateDCA,           (PVOID*)&apifCreateDCW,
	(PVOID*)NULL,                     (PVOID*)NULL,
	(PVOID*)&apifGetDCEx,
	(PVOID*)&apifGetWindowDC,
	(PVOID*)&apifReleaseDC
};
#endif

// ----------------------------------------------------------------------------
void HookIdent(bool winNT)
{
#ifdef WIDMETHOD1
	if( gIdentMode == 1 )
	{
		#ifdef _USEJPEMCH
		JPEHookIdent(hookFuncIdent, apifFuncIdent);
		#else
		#ifdef _HOOK9x
		HOOKUSR(CallWindowProcA,     szCallWindowProcA);
		HOOKUSR(DefDlgProcA,         szDefDlgProcA);
		HOOKUSR(DefFrameProcA,       szDefFrameProcA);
		HOOKUSR(DefWindowProcA,      szDefWindowProcA);
		HOOKUSR(DispatchMessageA,    szDispatchMessageA);
//		HOOKKER(SetConsoleTitleA,    szSetConsoleTitleA);
		HOOKUSR(SetWindowTextA,      szSetWindowTextA);
//		HOOKGDI(CreateDCA,           szCreateDCA);
		#endif
		HOOKUSR(EnableWindow,        szEnableWindow);
		HOOKUSR(SetActiveWindow,     szSetActiveWindow);
		HOOKUSR(SetFocus,            szSetFocus);
		HOOKUSR(SetForegroundWindow, szSetForegroundWindow);
		HOOKUSR(SetWindowPos,        szSetWindowPos);
		HOOKUSR(ShowWindow,          szShowWindow);
		HOOKUSR(ShowWindowAsync,     szShowWindowAsync);
		HOOKUSR(GetDCEx,             szGetDCEx);
		HOOKUSR(GetWindowDC,         szGetWindowDC);
		HOOKUSR(ReleaseDC,           szReleaseDC);

		if( winNT )
		{
			HOOKUSR(CallWindowProcW,     szCallWindowProcW);
			HOOKUSR(DefDlgProcW,         szDefDlgProcW);
			HOOKUSR(DefFrameProcW,       szDefFrameProcW);
			HOOKUSR(DefWindowProcW,      szDefWindowProcW);
			HOOKUSR(DispatchMessageW,    szDispatchMessageW);
//			HOOKKER(SetConsoleTitleW,    szSetConsoleTitleW);
			HOOKUSR(SetWindowTextW,      szSetWindowTextW);
//			HOOKGDI(CreateDCW,           szCreateDCW);
		}
		#endif
	}
#endif

#ifdef WIDMETHOD2
	if( gIdentMode == 2 )
	{
		#ifdef _HOOK9x
		HOOKUSR(CreateDialogParamA,         szCreateDialogParamA);
		HOOKUSR(CreateDialogIndirectParamA, szCreateDialogIndirectParamA);
		HOOKUSR(CreateWindowExA,            szCreateWindowExA);
		HOOKUSR(DialogBoxIndirectParamA,    szDialogBoxIndirectParamA);
		HOOKUSR(DialogBoxParamA,            szDialogBoxParamA);
		HOOKUSR(MessageBoxA,                szMessageBoxA);
		HOOKUSR(MessageBoxExA,              szMessageBoxExA);
		HOOKUSR(MessageBoxIndirectA,        szMessageBoxIndirectA);
		#endif

		if( winNT )
		{
			HOOKUSR(CreateDialogParamW,            szCreateDialogParamW);
			HOOKUSR(CreateDialogIndirectParamW,    szCreateDialogIndirectParamW);
			HOOKUSR(CreateWindowExW,               szCreateWindowExW);
			HOOKUSR(DialogBoxIndirectParamW,       szDialogBoxIndirectParamW);
			HOOKUSR(DialogBoxParamW,               szDialogBoxParamW);
			HOOKUSR(MessageBoxW,                   szMessageBoxW);
			HOOKUSR(MessageBoxExW,                 szMessageBoxExW);
			HOOKUSR(MessageBoxIndirectW,           szMessageBoxIndirectW);
#ifndef _USEDETOURS
			HOOKUSR(CreateDialogIndirectParamAorW, szCreateDialogIndirectParamAorW);
			HOOKUSR(DialogBoxIndirectParamAorW,    szDialogBoxIndirectParamAorW);
#endif
		}
	}
#endif

#ifdef WIDMETHOD3
	if( gPipeData.launchApp )
	{
#ifdef _LRGBUILD
		if( gIdentMode )
#else
#if defined(WIDMETHOD1) || defined(WIDMETHOD2)
		if( gIdentMode == 3 )
#else
		if( gIdentMode )
#endif
#endif
		{
			gThreadHooks.HookThread(GetCurrentThreadId(), winNT);
		}
	}
#endif

#ifdef WIDMETHOD4
	if( gIdentMode == 4 )
	{
		#ifdef _HOOK9x
		HOOKUSR(RegisterClassA,   szRegisterClassA);
		HOOKUSR(RegisterClassExA, szRegisterClassExA);
		#endif

		if( winNT )
		{
			HOOKUSR(RegisterClassW,   szRegisterClassW);
			HOOKUSR(RegisterClassExW, szRegisterClassExW);
		}

//		HOOKUSR(GetClassInfoA, szGetClassInfoA);
//		HOOKUSR(GetClassInfoW, szGetClassInfoW);
//		HOOKUSR(GetClassLongA, szGetClassLongA);
//		HOOKUSR(GetClassLongW, szGetClassLongW);
//		HOOKUSR(SetClassLongA, szSetClassLongA);
//		HOOKUSR(SetClassLongW, szSetClassLongW);
//		HOOKUSR(GetWindowLongA, szGetWindowLongA);
//		HOOKUSR(GetWindowLongW, szGetWindowLongW);
//		HOOKUSR(SetWindowLongA, szSetWindowLongA);
//		HOOKUSR(SetWindowLongW, szSetWindowLongW);
	}
#endif

#ifdef _D3DBUILD
	HOOKDX9(Direct3DCreate9, szDirect3DCreate9);
#endif
}

// ----------------------------------------------------------------------------
void UnHookIdent(bool winNT)
{
#ifdef WIDMETHOD1
	if( gIdentMode == 1 )
	{
		#ifdef _USEJPEMCH
//		JPEUnhookIdent(apifFuncIdent);
		#else
		#ifdef _HOOK9x
		HOOKEND(CallWindowProcA);
		HOOKEND(DefDlgProcA);
		HOOKEND(DefFrameProcA);
		HOOKEND(DefWindowProcA);
		HOOKEND(DispatchMessageA);
//		HOOKEND(SetConsoleTitleA);
		HOOKEND(SetWindowTextA);
//		HOOKEND(CreateDCA);
		#endif
		HOOKEND(EnableWindow);
		HOOKEND(SetActiveWindow);
		HOOKEND(SetFocus);
		HOOKEND(SetForegroundWindow);
		HOOKEND(SetWindowPos);
		HOOKEND(ShowWindow);
		HOOKEND(ShowWindowAsync);
		HOOKEND(GetDCEx);
		HOOKEND(GetWindowDC);
		HOOKEND(ReleaseDC);

		if( winNT )
		{
			HOOKEND(CallWindowProcW);
			HOOKEND(DefDlgProcW);
			HOOKEND(DefFrameProcW);
			HOOKEND(DefWindowProcW);
			HOOKEND(DispatchMessageW);
//			HOOKEND(SetConsoleTitleW);
			HOOKEND(SetWindowTextW);
//			HOOKEND(CreateDCW);
		}
		#endif
	}
#endif

#ifdef WIDMETHOD2
	if( gIdentMode == 2 )
	{
		#ifdef _HOOK9x
		HOOKEND(CreateDialogParamA);
		HOOKEND(CreateDialogIndirectParamA);
		HOOKEND(CreateWindowExA);
		HOOKEND(DialogBoxIndirectParamA);
		HOOKEND(DialogBoxParamA);
		HOOKEND(MessageBoxA);
		HOOKEND(MessageBoxExA);
		HOOKEND(MessageBoxIndirectA);
		#endif

		if( winNT )
		{
			HOOKEND(CreateDialogParamW);
			HOOKEND(CreateDialogIndirectParamW);
			HOOKEND(CreateWindowExW);
			HOOKEND(DialogBoxIndirectParamW);
			HOOKEND(DialogBoxParamW);
			HOOKEND(MessageBoxW);
			HOOKEND(MessageBoxExW);
			HOOKEND(MessageBoxIndirectW);
#ifndef _USEDETOURS
			HOOKEND(CreateDialogIndirectParamAorW);
			HOOKEND(DialogBoxIndirectParamAorW);
#endif
		}
	}
#endif

#ifdef WIDMETHOD3
	if( gPipeData.launchApp )
	{
#ifdef _LRGBUILD
		if( gIdentMode )
#else
#if defined(WIDMETHOD1) || defined(WIDMETHOD2)
		if( gIdentMode == 3 )
#else
		if( gIdentMode )
#endif
#endif
		{
			gThreadHooks.UnHookThread(GetCurrentThreadId());
		}
	}
#endif

#ifdef WIDMETHOD4
	if( gIdentMode == 4 )
	{
		#ifdef _HOOK9x
		HOOKEND(RegisterClassA);
		HOOKEND(RegisterClassExA);
		#endif

		if( winNT )
		{
			HOOKEND(RegisterClassW);
			HOOKEND(RegisterClassExW);
		}

//		HOOKEND(GetClassInfoA);
//		HOOKEND(GetClassInfoW);
//		HOOKEND(GetClassLongA);
//		HOOKEND(GetClassLongW);
//		HOOKEND(SetClassLongA);
//		HOOKEND(SetClassLongW);
//		HOOKEND(GetWindowLongA);
//		HOOKEND(GetWindowLongW);
//		HOOKEND(SetWindowLongA);
//		HOOKEND(SetWindowLongW);
	}
#endif

#ifdef _D3DBUILD
	HOOKEND(Direct3DCreate9);
#endif
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#define IDENTWNDPROCPROP DLLNAMEA "wid::WndProc"

BOOL    CALLBACK HookWndsProc  (HWND hWnd, LPARAM lParam);
BOOL    CALLBACK UnHookWndsProc(HWND hWnd, LPARAM lParam);
bool    gWinNT = true;

// ----------------------------------------------------------------------------
void ProcCurrs(bool winNT, bool hook)
{
	gWinNT = winNT;
	EnumWindows(hook ? HookWndsProc : UnHookWndsProc, (LPARAM)GetCurrentProcessId());
}

// ----------------------------------------------------------------------------
BOOL CALLBACK HookWndsProc(HWND hWnd, LPARAM lParam)
{
	DWORD pid =  0;
	DWORD tid =  GetWindowThreadProcessId(hWnd, &pid);
	if(  !tid || pid != (DWORD)lParam ) return  TRUE;

	gByPassGDI++;

#ifdef WIDMETHOD1
#endif

#ifdef WIDMETHOD2
	if( gIdentMode == 2 )
	{
		WNDPROC wndProc = (WNDPROC)GetPropA(hWnd, IDENTWNDPROCPROP);

		if( !wndProc )
		{
			if( IsWindowUnicode(hWnd) )
			{
				wndProc =       (WNDPROC)GetWindowLongW(hWnd, GWL_WNDPROC);
				  SetPropA      (hWnd, IDENTWNDPROCPROP, (HANDLE)wndProc);
				ntSetWindowLongW(hWnd, GWL_WNDPROC, (LONG)WndProcMsg);
			}
			else
			{
				wndProc =       (WNDPROC)GetWindowLongA(hWnd, GWL_WNDPROC);
				  SetPropA      (hWnd, IDENTWNDPROCPROP, (HANDLE)wndProc);
				  SetWindowLongA(hWnd, GWL_WNDPROC, (LONG)WndProcMsg);
			}
		}
	}

#endif

#ifdef WIDMETHOD3
#if defined(WIDMETHOD1) || defined(WIDMETHOD2)
	if( gIdentMode == 3 )
#else
	if( gIdentMode )
#endif
	{
		gThreadHooks.HookThread(tid, gWinNT);
	}
#endif

	gByPassGDI--;

	SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);

	return TRUE;
}

// ----------------------------------------------------------------------------
BOOL CALLBACK UnHookWndsProc(HWND hWnd, LPARAM lParam)
{
	DWORD pid =  0;
	DWORD tid =  GetWindowThreadProcessId(hWnd, &pid);
	if(  !tid || pid != (DWORD)lParam ) return  TRUE;

	gByPassGDI++;

#ifdef WIDMETHOD1
#endif

#ifdef WIDMETHOD2
	if( gIdentMode == 2 )
	{
		WNDPROC wndProc = (WNDPROC)GetPropA(hWnd, IDENTWNDPROCPROP);

		if( wndProc )
		{
			if( IsWindowUnicode(hWnd) )
				ntSetWindowLongW(hWnd, GWL_WNDPROC, (LONG)wndProc);
			else
				  SetWindowLongA(hWnd, GWL_WNDPROC, (LONG)wndProc);

			RemovePropA(hWnd, IDENTWNDPROCPROP);
		}
	}
#endif

#ifdef WIDMETHOD3
#if defined(WIDMETHOD1) || defined(WIDMETHOD2)
	if( gIdentMode == 3 )
#else
	if( gIdentMode )
#endif
	{
		gThreadHooks.UnHookThread(tid);
	}
#endif

	gByPassGDI--;

	SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);

	return TRUE;
}

#ifdef WIDMETHOD1

#ifdef USELOCK
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
utl::CritSect gGDIhDC;

// ----------------------------------------------------------------------------
inline void LockGDI()
{
	gGDIhDC.Lock();
}

// ----------------------------------------------------------------------------
inline void UnlockGDI()
{
	gGDIhDC.Unlock();
}
#else
#define LockGDI()
#define UnlockGDI()

#endif

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT __stdcall hookCallWindowProcA(WNDPROC wndProc, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( gCallSyst )
		return apifCallWindowProcA(wndProc, hWnd, uMsg, wParam, lParam);

	LRESULT ret;

	if( !gByPassGDI )
		PreProcMsg(hWnd, uMsg, wParam, lParam);

	ret = apifCallWindowProcA(wndProc, hWnd, uMsg, wParam, lParam);

	if( !gByPassGDI )
		ret = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, ret);

	return ret;
}
#endif

// ----------------------------------------------------------------------------
LRESULT __stdcall hookCallWindowProcW(WNDPROC wndProc, HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( gCallSyst )
		return apifCallWindowProcW(wndProc, hWnd, uMsg, wParam, lParam);

	LRESULT ret;

	if( !gByPassGDI )
		PreProcMsg(hWnd, uMsg, wParam, lParam);

	ret = apifCallWindowProcW(wndProc, hWnd, uMsg, wParam, lParam);

	if( !gByPassGDI )
		ret = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, ret);

	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT __stdcall hookDefDlgProcA(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( gCallSyst )
		return apifDefDlgProcA(hWnd, uMsg, wParam, lParam);

	LRESULT ret;

	if( !gByPassGDI )
		PreProcMsg(hWnd, uMsg, wParam, lParam);

	ret = apifDefDlgProcA(hWnd, uMsg, wParam, lParam);

	if( !gByPassGDI )
		ret = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, ret);

	return ret;
}
#endif

// ----------------------------------------------------------------------------
LRESULT __stdcall hookDefDlgProcW(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( gCallSyst )
		return apifDefDlgProcW(hWnd, uMsg, wParam, lParam);

	LRESULT ret;

	if( !gByPassGDI )
		PreProcMsg(hWnd, uMsg, wParam, lParam);

	ret = apifDefDlgProcW(hWnd, uMsg, wParam, lParam);

	if( !gByPassGDI )
		ret = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, ret);

	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT __stdcall hookDefFrameProcA(HWND hWnd, HWND hMDI, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( gCallSyst )
		return apifDefFrameProcA(hWnd, hMDI, uMsg, wParam, lParam);

	LRESULT ret;

	if( !gByPassGDI )
		PreProcMsg(hWnd, uMsg, wParam, lParam);

	ret = apifDefFrameProcA(hWnd, hMDI, uMsg, wParam, lParam);

	if( !gByPassGDI )
		ret = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, ret);

	return ret;
}
#endif

// ----------------------------------------------------------------------------
LRESULT __stdcall hookDefFrameProcW(HWND hWnd, HWND hMDI, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( gCallSyst )
		return apifDefFrameProcW(hWnd, hMDI, uMsg, wParam, lParam);

	LRESULT ret;

	if( !gByPassGDI )
		PreProcMsg(hWnd, uMsg, wParam, lParam);

	ret = apifDefFrameProcW(hWnd, hMDI, uMsg, wParam, lParam);

	if( !gByPassGDI )
		ret = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, ret);

	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT __stdcall hookDefWindowProcA(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( gCallSyst )
		return apifDefWindowProcA(hWnd, uMsg, wParam, lParam);

	LRESULT ret;

	if( !gByPassGDI )
		PreProcMsg(hWnd, uMsg, wParam, lParam);

	ret = apifDefWindowProcA(hWnd, uMsg, wParam, lParam);

	if( !gByPassGDI )
		ret = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, ret);

	return ret;
}
#endif

// ----------------------------------------------------------------------------
LRESULT __stdcall hookDefWindowProcW(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( gCallSyst )
		return apifDefWindowProcW(hWnd, uMsg, wParam, lParam);

	LRESULT ret;

	if( !gByPassGDI )
		PreProcMsg(hWnd, uMsg, wParam, lParam);

	ret = apifDefWindowProcW(hWnd, uMsg, wParam, lParam);

	if( !gByPassGDI )
		ret = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, ret);

	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LONG __stdcall hookDispatchMessageA(CONST MSG* pMsg)
{
	if( gCallSyst )
		return apifDispatchMessageA(pMsg);

	LONG  ret =  apifDispatchMessageA(pMsg);
	DWORD style, exStyle;

	if( IsTopWnd (pMsg->hwnd, style, exStyle) )
		DrawFrame(pMsg->hwnd, style, exStyle);

	return ret;
}
#endif

// ----------------------------------------------------------------------------
LONG __stdcall hookDispatchMessageW(CONST MSG* pMsg)
{
	if( gCallSyst )
		return apifDispatchMessageW(pMsg);

	LONG  ret =  apifDispatchMessageW(pMsg);
	DWORD style, exStyle;

	if( IsTopWnd (pMsg->hwnd, style, exStyle) )
		DrawFrame(pMsg->hwnd, style, exStyle);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookEnableWindow(HWND hWnd, BOOL enable)
{
	if( gCallSyst )
		return apifEnableWindow(hWnd, enable);

	BOOL  ret =  apifEnableWindow(hWnd, enable);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND __stdcall hookSetActiveWindow(HWND hWnd)
{
	if( gCallSyst )
		return apifSetActiveWindow(hWnd);

	HWND  ret =  apifSetActiveWindow(hWnd);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}
/*
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL CALLBACK EnumThreadWndProc(HWND hWnd, LPARAM lParam)
{
	HWND* phWnd = (HWND*)lParam;
	*phWnd = hWnd;
	return FALSE;
}

// ----------------------------------------------------------------------------
void DrawConsoleFrame()
{
	HWND hWnd = NULL;

	EnumThreadWindows(GetCurrentThreadId(), EnumThreadWndProc, (LPARAM)&hWnd);

	if( hWnd )
	{
//		DWORD style   = GetWindowLong(hWnd, GWL_STYLE);
//		DWORD exStyle = GetWindowLong(hWnd, GWL_EXSTYLE);
//		DrawFrame(hWnd, style, exStyle);

		DWORD style, exStyle;

		if( IsTopWnd (hWnd, style, exStyle) )
			DrawFrame(hWnd, style, exStyle);
	}
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetConsoleTitleA(LPCSTR title)
{
	if( gCallSyst )
		return apifSetConsoleTitleA(title);

	#ifdef _LOGBUILD
	LogIt("SetConsolTitleA", NULL, title);
	#endif

	BOOL ret = apifSetConsoleTitleA(title);
	if( !gByPassGDI ) DrawConsoleFrame();

	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetConsoleTitleW(LPCWSTR title)
{
	if( gCallSyst )
		return apifSetConsoleTitleW(title);

	#ifdef _LOGBUILD
	LogIt("SetConsolTitleW", NULL, title);
	#endif

	BOOL ret = apifSetConsoleTitleW(title);
	if( !gByPassGDI ) DrawConsoleFrame();

	return ret;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND __stdcall hookSetFocus(HWND hWnd)
{
	if( gCallSyst )
		return apifSetFocus(hWnd);

	HWND  ret =  apifSetFocus(hWnd);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetForegroundWindow(HWND hWnd)
{
	if( gCallSyst )
		return apifSetForegroundWindow(hWnd);

	BOOL  ret =  apifSetForegroundWindow(hWnd);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetWindowPos(HWND hWnd, HWND hAfter, int x, int y, int w, int h, UINT flags)
{
	if( gCallSyst )
		return apifSetWindowPos(hWnd, hAfter, x, y, w, h, flags);

	BOOL  ret =  apifSetWindowPos(hWnd, hAfter, x, y, w, h, flags);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookSetWindowTextA(HWND hWnd, LPCSTR text)
{
	if( gCallSyst )
		return apifSetWindowTextA(hWnd, text);

	BOOL  ret =  apifSetWindowTextA(hWnd, text);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}
#endif

// ----------------------------------------------------------------------------
BOOL __stdcall hookSetWindowTextW(HWND hWnd, LPCWSTR text)
{
	if( gCallSyst )
		return apifSetWindowTextW(hWnd, text);

	BOOL  ret =  apifSetWindowTextW(hWnd, text);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookShowWindow(HWND hWnd, int showCmd)
{
	if( gCallSyst )
		return apifShowWindow(hWnd, showCmd);

	BOOL  ret =  apifShowWindow(hWnd, showCmd);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
BOOL __stdcall hookShowWindowAsync(HWND hWnd, int showCmd)
{
	if( gCallSyst )
		return apifShowWindowAsync(hWnd, showCmd);

	BOOL  ret =  apifShowWindowAsync(hWnd, showCmd);
	DWORD style, exStyle;

	if( IsTopWnd (hWnd, style, exStyle) )
		DrawFrame(hWnd, style, exStyle);

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
std::list<HDC> ghDCs;
/*
#ifdef _HOOK9x
// ----------------------------------------------------------------------------
HDC __stdcall hookCreateDCA(LPCSTR driver, LPCSTR device, LPCSTR output, CONST DEVMODEA* pInitData)
{
	if( gCallSyst )
		return apifCreateDCA(driver, device, output, pInitData);

	HDC  hDC   =  apifCreateDCA(driver, device, output, pInitData);
	bool isWnd = _stricmp(driver, "DISPLAY") == 0;

	if( hDC && isWnd )
	{
		LockGDI();
		ghDCs.push_back(hDC);
		UnlockGDI();
	}

	return hDC;
}
#endif

// ----------------------------------------------------------------------------
HDC __stdcall hookCreateDCW(LPCWSTR driver, LPCWSTR device, LPCWSTR output, CONST DEVMODEW* pInitData)
{
	if( gCallSyst )
		return apifCreateDCW(driver, device, output, pInitData);

	HDC  hDC   =  apifCreateDCW(driver, device, output, pInitData);
	bool isWnd = _wcsicmp(driver, L"DISPLAY") == 0;

	if( hDC && isWnd )
	{
		LockGDI();
		ghDCs.push_back(hDC);
		UnlockGDI();
	}

	return hDC;
}*/

// ----------------------------------------------------------------------------
HDC __stdcall hookGetDCEx(HWND hWnd, HRGN hRgn, DWORD flags)
{
	if( gCallSyst )
		return apifGetDCEx(hWnd, hRgn, flags);

	HDC   hDC   = apifGetDCEx(hWnd, hRgn, flags);
	bool  isWnd = (flags & DCX_WINDOW) == DCX_WINDOW;
	DWORD style,  exStyle;

	if( hWnd && hDC && isWnd && IsTopWnd(hWnd, style, exStyle) )
	{
		LockGDI();
		ghDCs.push_back(hDC);
		UnlockGDI();
	}

	return hDC;
}

// ----------------------------------------------------------------------------
HDC __stdcall hookGetWindowDC(HWND hWnd)
{
	if( gCallSyst || gByPassGDI )
		return apifGetWindowDC(hWnd);

	HDC   hDC = apifGetWindowDC(hWnd);
	DWORD style, exStyle;

	if( hWnd && hDC && IsTopWnd(hWnd, style, exStyle) )
	{
		LockGDI();
		ghDCs.push_back(hDC);
		UnlockGDI();
	}

	return hDC;
}

// ----------------------------------------------------------------------------
int __stdcall hookReleaseDC(HWND hWnd, HDC hDC)
{
	if( gCallSyst || gByPassGDI )
		return apifReleaseDC(hWnd, hDC);

	DWORD style, exStyle;

	if( hWnd && hDC && IsTopWnd(hWnd, style, exStyle) )
	{
//		RECT cr, wr;
//		GetClipBox   (hDC,  &cr);
//		GetWindowRect(hWnd, &wr);
//
//		#ifdef _LOGBUILD
//		{
//			CHAR title[128], msg[1024];
//			GetWindowTextA(hWnd, title, SIZEOF(title));
//			LogIt("ReleaseDC", NULL, title);
//			_snprintf(msg, SIZEOF(msg), "cr=(%d,%d)-(%d,%d), wr=(%d,%d)-(%d,%d)",
//					cr.left, cr.top, cr.right, cr.bottom,
//					wr.left, wr.top, wr.right, wr.bottom);
//			LogIt(msg, NULL, NULL, true);
//		}
//		#endif

//		if( cr.left   == 0 && cr.top == 0    &&
//			cr.right  == (wr.right -wr.left) &&
//			cr.bottom == (wr.bottom-wr.top) )
//		if( cr.right-cr.left == wr.right-wr.left &&
//			cr.bottom-cr.top == wr.bottom-wr.top )
//		list<HDC>::iterator it;
		std::list<HDC>::iterator it;

		LockGDI();
		bool doIt = false;

		if( (it = std::find(ghDCs.begin(), ghDCs.end(), hDC)) != ghDCs.end() )
		{
//			DrawFrame(hWnd, style, exStyle, hDC);
			ghDCs.erase(it);
			doIt = true;
		}

		UnlockGDI();

		if( doIt )
			DrawFrame(hWnd, style, exStyle, hDC);
	}

	int    ret = apifReleaseDC(hWnd, hDC);
	return ret;
}
#endif

#ifdef WIDMETHOD2
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT __stdcall WndProcMsg(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	bool    unicode =  IsWindowUnicode (hWnd) == TRUE;
	WNDPROC wndProc = (WNDPROC)GetPropA(hWnd, IDENTWNDPROCPROP);
	LRESULT resProc;

	if( wndProc )
	{
		if( unicode )
			resProc = ntCallWindowProcW(wndProc, hWnd, uMsg, wParam, lParam);
		else
			resProc =   CallWindowProcA(wndProc, hWnd, uMsg, wParam, lParam);
	}
	else
	{
		if( unicode )
			resProc =  ntDefWindowProcW(hWnd, uMsg, wParam, lParam);
		else
			resProc =    DefWindowProcA(hWnd, uMsg, wParam, lParam);
	}

	DWORD   resErr  = GetLastError();
	LRESULT resMine = PostProcMsg (hWnd, uMsg, wParam, lParam, 0, 0, resProc);

	SetLastError(resErr);
	return  resMine;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND __stdcall hookCreateWindowExA(DWORD exStyle, LPCSTR clsName, LPCSTR wndName, DWORD style, int x, int y, int w, int h, HWND hPar, HMENU hMenu, HINSTANCE hInstance, LPVOID pParam)
{
	if( gCallSyst || gByPassGDI )
		return apifCreateWindowExA(exStyle, clsName, wndName, style, x, y, w, h, hPar, hMenu, hInstance, pParam);

	GETCALLER();
	FixWndPos(clsName, true, x, y, w, h);

	gByPassGDI++;
	HWND  hWnd = apifCreateWindowExA(exStyle, clsName, wndName, style, x, y, w, h, hPar, hMenu, hInstance, pParam);
	DWORD lErr = GetLastError();

	LOGWID(szCreateWindowExA, hWnd, clsName, false);
	LogCaller();

	if( hWnd && IsTopWnd(style, exStyle) && !GetPropA(hWnd, IDENTWNDPROCPROP) )
//	if( hWnd && IsTopWnd(hWnd) && !GetPropA(hWnd, IDENTWNDPROCPROP) )
	{
		LONG wndProc = GetWindowLongA(hWnd, GWL_WNDPROC);
		if(  wndProc )
		{
			SetPropA      (hWnd, IDENTWNDPROCPROP, (HANDLE)wndProc);
			SetWindowLongA(hWnd, GWL_WNDPROC, (LONG)WndProcMsg);
			DrawFrame     (hWnd, style, exStyle);
		}
	}

	gByPassGDI--;

	LOGRET(hWnd);
	SetLastError(lErr);
	return hWnd;
}
#endif

// ----------------------------------------------------------------------------
HWND __stdcall hookCreateWindowExW(DWORD exStyle, LPCWSTR clsName, LPCWSTR wndName, DWORD style, int x, int y, int w, int h, HWND hPar, HMENU hMenu, HINSTANCE hInstance, LPVOID pParam)
{
	if( gCallSyst || gByPassGDI )
		return apifCreateWindowExW(exStyle, clsName, wndName, style, x, y, w, h, hPar, hMenu, hInstance, pParam);

	GETCALLER();
	FixWndPos(clsName, false, x, y, w, h);

	gByPassGDI++;
	HWND  hWnd = apifCreateWindowExW(exStyle, clsName, wndName, style, x, y, w, h, hPar, hMenu, hInstance, pParam);
	DWORD lErr = GetLastError();

	LOGWID(szCreateWindowExW, hWnd, clsName, false);
	LogCaller();

	if( hWnd && IsTopWnd(style, exStyle) && !GetPropA(hWnd, IDENTWNDPROCPROP) )
//	if( hWnd && IsTopWnd(hWnd) && !GetPropA(hWnd, IDENTWNDPROCPROP) )
	{
		LONG wndProc = GetWindowLongW(hWnd, GWL_WNDPROC);
		if(  wndProc )
		{
			  SetPropA      (hWnd, IDENTWNDPROCPROP, (HANDLE)wndProc);
			ntSetWindowLongW(hWnd, GWL_WNDPROC, (LONG)WndProcMsg);
			DrawFrame       (hWnd, style, exStyle);
		}
	}

	gByPassGDI--;

	LOGRET(hWnd);
	SetLastError(lErr);
	return hWnd;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
DLGPROC gDlgProc; // NOTE: TECHNICALLY, THIS NEEDS TO BE A TLS VARIABLE
                  // NOTE: ALSO, SHOULD NOT BE USING PROPs SINCE APP COULD
                  //       REMOVE THEM - NEED OWN STORAGE

// ----------------------------------------------------------------------------
BOOL CALLBACK myDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( hDlg && gDlgProc && !GetPropA(hDlg, IDENTWNDPROCPROP) )
	{
		DLGPROC proc    = gDlgProc;
		bool    unicode = IsWindowUnicode(hDlg) == TRUE;

		if( IsTopWnd(hDlg) )
		{
			if( unicode )
			{
				LONG wndProc =   GetWindowLongW(hDlg, GWL_WNDPROC);
				  SetPropA      (hDlg, IDENTWNDPROCPROP, (HANDLE)wndProc);
				ntSetWindowLongW(hDlg, GWL_WNDPROC, (LONG)WndProcMsg);
			}
			else
			{
				LONG wndProc =   GetWindowLongA(hDlg, GWL_WNDPROC);
				  SetPropA      (hDlg, IDENTWNDPROCPROP, (HANDLE)wndProc);
				  SetWindowLongA(hDlg, GWL_WNDPROC, (LONG)WndProcMsg);
			}
		}

		if( unicode )
			ntSetWindowLongW(hDlg, DWL_DLGPROC, (LONG)proc);
		else
			  SetWindowLongA(hDlg, DWL_DLGPROC, (LONG)proc);

		return proc(hDlg, uMsg, wParam, lParam);
	}

	return FALSE;
}

// ----------------------------------------------------------------------------
DLGPROC codeDlgProc = NULL;
BOOL CALLBACK hookDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if( hDlg && codeDlgProc && !GetPropA(hDlg, IDENTWNDPROCPROP) )
	{
		DLGPROC proc = codeDlgProc;

		if( IsTopWnd(hDlg) )
		{
			if( IsWindowUnicode(hDlg) )
			{
				LONG wndProc =   GetWindowLongW(hDlg, GWL_WNDPROC);
				  SetPropA      (hDlg, IDENTWNDPROCPROP, (HANDLE)wndProc);
				ntSetWindowLongW(hDlg, GWL_WNDPROC, (LONG)WndProcMsg);
			}
			else
			{
				LONG wndProc =   GetWindowLongA(hDlg, GWL_WNDPROC);
				  SetPropA      (hDlg, IDENTWNDPROCPROP, (HANDLE)wndProc);
				  SetWindowLongA(hDlg, GWL_WNDPROC, (LONG)WndProcMsg);
			}
		}

		BOOL    ret = proc(hDlg, uMsg, wParam, lParam);
		UNHKCDE(DlgProc);
		codeDlgProc = NULL;
		return  ret;
	}

	if( codeDlgProc )
		return codeDlgProc(hDlg, uMsg, wParam, lParam);

	return FALSE;
}

// ----------------------------------------------------------------------------
bool TmpltHasWndClass(LPVOID pData, DLGPROC DlgProc)
{
	struct DLGTEX
	{
		WORD    version;
		WORD    signature;
		DWORD   helpID;
		DWORD   exStyle;
		DWORD   style;
		WORD    numItems;
		short   x;
		short   y;
		short   w;
		short   h;
		WORD    menuID;
		LPCWSTR wndClass;
	};

	bool    ret   = false;
	DLGTEX* dData = (DLGTEX*)pData;

	if( pData && dData->version == 1 && dData->signature == 0xFFFF )
	{
		LPCWSTR menName = (LPCWSTR)((LPBYTE)dData + offsetof(DLGTEX, menuID));
		DWORD   offset1 = dData->menuID == 0x0000 ? 0 : (dData->menuID == 0xFFFF ? 2 : wcslen(menName)*sizeof(WCHAR));
		DWORD   offset2 = offsetof(DLGTEX, wndClass);
		LPCWSTR clsName = (LPCWSTR)((LPBYTE)dData + offset1 + offset2);

		ret = *((WORD*)clsName) && !codeDlgProc && HOOKCDE(DlgProc);
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool TmpltHasWndClass(HRSRC hResInfo, HINSTANCE hInstance, DLGPROC DlgProc)
{
	bool    ret      = false;
	HGLOBAL hResData = hResInfo ? LoadResource  (hInstance, hResInfo) : NULL;
	LPVOID  pData    = hResData ? LockResource  (hResData)            : NULL;
	DWORD   sData    = hResInfo ? SizeofResource(hInstance, hResInfo) : NULL;

	if( pData && sData )
		ret = TmpltHasWndClass(pData, DlgProc);

	if( hResData )
	{
//		UnlockResource(hResData);
		FreeResource  (hResData);
	}

	return ret;
}

// ----------------------------------------------------------------------------
bool TmpltHasWndClass(HINSTANCE hInstance, LPCSTR tmplt, DLGPROC DlgProc)
{
	HRSRC  hResInfo =   FindResourceA(hInstance, tmplt, MAKEINTRESOURCEA(5));
	return TmpltHasWndClass(hResInfo, hInstance, DlgProc);
}

// ----------------------------------------------------------------------------
bool TmpltHasWndClass(HINSTANCE hInstance, LPCWSTR tmplt, DLGPROC DlgProc)
{
	HRSRC  hResInfo = ntFindResourceW(hInstance, tmplt, MAKEINTRESOURCEW(5));
	return TmpltHasWndClass(hResInfo, hInstance, DlgProc);
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogParamA(HINSTANCE hInstance, LPCSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifCreateDialogParamA(hInstance, tmplt, hPar, DlgProc, lParam);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass(hInstance, tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	HWND   ret = apifCreateDialogParamA(hInstance, tmplt, hPar, dlgproc, lParam);
	gByPassGDI--;

	LOGWID(szCreateDialogParamA, ret, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogParamW(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifCreateDialogParamW(hInstance, tmplt, hPar, DlgProc, lParam);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass(hInstance, tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	HWND   ret = apifCreateDialogParamW(hInstance, tmplt, hPar, dlgproc, lParam);
	gByPassGDI--;

	LOGWID(szCreateDialogParamW, ret, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifCreateDialogIndirectParamA(hInstance, tmplt, hPar, DlgProc, lParam);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass((LPVOID)tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	HWND   ret = apifCreateDialogIndirectParamA(hInstance, tmplt, hPar, dlgproc, lParam);
	gByPassGDI--;

	LOGWID(szCreateDialogIndirectParamA, ret, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifCreateDialogIndirectParamW(hInstance, tmplt, hPar, DlgProc, lParam);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass((LPVOID)tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	HWND   ret = apifCreateDialogIndirectParamW(hInstance, tmplt, hPar, dlgproc, lParam);
	gByPassGDI--;

	LOGWID(szCreateDialogIndirectParamW, ret, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
int  __stdcall hookDialogBoxIndirectParamA(HINSTANCE hInstance, LPCDLGTEMPLATEA tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifDialogBoxIndirectParamA(hInstance, tmplt, hPar, DlgProc, lParam);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass((LPVOID)tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	int    ret = apifDialogBoxIndirectParamA(hInstance, tmplt, hPar, dlgproc, lParam);
	gByPassGDI--;

	LOGWID(szDialogBoxIndirectParamA, NULL, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int  __stdcall hookDialogBoxIndirectParamW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifDialogBoxIndirectParamW(hInstance, tmplt, hPar, DlgProc, lParam);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass((LPVOID)tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	int    ret = apifDialogBoxIndirectParamW(hInstance, tmplt, hPar, dlgproc, lParam);
	gByPassGDI--;

	LOGWID(szDialogBoxIndirectParamW, NULL, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
int __stdcall hookDialogBoxParamA(HINSTANCE hInstance, LPCSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifDialogBoxParamA(hInstance, tmplt, hPar, DlgProc, lParam);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass(hInstance, tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	int    ret = apifDialogBoxParamA(hInstance, tmplt, hPar, dlgproc, lParam);
	gByPassGDI--;

	LOGWID(szDialogBoxParamA, NULL, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int __stdcall hookDialogBoxParamW(HINSTANCE hInstance, LPCWSTR tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifDialogBoxParamW(hInstance, tmplt, hPar, DlgProc, lParam);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass(hInstance, tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	int    ret = apifDialogBoxParamW(hInstance, tmplt, hPar, dlgproc, lParam);
	gByPassGDI--;

	LOGWID(szDialogBoxParamW, NULL, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}

#ifndef _USEDETOURS
// ----------------------------------------------------------------------------
HWND __stdcall hookCreateDialogIndirectParamAorW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam, DWORD flags)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifCreateDialogIndirectParamAorW(hInstance, tmplt, hPar, DlgProc, lParam, flags);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass((LPVOID)tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	HWND   ret = apifCreateDialogIndirectParamAorW(hInstance, tmplt, hPar, dlgproc, lParam, flags);
	gByPassGDI--;

	LOGWID(szCreateDialogIndirectParamAorW, ret, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}

// ----------------------------------------------------------------------------
int  __stdcall hookDialogBoxIndirectParamAorW(HINSTANCE hInstance, LPCDLGTEMPLATEW tmplt, HWND hPar, DLGPROC DlgProc, LPARAM lParam, DWORD flags)
{
	if( gCallSyst || gByPassGDI || !tmplt || !DlgProc )
		return apifDialogBoxIndirectParamAorW(hInstance, tmplt, hPar, DlgProc, lParam, flags);

	GETCALLER();
	gByPassGDI++;
	DLGPROC dlgproc = myDlgProc;

	if( DlgProc && TmpltHasWndClass((LPVOID)tmplt, DlgProc) )
		dlgproc  = DlgProc;
	else
		gDlgProc = DlgProc;

	int    ret = apifDialogBoxIndirectParamAorW(hInstance, tmplt, hPar, dlgproc, lParam, flags);
	gByPassGDI--;

	LOGWID(szDialogBoxIndirectParamAorW, NULL, (LPCSTR)NULL, false);
	LogCaller();
	LOGRET(ret);
	return ret;
}
#endif // _USEDETOURS

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
typedef   std::map<DWORD, HHOOK>             threadVal;
typedef   std::map<DWORD, HHOOK>::iterator   threadValIt;
typedef   std::map<DWORD, HHOOK>::value_type threadValVT;
threadVal ghCWHook; // NOTE: THIS NEEDS TO BE CRITSECT GUARDED
                    // NOTE: THIS IS ESSENTIALLY A TLS VARIABLE
                    // NOTE: COULD USE THIS DATA STRUCT FOR OWN TLS REPLACEMENT
                    //       INSTEAD OF USING UP APP'S SYSTEM TLS SLOTS

// ----------------------------------------------------------------------------
LRESULT CALLBACK MsgBoxProc(int code, WPARAM wParam, LPARAM lParam)
{
	threadValIt it    = ghCWHook.find(GetCurrentThreadId());
	HHOOK       hHook = it != ghCWHook.end() ? it->second : NULL;

	if( hHook )
	{
		if( code == HC_ACTION )
		{
			CWPSTRUCT* pCWPS    = (CWPSTRUCT*)lParam;

			if( pCWPS->message == WM_INITDIALOG )
			{
				LRESULT result  = CallNextHookEx(hHook, code, wParam, lParam);
				DWORD   lerror  = GetLastError();

				UnhookWindowsHookEx(hHook);
				ghCWHook.erase(it);

				if( IsWindowUnicode(pCWPS->hwnd) )
				{
					LONG wndProc =   GetWindowLongW(pCWPS->hwnd, GWL_WNDPROC);
					  SetPropA      (pCWPS->hwnd, IDENTWNDPROCPROP, (HANDLE)wndProc);
					ntSetWindowLongW(pCWPS->hwnd, GWL_WNDPROC, (LONG)WndProcMsg);
				}
				else
				{
					LONG wndProc =   GetWindowLongA(pCWPS->hwnd, GWL_WNDPROC);
					  SetPropA      (pCWPS->hwnd, IDENTWNDPROCPROP, (HANDLE)wndProc);
					  SetWindowLongA(pCWPS->hwnd, GWL_WNDPROC, (LONG)WndProcMsg);
				}

				SetLastError(lerror);
				return result;
			}
		}

		return CallNextHookEx(hHook, code, wParam, lParam);
	}

	return 0;
}

// ----------------------------------------------------------------------------
void MsgBoxHookBeg(bool unicode)
{
	DWORD       tid   = GetCurrentThreadId();
	threadValIt it    = ghCWHook.find(tid);
	HHOOK       hHook = it != ghCWHook.end() ? it->second : NULL;

	if( !hHook )
	{
		ByPassWFSBeg();
		if( unicode )
			hHook = ntSetWindowsHookExW(WH_CALLWNDPROC, MsgBoxProc, NULL, tid);
		else
			hHook =   SetWindowsHookExA(WH_CALLWNDPROC, MsgBoxProc, NULL, tid);
		ghCWHook.insert(threadValVT(tid, hHook));
		ByPassWFSEnd();
	}
}

// ----------------------------------------------------------------------------
void MsgBoxHookEnd()
{
	DWORD       err   = GetLastError();
	DWORD       tid   = GetCurrentThreadId();
	threadValIt it    = ghCWHook.find(tid);
	HHOOK       hHook = it != ghCWHook.end() ? it->second : NULL;

	if( hHook )
	{
		UnhookWindowsHookEx(hHook);
		ghCWHook.erase(it);
	}

	SetLastError(err);
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
int __stdcall hookMessageBoxA(HWND hWnd, LPCSTR text, LPCSTR title, UINT type)
{
	GETCALLER();
	LOGWID(szMessageBoxA, NULL, (LPCSTR)NULL, false);
	LogCaller();

	if( !gCallSyst ) MsgBoxHookBeg(false);
	int ret = apifMessageBoxA(hWnd, text, title, type);
	MsgBoxHookEnd();
	LOGRET(ret);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int __stdcall hookMessageBoxW(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type)
{
	GETCALLER();
	LOGWID(szMessageBoxW, NULL, (LPCSTR)NULL, false);
	LogCaller();

	if( !gCallSyst ) MsgBoxHookBeg(true);
	int ret = apifMessageBoxW(hWnd, text, title, type);
	MsgBoxHookEnd();
	LOGRET(ret);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
int  __stdcall hookMessageBoxExA(HWND hWnd, LPCSTR text, LPCSTR title, UINT type, WORD langId)
{
	GETCALLER();
	LOGWID(szMessageBoxExA, NULL, (LPCSTR)NULL, false);
	LogCaller();

	if( !gCallSyst ) MsgBoxHookBeg(false);
	int ret = apifMessageBoxExA(hWnd, text, title, type, langId);
	MsgBoxHookEnd();
	LOGRET(ret);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int  __stdcall hookMessageBoxExW(HWND hWnd, LPCWSTR text, LPCWSTR title, UINT type, WORD langId)
{
	GETCALLER();
	LOGWID(szMessageBoxExW, NULL, (LPCSTR)NULL, false);
	LogCaller();

	if( !gCallSyst ) MsgBoxHookBeg(true);
	int ret = apifMessageBoxExW(hWnd, text, title, type, langId);
	MsgBoxHookEnd();
	LOGRET(ret);
	return ret;
}

#ifdef _HOOK9x
// ----------------------------------------------------------------------------
int  __stdcall hookMessageBoxIndirectA(MSGBOXPARAMSA* params)
{
	GETCALLER();
	LOGWID(szMessageBoxIndirectA, NULL, (LPCSTR)NULL, false);
	LogCaller();

	if( !gCallSyst ) MsgBoxHookBeg(false);
	int ret = apifMessageBoxIndirectA(params);
	MsgBoxHookEnd();
	LOGRET(ret);
	return ret;
}
#endif

// ----------------------------------------------------------------------------
int  __stdcall hookMessageBoxIndirectW(MSGBOXPARAMSW* params)
{
	GETCALLER();
	LOGWID(szMessageBoxIndirectA, NULL, (LPCSTR)NULL, false);
	LogCaller();

	if( !gCallSyst ) MsgBoxHookBeg(true);
	int ret = apifMessageBoxIndirectW(params);
	MsgBoxHookEnd();
	LOGRET(ret);
	return ret;
}
#endif

#ifdef WIDMETHOD4
// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
struct wndProcHook
{
	WNDPROC wndProc; // the hooked WndProc
	WNDPROC nxtProc; // MCH's pointer to the hooked wndProc's call chain head
};

typedef   std::vector<wndProcHook>                    hooks;
typedef   std::vector<wndProcHook>::iterator          hookIt;
typedef   std::vector<wndProcHook>::reverse_iterator rhookIt;
CritSect  gHookLock;
hooks     gHooks;

// ----------------------------------------------------------------------------
LRESULT __stdcall hookWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	gByPassGDI++;
	LRESULT res  =  0;
	DWORD   err  =  0;
	WNDPROC prcw = (WNDPROC)GetWindowLongA(hWnd, GWL_WNDPROC);
	WNDPROC prcc = (WNDPROC)GetClassLongA (hWnd, GCL_WNDPROC);
	WNDPROC nxt  =  NULL;
	gByPassGDI--;

	gHookLock.Lock();
	rhookIt beg = gHooks.rbegin();
	rhookIt end = gHooks.rend();
	rhookIt hIt;

	for( hIt = beg; hIt != end; ++hIt )
	{
		if( prcw == hIt->wndProc || prcc == hIt->wndProc )
		{
			nxt  =  hIt->nxtProc;
			break;
		}
	}

	gHookLock.Unlock();

	if( nxt )
	{
		res = nxt(hWnd, uMsg, wParam, lParam);
		err = GetLastError();
		res = PostProcMsg(hWnd, uMsg, wParam, lParam, 0, 0, res);
	}

//	gHookLock.Unlock();

	SetLastError(err);
	return res;
}

// ----------------------------------------------------------------------------
void HookClassProc(HWND hWnd, WNDPROC clssProc)
{
	bool ret = false;
	gByPassGDI++;
	if( !clssProc )  ret = true;
	if(  clssProc == DefWindowProcA ) ret = true;
	if(  clssProc == DefWindowProcW ) ret = true;
	if(  clssProc == DefDlgProcA )    ret = true;
	if(  clssProc == DefDlgProcW )    ret = true;
	if(  hWnd && !IsTopWnd(hWnd) )    ret = true;
	gByPassGDI--;
	if( ret ) return;

	gHookLock.Lock();
	WNDPROC nxt = NULL;
	hookIt  beg = gHooks.begin(), end = gHooks.end(), hIt;
	bool    prc = false; // true if class proc is already in the hook list

	for( hIt = beg; hIt != end; ++hIt )
	{
		if( clssProc == hIt->wndProc )
		{
			nxt = hIt->nxtProc;
			prc = true;  // proc is already hooked
			break;
		}
	}

	gHookLock.Unlock();

	if( prc == false )   // proc not hooked
	{
		gByPassGDI++;
		HookCode(clssProc, hookWndProc, (PVOID*)&nxt, NO_SAFE_UNHOOKING | NO_IMPROVED_SAFE_UNHOOKING);
//		HookCode(clssProc, hookWndProc, (PVOID*)&nxt);
		gByPassGDI--;

		if( nxt )
		{
			gHookLock.Lock();
			wndProcHook      wph = { clssProc, nxt };
			gHooks.push_back(wph);
			gHookLock.Unlock();
			LOGMIS("HookClassProc: new proc added to list", (LPCSTR)NULL, true);
		}
	}

//	gHookLock.Unlock();
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
ATOM __stdcall hookRegisterClassA(CONST WNDCLASSA *pWC)
{
	if( gCallSyst || gByPassGDI )
		return apifRegisterClassA(pWC);

	GETCALLER();

	gByPassGDI++;
	ATOM  ret = apifRegisterClassA(pWC);
	DWORD err = GetLastError();
	gByPassGDI--;

	#ifdef _LOGBUILD
	CHAR    msg[1024];
	LPCSTR  cn = HIWORD(pWC->lpszClassName) ? pWC->lpszClassName : "<atom>";
	_snprintf(msg, SIZEOF(msg), "RegisterClassA: name=%s, hInstance=%8.8x, WndProc=%8.8x", cn, pWC->hInstance, pWC->lpfnWndProc);
	LOGMIS (msg, (LPCSTR)NULL, false);
	LogCaller();
	#endif

	if( ret && pWC )
		HookClassProc(NULL, pWC->lpfnWndProc);

//	HookDlgProc();

	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
ATOM __stdcall hookRegisterClassW(CONST WNDCLASSW *pWC)
{
	if( gCallSyst || gByPassGDI )
		return apifRegisterClassW(pWC);

	GETCALLER();

	gByPassGDI++;
	ATOM  ret = apifRegisterClassW(pWC);
	DWORD err = GetLastError();
	gByPassGDI--;

	#ifdef _LOGBUILD
	CHAR    msg[1024];
	LPCWSTR cn = HIWORD(pWC->lpszClassName) ? pWC->lpszClassName : L"<atom>";
	_snprintf(msg, SIZEOF(msg), "RegisterClassW: name=%S, hInstance=%8.8x, WndProc=%8.8x", cn, pWC->hInstance, pWC->lpfnWndProc);
	LOGMIS (msg, (LPCSTR)NULL, false);
	LogCaller();
	#endif

	if( ret && pWC )
		HookClassProc(NULL, pWC->lpfnWndProc);

//	HookDlgProc();

	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
ATOM __stdcall hookRegisterClassExA(CONST WNDCLASSEXA *pWC)
{
	if( gCallSyst || gByPassGDI )
		return apifRegisterClassExA(pWC);

	GETCALLER();

	gByPassGDI++;
	ATOM  ret = apifRegisterClassExA(pWC);
	DWORD err = GetLastError();
	gByPassGDI--;

	#ifdef _LOGBUILD
	CHAR    msg[1024];
	LPCSTR  cn = HIWORD(pWC->lpszClassName) ? pWC->lpszClassName : "<atom>";
	_snprintf(msg, SIZEOF(msg), "RegisterClassExA: name=%s, hInstance=%8.8x, WndProc=%8.8x", cn, pWC->hInstance, pWC->lpfnWndProc);
	LOGMIS (msg, (LPCSTR)NULL, false);
	LogCaller();
	#endif

	if( ret && pWC )
		HookClassProc(NULL, pWC->lpfnWndProc);

//	HookDlgProc();

	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
ATOM __stdcall hookRegisterClassExW(CONST WNDCLASSEXW *pWC)
{
	if( gCallSyst || gByPassGDI )
		return apifRegisterClassExW(pWC);

	GETCALLER();

	gByPassGDI++;
	ATOM  ret = apifRegisterClassExW(pWC);
	DWORD err = GetLastError();
	gByPassGDI--;

	#ifdef _LOGBUILD
	CHAR    msg[1024];
	LPCWSTR cn = HIWORD(pWC->lpszClassName) ? pWC->lpszClassName : L"<atom>";
	_snprintf(msg, SIZEOF(msg), "RegisterClassExW: name=%S, hInstance=%8.8x, WndProc=%8.8x", cn, pWC->hInstance, pWC->lpfnWndProc);
	LOGMIS (msg, (LPCSTR)NULL, false);
	LogCaller();
	#endif

	if( ret && pWC )
		HookClassProc(NULL, pWC->lpfnWndProc);

//	HookDlgProc();

	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}
/*
// ----------------------------------------------------------------------------
BOOL __stdcall hookGetClassInfoA(HINSTANCE hInst, LPCSTR wndClass, LPWNDCLASSA pWC)
{
	GETCALLER();
	LOGWID(szGetClassInfoA, NULL, wndClass, false);
	LogCaller();
	BOOL   ret = apifGetClassInfoA(hInst, wndClass, pWC);
	DWORD  err = GetLastError();
	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
BOOL __stdcall hookGetClassInfoW(HINSTANCE hInst, LPCWSTR wndClass, LPWNDCLASSW pWC)
{
	GETCALLER();
	LOGWID(szGetClassInfoW, NULL, wndClass, false);
	LogCaller();
	BOOL   ret = apifGetClassInfoW(hInst, wndClass, pWC);
	DWORD  err = GetLastError();
	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
DWORD __stdcall hookGetClassLongA(HWND hWnd, int index)
{
	GETCALLER();
	LOGWID(szGetClassLongA, hWnd, (LPCSTR)NULL, false);
	LogCaller();
	DWORD  ret = apifGetClassLongA(hWnd, index);
	DWORD  err = GetLastError();
	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookGetClassLongW(HWND hWnd, int index)
{
	GETCALLER();
	LOGWID(szGetClassLongW, hWnd, (LPCSTR)NULL, false);
	LogCaller();
	DWORD  ret = apifGetClassLongW(hWnd, index);
	DWORD  err = GetLastError();
	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
DWORD __stdcall hookSetClassLongA(HWND hWnd, int index, LONG value)
{
	if( gCallSyst || gByPassGDI )
		return apifSetClassLongA(hWnd, index, value);

	GETCALLER();
	LOGWID(szSetClassLongA, hWnd, (LPCSTR)GetClassLongA(hWnd, GCW_ATOM), false);
	LogCaller();

	if( index == GCL_WNDPROC )
		HookClassProc(hWnd, (WNDPROC)value);

	gByPassGDI++;
	DWORD ret =  apifSetClassLongA(hWnd, index, value);
	DWORD err =  GetLastError();
	gByPassGDI--;

	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
DWORD __stdcall hookSetClassLongW(HWND hWnd, int index, LONG value)
{
	if( gCallSyst || gByPassGDI )
		return apifSetClassLongW(hWnd, index, value);

	GETCALLER();
	LOGWID(szSetClassLongW, hWnd, (LPCSTR)GetClassLongA(hWnd, GCW_ATOM), false);
	LogCaller();

	if( index == GCL_WNDPROC )
		HookClassProc(hWnd, (WNDPROC)value);

	gByPassGDI++;
	DWORD ret =  apifSetClassLongW(hWnd, index, value);
	DWORD err =  GetLastError();
	gByPassGDI--;

	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
LONG __stdcall hookGetWindowLongA(HWND hWnd, int index)
{
	GETCALLER();
	LOGWID(szGetWindowLongA, hWnd, (LPCSTR)NULL, false);
	LogCaller();
	LONG   ret = apifGetWindowLongA(hWnd, index);
	DWORD  err = GetLastError();
	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookGetWindowLongW(HWND hWnd, int index)
{
	GETCALLER();
	LOGWID(szGetWindowLongW, hWnd, (LPCSTR)NULL, false);
	LogCaller();
	LONG   ret = apifGetWindowLongW(hWnd, index);
	DWORD  err = GetLastError();
	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}*/
/*
// ----------------------------------------------------------------------------
LONG __stdcall hookSetWindowLongA(HWND hWnd, int index, LONG value)
{
	if( gCallSyst || gByPassGDI )
		return apifSetWindowLongA(hWnd, index, value);

	GETCALLER();
	LOGWID(szSetWindowLongA, hWnd, (LPCSTR)GetClassLongA(hWnd, GCW_ATOM), false);
	LogCaller();

	if( index == GWL_WNDPROC )
		HookClassProc(hWnd, (WNDPROC)value);

	gByPassGDI++;
	LONG  ret =  apifSetWindowLongA(hWnd, index, value);
	DWORD err =  GetLastError();
	gByPassGDI--;

	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}

// ----------------------------------------------------------------------------
LONG __stdcall hookSetWindowLongW(HWND hWnd, int index, LONG value)
{
	if( gCallSyst || gByPassGDI )
		return apifSetWindowLongW(hWnd, index, value);

	GETCALLER();
	LOGWID(szSetWindowLongW, hWnd, (LPCSTR)GetClassLongA(hWnd, GCW_ATOM), false);
	LogCaller();

	if( index == GWL_WNDPROC )
		HookClassProc(hWnd, (WNDPROC)value);

	gByPassGDI++;
	LONG  ret =  apifSetWindowLongW(hWnd, index, value);
	DWORD err =  GetLastError();
	gByPassGDI--;

	LOGERR(ret,  err);
	SetLastError(err);
	return ret;
}*/

#endif

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
bool IsTopWnd(HWND hWnd)
{
	DWORD  style, exStyle;
	return IsTopWnd(hWnd, style, exStyle);
//	HWND   hPar = (HWND)GetWindowLong(hWnd, GWL_HWNDPARENT);
//	return hPar == NULL || hPar == GetDesktopWindow();
//	return true;
}

// ----------------------------------------------------------------------------
bool IsTopWnd(HWND hWnd, DWORD& style, DWORD& exStyle)
{
	if( !IsWindow(hWnd) ) return false;

	style   = GetWindowLong(hWnd, GWL_STYLE);
	exStyle = GetWindowLong(hWnd, GWL_EXSTYLE);

	return IsTopWnd(style, exStyle);
//	return IsTopWnd(hWnd);
}

// ----------------------------------------------------------------------------
bool IsTopWnd(DWORD style, DWORD exStyle)
{
//	bool ret = false;

//	if( (style   & WS_CAPTION)          == WS_CAPTION )          ret = true;
//	if( (exStyle & WS_OVERLAPPED)       == WS_OVERLAPPED )       ret = true;
//	if( (exStyle & WS_OVERLAPPEDWINDOW) == WS_OVERLAPPEDWINDOW ) ret = true;

//	if( (style   & WS_CHILD)            == WS_CHILD )            ret = false;
//	if( (exStyle & WS_EX_TOOLWINDOW)    == WS_EX_TOOLWINDOW )    ret = false;

//	return ret;

	bool ret =
		((  style & WS_CHILD)            != WS_CHILD)      &&
		(
		((  style & WS_CAPTION)          == WS_CAPTION)    ||
		((exStyle & WS_OVERLAPPED)       == WS_OVERLAPPED) ||
		((exStyle & WS_OVERLAPPEDWINDOW) == WS_OVERLAPPEDWINDOW)
		);

	if( ret && ((exStyle & WS_EX_TOOLWINDOW) == WS_EX_TOOLWINDOW) )
	{
		if( ((style & WS_CAPTION) != WS_CAPTION) &&
			((style & WS_SYSMENU) != WS_SYSMENU) &&
			((style & WS_SIZEBOX) != WS_SIZEBOX) )
			ret = false;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//RECT ButtonLoc(HWND hWnd, int nb, bool desktop, RECT& wr)
RECT ButtonLoc(HWND hWnd, int nb, bool desktop, RECT& wr, bool tool)
{
	GetWindowRect(hWnd, &wr);
	int  ww =  wr.right  - wr.left;
	int  wh =  wr.bottom - wr.top;
	int  iw =  GetSystemMetrics(SM_CXSMICON);
	int  ih =  GetSystemMetrics(SM_CYSMICON);
	int  bw =  GetSystemMetrics(SM_CXSIZEFRAME);
	int  bh =  GetSystemMetrics(SM_CYSIZEFRAME);
	int  ix = -GetSystemMetrics(SM_CXSIZE)*nb - bw + ww;
//	int  iy = (GetSystemMetrics(SM_CYCAPTION) - ih)/2 + bh;
	int  iy = (GetSystemMetrics(tool ? SM_CYSMCAPTION : SM_CYCAPTION) + bh - ih + 1)/2;
	RECT br = { ix, iy, ix+iw, iy+ih };

	if( desktop )
	{
		br.left   += wr.left;
		br.top    += wr.top;
		br.right  += wr.left;
		br.bottom += wr.top;
	}

	return br;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
//void DrawFrame(HWND hWnd, HDC hDC, int nb, bool hasCap)
void DrawFrame(HWND hWnd, HDC hDC, int nb, bool hasCap, bool isTool)
{
	DWORD  color1  = gPipeData.frameInner; // inner border color
	DWORD  color2  = gPipeData.frameOuter; // outer border color
	HBRUSH hBrush1 = gPipeData.drawFrame ? (pCreateSolidBrush ? pCreateSolidBrush(color1)  : NULL) : NULL;
	HBRUSH hBrush2 = gPipeData.drawFrame ? (pCreateSolidBrush ? pCreateSolidBrush(color2)  : NULL) : NULL;
	HRGN   hRgn    = gPipeData.drawFrame ? (pCreateRectRgn    ? pCreateRectRgn(0, 0, 0, 0) : NULL) : NULL;
	int    f       = ghIcoR ? 2 : 1;
	int    h       = ghIcoF ? f + 1 : f;

	RECT wr;
//	RECT br = ButtonLoc(hWnd, nb, false, wr);
	RECT br = ButtonLoc(hWnd, nb, false, wr, isTool);
	int  ix = br.left;
	int  iy = br.top;
	int  iw = br.right  - br.left;
	int  ih = br.bottom - br.top;
	int  ww = wr.right  - wr.left;
	int  wh = wr.bottom - wr.top;

	if( gPipeData.drawIcon && hasCap )
	{
		HICON hIcon = gPipeData.iconDisc ? (gConnd ? ghIcon : ghDisc) : ghIcon;

		if(   hIcon ) DrawIconEx(hDC, ix-0*iw, iy,  hIcon, iw, ih, 0, NULL, DI_NORMAL);
		if(  ghIcoR ) DrawIconEx(hDC, ix-1*iw, iy, ghIcoR, iw, ih, 0, NULL, DI_NORMAL);
		if(  ghIcoF ) DrawIconEx(hDC, ix-f*iw, iy, ghIcoF, iw, ih, 0, NULL, DI_NORMAL);
		if(  ghIcoH ) DrawIconEx(hDC, ix-h*iw, iy, ghIcoH, iw, ih, 0, NULL, DI_NORMAL);
	}

	if( gPipeData.drawFrame )
	{
		if( GetWindowRgn(hWnd, hRgn) != COMPLEXREGION )
		{
			if( pSetRectRgn )
				pSetRectRgn(hRgn, 0, 0, ww, wh);
		}

		if( pFrameRgn )
		{
			pFrameRgn(hDC, hRgn, hBrush1, 2, 2); // draw inner border
			pFrameRgn(hDC, hRgn, hBrush2, 1, 1); // draw outer border
		}

		if( pDeleteObject )
		{
			pDeleteObject(hRgn);
			pDeleteObject(hBrush2);
			pDeleteObject(hBrush1);
		}
	}
}

// ----------------------------------------------------------------------------
void DrawFrame(HWND hWnd, DWORD style, DWORD exStyle, HDC hDC)
{
	bool hasCap  =  (  style & WS_CAPTION)        == WS_CAPTION;
	bool hasExit =  (  style & WS_SYSMENU)        == WS_SYSMENU;
	bool hasMin  =  (  style & WS_MINIMIZEBOX)    == WS_MINIMIZEBOX;
	bool hasMax  = ((  style & WS_MAXIMIZEBOX)    == WS_MAXIMIZEBOX) || hasMin;
	bool hasHelp =  (exStyle & WS_EX_CONTEXTHELP) == WS_EX_CONTEXTHELP;
	bool isTool  =  (exStyle & WS_EX_TOOLWINDOW)  == WS_EX_TOOLWINDOW;

	int nb = 1;   // # of caption buttons - 1 for myself
	if( hasExit ) nb++;
	if( hasMin  ) nb++;
	if( hasMax  ) nb++;
	if( hasHelp ) nb++;
	if( nb > 4  ) nb = 4;

	HDC hFC = hDC == NULL ? GetWindowDC(hWnd) : hDC;

	if( hFC )
	{
//		DrawFrame(hWnd, hFC, nb, hasCap);
		DrawFrame(hWnd, hFC, nb, hasCap, isTool);

		if( hDC == NULL )
			ReleaseDC(hWnd, hFC);
	}
}
/*
// ----------------------------------------------------------------------------
DWORD WINAPI ResizingProc(LPVOID lParam)
{
	RECT   wr;
	HWND   hWnd   = (HWND)lParam;
	GetWindowRect(hWnd, &wr);
	RECT   nr     = wr;
	LPCSTR prop   = APPNAMEA "WndH";

	if( GetPropA(hWnd, prop) != NULL )	// currently shaded - wants to unshade it
	{
		nr.bottom = nr.top + (long)GetPropA(hWnd, prop);
		RemovePropA(hWnd, prop);
	}
	else								// currently normal sized - wants to shade it
	{
		SetPropA(hWnd, prop, (HANDLE)(wr.bottom-wr.top));
		nr.bottom = nr.top + GetSystemMetrics(SM_CYCAPTION);
	}

	int ow = wr.right  - wr.left;
	int oh = wr.bottom - wr.top;
	int nh = nr.bottom - nr.top;
	int dh = abs(nh - oh);
	int s  =     nh < oh ? -1 : 1;
	int h  = 1;

	for( int l = 0; l < dh; l += h )
	{
		SetWindowPos(hWnd, NULL, 0, 0, ow, oh+s*l, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER);
		h *= 2;
	}

	SetWindowPos(hWnd, NULL, 0, 0, ow, oh+s*dh, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER);

	return 0;
}*/
/*
// ----------------------------------------------------------------------------
LRESULT ExecFrame(HWND hWnd, DWORD style, DWORD exStyle, WPARAM wParam, LPARAM lParam, LRESULT ret)
{
	if(  wParam != HTCAPTION ) return ret;

	bool hasCap  =  (  style & WS_CAPTION)        == WS_CAPTION;
	bool hasExit =  (  style & WS_SYSMENU)        == WS_SYSMENU;
	bool hasMin  =  (  style & WS_MINIMIZEBOX)    == WS_MINIMIZEBOX;
	bool hasMax  = ((  style & WS_MAXIMIZEBOX)    == WS_MAXIMIZEBOX) || hasMin;
	bool hasHelp =  (exStyle & WS_EX_CONTEXTHELP) == WS_EX_CONTEXTHELP;
//	bool hasSiz  =  (  style & WS_THICKFRAME)     == WS_THICKFRAME;

	if( !hasCap ) return ret;

	int nb = 1;   // # of caption buttons - 1 for myself
	if( hasExit ) nb++;
	if( hasMin  ) nb++;
	if( hasMax  ) nb++;
	if( hasHelp ) nb++;

	RECT   wr;
	POINTS ps = MAKEPOINTS(lParam);
	POINT  pt = { ps.x, ps.y };
	RECT   br = ButtonLoc(hWnd, nb, true, wr);

	if( PtInRect(&br, pt) )
	{
		DWORD  tid;
		HANDLE hThread = CreateThread (NULL, 0, ResizingProc, hWnd, 0, &tid);
		if(    hThread ) ext::CloseHandle(hThread);
	}

	return ret;
}*/
/*
// ----------------------------------------------------------------------------
LRESULT GetIcon(HWND hWnd, HICON hIcon)
{
	ICONINFO ii;
	RECT     r = { 0, 0, 32, 32 };

	GetIconInfo(hIcon, &ii);

	HDC     hDC    = CreateCompatibleDC(NULL);
	HGDIOBJ hDCBmp = SelectObject(hDC, ii.hbmColor);
	HBRUSH  hBrush = CreateSolidBrush(RGB(255, 0, 0));

	FrameRect(hDC, &r, hBrush);
	SelectObject(hDC, hDCBmp);
	DeleteObject(hBrush);
	DeleteDC(hDC);

	HICON   hIcoN  = CreateIconIndirect(&ii);

	DeleteObject(ii.hbmColor);
	DeleteObject(ii.hbmMask);

	return (LRESULT)hIcoN;
}*/
/*
// ----------------------------------------------------------------------------
void SetIcon(HWND hWnd, HICON hIcon)
{
	ICONINFO ii;
	RECT     r = { 0, 0, 32, 32 };

	GetIconInfo(hIcon, &ii);

	HDC     hDC    = CreateCompatibleDC(NULL);
	HGDIOBJ hDCBmp = SelectObject(hDC, ii.hbmColor);
	HBRUSH  hBrush = CreateSolidBrush(RGB(255, 0, 0));

	FrameRect(hDC, &r, hBrush);
	SelectObject(hDC, hDCBmp);
	DeleteObject(hBrush);
	DeleteDC(hDC);

	HICON   hIcoN  = CreateIconIndirect(&ii);

	DeleteObject(ii.hbmColor);
	DeleteObject(ii.hbmMask);

	gByPassGDI++;
	SendMessage(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcoN);
	gByPassGDI--;
}*/

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT PreProcMsg(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	LRESULT ret = 0;

/*	switch( uMsg )
	{
	case WM_CREATE:
	case WM_NCCREATE:
		{
			DWORD style, exStyle;
			if( !hWnd || !IsTopWnd(hWnd, style, exStyle) ) break;

			CREATESTRUCT* pCS = (CREATESTRUCT*)lParam;
			if( !pCS ) break;

			CHAR wclass[MAXPATH], path[MAXPATH];

			gByPassFS++;
			GetClassNameA(hWnd, wclass, SIZEOF(wclass));
			GetModuleFileNameA(NULL, path, SIZEOF(path));
			astring sect = astring(path) + ":" + wclass;
			astring prof = astring("C:\\myProjects\\PortaPotty\\Testbed\\jauntePE_pinWnd.ini");
			int x  = GetPrivateProfileInt(sect.c_str(), "X", 65535, prof.c_str());
			int y  = GetPrivateProfileInt(sect.c_str(), "Y", 65535, prof.c_str());
			if( x != 65535 ) pCS->x = x;
			if( y != 65535 ) pCS->y = y;
			gByPassFS--;

			#ifdef _LOGBUILD
			if( x != 65535 && y != 65535 )
				LogIt("PreProcMsg::NCCreate - set window pos", NULL, sect.c_str());
			#endif

			if( x != 65535 || y != 65535 ) break;

			RECT wr;
			CHAR sx[16], sy[16];
			gByPassFS++;
			GetWindowRect(hWnd, &wr);
			itoa(wr.left, sx, 10);
			itoa(wr.top,  sy, 10);
			WritePrivateProfileString(sect.c_str(), "X", sx, prof.c_str());
			WritePrivateProfileString(sect.c_str(), "Y", sy, prof.c_str());
			gByPassFS--;

			#ifdef _LOGBUILD
			LogIt("PreProcMsg::NCCreate - saved window pos", NULL, sect.c_str());
			#endif
		}
		break;

	case WM_EXITSIZEMOVE:
		{
			DWORD style, exStyle;
			if( !hWnd || !IsTopWnd(hWnd, style, exStyle) ) break;

			RECT wr;
			gByPassFS++;
			GetWindowRect(hWnd, &wr);
			CHAR wclass[MAXPATH], path[MAXPATH], sx[16], sy[16];
			GetClassNameA(hWnd, wclass, SIZEOF(wclass));
			GetModuleFileNameA(NULL, path, SIZEOF(path));
			astring sect = astring(path) + ":" + wclass;
			astring prof = astring("C:\\myProjects\\PortaPotty\\Testbed\\jauntePE_pinWnd.ini");
			itoa(wr.left, sx, 10);
			itoa(wr.top,  sy, 10);
			WritePrivateProfileString(sect.c_str(), "X", sx, prof.c_str());
			WritePrivateProfileString(sect.c_str(), "Y", sy, prof.c_str());
			gByPassFS--;

			#ifdef _LOGBUILD
			LogIt("PreProcMsg::ExitSizeMove - saved window pos", NULL, sect.c_str());
			#endif
		}
		break;
	}*/

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
LRESULT PostProcMsg(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD style, DWORD exStyle, LRESULT ret)
{
	switch( uMsg )
	{
	case WM_ERASEBKGND:
	case WM_NCACTIVATE:
	case WM_NCCREATE:
	case WM_NCPAINT:
	case WM_SETTEXT:
	case WM_WINDOWPOSCHANGING:
		{
			bool topWnd = style || exStyle ? true : IsTopWnd(hWnd, style, exStyle);
			if(  topWnd )
				 DrawFrame(hWnd, style, exStyle);
		}
		break;

//#ifdef _WIN2K
	case WM_DEVICECHANGE:
		{
			if( !gPipeData.flashDisc  && !gPipeData.iconDisc )      break;

			DEV_BROADCAST_HDR*    pDBH = (DEV_BROADCAST_HDR*)   lParam;
			DEV_BROADCAST_VOLUME* pDBV = (DEV_BROADCAST_VOLUME*)lParam;

			if( wParam                != DBT_DEVICEARRIVAL &&
				wParam                != DBT_DEVICEREMOVECOMPLETE ) break;
			if( pDBH->dbch_devicetype != DBT_DEVTYP_VOLUME )        break;

			bool  media    = pDBV->dbcv_flags == DBTF_MEDIA;
			ULONG homemask = 0x00000001       << (*gaexePath - 'A');

			if( !(pDBV->dbcv_unitmask &  homemask) )                break;

			gConnd = wParam == DBT_DEVICEARRIVAL;

			if( gPipeData.flashDisc )
			{
#ifdef _WIN95
				FlashWindow(hWnd, gConnd ? FALSE : TRUE);
#else
				FLASHWINFO fwi = { sizeof(fwi), hWnd, FLASHW_STOP, 0, 0 };
				fwi.dwFlags    =   gConnd ? FLASHW_STOP : FLASHW_ALL | FLASHW_TIMER;
				FlashWindowEx(&fwi);
#endif
			}

			if( gPipeData.iconDisc )
				RedrawWindow(hWnd, NULL, NULL, RDW_FRAME | RDW_INVALIDATE | RDW_UPDATENOW);
		}
		break;
//#endif // _WIN2K

	case WM_SIZE:
		{
#ifdef USETOTRAY
			if( gMinToTray && wParam == SIZE_MINIMIZED )
			{
				ByPassWFSBeg();
				HMODULE hShell = LoadLibraryA("shell32.dll");
				typedef HRES (__stdcall *tdShell_NotifyIconA)(DWORD msg, PNOTIFYICONDATA pNID);
				tdShell_NotifyIconA pShell_NotifyIconA = hShell ? (tdShell_NotifyIconA)GetProcAddress(hShell, "Shell_NotifyIconA") : NULL;
				ByPassWFSEnd();

				if( pShell_NotifyIconA )
				{
					HICON          hIcon =  (HICON)SendMessageA (hWnd, WM_GETICON, ICON_SMALL, 0);
					if( !hIcon )   hIcon =  (HICON)SendMessageA (hWnd, WM_GETICON, ICON_BIG,   0);
					if( !hIcon )   hIcon =  (HICON)GetClassLongA(hWnd, GCL_HICONSM);
					if( !hIcon )   hIcon =  (HICON)GetClassLongA(hWnd, GCL_HICON);
					if( !hIcon )   hIcon =   ghIcon;
					if( !hIcon )   hIcon =   LoadIconA(NULL, IDI_APPLICATION);
					NOTIFYICONDATA nid   = { sizeof(nid), hWnd, (UINT)hWnd, NIF_ICON | NIF_MESSAGE | NIF_TIP, gMinToTrayMsg, hIcon };

					const int max        =   SIZEOF(nid.szTip);
					CHAR      txt[max]   =  "";
					CHAR      tip[max*2] =  "Click to restore: ";

					GetWindowTextA(hWnd, txt, SIZEOF(txt));
					strcat (tip,         txt);
					strncpy(nid.szTip,   tip, max);

					if( strlen(tip) > max-1 )
						strcpy(nid.szTip+max-4, "...");

					pShell_NotifyIconA(NIM_ADD, &nid);
					ShowWindow(hWnd, SW_HIDE);
				}

				if( hShell )
					FreeLibrary(hShell);
			}
#endif

#ifdef USEREDUCE
			if( gReduceMem && (wParam == SIZE_MINIMIZED || wParam == SIZE_MAXHIDE) )
			{
				if( gReduceMem == 1 )
				{
					if( IsWindowUnicode(hWnd) )
						DefWindowProcW (hWnd, uMsg, wParam, lParam)
					else
						DefWindowProcA (hWnd, uMsg, wParam, lParam);
				}

				if( gReduceMem == 2 )
					ReduceMemory();
			}
#endif
		}
		break;

	default:
		{
#ifdef USETOTRAY
			if( gMinToTray && uMsg == gMinToTrayMsg )
			{
				if( lParam == WM_LBUTTONDOWN )
				{
					ShowWindow(hWnd, SW_SHOW);
					ShowWindow(hWnd, SW_RESTORE);
					ShowWindow(hWnd, SW_SHOWNORMAL);

					ByPassWFSBeg();
					HMODULE hShell = LoadLibraryA("shell32.dll");
					typedef HRES (__stdcall *tdShell_NotifyIconA)(DWORD msg, PNOTIFYICONDATA pNID);
					tdShell_NotifyIconA pShell_NotifyIconA = hShell ? (tdShell_NotifyIconA)GetProcAddress(hShell, "Shell_NotifyIconA") : NULL;
					ByPassWFSEnd();

					if( pShell_NotifyIconA )
					{
						NOTIFYICONDATA nid = { sizeof(nid), hWnd, (UINT)hWnd };
						pShell_NotifyIconA(NIM_DELETE, &nid);
					}

					if( hShell )
						FreeLibrary(hShell);
				}
			}
#endif
		}
		break;
	}

	return ret;
}

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------
#ifdef _WIN2K
// ----------------------------------------------------------------------------
BOOL CALLBACK EnumMonitorsProc(HMONITOR hMon, HDC hDC, LPRECT pRect, LPARAM lParam)
{
	std::vector<RECT>* mlist = (std::vector<RECT>*)lParam;
	mlist->push_back(*pRect);
	return TRUE;
}
#endif

// ----------------------------------------------------------------------------
bool FixWndPos(LPCVOID clsName, bool ansi, int& wx, int& wy, int& ww, int& wh)
{
	int       fm, fc, fx, fy, fw, fh;
	astring   sect   = "WndPos::";
	jpeKeyVal jkvs[] =
	{
		jkvInt, "M", &fm,
		jkvInt, "C", &fc,
		jkvInt, "X", &fx,
		jkvInt, "Y", &fy,
		jkvInt, "W", &fw,
		jkvInt, "H", &fh
	};

	int  nx  = wx;
	int  ny  = wy;
	int  nw  = ww;
	int  nh  = wh;
	bool set = false;
	bool ret = false;

	fm = fc  = fx = fy  = fw = fh = CW_USEDEFAULT;

	if( clsName )
	{
		if( HIWORD((DWORD)clsName) )
		{
			if( ansi )
				sect += (LPCSTR)clsName;
			else
				sect += WCharToChar((LPCWSTR)clsName);
		}
		else
		{
			CHAR atmName[256];
			if( GlobalGetAtomNameA(LOWORD((DWORD)clsName), atmName, SIZEOF(atmName)) )
				sect += atmName;
		}
	}

	GetIniSectVals(sect.c_str(), jkvs, SIZEOF(jkvs));

	if( fm  != CW_USEDEFAULT )   set = true;
	if( fc  != CW_USEDEFAULT )   set = true;
	if( fx  != CW_USEDEFAULT ) { set = true; nx = fx; }
	if( fy  != CW_USEDEFAULT ) { set = true; ny = fy; }
	if( fw  != CW_USEDEFAULT ) { set = true; nw = fw; }
	if( fh  != CW_USEDEFAULT ) { set = true; nh = fh; }

	bool bad = ((nx == CW_USEDEFAULT) && (fc == 1 || fc == 3)) ||
			   ((nw == CW_USEDEFAULT) && (fc == 1 || fc == 3)) ||
			   ((ny == CW_USEDEFAULT) && (fc == 2 || fc == 3)) ||
			   ((nh == CW_USEDEFAULT) && (fc == 2 || fc == 3));

	if( !bad && set )
	{
#ifdef _WIN2K
		int sm  = GetSystemMetrics(SM_CMONITORS);
#else
		int sm  = 1;
#endif
		if( fm >= 0 && fm < sm && fc >= 0 && fc < 4 )
		{
			std::vector<RECT>   mlist;
#ifdef _WIN2K
			EnumDisplayMonitors(NULL, NULL, EnumMonitorsProc, (LPARAM)&mlist);
#else
			mlist[fm].left   = mlist[fm].top = 0;
			mlist[fm].right  = GetSystemMetrics(SM_CXSCREEN);
			mlist[fm].bottom = GetSystemMetrics(SM_CYSCREEN);
#endif

			int sx = mlist[fm].left;
			int sy = mlist[fm].top;
			int sw = mlist[fm].right  - mlist[fm].left;
			int sh = mlist[fm].bottom - mlist[fm].top;

			ww = nw;
			wh = nh;

			switch( fc )
			{
			case 0: wx = sx + nx;           wy = sy + ny;           break; // top-left
			case 1: wx = sx + sw - nx - ww; wy = sy + ny;           break; // top-right
			case 2: wx = sx + nx;           wy = sy + sh - ny - wh; break; // bottom-left
			case 3: wx = sx + sw - nx - ww; wy = sy + sh - ny - wh; break; // bottom-right
			}

			ret = true;
		}
	}

	return ret;
}

} // namespace wid

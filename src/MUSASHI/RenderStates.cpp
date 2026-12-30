/* JSRF Decompilation: MUSASHI/RenderStates.cpp
The render states of CMGameGL.
*/

#include "MGameGL.hpp"

// Address: 0x001503F0
// Status: matching
HRESULT __stdcall CMGameGL::SetFillMode(int mode) {
	switch (mode) {
	case eFILLMODE_WIREFRAME:
		D3DDevice_SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
		return 0;
	case eFILLMODE_SOLID:
		D3DDevice_SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
		return 0;
	case eFILLMODE_POINT:
		D3DDevice_SetRenderState(D3DRS_FILLMODE, D3DFILL_POINT);
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00150440
// Status: matching
HRESULT __stdcall CMGameGL::SetCullMode(int mode) {
	switch (mode) {
	case eCULLMODE_NONE:
		D3DDevice_SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		return 0;
	case eCULLMODE_CW:
		D3DDevice_SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
		return 0;
	}
	D3DDevice_SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	return 0;
}

// Address: 0x00150480
// Status: matching
HRESULT __stdcall CMGameGL::SetEdgeAntiAlias(DWORD value) {
	D3DDevice_SetRenderState(D3DRS_EDGEANTIALIAS, value);
	return 0;
}

// Address: 0x00150490
// Status: matching
HRESULT __stdcall CMGameGL::IgnoreSetting(DWORD unused) {
	return 1;
}

// Address: 0x001504A0
// Status: matching
HRESULT __stdcall CMGameGL::SetFogColour(D3DCOLOR colour) {
	D3DDevice_SetRenderState(D3DRS_FOGCOLOR, colour);
	return 0;
}

// Address: 0x001504B0
// Status: matching
HRESULT __stdcall CMGameGL::NotSupported(DWORD unused) {
	return E_NOTIMPL;
}

HRESULT __stdcall CMGameGL::NotSupportedAlt(DWORD unused) {
	return E_NOTIMPL;
}

// Address: 0x001504C0
// Status: matching
HRESULT __stdcall CMGameGL::SetNormalizeNormals(DWORD value) {
	D3DDevice_SetRenderState(D3DRS_NORMALIZENORMALS, value);
	return 0;
}

// Address: 0x001504D0
// Status: matching
HRESULT __stdcall CMGameGL::setRenderState(int state, DWORD val) {
	D3DDevice_SetRenderState((D3DRENDERSTATETYPE)state, val);
	return 0;
}

// Address: 0x001507C0
// Status: matching
HRESULT __stdcall CMGameGL::getRenderState(int state, DWORD * out) {
	D3DDevice_GetRenderState((D3DRENDERSTATETYPE)state, out);
	return 1;
}

// Address: 0x001507E0
// Status: matching
HRESULT __stdcall CMGameGL::SetSmoothShading(BOOL value) {
	DWORD v = value ? D3DSHADE_GOURAUD : D3DSHADE_FLAT;
	D3DDevice_SetRenderState(D3DRS_SHADEMODE, v);
	return 0;
}

// Address: 0x00150810
// Status: matching
HRESULT __stdcall CMGameGL::SetDitherEnable(DWORD value) {
	D3DDevice_SetRenderState(D3DRS_DITHERENABLE, value);
	return 0;
}

// Address: 0x00150830
// Status: matching
HRESULT __stdcall CMGameGL::setSpecularEnable(BOOL value) {
	D3DDevice_SetRenderState(D3DRS_SPECULARENABLE, value);
	return 0;
}

// Address: 0x00150850
// Status: matching
HRESULT __stdcall CMGameGL::setLighting(BOOL value) {
	D3DDevice_SetRenderState(D3DRS_LIGHTING, value);
	return 0;
}

// Address: 0x00150870
// Status: matching
HRESULT __stdcall CMGameGL::SetColorVertex(DWORD value) {
	D3DDevice_SetRenderState(D3DRS_COLORVERTEX, value);
	return 0;
}

// Address: 0x00150890
// Status: matching
HRESULT __stdcall CMGameGL::setAlphaBlendEnabled(BOOL value) {
	D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, value);
	return 0;
}

// Address: 0x001508B0
// Status: matching
HRESULT __stdcall CMGameGL::SetBlendFunc(DWORD src, DWORD dst) {
	D3DDevice_SetRenderState(D3DRS_SRCBLEND, src);
	D3DDevice_SetRenderState(D3DRS_DESTBLEND, dst);
	return 0;
}

// Address: 0x001508F0
// Status: matching
HRESULT __stdcall CMGameGL::SetAlphaTestEnable(DWORD value) {
	D3DDevice_SetRenderState(D3DRS_ALPHATESTENABLE, value);
	return 0;
}

// Address: 0x00150910
// Status: matching
HRESULT __stdcall CMGameGL::SetDepthWriteEnable(DWORD value) {
	D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, value);
	return 0;
}

// Address: 0x00150930
// Status: matching
HRESULT __stdcall CMGameGL::SetDepthFunc(DWORD value) {
	D3DDevice_SetRenderState(D3DRS_ZFUNC, value);
	return 0;
}

// Address: 0x00150950
// Status: matching
HRESULT __stdcall CMGameGL::setFogEnable(BOOL value) {
	D3DDevice_SetRenderState(D3DRS_FOGENABLE, value);
	return 0;
}

// Address: 0x00150970
// Status: matching
HRESULT __stdcall CMGameGL::SetFogTable(DWORD start, DWORD end, float density) {
	if (density != 0.0f) {
		D3DDevice_SetRenderState(D3DRS_FOGSTART, start);
		D3DDevice_SetRenderState(D3DRS_FOGEND, end);
		D3DDevice_SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
		D3DDevice_SetRenderState(D3DRS_FOGDENSITY, *(DWORD *)&density);
		return 0;
	}
	D3DDevice_SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
	return 0;
}

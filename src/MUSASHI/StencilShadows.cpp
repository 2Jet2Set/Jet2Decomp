/* JSRF Decompilation: MUSASHI/StencilShadows.cpp
The states of the stencil with which CMGameGL draws the shadow volumes.
*/

#include "MGameGL.hpp"

// Address: 0x00264D54
D3DVECTOR4 g_shadowColour = { 0 };
// Address: 0x00264D64
BOOL g_reverseCull = 0;

// Address: 0x00151120
// Status: matching
HRESULT __stdcall CMGameGL::setStencilEnable(BOOL value) {
	D3DDevice_SetRenderState(D3DRS_STENCILENABLE, value);
	return 0;
}

// Address: 0x00151130
// Status: matching
HRESULT CMGameGL::ResetShadowColour(MGLCLASS * params) {
	g_shadowColour.x = 0.0f;
	g_shadowColour.y = 0.0f;
	g_shadowColour.z = 0.0f;
	g_shadowColour.w = 0.5f;
	return 0;
}

// Address: 0x00151160
// Status: matching
HRESULT __stdcall CMGameGL::SetShadowColour(DWORD packed) {
	UnpackColour(&g_shadowColour, packed);
	return 0;
}

// Address: 0x00151180
// Status: matching
HRESULT __stdcall CMGameGL::setReverseCull(DWORD value) {
	g_reverseCull = value;
	D3DDevice_SetRenderState(D3DRS_STENCILENABLE, TRUE);
	return 0;
}

// Address: 0x001511A0
// Status: matching
HRESULT __stdcall CMGameGL::EnableStencil() {
	D3DDevice_SetRenderState(D3DRS_STENCILENABLE, TRUE);
	return 0;
}

// Address: 0x001511B0
// Status: matching
HRESULT __stdcall CMGameGL::setStencilSettings(DWORD pass, DWORD func, DWORD ref) {
	D3DDevice_SetRenderState(D3DRS_STENCILREF, ref);
	D3DDevice_SetRenderState(D3DRS_STENCILPASS, pass);
	D3DDevice_SetRenderState(D3DRS_STENCILFUNC, func);
	return 0;
}

// Address: 0x00151200
// Status: matching
// The first pass: the front faces count the stencil up and nothing is seen. With g_reverseCull it is the back faces that
// lie behind something.
HRESULT __stdcall CMGameGL::SetStencilIncrementState() {
	if (g_reverseCull == 1) {
		D3DDevice_SetRenderState(D3DRS_ZFUNC, D3DCMP_GREATEREQUAL);
		D3DDevice_SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
	} else {
		D3DDevice_SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	}
	D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	D3DDevice_SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
	D3DDevice_SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
	D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
	D3DDevice_SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_INCRSAT);
	D3DDevice_SetRenderState(D3DRS_STENCILREF, 1);
	return 0;
}

// Address: 0x001512E0
// Status: matching
HRESULT __stdcall CMGameGL::SetStencilDecrementState() {
	D3DDevice_SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_DECRSAT);
	D3DDevice_SetRenderState(D3DRS_STENCILREF, 1);
	D3DDevice_SetRenderState(D3DRS_CULLMODE, g_reverseCull == 1 ? D3DCULL_CCW : D3DCULL_CW);
	return 0;
}

// Address: 0x00151330
// Status: matching
// Darkens the screen, or the rectangle, with g_shadowColour where the stencil is set.
HRESULT __stdcall CMGameGL::DrawScreenQuad(RECT * rect) {
	float x1, y1, x2, y2;
	D3DDevice_SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	D3DDevice_SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	D3DDevice_SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);
	D3DDevice_SetRenderState(D3DRS_STENCILFUNC, D3DCMP_LESSEQUAL);
	D3DDevice_SetRenderState(D3DRS_STENCILREF, 1);
	D3DDevice_SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
	D3DDevice_SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	D3DDevice_SetVertexShader(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1);
	D3DDevice_Begin(D3DPT_TRIANGLESTRIP);
	D3DDevice_SetVertexData4f(D3DVSDE_DIFFUSE, g_shadowColour.x, g_shadowColour.y, g_shadowColour.z, g_shadowColour.w);
	D3DDevice_SetVertexData4f(D3DVSDE_SPECULAR, 0.0f, 0.0f, 0.0f, 0.0f);
	if (rect != 0) {
		x1 = (float)rect->left;
		y1 = (float)rect->top;
		x2 = (float)rect->right;
		y2 = (float)rect->bottom;
	} else {
		x1 = y1 = 0.0f;
		x2 = (float)this->viewportWidth;
		y2 = (float)this->viewportHeight;
	}
	D3DDevice_SetVertexData2f(D3DVSDE_TEXCOORD0, 0.0f, 0.0f);
	D3DDevice_SetVertexData4f(D3DVSDE_VERTEX, x1, y1, 0.5f, 0.5f);
	D3DDevice_SetVertexData2f(D3DVSDE_TEXCOORD0, 1.0f, 0.0f);
	D3DDevice_SetVertexData4f(D3DVSDE_VERTEX, x2, y1, 0.5f, 0.5f);
	D3DDevice_SetVertexData2f(D3DVSDE_TEXCOORD0, 0.0f, 1.0f);
	D3DDevice_SetVertexData4f(D3DVSDE_VERTEX, x1, y2, 0.5f, 0.5f);
	D3DDevice_SetVertexData2f(D3DVSDE_TEXCOORD0, 1.0f, 1.0f);
	D3DDevice_SetVertexData4f(D3DVSDE_VERTEX, x2, y2, 0.5f, 0.5f);
	D3DDevice_End();
	D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	D3DDevice_SetRenderState(D3DRS_STENCILENABLE, FALSE);
	return 0;
}

// Address: 0x00151520
// Status: matching
HRESULT __stdcall CMGameGL::SetStencilReplaceState() {
	D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	D3DDevice_SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
	D3DDevice_SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
	D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_REPLACE);
	D3DDevice_SetRenderState(D3DRS_STENCILREF, 1);
	D3DDevice_SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
	return 0;
}

// Address: 0x001515D0
// Status: matching
HRESULT __stdcall CMGameGL::SetStencilTestState(int mode) {
	DWORD func;
	switch (mode) {
	case eSTENCILTEST_CLEAR:
		func = D3DCMP_GREATER;
		break;
	case eSTENCILTEST_SET:
		func = D3DCMP_LESSEQUAL;
		break;
	default:
		return E_INVALIDARG;
	}
	D3DDevice_SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	D3DDevice_SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	D3DDevice_SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);
	D3DDevice_SetRenderState(D3DRS_STENCILFUNC, func);
	return 0;
}

// Address: 0x00151670
// Status: matching
HRESULT __stdcall CMGameGL::DisableStencil() {
	D3DDevice_SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	D3DDevice_SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	D3DDevice_SetRenderState(D3DRS_STENCILENABLE, FALSE);
	return 0;
}

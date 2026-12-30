/* JSRF Decompilation: MUSASHI/PointSprites.cpp
The states of CMGameGL for lines and points.
*/

#include "MGameGL.hpp"

// Address: 0x00150FA0
// Status: matching
HRESULT __stdcall CMGameGL::SetLineWidth(DWORD value) {
	D3DDevice_SetRenderState(D3DRS_LINEWIDTH, value);
	return 0;
}

// Address: 0x00150FB0
// Status: matching
HRESULT __stdcall CMGameGL::SetVertexBlend(int value) {
	D3DDevice_SetRenderState(D3DRS_VERTEXBLEND, value != 0);
	return 0;
}

// Address: 0x00150FD0
// Status: matching
HRESULT __stdcall CMGameGL::NotSupportedNoArgs() {
	return E_NOTIMPL;
}

HRESULT __stdcall CMGameGL::NotSupportedNoArgsAlt() {
	return E_NOTIMPL;
}

// Address: 0x00150FE0
// Status: matching
// Points get the texture of the first stage, which the hardware wants in the fourth, and a size in the units of the world.
HRESULT __stdcall CMGameGL::EnablePointSprites(float pointSize) {
	D3DBaseTexture * tex = 0;
	D3DDevice_GetTexture(0, &tex);
	D3DDevice_SetTexture(3, tex);
	tex->Release();
	float h = (float)g_viewport.Height;
	DWORD state;
	D3DDevice_GetTextureStageState(0, D3DTSS_COLOROP, &state);
	D3DDevice_SetTextureStageState(3, D3DTSS_COLOROP, state);
	D3DDevice_GetTextureStageState(0, D3DTSS_COLORARG1, &state);
	D3DDevice_SetTextureStageState(3, D3DTSS_COLORARG1, state);
	D3DDevice_GetTextureStageState(0, D3DTSS_COLORARG2, &state);
	D3DDevice_SetTextureStageState(3, D3DTSS_COLORARG2, state);
	D3DDevice_GetTextureStageState(0, D3DTSS_ALPHAOP, &state);
	D3DDevice_SetTextureStageState(3, D3DTSS_ALPHAOP, state);
	D3DDevice_GetTextureStageState(0, D3DTSS_ALPHAARG1, &state);
	D3DDevice_SetTextureStageState(3, D3DTSS_ALPHAARG1, state);
	D3DDevice_GetTextureStageState(0, D3DTSS_ALPHAARG2, &state);
	D3DDevice_SetTextureStageState(3, D3DTSS_ALPHAARG2, state);
	D3DDevice_SetRenderState(D3DRS_POINTSPRITEENABLE, TRUE);
	h = h / this->focalLength;
	D3DDevice_SetRenderState(D3DRS_POINTSCALEENABLE, TRUE);
	D3DDevice_SetRenderState(D3DRS_POINTSIZE, *(DWORD *)&pointSize);
	float scale = h * h;
	D3DDevice_SetRenderState(D3DRS_POINTSCALE_C, *(DWORD *)&scale);
	return 0;
}

// Address: 0x001510D0
// Status: matching
HRESULT __stdcall CMGameGL::DisablePointSprites() {
	D3DDevice_SetTexture(3, 0);
	D3DDevice_SetTextureStageState(3, D3DTSS_COLOROP, D3DTOP_DISABLE);
	D3DDevice_SetTextureStageState(3, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	float size = 1.0f;
	D3DDevice_SetRenderState(D3DRS_POINTSIZE, *(DWORD *)&size);
	D3DDevice_SetRenderState(D3DRS_POINTSPRITEENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_POINTSCALEENABLE, FALSE);
	return 0;
}

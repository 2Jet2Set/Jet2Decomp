/* JSRF Decompilation: MUSASHI/FrameDrawing.cpp
CMGameGL's frame: clearing and swapping, the render target, and drawing from vertices in memory. The counters of the frame
count lines and points as triangles.
*/

#include "MGameGL.hpp"

// Address: 0x00264C14
D3DCOLOR g_clearColour = 0;
// The vertex shader or format that was selected last, and the one that the device has
// Address: 0x00264C18
DWORD g_selectedShader = 0;
// Address: 0x00264C1C
DWORD g_currentShader = 0;

// Address: 0x0014D020
// Status: matching
void __stdcall CMGameGL::setClearColour(D3DCOLOR colour) {
	g_clearColour = colour;
}

// Address: 0x0014D030
// Status: matching
// The flags -1 are the colour, the depth, and the stencil if there is one.
HRESULT __stdcall CMGameGL::clear(DWORD flags) {
	if (flags == 0xFFFFFFFF) {
		flags = D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER;
		if (this->includeStencilForClearing != 0) {
			flags = D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL;
		}
	}
	g_currentShader = 0;
	D3DDevice_Clear(0, 0, flags, g_clearColour, 1.0f, 0);
	return 0;
}

// Address: 0x0014D080
// Status: matching
HRESULT __stdcall CMGameGL::BeginScene() {
	return 0;
}

HRESULT __stdcall CMGameGL::EndScene() {
	return 0;
}

// Address: 0x0014D090
// Status: matching
HRESULT __stdcall CMGameGL::swapDefault() {
	this->calculatePerformance();
	unsetTexture(this);
	g_currentShader = 0;
	D3DDevice_Swap(D3DSWAP_DEFAULT);
	this->resetPerfCounters();
	return 0;
}

// Address: 0x0014D0D0
// Status: matching
void __stdcall CMGameGL::swapFinish() {
	D3DDevice_Swap(D3DSWAP_FINISH);
	this->resetPerfCounters();
}

// Address: 0x0014D0F0
// Status: matching
HRESULT __stdcall CMGameGL::GetRenderTargetIndex(int * out) {
	if (out != 0) {
		*out = this->renderTargetIndex;
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x0014D110
// Status: matching
// Swaps without copying to the front buffer, and tells the size and the format of the picture. swapFinish ends the frame.
HRESULT __stdcall CMGameGL::SwapBuffers(UINT * out, DWORD unused) {
	this->calculatePerformance();
	unsetTexture(this);
	g_currentShader = 0;
	D3DSurface * frontBuf = 0;
	D3DDevice_GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &frontBuf);
	if (frontBuf != 0) {
		frontBuf->Release();
		D3DDevice_Swap(D3DSWAP_BYPASSCOPY);
		D3DSurface * backBuf = 0;
		D3DDevice_GetBackBuffer(-1, D3DBACKBUFFER_TYPE_MONO, &backBuf);
		if (backBuf != 0) {
			backBuf->Release();
			if (out != 0) {
				D3DSURFACE_DESC desc;
				frontBuf->GetDesc(&desc);
				out[0] = desc.Width;
				out[1] = desc.Height;
				out[2] = this->IndexFromFormat(desc.Format);
			}
			return 0;
		}
		D3DDevice_Swap(D3DSWAP_FINISH);
	} else {
		D3DDevice_Swap(D3DSWAP_DEFAULT);
	}
	this->resetPerfCounters();
	return E_FAIL;
}

// Address: 0x0014D1E0
// Status: matching
HRESULT __stdcall CMGameGL::SetVertexShader(DWORD shader, DWORD stride) {
	this->vertexStride = stride;
	g_currentShader = shader;
	D3DDevice_SetVertexShader(shader);
	return 0;
}

// Address: 0x0014D200
// Status: matching
HRESULT __stdcall CMGameGL::DrawTriangleStrip(PVOID vertices, UINT vertexCount) {
	UINT triangles = vertexCount - 2;
	this->perfCounters.frameTriangleCnt += triangles;
	this->perfCounters.drawCallCount++;
	D3DDevice_DrawVerticesUP(D3DPT_TRIANGLESTRIP, triangles + 2, vertices, this->vertexStride);
	return 0;
}

// Address: 0x0014D230
// Status: matching
HRESULT __stdcall CMGameGL::DrawTriangleList(PVOID vertices, UINT vertexCount) {
	UINT triangles = vertexCount / 3;
	this->perfCounters.frameTriangleCnt += triangles;
	this->perfCounters.drawCallCount++;
	D3DDevice_DrawVerticesUP(D3DPT_TRIANGLELIST, triangles * 3, vertices, this->vertexStride);
	return 0;
}

// Address: 0x0014D270
// Status: matching
HRESULT __stdcall CMGameGL::DrawIndexedTriangleList(PVOID vertices, DWORD unused, PVOID indices, UINT indexCount) {
	UINT triangles = indexCount / 3;
	this->perfCounters.frameTriangleCnt += triangles;
	this->perfCounters.drawCallCount++;
	D3DDevice_DrawIndexedVerticesUP(D3DPT_TRIANGLELIST, triangles * 3, indices, vertices, this->vertexStride);
	return 0;
}

// Address: 0x0014D2B0
// Status: matching
HRESULT __stdcall CMGameGL::DrawLineStrip(PVOID vertices, UINT vertexCount) {
	UINT lines = vertexCount - 1;
	this->perfCounters.frameTriangleCnt += lines;
	this->perfCounters.drawCallCount++;
	D3DDevice_DrawVerticesUP(D3DPT_LINESTRIP, lines + 1, vertices, this->vertexStride);
	return 0;
}

// Address: 0x0014D2E0
// Status: matching
HRESULT __stdcall CMGameGL::DrawLineList(PVOID vertices, UINT vertexCount) {
	UINT lines = vertexCount >> 1;
	this->perfCounters.frameTriangleCnt += lines;
	this->perfCounters.drawCallCount++;
	D3DDevice_DrawVerticesUP(D3DPT_LINELIST, lines * 2, vertices, this->vertexStride);
	return 0;
}

// Address: 0x0014D310
// Status: matching
HRESULT __stdcall CMGameGL::DrawPoints(PVOID vertices, UINT vertexCount) {
	this->perfCounters.frameTriangleCnt += vertexCount;
	this->perfCounters.drawCallCount++;
	D3DDevice_DrawVerticesUP(D3DPT_POINTLIST, vertexCount, vertices, this->vertexStride);
	return 0;
}

// Address: 0x0014D340
// Status: matching
// The index -1 is the back buffer.
HRESULT __stdcall CMGameGL::setRenderTargetFromArray(int index) {
	HRESULT res = 0;
	if (index == -1) {
		D3DDevice_SetRenderTarget(this->backBuffer, this->depthStencil);
		this->renderTargetIndex = -1;
		SetRect(&this->viewportCorners, 0, 0, this->viewportWidth, this->viewportHeight);
	} else if ((UINT)index < g_textureCount) {
		D3DSurface * surface = 0;
		g_textures[index]->GetSurfaceLevel(0, &surface);
		D3DSURFACE_DESC desc;
		surface->GetDesc(&desc);
		D3DSurface * zStencil = g_depthSurfaces[index];
		if (zStencil == 0) {
			zStencil = this->depthStencil;
		}
		D3DDevice_SetRenderTarget(surface, zStencil);
		surface->Release();
		this->renderTargetIndex = index;
		SetRect(&this->viewportCorners, 0, 0, desc.Width, desc.Height);
	} else {
		res = E_INVALIDARG;
	}
	return res;
}

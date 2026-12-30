/* JSRF Decompilation: MUSASHI/CMGameGL.cpp
CMGameGL, MUSASHI's graphics object over the device of Direct3D 8: its constructor, its interface and MGameGLCreate, which
makes it. What it draws and sets is in the files behind this one, by subject.
*/

#include "fold_CMGameGL.h"
#include "MGameGL.hpp"

// Address: 0x0014CDB0
// Status: matching
CMGameGL::CMGameGL() throw() {
	g_gameGL = 0;
	g_direct3D = NULL;
	g_device = NULL;
	g_textures = 0;
	g_textureCount = 0;
	memset(g_textureFormatSupported, 0, sizeof g_textureFormatSupported);
	memset(&g_caps, 0, sizeof g_caps);
	g_materialSlots = 0;
	g_materialSlotCount = 0;
	memset(&this->perfCounters, 0, 32);   // the cumulative count and the frequency too
	LARGE_INTEGER freqInt;
	QueryPerformanceFrequency(&freqInt);
	this->perfFreq = (float)freqInt.u.LowPart;
	this->backBufferFormat = 0xFFFFFFFF;
	this->depthStencilFormat = 0xFFFFFFFF;
	this->renderTargetIndex = -1;
	this->backBuffer = 0;
	this->depthStencil = 0;
	this->window = 0;
	this->viewportWidth = 0;
	this->viewportHeight = 0;
	this->nearZ = 0.5f;
	this->farZ = 500.0f;
	this->fieldOfView = 0x4000;
	this->depthBias = 0.0f;
	this->focalLength = 0.0f;
	this->halfFovTangent = 0.0f;
	this->depthScale = 0.0f;
	this->inverseFarZ = 0.0f;
	this->pixelAspect = 1.0f;
	this->m_lplpMMatrixCurrentMatrix = 0;
	this->vertexStride = 0;
	SetRect(&this->viewportCorners, 0, 0, 0, 0);
	this->includeStencilForClearing = 0;
	this->pointSizeSupported = 0;
	this->vertexShadersSupported = 0;
	this->pixelShadersSupported = 0;
	this->indexedVertexBlendSupported = 0;
	this->bumpMapSupported = 0;
	this->volumeTextureSupported = 0;
	this->projectedTextureSupported = 0;
	this->tableFogSupported = 0;
	this->maxStreams = 1;
	memset(&this->savedParams, 0, sizeof this->savedParams);
	this->refCnt = 0;
}

// Address: 0x0014CF00
// Status: matching
ULONG __stdcall CMGameGL::AddRef() {
	return ++this->refCnt;
}

// Address: 0x0014CF20
// Status: matching
HRESULT __stdcall CMGameGL::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CMGameGL) || IsEqualIID(riid, IID_IUnknown)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x0014CFB0
// Status: matching
HRESULT __stdcall MGameGLCreate(CMGameGL * * out) {
	CMGameGL * gameGL = new CMGameGL;
	if (gameGL != 0) {
		HRESULT res = gameGL->QueryInterface(IID_CMGameGL, (void * *)out);
		if (res >= 0) {
			return 0;
		}
		delete gameGL;
		*out = 0;
		return res;
	}
	*out = 0;
	return E_OUTOFMEMORY;
}

// Address: 0x0014CF80
// Status: matching
ULONG __stdcall CMGameGL::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->ReleaseDevice();
		delete this;
		count = 0;
	}
	return count;
}

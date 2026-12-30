/* JSRF Decompilation: MUSASHI/CPointSpriteBuffer.cpp
The points that are sprites, CPointSpriteBuffer (DrawObjects.hpp).
*/
#include "DrawObjects.hpp"

// Address: 0x0015C1C0
// Status: matching
// -1 draws all.
void __stdcall CPointSpriteBuffer::DrawPoints(UINT vectorCount) {
	g_drawGraphics->setLighting(0);
	g_drawGraphics->setTransform(D3DTS_WORLD, (D3DMATRIX *)-1);
	if (vectorCount == -1) {
		vectorCount = this->count;
	}
	if (g_drawGraphics->EnablePointSprites(this->pointSize) >= 0) {
		this->buffer->SelectVertexShader();
		this->buffer->SetStreamSource(0);
		this->buffer->DrawPointList(vectorCount);
		g_drawGraphics->DisablePointSprites();
	}
}

// Address: 0x0015C240
// Status: matching
HRESULT __stdcall CPointSpriteBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CPointSpriteBuffer)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

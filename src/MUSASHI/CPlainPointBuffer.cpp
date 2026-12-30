/* JSRF Decompilation: MUSASHI/CPlainPointBuffer.cpp
The plain points, CPlainPointBuffer (DrawObjects.hpp), with the set-up and the release of both kinds.
*/
#include "DrawObjects.hpp"

// Address: 0x0015C0C0
// Status: matching
// -1 draws all.
void __stdcall CPlainPointBuffer::DrawPoints(UINT vectorCount) {
	g_drawGraphics->setLighting(0);
	g_drawGraphics->setTransform(D3DTS_WORLD, (D3DMATRIX *)-1);
	if (vectorCount == -1) {
		vectorCount = this->count;
	}
	this->buffer->SelectVertexShader();
	this->buffer->SetStreamSource(0);
	this->buffer->DrawPointList(vectorCount);
}

// Address: 0x0015C120
// Status: matching
HRESULT __stdcall CPlainPointBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CPlainPointBuffer)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x0015C160
// Status: matching
HRESULT __stdcall InitPointBuffer(CPointBuffer * self, UINT count, DWORD flags) {
	HRESULT res = self->CreateVectors(count, flags);
	if (res >= 0) {
		AddToRegistry(&self->buffer, self);
		res = 0;
	}
	return res;
}

// Address: 0x0015C190
// Status: matching
void __stdcall CPointBuffer::Destroy() {
	if (this->buffer != NULL) {
		while (this->buffer->Release() != 0) {}
		this->buffer = NULL;
		this->count = 0;
	}
	RemoveFromRegistry(&this->buffer, this);
}

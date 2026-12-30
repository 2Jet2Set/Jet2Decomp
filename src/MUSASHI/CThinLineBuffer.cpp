/* JSRF Decompilation: MUSASHI/CThinLineBuffer.cpp
The thin line, CThinLineBuffer (DrawObjects.hpp), with the set-up and the release of all three lines.
*/
#include "DrawObjects.hpp"

// Address: 0x0015B3E0
// Status: matching
void __stdcall CLineBuffer::Destroy() {
	this->ReleaseBuffer();
	RemoveFromRegistry(this->stateStorage, this);
}

// Address: 0x0015B400
// Status: matching
HRESULT __stdcall CThinLineBuffer::WriteVertices(const void * source, UINT rows, int stride) {
	void * data = NULL;
	HRESULT res = this->buffer->LockVertices((BYTE * *)&data, 0);
	if (res >= 0) {
		CopyRows(data, source, rows, stride);
		this->buffer->UnlockVertices();
		res = 0;
	}
	return res;
}

// Address: 0x0015B460
// Status: matching
// -1 draws all of it.
void __stdcall CThinLineBuffer::DrawStrip(UINT vertexCount) {
	g_drawGraphics->SetCullMode(0);
	g_drawGraphics->setLighting(0);
	g_drawGraphics->setWorldTransform(0, (D3DMATRIX *)-1);
	if (vertexCount == -1) {
		vertexCount = this->count;
	}
	this->buffer->SetStreamSource(0);
	this->buffer->SelectVertexShader();
	this->buffer->DrawLineStrip(vertexCount - 1);
}

// Address: 0x0015B4E0
// Status: matching
// The points are the ends of single lines, two for each; -1 draws all of them.
void __stdcall CThinLineBuffer::DrawList(UINT vertexCount) {
	g_drawGraphics->SetCullMode(0);
	g_drawGraphics->setLighting(0);
	g_drawGraphics->setWorldTransform(0, (D3DMATRIX *)-1);
	if (vertexCount == -1) {
		vertexCount = this->count;
	}
	this->buffer->SetStreamSource(0);
	this->buffer->SelectVertexShader();
	this->buffer->DrawLineList(vertexCount >> 1);
	g_drawGraphics->SetCullMode(1);
}

// Address: 0x0015B570
// Status: matching
HRESULT __stdcall CThinLineBuffer::AppendVector(const DWORD * vector) {
	DWORD * dest = this->locked;
	dest[0] = vector[0];
	dest[1] = vector[1];
	dest[2] = vector[2];
	dest[3] = vector[3];
	this->appendCount++;
	this->locked += 4;
	return 0;
}

// Address: 0x0015B5C0
// Status: matching
HRESULT __stdcall CThinLineBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CThinLineBuffer)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x0015B600
// Status: matching
HRESULT __stdcall InitLineBuffer(CLineBuffer * self, UINT count, DWORD flags) {
	HRESULT res = self->CreateVertexBuffer(count, flags);
	if (res >= 0) {
		AddToRegistry(self->stateStorage, self);
		res = 0;
	}
	return res;
}

/* JSRF Decompilation: MUSASHI/CQuadBuffer.cpp
A buffer of quads, CQuadBuffer (CQuadBuffer.hpp). What writes and draws the quads is in CQuadBufferDraw.cpp.
*/
#include "DrawObjects.hpp"

// Address: 0x00159080
// Status: matching
void __stdcall CQuadBuffer::BeginQuads() {
	this->used = 0;
	this->cursor = NULL;
	this->buffer->LockVertices((BYTE * *)&this->cursor, 0);
}

// Address: 0x001590B0
// Status: matching
UINT __stdcall CQuadBuffer::EndQuads() {
	this->buffer->UnlockVertices();
	return this->used;
}

// Address: 0x001590D0
// Status: matching
void __stdcall CQuadBuffer::ClearQuads() {
	BYTE * data = NULL;
	if (this->buffer->LockVertices(&data, 0) >= 0) {
		UINT vertexCount = this->buffer->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT);
		UINT vertexSize = this->buffer->GetBufferProperty(eBUFFERPROPERTY_STRIDE);
		memset(data, 0, vertexSize * vertexCount);
		this->buffer->UnlockVertices();
	}
}

// Address: 0x00159140
// Status: matching
ULONG ChangeProtection(LPVOID address, SIZE_T size, DWORD protect) {
	DWORD old = 0;
	VirtualProtect(address, size, protect, &old);
	return old;
}

// Address: 0x00159170
// Status: matching
ULONG __stdcall CQuadBuffer::AddRef() {
	return ++this->refCnt;
}

// Address: 0x00159180
// Status: matching
HRESULT __stdcall CQuadBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CQuadBuffer)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x001591C0
// Status: matching
// The protection there was goes into count, which isn't used any more.
HRESULT __stdcall CreateBuffers(CQuadBuffer * self, DWORD count, UINT blocks, DWORD flags) {
	UINT size = blocks * 0x60;
	HRESULT res;
	BYTE * mem = (BYTE *)AllocZeroedMemory(size);
	if (mem != NULL) {
		UINT vertices = count * 4;
		CVertexBuffer * vbuf = NULL;
		res = g_drawGraphics->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, vertices, 0,
				flags & eBUFFERFLAG_UNUSED_0x100, &vbuf);
		if (res >= 0) {
			BYTE * data = NULL;
			if (vbuf->LockVertices(&data, 0) >= 0) {
				memset(data, 0, vertices * 0x18);
				vbuf->UnlockVertices();
			}
			self->buffer = vbuf;
			self->count = count;
			self->mem = mem;
			self->memCount = blocks;
			count = 0;
			VirtualProtect(mem, size, PAGE_READONLY, &count);
			AddToRegistry(&self->buffer, self);
			return 0;
		}
	} else {
		res = E_OUTOFMEMORY;
	}
	return res;
}

// Address: 0x001592D0
// Status: matching
void __stdcall FreeBuffers(CQuadBuffer * self) {
	if (self->mem != NULL) {
		FreeMemory(self->mem);
		self->mem = NULL;
		self->memCount = 0;
	}
	if (self->buffer != NULL) {
		self->buffer->Release();
		self->buffer = NULL;
		self->count = 0;
	}
	RemoveFromRegistry(&self->buffer, self);
}

// A corner of a block as RefillCopy is given it
struct QuadPoint {
	float x;
	float y;
	float z;
	float u;
	float v;
};
// A corner of a block as the buffer keeps it
struct QuadCopyVertex {
	float x;
	float y;
	float z;
	float u;
	float v;
	DWORD extra;
};

// Address: 0x00159330
// Status: matching
// A block comes with its corners in a circle and is kept as a strip: the third and the fourth change places.
HRESULT __stdcall CQuadBuffer::RefillCopy(const DWORD * source, UINT count) {
	DWORD old = 0;
	VirtualProtect(this->mem, this->memCount * 0x60, PAGE_READWRITE, &old);
	QuadCopyVertex * dest = (QuadCopyVertex *)this->mem;
	const QuadPoint * src = (const QuadPoint *)source;
	for (UINT i = 0; i < count; i++) {
		dest[0].x = src[0].x;
		dest[0].y = src[0].y;
		dest[0].z = src[0].z;
		dest[0].u = src[0].u;
		dest[0].v = src[0].v;
		dest[1].x = src[1].x;
		dest[1].y = src[1].y;
		dest[1].z = src[1].z;
		dest[1].u = src[1].u;
		dest[1].v = src[1].v;
		dest[2].x = src[3].x;
		dest[2].y = src[3].y;
		dest[2].z = src[3].z;
		dest[2].u = src[3].u;
		dest[2].v = src[3].v;
		dest[3].x = src[2].x;
		dest[3].y = src[2].y;
		dest[3].z = src[2].z;
		dest[3].u = src[2].u;
		dest[3].v = src[2].v;
		dest += 4;
		src += 4;
	}
	DWORD protection = 0;
	VirtualProtect(this->mem, this->memCount * 0x60, PAGE_READONLY, &protection);
	return 0;
}

inline CQuadBuffer::CQuadBuffer() : buffer(NULL), count(0), mem(NULL), memCount(0), cursor(NULL), used(0), refCnt(0) {}
inline CQuadBuffer::~CQuadBuffer() {}

// Address: 0x00159450
// Status: matching
HRESULT __stdcall CDrawFactory::CreateQuadBuffer(UINT count, UINT blocks, DWORD flags, CQuadBuffer * * out) {
	CQuadBuffer * obj = new CQuadBuffer;
	if (obj != NULL) {
		HRESULT res = obj->QueryInterface(IID_CQuadBuffer, (void * *)&obj);
		if (res >= 0) {
			res = CreateBuffers(obj, count, blocks, flags);
			if (res >= 0) {
				*out = obj;
				return 0;
			}
		}
		delete obj;
		*out = NULL;
		return res;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x00159420
// Status: matching
ULONG __stdcall CQuadBuffer::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		FreeBuffers(this);
		delete this;
		count = 0;
	}
	return count;
}

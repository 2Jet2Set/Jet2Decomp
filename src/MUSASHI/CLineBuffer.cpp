/* JSRF Decompilation: MUSASHI/CLineBuffer.cpp
The lines, by their base CLineBuffer and its three classes, CThinLineBuffer, CWideLineBuffer and CWideSegmentBuffer. What
writes and draws the vertices of each is in its own file.
*/
#include "DrawObjects.hpp"

// Address: 0x001585D0
// Status: matching
// The low bits of flags are an eLINEKIND. The first index of a quad is an int: as a WORD it changes the
// order of the registers.
HRESULT __stdcall CLineBuffer::CreateVertexBuffer(UINT count, DWORD flags) {
	if (count != 0) {
		DWORD format = 0;
		UINT stride = 0;
		UINT vertexCount = 0;
		UINT indexCount = 0;
		switch (flags & eLINEKIND_MASK) {
		case eLINEKIND_THIN:
			format = D3DFVF_XYZ | D3DFVF_DIFFUSE;
			stride = 0x10;
			vertexCount = count;
			indexCount = 0;
			break;
		case eLINEKIND_WIDE:
			format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
			stride = 0x18;
			vertexCount = count * 2;
			indexCount = ((count + 1) & ~1) * 3;
			break;
		case eLINEKIND_SEGMENTS:
			format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
			stride = 0x18;
			vertexCount = (count - 1) * 4;
			indexCount = (count - 1) * 6;
			break;
		}
		CVertexBuffer * vbuf = NULL;
		HRESULT res = g_drawGraphics->CreateBuffers(format, vertexCount, indexCount, flags & eBUFFERFLAG_UNUSED_0x100,
				&vbuf);
		if (res < 0) {
			return res;
		}
		void * locked = NULL;
		if (vbuf->LockVertices((BYTE * *)&locked, 0) >= 0) {
			memset(locked, 0, vertexCount * stride);
			vbuf->UnlockVertices();
		}
		if (indexCount != 0) {
			if (vbuf->GetIndexData((WORD * *)&locked, 0) >= 0) {
				WORD * index = (WORD *)locked;
				int first = 0;
				for (UINT i = 0; i < indexCount; i += 6) {
					index[0] = first;
					index[1] = first + 1;
					index[2] = first + 2;
					index[3] = first + 1;
					index[4] = first + 3;
					index[5] = first + 2;
					index += 6;
					first += 4;
				}
				vbuf->UnlockIndices();
			}
		}
		this->buffer = vbuf;
		this->count = count;
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00158750
// Status: matching
void __stdcall CLineBuffer::ReleaseBuffer() {
	if (this->buffer != NULL) {
		while (this->buffer->Release() != 0) {}
		this->buffer = NULL;
		this->count = 0;
	}
}

// Address: 0x00158780
// Status: matching
// An original defect: a wide line has more vertices than points, and only as many as it has points are cleared.
void __stdcall CLineBuffer::Clear() {
	UINT stride = this->buffer->GetBufferProperty(eBUFFERPROPERTY_STRIDE);
	BYTE * data = NULL;
	if (this->buffer->LockVertices(&data, 0) >= 0) {
		memset(data, 0, this->count * stride);
		this->buffer->UnlockVertices();
	}
}

// Address: 0x001587F0
// Status: matching
void __stdcall CLineBuffer::SetLineWidth(float lineWidth, DWORD unused) {
	this->lineWidth = lineWidth;
}

// Address: 0x00158810
// Status: matching
// NULL puts the whole texture between two points.
void __stdcall CLineBuffer::SetTexCoords(const float * coords, DWORD flags) {
	if (coords != NULL) {
		this->texCoords[0] = coords[0];
		this->texCoords[1] = coords[1];
		this->texCoords[2] = coords[2];
		this->texCoords[3] = coords[3];
		this->texCoords[4] = coords[4];
		this->texCoords[5] = coords[5];
		this->texCoords[6] = coords[6];
		this->texCoords[7] = coords[7];
		this->advanceTexCoords = flags;
		return;
	}
	this->texCoords[0] = 0.0f;
	this->texCoords[1] = 0.0f;
	this->texCoords[2] = 1.0f;
	this->texCoords[3] = 0.0f;
	this->texCoords[4] = 0.0f;
	this->texCoords[5] = 1.0f;
	this->texCoords[6] = 1.0f;
	this->texCoords[7] = 1.0f;
	this->advanceTexCoords = flags;
}

// Address: 0x001588F0
// Status: matching
HRESULT __stdcall CLineBuffer::BeginWrite() {
	this->appendCount = 0;
	this->savedTexCoords[0] = this->texCoords[0];
	this->savedTexCoords[1] = this->texCoords[1];
	this->savedTexCoords[2] = this->texCoords[2];
	this->savedTexCoords[3] = this->texCoords[3];
	return this->buffer->LockVertices((BYTE * *)&this->locked, 0);
}

// Address: 0x00158960
// Status: matching
// The result is the number of points written.
DWORD __stdcall CLineBuffer::EndWrite() {
	this->buffer->UnlockVertices();
	this->texCoords[0] = this->savedTexCoords[0];
	this->texCoords[1] = this->savedTexCoords[1];
	this->texCoords[2] = this->savedTexCoords[2];
	this->texCoords[3] = this->savedTexCoords[3];
	return this->appendCount;
}

// Address: 0x001589D0
// Status: matching
CLineBuffer::CLineBuffer() {
	this->texCoords = (float *)(((DWORD)this->stateStorage + 15) & ~15);
	this->savedTexCoords = this->texCoords + 8;
	this->buffer = NULL;
	this->count = 0;
	this->advanceTexCoords = 0;
	this->lineWidth = 1.0f;
	memset(this->stateStorage, 0, sizeof(this->stateStorage));
	this->locked = NULL;
	this->appendCount = 0;
	this->refCnt = 0;
}

HRESULT __stdcall CLineBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	return E_UNEXPECTED;
}

// Address: 0x00158A30
// Status: matching
ULONG __stdcall CLineBuffer::AddRef() {
	return ++this->refCnt;
}

ULONG __stdcall CLineBuffer::Release() {
	return 0;
}

// Address: 0x00158A50
// Status: matching
HRESULT __stdcall CLineBuffer::AppendVector(const DWORD * vector) {
	return E_UNEXPECTED;
}

// Address: 0x00158A60
// Status: matching
HRESULT __stdcall CLineBuffer::WriteVertices(const void * source, UINT rows, int stride) {
	return E_UNEXPECTED;
}

void __stdcall CLineBuffer::DrawStrip(UINT vertexCount) {
}

void __stdcall CLineBuffer::DrawList(UINT vertexCount) {
}

// Address: 0x00158A70
// Status: matching
// Symbol: ??1CLineBuffer@@QAE@XZ
inline CLineBuffer::~CLineBuffer() {
}

inline CThinLineBuffer::CThinLineBuffer() {}
inline CThinLineBuffer::~CThinLineBuffer() {}

inline CWideLineBuffer::CWideLineBuffer() : widenVertically(0) {}
inline CWideLineBuffer::~CWideLineBuffer() {}

inline CWideSegmentBuffer::CWideSegmentBuffer() {}
inline CWideSegmentBuffer::~CWideSegmentBuffer() {}

HRESULT __stdcall CWideSegmentBuffer::BeginWrite() {
	return E_NOTIMPL;
}

DWORD __stdcall CWideSegmentBuffer::EndWrite() {
	return 0;
}

HRESULT __stdcall CWideSegmentBuffer::AppendVector(const DWORD * vector) {
	return E_NOTIMPL;
}

// Address: 0x00158C80
// Status: matching
ULONG __stdcall CThinLineBuffer::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->Destroy();
		delete this;
		count = 0;
	}
	return count;
}

ULONG __stdcall CWideLineBuffer::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->Destroy();
		delete this;
		count = 0;
	}
	return count;
}

ULONG __stdcall CWideSegmentBuffer::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->Destroy();
		delete this;
		count = 0;
	}
	return count;
}

// Address: 0x00158A80
// Status: matching
// The low bits of flags are the kind of the line, as in CreateVertexBuffer. The cases stand in the order of the code: it
// decides which of the equal endings stays.
HRESULT __stdcall CDrawFactory::CreateLineBuffer(UINT count, DWORD flags, CLineBuffer * * out) {
	switch (flags & eLINEKIND_MASK) {
	case eLINEKIND_SEGMENTS: {
		CWideSegmentBuffer * buffer = new CWideSegmentBuffer;
		if (buffer != NULL) {
			HRESULT res = buffer->QueryInterface(IID_CWideSegmentBuffer, (void * *)&buffer);
			if (res >= 0) {
				res = InitLineBuffer(buffer, count, flags);
				if (res >= 0) {
					*out = buffer;
					return 0;
				}
			}
			delete buffer;
			*out = NULL;
			return res;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	case eLINEKIND_WIDE: {
		CWideLineBuffer * buffer = new CWideLineBuffer;
		if (buffer != NULL) {
			HRESULT res = buffer->QueryInterface(IID_CWideLineBuffer, (void * *)&buffer);
			if (res >= 0) {
				res = InitLineBuffer(buffer, count, flags);
				if (res >= 0) {
					*out = buffer;
					return 0;
				}
			}
			delete buffer;
			*out = NULL;
			return res;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	case eLINEKIND_THIN: {
		CThinLineBuffer * buffer = new CThinLineBuffer;
		if (buffer != NULL) {
			HRESULT res = buffer->QueryInterface(IID_CThinLineBuffer, (void * *)&buffer);
			if (res >= 0) {
				res = InitLineBuffer(buffer, count, flags);
				if (res >= 0) {
					*out = buffer;
					return 0;
				}
			}
			delete buffer;
			*out = NULL;
			return res;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	}
	return E_INVALIDARG;
}

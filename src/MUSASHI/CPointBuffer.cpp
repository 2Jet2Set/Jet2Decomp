/* JSRF Decompilation: MUSASHI/CPointBuffer.cpp
The points, by their base CPointBuffer and its two classes, CPlainPointBuffer and CPointSpriteBuffer. What draws the points
of each is in its own file.
*/
#include "DrawObjects.hpp"

// Address: 0x00158CB0
// Status: matching
// The points are white and at the origin at first.
HRESULT __stdcall CPointBuffer::CreateVectors(UINT count, DWORD flags) {
	if (count != 0) {
		CVertexBuffer * vbuf = NULL;
		HRESULT res = g_drawGraphics->CreateBuffers(D3DFVF_XYZ | D3DFVF_DIFFUSE, count, 0, flags & eBUFFERFLAG_UNUSED_0x100,
				&vbuf);
		if (res >= 0) {
			DWORD * data = NULL;
			if (vbuf->LockVertices((BYTE * *)&data, 0) >= 0) {
				for (UINT i = 0; i < count; i++) {
					data[0] = 0;
					data[1] = 0;
					data[2] = 0;
					data[3] = 0xFFFFFFFF;
					data += 4;
				}
				vbuf->UnlockVertices();
			}
			this->buffer = vbuf;
			this->count = count;
			return 0;
		}
		return res;
	}
	return E_INVALIDARG;
}

// Address: 0x00158D70
// Status: matching
HRESULT __stdcall CPointBuffer::BeginAppend() {
	this->used = 0;
	return this->buffer->LockVertices((BYTE * *)&this->cursor, 0);
}

// Address: 0x00158D90
// Status: matching
// The result is the number of points appended.
UINT __stdcall CPointBuffer::EndAppend() {
	this->buffer->UnlockVertices();
	return this->used;
}

// Address: 0x00158DB0
// Status: matching
HRESULT __stdcall CPointBuffer::AppendVector(const DWORD * vector) {
	DwordVector4 * dest = this->cursor;
	dest->x = vector[0];
	dest->y = vector[1];
	dest->z = vector[2];
	dest->w = vector[3];
	this->used++;
	this->cursor++;
	return 0;
}

// Address: 0x00158DF0
// Status: matching
// Copies rows of 16 bytes, aligned on both sides. An original defect: with a single row the loop doesn't end.
__declspec(naked) void CopyRows(void * dest, const void * source, UINT rows, int stride) {
__asm {
	push ebx
	mov eax, [esp + 8]
	mov ebx, [esp + 0xC]
	mov ecx, [esp + 0x10]
	mov edx, [esp + 0x14]
	test ecx, 1
	je pairs
	movaps xmm0, [ebx]
	movaps [eax], xmm0
	add ebx, edx
	add eax, 0x10
	dec ecx
pairs:
	movaps xmm0, [ebx]
	movaps xmm1, [ebx + edx]
	movaps [eax], xmm0
	movaps [eax + 0x10], xmm1
	lea ebx, [ebx + edx*2]
	add eax, 0x20
	sub ecx, 2
	jne pairs
	pop ebx
	ret
}
}

// Address: 0x00158E30
// Status: matching
HRESULT __stdcall CPointBuffer::WriteVectors(const void * source, UINT rows, int stride) {
	void * data = NULL;
	HRESULT res = this->buffer->LockVertices((BYTE * *)&data, 0);
	if (res >= 0) {
		CopyRows(data, source, rows, stride);
		this->buffer->UnlockVertices();
		res = 0;
	}
	return res;
}

// Address: 0x00158E80
// Status: matching
void __stdcall CPointBuffer::Clear() {
	BYTE * data = NULL;
	if (this->buffer->LockVertices(&data, 0) >= 0) {
		memset(data, 0, this->count * sizeof(D3DVECTOR4));
		this->buffer->UnlockVertices();
	}
}

// Address: 0x00158ED0
// Status: matching
void __stdcall CPointBuffer::SetPointSize(float pointSize) {
	this->pointSize = pointSize;
}

HRESULT __stdcall CPointBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	return E_UNEXPECTED;
}

// Address: 0x00158EE0
// Status: matching
ULONG __stdcall CPointBuffer::AddRef() {
	return ++this->refCnt;
}

ULONG __stdcall CPointBuffer::Release() {
	return 0;
}

void __stdcall CPointBuffer::DrawPoints(UINT vectorCount) {
}

inline CPointBuffer::CPointBuffer() : buffer(NULL), count(0), pointSize(1.0f), cursor(NULL), used(0), refCnt(0) {}

// Address: 0x00158EF0
// Status: matching
// Symbol: ??1CPointBuffer@@QAE@XZ
inline CPointBuffer::~CPointBuffer() {
}

inline CPlainPointBuffer::CPlainPointBuffer() {}

inline CPlainPointBuffer::~CPlainPointBuffer() {}

inline CPointSpriteBuffer::CPointSpriteBuffer() {}
inline CPointSpriteBuffer::~CPointSpriteBuffer() {}

// Address: 0x00159050
// Status: matching
ULONG __stdcall CPlainPointBuffer::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->Destroy();
		delete this;
		count = 0;
	}
	return count;
}

ULONG __stdcall CPointSpriteBuffer::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->Destroy();
		delete this;
		count = 0;
	}
	return count;
}

// Address: 0x00158F00
// Status: matching
// The low bits of flags are an ePOINTKIND. The cases stand in the order of the code: it decides which of the equal endings
// stays.
HRESULT __stdcall CDrawFactory::CreatePointBuffer(UINT count, DWORD flags, CPointBuffer * * out) {
	switch (flags & ePOINTKIND_MASK) {
	case ePOINTKIND_SPRITES: {
		CPointSpriteBuffer * buffer = new CPointSpriteBuffer;
		if (buffer != NULL) {
			HRESULT res = buffer->QueryInterface(IID_CPointSpriteBuffer, (void * *)&buffer);
			if (res >= 0) {
				res = InitPointBuffer(buffer, count, flags);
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
	case ePOINTKIND_PLAIN: {
		CPlainPointBuffer * buffer = new CPlainPointBuffer;
		if (buffer != NULL) {
			HRESULT res = buffer->QueryInterface(IID_CPlainPointBuffer, (void * *)&buffer);
			if (res >= 0) {
				res = InitPointBuffer(buffer, count, flags);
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

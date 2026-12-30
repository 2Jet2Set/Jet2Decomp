/* JSRF Decompilation: MUSASHI/CQuadBatch.cpp
A batch of quads, CQuadBatch (CQuadBatch.hpp). What writes and draws the quads is in CQuadBatchDraw.cpp.
*/
#include "DrawObjects.hpp"

// Address: 0x001579D0
// Status: matching
// The quads are white squares at first.
HRESULT __stdcall CQuadBatch::Init(UINT quads, DWORD unused) {
	if (quads != 0) {
		UINT vertexCount = quads * 4;
		UINT indexCount = quads * 6;
		CVertexBuffer * buffer = NULL;
		HRESULT hr = g_drawGraphics->CreateBuffers(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1,
				vertexCount, indexCount, 0, &buffer);
		if (hr >= 0) {
			BYTE * data = NULL;
			hr = buffer->LockVertices(&data, 0);
			if (hr >= 0) {
				float z = g_drawGraphics->ProjectDepth(1.0f);
				float w = g_drawGraphics->ProjectRhw(1.0f);
				QuadVertexRec * vertex = (QuadVertexRec *)data;
				for (UINT i = 0; i < vertexCount; i++) {
					vertex->x = (i & 1) ? 0.0f : 100.0f;
					vertex->y = (i & 2) ? 0.0f : 100.0f;
					vertex->z = z;
					vertex->w = w;
					vertex->color = 0xFFFFFFFF;
					vertex->reserved = 0;
					vertex->u = (i & 1) ? 0.0f : 1.0f;
					vertex->v = (i & 2) ? 0.0f : 1.0f;
					vertex++;
				}
				buffer->UnlockVertices();
				hr = buffer->GetIndexData((WORD * *)&data, 0);
				if (hr >= 0) {
					WORD * index = (WORD *)data;
					UINT first = 0;
					for (UINT i = 0; i < indexCount; i += 6) {
						index[0] = (WORD)first;
						index[1] = (WORD)(first + 1);
						index[2] = (WORD)(first + 2);
						index[3] = (WORD)(first + 1);
						index[4] = (WORD)(first + 3);
						index[5] = (WORD)(first + 2);
						index += 6;
						first += 4;
					}
					buffer->UnlockIndices();
					this->buffer = buffer;
					this->quads = quads;
					this->SetDepth(1.0f, 0.01f);
					AddToRegistry(&this->buffer, this);
					return 0;
				}
			}
		}
		return hr;
	}
	return E_INVALIDARG;
}

// Address: 0x00157BB0
// Status: matching
void __stdcall ReleaseBuffer(CQuadBatch * self) {
	if (self->buffer != NULL) {
		while (self->buffer->Release() != 0) {}
		self->buffer = NULL;
	}
	self->quads = 0;
	RemoveFromRegistry(&self->buffer, self);
}

// Address: 0x00157BF0
// Status: matching
void __stdcall CQuadBatch::SetDepth(float depth, float depthStep) {
	this->depth = this->firstDepth = g_drawGraphics->ProjectDepth(depth);
	this->rhw = g_drawGraphics->ProjectRhw(depth);
	if (depthStep != 0.0f) {
		this->depthStep = depthStep;
	} else {
		this->depthStep = 0;
	}
}

// Address: 0x00157C50
// Status: matching
void __stdcall CQuadBatch::ClearVertices() {
	BYTE * vertices = NULL;
	if (this->buffer->LockVertices(&vertices, 0) >= 0) {
		memset(vertices, 0, this->quads * 4 * sizeof(QuadVertexRec));
		this->buffer->UnlockVertices();
	}
}

// Address: 0x00157CA0
// Status: matching
ULONG __stdcall CQuadBatch::AddRef() {
	return ++this->refCnt;
}

// Address: 0x00157DB0
// Status: matching
ULONG __stdcall CQuadBatch::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		ReleaseBuffer(this);
		delete this;
		count = 0;
	}
	return count;
}

// Address: 0x00157CB0
// Status: matching
HRESULT __stdcall CDrawFactory::CreateQuadBatch(UINT quads, UINT unused, CQuadBatch * * out) {
	CQuadBatch * child = new CQuadBatch;
	if (child != NULL) {
		HRESULT res = child->QueryInterface(IID_CQuadBatch, (void * *)&child);
		if (res >= 0) {
			res = child->Init(quads, unused);
			if (res >= 0) {
				*out = child;
				return 0;
			}
		}
		delete child;
		*out = NULL;
		return res;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x00157D70
// Status: matching
HRESULT __stdcall CQuadBatch::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CQuadBatch)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

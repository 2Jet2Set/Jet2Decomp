/* JSRF Decompilation: MUSASHI/CVertexBuffer.cpp
The vertex and index buffers, and the functions of CMGameGL that make them.
*/

#include "MGameGL.hpp"

// Address: 0x0014D410
// Status: matching
HRESULT __stdcall CVertexBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CVertexBuffer)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

HRESULT __stdcall CBufferBase::UnlockVertices() {
	return 0;
}

HRESULT __stdcall CBufferBase::UnlockIndices() {
	return 0;
}

ULONG __stdcall CBufferBase::Release() {
	return 0;
}

// Address: 0x0014D450
// Status: matching
HRESULT __stdcall CWrappedBuffer::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CWrappedBuffer)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x0014D490
// Status: matching
HRESULT __stdcall CBufferBase::QueryInterface(REFIID riid, void * * ppvObject) {
	return E_NOINTERFACE;
}

// Address: 0x0014D4A0
// Status: matching
ULONG __stdcall CBufferBase::AddRef() {
	return ++this->refCount;
}

inline CBufferBase::~CBufferBase() {}

// Address: 0x0014D4B0
// Status: matching
inline CVertexBuffer::~CVertexBuffer() {
}

inline CWrappedBuffer::~CWrappedBuffer() {}

// Address: 0x0014D4C0
// Status: matching
// flags is 1 for dynamic buffers, 8 for point sprites. An original defect: vertices that are already transformed take the
// usage away from the index buffer too.
HRESULT CVertexBuffer::CreateBuffers(DWORD format, UINT vertexCount, UINT indexCount, DWORD flags) {
	if ((vertexCount | indexCount) != 0) {
		DWORD usage = indexCount != 0 ? D3DUSAGE_WRITEONLY : 0;
		if ((flags & eBUFFERFLAG_DYNAMIC) != 0) {
			usage |= D3DUSAGE_DYNAMIC;
		}
		if ((flags & eBUFFERFLAG_POINTS) != 0) {
			usage |= D3DUSAGE_POINTS;
		}
		flags = usage;
		HRESULT res = E_FAIL;
		if (vertexCount != 0) {
			this->vertexFormat = format;
			this->vertexSize = this->GetVertexSize(format);
			if ((format & D3DFVF_POSITION_MASK) == D3DFVF_XYZRHW) {
				flags = 0;
			}
			D3DVertexBuffer * vertexBuffer = 0;
			res = D3DDevice::CreateVertexBuffer(this->vertexSize * vertexCount, flags, this->vertexFormat, D3DPOOL_DEFAULT,
					&vertexBuffer);
			if (res >= 0) {
				this->vertexBuffer = vertexBuffer;
				this->vertexCount = vertexCount;
			}
		}
		if (indexCount != 0) {
			D3DIndexBuffer * indexBuffer = 0;
			res |= D3DDevice::CreateIndexBuffer((indexCount * 2 + 31) & ~31, flags, D3DFMT_INDEX16, D3DPOOL_DEFAULT,
					&indexBuffer);
			if (res >= 0) {
				this->indexBuffer = indexBuffer;
				this->indexCount = indexCount;
				this->triangleCount = indexCount / 3;
			}
		}
		if (res >= 0) {
			g_gameGL->AddResource(this);
			return 0;
		}
		if (this->vertexBuffer != 0) {
			this->vertexBuffer->Release();
			this->vertexBuffer = 0;
		}
		if (this->indexBuffer != 0) {
			this->indexBuffer->Release();
			this->indexBuffer = 0;
		}
		return res;
	}
	return E_INVALIDARG;
}

// Address: 0x0014D5F0
// Status: matching
void CBufferBase::ReleaseBuffers() {
	if (this->vertexBuffer != 0) {
		while (this->vertexBuffer->Release() != 0) {
		}
		this->vertexBuffer = 0;
	}
	if (this->indexBuffer != 0) {
		while (this->indexBuffer->Release() != 0) {
		}
		this->indexBuffer = 0;
	}
	g_gameGL->RemoveResource(this);
}

// Address: 0x0014D640
// Status: matching
// The vertices and indices are in memory of the caller's.
HRESULT CWrappedBuffer::WrapBuffers(WrapDescription * desc) {
	if ((desc->vertexMemory == 0 || desc->vertexCount == 0) && (desc->indexMemory == 0 || desc->indexCount == 0)) {
		return E_INVALIDARG;
	}
	HRESULT res = 0;
	if (desc->vertexCount != 0) {
		this->vertexFormat = desc->format;
		this->vertexSize = this->GetVertexSize(desc->format);
		D3DVertexBuffer * vertexBuffer = new D3DVertexBuffer;
		if (vertexBuffer != 0) {
			XGSetVertexBufferHeader(0, 0, 0xFFFFFFFF, D3DPOOL_DEFAULT, vertexBuffer, 0);
			vertexBuffer->Register((PVOID)desc->vertexMemory);
			this->vertexBuffer = vertexBuffer;
			this->vertexCount = desc->vertexCount;
		} else {
			res = E_FAIL;
		}
	}
	if (desc->indexCount != 0) {
		D3DIndexBuffer * indexBuffer = new D3DIndexBuffer;
		if (indexBuffer != 0) {
			XGSetIndexBufferHeader(0, 0, D3DFMT_UNKNOWN, D3DPOOL_DEFAULT, indexBuffer, 0);
			indexBuffer->Data = desc->indexMemory;
			indexBuffer->D3DResource::Lock = 0;
			this->indexBuffer = indexBuffer;
			this->indexCount = desc->indexCount;
			this->triangleCount = desc->indexCount / 3;
		} else {
			res = E_FAIL;
		}
	}
	if (res >= 0) {
		g_gameGL->AddResource(this);
		return 0;
	}
	if (this->vertexBuffer != 0) {
		delete this->vertexBuffer;
		this->vertexBuffer = 0;
	}
	if (this->indexBuffer != 0) {
		delete this->indexBuffer;
		this->indexBuffer = 0;
	}
	return res;
}

// Address: 0x0014D800
// Status: matching
HRESULT __stdcall CMGameGL::CreateBuffers(DWORD format, UINT vertexCount, UINT indexCount, DWORD flags,
		CVertexBuffer * * out) {
	CVertexBuffer * obj = new CVertexBuffer(this);
	HRESULT hr;
	if (obj != NULL) {
		hr = obj->QueryInterface(IID_CVertexBuffer, (void * *)&obj);
		if (hr >= 0) {
			hr = obj->CreateBuffers(format, vertexCount, indexCount, flags);
			if (hr >= 0) {
				*out = obj;
				return 0;
			}
		}
		if (obj != NULL) {
			delete obj;
		}
		*out = NULL;
		return hr;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x0014D8E0
// Status: matching
HRESULT __stdcall CMGameGL::WrapBuffers(WrapDescription * desc, CWrappedBuffer * * out) {
	CWrappedBuffer * obj = new CWrappedBuffer(this);
	HRESULT hr;
	if (obj != NULL) {
		hr = obj->QueryInterface(IID_CWrappedBuffer, (void * *)&obj);
		if (hr >= 0) {
			hr = obj->WrapBuffers(desc);
			if (hr >= 0) {
				*out = obj;
				return 0;
			}
		}
		if (obj != NULL) {
			delete obj;
		}
		*out = NULL;
		return hr;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x0014D770
// Status: matching
ULONG __stdcall CVertexBuffer::Release() {
	if (--this->refCount == 0) {
		this->ReleaseBuffers();
		delete this;
		return 0;
	}
	return this->refCount;
}

// Address: 0x0014D7A0
// Status: matching
ULONG __stdcall CWrappedBuffer::Release() {
	if (--this->refCount == 0) {
		if (this->vertexBuffer != NULL) {
			delete this->vertexBuffer;
			this->vertexBuffer = NULL;
		}
		if (this->indexBuffer != NULL) {
			delete this->indexBuffer;
			this->indexBuffer = NULL;
		}
		g_gameGL->RemoveResource(this);
		delete this;
		return 0;
	}
	return this->refCount;
}

/* JSRF Decompilation: MUSASHI/CBufferEntryList.cpp
A list of meshes in vertex buffers, CBufferEntryList (CBufferEntryList.hpp). What makes the entries is in
CBufferEntryListMesh.cpp.
*/
#include "DrawObjects.hpp"

// Address: 0x0022E9C0
float g_textureTransform[16] = {
	1.0f, 0.0f, 0.0f, 0.0f,
	0.0f, 1.0f, 0.0f, 0.0f,
	0.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 1.0f
};

// Address: 0x002650F0
UINT g_textureTransformKinds[8] = { 0 };

// Address: 0x00159510
// Status: matching
// NULL for what the caller doesn't need.
HRESULT __stdcall CBufferEntryList::LockVertices(BufferEntry * entry, BYTE * * outData, UINT * outVertexCount,
		UINT * outFormat) {
	CVertexBuffer * buffer = entry->buffer;
	BYTE * data = NULL;
	HRESULT res = buffer->LockVertices(&data, 0);
	if (res < 0) {
		return res;
	}
	if (outData != NULL) {
		*outData = data;
	}
	if (outVertexCount != NULL) {
		*outVertexCount = buffer->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT);
	}
	if (outFormat != NULL) {
		*outFormat = buffer->GetBufferProperty(eBUFFERPROPERTY_FORMAT);
	}
	return 0;
}

// Address: 0x00159570
// Status: matching
void __stdcall CBufferEntryList::UnlockVertices(BufferEntry * entry) {
	entry->buffer->UnlockVertices();
}

// Address: 0x00159580
// Status: matching
HRESULT __stdcall CBufferEntryList::LockIndices(BufferEntry * entry, WORD * * outIndices, UINT * outIndexCount) {
	CVertexBuffer * buffer = entry->buffer;
	WORD * indices = NULL;
	HRESULT res = buffer->GetIndexData(&indices, 0);
	if (res < 0) {
		return res;
	}
	if (outIndices != NULL) {
		*outIndices = indices;
	}
	if (outIndexCount != NULL) {
		*outIndexCount = buffer->GetBufferProperty(eBUFFERPROPERTY_INDEXCOUNT);
	}
	return 0;
}

// Address: 0x001595D0
// Status: matching
void __stdcall CBufferEntryList::UnlockIndices(BufferEntry * entry) {
	entry->buffer->UnlockIndices();
}

// Address: 0x001595E0
// Status: matching
CVertexBuffer * __stdcall CBufferEntryList::GetEntryBuffer(BufferEntry * entry, DWORD * out) {
	if (out != NULL) {
		*out = entry->flags;
	}
	return entry->buffer;
}

// Address: 0x00159600
// Status: matching
void __stdcall CBufferEntryList::DrawBufferEntry(BufferEntry * entry) {
	g_drawGraphics->setTransform(D3DTS_WORLD, (D3DMATRIX *)-1);
	CVertexBuffer * buffer = entry->buffer;
	if (entry->flags & eMESHKIND_STRIP) {
		buffer->SelectVertexShader();
		buffer->SetStreamSource(0);
		buffer->DrawBufferIndexedStrip();
	} else {
		buffer->SelectVertexShader();
		buffer->SetStreamSource(0);
		buffer->DrawBufferIndexedTriangles();
	}
}

// Address: 0x00159650
// Status: matching
void __stdcall CBufferEntryList::DrawEntryRange(BufferEntry * entry, DWORD triangles, DWORD firstIndex) {
	g_drawGraphics->setTransform(D3DTS_WORLD, (D3DMATRIX *)-1);
	CVertexBuffer * buffer = entry->buffer;
	if (entry->flags & eMESHKIND_STRIP) {
		buffer->SelectVertexShader();
		buffer->SetStreamSource(0);
		buffer->DrawIndexedTriangleStrip(triangles, firstIndex);
	} else {
		buffer->SelectVertexShader();
		buffer->SetStreamSource(0);
		buffer->DrawIndexedTriangleList(triangles, firstIndex);
	}
}

// Address: 0x001596B0
// Status: matching
void __stdcall CBufferEntryList::DrawEntryStrip(BufferEntry * entry) {
	g_drawGraphics->setTransform(D3DTS_WORLD, (D3DMATRIX *)-1);
	CVertexBuffer * buffer = entry->buffer;
	buffer->SelectVertexShader();
	buffer->SetStreamSource(0);
	buffer->DrawBufferStrip();
}

// Address: 0x001596E0
// Status: matching
void __stdcall CBufferEntryList::SetWorld1Matrix(DWORD matrix) {
	g_drawGraphics->setTransform(D3DTS_WORLD1, (D3DMATRIX *)matrix);
}

// Address: 0x00159700
// Status: matching
// What a stage takes its texture coordinates from, an eTEXTURETRANSFORM
HRESULT __stdcall CBufferEntryList::SetTextureTransformKind(UINT stage, UINT kind) {
	g_textureTransformKinds[stage] = kind;
	switch (kind) {
	case eTEXTURETRANSFORM_LIGHT:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTSS_TCI_CAMERASPACENORMAL | D3DTTFF_COUNT2);
	case eTEXTURETRANSFORM_NORMAL:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTSS_TCI_CAMERASPACENORMAL | D3DTTFF_COUNT2);
	case eTEXTURETRANSFORM_HIGHLIGHT:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTSS_TCI_CAMERASPACENORMAL | D3DTTFF_COUNT2);
	case eTEXTURETRANSFORM_POSITIONXY:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTSS_TCI_CAMERASPACEPOSITION | D3DTTFF_COUNT2);
	case eTEXTURETRANSFORM_POSITIONXZ:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTSS_TCI_CAMERASPACEPOSITION | D3DTTFF_COUNT2);
	case eTEXTURETRANSFORM_NORMALMATRIX:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTSS_TCI_CAMERASPACENORMAL | D3DTTFF_COUNT2);
	case eTEXTURETRANSFORM_TEXCOORDS:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTTFF_COUNT2);
	case eTEXTURETRANSFORM_PROJECTION:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTSS_TCI_CAMERASPACEPOSITION | D3DTTFF_PROJECTED | D3DTTFF_COUNT3);
	case eTEXTURETRANSFORM_NONE:
		return g_drawGraphics->SetTexCoordGen(stage, D3DTTFF_DISABLE);
	default:
		return E_INVALIDARG;
	}
}

// Address: 0x00159860
// Status: matching
HRESULT __stdcall CBufferEntryList::ResetTextureTransform(UINT stage) {
	g_textureTransformKinds[stage] = eTEXTURETRANSFORM_NONE;
	return g_drawGraphics->SetTexCoordGen(stage, D3DTTFF_DISABLE);
}

// Address: 0x00159890
// Status: matching
// m is, by the kind of the stage: a scale and an offset for each coordinate, a matrix of 2 by 4 for the normal, one of 2 by
// 3 for the vertex's own coordinates, or a whole one for the projection. Each case has its own call: with one behind the
// switch the compiler joins the endings of other cases.
void __stdcall CBufferEntryList::SetTextureTransform(UINT stage, const float * m) {
	const float * v;
	switch (g_textureTransformKinds[stage]) {
	case eTEXTURETRANSFORM_LIGHT:
		v = (const float *)g_drawGraphics->GetProperty(ePROPERTY_LIGHTDIRECTION, 0);
		g_textureTransform[0] = v[0] * m[0];
		g_textureTransform[1] = v[0] * m[2];
		g_textureTransform[4] = m[0] * v[1];
		g_textureTransform[5] = v[1] * m[2];
		g_textureTransform[8] = v[2] * m[0];
		g_textureTransform[9] = v[2] * m[2];
		g_textureTransform[12] = m[1];
		g_textureTransform[13] = m[3];
		g_drawGraphics->setTextureTransform(stage, (D3DMATRIX *)g_textureTransform);
		return;
	case eTEXTURETRANSFORM_NORMAL:
		g_textureTransform[0] = m[0];
		g_textureTransform[1] = 0;
		g_textureTransform[4] = 0;
		g_textureTransform[5] = -m[2];
		g_textureTransform[8] = 0;
		g_textureTransform[9] = 0;
		g_textureTransform[12] = m[1];
		g_textureTransform[13] = m[3];
		g_drawGraphics->setTextureTransform(stage, (D3DMATRIX *)g_textureTransform);
		return;
	case eTEXTURETRANSFORM_HIGHLIGHT:
		v = (const float *)g_drawGraphics->GetProperty(ePROPERTY_HALFVECTOR, 0);
		g_textureTransform[0] = v[0] * m[0];
		g_textureTransform[1] = v[0] * m[2];
		g_textureTransform[4] = m[0] * v[1];
		g_textureTransform[5] = v[1] * m[2];
		g_textureTransform[8] = v[2] * m[0];
		g_textureTransform[9] = v[2] * m[2];
		g_textureTransform[12] = m[1];
		g_textureTransform[13] = m[3];
		g_drawGraphics->setTextureTransform(stage, (D3DMATRIX *)g_textureTransform);
		return;
	case eTEXTURETRANSFORM_POSITIONXY:
		g_textureTransform[0] = m[0];
		g_textureTransform[1] = 0;
		g_textureTransform[4] = 0;
		g_textureTransform[5] = -m[2];
		g_textureTransform[8] = 0;
		g_textureTransform[9] = 0;
		g_textureTransform[12] = m[1];
		g_textureTransform[13] = m[3];
		g_drawGraphics->setTextureTransform(stage, (D3DMATRIX *)g_textureTransform);
		return;
	case eTEXTURETRANSFORM_POSITIONXZ:
		g_textureTransform[0] = m[0];
		g_textureTransform[1] = 0;
		g_textureTransform[4] = 0;
		g_textureTransform[5] = 0;
		g_textureTransform[8] = 0;
		g_textureTransform[9] = -m[2];
		g_textureTransform[12] = m[1];
		g_textureTransform[13] = m[3];
		g_drawGraphics->setTextureTransform(stage, (D3DMATRIX *)g_textureTransform);
		return;
	case eTEXTURETRANSFORM_NORMALMATRIX:
		g_textureTransform[0] = m[0];
		g_textureTransform[1] = m[4];
		g_textureTransform[4] = m[1];
		g_textureTransform[5] = m[5];
		g_textureTransform[8] = m[2];
		g_textureTransform[9] = m[6];
		g_textureTransform[12] = m[3];
		g_textureTransform[13] = m[7];
		g_drawGraphics->setTextureTransform(stage, (D3DMATRIX *)g_textureTransform);
		return;
	case eTEXTURETRANSFORM_TEXCOORDS:
		g_textureTransform[0] = m[0];
		g_textureTransform[1] = m[3];
		g_textureTransform[4] = m[1];
		g_textureTransform[5] = m[4];
		g_textureTransform[8] = m[2];
		g_textureTransform[9] = m[5];
		g_textureTransform[12] = 0;
		g_textureTransform[13] = 0;
		g_drawGraphics->setTextureTransform(stage, (D3DMATRIX *)g_textureTransform);
		return;
	case eTEXTURETRANSFORM_PROJECTION:
		g_drawGraphics->setTextureTransform(stage, (D3DMATRIX *)m);
		return;
	default:
		return;
	}
}

// Address: 0x00159B70
// Status: matching
HRESULT __stdcall CBufferEntryList::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CBufferEntryList)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

ULONG __stdcall CBufferEntryList::AddRef() {
	return ++refCnt;
}

// Address: 0x00159BB0
// Status: matching
HRESULT __stdcall AllocEntries(CBufferEntryList * self, UINT count, DWORD unused) {
	if (count != 0) {
		UINT size = count * sizeof(BufferEntry);
		BYTE * mem = (BYTE *)AllocZeroedMemory(size);
		if (mem != NULL) {
			self->entries = (BufferEntry *)mem;
			self->count = count;
			AddToRegistry(&self->entries, self);
			return 0;
		}
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00159C20
// Status: matching
void __stdcall FreeEntries(CBufferEntryList * self) {
	if (self->entries != NULL) {
		for (UINT i = 0; i < self->count; i++) {
			self->FreeEntry(&self->entries[i]);
		}
		FreeMemory(self->entries);
		self->entries = NULL;
		self->count = 0;
	}
	RemoveFromRegistry(&self->entries, self);
}

void __stdcall CBufferEntryList::FreeEntry(BufferEntry * entry) {
	if (entry->buffer != NULL) {
		while (entry->buffer->Release() != 0) {}
		entry->buffer = NULL;
	}
	if (entry->data != NULL) {
		FreeMemory(entry->data);
		entry->data = NULL;
	}
}

// Address: 0x00159C90
// Status: matching
// NULL for what the caller doesn't need; E_FAIL when the entry has no copy.
HRESULT __stdcall CBufferEntryList::MakeEntryWritable(BufferEntry * entry, BYTE * * outData, UINT * outVertexCount,
		UINT * outFormat) {
	BYTE * data = entry->data;
	if (data != NULL) {
		UINT vertexCount = entry->buffer->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT);
		if (outData != NULL) {
			*outData = data;
		}
		if (outVertexCount != NULL) {
			*outVertexCount = vertexCount;
		}
		if (outFormat != NULL) {
			*outFormat = entry->format;
		}
		DWORD old = 0;
		VirtualProtect(data, entry->vertexSize * vertexCount, PAGE_READWRITE, &old);
		return 0;
	}
	return E_FAIL;
}

// Address: 0x00159D00
// Status: matching
void __stdcall CBufferEntryList::MakeEntryReadOnly(BufferEntry * entry) {
	BYTE * data = entry->data;
	UINT vertexCount = entry->buffer->GetBufferProperty(eBUFFERPROPERTY_VERTEXCOUNT);
	DWORD old = 0;
	VirtualProtect(data, entry->vertexSize * vertexCount, PAGE_READONLY, &old);
}

HRESULT __stdcall CBufferEntryList::SetMemory(DWORD vertexData, DWORD indexData) {
	this->vertexMemory = vertexData;
	this->indexMemory = indexData;
	return 0;
}

inline CBufferEntryList::CBufferEntryList() : entries(NULL), count(0), vertexMemory(0), indexMemory(0), refCnt(0) {}

inline CBufferEntryList::~CBufferEntryList() {}

// Address: 0x00159D70
// Status: matching
HRESULT __stdcall CDrawFactory::CreateEntryList(UINT count, DWORD unused, CBufferEntryList * * out) {
	CBufferEntryList * obj = new CBufferEntryList;
	if (obj != NULL) {
		HRESULT res = obj->QueryInterface(IID_CBufferEntryList, (void * *)&obj);
		if (res >= 0) {
			res = AllocEntries(obj, count, unused);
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

// Address: 0x00159D40
// Status: matching
ULONG __stdcall CBufferEntryList::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		FreeEntries(this);
		delete this;
		count = 0;
	}
	return count;
}

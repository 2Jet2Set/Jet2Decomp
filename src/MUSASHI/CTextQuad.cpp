/* JSRF Decompilation: MUSASHI/CTextQuad.cpp
A quad with a texture into which text is drawn, CTextQuad (DrawObjects.hpp). DrawString is in CTextQuadDraw.cpp.
*/
#include "DrawObjects.hpp"

// Address: 0x00156E70
// Status: matching
// Makes the texture, of size by size pixels and one to be drawn into, and the vertices of a quad that covers it. When the
// vertices can't be locked the result is that of the call before.
HRESULT __stdcall InitTextQuad(CTextQuad * self, int textureIndex, UINT size, DWORD unused) {
	if (g_drawGraphics->isTextureFormatSupported(eTEXTUREFORMAT_A1R5G5B5)) {
		TextureDesc desc;
		desc.data = NULL;
		desc.dimensions = size;
		desc.flags = eTEXTURE_LINEAR | eTEXTURE_EMPTY | eTEXTUREFORMAT_A1R5G5B5;
		desc.levels = 0;
		HRESULT hr = g_drawGraphics->LoadTexture(textureIndex, &desc);
		if (hr >= 0) {
			CSurfaceBase * view = NULL;
			hr = g_drawGraphics->CreateSurface(0, 0, textureIndex, eSURFACETYPE_TEXTURE, (CSurface * *)&view);
			if (hr >= 0) {
				CVertexBuffer * buffer = NULL;
				hr = g_drawGraphics->CreateBuffers(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1, 4, 0, 0,
						&buffer);
				if (hr >= 0) {
					QuadVertexRec * vertex = NULL;
					HRESULT res = buffer->LockVertices((BYTE * *)&vertex, 0);
					if (res >= 0) {
						float z = g_drawGraphics->ProjectDepth(1.0f);
						float w = g_drawGraphics->ProjectRhw(1.0f);
						for (UINT i = 0; i < 4; i++) {
							vertex->x = (i & 1) ? 0.0f : (float)size;
							vertex->y = (i & 2) ? 0.0f : (float)size;
							vertex->z = z;
							vertex->w = w;
							vertex->color = 0xFFFFFFFF;
							vertex->reserved = 0;
							vertex->u = (i & 1) ? 0.0f : (float)size;
							vertex->v = (i & 2) ? 0.0f : (float)size;
							vertex++;
						}
						buffer->UnlockVertices();
						self->vertexBuffer = buffer;
						self->surface = view;
						self->textureIndex = textureIndex;
						self->size = (float)size;
						view->Fill(0);
						AddToRegistry(self->storage, self);
					}
					if (res >= 0) {
						return 0;
					}
				}
			}
		}
		return hr;
	}
	return E_NOINTERFACE;
}
// Address: 0x001570B0
// Status: matching
void __stdcall ReleaseTextQuad(CTextQuad * self) {
	self->FreeGlyphs();
	if (self->vertexBuffer != NULL) {
		while (self->vertexBuffer->Release() != 0) {}
		self->vertexBuffer = NULL;
	}
	g_drawGraphics->FreeTextures(self->textureIndex);
	RemoveFromRegistry(self->storage, self);
}

// Address: 0x00157100
// Status: matching
HRESULT __stdcall CTextQuad::FillBitRowTable(DWORD color, DWORD transparent) {
	WORD pixel = (WORD)(((color >> 9) & 0xFC00) | ((color >> 6) & 0x3E0) | ((color >> 3) & 0x1F) | 0x8000);
	WORD * row = this->bitRows[0];
	for (UINT i = 0; i < 256; i++) {
		row[0] = (i & 0x80) ? pixel : 0;
		row[1] = (i & 0x40) ? pixel : 0;
		row[2] = (i & 0x20) ? pixel : 0;
		row[3] = (i & 0x10) ? pixel : 0;
		row[4] = (i & 0x08) ? pixel : 0;
		row[5] = (i & 0x04) ? pixel : 0;
		row[6] = (i & 0x02) ? pixel : 0;
		row[7] = (i & 0x01) ? pixel : 0;
		row += 8;
	}
	this->transparent = transparent & 1;
	return 0;
}

// Address: 0x001571E0
// Status: matching
HRESULT __stdcall CTextQuad::SetQuadDepth(DWORD color, float depth) {
	float z = g_drawGraphics->ProjectDepth(depth);
	float w = g_drawGraphics->ProjectRhw(depth);
	QuadVertexRec * vertex = NULL;
	HRESULT hr = this->vertexBuffer->LockVertices((BYTE * *)&vertex, 0);
	if (hr >= 0) {
		vertex[0].z = z;
		vertex[0].w = w;
		vertex[0].color = color;
		vertex[1].z = z;
		vertex[1].w = w;
		vertex[1].color = color;
		vertex[2].z = z;
		vertex[2].w = w;
		vertex[2].color = color;
		vertex[3].z = z;
		vertex[3].w = w;
		vertex[3].color = color;
		this->vertexBuffer->UnlockVertices();
		return 0;
	}
	return hr;
}

// Address: 0x001572D0
// Status: matching
HRESULT __stdcall CTextQuad::LockSurface() {
	return this->surface->Lock(&this->bits, &this->pitch, 0);
}

// Address: 0x00157300
// Status: matching
void __stdcall CTextQuad::UnlockSurface() {
	this->surface->Unlock();
}

// Address: 0x00157320
// Status: matching
// source NULL is the whole texture.
HRESULT __stdcall CTextQuad::DrawQuad(const RECT * dest, const RECT * source) {
	QuadVertexRec * vertex = NULL;
	HRESULT hr = this->vertexBuffer->LockVertices((BYTE * *)&vertex, 0);
	if (hr >= 0) {
		float left, top, right, bottom;
		if (source != NULL) {
			left = (float)source->left;
			top = (float)source->top;
			right = (float)source->right;
			bottom = (float)source->bottom;
		} else {
			top = 0.0f;
			left = 0.0f;
			right = bottom = this->size;
		}
		float destLeft = (float)dest->left;
		float destTop = (float)dest->top;
		float destRight = (float)dest->right;
		float destBottom = (float)dest->bottom;
		vertex[0].x = destLeft;
		vertex[0].y = destTop;
		vertex[0].u = left;
		vertex[0].v = top;
		vertex[1].x = destRight;
		vertex[1].y = destTop;
		vertex[1].u = right;
		vertex[1].v = top;
		vertex[2].x = destLeft;
		vertex[2].y = destBottom;
		vertex[2].u = left;
		vertex[2].v = bottom;
		vertex[3].x = destRight;
		vertex[3].y = destBottom;
		vertex[3].u = right;
		vertex[3].v = bottom;
		this->vertexBuffer->UnlockVertices();
		g_drawGraphics->SetAddressMode(0, 0);
		g_drawGraphics->setTextureByIndex(0, this->textureIndex);
		this->vertexBuffer->SetStreamSource(0);
		this->vertexBuffer->SelectVertexShader();
		this->vertexBuffer->DrawTriangleStrip(2);
		g_drawGraphics->setTextureByIndex(0, -1);
		g_drawGraphics->SetAddressMode(0, 1);
		hr = 0;
	}
	return hr;
}

// Address: 0x001574C0
// Status: matching
// The quad has the size of source. An original defect: source may be NULL for the whole texture, but its size is read all
// the same.
HRESULT __stdcall CTextQuad::DrawQuadAt(int x, int y, const RECT * source) {
	QuadVertexRec * vertex = NULL;
	HRESULT hr = this->vertexBuffer->LockVertices((BYTE * *)&vertex, 0);
	if (hr >= 0) {
		float left, top, right, bottom;
		if (source != NULL) {
			left = (float)source->left;
			top = (float)source->top;
			right = (float)source->right;
			bottom = (float)source->bottom;
		} else {
			top = 0.0f;
			left = 0.0f;
			right = bottom = this->size;
		}
		float destLeft = (float)x;
		float destTop = (float)y;
		float destRight = (float)((source->right - source->left) + x);
		float destBottom = (float)((source->bottom - source->top) + y);
		vertex[0].x = destLeft;
		vertex[0].y = destTop;
		vertex[0].u = left;
		vertex[0].v = top;
		vertex[1].x = destRight;
		vertex[1].y = destTop;
		vertex[1].u = right;
		vertex[1].v = top;
		vertex[2].x = destLeft;
		vertex[2].y = destBottom;
		vertex[2].u = left;
		vertex[2].v = bottom;
		vertex[3].x = destRight;
		vertex[3].y = destBottom;
		vertex[3].u = right;
		vertex[3].v = bottom;
		this->vertexBuffer->UnlockVertices();
		g_drawGraphics->SetAddressMode(0, 0);
		g_drawGraphics->setTextureByIndex(0, this->textureIndex);
		this->vertexBuffer->SetStreamSource(0);
		this->vertexBuffer->SelectVertexShader();
		this->vertexBuffer->DrawTriangleStrip(2);
		g_drawGraphics->setTextureByIndex(0, -1);
		g_drawGraphics->SetAddressMode(0, 1);
		hr = 0;
	}
	return hr;
}

// Address: 0x00157680
// Status: matching
CTextQuad::CTextQuad() {
	this->vertexBuffer = NULL;
	this->surface = NULL;
	this->textureIndex = 0;
	this->size = 1.0f;
	memset(this->storage, 0, sizeof(this->storage));
	this->bitRows = (WORD (*)[8])(((DWORD)this + 0x13) & 0xFFFFFFF0);
	this->data = NULL;
	this->count = 0;
	this->bits = NULL;
	this->pitch = 0;
	this->transparent = 0;
	this->refCnt = 0;
}

// Address: 0x001576F0
// Status: matching
ULONG __stdcall CTextQuad::AddRef() {
	return ++this->refCnt;
}

// Address: 0x001579A0
// Status: matching
ULONG __stdcall CTextQuad::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		ReleaseTextQuad(this);
		delete this;
		count = 0;
	}
	return count;
}

// Address: 0x00157710
// Status: matching
HRESULT __stdcall CDrawFactory::CreateTextQuad(int textureIndex, UINT size, DWORD unused, CTextQuad * * out) {
	CTextQuad * quad = new CTextQuad;
	if (quad != NULL) {
		HRESULT res = quad->QueryInterface(IID_CTextQuad, (void * *)&quad);
		if (res >= 0) {
			res = InitTextQuad(quad, textureIndex, size, unused);
			if (res >= 0) {
				*out = quad;
				return 0;
			}
		}
		delete quad;
		*out = NULL;
		return res;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x001577C0
// Status: matching
HRESULT __stdcall CTextQuad::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CTextQuad)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x00157800
// Status: matching
// source is count glyphs of 24 by 24 bits, or where they are; mode is an eLOAD.
HRESULT __stdcall CTextQuad::LoadGlyphs(void * source, int count, DWORD mode) {
	BYTE * buffer;
	UINT size = count * 72;
	if (this->count == count) {
		buffer = (BYTE *)this->data;
	} else {
		this->FreeGlyphs();
		buffer = (BYTE *)AllocZeroedMemory(size);
	}
	if (buffer != NULL) {
		this->data = buffer;
		this->count = count;
		switch (mode) {
		case eLOAD_MEMORY:
			memcpy(buffer, source, size);
			break;
		case eLOAD_FILE: {
			HANDLE file = CreateFile((LPCSTR)source, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
			if (file != INVALID_HANDLE_VALUE) {
				if (ReadFromFile(file, buffer, size) == size) {
					FlushAndCloseFile(file);
					return 0;
				}
				FlushAndCloseFile(file);
			}
			this->FreeGlyphs();
			return E_FAIL;
		}
		case eLOAD_HANDLE:
			if (ReadFromFile((HANDLE)source, buffer, size) != size) {
				this->FreeGlyphs();
				return E_FAIL;
			}
			break;
		default:
			this->FreeGlyphs();
			return E_INVALIDARG;
		}
		return 0;
	}
	return E_OUTOFMEMORY;
}

// Address: 0x00157960
// Status: matching
void __stdcall CTextQuad::FreeGlyphs() {
	if (this->data != NULL) {
		FreeMemory(this->data);
		this->data = NULL;
		this->count = 0;
	}
}

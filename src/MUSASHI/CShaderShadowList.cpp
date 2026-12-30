/* JSRF Decompilation: MUSASHI/CShaderShadowList.cpp
How a CShaderShadowList draws its shadow volumes, and the vertex shader that extends them.
*/
#include "fold_CShaderShadowList.h"
#include "DrawObjects.hpp"

// Address: 0x0022EA00
float g_shadowLengthConstant[4] = { 0.0f, 1.0f, 0.0f, 0.0f };

// Address: 0x0026514C
CVertexShader * g_shadowVolumeShader = 0;

// Address: 0x0015AE80
// Status: matching
// The program is of ten instructions behind a head.
HRESULT CreateShadowVolumeShader(CMGameGL * graphics) {
	DWORD program[41] = {
		0x000A2078,
		0x00000000, 0x00AC821B, 0x0836186C, 0x28200FF8,
		0x00000000, 0x038CA000, 0x24001800, 0x3F30F81C,
		0x00000000, 0x004CA01B, 0x34AA186C, 0x2F400FF8,
		0x00000000, 0x008C801B, 0x4436186C, 0x2F500FF8,
		0x00000000, 0x00EC001B, 0x5436186C, 0x20708800,
		0x00000000, 0x00EC201B, 0x5436186C, 0x20704800,
		0x00000000, 0x00EC401B, 0x5436186C, 0x20702800,
		0x00000000, 0x00EC601B, 0x5436186C, 0x20701800,
		0x00000000, 0x0647401B, 0xC4361BFF, 0x1078E800,
		0x00000000, 0x0087601B, 0xC400286C, 0x3070E801
	};
	return graphics->CreateVertexShader(D3DFVF_XYZ | D3DFVF_NORMAL, program, eLOAD_MEMORY, &g_shadowVolumeShader);
}

// Address: 0x0015AFF0
// Status: matching
void ReleaseShadowVolumeShader() {
	if (g_shadowVolumeShader != NULL) {
		while (g_shadowVolumeShader->Release() != 0) {}
		g_shadowVolumeShader = NULL;
	}
}

// Address: 0x0015B010
// Status: matching
HRESULT __stdcall CShaderShadowList::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CShaderShadowList)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x0015B050
// Status: matching
// Copies the position and the normal of a vertex.
static void CopyPositionAndNormal(const DWORD * source, DWORD * dest, DWORD flags) {
	switch (flags & D3DFVF_POSITION_MASK) {
	case D3DFVF_XYZB1:
		dest[0] = source[0];
		dest[1] = source[1];
		dest[2] = source[2];
		source += 4;
		break;
	case D3DFVF_XYZB2:
		dest[0] = source[0];
		dest[1] = source[1];
		dest[2] = source[2];
		source += 5;
		break;
	default:
		dest[0] = source[0];
		dest[1] = source[1];
		dest[2] = source[2];
		source += 3;
		break;
	}
	if (flags & D3DFVF_NORMAL) {
		dest[3] = source[0];
		dest[4] = source[1];
		dest[5] = source[2];
	}
}

// Address: 0x0015B0B0
// Status: matching
// Copies a mesh, which must have normals, into a buffer. The result of the locks is kept in hr and tested once more behind
// them, and the lock of the indices is apart from that of the vertices.
MeshEntry * __stdcall CShaderShadowList::MakeEntry(const MeshDescription * mesh) {
	if (mesh != NULL) {
		ShaderShadowEntry * entry = NULL;
		for (UINT i = 0; i < this->count; i++) {
			if (((ShaderShadowEntry *)this->entries)[i].buffer == NULL) {
				entry = &((ShaderShadowEntry *)this->entries)[i];
				break;
			}
		}
		if (entry != NULL) {
			switch (mesh->flags & D3DFVF_POSITION_MASK) {
			case D3DFVF_XYZ:
			case D3DFVF_XYZB1:
			case D3DFVF_XYZB2:
				if (mesh->flags & D3DFVF_NORMAL) {
					CVertexBuffer * buffer = NULL;
					if (g_drawGraphics->CreateBuffers(D3DFVF_XYZ | D3DFVF_NORMAL, mesh->vertexCount, mesh->indexCount,
							eBUFFERFLAG_UNUSED_0x100, &buffer) >= 0) {
						BYTE * data = NULL;
						HRESULT hr = buffer->LockVertices(&data, 0);
						if (hr >= 0) {
							const BYTE * source = mesh->vertices;
							for (UINT i = 0; i < mesh->vertexCount; i++) {
								CopyPositionAndNormal((const DWORD *)source, (DWORD *)data, mesh->flags);
								data += 0x18;
								source += mesh->stride;
							}
							buffer->UnlockVertices();
						}
						if (hr >= 0) {
							WORD * indices = NULL;
							hr = buffer->GetIndexData(&indices, 0);
							if (hr >= 0) {
								memcpy(indices, mesh->indices, mesh->indexCount * 2);
								buffer->UnlockIndices();
								entry->buffer = buffer;
								entry->primitiveKind = mesh->primitiveKind;
							}
						}
						if (hr < 0) {
							while (buffer->Release() != 0) {}
							entry = NULL;
						}
						return (MeshEntry *)entry;
					}
				}
			}
		}
	}
	return NULL;
}

// Address: 0x0015B210
// Status: matching
void __stdcall CShaderShadowList::FreeEntry(MeshEntry * entry) {
	if (entry->buffer != NULL) {
		while (entry->buffer->Release() != 0) {}
		entry->buffer = NULL;
	}
}

// Address: 0x0015B240
// Status: matching
void __stdcall CShaderShadowList::DrawShadowVolume(MeshEntry * entry, float length) {
	if (g_shadowVolumeShader->SelectShader() >= 0) {
		g_shadowVolumeShader->SetShaderConstant(0, NULL, eSHADERCONSTANT_TRANSFORMPROJECTION);
		g_shadowVolumeShader->SetShaderConstant(4, NULL, eSHADERCONSTANT_MODELLIGHTDIRECTION);
		g_shadowLengthConstant[1] = length;
		g_shadowVolumeShader->SetShaderConstant(5, g_shadowLengthConstant, 1);
		ShaderShadowEntry * e = (ShaderShadowEntry *)entry;
		CVertexBuffer * buffer = e->buffer;
		e->lastLength = length;
		if (e->primitiveKind & eMESHKIND_STRIP) {
			buffer->SetStreamSource(0);
			buffer->DrawBufferIndexedStrip();
		} else {
			buffer->SetStreamSource(0);
			buffer->DrawBufferIndexedTriangles();
		}
		g_shadowVolumeShader->ClearShaderHandle();
	}
}

// Address: 0x0015B2E0
// Status: matching
void __stdcall CShaderShadowList::RedrawShadowVolume(MeshEntry * entry) {
	this->DrawShadowVolume(entry, ((ShaderShadowEntry *)entry)->lastLength);
}

// Address: 0x0015B300
// Status: matching
HRESULT __stdcall AllocateEntries(CShaderShadowList * self, UINT count, DWORD unused) {
	if (count != 0) {
		UINT size = count * sizeof(ShaderShadowEntry);
		MeshEntry * buffer = (MeshEntry *)AllocZeroedMemory(size);
		if (buffer != NULL) {
			self->entries = buffer;
			self->count = count;
			AddToRegistry(&self->refCnt, self);
			return 0;
		}
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x0015B370
// Status: matching
void __stdcall CShaderShadowList::ReleaseEntries() {
	if (this->entries != NULL) {
		for (UINT i = 0; i < this->count; i++) {
			this->FreeEntry((MeshEntry *)&((ShaderShadowEntry *)this->entries)[i]);
		}
		FreeMemory(this->entries);
		this->entries = NULL;
		this->count = 0;
	}
	RemoveFromRegistry(&this->refCnt, this);
}

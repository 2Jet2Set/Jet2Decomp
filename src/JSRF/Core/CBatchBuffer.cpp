/* JSRF Decompilation: JSRF/Core/CBatchBuffer.cpp
CBatchBuffer collects meshes in one vertex and one index buffer; a BatchDrawRecord draws its part of them.
*/

#include <string.h>
#include "CBatchBuffer.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../CMusashi.hpp"
#include "CTextureSlots.hpp"

// Address: 0x00042CC0
// Status: matching
HRESULT CBatchBuffer::AllocBuffers() {
	if (this->com == NULL && this->handle == NULL) {
		this->mesh.vertices = new BYTE[0x200000];
		if (this->mesh.vertices != NULL) {
			this->mesh.indices = new WORD[0x40000];
			if (this->mesh.indices != NULL) {
				this->mesh.flags = D3DFVF_XYZB1 | D3DFVF_TEX2 | eVERTEXFORMAT_LASTBETAPBYTE4;
				this->mesh.stride = 0x20;
				this->mesh.primitiveKind = 0;
				return 0;
			}
		}
	}
	return E_FAIL;
}

// Address: 0x00042D20
// Status: matching
void CBatchBuffer::CreateMeshHandle() {
	g_drawFactory->CreateEntryList(1, 0, &this->com);
	this->handle = this->com->MakeEntryFromMesh(D3DFVF_XYZB1 | D3DFVF_TEX2 | eVERTEXFORMAT_LASTBETAPBYTE4, &this->mesh, 0x100);
	if (this->mesh.indices != NULL) {
		delete[] this->mesh.indices;
	}
	if (this->mesh.vertices != NULL) {
		delete[] this->mesh.vertices;
	}
	memset(&this->mesh, 0, sizeof(this->mesh));
}

// Address: 0x00042D80
// Status: matching
HRESULT CBatchBuffer::AppendMesh(BatchDrawRecord * out, MeshDescription * in) {
	UINT vertexCount = this->mesh.vertexCount + in->vertexCount;
	UINT indexCount  = in->indexCount + this->mesh.indexCount;
	if (vertexCount >= 0x10000) {
		return E_FAIL;
	}
	if (indexCount >= 0x40000) {
		return E_FAIL;
	}
	memcpy(this->mesh.vertices + this->mesh.vertexCount * 32, in->vertices, in->vertexCount * 32);
	USHORT * dst = this->mesh.indices + this->mesh.indexCount;
	USHORT * src = in->indices;
	for (UINT i = 0; i < in->indexCount; i++) {
		*dst++ = *src++ + (USHORT)this->mesh.vertexCount;
	}
	out->primCount  = in->indexCount / 3;
	out->startIndex = this->mesh.indexCount;
	this->mesh.indexCount  = indexCount;
	this->mesh.vertexCount = vertexCount;
	return 0;
}

// Address: 0x00042E40
// Status: matching
void CBatchBuffer::ReleaseMesh() {
	if (this->com != NULL) {
		if (this->handle != NULL) {
			this->com->FreeEntry(this->handle);
			this->handle = NULL;
		}
		this->com->Release();
		this->com = NULL;
	}
}

// Address: 0x00042E80
// Status: matching
BatchDrawRecord::BatchDrawRecord() {
	memset(&this->paintFades, 0, 10 * 2 * sizeof(float));
	memset(&this->paintStates, 0, 10 * 2 * sizeof(float)); // a defect: DrawBatch reads the eleventh pair too
}

// Address: 0x00042EA0
// Status: matching
void __fastcall AppendBatchMesh(BatchDrawRecord * out, int unused, CMGameGL * gl, CDrawFactory * source, MeshDescription ** meshSlot) {
	if (meshSlot != NULL) {
		g_batchBuffer.AppendMesh(out, *meshSlot);
	}
}

// Address: 0x00042EC0
// Status: matching
inline CBatchBuffer::~CBatchBuffer() {
}

inline int TextureIndex(BatchTexture * tex) {
	if (tex != NULL && tex->count > 0) {
		return g_textureSlots.getTexIndex(tex->key);
	}
	return -1;
}

inline void SetTextureOps(UINT stage) {
	if (g_textureOps[stage] != eTEXTUREOP_MODULATE) {
		g_textureOps[stage] = eTEXTUREOP_MODULATE;
		g_pMGameGLInterface->setTextureOps(stage, eTEXTUREOP_MODULATE);
	}
}

#define SET_TEXTURE(stage, tex) \
	if (g_texIndexPerStage[stage] != TextureIndex(tex)) { \
		g_texIndexPerStage[stage] = TextureIndex(tex); \
		g_pMGameGLInterface->setTextureByIndex(stage, TextureIndex(tex)); \
	}

inline void ClearTexture(UINT stage) {
	if (g_texIndexPerStage[stage] != -1) {
		g_texIndexPerStage[stage] = -1;
		g_pMGameGLInterface->setTextureByIndex(stage, -1);
	}
}

// Address: 0x00042EE0
// Status: matching
void BatchDrawRecord::DrawBatch() {
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	SetTextureOps(1);
	SetTextureOps(2);
	SetTextureOps(3);
	SET_TEXTURE(0, this->texture)
	SET_TEXTURE(1, this->texture)
	SET_TEXTURE(2, this->texture)
	SET_TEXTURE(3, this->texture)

	CVertexShader * a = g_lpMusashi->batchShader;
	CPixelShader * b = g_lpMusashi->pixelShaders[8];
	if (a->SelectShader() >= 0) {
		float c[4] = { 256.0f, 1.0f, 0.0f, 0.5f };
		a->SetShaderConstant(0, c, 1);
		a->SetShaderConstant(3, NULL, 0x30);
		a->SetShaderConstant(4, NULL, 2);
		a->SetShaderConstant(8, NULL, 3);
		for (UINT i = 0; i < 10; i++) {
			UINT p = (i & 1) + i;
			UINT q = ((i + 11) & 1) + i;
			float v[8];
			v[0] = this->paintFades[p][0];
			v[1] = this->paintFades[q][0];
			v[2] = this->paintFades[p][1];
			v[3] = this->paintFades[q][1];
			v[4] = this->paintStates[p][0];
			v[5] = this->paintStates[q][0];
			v[6] = this->paintStates[p][1];
			v[7] = this->paintStates[q][1];
			a->SetShaderConstant(i + 12, v, 1);
			a->SetShaderConstant(i + 22, &v[4], 1);
		}
		if (b->SelectPixelShader() >= 0) {
			g_batchBuffer.com->DrawEntryRange(g_batchBuffer.handle, this->primCount, this->startIndex);
			g_objectCount++;
			b->DeselectPixelShader();
		}
		a->ClearShaderHandle();
	}
	ClearTexture(1);
	ClearTexture(2);
	ClearTexture(3);
}

// Address: 0x0018ADA0
// Status: matching
// Symbol: _$E1
// Address: 0x0018C9C0
// Status: matching
// Symbol: _$E2
// Address: 0x001F90C0
CBatchBuffer g_batchBuffer;


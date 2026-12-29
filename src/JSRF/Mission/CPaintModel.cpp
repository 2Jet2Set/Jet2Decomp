/* JSRF Decompilation: JSRF/Mission/CPaintModel.cpp
CPaintModel, a model drawn through the vertex and pixel shaders of CMusashi, and the first part of
CLayeredModel.
*/

#include "CPaintModel.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../CMusashi.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/MotionFile.hpp"

BOOL IsMeshVisible(DWORD flags, ModelMesh * mesh);
void __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);
extern const DWORD g_materialTextureOps[];
extern const DWORD g_materialBlendFactors[][2];
extern const DWORD g_materialAnimPeriods[];
extern BOOL g_fogEnable;

// Constants of the vertex shaders (the first four values of each table; the
// next seven are the pixel shader of a blend, see DrawParts)
// Address: 0x001F8BBC
D3DVECTOR4 g_paintMatrixConstants = { 1024.0f, 1.0f, 0.0f, 0.5f };
// Address: 0x001F8BCC
D3DVECTOR4 g_paintMaterialConstants = { 1024.0f, 1.0f, 0.0f, 0.5f };
// Address: 0x001F8BDC
DWORD g_paintPixelByBlend[7] = { 0, 0, 0, 3, 2, 2, 3 };
// Address: 0x001F8BF8
D3DVECTOR4 g_layeredMatrixConstants = { 1024.0f, 1.0f, 0.0f, 0.5f };
// Address: 0x001F8C08
D3DVECTOR4 g_layeredMaterialConstants = { 1024.0f, 1.0f, 0.0f, 0.5f };
// Address: 0x001F8C18
DWORD g_layeredPixelByBlend[7] = { 0, 0, 0, 3, 2, 2, 3 };

// A vertex of a model file (0x38 bytes): a packed pass (bits 20-23) and a
// weight byte
struct SourceVertex {
	BYTE  pad_0x00[0x20];
	DWORD packedPass;    // 0x20, the pass in bits 20-23
	BYTE  pad_0x24[2];
	BYTE  weightByte;    // 0x26
	BYTE  pad_0x27[0x11];
};

// The device's vertices for the first two vertex formats (0x38 bytes) and the
// others (0x34 bytes): the pass and the weight as floats
struct PassWeightVertex {
	BYTE  pad_0x00[0x30];
	float pass;          // 0x30
	float weight;        // 0x34
};
struct PassWeightVertexSmall {
	BYTE  pad_0x00[0x2C];
	float pass;          // 0x2C
	float weight;        // 0x30
};

// Address: 0x00040540
// Status: matching
CPaintModel::CPaintModel() {
	this->flags |= eMODELFLAG_PAINT;
	this->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
	for (UINT i = 0; i < 5; i++) {
		this->paintAmount[i] = 0.0f;
		this->paintOffset[i] = 0.0f;
	}
	this->stage2Key = 0;
}

// Address: 0x00040590
// Status: matching
// Creates the device buffer of a mesh from the model of a node, fills in the pass and the weight of every
// vertex, and copies the parts.
void CPaintModel::CreateMesh(CMGameGL * gl, ModelNode * node, ModelMesh * mesh) {
	MeshDescription * model = node->model;
	UINT count;
	mesh->entry = this->entryList->MakeEntryFromMesh(g_paintLayouts[this->shaderIndex], model, 0x100);
	mesh->outlineEntry = 0;
	if (this->shaderIndex < 2) {
		PassWeightVertex * vertices;
		SourceVertex * src = (SourceVertex *)model->vertices;
		this->entryList->LockVertices(mesh->entry, (BYTE * *)&vertices, &count, 0);
		for (UINT i = 0; i < count; vertices++, src++) {
			vertices->pass = (float)(((src->packedPass >> 20) & 0xF) + 0x5B);
			i++;
			vertices->weight = (float)src->weightByte * (1.0f / 255.0f);
		}
	} else {
		PassWeightVertexSmall * vertices;
		SourceVertex * src = (SourceVertex *)model->vertices;
		this->entryList->LockVertices(mesh->entry, (BYTE * *)&vertices, &count, 0);
		for (UINT i = 0; i < count; ) {
			vertices->pass = (float)(((src->packedPass >> 20) & 0xF) + 0x5B);
			i++;
			vertices->weight = (float)src->weightByte * (1.0f / 255.0f);
			vertices++;
			src++;
		}
	}
	this->CopyParts(node, mesh);
}

// Address: 0x000406D0
// Status: matching
// Draws every part of the model with one vertex shader and the
// pixel shader of the lighting.
void CPaintModel::DrawParts(ModelMatrix * matrices) {
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_texIndexPerStage[2] != g_textureSlots.getTexIndex(this->stage2Key)) {
		g_texIndexPerStage[2] = g_textureSlots.getTexIndex(this->stage2Key);
		g_pMGameGLInterface->setTextureByIndex(2, g_textureSlots.getTexIndex(this->stage2Key));
	}
	CVertexShader ** row = g_lpMusashi->paintShaders[this->shaderIndex];
	CVertexShader * vertex;
	CPixelShader * pixel;
	if (this->drawMode == eMODELDRAW_WHOLETOON) {
		vertex = row[eMODELSHADER_TOON];
		if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
			g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
			g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
		}
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
		pixel = g_lpMusashi->pixelShaders[4];
	} else {
		if (this->flags & eMODELFLAG_LIT) {
			vertex = row[eMODELSHADER_LIT];
		} else {
			vertex = row[eMODELSHADER_PLAIN];
		}
		pixel = g_lpMusashi->pixelShaders[5];
	}
	if (vertex->SelectShader() >= 0) {
		if (pixel->SelectPixelShader() >= 0) {
			D3DVECTOR4 transform = this->stage1Transform;
			transform.w += this->stage1VOffset;
			vertex->SetShaderConstant(0, &g_paintMatrixConstants, 1);
			vertex->SetShaderConstant(2, &transform, 1);
			vertex->SetShaderConstant(6, NULL, 0x30);
			vertex->SetShaderConstant(7, NULL, 3);
			PushMatrix();
			for (UINT i = 0; i < this->matrixCount; i++) {
				LoadMatrix(matrices[i].m);
				vertex->SetShaderConstant(i * 4 + 11, NULL, 2);
			}
			PopMatrix();
			for (UINT k = 0; k < 5; k++) {
				float values[4];
				values[0] = this->paintAmount[k];
				values[2] = this->paintOffset[k];
				values[1] = 0.0f;
				values[3] = 0.0f;
				vertex->SetShaderConstant(k + 0x5B, values, 1);
			}
			ModelMeshPart * part = this->wholeMesh->parts;
			for (UINT j = 0; j < this->wholeMesh->partCount; j++) {
				DWORD material;
				g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_DIFFUSE, &material);
				float diffuse[4];
				diffuse[0] = (float)((material >> 16) & 0xFF) * (1.0f / 255.0f);
				diffuse[1] = (float)((material >> 8) & 0xFF) * (1.0f / 255.0f);
				diffuse[2] = (float)(material & 0xFF) * (1.0f / 255.0f);
				diffuse[3] = (float)(material >> 24) * (1.0f / 255.0f);
				if (this->alphaOverride >= 0.0f) {
					diffuse[3] = this->alphaOverride;
				}
				vertex->SetShaderConstant(1, diffuse, 1);
				if (g_texIndexPerStage[0] != this->GetPartTexture(part->partTextureIndex)) {
					g_texIndexPerStage[0] = this->GetPartTexture(part->partTextureIndex);
					g_pMGameGLInterface->setTextureByIndex(0, this->GetPartTexture(part->partTextureIndex));
				}
				this->entryList->DrawEntryRange(this->wholeMesh->entry, part->triangles, part->firstIndex);
				g_objectCount++;
				part++;
			}
			pixel->DeselectPixelShader();
		}
		vertex->ClearShaderHandle();
	}
	if (this->drawMode == eMODELDRAW_WHOLETOON) {
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
		if (g_texIndexPerStage[1] != -1) {
			g_texIndexPerStage[1] = -1;
			g_pMGameGLInterface->setTextureByIndex(1, -1);
		}
	}
	if (g_texIndexPerStage[2] != -1) {
		g_texIndexPerStage[2] = -1;
		g_pMGameGLInterface->setTextureByIndex(2, -1);
	}
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlineScaled(this, g_lpMusashi->paintOutlineShaders[this->shaderIndex]);
	}
}

// Address: 0x00040B10
// Status: matching
// Draws each part of the model with the vertex shader of its pass (the low
// nibble of bits 16 to 23 of its material's second word) and the
// pixel shader of its blend.
void CPaintModel::DrawPartsByMaterial(ModelMatrix * matrices) {
	UINT i;
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_texIndexPerStage[2] != g_textureSlots.getTexIndex(this->stage2Key)) {
		g_texIndexPerStage[2] = g_textureSlots.getTexIndex(this->stage2Key);
		g_pMGameGLInterface->setTextureByIndex(2, g_textureSlots.getTexIndex(this->stage2Key));
	}
	BOOL constantsSet = FALSE;
	ModelMeshPart * part = this->wholeMesh->parts;
	CVertexShader ** row = g_lpMusashi->paintShaders[this->shaderIndex];
	for (i = 0; i < this->wholeMesh->partCount; i++, part++) {
		DWORD material[5];
		g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_PACKED, material);
		UINT bits = (material[1] >> 16) & 0xFF;
		UINT mode = bits & 0xF;
		UINT blend = bits >> 4 & 0xF;
		float uv[8] = {
			(float)((material[1] >> 8) & 0xF) * (1.0f / 16.0f),
			(float)((material[1] >> 12) & 0xF) * (1.0f / 16.0f),
			(float)(material[1] & 0xF) * (1.0f / 16.0f),
			(float)((material[1] >> 4) & 0xF) * (1.0f / 16.0f),
		};
		float diffuse[4];
		diffuse[0] = (float)((material[0] >> 16) & 0xFF) * (1.0f / 255.0f);
		diffuse[1] = (float)((material[0] >> 8) & 0xFF) * (1.0f / 255.0f);
		diffuse[2] = (float)(material[0] & 0xFF) * (1.0f / 255.0f);
		diffuse[3] = (float)(material[0] >> 24) * (1.0f / 255.0f);
		if (this->alphaOverride >= 0.0f) {
			diffuse[3] = this->alphaOverride;
		}
		if (g_texIndexPerStage[0] != this->GetPartTexture(part->partTextureIndex)) {
			g_texIndexPerStage[0] = this->GetPartTexture(part->partTextureIndex);
			g_pMGameGLInterface->setTextureByIndex(0, this->GetPartTexture(part->partTextureIndex));
		}
		CVertexShader * vertex;
		CPixelShader * pixel;
		material[1] &= 0xFFFFFF;
		if (material[1] == 0xFFFFFF || material[1] == 0xFF0000) {
			if (g_texIndexPerStage[1] != -1) {
				g_texIndexPerStage[1] = -1;
				g_pMGameGLInterface->setTextureByIndex(1, -1);
			}
			vertex = row[eMODELSHADER_LIT];
			pixel = g_lpMusashi->pixelShaders[5];
		} else {
			switch (mode & 7) {
			case eMODELSHADER_MOVING: {
				UINT period = g_materialAnimPeriods[blend];
				UINT frame = g_lpActMan->m_dwAnimFrame % (((material[1] & 0xFF) + 1) * period) / period;
				float step = (float)((material[1] >> 8) & 0xFF) * (1.0f / 256.0f);
				uv[3] = 1.0f;
				uv[0] = 1.0f;
				uv[2] = 0.0f;
				uv[1] = 0.0f;
				if (mode == eMODELSHADER_MOVING) {
					uv[4] = (float)frame * step;
					uv[5] = 0.0f;
				} else {
					uv[4] = 0.0f;
					uv[5] = (float)frame * step;
				}
				vertex = row[eMODELSHADER_MOVING];
				pixel = g_lpMusashi->pixelShaders[5];
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				break;
			}
			case eMODELSHADER_TOON:
				uv[3] += this->stage1VOffset;
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
			case eMODELSHADER_NORMAL:
			case eMODELSHADER_POSITIONXY:
			case eMODELSHADER_POSITIONXZ:
				mode &= 7;
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				vertex = row[mode];
				pixel = g_lpMusashi->pixelShaders[4 + g_paintPixelByBlend[blend]];
				break;
			case eMODELSHADER_HIGHLIGHT:
				mode = eMODELSHADER_HIGHLIGHT;
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				vertex = row[eMODELSHADER_HIGHLIGHT];
				vertex->SetShaderConstant(3, NULL, 0x40);
				pixel = g_lpMusashi->pixelShaders[4 + g_paintPixelByBlend[blend]];
				break;
			case eMODELSHADER_LIGHTAXES: {
				D3DVECTOR4 axes[2];
				vProd((D3DVECTOR *)&axes[0], (D3DVECTOR *)&g_lpMusashi->lightAxisX, uv[0]);
				vProd((D3DVECTOR *)&axes[1], (D3DVECTOR *)&g_lpMusashi->lightAxisDown, uv[2]);
				axes[0].w = uv[1];
				axes[1].w = uv[3];
				uv[0] = axes[0].x;
				uv[1] = axes[1].x;
				uv[2] = axes[0].y;
				uv[3] = axes[1].y;
				uv[4] = axes[0].z;
				uv[5] = axes[1].z;
				uv[6] = axes[0].w;
				uv[7] = axes[1].w;
				vertex = row[eMODELSHADER_LIGHTAXES];
				pixel = g_lpMusashi->pixelShaders[4 + g_paintPixelByBlend[blend]];
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				mode = eMODELSHADER_LIGHTAXES;
				break;
			}
			case eMODELSHADER_PLAIN:
				mode = eMODELSHADER_PLAIN;
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				if (blend > 0) {
					g_pMGameGLInterface->SetBlendFunc(g_materialBlendFactors[blend][0], g_materialBlendFactors[blend][1]);
					if ((blend == eMATERIALBLEND_ADDCOLOUR || blend == eMATERIALBLEND_ADDALPHA) && g_fogEnable != FALSE) {
						g_fogEnable = FALSE;
						g_pMGameGLInterface->setFogEnable(FALSE);
					}
				}
				vertex = row[eMODELSHADER_PLAIN];
				pixel = g_lpMusashi->pixelShaders[5];
				break;
			}
		}
		if (vertex->SelectShader() >= 0) {
			if (!constantsSet) {
				vertex->SetShaderConstant(0, &g_paintMaterialConstants, 1);
				vertex->SetShaderConstant(6, NULL, 0x30);
				vertex->SetShaderConstant(7, NULL, 3);
				PushMatrix();
				for (UINT j = 0; j < this->matrixCount; j++) {
					LoadMatrix(matrices[j].m);
					vertex->SetShaderConstant(j * 4 + 11, NULL, 2);
				}
				PopMatrix();
				for (UINT k = 0; k < 5; k++) {
					float values[4];
					values[0] = this->paintAmount[k];
					values[2] = this->paintOffset[k];
					values[1] = 0.0f;
					values[3] = 0.0f;
					vertex->SetShaderConstant(k + 0x5B, values, 1);
				}
				constantsSet = TRUE;
			}
			vertex->SetShaderConstant(1, diffuse, 1);
			vertex->SetShaderConstant(2, uv, 2);
			if (pixel->SelectPixelShader() >= 0) {
				this->entryList->DrawEntryRange(this->wholeMesh->entry, part->triangles, part->firstIndex);
				g_objectCount++;
				pixel->DeselectPixelShader();
			}
			if (mode == eMODELSHADER_PLAIN && blend > 0) {
				g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			}
			vertex->ClearShaderHandle();
		}
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
	}
	if (g_texIndexPerStage[1] != -1) {
		g_texIndexPerStage[1] = -1;
		g_pMGameGLInterface->setTextureByIndex(1, -1);
	}
	if (g_texIndexPerStage[2] != -1) {
		g_texIndexPerStage[2] = -1;
		g_pMGameGLInterface->setTextureByIndex(2, -1);
	}
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlineScaled(this, g_lpMusashi->layeredOutlineShaders[this->shaderIndex]);
	}
}
// Address: 0x00041400
// Status: matching
// The draw kinds 1 and 2 get a mesh for the whole model, kind 1 as one buffer.
void CPaintModel::Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes) {
	UINT nodeCount = 0;
	UINT modelCount = 0;
	this->CountNodes(nodes, &nodeCount, &modelCount);
	this->CollectTextures(nodes, nodeCount);
	source->CreateEntryList(modelCount, 0, &this->entryList);
	this->ReadDrawKind(nodes, nodeCount);
	if (this->drawKind == 1 || this->drawKind == 2) {
		this->wholeMesh = new ModelMesh;
		this->UnlinkLastSibling(nodes);
		nodeCount--;
		int index = 0;
		this->BuildTree(&nodes[nodeCount], &this->wholeMesh, &index);
		if (this->drawKind == 1) {
			this->CreateMesh(gl, &nodes[nodeCount], this->wholeMesh);
		}
	}
	this->matrixCount = nodeCount;
	if (nodeCount > 0 && !(this->flags & eMODELFLAG_WHOLEONLY)) {
		this->meshes = new ModelMesh[nodeCount];
		this->matrices = (ModelMatrix *)AllocAligned16(nodeCount * sizeof(ModelMatrix));
		ModelMesh * cursor = this->meshes;
		int index = 0;
		this->BuildTree(nodes, &cursor, &index);
		cursor = this->meshes;
		for (UINT i = 0; i < nodeCount; i++) {
			cursor->entry = 0;
			cursor->outlineEntry = 0;
			cursor->partCount = 0;
			cursor->parts = NULL;
			cursor++;
		}
	}
}

// Address: 0x00041560
// Status: matching
// Draws with specular lighting on.
void CPaintModel::Draw(Motion * anim, float frame) {
	if (this->entryList != NULL) {
		PushMatrix();
		this->Animate(anim, frame);
		LoadMatrix(this->matrices[0].m);
		if (IsMeshVisible(this->flags, this->wholeMesh)) {
			DWORD specular = g_specularEnable;
			if (g_specularEnable != 1) {
				g_specularEnable = 1;
				g_pMGameGLInterface->setSpecularEnable(1);
			}
			if (this->drawMode == eMODELDRAW_WHOLEBYMATERIAL) {
				this->DrawPartsByMaterial(this->matrices);
			} else {
				this->DrawParts(this->matrices);
			}
			if (g_specularEnable != specular) {
				g_specularEnable = specular;
				g_pMGameGLInterface->setSpecularEnable(specular);
			}
		}
		PopMatrix();
	}
}

// Address: 0x00041610
// Status: matching
// Draws at the matrices of another model.
void CPaintModel::DrawAt(CModel * other) {
	if (this->entryList != NULL) {
		PushMatrix();
		LoadMatrix(other->matrices[0].m);
		if (IsMeshVisible(this->flags, this->wholeMesh)) {
			DWORD specular = g_specularEnable;
			if (g_specularEnable != 1) {
				g_specularEnable = 1;
				g_pMGameGLInterface->setSpecularEnable(1);
			}
			if (this->drawMode == eMODELDRAW_WHOLEBYMATERIAL) {
				this->DrawPartsByMaterial(other->matrices);
			} else {
				this->DrawParts(other->matrices);
			}
			if (g_specularEnable != specular) {
				g_specularEnable = specular;
				g_pMGameGLInterface->setSpecularEnable(specular);
			}
		}
		PopMatrix();
	}
}

// Address: 0x000416C0
// Status: matching
CLayeredModel::CLayeredModel() {
	this->flags |= eMODELFLAG_LAYERED;
	this->useStage3 = 0;
	this->layerAlpha[1] = 0;
	this->layerAlpha[0] = 0;
	this->layerV[1] = 0;
	this->layerV[0] = 0;
	this->stage23Key = 0;
	this->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
}

// Address: 0x00041700
// Status: matching
// Draws every part of the model with one vertex shader and the
// pixel shader of the lighting (as CPaintModel::DrawParts), with a third
// texture stage.
void CLayeredModel::DrawParts(ModelMatrix * matrices, CModel * other) {
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_texIndexPerStage[2] != g_textureSlots.getTexIndex(this->stage23Key)) {
		g_texIndexPerStage[2] = g_textureSlots.getTexIndex(this->stage23Key);
		g_pMGameGLInterface->setTextureByIndex(2, g_textureSlots.getTexIndex(this->stage23Key));
	}
	if (this->useStage3 == 1 && g_texIndexPerStage[3] != g_textureSlots.getTexIndex(this->stage23Key)) {
		g_texIndexPerStage[3] = g_textureSlots.getTexIndex(this->stage23Key);
		g_pMGameGLInterface->setTextureByIndex(3, g_textureSlots.getTexIndex(this->stage23Key));
	}
	CVertexShader ** row = g_lpMusashi->layeredShaders[this->shaderIndex];
	CVertexShader * vertex;
	CPixelShader * pixel;
	if (this->drawMode == eMODELDRAW_WHOLETOON) {
		vertex = row[eMODELSHADER_TOON];
		if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
			g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
			g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
		}
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
		pixel = g_lpMusashi->pixelShaders[0];
	} else {
		if (this->flags & eMODELFLAG_LIT) {
			vertex = row[eMODELSHADER_LIT];
		} else {
			vertex = row[eMODELSHADER_PLAIN];
		}
		pixel = g_lpMusashi->pixelShaders[1];
	}
	if (vertex->SelectShader() >= 0) {
		if (pixel->SelectPixelShader() >= 0) {
			D3DVECTOR4 extra;
			extra.y = this->layerV[0];
			extra.w = this->layerV[1];
			extra.x = 0.0f;
			extra.z = 0.0f;
			D3DVECTOR4 transform = this->stage1Transform;
			transform.w += this->stage1VOffset;
			vertex->SetShaderConstant(0, &g_layeredMatrixConstants, 1);
			vertex->SetShaderConstant(2, &transform, 1);
			vertex->SetShaderConstant(4, &extra, 1);
			vertex->SetShaderConstant(6, NULL, 0x30);
			vertex->SetShaderConstant(7, NULL, 3);
			float values[8];
			values[3] = this->layerAlpha[0];
			values[0] = 0.0f;
			values[1] = 0.0f;
			values[2] = 0.0f;
			values[4] = 0.0f;
			values[5] = 0.0f;
			values[6] = 0.0f;
			values[7] = this->layerAlpha[1];
			pixel->SetPixelShaderConstant(0, values, 2);
			PushMatrix();
			for (UINT i = 0; i < this->matrixCount; i++) {
				LoadMatrix(matrices[i].m);
				vertex->SetShaderConstant(i * 4 + 11, NULL, 2);
			}
			PopMatrix();
			ModelMeshPart * part = this->wholeMesh->parts;
			for (UINT j = 0; j < this->wholeMesh->partCount; j++) {
				DWORD material;
				g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_DIFFUSE, &material);
				float diffuse[4];
				diffuse[0] = (float)((material >> 16) & 0xFF) * (1.0f / 255.0f);
				diffuse[1] = (float)((material >> 8) & 0xFF) * (1.0f / 255.0f);
				diffuse[2] = (float)(material & 0xFF) * (1.0f / 255.0f);
				diffuse[3] = (float)(material >> 24) * (1.0f / 255.0f);
				if (this->alphaOverride >= 0.0f) {
					diffuse[3] = this->alphaOverride;
				}
				vertex->SetShaderConstant(1, diffuse, 1);
				if (g_texIndexPerStage[0] != this->GetPartTexture(part->partTextureIndex)) {
					g_texIndexPerStage[0] = this->GetPartTexture(part->partTextureIndex);
					g_pMGameGLInterface->setTextureByIndex(0, this->GetPartTexture(part->partTextureIndex));
				}
				this->entryList->DrawEntryRange(this->wholeMesh->entry, part->triangles, part->firstIndex);
				g_objectCount++;
				part++;
			}
			pixel->DeselectPixelShader();
		}
		vertex->ClearShaderHandle();
	}
	if (this->drawMode == eMODELDRAW_WHOLETOON) {
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
		if (g_texIndexPerStage[1] != -1) {
			g_texIndexPerStage[1] = -1;
			g_pMGameGLInterface->setTextureByIndex(1, -1);
		}
	}
	if (g_texIndexPerStage[2] != -1) {
		g_texIndexPerStage[2] = -1;
		g_pMGameGLInterface->setTextureByIndex(2, -1);
	}
	if (g_texIndexPerStage[3] != -1) {
		g_texIndexPerStage[3] = -1;
		g_pMGameGLInterface->setTextureByIndex(3, -1);
	}
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlineScaled(other, g_lpMusashi->layeredOutlineShaders[this->shaderIndex]);
	}
}

// Address: 0x00041BF0
// Status: matching
// As CPaintModel::DrawPartsByMaterial with a third texture stage; the pixel shader
// constants are set for every part.
void CLayeredModel::DrawPartsByMaterial(ModelMatrix * matrices, CModel * other) {
	UINT i;
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_texIndexPerStage[2] != g_textureSlots.getTexIndex(this->stage23Key)) {
		g_texIndexPerStage[2] = g_textureSlots.getTexIndex(this->stage23Key);
		g_pMGameGLInterface->setTextureByIndex(2, g_textureSlots.getTexIndex(this->stage23Key));
	}
	if (this->useStage3 == 1 && g_texIndexPerStage[3] != g_textureSlots.getTexIndex(this->stage23Key)) {
		g_texIndexPerStage[3] = g_textureSlots.getTexIndex(this->stage23Key);
		g_pMGameGLInterface->setTextureByIndex(3, g_textureSlots.getTexIndex(this->stage23Key));
	}
	BOOL constantsSet = FALSE;
	ModelMeshPart * part = this->wholeMesh->parts;
	CVertexShader ** row = g_lpMusashi->layeredShaders[this->shaderIndex];
	for (i = 0; i < this->wholeMesh->partCount; i++, part++) {
		DWORD material[5];
		g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_PACKED, material);
		UINT bits = (material[1] >> 16) & 0xFF;
		UINT mode = bits & 0xF;
		UINT blend = bits >> 4 & 0xF;
		float uv[8] = {
			(float)((material[1] >> 8) & 0xF) * (1.0f / 16.0f),
			(float)((material[1] >> 12) & 0xF) * (1.0f / 16.0f),
			(float)(material[1] & 0xF) * (1.0f / 16.0f),
			(float)((material[1] >> 4) & 0xF) * (1.0f / 16.0f),
		};
		float diffuse[4];
		diffuse[0] = (float)((material[0] >> 16) & 0xFF) * (1.0f / 255.0f);
		diffuse[1] = (float)((material[0] >> 8) & 0xFF) * (1.0f / 255.0f);
		diffuse[2] = (float)(material[0] & 0xFF) * (1.0f / 255.0f);
		diffuse[3] = (float)(material[0] >> 24) * (1.0f / 255.0f);
		if (this->alphaOverride >= 0.0f) {
			diffuse[3] = this->alphaOverride;
		}
		if (g_texIndexPerStage[0] != this->GetPartTexture(part->partTextureIndex)) {
			g_texIndexPerStage[0] = this->GetPartTexture(part->partTextureIndex);
			g_pMGameGLInterface->setTextureByIndex(0, this->GetPartTexture(part->partTextureIndex));
		}
		CVertexShader * vertex;
		CPixelShader * pixel;
		material[1] &= 0xFFFFFF;
		if (material[1] == 0xFFFFFF || material[1] == 0xFF0000) {
			if (g_texIndexPerStage[1] != -1) {
				g_texIndexPerStage[1] = -1;
				g_pMGameGLInterface->setTextureByIndex(1, -1);
			}
			vertex = row[eMODELSHADER_LIT];
			pixel = g_lpMusashi->pixelShaders[5];
		} else {
			switch (mode & 7) {
			case eMODELSHADER_MOVING: {
				UINT period = g_materialAnimPeriods[blend];
				UINT frame = g_lpActMan->m_dwAnimFrame % (((material[1] & 0xFF) + 1) * period) / period;
				float step = (float)((material[1] >> 8) & 0xFF) * (1.0f / 256.0f);
				uv[3] = 1.0f;
				uv[0] = 1.0f;
				uv[2] = 0.0f;
				uv[1] = 0.0f;
				if (mode == eMODELSHADER_MOVING) {
					uv[4] = (float)frame * step;
					uv[5] = 0.0f;
				} else {
					uv[4] = 0.0f;
					uv[5] = (float)frame * step;
				}
				vertex = row[eMODELSHADER_MOVING];
				pixel = g_lpMusashi->pixelShaders[1];
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				break;
			}
			case eMODELSHADER_TOON:
				uv[3] += this->stage1VOffset;
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
			case eMODELSHADER_NORMAL:
			case eMODELSHADER_POSITIONXY:
			case eMODELSHADER_POSITIONXZ:
				mode &= 7;
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				vertex = row[mode];
				pixel = g_lpMusashi->pixelShaders[g_layeredPixelByBlend[blend]];
				break;
			case eMODELSHADER_HIGHLIGHT:
				mode = eMODELSHADER_HIGHLIGHT;
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				vertex = row[eMODELSHADER_HIGHLIGHT];
				vertex->SetShaderConstant(3, NULL, 0x40);
				pixel = g_lpMusashi->pixelShaders[g_layeredPixelByBlend[blend]];
				break;
			case eMODELSHADER_LIGHTAXES: {
				D3DVECTOR4 axes[2];
				vProd((D3DVECTOR *)&axes[0], (D3DVECTOR *)&g_lpMusashi->lightAxisX, uv[0]);
				vProd((D3DVECTOR *)&axes[1], (D3DVECTOR *)&g_lpMusashi->lightAxisDown, uv[2]);
				axes[0].w = uv[1];
				axes[1].w = uv[3];
				uv[0] = axes[0].x;
				uv[1] = axes[1].x;
				uv[2] = axes[0].y;
				uv[3] = axes[1].y;
				uv[4] = axes[0].z;
				uv[5] = axes[1].z;
				uv[6] = axes[0].w;
				uv[7] = axes[1].w;
				vertex = row[eMODELSHADER_LIGHTAXES];
				pixel = g_lpMusashi->pixelShaders[g_layeredPixelByBlend[blend]];
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				mode = eMODELSHADER_LIGHTAXES;
				break;
			}
			case eMODELSHADER_PLAIN:
				mode = eMODELSHADER_PLAIN;
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				if (blend > 0) {
					g_pMGameGLInterface->SetBlendFunc(g_materialBlendFactors[blend][0], g_materialBlendFactors[blend][1]);
					if ((blend == eMATERIALBLEND_ADDCOLOUR || blend == eMATERIALBLEND_ADDALPHA) && g_fogEnable != FALSE) {
						g_fogEnable = FALSE;
						g_pMGameGLInterface->setFogEnable(FALSE);
					}
				}
				vertex = row[eMODELSHADER_PLAIN];
				pixel = g_lpMusashi->pixelShaders[1];
				break;
			}
		}
		if (vertex->SelectShader() >= 0) {
			if (!constantsSet) {
				D3DVECTOR4 extra;
				extra.x = 0.0f;
				extra.y = this->layerV[0];
				extra.z = 0.0f;
				extra.w = this->layerV[1];
				vertex->SetShaderConstant(0, &g_layeredMaterialConstants, 1);
				vertex->SetShaderConstant(4, &extra, 1);
				vertex->SetShaderConstant(6, NULL, 0x30);
				vertex->SetShaderConstant(7, NULL, 3);
				PushMatrix();
				for (UINT j = 0; j < this->matrixCount; j++) {
					LoadMatrix(matrices[j].m);
					vertex->SetShaderConstant(j * 4 + 11, NULL, 2);
				}
				PopMatrix();
				constantsSet = TRUE;
			}
			vertex->SetShaderConstant(1, diffuse, 1);
			vertex->SetShaderConstant(2, uv, 2);
			if (pixel->SelectPixelShader() >= 0) {
				float values[8];
				values[3] = this->layerAlpha[0];
				values[0] = 0.0f;
				values[1] = 0.0f;
				values[2] = 0.0f;
				values[4] = 0.0f;
				values[5] = 0.0f;
				values[6] = 0.0f;
				values[7] = this->layerAlpha[1];
				pixel->SetPixelShaderConstant(0, values, 2);
				this->entryList->DrawEntryRange(this->wholeMesh->entry, part->triangles, part->firstIndex);
				g_objectCount++;
				pixel->DeselectPixelShader();
			}
			if (mode == eMODELSHADER_PLAIN && blend > 0) {
				g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			}
			vertex->ClearShaderHandle();
		}
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
	}
	if (g_texIndexPerStage[1] != -1) {
		g_texIndexPerStage[1] = -1;
		g_pMGameGLInterface->setTextureByIndex(1, -1);
	}
	if (g_texIndexPerStage[2] != -1) {
		g_texIndexPerStage[2] = -1;
		g_pMGameGLInterface->setTextureByIndex(2, -1);
	}
	if (g_texIndexPerStage[3] != -1) {
		g_texIndexPerStage[3] = -1;
		g_pMGameGLInterface->setTextureByIndex(3, -1);
	}
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlineScaled(other, g_lpMusashi->layeredOutlineShaders[this->shaderIndex]);
	}
}

// Address: 0x000425C0
// Status: matching
// Symbol: ??1CPaintModel@@UAE@XZ
// Implicit destructor of the CModel subclasses (a jump to ~CModel), shared by them.

extern DWORD g_paintLayouts[4];

/* JSRF Decompilation: JSRF/Mission/CGizaModel.cpp
CGizaModel, the model of the big graffiti.
*/

#include "CGizaModel.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../CMusashi.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/MotionFile.hpp"
#include "../Core/FRNG.hpp"

void __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);
extern const DWORD g_materialTextureOps[];
extern const DWORD g_materialBlendFactors[][2];
extern const DWORD g_materialAnimPeriods[];
extern DWORD g_gizaLayouts[2];
extern BOOL g_fogEnable;
extern UINT g_objectCount;
extern DWORD g_textureOps[4];

// Address: 0x0003D790
// Status: matching
CGizaModel::CGizaModel() {
	this->flags |= eMODELFLAG_GIZA;
	this->baseAlpha = 0.94f;
	this->fogFade = 0.6f;
	this->scale = 20.0f;
	this->meshScale = 1.0f;
	this->direction.y = 0.0f;
	this->direction.x = 0.0f;
	this->direction.z = -1.0f;
	this->meshBlend = 1.0f;
	this->flicker = g_fRng.get();
	this->frame = 0;
}

// Address: 0x0003E230
// Status: matching
// The draw kinds 1 and 2 get a mesh for the whole model, kind 1 as one buffer. Clears eMODELFLAG_OUTLINED.
void CGizaModel::Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes) {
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
			this->MakeWholeBuffer(&nodes[nodeCount], this->wholeMesh);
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
	this->flags &= ~eMODELFLAG_OUTLINED;
}

// Address: 0x0003E3C0
// Status: matching
// Changes the flicker every third draw, then draws at the matrices of another model.
void CGizaModel::DrawAt(CModel * other) {
	if (this->entryList != NULL) {
		this->frame++;
		if (this->frame >= 3) {
			this->frame = 0;
			this->flicker = g_fRng.get();
		}
		PushMatrix();
		this->DrawPartsByMaterial(other);
		PopMatrix();
	}
}

// Makes the vertex buffer of the whole model in the format of the pass.
inline void CGizaModel::MakeWholeBuffer(ModelNode * node, ModelMesh * mesh) {
	MeshDescription * model = node->model;
	mesh->entry = this->entryList->MakeEntryFromMesh(g_gizaLayouts[this->shaderIndex], model, 0x100);
	mesh->outlineEntry = 0;
	this->CopyParts(node, mesh);
}

// Address: 0x0003D830
// Status: matching
// Draws the parts of the whole model by their materials, as CModel::DrawWholeMeshByMaterial does, at the
// matrices of another model. The first shader that begins gets the constants for all of them.
void CGizaModel::DrawPartsByMaterial(CModel * other) {
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	float direction[4] = { 0.0f };
	direction[0] = this->direction.x;
	direction[1] = this->direction.y;
	direction[2] = this->direction.z;
	BOOL constantsSet = FALSE;
	ModelMeshPart * part = this->wholeMesh->parts;
	CVertexShader ** contexts;
	if (this->shaderIndex == 2) {
		contexts = g_lpMusashi->gizaShaders[0];
	} else if (this->shaderIndex == 3) {
		contexts = g_lpMusashi->gizaShaders[1];
	} else {
		contexts = g_lpMusashi->gizaShaders[this->shaderIndex];
	}
	for (UINT i = 0; i < this->wholeMesh->partCount; i++, part++) {
		DWORD material[5];
		g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_PACKED, material);
		BOOL stage1 = FALSE;
		UINT bits = material[1] >> 16 & 0xFF;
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
		if (g_texIndexPerStage[0] != this->GetPartTexture(part->partTextureIndex)) {
			g_texIndexPerStage[0] = this->GetPartTexture(part->partTextureIndex);
			g_pMGameGLInterface->setTextureByIndex(0, this->GetPartTexture(part->partTextureIndex));
		}
		CVertexShader * context;
		material[1] &= 0xFFFFFF;
		if (material[1] == 0xFFFFFF || material[1] == 0xFF0000) {
			if (g_texIndexPerStage[1] != -1) {
				g_texIndexPerStage[1] = -1;
				g_pMGameGLInterface->setTextureByIndex(1, -1);
			}
			context = contexts[eMODELSHADER_LIT];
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
				context = contexts[eMODELSHADER_MOVING];
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				break;
			}
			case eMODELSHADER_TOON:
				uv[3] += this->stage1VOffset;
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
				stage1 = TRUE;
			case eMODELSHADER_NORMAL:
			case eMODELSHADER_POSITIONXY:
			case eMODELSHADER_POSITIONXZ:
				mode &= 7;
				if (g_textureOps[1] != g_materialTextureOps[blend]) {
					g_textureOps[1] = g_materialTextureOps[blend];
					g_pMGameGLInterface->setTextureOps(1, g_materialTextureOps[blend]);
				}
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				context = contexts[mode];
				break;
			case eMODELSHADER_HIGHLIGHT:
				mode = eMODELSHADER_HIGHLIGHT;
				if (g_textureOps[1] != g_materialTextureOps[blend]) {
					g_textureOps[1] = g_materialTextureOps[blend];
					g_pMGameGLInterface->setTextureOps(1, g_materialTextureOps[blend]);
				}
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				context = contexts[eMODELSHADER_HIGHLIGHT];
				context->SetShaderConstant(3, NULL, 0x40);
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
				context = contexts[eMODELSHADER_LIGHTAXES];
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
				stage1 = TRUE;
				if (g_textureOps[1] != g_materialTextureOps[blend]) {
					g_textureOps[1] = g_materialTextureOps[blend];
					g_pMGameGLInterface->setTextureOps(1, g_materialTextureOps[blend]);
				}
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
				context = contexts[eMODELSHADER_PLAIN];
				break;
			}
		}
		if (context->SelectShader() >= 0) {
			if (!constantsSet) {
				float constants[4];
				constants[0] = 1024.0f;
				constants[1] = 1.0f;
				constants[2] = 0.0f;
				constants[3] = 0.5f;
				float scale = (this->flicker * 0.4f + 0.6f) * this->scale;
				float m[16];
				g_pMGameGLInterface->getTransform(1, (D3DMATRIX *)m, 0);
				float depth = m[11] * other->matrices[0].m[14];
				float alpha = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_MESH_BA);
				float meshAP = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_MESH_AP);
				if (g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_CAMALPHA_ENABLE) > 0.5f) {
					float distance = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_CAMALPHA_DIST);
					if (depth >= 0.0f && depth < distance) {
						meshAP += 1.0f - depth / distance;
						alpha = (depth / distance * 0.6f + 0.4f) * alpha;
					}
				}
				float values[4];
				values[0] = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_MESH_IP);
				values[1] = scale;
				values[2] = alpha;
				values[3] = meshAP;
				context->SetShaderConstant(0, constants, 1);
				context->SetShaderConstant(4, values, 1);
				context->SetShaderConstant(5, direction, 1);
				context->SetShaderConstant(6, NULL, 0x30);
				context->SetShaderConstant(7, NULL, 3);
				PushMatrix();
				for (UINT j = 0; j < this->matrixCount; j++) {
					LoadMatrix(other->matrices[j].m);
					context->SetShaderConstant(j * 4 + 11, NULL, 2);
				}
				PopMatrix();
				constantsSet = TRUE;
			}
			context->SetShaderConstant(1, diffuse, 1);
			context->SetShaderConstant(2, uv, 2);
			this->entryList->DrawEntryRange(this->wholeMesh->entry, part->triangles, part->firstIndex);
			g_objectCount++;
			if (mode == eMODELSHADER_PLAIN && blend > 0) {
				g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			}
			context->ClearShaderHandle();
		}
		if (stage1) {
			g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
		}
	}
	if (g_texIndexPerStage[1] != -1) {
		g_texIndexPerStage[1] = -1;
		g_pMGameGLInterface->setTextureByIndex(1, -1);
	}
}

// Address: 0x0003E210
// Status: matching
// Symbol: ??_GCGizaModel@@UAEPAXI@Z
// CGizaModel::`scalar_deleting_destructor', generated with the vtable.

/* JSRF Decompilation: JSRF/Mission/CGizaModel.cpp
Object 0x0003D790-0x0003E41F: the CModel class
CGizaModel (vtable 0x001CA490; its exception handler 0x00187188 serves the
constructor).

The vtable of CGizaModel overrides slots 1 and 6 of CModel (0x0003E230 and
0x0003E3C0) and shares the others; its scalar deleting destructor is the
folded body 0x0003E210 (shared by the CModel subclasses), which
calls the thunk at 0x000425C0 (a jump to ~CModel); the vtables of the two
classes of CPaintModel point at the same body.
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
	this->flags |= 0x200;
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
// Slot 1: as CPaintModel's (the whole model is one buffer for the kinds 1
// and 2), but the buffer is made by MakeWholeBuffer, from the model of the
// last node with the vertex format of the pass, and the draw flag 0x10 is
// cleared.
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
	if (nodeCount > 0 && !(this->flags & 4)) {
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
	this->flags &= ~0x10;
}

// Address: 0x0003E3C0
// Status: matching
// Slot 6: every third draw changes the flicker, then draws at the matrices
// of another CModel.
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

// The vertex buffer of the whole model, in the format of the pass: what
// CreateMesh is to CPaintModel. Slot 1 is its only user.
inline void CGizaModel::MakeWholeBuffer(ModelNode * node, ModelMesh * mesh) {
	MeshDescription * model = node->model;
	mesh->entry = this->entryList->MakeEntryFromMesh(g_gizaLayouts[this->shaderIndex], model, 0x100);
	mesh->outlineEntry = 0;
	this->CopyParts(node, mesh);
}

// Address: 0x0003D830
// Status: matching
// Draws each part of +0x0C through a vertex shader context of the rows at
// CMusashi 0x378 as CModel::DrawWholeMeshByMaterial does (the pass and blend come from
// the material byte of the part's texture, with the same switch), at the
// matrices of another CModel. The constants are set once, through the first
// context that begins: the shader constants, a flicker scale from the
// camera distance and the graphics settings of the giza meshes, then the
// matrices.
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
			context = contexts[8];
		} else {
			switch (mode & 7) {
			case 7: {
				UINT period = g_materialAnimPeriods[blend];
				UINT frame = g_lpActMan->m_dwAnimFrame % (((material[1] & 0xFF) + 1) * period) / period;
				float step = (float)((material[1] >> 8) & 0xFF) * (1.0f / 256.0f);
				uv[3] = 1.0f;
				uv[0] = 1.0f;
				uv[2] = 0.0f;
				uv[1] = 0.0f;
				if (mode == 7) {
					uv[4] = (float)frame * step;
					uv[5] = 0.0f;
				} else {
					uv[4] = 0.0f;
					uv[5] = (float)frame * step;
				}
				context = contexts[7];
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				break;
			}
			case 4:
				uv[3] += this->stage1VOffset;
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
				stage1 = TRUE;
			case 1:
			case 2:
			case 3:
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
			case 5:
				mode = 5;
				if (g_textureOps[1] != g_materialTextureOps[blend]) {
					g_textureOps[1] = g_materialTextureOps[blend];
					g_pMGameGLInterface->setTextureOps(1, g_materialTextureOps[blend]);
				}
				if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(this->stage1Key)) {
					g_texIndexPerStage[1] = g_textureSlots.getTexIndex(this->stage1Key);
					g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(this->stage1Key));
				}
				context = contexts[5];
				context->SetShaderConstant(3, NULL, 0x40);
				break;
			case 6: {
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
				context = contexts[6];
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
				mode = 6;
				break;
			}
			case 0:
				mode = 0;
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				if (blend > 0) {
					g_pMGameGLInterface->SetBlendFunc(g_materialBlendFactors[blend][0], g_materialBlendFactors[blend][1]);
					if ((blend == 2 || blend == 5) && g_fogEnable != FALSE) {
						g_fogEnable = FALSE;
						g_pMGameGLInterface->setFogEnable(FALSE);
					}
				}
				context = contexts[0];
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
				float alpha = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_CAMALPHA);
				float meshBA = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_MESH_BA);
				if (g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_DIST) > 0.5f) {
					float fog = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_FOG);
					if (depth >= 0.0f && depth < fog) {
						meshBA += 1.0f - depth / fog;
						alpha = (depth / fog * 0.6f + 0.4f) * alpha;
					}
				}
				float values[4];
				values[0] = g_graphicsSettings.getGraphicsSetting(eGRAPHICSSETTINGTYPE_GIZA_MESH_AP);
				values[1] = scale;
				values[2] = alpha;
				values[3] = meshBA;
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
			if (mode == 0 && blend > 0) {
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
// CGizaModel::`scalar deleting destructor', folded with those of the other
// CModel subclasses into this body. Its destructor call goes to the
// thunk at 0x000425C0 (a jump to ~CModel, shared by the CModel subclasses
// and kept in the object of CPaintModel): the destructor the
// compiler writes for this class is one of them.

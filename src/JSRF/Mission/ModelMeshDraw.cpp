/* JSRF Decompilation: JSRF/Mission/ModelMeshDraw.cpp
The functions that draw one mesh of a CModel, one for each drawing kind, their table g_meshDrawFuncs, and
IsMeshVisible.
*/

#include "../Files/EffectAndStageObjFiles.hpp"
#include "ModelMeshDraw.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/CVertexBuffer.hpp"
#include "../CMusashi.hpp"
#include "../Core/CTextureSlots.hpp"


float __fastcall vNorm(D3DVECTOR * v);

void __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);
extern const DWORD g_materialTextureOps[]; // texture stage 1 operations by material blend
extern const DWORD g_materialBlendFactors[][2]; // blend factors by material blend
extern const DWORD g_materialAnimPeriods[]; // animation frame lengths by material blend
extern BOOL g_fogEnable;

extern UINT g_objectCount;
extern BOOL g_lighting;
extern int  g_texIndexPerStage[4];
extern DWORD g_textureOps[4];

// Address: 0x0005BCE0
// Status: matching
// Frustum test of the bounding sphere of mesh: its centre transformed by the
// mesh matrix, its radius scaled by the same matrix when flags has 0x80. True
// when flags has no 0x08 (no test) or the sphere is visible.
BOOL IsMeshVisible(DWORD flags, ModelMesh * mesh) {
	if (flags & 0x08) {
		D3DVECTOR4 sphere;
		sphere.w = mesh->sphere.w;
		PushMatrix();
		TranslateCoord(mesh->nodeMatrix.m);
		TransformVertex(&sphere.x, &mesh->sphere.x);
		if (flags & 0x80) {
			D3DVECTOR radius;
			radius.x = 0.0f;
			radius.y = 0.0f;
			radius.z = sphere.w;
			TransformNormal(&radius.x, &radius.x);
			sphere.w = vNorm(&radius);
		}
		PopMatrix();
		if (!g_pMGameGLInterface->SphereVisibility(&sphere)) {
			return FALSE;
		}
	}
	return TRUE;
}

// Address: 0x0005BD80
// Status: matching
// Mesh function 1: each part with its texture and, when it has one, its material.
void DrawMeshWithMaterials(CModel * model, ModelMesh * mesh) {
	if (IsMeshVisible(model->flags, mesh)) {
		ModelMeshPart * part = mesh->parts;
		for (UINT i = 0; i < mesh->partCount; i++) {
			g_objectCount++;
			if (g_texIndexPerStage[0] != model->GetPartTexture(part->partTextureIndex)) {
				g_texIndexPerStage[0] = model->GetPartTexture(part->partTextureIndex);
				g_pMGameGLInterface->setTextureByIndex(0, model->GetPartTexture(part->partTextureIndex));
			}
			if (part->texture != -1) {
				g_pMGameGLInterface->setMaterial(part->texture);
			}
			model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
			part++;
		}
	}
}

// Address: 0x0005BE50
// Status: matching
// Mesh function 0: as DrawMeshWithMaterials without the material.
void DrawMeshTextured(CModel * model, ModelMesh * mesh) {
	if (IsMeshVisible(model->flags, mesh)) {
		ModelMeshPart * part = mesh->parts;
		for (UINT i = 0; i < mesh->partCount; i++) {
			g_objectCount++;
			if (g_texIndexPerStage[0] != model->GetPartTexture(part->partTextureIndex)) {
				g_texIndexPerStage[0] = model->GetPartTexture(part->partTextureIndex);
				g_pMGameGLInterface->setTextureByIndex(0, model->GetPartTexture(part->partTextureIndex));
			}
			model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
			part++;
		}
	}
}

// Address: 0x0005BF00
// Status: matching
// Mesh function 3: draws each part by its material without vertex shaders. mode is how the second texture is
// laid on; from 8 on the first takes its place and stage 1 stays empty. blend picks the blend factors or the
// texture operation. The materials 0xFFFFFF and 0xFF0000 are drawn plainly.
void DrawMeshByMaterial(CModel * model, ModelMesh * mesh) {
	BOOL fogEnable = g_fogEnable;
	BOOL texCoordsChanged = FALSE;
	if (IsMeshVisible(model->flags, mesh)) {
		ModelMeshPart * part = mesh->parts;
		for (UINT i = 0; i < mesh->partCount; i++, part++) {
			DWORD material[5];
			g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_PACKED, material);
			UINT bits = material[1] >> 16 & 0xFF;
			UINT mode = bits & 0xF;
			UINT blend = bits >> 4 & 0xF;
			float params[4];
			params[0] = (float)((material[1] >> 8) & 0xF) * (1.0f / 16.0f);
			params[1] = (float)((material[1] >> 12) & 0xF) * (1.0f / 16.0f);
			params[2] = (float)(material[1] & 0xF) * (1.0f / 16.0f);
			params[3] = (float)((material[1] >> 4) & 0xF) * (1.0f / 16.0f);
			if (g_texIndexPerStage[0] != model->GetPartTexture(part->partTextureIndex)) {
				g_texIndexPerStage[0] = model->GetPartTexture(part->partTextureIndex);
				g_pMGameGLInterface->setTextureByIndex(0, model->GetPartTexture(part->partTextureIndex));
			}
			material[1] &= 0xFFFFFF;
			if (material[1] == 0xFFFFFF || material[1] == 0xFF0000) {
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				if (model->flags & 1) {
					if (g_lighting != TRUE) {
						g_lighting = TRUE;
						g_pMGameGLInterface->setLighting(TRUE);
					}
					g_pMGameGLInterface->setMaterial(part->texture);
				}
				model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
				if (g_lighting != FALSE) {
					g_lighting = FALSE;
					g_pMGameGLInterface->setLighting(FALSE);
				}
			} else {
				switch (mode & 7) {
				case eMODELSHADER_MOVING: {
					UINT period = g_materialAnimPeriods[blend];
					UINT frame = g_lpActMan->m_dwAnimFrame % (((material[1] & 0xFF) + 1) * period) / period;
					float step = (float)((material[1] >> 8) & 0xFF) * (1.0f / 256.0f);
					float matrix[6] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
					if (g_texIndexPerStage[1] != -1) {
						g_texIndexPerStage[1] = -1;
						g_pMGameGLInterface->setTextureByIndex(1, -1);
					}
					texCoordsChanged = TRUE;
					if (mode == eMODELSHADER_MOVING) {
						matrix[2] = (float)frame * step;
					} else {
						matrix[5] = (float)frame * step;
					}
					model->entryList->SetTextureTransformKind(0, 7);
					model->entryList->SetTextureTransform(0, matrix);
					model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
					model->entryList->ResetTextureTransform(0);
					break;
				}
				case eMODELSHADER_TOON: {
					UINT stage = 1;
					if (mode >= 8) {
						if (g_textureOps[0] != g_materialTextureOps[blend]) {
							g_textureOps[0] = g_materialTextureOps[blend];
							g_pMGameGLInterface->setTextureOps(0, g_materialTextureOps[blend]);
						}
						if (g_texIndexPerStage[1] != -1) {
							g_texIndexPerStage[1] = -1;
							g_pMGameGLInterface->setTextureByIndex(1, -1);
						}
						stage = 0;
					} else {
						if (g_textureOps[1] != g_materialTextureOps[blend]) {
							g_textureOps[1] = g_materialTextureOps[blend];
							g_pMGameGLInterface->setTextureOps(1, g_materialTextureOps[blend]);
						}
						if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(model->stage1Key)) {
							g_texIndexPerStage[1] = g_textureSlots.getTexIndex(model->stage1Key);
							g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(model->stage1Key));
						}
					}
					params[3] += model->stage1VOffset;
					g_pMGameGLInterface->SetAddressMode(stage, eADDRESSMODE_CLAMP);
					model->entryList->SetTextureTransformKind(stage, 4);
					model->entryList->SetTextureTransform(stage, params);
					model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
					model->entryList->ResetTextureTransform(stage);
					g_pMGameGLInterface->SetAddressMode(stage, eADDRESSMODE_WRAP);
					if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
						g_textureOps[0] = eTEXTUREOP_MODULATE;
						g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
					}
					break;
				}
				case eMODELSHADER_NORMAL:
				case eMODELSHADER_POSITIONXY:
				case eMODELSHADER_POSITIONXZ:
				case eMODELSHADER_HIGHLIGHT: {
					UINT stage = 1;
					if (mode >= 8) {
						mode &= 7;
						if (g_textureOps[0] != g_materialTextureOps[blend]) {
							g_textureOps[0] = g_materialTextureOps[blend];
							g_pMGameGLInterface->setTextureOps(0, g_materialTextureOps[blend]);
						}
						if (g_texIndexPerStage[1] != -1) {
							g_texIndexPerStage[1] = -1;
							g_pMGameGLInterface->setTextureByIndex(1, -1);
						}
						stage = 0;
					} else {
						if (g_textureOps[1] != g_materialTextureOps[blend]) {
							g_textureOps[1] = g_materialTextureOps[blend];
							g_pMGameGLInterface->setTextureOps(1, g_materialTextureOps[blend]);
						}
						if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(model->stage1Key)) {
							g_texIndexPerStage[1] = g_textureSlots.getTexIndex(model->stage1Key);
							g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(model->stage1Key));
						}
					}
					model->entryList->SetTextureTransformKind(stage, g_materialTextureOps[7 + mode]);
					model->entryList->SetTextureTransform(stage, params);
					model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
					model->entryList->ResetTextureTransform(stage);
					if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
						g_textureOps[0] = eTEXTUREOP_MODULATE;
						g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
					}
					break;
				}
				case eMODELSHADER_LIGHTAXES: {
					UINT stage = 1;
					if (mode >= 8) {
						if (g_textureOps[0] != g_materialTextureOps[blend]) {
							g_textureOps[0] = g_materialTextureOps[blend];
							g_pMGameGLInterface->setTextureOps(0, g_materialTextureOps[blend]);
						}
						if (g_texIndexPerStage[1] != -1) {
							g_texIndexPerStage[1] = -1;
							g_pMGameGLInterface->setTextureByIndex(1, -1);
						}
						stage = 0;
					} else {
						if (g_textureOps[1] != g_materialTextureOps[blend]) {
							g_textureOps[1] = g_materialTextureOps[blend];
							g_pMGameGLInterface->setTextureOps(1, g_materialTextureOps[blend]);
						}
						if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(model->stage1Key)) {
							g_texIndexPerStage[1] = g_textureSlots.getTexIndex(model->stage1Key);
							g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(model->stage1Key));
						}
					}
					D3DVECTOR4 axes[2];
					vProd((D3DVECTOR *)&axes[0], (D3DVECTOR *)&g_lpMusashi->lightAxisX, params[0]);
					vProd((D3DVECTOR *)&axes[1], (D3DVECTOR *)&g_lpMusashi->lightAxisDown, params[2]);
					axes[0].w = params[1];
					axes[1].w = params[3];
					model->entryList->SetTextureTransformKind(stage, 6);
					model->entryList->SetTextureTransform(stage, (float *)axes);
					g_pMGameGLInterface->SetAddressMode(stage, eADDRESSMODE_CLAMP);
					model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
					model->entryList->ResetTextureTransform(stage);
					g_pMGameGLInterface->SetAddressMode(stage, eADDRESSMODE_WRAP);
					if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
						g_textureOps[0] = eTEXTUREOP_MODULATE;
						g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
					}
					break;
				}
				case eMODELSHADER_PLAIN:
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
					model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
					if (blend > 0) {
						g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
						if ((blend == eMATERIALBLEND_ADDCOLOUR || blend == eMATERIALBLEND_ADDALPHA) && g_fogEnable != fogEnable) {
							g_fogEnable = fogEnable;
							g_pMGameGLInterface->setFogEnable(fogEnable);
						}
					}
					break;
				}
			}
			g_objectCount++;
		}
		if (texCoordsChanged) {
			g_pMGameGLInterface->setTexCoordIndex(0, 0);
			CVertexBuffer * end = g_lpMusashi->buffer;
			end->DrawBufferPoints();
		}
	}
}

// Address: 0x0005C840
// Status: matching
// Mesh function 4: draws the parts with their textures, but skips the mesh and those of its parts
// whose spheres are out of view.
void DrawMeshVisibleParts(CModel * model, ModelMesh * mesh) {
	D3DVECTOR4 sphere;
	sphere.x = mesh->sphere.x;
	sphere.y = mesh->sphere.y;
	sphere.z = mesh->sphere.z;
	sphere.w = mesh->sphere.w;
	TransformVertex(&sphere.x, &sphere.x);
	if (!g_pMGameGLInterface->SphereVisibility(&sphere)) {
		return;
	}
	ModelMeshPart * part = mesh->parts;
	PushMatrix();
	TranslateCoord(mesh->nodeMatrix.m);
	for (UINT i = 0; i < mesh->partCount; i++, part++) {
		BOOL visible = TRUE;
		if (part->partSphere != NULL) {
			D3DVECTOR4 partSphere;
			partSphere.x = part->partSphere->x;
			partSphere.y = part->partSphere->y;
			partSphere.z = part->partSphere->z;
			partSphere.w = part->partSphere->w;
			TransformVertex(&partSphere.x, &partSphere.x);
			visible = g_pMGameGLInterface->SphereVisibility(&partSphere);
		}
		if (visible) {
			g_objectCount++;
			if (g_texIndexPerStage[0] != model->GetPartTexture(part->partTextureIndex)) {
				g_texIndexPerStage[0] = model->GetPartTexture(part->partTextureIndex);
				g_pMGameGLInterface->setTextureByIndex(0, model->GetPartTexture(part->partTextureIndex));
			}
			model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
		}
	}
	PopMatrix();
}

// Address: 0x0005C990
// Status: matching
// Mesh function 5: draws the parts through one vertex shader, each in the diffuse colour of its material.
// alphaOverride replaces the alpha when it is not negative.
void DrawMeshWithShader(CModel * model, ModelMesh * mesh) {
	if (IsMeshVisible(model->flags, mesh)) {
		CVertexShader * context = g_lpMusashi->plainShaders[eMODELSHADER_PLAIN];
		ModelMeshPart * part = mesh->parts;
		context->SetShaderConstant(0xB, NULL, 2);
		for (UINT i = 0; i < mesh->partCount; i++) {
			g_objectCount++;
			if (g_texIndexPerStage[0] != model->GetPartTexture(part->partTextureIndex)) {
				g_texIndexPerStage[0] = model->GetPartTexture(part->partTextureIndex);
				g_pMGameGLInterface->setTextureByIndex(0, model->GetPartTexture(part->partTextureIndex));
			}
			if (part->texture != -1) {
				DWORD material;
				float diffuse[4];
				g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_DIFFUSE, &material);
				diffuse[0] = (float)((material >> 16) & 0xFF) * (1.0f / 255.0f);
				diffuse[1] = (float)((material >> 8) & 0xFF) * (1.0f / 255.0f);
				diffuse[2] = (float)(material & 0xFF) * (1.0f / 255.0f);
				diffuse[3] = (float)(material >> 24) * (1.0f / 255.0f);
				if (model->alphaOverride >= 0.0f) {
					diffuse[3] = model->alphaOverride;
				}
				context->SetShaderConstant(1, diffuse, 1);
			} else {
				float white[4];
				white[0] = 1.0f;
				white[1] = 1.0f;
				white[2] = 1.0f;
				white[3] = 1.0f;
				context->SetShaderConstant(1, white, 1);
			}
			model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
			part++;
		}
	}
}

// Address: 0x0005CB90
// Status: matching
// Mesh function 6: draws each part by its material through a vertex shader, as CModel::DrawWholeMeshByMaterial
// does for the whole model. The first shader that begins gets the matrices for all of them.
void DrawMeshByMaterialWithShader(CModel * model, ModelMesh * mesh) {
	if (IsMeshVisible(model->flags, mesh)) {
		BOOL fogEnable = g_fogEnable;
		CVertexShader ** contexts = g_lpMusashi->plainShaders;
		ModelMeshPart * part = mesh->parts;
		BOOL constantsSet = FALSE;
		for (UINT i = 0; i < mesh->partCount; i++, part++) {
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
			if (model->alphaOverride >= 0.0f) {
				diffuse[3] = model->alphaOverride;
			}
			if (g_texIndexPerStage[0] != model->GetPartTexture(part->partTextureIndex)) {
				g_texIndexPerStage[0] = model->GetPartTexture(part->partTextureIndex);
				g_pMGameGLInterface->setTextureByIndex(0, model->GetPartTexture(part->partTextureIndex));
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
					uv[3] += model->stage1VOffset;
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
					if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(model->stage1Key)) {
						g_texIndexPerStage[1] = g_textureSlots.getTexIndex(model->stage1Key);
						g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(model->stage1Key));
					}
					context = contexts[mode];
					break;
				case eMODELSHADER_HIGHLIGHT:
					mode = eMODELSHADER_HIGHLIGHT;
					if (g_textureOps[1] != g_materialTextureOps[blend]) {
						g_textureOps[1] = g_materialTextureOps[blend];
						g_pMGameGLInterface->setTextureOps(1, g_materialTextureOps[blend]);
					}
					if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(model->stage1Key)) {
						g_texIndexPerStage[1] = g_textureSlots.getTexIndex(model->stage1Key);
						g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(model->stage1Key));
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
					if (g_texIndexPerStage[1] != g_textureSlots.getTexIndex(model->stage1Key)) {
						g_texIndexPerStage[1] = g_textureSlots.getTexIndex(model->stage1Key);
						g_pMGameGLInterface->setTextureByIndex(1, g_textureSlots.getTexIndex(model->stage1Key));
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
					context->SetShaderConstant(0, constants, 1);
					context->SetShaderConstant(6, NULL, 0x30);
					context->SetShaderConstant(7, NULL, 3);
					context->SetShaderConstant(0xB, NULL, 2);
					constantsSet = TRUE;
				}
				context->SetShaderConstant(1, diffuse, 1);
				context->SetShaderConstant(2, uv, 2);
				model->entryList->DrawEntryRange(mesh->entry, part->triangles, part->firstIndex);
				g_objectCount++;
				if (mode == eMODELSHADER_PLAIN && blend > 0) {
					g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
					if ((blend == eMATERIALBLEND_ADDCOLOUR || blend == eMATERIALBLEND_ADDALPHA) && g_fogEnable != fogEnable) {
						g_fogEnable = fogEnable;
						g_pMGameGLInterface->setFogEnable(fogEnable);
					}
				}
				context->ClearShaderHandle();
			}
			if (stage1) {
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
			}
		}
	}
}

// Mesh function 2: does nothing.
static void NoMeshFunction(CModel * model, ModelMesh * mesh) {
}

// The texture stage operations, blend factors and frame lengths of each material blend, read by the
// drawing code of several objects.
// Address: 0x001CAEC0
const DWORD g_materialTextureOps[14] = {
	eTEXTUREOP_MODULATECOLOUR, eTEXTUREOP_MODULATECOLOUR, eTEXTUREOP_ADDCOLOUR, eTEXTUREOP_SELECTTEXTURE,
	eTEXTUREOP_MODULATE, eTEXTUREOP_ADD, eTEXTUREOP_BLENDTEXTUREALPHA,
	0, 1, 2, 3, 4, 5, 6 // the kinds of texture transform, by the material's mode
};

// Address: 0x001CAEF8
const DWORD g_materialBlendFactors[7][2] = {
	{ D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA },
	{ D3DBLEND_SRCCOLOR, D3DBLEND_ZERO },
	{ D3DBLEND_SRCCOLOR, D3DBLEND_ONE },
	{ D3DBLEND_SRCCOLOR, D3DBLEND_DESTCOLOR },
	{ D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA },
	{ D3DBLEND_SRCALPHA, D3DBLEND_ONE },
	{ D3DBLEND_SRCALPHA, D3DBLEND_DESTALPHA }
};

// Address: 0x001CAF30
const DWORD g_materialAnimPeriods[16] = { 1, 2, 4, 8, 0xf, 0x1e, 0x3c, 0x5a, 0x78, 0xb4, 0xd2, 0xf0, 0x258, 0xe10, 0x8ca0, 0x34bc0 };

// Address: 0x001FA1B0
// The mesh functions by drawing kind, called by CModel::DrawMeshes and DrawMeshesAt
void (* g_meshDrawFuncs[7])(CModel * model, ModelMesh * mesh) = {
	DrawMeshTextured,
	DrawMeshWithMaterials,
	NoMeshFunction,
	DrawMeshByMaterial,
	DrawMeshVisibleParts,
	DrawMeshWithShader,
	DrawMeshByMaterialWithShader,
};


// Address: 0x001FA1CC
BOOL g_lighting = 1;

// Address: 0x001FA1D0
BOOL g_alphaBlendEnabled = 1;

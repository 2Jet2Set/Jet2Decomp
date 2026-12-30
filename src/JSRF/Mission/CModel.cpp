// CompileFlags: /Ogityb2 /GF /GX /Gy
// Layout: stand-in (/Ob2 for this unit alone; a game project is built with one set of flags)
/* JSRF Decompilation: JSRF/Mission/CModel.cpp
Object 0x00047160-0x0004A6FF: CModel and the functions that draw its meshes. It alone is built with /Ob2
(docs/building.md), which puts ~CModel into the deleting destructor and keeps a copy of its own.
*/

#include <string.h>
#include "../Effect/CLensFlare.hpp"
#include "../Files/SaveData.hpp"
#include "../Files/MotionFile.hpp"
#include "../../MUSASHI/MMath.hpp"
#include "../Effect/LightStack.hpp"
#include "../CMusashi.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../../MUSASHI/CDrawFactory.hpp"
#include "../../MUSASHI/CMGameGL.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Event/Event.hpp"
#include "ModelMeshDraw.hpp"

// Address: 0x001F97B4
// By drawMode
void (CModel::* g_modelDrawFuncs[7])(Motion * anim, float frame) = {
	&CModel::DrawPlain,
	&CModel::DrawToon,
	&CModel::DrawByMaterial,
	&CModel::DrawWholeMesh,
	&CModel::DrawWholeMesh,
	&CModel::DrawWholeMeshByMaterial,
	&CModel::DrawVisibleParts,
};

// Address: 0x001F97D0
// By drawMode, where the meshes of another model are
void (CModel::* g_modelDrawAtFuncs[6])(CModel * other) = {
	&CModel::DrawPlainAt,
	&CModel::DrawToonAt,
	&CModel::DrawByMaterialAt,
	&CModel::DrawWholeMeshAt,
	&CModel::DrawWholeMeshAt,
	&CModel::DrawWholeMeshByMaterialAt,
};

// Constants of the shader that draws the outline of a whole model
// Address: 0x001F97E8
float g_outlineConstants[4] = { 1024.0f, 1.0f, 0.0f, 0.5f };

// Address: 0x001F97F8
// Constants of the shader that draws the whole model
float g_colourShaderConstants[4] = { 1024.0f, 1.0f, 0.0f, 0.5f };

// Address: 0x00047160
// Status: matching
// Makes a material of every texture that the nodes use and keeps their keys. The scratch pad has the texture of each
// key until the parts are copied (CopyParts). A node with textures but no parts has one.
void CModel::CollectTextures(ModelNode * nodes, UINT count) {
	UINT keyCount = 0;
	for (UINT i = 0; i < count; i++) {
		PackedMaterial * texture = nodes[i].textures;
		UINT textureCount = nodes[i].textureCount;
		if (texture != NULL && nodes[i].partCount == 0) {
			textureCount = 1;
		}
		for (UINT j = 0; j < textureCount; j++) {
			UINT k;
			for (k = 0; k < keyCount; k++) {
				if (texture == ((ModelTextureKey *)g_scratchPad)[k].texture) {
					goto found;
				}
			}
			((ModelTextureKey *)g_scratchPad)[keyCount].texture = texture;
			((ModelTextureKey *)g_scratchPad)[keyCount].key = CreateMaterial(texture);
			keyCount++;
		found:
			texture++;
		}
	}
	if (keyCount > 0) {
		this->textureKeys = new DWORD[keyCount];
		this->textureKeyCount = keyCount;
		ModelTextureKey * key = (ModelTextureKey *)g_scratchPad;
		for (UINT i = 0; i < keyCount; i++, key++) {
			this->textureKeys[i] = key->key;
		}
	}
}

// Address: 0x00047230
// Status: matching
// Copies the parts of a node into its mesh. A node without parts gets one for the whole of it.
void CModel::CopyParts(ModelNode * node, ModelMesh * mesh) {
	if (node->partCount == 0) {
		mesh->partCount = 1;
		mesh->parts = new ModelMeshPart;
		mesh->parts->texture = -1;
		if (node->textures != NULL) {
			for (UINT i = 0; i < this->textureKeyCount; i++) {
				if (node->textures == ((ModelTextureKey *)g_scratchPad)[i].texture) {
					mesh->parts->texture = ((ModelTextureKey *)g_scratchPad)[i].key;
				}
			}
		}
		mesh->parts->partTextureIndex = node->partTextureIndex;
		MeshDescription * model = node->model;
		switch (model->primitiveKind) {
		case eMESHKIND_TRIANGLES:
			mesh->parts->triangles = model->indexCount / 3;
			break;
		case eMESHKIND_STRIP:
			mesh->parts->triangles = model->indexCount - 2;
			break;
		case eMESHKIND_QUADS:
			mesh->parts->triangles = model->vertexCount >> 2;
			break;
		}
		mesh->parts->firstIndex = 0;
		mesh->parts->unused_0x08 = 0;
		mesh->parts->partSphere = NULL;
		return;
	}
	mesh->partCount = node->partCount;
	if (node->parts != NULL) {
		mesh->parts = new ModelMeshPart[node->partCount];
		memcpy(mesh->parts, node->parts, node->partCount * sizeof(ModelMeshPart));
		ModelMeshPart * part = node->parts;
		for (UINT i = 0; i < node->partCount; i++, part++) {
			mesh->parts[i].texture = -1;
			if (node->textures != NULL) {
				PackedMaterial * texture = &node->textures[part->texture];
				for (UINT j = 0; j < this->textureKeyCount; j++) {
					if (texture == ((ModelTextureKey *)g_scratchPad)[j].texture) {
						mesh->parts[i].texture = ((ModelTextureKey *)g_scratchPad)[j].key;
					}
				}
			}
			if (part->partSphere != NULL) {
				Sphere * copy = new Sphere;
				mesh->parts[i].partSphere = copy;
				*copy = *part->partSphere;
			}
		}
	} else {
		mesh->parts = NULL;
	}
}

// Address: 0x00047410
// Status: matching
// Makes the entry of a mesh and copies its parts
void CModel::CreateMeshBuffer(CMGameGL * gl, ModelNode * node, ModelMesh * mesh, DWORD flags) {
	MeshDescription * model = node->model;
	if (this->flags & eMODELFLAG_SKINNED) {
		mesh->entry = this->entryList->MakeEntryFromMesh(g_modelLayouts[this->shaderIndex], model, flags);
	} else if (this->flags & eMODELFLAG_PLAINSHADERS) {
		mesh->entry = this->entryList->MakeEntryFromMesh(D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1, model, flags);
	} else {
		mesh->entry = this->entryList->MakeEntryFromMesh(model->flags, model, flags);
	}
	mesh->outlineEntry = 0;
	this->CopyParts(node, mesh);
}

// Address: 0x00047470
// Status: matching
void CModel::CreateWithOutline(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes) {
	this->flags |= eMODELFLAG_OUTLINED;
	this->Create(gl, source, nodes);
}

// Address: 0x00047480
// Status: matching
// As CreateMeshBuffer, with a second entry for the outline in its colour
void CModel::CreateMeshAndOutline(CMGameGL * gl, ModelNode * node, ModelMesh * mesh, DWORD flags) {
	MeshDescription * model = node->model;
	if (this->flags & eMODELFLAG_SKINNED) {
		mesh->entry = this->entryList->MakeEntryFromMesh(g_modelLayouts[this->shaderIndex], model, flags);
	} else if (this->flags & eMODELFLAG_PLAINSHADERS) {
		mesh->entry = this->entryList->MakeEntryFromMesh(D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1, model, flags);
	} else {
		mesh->entry = this->entryList->MakeEntryFromMesh(model->flags, model, flags);
	}
	this->CopyParts(node, mesh);
	D3DCOLOR colour = (((((DWORD)(this->outlineAlpha * 255.0f) << 8) | (DWORD)(this->outlineRed * 255.0f)) << 8
	                    | (DWORD)(this->outlineGreen * 255.0f)) << 8) | (DWORD)(this->outlineBlue * 255.0f);
	mesh->outlineEntry = this->entryList->MakeOutlineEntry(colour, this->outlineWidth, model, flags);
}

// Address: 0x00047540
// Status: matching
void CModel::CreateSharedWithOutline(CMGameGL * gl, CBufferEntryList * device, ModelNode * nodes) {
	this->flags |= eMODELFLAG_OUTLINED;
	this->CreateShared(gl, device, nodes);
}

// Address: 0x00047550
// Status: matching
// Frees all that the model holds; the entries only if they are its own
int CModel::Free() {
	if (this->textureKeys != NULL) {
		for (UINT i = 0; i < this->textureKeyCount; i++) {
			ReleaseMaterial(this->textureKeys[i]);
		}
		delete[] this->textureKeys;
		this->textureKeys = NULL;
	}
	if (this->matrices != NULL) {
		FreeAligned16(this->matrices);
		this->matrices = NULL;
	}
	if (this->meshes != NULL) {
		this->FreeMesh(this->meshes);
		delete[] this->meshes;
		this->meshes = NULL;
	}
	if (this->wholeMesh != NULL) {
		this->FreeMesh(this->wholeMesh);
		delete this->wholeMesh;
		this->wholeMesh = NULL;
	}
	if (!(this->flags & eMODELFLAG_SHARED) && this->entryList != NULL) {
		this->entryList->Release();
		this->entryList = NULL;
	}
	return 0;
}

// Address: 0x00047600
// Status: matching
// Frees a mesh and all meshes below and beside it
void CModel::FreeMesh(ModelMesh * mesh) {
	if (mesh->entry != 0) {
		this->entryList->FreeEntry(mesh->entry);
	}
	if (mesh->outlineEntry != 0) {
		this->entryList->FreeEntry(mesh->outlineEntry);
	}
	if (mesh->parts != NULL) {
		ModelMeshPart * part = mesh->parts;
		for (UINT i = 0; i < mesh->partCount; i++) {
			if (part->partSphere != NULL) {
				delete part->partSphere;
			}
			part++;
		}
		delete mesh->parts;
	}
	if (mesh->child != NULL) {
		this->FreeMesh(mesh->child);
	}
	if (mesh->sibling != NULL) {
		this->FreeMesh(mesh->sibling);
	}
}

// Address: 0x00047690
// Status: matching
void CModel::Draw(Motion * anim, float frame) {
	if (this->entryList != NULL) {
		PushMatrix();
		(this->*g_modelDrawFuncs[this->drawMode])(anim, frame);
		PopMatrix();
	}
}

// The texture of a part, or -1 if it has none
inline int PartTexture(CModel * model, UINT index) {
	if (model->partTextures != NULL && index < model->partTextures[0]) {
		return g_textureSlots.getTexIndex(model->partTextures[index + 1]);
	}
	return -1;
}

// Address: 0x000476C0
// Status: matching
int CModel::GetPartTexture(UINT index) {
	return PartTexture(this, index);
}

// Address: 0x000476F0
// Status: matching
void CModel::DrawEntry(BufferEntry * entry) {
	this->entryList->DrawBufferEntry(entry);
}

// Address: 0x00047710
// Status: matching
void CModel::DrawEntryPrimitives(BufferEntry * entry, DWORD triangles, DWORD firstIndex) {
	this->entryList->DrawEntryRange(entry, triangles, firstIndex);
}

// Address: 0x00047730
// Status: matching
void CModel::DrawEntryQuads(BufferEntry * entry) {
	CVertexBuffer * buffer = this->entryList->GetEntryBuffer(entry, 0);
	g_pMGameGLInterface->setWorldTransform(0, (D3DMATRIX *)-1);
	buffer->SelectVertexShader();
	buffer->SetStreamSource(0);
	buffer->DrawBufferQuads();
}

// Address: 0x00047770
// Status: matching
void CModel::DrawEntryQuadList(BufferEntry * entry, DWORD count, DWORD firstIndex) {
	CVertexBuffer * buffer = this->entryList->GetEntryBuffer(entry, 0);
	g_pMGameGLInterface->setWorldTransform(0, (D3DMATRIX *)-1);
	buffer->SelectVertexShader();
	buffer->SetStreamSource(firstIndex);
	buffer->DrawQuadList(count);
}

// Address: 0x000477C0
// Status: matching
// Makes the outline wider the further away the other model is, up to 0.3
void CModel::SetOutlineWidth(CModel * other) {
	D3DMATRIX m;
	g_pMGameGLInterface->getTransform(D3DTS_PROJECTION, &m, 0);
	this->outlineWidth = m._34 * other->matrices[0]._43 * 0.0022f + 0.02f;
	if (this->outlineWidth > 0.3f) {
		this->outlineWidth = 0.3f;
	}
}

// Address: 0x00047820
// Status: matching
// Draws the model where the meshes of another one are
void CModel::DrawAt(CModel * other) {
	if (this->entryList != NULL) {
		PushMatrix();
		(this->*g_modelDrawAtFuncs[this->drawMode])(other);
		PopMatrix();
	}
}

// Address: 0x00047850
// Status: matching
// Draws the outline of the whole model
void CModel::DrawOutline() {
	CVertexShader * context = g_lpMusashi->modelOutlineShaders[this->shaderIndex];
	if (context->SelectShader() >= 0) {
		context->SetShaderConstant(0, g_outlineConstants, 1);
		context->SetShaderConstant(7, NULL, eSHADERCONSTANT_PROJECTION);
		PushMatrix();
		for (UINT i = 0; i < this->matrixCount; i++) {
			LoadMatrix(&this->matrices[i]);
			context->SetShaderConstant(i * 4 + 11, NULL, eSHADERCONSTANT_TRANSFORM);
		}
		PopMatrix();
		float values[4];
		values[0] = this->outlineDepth;
		values[1] = this->outlineWidth;
		values[2] = 0.0f;
		values[3] = 0.0f;
		context->SetShaderConstant(2, values, 1);
		context->SetShaderConstant(1, &this->outlineRed, 1);
		g_pMGameGLInterface->SetCullMode(eCULLMODE_CW);
		(this->*drawEntry)(this->wholeMesh->entry);
		g_objectCount++;
		g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
		context->ClearShaderHandle();
	}
}

// Address: 0x00047970
// Status: matching
// Without a motion every mesh gets the current matrix
void CModel::Animate(Motion * anim, float frame) {
	if (anim != 0) {
		DrawAnimated(this, this->meshes, anim, frame, eMESHDRAW_NONE);
		return;
	}
	StoreMatrix(&this->matrices[0]);
	for (UINT i = 1; i < this->matrixCount; i++) {
		this->matrices[i] = this->matrices[0];
	}
}

// Address: 0x000479D0
// Status: matching
// Draws each mesh that has an entry. function is of eMESHDRAW.
void CModel::DrawMeshes(ModelMesh * mesh, int function) {
	for (UINT i = 0; i < this->matrixCount; i++) {
		if (mesh->entry != 0) {
			g_meshDrawFuncs[function](this, mesh);
		}
		mesh++;
	}
}

// Address: 0x00047A10
// Status: matching
// Draws the outline of each mesh that has one, outlineDepth further away than the mesh
void CModel::DrawOutlines(ModelMesh * meshes, ModelMesh * wholeMesh) {
	PushMatrix();
	SET_LIGHTING(FALSE);
	SET_TEXTURE(0, -1);
	g_pMGameGLInterface->SetCullMode(eCULLMODE_CW);
	for (UINT i = 0; i < this->matrixCount; meshes++, i++) {
		if (meshes->outlineEntry != 0) {
			LoadMatrix(&this->matrices[i]);
			float t[4];
			v4Copy(t, &this->matrices[i]._41);
			t[2] += this->outlineDepth;
			SetTranslate(t);
			this->entryList->DrawBufferEntry(meshes->outlineEntry);
			g_objectCount++;
		}
	}
	g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
	PopMatrix();
}

// Address: 0x00047B10
// Status: matching
// Draws the outline of the whole model, as wide as SetOutlineWidth makes it
void CModel::DrawOutlineScaled(CModel * other, CVertexShader * context) {
	this->SetOutlineWidth(other);
	if (context->SelectShader() >= 0) {
		float values[4];
		values[0] = this->outlineDepth;
		values[1] = this->outlineWidth;
		values[2] = 0.0f;
		values[3] = 0.0f;
		SET_TEXTURE(0, -1);
		context->SetShaderConstant(2, values, 1);
		context->SetShaderConstant(1, &this->outlineRed, 1);
		g_pMGameGLInterface->SetCullMode(eCULLMODE_CW);
		this->entryList->DrawBufferEntry(this->wholeMesh->entry);
		g_objectCount++;
		g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
		context->ClearShaderHandle();
	}
}

// Address: 0x00047BE0
// Status: matching
// As DrawMeshes, with each mesh at its matrix
void CModel::DrawMeshesAt(D3DMATRIX * matrices, int function) {
	ModelMesh * mesh = this->meshes;
	for (UINT i = 0; i < this->matrixCount; i++, matrices++, mesh++) {
		if (mesh->entry != 0) {
			LoadMatrix(matrices);
			g_meshDrawFuncs[function](this, mesh);
		}
	}
}

// Address: 0x00047C30
// Status: matching
// As DrawOutlines, at the matrices given
void CModel::DrawOutlinesAt(D3DMATRIX * matrices) {
	ModelMesh * meshes = this->meshes;
	PushMatrix();
	SET_LIGHTING(FALSE);
	SET_TEXTURE(0, -1);
	SET_TEXTURE(1, -1);
	g_pMGameGLInterface->SetCullMode(eCULLMODE_CW);
	for (UINT i = 0; i < this->matrixCount; meshes++, i++) {
		if (meshes->outlineEntry != 0) {
			LoadMatrix(&matrices[i]);
			float t[4];
			v4Copy(t, &matrices[i]._41);
			t[2] += this->outlineDepth;
			SetTranslate(t);
			(this->*drawEntry)(meshes->outlineEntry);
			g_objectCount++;
		}
	}
	g_pMGameGLInterface->SetCullMode(eCULLMODE_CCW);
	PopMatrix();
}

// Address: 0x00047D40
// Status: matching
// Builds the meshes of a node and of all nodes below and beside it, and numbers them. cursor is left at the last one.
void CModel::BuildTree(ModelNode * node, ModelMesh * * cursor, int * index) {
	ModelMesh * mesh = *cursor;
	(*cursor)->placement = node->placement;
	(*cursor)->sphere = node->sphere;
	(*cursor)->matrix = *index;
	(*index)++;
	if (node->child != NULL) {
		mesh++;
		(*cursor)->child = mesh;
		this->BuildTree(node->child, &mesh, index);
	} else {
		(*cursor)->child = NULL;
	}
	if (node->sibling != NULL) {
		mesh++;
		(*cursor)->sibling = mesh;
		this->BuildTree(node->sibling, &mesh, index);
	} else {
		(*cursor)->sibling = NULL;
	}
	*cursor = mesh;
}

// Takes drawKind, and whether the model can be lit, from the vertices of the last node's model
inline void ReadLastModelKind(CModel * model, ModelNode * nodes, UINT count) {
	MeshDescription * mesh = nodes[count - 1].model;
	if (mesh != NULL) {
		if (mesh->flags & eVERTEXFORMAT_LASTBETAPBYTE4) {
			if (mesh->flags & D3DFVF_XYZB2) {
				model->drawKind = 1;
			} else {
				model->drawKind = 2;
			}
		} else {
			model->drawKind = (mesh->flags == (D3DFVF_XYZ | D3DFVF_NORMAL)) ? 3 : 0;
		}
		if (!(mesh->flags & D3DFVF_NORMAL)) {
			model->flags &= ~eMODELFLAG_LIT;
		}
	}
}

// Address: 0x00047E10
// Status: matching
void CModel::ReadDrawKind(ModelNode * nodes, UINT count) {
	ReadLastModelKind(this, nodes, count);
}

// Address: 0x00047E60
// Status: matching
// Takes the last node out of the first row of siblings that the tree has
void CModel::UnlinkLastSibling(ModelNode * node) {
	for (; node != NULL; node = node->child) {
		if (node->sibling != NULL) {
			for (; node != NULL; node = node->sibling) {
				if (node->sibling->sibling == NULL) {
					node->sibling = NULL;
					return;
				}
			}
			return;
		}
	}
}

// Address: 0x00047EA0
// Status: matching
// Counts the nodes of a tree and those with a model.
void CModel::CountNodes(ModelNode * node, UINT * nodeCount, UINT * modelCount) {
	do {
		(*nodeCount)++;
		if (node->model != NULL) {
			(*modelCount)++;
		}
		if (node->child != NULL) {
			this->CountNodes(node->child, nodeCount, modelCount);
		}
		node = node->sibling;
	} while (node != NULL);
}

// Address: 0x00047EE0
// Status: matching
// Whether the whole model, or else the first mesh, is in view
BOOL CModel::IsVisible() {
	ModelMesh * mesh = this->wholeMesh;
	if (mesh == NULL) {
		mesh = this->meshes;
	}
	Sphere sphere;
	sphere.centre.x = mesh->sphere.centre.x;
	sphere.centre.y = mesh->sphere.centre.y;
	sphere.centre.z = mesh->sphere.centre.z;
	sphere.radius = mesh->sphere.radius;
	TranslateCoord(&mesh->placement.position);
	TransformVertex(&sphere.centre, &sphere.centre);
	return g_pMGameGLInterface->SphereVisibility(&sphere);
}

// Address: 0x00047F40
// Status: matching
// Gives the materials of all parts a colour
void CModel::SetPartColour(D3DCOLOR colour) {
	if (this->wholeMesh != NULL) {
		for (UINT i = 0; i < this->wholeMesh->partCount; i++) {
			g_pMGameGLInterface->SetMaterialPart(this->wholeMesh->parts[i].texture, eMATERIALPART_DIFFUSE, colour);
		}
		return;
	}
	for (UINT i = 0; i < this->matrixCount; i++) {
		for (UINT j = 0; j < this->meshes[i].partCount; j++) {
			g_pMGameGLInterface->SetMaterialPart(this->meshes[i].parts[j].texture, eMATERIALPART_DIFFUSE, colour);
		}
	}
}

// Address: 0x00048000
// Status: matching
// Sets the constants that the toon shader needs for this model
void CModel::SetShaderConstants() {
	float values[4];
	values[0] = 1024.0f;
	values[1] = 1.0f;
	values[2] = 0.0f;
	values[3] = 0.5f;
	CVertexShader * context = g_lpMusashi->modelShaders[this->shaderIndex][eMODELSHADER_TOON];
	context->SetShaderConstant(0, values, 1);
	context->SetShaderConstant(6, NULL, eSHADERCONSTANT_LIGHTDIRECTION);
	context->SetShaderConstant(7, NULL, eSHADERCONSTANT_PROJECTION);
	PushMatrix();
	for (UINT i = 0; i < this->matrixCount; i++) {
		LoadMatrix(&this->matrices[i]);
		context->SetShaderConstant(i * 4 + 11, NULL, eSHADERCONSTANT_TRANSFORM);
	}
	PopMatrix();
}

// Address: 0x000480C0
// Status: matching
// Loads the matrix of a mesh and moves to its origin.
void CModel::LoadMeshMatrix(UINT index) {
	if (!(this->flags & eMODELFLAG_WHOLEONLY) && index < this->matrixCount) {
		LoadMatrix(&this->matrices[index]);
		TranslateCoord(&this->meshes[index].placement.position);
	}
}

// Address: 0x00048100
// Status: matching
CModel::CModel() {
	this->drawMode = eMODELDRAW_PLAIN;
	this->shaderIndex = 0;
	this->entryList = NULL;
	this->meshes = NULL;
	this->wholeMesh = NULL;
	this->matrices = NULL;
	this->flags = eMODELFLAG_LIT | eMODELFLAG_CULLED;
	this->outlineRed = 0.08f;
	this->outlineGreen = 0;
	this->outlineBlue = 0;
	this->outlineAlpha = 1.0f;
	this->outlineWidth = 0.08f;
	this->outlineDepth = 0.0f;
	this->stage1Transform.w = 0.5f;
	this->stage1Transform.z = 0.5f;
	this->stage1Transform.y = 0.5f;
	this->stage1Transform.x = 0.5f;
	this->stage1Key = 0;
	this->stage1Operation = 1;
	this->alphaOverride = -1.0f;
	this->stage1VOffset = 0;
	this->partTextures = NULL;
	this->drawEntry = &CModel::DrawEntry;
	this->drawEntryRange = &CModel::DrawEntryPrimitives;
	this->textureKeys = NULL;
	this->textureKeyCount = 0;
}

// Address: 0x00048180
// Status: matching
CModel::~CModel() {
	this->Free();
}

// Address: 0x00048190
// Status: matching
// Makes the meshes of the nodes, with a list of entries of its own. With drawKind 1 or 2 the last node is the whole
// model, wholeMesh; with 1 it has an entry of its own and is all that is drawn.
void CModel::Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes) {
	UINT nodeCount = 0;
	UINT modelCount = 0;
	this->CountNodes(nodes, &nodeCount, &modelCount);
	this->CollectTextures(nodes, nodeCount);
	ReadLastModelKind(this, nodes, nodeCount);
	if (this->drawKind == 1 || this->drawKind == 2) {
		source->CreateEntryList(modelCount, 0, &this->entryList);
		this->wholeMesh = new ModelMesh;
		this->UnlinkLastSibling(nodes);
		nodeCount--;
		int index = 0;
		this->BuildTree(&nodes[nodeCount], &this->wholeMesh, &index);
		if (this->drawKind == 1) {
			this->flags |= eMODELFLAG_SKINNED;
			this->CreateMeshBuffer(gl, &nodes[nodeCount], this->wholeMesh, eBUFFERFLAG_UNUSED_0x100);
			this->drawMode = eMODELDRAW_WHOLETOON;
		}
	} else {
		if (this->flags & eMODELFLAG_OUTLINED) {
			modelCount *= 2;
		}
		source->CreateEntryList(modelCount, 0, &this->entryList);
	}
	this->matrixCount = nodeCount;
	if (nodeCount > 0 && !(this->flags & eMODELFLAG_WHOLEONLY)) {
		this->meshes = new ModelMesh[nodeCount];
		this->matrices = (D3DMATRIX *)AllocAligned16(nodeCount * sizeof(D3DMATRIX));
		ModelMesh * cursor = this->meshes;
		int index = 0;
		this->BuildTree(nodes, &cursor, &index);
		ModelMesh * mesh = this->meshes;
		for (UINT i = 0; i < nodeCount; i++) {
			if (this->drawMode == eMODELDRAW_WHOLETOON || nodes->model == NULL) {
				mesh->entry = 0;
				mesh->outlineEntry = 0;
				mesh->partCount = 0;
				mesh->parts = NULL;
			} else if (!(this->flags & eMODELFLAG_OUTLINED)) {
				this->CreateMeshBuffer(gl, nodes, mesh, 0);
			} else {
				this->CreateMeshAndOutline(gl, nodes, mesh, 0);
			}
			nodes++;
			mesh++;
		}
	}
	if (this->flags & eMODELFLAG_QUADS) {
		this->drawEntry = &CModel::DrawEntryQuads;
		this->drawEntryRange = &CModel::DrawEntryQuadList;
	}
}

// Address: 0x00048390
// Status: matching
// As Create, but the entries go into a list that belongs to somebody else
void CModel::CreateShared(CMGameGL * gl, CBufferEntryList * device, ModelNode * nodes) {
	UINT nodeCount = 0;
	UINT modelCount = 0;
	this->CountNodes(nodes, &nodeCount, &modelCount);
	this->CollectTextures(nodes, nodeCount);
	this->entryList = device;
	this->flags |= eMODELFLAG_SHARED;
	ReadLastModelKind(this, nodes, nodeCount);
	if (this->drawKind == 1 || this->drawKind == 2) {
		this->wholeMesh = new ModelMesh;
		this->UnlinkLastSibling(nodes);
		nodeCount--;
		int index = 0;
		this->BuildTree(&nodes[nodeCount], &this->wholeMesh, &index);
		if (this->drawKind == 1) {
			this->flags |= eMODELFLAG_SKINNED;
			this->CreateMeshBuffer(gl, &nodes[nodeCount], this->wholeMesh, eBUFFERFLAG_UNUSED_0x100);
			this->drawMode = eMODELDRAW_WHOLETOON;
		}
	}
	this->matrixCount = nodeCount;
	if (nodeCount > 0 && !(this->flags & eMODELFLAG_WHOLEONLY)) {
		this->meshes = new ModelMesh[nodeCount];
		this->matrices = (D3DMATRIX *)AllocAligned16(nodeCount * sizeof(D3DMATRIX));
		ModelMesh * cursor = this->meshes;
		int index = 0;
		this->BuildTree(nodes, &cursor, &index);
		ModelMesh * mesh = this->meshes;
		for (UINT i = 0; i < nodeCount; i++) {
			if (this->drawMode == eMODELDRAW_WHOLETOON || nodes->model == NULL) {
				mesh->entry = 0;
				mesh->outlineEntry = 0;
				mesh->partCount = 0;
				mesh->parts = NULL;
			} else if (!(this->flags & eMODELFLAG_OUTLINED)) {
				this->CreateMeshBuffer(gl, nodes, mesh, 0);
			} else {
				this->CreateMeshAndOutline(gl, nodes, mesh, 0);
			}
			nodes++;
			mesh++;
		}
	}
	if (this->flags & eMODELFLAG_QUADS) {
		this->drawEntry = &CModel::DrawEntryQuads;
		this->drawEntryRange = &CModel::DrawEntryQuadList;
	}
}

// Address: 0x00048570
// Status: matching
// Lit by the device if eMODELFLAG_LIT is set; otherwise unlit, by a shader with eMODELFLAG_PLAINSHADERS
void CModel::DrawPlain(Motion * anim, float frame) {
	SET_LIGHTING(this->flags & eMODELFLAG_LIT);
	if (!(this->flags & eMODELFLAG_LIT) && (this->flags & eMODELFLAG_PLAINSHADERS)) {
		CVertexShader * context = g_lpMusashi->plainShaders[eMODELSHADER_PLAIN];
		if (context->SelectShader() >= 0) {
			context->SetShaderConstant(7, NULL, eSHADERCONSTANT_PROJECTION);
			if (anim == 0) {
				this->DrawMeshes(this->meshes, eMESHDRAW_WITHSHADER);
				this->Animate(0, 0);
			} else {
				DrawAnimated(this, this->meshes, anim, frame, eMESHDRAW_WITHSHADER);
			}
			context->ClearShaderHandle();
		}
	} else if (anim == 0) {
		this->DrawMeshes(this->meshes, eMESHDRAW_WITHMATERIALS);
		StoreMatrix(&this->matrices[0]);
		for (UINT i = 1; i < this->matrixCount; i++) {
			this->matrices[i] = this->matrices[0];
		}
	} else {
		DrawAnimated(this, this->meshes, anim, frame, eMESHDRAW_WITHMATERIALS);
	}
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlines(this->meshes, this->wholeMesh);
	}
}

// Address: 0x00048690
// Status: matching
// Unlit, with the second texture laid on by the light: by the device, or by a shader with eMODELFLAG_PLAINSHADERS
void CModel::DrawToon(Motion * anim, float frame) {
	SET_LIGHTING(FALSE);
	SET_TEXTURE_OP(1, this->stage1Operation);
	SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
	g_pMGameGLInterface->SetAddressMode(1, FALSE);
	float transform[4];
	v4Copy(transform, &this->stage1Transform);
	transform[3] += this->stage1VOffset;
	if (!(this->flags & eMODELFLAG_PLAINSHADERS)) {
		if (this->entryList->SetTextureTransformKind(1, eTEXTURETRANSFORM_LIGHT) >= 0) {
			this->entryList->SetTextureTransform(1, transform);
			if (anim == 0) {
				this->DrawMeshes(this->meshes, eMESHDRAW_TEXTURED);
				this->Animate(0, 0);
			} else {
				DrawAnimated(this, this->meshes, anim, frame, eMESHDRAW_TEXTURED);
			}
			this->entryList->ResetTextureTransform(1);
			g_pMGameGLInterface->setTexCoordIndex(1, 1);
		}
	} else {
		CVertexShader * context = g_lpMusashi->plainShaders[eMODELSHADER_TOON];
		if (context->SelectShader() >= 0) {
			context->SetShaderConstant(2, transform, 1);
			context->SetShaderConstant(6, NULL, eSHADERCONSTANT_LIGHTDIRECTION);
			context->SetShaderConstant(7, NULL, eSHADERCONSTANT_PROJECTION);
			if (anim == 0) {
				this->DrawMeshes(this->meshes, eMESHDRAW_WITHSHADER);
				this->Animate(0, 0);
			} else {
				DrawAnimated(this, this->meshes, anim, frame, eMESHDRAW_WITHSHADER);
			}
			context->ClearShaderHandle();
		}
	}
	g_pMGameGLInterface->SetAddressMode(1, TRUE);
	SET_TEXTURE(1, -1);
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlines(this->meshes, this->wholeMesh);
	}
}

// Address: 0x000488B0
// Status: matching
// Unlit, each part as its material says
void CModel::DrawByMaterial(Motion * anim, float frame) {
	SET_LIGHTING(FALSE);
	if (!(this->flags & eMODELFLAG_PLAINSHADERS)) {
		if (anim == 0) {
			this->DrawMeshes(this->meshes, eMESHDRAW_BYMATERIAL);
			StoreMatrix(&this->matrices[0]);
			for (UINT i = 1; i < this->matrixCount; i++) {
				this->matrices[i] = this->matrices[0];
			}
		} else {
			DrawAnimated(this, this->meshes, anim, frame, eMESHDRAW_BYMATERIAL);
		}
	} else if (anim == 0) {
		this->DrawMeshes(this->meshes, eMESHDRAW_BYMATERIALWITHSHADER);
		StoreMatrix(&this->matrices[0]);
		for (UINT i = 1; i < this->matrixCount; i++) {
			this->matrices[i] = this->matrices[0];
		}
	} else {
		DrawAnimated(this, this->meshes, anim, frame, eMESHDRAW_BYMATERIALWITHSHADER);
	}
	g_pMGameGLInterface->setTexCoordIndex(1, 1);
	SET_TEXTURE(1, -1);
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlines(this->meshes, this->wholeMesh);
	}
}

// Address: 0x000489E0
// Status: matching
// Draws the whole model by a shader, each part in its material's colour and with its texture
void CModel::DrawWholeMesh(Motion * anim, float frame) {
	SET_LIGHTING(FALSE);
	this->Animate(anim, frame);
	LoadMatrix(&this->matrices[0]);
	if (IsMeshVisible(this->flags, this->wholeMesh)) {
		CVertexShader ** contexts = g_lpMusashi->modelShaders[this->shaderIndex];
		CVertexShader * context;
		if (this->drawMode == eMODELDRAW_WHOLETOON) {
			context = contexts[eMODELSHADER_TOON];
			g_pMGameGLInterface->SetAddressMode(1, FALSE);
			SET_TEXTURE_OP(1, this->stage1Operation);
			SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
		} else if (this->flags & eMODELFLAG_LIT) {
			context = contexts[eMODELSHADER_LIT];
		} else {
			context = contexts[eMODELSHADER_PLAIN];
		}
		if (context->SelectShader() >= 0) {
			float transform[4];
			v4Copy(transform, &this->stage1Transform);
			transform[3] += this->stage1VOffset;
			context->SetShaderConstant(0, g_colourShaderConstants, 1);
			context->SetShaderConstant(2, transform, 1);
			context->SetShaderConstant(6, NULL, eSHADERCONSTANT_LIGHTDIRECTION);
			context->SetShaderConstant(7, NULL, eSHADERCONSTANT_PROJECTION);
			PushMatrix();
			for (UINT i = 0; i < this->matrixCount; i++) {
				LoadMatrix(&this->matrices[i]);
				context->SetShaderConstant(i * 4 + 11, NULL, eSHADERCONSTANT_TRANSFORM);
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
				context->SetShaderConstant(1, diffuse, 1);
				SET_TEXTURE(0, PartTexture(this, part->partTextureIndex));
				(this->*drawEntryRange)(this->wholeMesh->entry, part->triangles, part->firstIndex);
				g_objectCount++;
				part++;
			}
			context->ClearShaderHandle();
		}
		if (this->drawMode == eMODELDRAW_WHOLETOON) {
			g_pMGameGLInterface->SetAddressMode(1, TRUE);
			SET_TEXTURE(1, -1);
		}
		if (this->flags & eMODELFLAG_OUTLINED) {
			this->DrawOutlineScaled(this, g_lpMusashi->modelOutlineShaders[this->shaderIndex]);
		}
	}
}

// Address: 0x00048DB0
// Status: matching
// As DrawWholeMesh, but the material of each part says how it is drawn. Of its second word, bits 16 to 19 are the
// shader (eMODELSHADER), bits 20 to 23 the row of the blend factors or of the texture operations, and the lower ones
// the scales and offsets of the second texture. A first texture that moves goes along u with 7 and along v with 15.
void CModel::DrawWholeMeshByMaterial(Motion * anim, float frame) {
	UINT i;
	BOOL fogEnable = g_fogEnable;
	SET_LIGHTING(FALSE);
	this->Animate(anim, frame);
	LoadMatrix(&this->matrices[0]);
	if (IsMeshVisible(this->flags, this->wholeMesh)) {
		BOOL constantsSet = FALSE;
		ModelMeshPart * part = this->wholeMesh->parts;
		CVertexShader ** contexts = g_lpMusashi->modelShaders[this->shaderIndex];
		for (i = 0; i < this->wholeMesh->partCount; i++, part++) {
			DWORD material[5];
			g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_PACKED, material);
			BOOL stage1 = FALSE;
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
			SET_TEXTURE(0, PartTexture(this, part->partTextureIndex));
			CVertexShader * context;
			material[1] &= 0xFFFFFF;
			if (material[1] == 0xFFFFFF || material[1] == 0xFF0000) {
				SET_TEXTURE(1, -1);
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
					SET_TEXTURE(1, -1);
					break;
				}
				case eMODELSHADER_TOON:
					uv[3] += this->stage1VOffset;
					g_pMGameGLInterface->SetAddressMode(1, FALSE);
					stage1 = TRUE;
				case eMODELSHADER_NORMAL:
				case eMODELSHADER_POSITIONXY:
				case eMODELSHADER_POSITIONXZ:
					mode &= 7;
					SET_TEXTURE_OP(1, g_materialTextureOps[blend]);
					SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
					context = contexts[mode];
					break;
				case eMODELSHADER_HIGHLIGHT:
					mode = eMODELSHADER_HIGHLIGHT;
					SET_TEXTURE_OP(1, g_materialTextureOps[blend]);
					SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
					context = contexts[eMODELSHADER_HIGHLIGHT];
					context->SetShaderConstant(3, NULL, eSHADERCONSTANT_HALFVECTOR);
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
					g_pMGameGLInterface->SetAddressMode(1, FALSE);
					stage1 = TRUE;
					SET_TEXTURE_OP(1, g_materialTextureOps[blend]);
					SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
					mode = eMODELSHADER_LIGHTAXES;
					break;
				}
				case eMODELSHADER_PLAIN:
					mode = eMODELSHADER_PLAIN;
					SET_TEXTURE(1, -1);
					if (blend > 0) {
						g_pMGameGLInterface->SetBlendFunc(g_materialBlendFactors[blend][0], g_materialBlendFactors[blend][1]);
						if (blend == eMATERIALBLEND_ADDCOLOUR || blend == eMATERIALBLEND_ADDALPHA) {
							SET_FOG(FALSE);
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
					context->SetShaderConstant(6, NULL, eSHADERCONSTANT_LIGHTDIRECTION);
					context->SetShaderConstant(7, NULL, eSHADERCONSTANT_PROJECTION);
					PushMatrix();
					for (UINT j = 0; j < this->matrixCount; j++) {
						LoadMatrix(&this->matrices[j]);
						context->SetShaderConstant(j * 4 + 11, NULL, eSHADERCONSTANT_TRANSFORM);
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
					if (blend == eMATERIALBLEND_ADDCOLOUR || blend == eMATERIALBLEND_ADDALPHA) {
						SET_FOG(fogEnable);
					}
				}
				context->ClearShaderHandle();
			}
			if (stage1) {
				g_pMGameGLInterface->SetAddressMode(1, TRUE);
			}
		}
		SET_TEXTURE(1, -1);
		if (this->flags & eMODELFLAG_OUTLINED) {
			this->DrawOutlineScaled(this, g_lpMusashi->modelOutlineShaders[this->shaderIndex]);
		}
	}
}

// Address: 0x000496E0
// Status: matching
// Unlit, with the second texture multiplied in, and only the parts in view
void CModel::DrawVisibleParts(Motion * anim, float frame) {
	SET_LIGHTING(FALSE);
	SET_TEXTURE_OP(1, eTEXTUREOP_MODULATE);
	SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
	g_pMGameGLInterface->SetAddressMode(1, FALSE);
	this->DrawMeshes(this->meshes, eMESHDRAW_VISIBLEPARTS);
	g_pMGameGLInterface->SetAddressMode(1, TRUE);
	SET_TEXTURE(1, -1);
}

// Address: 0x000497E0
// Status: matching
// As DrawPlain, but lit whatever the flags say
void CModel::DrawPlainAt(CModel * other) {
	SET_LIGHTING(TRUE);
	if (!(this->flags & eMODELFLAG_PLAINSHADERS)) {
		this->DrawMeshesAt(other->matrices, eMESHDRAW_WITHMATERIALS);
	} else {
		CVertexShader * context = g_lpMusashi->plainShaders[eMODELSHADER_PLAIN];
		if (context->SelectShader() >= 0) {
			context->SetShaderConstant(5, NULL, eSHADERCONSTANT_PROJECTION);
			this->DrawMeshesAt(other->matrices, eMESHDRAW_WITHSHADER);
			StoreMatrix(&this->matrices[0]);
			for (UINT i = 1; i < this->matrixCount; i++) {
				this->matrices[i] = this->matrices[0];
			}
			context->ClearShaderHandle();
		}
	}
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlinesAt(other->matrices);
	}
}

// Address: 0x000498B0
// Status: matching
void CModel::DrawToonAt(CModel * other) {
	SET_LIGHTING(FALSE);
	SET_TEXTURE_OP(1, this->stage1Operation);
	SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
	g_pMGameGLInterface->SetAddressMode(1, FALSE);
	float transform[4];
	v4Copy(transform, &this->stage1Transform);
	transform[3] += this->stage1VOffset;
	if (!(this->flags & eMODELFLAG_PLAINSHADERS)) {
		if (this->entryList->SetTextureTransformKind(1, eTEXTURETRANSFORM_LIGHT) >= 0) {
			this->entryList->SetTextureTransform(1, transform);
			this->DrawMeshesAt(other->matrices, eMESHDRAW_TEXTURED);
			this->entryList->ResetTextureTransform(1);
			g_pMGameGLInterface->setTexCoordIndex(1, 1);
		}
	} else {
		CVertexShader * context = g_lpMusashi->plainShaders[eMODELSHADER_NORMAL];
		if (context->SelectShader() >= 0) {
			context->SetShaderConstant(5, NULL, eSHADERCONSTANT_PROJECTION);
			context->SetShaderConstant(9, transform, 1);
			context->SetShaderConstant(10, NULL, eSHADERCONSTANT_LIGHTDIRECTION);
			this->DrawMeshesAt(other->matrices, eMESHDRAW_WITHSHADER);
			context->ClearShaderHandle();
		}
	}
	g_pMGameGLInterface->SetAddressMode(1, TRUE);
	SET_TEXTURE(1, -1);
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlinesAt(other->matrices);
	}
}

// Address: 0x00049A80
// Status: matching
// As DrawByMaterial, but never by a shader
void CModel::DrawByMaterialAt(CModel * other) {
	SET_LIGHTING(FALSE);
	this->DrawMeshesAt(other->matrices, eMESHDRAW_BYMATERIAL);
	if (this->flags & eMODELFLAG_OUTLINED) {
		this->DrawOutlinesAt(other->matrices);
	}
	g_pMGameGLInterface->setTexCoordIndex(0, 0);
	g_pMGameGLInterface->setTexCoordIndex(1, 1);
	SET_TEXTURE(1, -1);
}

// Address: 0x00049B20
// Status: matching
// As DrawWholeMesh; the shader keeps the matrices that it has
void CModel::DrawWholeMeshAt(CModel * other) {
	SET_LIGHTING(FALSE);
	LoadMatrix(&other->matrices[0]);
	if (IsMeshVisible(this->flags, this->wholeMesh)) {
		CVertexShader ** contexts = g_lpMusashi->modelShaders[this->shaderIndex];
		CVertexShader * context;
		if (this->drawMode == eMODELDRAW_WHOLETOON) {
			context = contexts[eMODELSHADER_TOON];
			g_pMGameGLInterface->SetAddressMode(1, FALSE);
			SET_TEXTURE_OP(1, this->stage1Operation);
			SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
		} else if (this->flags & eMODELFLAG_LIT) {
			context = contexts[eMODELSHADER_LIT];
		} else {
			context = contexts[eMODELSHADER_PLAIN];
		}
		if (context->SelectShader() >= 0) {
			ModelMeshPart * part = this->wholeMesh->parts;
			float transform[4];
			v4Copy(transform, &this->stage1Transform);
			transform[3] += this->stage1VOffset;
			context->SetShaderConstant(2, transform, 1);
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
				context->SetShaderConstant(1, diffuse, 1);
				SET_TEXTURE(0, PartTexture(this, part->partTextureIndex));
				(this->*drawEntryRange)(this->wholeMesh->entry, part->triangles, part->firstIndex);
				g_objectCount++;
				part++;
			}
			context->ClearShaderHandle();
		}
		if (this->drawMode == eMODELDRAW_WHOLETOON) {
			g_pMGameGLInterface->SetAddressMode(1, TRUE);
			SET_TEXTURE(1, -1);
		}
		if (this->flags & eMODELFLAG_OUTLINED) {
			this->DrawOutlineScaled(other, g_lpMusashi->modelOutlineShaders[this->shaderIndex]);
		}
	}
}

// Address: 0x00049E80
// Status: matching
// As DrawWholeMeshByMaterial; the shaders keep the matrices that they have
void CModel::DrawWholeMeshByMaterialAt(CModel * other) {
	UINT i;
	BOOL fogEnable = g_fogEnable;
	SET_LIGHTING(FALSE);
	LoadMatrix(&other->matrices[0]);
	if (IsMeshVisible(this->flags, this->wholeMesh)) {
		ModelMeshPart * part = this->wholeMesh->parts;
		CVertexShader ** contexts = g_lpMusashi->modelShaders[this->shaderIndex];
		for (i = 0; i < this->wholeMesh->partCount; i++, part++) {
			DWORD material[5];
			g_pMGameGLInterface->GetMaterialPart(part->texture, eMATERIALPART_PACKED, material);
			BOOL stage1 = FALSE;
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
			SET_TEXTURE(0, PartTexture(this, part->partTextureIndex));
			CVertexShader * context;
			material[1] &= 0xFFFFFF;
			if (material[1] == 0xFFFFFF || material[1] == 0xFF0000) {
				SET_TEXTURE(1, -1);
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
					SET_TEXTURE(1, -1);
					break;
				}
				case eMODELSHADER_TOON:
					uv[3] += this->stage1VOffset;
					g_pMGameGLInterface->SetAddressMode(1, FALSE);
					stage1 = TRUE;
				case eMODELSHADER_NORMAL:
				case eMODELSHADER_POSITIONXY:
				case eMODELSHADER_POSITIONXZ:
					mode &= 7;
					SET_TEXTURE_OP(1, g_materialTextureOps[blend]);
					SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
					context = contexts[mode];
					break;
				case eMODELSHADER_HIGHLIGHT:
					mode = eMODELSHADER_HIGHLIGHT;
					SET_TEXTURE_OP(1, g_materialTextureOps[blend]);
					SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
					context = contexts[eMODELSHADER_HIGHLIGHT];
					context->SetShaderConstant(3, NULL, eSHADERCONSTANT_HALFVECTOR);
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
					g_pMGameGLInterface->SetAddressMode(1, FALSE);
					stage1 = TRUE;
					SET_TEXTURE_OP(1, g_materialTextureOps[blend]);
					SET_TEXTURE(1, g_textureSlots.getTexIndex(this->stage1Key));
					mode = eMODELSHADER_LIGHTAXES;
					break;
				}
				case eMODELSHADER_PLAIN:
					mode = eMODELSHADER_PLAIN;
					SET_TEXTURE(1, -1);
					if (blend > 0) {
						g_pMGameGLInterface->SetBlendFunc(g_materialBlendFactors[blend][0], g_materialBlendFactors[blend][1]);
						if (blend == eMATERIALBLEND_ADDCOLOUR || blend == eMATERIALBLEND_ADDALPHA) {
							SET_FOG(FALSE);
						}
					}
					context = contexts[eMODELSHADER_PLAIN];
					break;
				}
			}
			if (context->SelectShader() >= 0) {
				context->SetShaderConstant(1, diffuse, 1);
				context->SetShaderConstant(2, uv, 2);
				this->entryList->DrawEntryRange(this->wholeMesh->entry, part->triangles, part->firstIndex);
				g_objectCount++;
				if (mode == eMODELSHADER_PLAIN && blend > 0) {
					g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
					if (blend == eMATERIALBLEND_ADDCOLOUR || blend == eMATERIALBLEND_ADDALPHA) {
						SET_FOG(fogEnable);
					}
				}
				context->ClearShaderHandle();
			}
			if (stage1) {
				g_pMGameGLInterface->SetAddressMode(1, TRUE);
			}
		}
		SET_TEXTURE(1, -1);
		if (this->flags & eMODELFLAG_OUTLINED) {
			this->DrawOutlineScaled(other, g_lpMusashi->modelOutlineShaders[this->shaderIndex]);
		}
	}
}

// Address: 0x0004A6C0
// Status: matching
// CModel::`scalar deleting destructor', with ~CModel in it (/Ob2)


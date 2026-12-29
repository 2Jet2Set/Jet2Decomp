/* JSRF Decompilation: JSRF/Mission/CLayeredModel.cpp
CLayeredModel, 0x000425D0-0x000427C0.
*/

#include "CPaintModel.hpp"
#include "../Files/MotionFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"

BOOL IsMeshVisible(DWORD flags, ModelMesh * mesh);

// Address: 0x000425D0
// Status: matching
// Slot 1: as CPaintModel's, with the buffer of kind 1 made in place
// (CreateMesh without the pass and weight).
void CLayeredModel::Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes) {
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
			ModelMesh * mesh = this->wholeMesh;
			ModelNode * node = &nodes[nodeCount];
			MeshDescription * model = node->model;
			mesh->entry = this->entryList->MakeEntryFromMesh(g_layeredLayouts[this->shaderIndex], model, 0x100);
			mesh->outlineEntry = 0;
			this->CopyParts(node, mesh);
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
}

// Address: 0x00042750
// Status: matching
// Slot 5.
void CLayeredModel::Draw(Motion * anim, float frame) {
	if (this->entryList != NULL) {
		PushMatrix();
		this->Animate(anim, frame);
		LoadMatrix(this->matrices[0].m);
		if (IsMeshVisible(this->flags, this->wholeMesh)) {
			if (this->drawMode == eMODELDRAW_WHOLEBYMATERIAL) {
				this->DrawPartsByMaterial(this->matrices, this);
			} else {
				this->DrawParts(this->matrices, this);
			}
		}
		PopMatrix();
	}
}

// Address: 0x000427C0
// Status: matching
// Slot 6: at the matrices of another CModel.
void CLayeredModel::DrawAt(CModel * other) {
	if (this->entryList != NULL) {
		PushMatrix();
		LoadMatrix(other->matrices[0].m);
		if (IsMeshVisible(this->flags, this->wholeMesh)) {
			if (this->drawMode == eMODELDRAW_WHOLEBYMATERIAL) {
				this->DrawPartsByMaterial(other->matrices, other);
			} else {
				this->DrawParts(other->matrices, other);
			}
		}
		PopMatrix();
	}
}

extern DWORD g_layeredLayouts[4];

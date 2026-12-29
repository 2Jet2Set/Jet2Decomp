/* JSRF Decompilation: JSRF/Mission/CLayeredProgress.cpp
CLayeredProgress, 0x000425D0-0x000427C0.
*/

#include "CPaintProgress.hpp"
#include "../../MUSASHI/MMatrix.hpp"

BOOL IsMeshVisible(DWORD flags, ProgressMesh * mesh);
void * __stdcall AllocAligned16(UINT size);

// Address: 0x000425D0
// Status: matching
// Slot 1: as CPaintProgress's, with the buffer of kind 1 made in place
// (CreateMesh without the pass and weight).
void CLayeredProgress::Create(CMGameGL * gl, CDrawFactory * source, ProgressNode * nodes) {
	UINT nodeCount = 0;
	UINT modelCount = 0;
	this->CountNodes(nodes, &nodeCount, &modelCount);
	this->CollectTextures(nodes, nodeCount);
	source->CreateEntryList(modelCount, 0, &this->entryList);
	this->ReadDrawKind(nodes, nodeCount);
	if (this->drawKind == 1 || this->drawKind == 2) {
		this->wholeMesh = new ProgressMesh;
		this->UnlinkLastSibling(nodes);
		nodeCount--;
		int index = 0;
		this->BuildTree(&nodes[nodeCount], &this->wholeMesh, &index);
		if (this->drawKind == 1) {
			ProgressMesh * mesh = this->wholeMesh;
			ProgressNode * node = &nodes[nodeCount];
			MeshDescription * model = node->model;
			mesh->entry = this->entryList->MakeEntryFromMesh(g_layeredLayouts[this->shaderIndex], model, 0x100);
			mesh->outlineEntry = 0;
			this->CopyParts(node, mesh);
		}
	}
	this->matrixCount = nodeCount;
	if (nodeCount > 0 && !(this->flags & 4)) {
		this->meshes = new ProgressMesh[nodeCount];
		this->matrices = (ProgressMatrix *)AllocAligned16(nodeCount * sizeof(ProgressMatrix));
		ProgressMesh * cursor = this->meshes;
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
void CLayeredProgress::Draw(Motion * anim, float frame) {
	if (this->entryList != NULL) {
		PushMatrix();
		this->Animate(anim, frame);
		LoadMatrix(this->matrices[0].m);
		if (IsMeshVisible(this->flags, this->wholeMesh)) {
			if (this->drawMode == 5) {
				this->DrawPartsByMaterial(this->matrices, this);
			} else {
				this->DrawPartsWithMatrices(this->matrices, this);
			}
		}
		PopMatrix();
	}
}

// Address: 0x000427C0
// Status: matching
// Slot 6: at the matrices of another Progress.
void CLayeredProgress::DrawAt(Progress * other) {
	if (this->entryList != NULL) {
		PushMatrix();
		LoadMatrix(other->matrices[0].m);
		if (IsMeshVisible(this->flags, this->wholeMesh)) {
			if (this->drawMode == 5) {
				this->DrawPartsByMaterial(other->matrices, other);
			} else {
				this->DrawPartsWithMatrices(other->matrices, other);
			}
		}
		PopMatrix();
	}
}

extern DWORD g_layeredLayouts[4];

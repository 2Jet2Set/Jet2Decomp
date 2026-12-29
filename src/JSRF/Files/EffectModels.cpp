/* JSRF Decompilation: JSRF/Files/EffectModels.cpp
Effect-file copy and model creation helpers, 0x36880-0x36AEF. The model builder's
EH block is distinct from the following object's EH block at 0x1870D6.
*/
#include <string.h>
#include "EffectAndStageObjFiles.hpp"
#include "../Core/CTextureSlots.hpp"

// Address: 0x00036880
// Status: matching
// Copies each fixed-size record, allocating the linked successors.
FileSection * CopyEffectRecords(FileSection * file, ParticleParams * record) {
	DWORD * p = (DWORD *)file + 1;
	UINT count = *p++;
	for (UINT i = 0; i < count; i++) {
		p++;
		memcpy(record, p, sizeof(ParticleParams));
		p = (DWORD *)((BYTE *)p + sizeof(ParticleParams));
		if (i < count - 1) {
			record->next = new ParticleParams;
			record = record->next;
		}
	}
	return (FileSection *)p;
}

// Address: 0x00036900
// Status: matching
// Assigns the texture of each section to the records referring to its index.
void AssignEffectTextures(ParticleParams * records, FileSection * file) {
	file = (FileSection *)((BYTE *)file + 0x10);
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * previous = entry;
		entry++;
		for (ParticleParams * p = records; p != NULL; p = p->next) {
			if (p->textureIndex == i) p->textureKey = g_textureSlots.ParseTexture(entry);
		}
		entry = (FileSectionEntry *)((BYTE *)file + previous->next);
	}
}

// Address: 0x00036970
// Status: matching
// Creates the CModel model for records that refer to each model section.
// Each section is a 0x10-byte entry, a 0x10-byte model header and the nodes: the
// cursor itself is stepped to the nodes (entry += 2; VC7 then keeps one register
// for both, as the original). The `|= 2` written in both arms is merged back by VC7
// after the load of stage1Textured, which gives the original's order (written once
// before the if, the test folds into cmp [mem] and the flag store comes first).
void CreateEffectModels(ParticleParams * records, FileSection * file) {
	file = (FileSection *)((BYTE *)file + 0x10);
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * previous = entry;
		entry += 2;
		RelocateModel((FileSection *)(entry - 1), (ModelNode *)entry);
		for (ParticleParams * p = records; p != NULL; p = p->next) {
			if (p->meshIndex == i) {
				CModel * model = new CModel;
				p->mesh = model;
				model->stage1Transform.y = 0.25f;
				model->stage1Transform.x = 0.25f;
				model->stage1Transform.w = 0.0f;
				model->stage1Transform.z = 0.0f;
				if (p->stage1Textured == 0) {
					model->flags |= 2;
					model->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
					if (model->wholeMesh != NULL) {
						model->drawMode = 3;
						model->shaderIndex = 1;
					} else {
						model->drawMode = 0;
					}
				} else {
					model->flags |= 2;
					if (p->secondBuffer == 1) {
						model->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
					} else {
						model->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
					}
					model->stage1Key = TextureKeyForKind(0);
					if (model->wholeMesh != NULL) {
						model->drawMode = 4;
						model->shaderIndex = 1;
					} else {
						model->drawMode = 1;
					}
				}
			}
		}
		entry = (FileSectionEntry *)((BYTE *)file + previous->next);
	}
}

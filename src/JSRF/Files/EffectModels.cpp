/* JSRF Decompilation: JSRF/Files/EffectModels.cpp
The effect files of FileManager: the copies of the records and the models made for them.
*/
#include <string.h>
#include "EffectAndStageObjFiles.hpp"
#include "../Core/CTextureSlots.hpp"

// Address: 0x00036880
// Status: matching
// Copies the settings of an effect from its part of the .dat: the count is the second value, and a value that
// is not used stands before each ParticleParams. The first goes to record, the others to new ones linked
// behind it.
UINT * CopyEffectRecords(UINT * filePos, ParticleParams * record) {
	filePos++;
	UINT count = *filePos++;
	for (UINT i = 0; i < count; i++) {
		filePos++;
		memcpy(record, filePos, sizeof(ParticleParams));
		filePos += sizeof(ParticleParams) / sizeof(UINT);
		if (i < count - 1) {
			record->next = new ParticleParams;
			record = record->next;
		}
	}
	return filePos;
}

// Address: 0x00036900
// Status: matching
// Assigns the texture of each section to the records referring to its index.
void AssignEffectTextures(ParticleParams * records, FileSectionEntry * part) {
	part++;
	FileSectionEntry * entry = &((FileSection *)part)->first;
	for (UINT i = 0; i < ((FileSection *)part)->count; i++) {
		FileSectionEntry * previous = entry;
		entry++;
		for (ParticleParams * p = records; p != NULL; p = p->next) {
			if (p->textureIndex == i) p->textureKey = g_textureSlots.ParseTexture(entry);
		}
		entry = NEXT_ENTRY(part, previous);
	}
}

// Address: 0x00036970
// Status: matching
// Creates the models of the file's sections for the records that ask for them. A section is an entry, a
// header of the same size and the nodes.
void CreateEffectModels(ParticleParams * records, FileSectionEntry * part) {
	part++;
	FileSectionEntry * entry = &((FileSection *)part)->first;
	for (UINT i = 0; i < ((FileSection *)part)->count; i++) {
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
					SET_MODEL_FLAG(model, eMODELFLAG_SKINNED, TRUE);
					model->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
					if (model->wholeMesh != NULL) {
						model->drawMode = eMODELDRAW_WHOLE;
						model->shaderIndex = 1;
					} else {
						model->drawMode = eMODELDRAW_PLAIN;
					}
				} else {
					SET_MODEL_FLAG(model, eMODELFLAG_SKINNED, TRUE);
					if (p->secondBuffer == 1) {
						model->CreateWithOutline(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
					} else {
						model->Create(g_pMGameGLInterface, g_drawFactory, (ModelNode *)entry);
					}
					model->stage1Key = TextureKeyForKind(eTEXTUREKIND_CHARACTER);
					if (model->wholeMesh != NULL) {
						model->drawMode = eMODELDRAW_WHOLETOON;
						model->shaderIndex = 1;
					} else {
						model->drawMode = eMODELDRAW_TOON;
					}
				}
			}
		}
		entry = NEXT_ENTRY(part, previous);
	}
}

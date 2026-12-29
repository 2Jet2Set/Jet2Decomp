/* JSRF Decompilation: JSRF/Files/PeopleFiles.cpp
The People files of FileManager (D:\Media\People): init, check, get, read and free.
*/

#include <string.h>
#include "FileManager.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Sound/TrtSoundXbox.hpp"

extern char * g_peopleFileNames[2]; // the People file names, indexed by id

// The steps of readPeople, in peopleState
enum eREADPEOPLEPROGRESS {
	eREADPEOPLEPROGRESS_READDAT,
	eREADPEOPLEPROGRESS_PARSEDAT,
	eREADPEOPLEPROGRESS_READBIN,
	eREADPEOPLEPROGRESS_PARSEBIN,
	eREADPEOPLEPROGRESS_READSOUND,
	eREADPEOPLEPROGRESS_PARSESOUND,
	eREADPEOPLEPROGRESS_SETPARTTEXTURES
};

// Address: 0x00030D00
// Status: matching
BOOL FileManager::initPeople(UINT id) {
	this->peopleId = 0;
	this->peopleState = eREADPEOPLEPROGRESS_READDAT;
	return TRUE;
}

// Address: 0x00030D20
// Status: matching
BOOL FileManager::checkPeople(UINT id) {
	return this->peopleRecords[id].present;
}

// Address: 0x00030D40
// Status: matching
void * FileManager::getPeople(UINT id, UINT y, UINT z) {
	if (this->peopleRecords[id].present != 0) {
		return &this->peopleRecords[id];
	}
	return NULL;
}

// Address: 0x00030D70
// Status: matching
// Relocates the .bin of the People record in use: three sections, each a table of pointers to its entries,
// the second and the third of them motions.
void FileManager::ParsePeopleBin(FileSection * file) {
	PeopleFile * rec = &this->peopleRecords[this->peopleId];
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		FileSectionEntry * e = SECTION_DATA(FileSectionEntry, file, entry);
		entry = NEXT_ENTRY(file, entry);
		FileSection * section = (FileSection *)e++;
		switch (i) {
		case 2:
			rec->sharedAnimationCount = section->count;
			if (rec->sharedAnimationCount > 0) {
				rec->sharedAnimations = new Motion *[rec->sharedAnimationCount];
				for (UINT j = 0; j < rec->sharedAnimationCount; j++) {
					if (e->size > 0) {
						rec->sharedAnimations[j] = SECTION_DATA(Motion, section, e);
						RelocateMotion(rec->sharedAnimations[j]);
					} else {
						rec->sharedAnimations[j] = NULL;
					}
					e = NEXT_ENTRY(section, e);
				}
			} else {
				rec->sharedAnimations = NULL;
			}
			break;
		case 1:
			rec->variantAnimationCount = section->count;
			if (rec->variantAnimationCount > 0) {
				rec->variantAnimations = new Motion *[rec->variantAnimationCount];
				for (UINT j = 0; j < rec->variantAnimationCount; j++) {
					if (e->size > 0) {
						rec->variantAnimations[j] = SECTION_DATA(Motion, section, e);
						RelocateMotion(rec->variantAnimations[j]);
					} else {
						rec->variantAnimations[j] = NULL;
					}
					e = NEXT_ENTRY(section, e);
				}
			} else {
				rec->variantAnimations = NULL;
			}
			break;
		case 0:
			rec->partTexturesCount = section->count;
			if (rec->partTexturesCount > 0) {
				rec->partTextures = new UINT *[rec->partTexturesCount];
				for (UINT k = 0; k < rec->partTexturesCount; k++) {
					if (e->size > 0) {
						rec->partTextures[k] = SECTION_DATA(UINT, section, e);
					} else {
						rec->partTextures[k] = NULL;
					}
					e = NEXT_ENTRY(section, e);
				}
			} else {
				rec->partTextures = NULL;
			}
			break;
		}
	}
}

// Address: 0x00030F20
// Status: matching
// Makes the textures (first section) and the models (second section) of the People record in use from its .dat.
// The shadow of the people is the only one without skin, light and the texture of the characters.
void FileManager::ParsePeopleDat(FileSection * file) {
	UINT id = this->peopleId;
	PeopleFile * rec = &this->peopleRecords[id];
	FileSectionEntry * entry = (FileSectionEntry *)((BYTE *)file + file->first.next);
	{
		FileSectionEntry * e = (FileSectionEntry *)((BYTE *)file + file->first.offset);
		FileSection * section = (FileSection *)e;
		e++;
		rec->textureCount = section->count;
		if (rec->textureCount > 0) {
			rec->textureKeys = new DWORD[rec->textureCount];
			for (UINT j = 0; j < rec->textureCount; j++) {
				if (e->size > 0) {
					rec->textureKeys[j] = g_textureSlots.ParseTexture((BYTE *)section + e->offset);
				} else {
					rec->textureKeys[j] = (DWORD)-1;
				}
				e = (FileSectionEntry *)((BYTE *)section + e->next);
			}
		} else {
			rec->textureKeys = NULL;
		}
	}
	{
		FileSectionEntry * e = (FileSectionEntry *)((BYTE *)file + entry->offset);
		FileSection * section = (FileSection *)e;
		e++;
		rec->modelCount = section->count;
		if (rec->modelCount > 0) {
			rec->models = new CModel *[rec->modelCount];
			for (UINT j = 0; j < rec->modelCount; j++) {
				if (e->size > 0) {
					FileSection * sub = (FileSection *)((BYTE *)section + e->offset);
					ModelNode * data = (ModelNode *)((BYTE *)section + e->offset + 0x10);
					RelocateModel(sub, data);
					rec->models[j] = new CModel;
					SET_MODEL_FLAG(rec->models[j], eMODELFLAG_CULLED, FALSE);
					if (j != ePEOPLE_SHADOW) {
						SET_MODEL_FLAG(rec->models[j], eMODELFLAG_SKINNED, TRUE);
						rec->models[j]->shaderIndex = 2;
						rec->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
						rec->models[j]->stage1Key = TextureKeyForKind(eTEXTUREKIND_CHARACTER);
						rec->models[j]->stage1Transform.y = 0.25f;
						rec->models[j]->stage1Transform.x = 0.25f;
						rec->models[j]->stage1Transform.w = 0.0f;
						rec->models[j]->stage1Transform.z = 0.0f;
					} else {
						rec->models[j]->Create(g_pMGameGLInterface, g_drawFactory, data);
						SET_MODEL_FLAG(rec->models[j], eMODELFLAG_LIT, FALSE);
					}
				} else {
					rec->models[j] = NULL;
				}
				e = (FileSectionEntry *)((BYTE *)section + e->next);
			}
		} else {
			rec->models = NULL;
		}
	}
}

// Address: 0x00031160
// Status: matching
// Reads the .dat, the .bin and the sounds of the People record peopleId.
BOOL FileManager::readPeople() {
	PeopleFile * rec = &this->peopleRecords[this->peopleId];
	char path[256];
	switch (this->peopleState) {
	case eREADPEOPLEPROGRESS_READDAT:
		if (this->peopleRecords[0].present == 0) {   // by number; initPeople always sets peopleId to 0
			wsprintf(path, "D:\\Media\\People\\%s.dat", g_peopleFileNames[this->peopleId]);
			if (!this->BeginReadFromPath(path, (void **)&this->peopleFile)) {
				return FALSE;
			}
			this->peopleState = eREADPEOPLEPROGRESS_PARSEDAT;
		} else {
			return TRUE;
		}
	case eREADPEOPLEPROGRESS_PARSEDAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParsePeopleDat(this->peopleFile);
		VirtualFree(this->peopleFile, 0, MEM_RELEASE);
		this->peopleFile = NULL;
		this->peopleState = eREADPEOPLEPROGRESS_READBIN;
	case eREADPEOPLEPROGRESS_READBIN:
		wsprintf(path, "D:\\Media\\People\\%s.bin", g_peopleFileNames[this->peopleId]);
		if (!this->BeginReadFromPath(path, (void **)&rec->file)) {
			return FALSE;
		}
		this->peopleState = eREADPEOPLEPROGRESS_PARSEBIN;
	case eREADPEOPLEPROGRESS_PARSEBIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->ParsePeopleBin(rec->file);
		this->peopleState = eREADPEOPLEPROGRESS_READSOUND;
	case eREADPEOPLEPROGRESS_READSOUND:
		if (!this->BeginReadFromPath(makeSoundEffectFilepath(eSFXFILE_SE_PPLE), &this->peopleSound)) {
			return FALSE;
		}
		this->peopleState = eREADPEOPLEPROGRESS_PARSESOUND;
		return FALSE;
	case eREADPEOPLEPROGRESS_PARSESOUND:
		if (!this->FinishRead()) {
			return FALSE;
		}
		AddWavInfo(eSFXFILE_SE_PPLE, this->peopleSound);
		virtualFree(this->peopleSound);
		this->peopleState = eREADPEOPLEPROGRESS_SETPARTTEXTURES;
		return FALSE;
	case eREADPEOPLEPROGRESS_SETPARTTEXTURES:
		for (UINT i = 0; i < rec->modelCount; i++) {
			if (i < rec->partTexturesCount) {
				rec->models[i]->partTextures = rec->partTextures[i];
			} else {
				rec->models[i]->partTextures = NULL;
			}
		}
		rec->present = TRUE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00031360
// Status: matching
// Frees the People record id: the sounds, the models, the textures, the tables and the .bin. The first two
// loops free the same table 18 and 40 times over; only the first pass finds one.
void FileManager::freePeople(UINT id) {
	PeopleFile * rec = &this->peopleRecords[id];
	rec->present = FALSE;
	ReleaseWavInfo(eSFXFILE_SE_PPLE);
	for (UINT i = 0; i < 0x12; i++) {
		delete[] rec->sharedAnimations;
		rec->sharedAnimations = NULL;
	}
	for (UINT i = 0; i < 0x28; i++) {
		delete[] rec->variantAnimations;
		rec->variantAnimations = NULL;
	}
	if (rec->models != NULL) {
		for (UINT i = 0; i < rec->modelCount; i++) {
			if (rec->models[i] != NULL) {
				delete rec->models[i];
			}
		}
		delete[] rec->models;
		rec->models = NULL;
	}
	if (rec->textureKeys != NULL) {
		for (UINT i = 0; i < rec->textureCount; i++) {
			g_textureSlots.ReleaseTexture(rec->textureKeys[i]);
		}
		delete[] rec->textureKeys;
		rec->textureKeys = NULL;
	}
	if (rec->partTextures != NULL) {
		delete[] rec->partTextures;
		rec->partTextures = NULL;
	}
	if (rec->file != NULL) {
		VirtualFree(rec->file, 0, MEM_RELEASE);
		rec->file = NULL;
	}
}

// Address: 0x001EE5F0
char * g_peopleFileNames[2] = {
	"People01",
	NULL
};

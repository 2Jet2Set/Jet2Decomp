/* JSRF Decompilation: JSRF/Files/EffectAndStageObjFiles.cpp
The effect files (their records, reading and freeing) and the stage object files of FileManager.
*/
#include <string.h>
#include "EffectAndStageObjFiles.hpp"
#include "../Musashi.hpp" // CEffectManager, EndEffectGroup
#include "../Core/CTextureSlots.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "FileTypeReaders.hpp"
#include "../Stage/StageObjectHelpers.hpp"

// Address: 0x00036AF0
// Status: matching
// Binds model data to every record with the section's model index.
void BindEffectModels(ParticleParams * records, FileSectionEntry * part) {
	FileSection * section = (FileSection *)(part + 1);
	FileSectionEntry * entry = &section->first;
	for (UINT i = 0; i < section->count; i++) {
		FileSectionEntry * previous = entry;
		entry++;
		for (ParticleParams * p = records; p != NULL; p = p->next) if (p->meshIndex == i) p->mesh->partTextures = (UINT *)entry;
		entry = NEXT_ENTRY(section, previous);
	}
}

// Address: 0x00036B50
// Status: matching
// Relocates each animation and binds it to the records with its index.
void BindEffectAnimations(ParticleParams * records, FileSectionEntry * part) {
	FileSection * section = (FileSection *)(part + 1);
	FileSectionEntry * entry = &section->first;
	for (UINT i = 0; i < section->count; i++) {
		FileSectionEntry * previous = entry;
		entry++;
		RelocateMotion((Motion *)entry);
		for (ParticleParams * p = records; p != NULL; p = p->next) if (p->meshIndex == i) p->meshFrames = (Motion *)entry;
		entry = NEXT_ENTRY(section, previous);
	}
}

// Address: 0x00036BB0
// Status: matching
// The path of effect file id, the .dat (kind 0) or the .bin, in g_effectPathBuffer.
char * EffectFilePath(int id, int kind) {
	strcpy(g_effectPathBuffer, g_effectPaths[id]);
	if (kind == 0) strcat(g_effectPathBuffer, ".dat");
	else strcat(g_effectPathBuffer, ".bin");
	return g_effectPathBuffer;
}

// Reads one section of a record: the settings (0), the textures (1) or the models (2).
static inline void parsePart(int kind, ParticleParams * record, FileSectionEntry * part) {
	switch (kind) {
	case 0: CopyEffectRecords((UINT *)(part + 2), record); break;
	case 1: AssignEffectTextures(record, part); break;
	case 2: CreateEffectModels(record, part); break;
	}
}

// Makes the shared record of an effect the first time it is needed.
static inline BOOL createRecord(int index, FileSectionEntry * part, ParticleParams ** out) {
	BOOL created = FALSE;
	if (g_effectSharedRecords[index].records == NULL) {
		created = TRUE;
		ParticleParams * record = new ParticleParams;
		g_effectSharedRecords[index].records = record;
		*out = record;
		memset(record, 0, sizeof(ParticleParams));
		parsePart(0, record, part);
	}
	return created;
}

// Address: 0x00036C20
// Status: matching
// Reads the .dat of effect file id: makes the shared records that are not there yet and adds a
// user to each. Frees the file.
void LoadEffects(int id, FileSection ** buf) {
	if (g_effectFileStates[id].loaded) { VirtualFree(*buf, 0, MEM_RELEASE); *buf = NULL; return; }
	{
		FileSectionEntry * current = &(*buf)->first;
		if ((UINT)id <= 5) {
			FileSectionEntry * root = current;
			current += 2;
			for (UINT i = 0; i < 2; i++) {
				g_effectFileStates[id].textures[i] = g_textureSlots.ParseTexture(current + 1);
				current = NEXT_ENTRY(SECTION_DATA(FileSection, *buf, root), current);
			}
		}
		int index;
		for (UINT i = 0; (index = g_effectRecordIds[id][i]) >= 0; i++) {
			ParticleParams * record;
			FileSectionEntry * section = current;
			current++;
			BOOL created = createRecord(index, current, &record);
			current = NEXT_ENTRY(*buf, section);
			if (created) parsePart(1, record, current);
			current = NEXT_ENTRY(*buf, current);
			if (created) parsePart(2, record, current);
			current = NEXT_ENTRY(*buf, current);
			if (created) {
				for (int j = 0; j < 133; j++) {
					if (g_effectKinds[j].recordIndex == index) {
						g_effectKinds[j].settings = record;
						if (record->stage1Textured == 1) {
							for (ParticleParams * p = record; p != NULL; p = p->next) if (p->mesh != NULL) {
								p->mesh->stage1Key = TextureKeyForKind(g_effectKinds[j].kind);
								p->mesh->stage1Transform.x = g_effectKinds[j].scale; p->mesh->stage1Transform.y = g_effectKinds[j].scale;
								p->mesh->stage1Transform.z = 0.0f; p->mesh->stage1Transform.w = 0.0f;
							}
						}
					}
					if (g_effectKinds[j].secondRecordIndex == index) g_effectKinds[j].endSettings = record;
				}
			}
			g_effectSharedRecords[index].references++;
		}
	}
	VirtualFree(*buf, 0, MEM_RELEASE); *buf = NULL;
}

// Address: 0x00036E60
// Status: matching
// Keeps the .bin of effect file id and binds its part textures and motions to the shared records.
void RetainEffectBin(int id, FileSection ** buf) {
	if (g_effectFileStates[id].loaded) { VirtualFree(*buf, 0, MEM_RELEASE); *buf = NULL; return; }
	{
		FileSectionEntry * current = &(*buf)->first;
		g_effectFileStates[id].file = *buf;
		for (UINT i = 0; g_effectRecordIds[id][i] != -1; i++) {
			ParticleParams * records = g_effectSharedRecords[g_effectRecordIds[id][i]].records;
			BindEffectModels(records, current);
			current = NEXT_ENTRY(*buf, current);
			BindEffectAnimations(records, current);
			current = NEXT_ENTRY(*buf, current);
		}
		g_effectFileStates[id].loaded = TRUE; return;
	}
	VirtualFree(*buf, 0, MEM_RELEASE); *buf = NULL;
}

// Address: 0x00036F10
// Status: matching
// Drops the effect file's user from its shared records, frees those without one and the file's own buffer and
// textures. The effect manager then waits for the next file.
void ReleaseEffects(int id) {
	if (!g_effectFileStates[id].loaded) return;
	int index;
	UINT i = 0;
	for (index = g_effectRecordIds[id][0]; index >= 0; index = g_effectRecordIds[id][++i]) {
		if (g_effectSharedRecords[index].references > 0 && --g_effectSharedRecords[index].references <= 0) {
			ParticleParams * record = g_effectSharedRecords[index].records;
			if (record != NULL) {
				do {
					if (record->mesh != NULL) delete record->mesh;
					g_textureSlots.ReleaseTexture(record->textureKey);
					ParticleParams * next = record->next;
					delete record;
					record = next;
				} while (record != NULL);
				g_effectSharedRecords[g_effectRecordIds[id][i]].records = NULL;
			}
			for (UINT j = 0; j < 133; j++) {
				if (g_effectKinds[j].recordIndex == index) {
					EndEffectGroup(j);
					g_effectKinds[j].settings = NULL;
				}
				if (g_effectKinds[j].secondRecordIndex == index) g_effectKinds[j].endSettings = NULL;
			}
		}
	}
	if (g_effectFileStates[id].file != NULL) { VirtualFree(g_effectFileStates[id].file, 0, MEM_RELEASE); g_effectFileStates[id].file = NULL; }
	for (int k = 0; k < 2; k++) {
		if (g_effectFileStates[id].textures[k] != 0) {
			g_textureSlots.ReleaseTexture(g_effectFileStates[id].textures[k]);
			g_effectFileStates[id].textures[k] = 0;
		}
	}
	g_effectFileStates[id].loaded = FALSE;
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) effects->waitingForFile = 1;
}

// Address: 0x000370A0
// Status: matching
// Reads the effect files one step per call: the players' effect file (or ptcl00
// for the id 5), then the file of the id, then the common sound effect file.
BOOL FileManager::readEffect() {
	switch (this->effectState) {
	case eREADEFFECTPROGRESS_READCOMMONDAT:
		if (g_effectFileStates[eEFFECTFILE_PLY].loaded) goto loaded6;
		{
			int file = this->effectId == 5 ? eEFFECTFILE_00 : eEFFECTFILE_PLY;
			if (this->BeginReadFromPath(EffectFilePath(file, 0), (void **)&this->effectFileBuf))
				this->effectState = eREADEFFECTPROGRESS_PARSECOMMONDAT;
		}
		break;
	case eREADEFFECTPROGRESS_PARSECOMMONDAT:
		if (this->FinishRead()) { LoadEffects(eEFFECTFILE_PLY, &this->effectFileBuf); this->effectState = eREADEFFECTPROGRESS_READCOMMONBIN; }
		break;
	case eREADEFFECTPROGRESS_READCOMMONBIN:
		if (g_effectPaths[eEFFECTFILE_PLY][1] != 0) {
			int file = this->effectId == 5 ? eEFFECTFILE_00 : eEFFECTFILE_PLY;
			if (this->BeginReadFromPath(EffectFilePath(file, 1), (void **)&this->effectFileBuf))
				this->effectState = eREADEFFECTPROGRESS_PARSECOMMONBIN;
		}
		break;
	case eREADEFFECTPROGRESS_PARSECOMMONBIN:
		if (this->FinishRead()) {
			RetainEffectBin(eEFFECTFILE_PLY, &this->effectFileBuf);
		loaded6:
			this->effectState = eREADEFFECTPROGRESS_READDAT;
		}
		break;
	case eREADEFFECTPROGRESS_READDAT:
		if (g_effectFileStates[this->effectId].loaded) goto loaded;
		if (this->BeginReadFromPath(EffectFilePath(this->effectId, 0), (void **)&this->effectFileBuf))
			this->effectState = eREADEFFECTPROGRESS_PARSEDAT;
		break;
	case eREADEFFECTPROGRESS_PARSEDAT:
		if (this->FinishRead()) { LoadEffects(this->effectId, &this->effectFileBuf); this->effectState = eREADEFFECTPROGRESS_READBIN; }
		break;
	case eREADEFFECTPROGRESS_READBIN:
		if (g_effectPaths[this->effectId][1] != 0) {
			if (this->BeginReadFromPath(EffectFilePath(this->effectId, 1), (void **)&this->effectFileBuf))
				this->effectState = eREADEFFECTPROGRESS_PARSEBIN;
		}
		break;
	case eREADEFFECTPROGRESS_PARSEBIN:
		if (this->FinishRead()) {
			RetainEffectBin(this->effectId, &this->effectFileBuf);
		loaded:
			this->effectState = eREADEFFECTPROGRESS_READSOUND;
		}
		break;
	case eREADEFFECTPROGRESS_READSOUND:
		if (this->BeginReadFromPath(makeSoundEffectFilepath(eSFXFILE_SE_STG01_2), (void **)&this->effectFileBuf))
			this->effectState = eREADEFFECTPROGRESS_PARSESOUND;
		break;
	case eREADEFFECTPROGRESS_PARSESOUND:
		if (this->FinishRead()) {
			AddWavInfo(eSFXFILE_SE_STG01_2, this->effectFileBuf);
			virtualFree(this->effectFileBuf);
			this->effectFileBuf = NULL;
			this->effectState = eREADEFFECTPROGRESS_DONE;
		}
		break;
	case eREADEFFECTPROGRESS_DONE:
		this->effectQueued[this->effectId] = 0;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00037370
// Status: matching
// Frees the sound effects and the effect files of the current id when loaded.
void FileManager::freeEffect(UINT id) {
	if (g_effectFileStates[this->effectId].loaded) {
		ReleaseWavInfo(eSFXFILE_SE_STG01_2);
		ReleaseEffects(id);
		ReleaseEffects(eEFFECTFILE_PLY);
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) effects->waitingForFile = 1;
	}
}

// The steps of readStageObj, in stageObjState. A section of the file takes three:
// START goes on to OPEN, which makes the table that FILL fills.
enum eREADSTAGEOBJPROGRESS {
	eREADSTAGEOBJPROGRESS_CHECKLOADED,
	eREADSTAGEOBJPROGRESS_READBIN,
	eREADSTAGEOBJPROGRESS_WAITBIN,
	eREADSTAGEOBJPROGRESS_KEEPBIN,
	eREADSTAGEOBJPROGRESS_STARTPARTTEXTURES,
	eREADSTAGEOBJPROGRESS_OPENPARTTEXTURES,
	eREADSTAGEOBJPROGRESS_FILLPARTTEXTURES,
	eREADSTAGEOBJPROGRESS_STARTMOTIONS,
	eREADSTAGEOBJPROGRESS_OPENMOTIONS,
	eREADSTAGEOBJPROGRESS_FILLMOTIONS,
	eREADSTAGEOBJPROGRESS_STARTCOLLISIONTREES,
	eREADSTAGEOBJPROGRESS_OPENCOLLISIONTREES,
	eREADSTAGEOBJPROGRESS_FILLCOLLISIONTREES,
	eREADSTAGEOBJPROGRESS_STARTRECORDTABLES,
	eREADSTAGEOBJPROGRESS_OPENRECORDTABLES,
	eREADSTAGEOBJPROGRESS_FILLRECORDTABLES,
	eREADSTAGEOBJPROGRESS_STARTPATHSANDCHILDREN,
	eREADSTAGEOBJPROGRESS_OPENPATHSANDCHILDREN,
	eREADSTAGEOBJPROGRESS_FILLPATHSANDCHILDREN,
	eREADSTAGEOBJPROGRESS_STARTBOXPARTS,
	eREADSTAGEOBJPROGRESS_OPENBOXPARTS,
	eREADSTAGEOBJPROGRESS_FILLBOXPARTS,
	eREADSTAGEOBJPROGRESS_READDAT,
	eREADSTAGEOBJPROGRESS_WAITDAT,
	eREADSTAGEOBJPROGRESS_STARTTEXTURES1        = 0x19,
	eREADSTAGEOBJPROGRESS_OPENTEXTURES1,
	eREADSTAGEOBJPROGRESS_FILLTEXTURES1,
	eREADSTAGEOBJPROGRESS_STARTTEXTURES2,
	eREADSTAGEOBJPROGRESS_OPENTEXTURES2,
	eREADSTAGEOBJPROGRESS_FILLTEXTURES2,
	eREADSTAGEOBJPROGRESS_STARTMODELS,
	eREADSTAGEOBJPROGRESS_OPENMODELS,
	eREADSTAGEOBJPROGRESS_FILLMODELS,
	eREADSTAGEOBJPROGRESS_ADDTOLINKEDLIST,
	eREADSTAGEOBJPROGRESS_DONE
};

// Address: 0x000373C0
// Status: matching
// Starts the read of the stage object file of the id: 0 to 4 have their own, 5 to 8 share file 3, 9 to 11
// file 1 and 12 to 15 file 2.
BOOL FileManager::initStageObj(UINT id) {
	this->stageObjState = eREADSTAGEOBJPROGRESS_CHECKLOADED;
	this->stageObjPendingRead = TRUE;
	this->stageObjId = id;
	switch (id) {
	case 0: case 1: case 2: case 3: case 4:
		this->stageObjFileNumber = id;
		break;
	case 5: case 6: case 7: case 8:
		this->stageObjFileNumber = 3;
		break;
	case 9: case 10: case 11:
		this->stageObjFileNumber = 1;
		break;
	case 12: case 13: case 14: case 15:
		this->stageObjFileNumber = 2;
	}
	return TRUE;
}

// Address: 0x00037450
// Status: matching
BOOL FileManager::checkStageObj(UINT id) {
	for (StageObjFile * file = this->stageObjList; file != NULL; file = file->next) {
		if (file->id == id) return TRUE;
	}
	return FALSE;
}

// Address: 0x00037480
// Status: matching
void * FileManager::getStageObj(UINT fileNumber, UINT y, UINT z) {
	for (StageObjFile * file = this->stageObjList; file != NULL; file = file->next) {
		if (file->fileNumber != fileNumber) continue;
		switch (y) {
		case eSTAGEOBJDATA_TEXTURE1: return (void *)file->textures1[z];
		case eSTAGEOBJDATA_TEXTURE2: return (void *)file->textures2[z];
		case eSTAGEOBJDATA_MODEL: return file->models[z - (fileNumber << 10)];
		case eSTAGEOBJDATA_MOTION: return file->motions[z - (fileNumber << 10)];
		case eSTAGEOBJDATA_COLLISIONTREE: return file->collisionTrees[z - (fileNumber << 10)];
		case eSTAGEOBJDATA_RECORDS: return file->recordTables[z];
		case eSTAGEOBJDATA_PATHORCHILDREN: return file->pathsAndChildren[z - (fileNumber << 10)];
		case eSTAGEOBJDATA_BOXPART: return file->boxParts[z - (fileNumber << 10)];
		}
	}
	return NULL;
}

// Address: 0x00037550
// Status: matching
// Reads StgObj<n><m>.bin and .dat, one step a call: every section becomes a table of the object. The models
// of the .dat take their part textures from the section 0 of the .bin. As in readCarObj, a section's loop
// always ends in the call that opens it.
BOOL FileManager::readStageObj() {
	char binPath[256];
	char datPath[256];
	FileSection * section;
	FileSectionEntry * entry;
	UINT i;
	int major;
	StageObjFile * file;
	switch (this->stageObjState) {
	case eREADSTAGEOBJPROGRESS_CHECKLOADED:
		for (file = this->stageObjList; file != NULL; file = file->next) {
			if (file->id == this->stageObjId) {
				this->stageObjState = eREADSTAGEOBJPROGRESS_DONE;
				return FALSE;
			}
		}
		this->stageObjPending = new StageObjFile;
		memset(this->stageObjPending, 0, sizeof(StageObjFile));
		this->stageObjPending->fileNumber = this->stageObjFileNumber;
		this->stageObjPending->id = this->stageObjId;
		this->stageObjState = eREADSTAGEOBJPROGRESS_READBIN;
		break;
	case eREADSTAGEOBJPROGRESS_READBIN:
		switch (this->stageObjId) {
		case 1: case 2: case 3:
			major = 1;
			break;
		default:
			major = 0;
			break;
		case 5: case 6: case 7: case 8:
			major = this->stageObjId - 3;
			break;
		case 9: case 10: case 11:
			major = this->stageObjId - 7;
			break;
		case 12: case 13: case 14: case 15:
			major = this->stageObjId - 10;
		}
		wsprintf(binPath, "D:\\Media\\StgObj\\StgObj%1d%1d.bin", major, this->stageObjPending->fileNumber);
		if (this->BeginReadFromPath(binPath, (void **)&this->stageObjFileBuf)) {
			this->stageObjState = eREADSTAGEOBJPROGRESS_WAITBIN;
		}
		break;
	case eREADSTAGEOBJPROGRESS_WAITBIN:
		if (this->FinishRead()) {
			RelocateSection(this->stageObjFileBuf);
			this->stageObjEntry = &this->stageObjFileBuf->first;
			this->stageObjState = eREADSTAGEOBJPROGRESS_STARTPARTTEXTURES;
		}
		break;
	case eREADSTAGEOBJPROGRESS_KEEPBIN:
		goto binDone;
	case eREADSTAGEOBJPROGRESS_STARTPARTTEXTURES:
		this->unused_0x15E0 = 0;
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENPARTTEXTURES;
	case eREADSTAGEOBJPROGRESS_OPENPARTTEXTURES:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		entry = &this->stageObjSection->first;
		section = this->stageObjSection;
		this->stageObjCurrentSection = section;
		this->stageObjPending->partTextures = new UINT *[section->count];
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLPARTTEXTURES;
	case eREADSTAGEOBJPROGRESS_FILLPARTTEXTURES:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->stageObjPending->partTextures[i] = (UINT *)entry->offset;
			} else {
				this->stageObjPending->partTextures[i] = NULL;
			}
			this->stageObjPending->partTexturesCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_STARTMOTIONS;
		break;
	case eREADSTAGEOBJPROGRESS_STARTMOTIONS:
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENMOTIONS;
	case eREADSTAGEOBJPROGRESS_OPENMOTIONS:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		entry = &this->stageObjSection->first;
		section = this->stageObjSection;
		this->stageObjCurrentSection = section;
		this->stageObjPending->motions = new Motion *[section->count];
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLMOTIONS;
	case eREADSTAGEOBJPROGRESS_FILLMOTIONS:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->stageObjPending->motions[i] = (Motion *)entry->offset;
				RelocateMotion(this->stageObjPending->motions[i]);
			} else {
				this->stageObjPending->motions[i] = NULL;
			}
			this->stageObjPending->motionCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_STARTCOLLISIONTREES;
		break;
	case eREADSTAGEOBJPROGRESS_STARTCOLLISIONTREES:
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENCOLLISIONTREES;
	case eREADSTAGEOBJPROGRESS_OPENCOLLISIONTREES:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		entry = &this->stageObjSection->first;
		section = this->stageObjSection;
		this->stageObjCurrentSection = section;
		this->stageObjPending->collisionTrees = new void *[section->count];
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLCOLLISIONTREES;
	case eREADSTAGEOBJPROGRESS_FILLCOLLISIONTREES:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->stageObjPending->collisionTrees[i] = (void *)entry->offset;
				g_collisionManager.RelocateTree((CollisionTreeNode *)this->stageObjPending->collisionTrees[i], (int)this->stageObjPending->collisionTrees[i]);
			} else {
				this->stageObjPending->collisionTrees[i] = NULL;
			}
			this->stageObjPending->collisionTreeCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_STARTRECORDTABLES;
		break;
	case eREADSTAGEOBJPROGRESS_STARTRECORDTABLES:
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENRECORDTABLES;
	case eREADSTAGEOBJPROGRESS_OPENRECORDTABLES:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		entry = &this->stageObjSection->first;
		section = this->stageObjSection;
		this->stageObjCurrentSection = section;
		this->stageObjPending->recordTables = new void *[section->count];
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLRECORDTABLES;
	case eREADSTAGEOBJPROGRESS_FILLRECORDTABLES:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->stageObjPending->recordTables[i] = (void *)entry->offset;
			} else {
				this->stageObjPending->recordTables[i] = NULL;
			}
			this->stageObjPending->recordTableCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_STARTPATHSANDCHILDREN;
	case eREADSTAGEOBJPROGRESS_STARTPATHSANDCHILDREN:
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENPATHSANDCHILDREN;
	case eREADSTAGEOBJPROGRESS_OPENPATHSANDCHILDREN:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		this->stageObjCurrentSection = this->stageObjSection;
		section = this->stageObjSection;
		entry = &section->first;
this->stageObjPending->pathsAndChildren = new void *[section->count];
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLPATHSANDCHILDREN;
	case eREADSTAGEOBJPROGRESS_FILLPATHSANDCHILDREN:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				switch (this->stageObjPending->fileNumber) {
				case 2:
					if (i <= 4) g_collisionManager.AddIfNonZero((int *)entry->offset, entry->offset);
					break;
				case 3:
					if (i >= 7 && i <= 0x12) g_collisionManager.AddIfNonZero((int *)entry->offset, entry->offset);
				}
				this->stageObjPending->pathsAndChildren[i] = (void *)entry->offset;
			} else {
				this->stageObjPending->pathsAndChildren[i] = NULL;
			}
			this->stageObjPending->pathsAndChildrenCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_STARTBOXPARTS;
	case eREADSTAGEOBJPROGRESS_STARTBOXPARTS:
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENBOXPARTS;
	case eREADSTAGEOBJPROGRESS_OPENBOXPARTS:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		entry = &this->stageObjSection->first;
		section = this->stageObjSection;
		this->stageObjCurrentSection = section;
		this->stageObjPending->boxParts = new void *[section->count];
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLBOXPARTS;
	case eREADSTAGEOBJPROGRESS_FILLBOXPARTS:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->stageObjPending->boxParts[i] = (void *)entry->offset;
			} else {
				this->stageObjPending->boxParts[i] = NULL;
			}
			this->stageObjPending->boxPartCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_KEEPBIN;
	binDone:
		this->stageObjPending->bin = this->stageObjFileBuf;
		this->stageObjFileBuf = NULL;
		this->stageObjState = eREADSTAGEOBJPROGRESS_READDAT;
	case eREADSTAGEOBJPROGRESS_READDAT:
		switch (this->stageObjId) {
		case 1: case 2: case 3:
			major = 1;
			break;
		default:
			major = 0;
			break;
		case 5: case 6: case 7: case 8:
			major = this->stageObjId - 3;
			break;
		case 9: case 10: case 11:
			major = this->stageObjId - 7;
			break;
		case 12: case 13: case 14: case 15:
			major = this->stageObjId - 10;
		}
		wsprintf(datPath, "D:\\Media\\StgObj\\StgObj%1d%1d.dat", major, this->stageObjPending->fileNumber);
		if (this->BeginReadFromPath(datPath, (void **)&this->stageObjFileBuf)) {
			this->stageObjState = eREADSTAGEOBJPROGRESS_WAITDAT;
		}
		break;
	case eREADSTAGEOBJPROGRESS_WAITDAT:
		if (this->FinishRead()) {
			RelocateSection(this->stageObjFileBuf);
			this->stageObjEntry = &this->stageObjFileBuf->first;
			this->stageObjState = eREADSTAGEOBJPROGRESS_STARTTEXTURES1;
		}
		break;
	case eREADSTAGEOBJPROGRESS_STARTTEXTURES1:
		this->unused_0x15E0 = 0;
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENTEXTURES1;
	case eREADSTAGEOBJPROGRESS_OPENTEXTURES1:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		entry = &this->stageObjSection->first;
		section = this->stageObjSection;
		this->stageObjCurrentSection = section;
		this->stageObjPending->textures1 = new DWORD[section->count];
		// FILLTEXTURES1 was meant; nothing reads it before the next case sets it again
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLTEXTURES2;
	case eREADSTAGEOBJPROGRESS_FILLTEXTURES1:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->stageObjPending->textures1[i] = g_textureSlots.ParseTexture((void *)entry->offset);
			} else {
				this->stageObjPending->textures1[i] = 0;
			}
			this->stageObjPending->textures1Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_STARTTEXTURES2;
		break;
	case eREADSTAGEOBJPROGRESS_STARTTEXTURES2:
		this->unused_0x15E0 = 0;
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENTEXTURES2;
	case eREADSTAGEOBJPROGRESS_OPENTEXTURES2:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		entry = &this->stageObjSection->first;
		section = this->stageObjSection;
		this->stageObjCurrentSection = section;
		this->stageObjPending->textures2 = new DWORD[section->count];
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLTEXTURES2;
	case eREADSTAGEOBJPROGRESS_FILLTEXTURES2:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->stageObjPending->textures2[i] = g_textureSlots.ParseTexture((void *)entry->offset);
			} else {
				this->stageObjPending->textures2[i] = 0;
			}
			this->stageObjPending->textures2Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_STARTMODELS;
		break;
	case eREADSTAGEOBJPROGRESS_STARTMODELS:
		this->unused_0x15E0 = 0;
		this->stageObjState = eREADSTAGEOBJPROGRESS_OPENMODELS;
	case eREADSTAGEOBJPROGRESS_OPENMODELS:
		this->stageObjSection = (FileSection *)this->stageObjEntry->offset;
		this->stageObjEntry = (FileSectionEntry *)this->stageObjEntry->next;
		RelocateSection(this->stageObjSection);
		section = this->stageObjSection;
		this->stageObjCurrentSection = section;
		entry = &section->first;
		this->stageObjPending->models = new CModel *[section->count];
		this->stageObjState = eREADSTAGEOBJPROGRESS_FILLMODELS;
	case eREADSTAGEOBJPROGRESS_FILLMODELS: {
		UINT total = 0;
		FileSectionEntry * sized = entry;
		for (UINT n = section->count; n > 0; n--) {
			if (sized->size != 0) {
				total += ((FileSection *)sized->offset)->count;
			}
			sized = (FileSectionEntry *)sized->next;
		}
		g_drawFactory->CreateEntryList(total, 0, &this->stageObjPending->device);
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				ModelNode * nodes = (ModelNode *)(entry->offset + 0x10);
				RelocateModel((FileSection *)entry->offset, nodes);
				this->stageObjPending->models[i] = new CModel;
				SetupStageObjectModel(this->stageObjPending, i, nodes);
				this->stageObjPending->models[i]->partTextures = this->stageObjPending->partTextures[i];
			} else {
				this->stageObjPending->models[i] = NULL;
			}
			this->stageObjPending->modelCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->stageObjState = eREADSTAGEOBJPROGRESS_ADDTOLINKEDLIST;
		break;
	}
	case eREADSTAGEOBJPROGRESS_ADDTOLINKEDLIST:
		this->stageObjPending->ptrToNextOfPrev = this->stageObjTail;
		*this->stageObjTail = this->stageObjPending;
		this->stageObjTail = &this->stageObjPending->next;
		this->stageObjPending = NULL;
		virtualFree(this->stageObjFileBuf);
		this->stageObjFileBuf = NULL;
		this->stageObjState = eREADSTAGEOBJPROGRESS_DONE;
		break;
	case eREADSTAGEOBJPROGRESS_DONE:
		this->stageObjPendingRead = FALSE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00038090
// Status: matching
// Frees the stage object file being read, then the one with the id from the list.
void FileManager::freeStageObj(UINT id) {
	if (this->stageObjPending != NULL) {
		if (this->stageObjPending->boxParts != NULL) { delete[] this->stageObjPending->boxParts; this->stageObjPending->boxParts = NULL; }
		if (this->stageObjPending->pathsAndChildren != NULL) { delete[] this->stageObjPending->pathsAndChildren; this->stageObjPending->pathsAndChildren = NULL; }
		if (this->stageObjPending->recordTables != NULL) { delete[] this->stageObjPending->recordTables; this->stageObjPending->recordTables = NULL; }
		if (this->stageObjPending->collisionTrees != NULL) { delete[] this->stageObjPending->collisionTrees; this->stageObjPending->collisionTrees = NULL; }
		if (this->stageObjPending->motions != NULL) { delete[] this->stageObjPending->motions; this->stageObjPending->motions = NULL; }
		if (this->stageObjPending->models != NULL) {
			for (UINT i = 0; i < this->stageObjPending->modelCount; i++) {
				if (this->stageObjPending->models[i] != NULL) delete this->stageObjPending->models[i];
			}
			delete[] this->stageObjPending->models;
			this->stageObjPending->models = NULL;
		}
		if (this->stageObjPending->partTextures != NULL) { delete[] this->stageObjPending->partTextures; this->stageObjPending->partTextures = NULL; }
		if (this->stageObjPending->textures2 != NULL) {
			for (UINT i = 0; i < this->stageObjPending->textures2Count; i++) g_textureSlots.ReleaseTexture(this->stageObjPending->textures2[i]);
			delete[] this->stageObjPending->textures2;
			this->stageObjPending->textures2 = NULL;
		}
		if (this->stageObjPending->textures1 != NULL) {
			for (UINT i = 0; i < this->stageObjPending->textures1Count; i++) g_textureSlots.ReleaseTexture(this->stageObjPending->textures1[i]);
			delete[] this->stageObjPending->textures1;
			this->stageObjPending->textures1 = NULL;
		}
		if (this->stageObjPending->bin != NULL) { VirtualFree(this->stageObjPending->bin, 0, MEM_RELEASE); this->stageObjPending->bin = NULL; }
		if (this->stageObjPending->device != NULL) this->stageObjPending->device->Release();
		delete this->stageObjPending;
		this->stageObjPending = NULL;
		if (this->stageObjFileBuf != NULL) { VirtualFree(this->stageObjFileBuf, 0, MEM_RELEASE); this->stageObjFileBuf = NULL; }
	}
	for (StageObjFile * file = this->stageObjList; file != NULL; file = file->next) {
		if (file->id != id) continue;
		if (file->boxParts != NULL) { delete[] file->boxParts; file->boxParts = NULL; }
		if (file->pathsAndChildren != NULL) { delete[] file->pathsAndChildren; file->pathsAndChildren = NULL; }
		if (file->recordTables != NULL) { delete[] file->recordTables; file->recordTables = NULL; }
		if (file->collisionTrees != NULL) { delete[] file->collisionTrees; file->collisionTrees = NULL; }
		if (file->motions != NULL) { delete[] file->motions; file->motions = NULL; }
		if (file->models != NULL) {
			for (UINT i = 0; i < file->modelCount; i++) {
				if (file->models[i] != NULL) delete file->models[i];
			}
			delete[] file->models;
			file->models = NULL;
		}
		if (file->partTextures != NULL) { delete[] file->partTextures; file->partTextures = NULL; }
		if (file->textures2 != NULL) {
			for (UINT i = 0; i < file->textures2Count; i++) g_textureSlots.ReleaseTexture(file->textures2[i]);
			delete[] file->textures2;
			file->textures2 = NULL;
		}
		if (file->textures1 != NULL) {
			for (UINT i = 0; i < file->textures1Count; i++) g_textureSlots.ReleaseTexture(file->textures1[i]);
			delete[] file->textures1;
			file->textures1 = NULL;
		}
		if (file->bin != NULL) { VirtualFree(file->bin, 0, MEM_RELEASE); file->bin = NULL; }
		if (file->device != NULL) file->device->Release();
		*file->ptrToNextOfPrev = file->next;
		if (file->next != NULL) file->next->ptrToNextOfPrev = file->ptrToNextOfPrev;
		else this->stageObjTail = file->ptrToNextOfPrev;
		delete file;
		return;
	}
}

// Address: 0x002313A8
char g_effectPathBuffer[260] = { 0 };

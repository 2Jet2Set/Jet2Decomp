/* JSRF Decompilation: JSRF/Files/MapStageLoaders.cpp
The map and stage files of FileManager: init, check, get, read and free.
*/
#include <string.h>
#include "MapStageLoaders.hpp"
#include "EffectAndStageObjFiles.hpp"
#include "../Core/CTextureSlots.hpp"

// Address: 0x000352D0
// Status: matching
// Frees both the partly loaded and the resident SprNorm resources.
void FileManager::freeSprNorm(UINT id) {
	if (this->sprNormPending != NULL) {
		if (this->sprNormPending->motions != NULL) { delete[] this->sprNormPending->motions; this->sprNormPending->motions = NULL; }
		if (this->sprNormPending->models != NULL) {
			for (UINT i = 0; i < this->sprNormPending->modelCount; i++) delete this->sprNormPending->models[i];
			delete[] this->sprNormPending->models; this->sprNormPending->models = NULL;
		}
		if (this->sprNormPending->partTextures != NULL) { delete[] this->sprNormPending->partTextures; this->sprNormPending->partTextures = NULL; }
		if (this->sprNormPending->textures != NULL) {
			for (UINT i = 0; i < this->sprNormPending->textureCount; i++) g_textureSlots.ReleaseTexture(this->sprNormPending->textures[i]);
			delete[] this->sprNormPending->textures; this->sprNormPending->textures = NULL;
		}
		if (this->sprNormPending->file != NULL) VirtualFree(this->sprNormPending->file, 0, MEM_RELEASE);
		if (this->sprNormPending->entryList != 0) ((CBufferEntryList *)this->sprNormPending->entryList)->Release();
		delete this->sprNormPending; this->sprNormPending = NULL;
		if (this->sprNormFileBuf != NULL) { VirtualFree(this->sprNormFileBuf, 0, MEM_RELEASE); this->sprNormFileBuf = NULL; }
	}
	if (this->sprNormLoaded != NULL) {
		if (this->sprNormLoaded->motions != NULL) { delete[] this->sprNormLoaded->motions; this->sprNormLoaded->motions = NULL; }
		if (this->sprNormLoaded->models != NULL) {
			for (UINT i = 0; i < this->sprNormLoaded->modelCount; i++) delete this->sprNormLoaded->models[i];
			delete[] this->sprNormLoaded->models; this->sprNormLoaded->models = NULL;
		}
		if (this->sprNormLoaded->partTextures != NULL) { delete[] this->sprNormLoaded->partTextures; this->sprNormLoaded->partTextures = NULL; }
		if (this->sprNormLoaded->textures != NULL) {
			for (UINT i = 0; i < this->sprNormLoaded->textureCount; i++) g_textureSlots.ReleaseTexture(this->sprNormLoaded->textures[i]);
			delete[] this->sprNormLoaded->textures; this->sprNormLoaded->textures = NULL;
		}
		if (this->sprNormLoaded->file != NULL) VirtualFree(this->sprNormLoaded->file, 0, MEM_RELEASE);
		if (this->sprNormLoaded->entryList != 0) ((CBufferEntryList *)this->sprNormLoaded->entryList)->Release();
		delete this->sprNormLoaded; this->sprNormLoaded = NULL;
	}
}

// The steps of readMap, in mapState. A section of the file takes three:
// START goes on to OPEN, which makes the table that FILL fills.
enum eREADMAPPROGRESS {
	eREADMAPPROGRESS_CHECKLOADED,
	eREADMAPPROGRESS_READBIN,
	eREADMAPPROGRESS_WAITBIN,
	eREADMAPPROGRESS_KEEPBIN,
	eREADMAPPROGRESS_STARTPARTTEXTURES,
	eREADMAPPROGRESS_OPENPARTTEXTURES,
	eREADMAPPROGRESS_FILLPARTTEXTURES,
	eREADMAPPROGRESS_STARTMOTIONS,
	eREADMAPPROGRESS_OPENMOTIONS,
	eREADMAPPROGRESS_FILLMOTIONS,
	eREADMAPPROGRESS_STARTTABLES,
	eREADMAPPROGRESS_OPENTABLES,
	eREADMAPPROGRESS_FILLTABLES,
	eREADMAPPROGRESS_READDAT,
	eREADMAPPROGRESS_WAITDAT,
	eREADMAPPROGRESS_STARTTEXTURES     = 0x10,
	eREADMAPPROGRESS_OPENTEXTURES,
	eREADMAPPROGRESS_FILLTEXTURES,
	eREADMAPPROGRESS_STARTMODELS,
	eREADMAPPROGRESS_OPENMODELS,
	eREADMAPPROGRESS_FILLMODELS,
	eREADMAPPROGRESS_ADDTOLINKEDLIST,
	eREADMAPPROGRESS_DONE
};

// Address: 0x00035560
// Status: matching
// Queues the map for an id.
BOOL FileManager::initMap(UINT id) {
	this->mapState = eREADMAPPROGRESS_CHECKLOADED; this->mapReadPending = TRUE; this->mapId = id;
	return TRUE;
}

// Address: 0x00035590
// Status: matching
BOOL FileManager::checkMap(UINT id) {
	for (MapRecord * p = this->mapList; p != NULL; p = p->next) if (p->id == id) return TRUE;
	return FALSE;
}

// Address: 0x000355C0
// Status: matching
void * FileManager::getMap(UINT id, UINT y, UINT z) {
	for (MapRecord * p = this->mapList; p != NULL; p = p->next) {
		if (p->id == id) switch (y) {
		case eMAPDATA_TEXTURE: return (void *)p->textures[z];
		case eMAPDATA_MODEL: return p->models[z];
		case eMAPDATA_MOTION: return p->motions[z];
		case eMAPDATA_TABLE: return p->tables[z];
		}
	}
	return NULL;
}

// Address: 0x00035640
// Status: matching
// Reads a map (D:\Media\Disp\map\stageNN.bin and .dat), one step a call: part textures, motions and tables
// from the .bin, textures and models from the .dat. A step that opens a section falls through to the one that
// reads it.
BOOL FileManager::readMap() {
	char binPath[256];
	char datPath[256];
	FileSection * section;
	FileSectionEntry * entry;
	switch (this->mapState) {
	case eREADMAPPROGRESS_CHECKLOADED:
		for (MapRecord * p = this->mapList; p != NULL; p = p->next) {
			if (p->id == this->mapId) {
				this->mapState = eREADMAPPROGRESS_DONE;
				return FALSE;
			}
		}
		this->mapPending = new MapRecord;
		memset(this->mapPending, 0, sizeof(MapRecord));
		this->mapPending->id = this->mapId;
		this->mapState = eREADMAPPROGRESS_READBIN;
		break;
	case eREADMAPPROGRESS_READBIN:
		wsprintf(binPath, "D:\\Media\\Disp\\map\\stage%02d.bin", this->mapPending->id);
		if (BeginReadFromPath(binPath, (void **)&this->mapFile)) {
			this->mapState = eREADMAPPROGRESS_WAITBIN;
		}
		break;
	case eREADMAPPROGRESS_WAITBIN:
		if (FinishRead()) {
			RelocateSection(this->mapFile);
			this->mapNextSection = &this->mapFile->first;
			this->mapState = eREADMAPPROGRESS_STARTPARTTEXTURES;
		}
		break;
	case eREADMAPPROGRESS_STARTPARTTEXTURES:
		this->unused_0x1694 = 0;
		this->mapState = eREADMAPPROGRESS_OPENPARTTEXTURES;
	case eREADMAPPROGRESS_OPENPARTTEXTURES:
		this->mapSection = (FileSection *)this->mapNextSection->offset;
		this->mapNextSection = (FileSectionEntry *)this->mapNextSection->next;
		RelocateSection(this->mapSection);
		entry = &this->mapSection->first;
		section = this->mapSection;
		this->mapCurrentSection = section;
		this->mapPending->partTextures = new UINT *[section->count];
		this->mapState = eREADMAPPROGRESS_FILLPARTTEXTURES;
	case eREADMAPPROGRESS_FILLPARTTEXTURES:
		for (UINT i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->mapPending->partTextures[i] = (UINT *)entry->offset;
			} else {
				this->mapPending->partTextures[i] = NULL;
			}
			this->mapPending->partTexturesCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->mapState = eREADMAPPROGRESS_STARTMOTIONS;
		break;
	case eREADMAPPROGRESS_STARTMOTIONS:
		this->mapState = eREADMAPPROGRESS_OPENMOTIONS;
	case eREADMAPPROGRESS_OPENMOTIONS:
		this->mapSection = (FileSection *)this->mapNextSection->offset;
		this->mapNextSection = (FileSectionEntry *)this->mapNextSection->next;
		RelocateSection(this->mapSection);
		entry = &this->mapSection->first;
		section = this->mapSection;
		this->mapCurrentSection = section;
		this->mapPending->motions = new Motion *[section->count];
		this->mapState = eREADMAPPROGRESS_FILLMOTIONS;
	case eREADMAPPROGRESS_FILLMOTIONS:
		for (UINT i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->mapPending->motions[i] = (Motion *)entry->offset;
				RelocateMotion(this->mapPending->motions[i]);
			} else {
				this->mapPending->motions[i] = NULL;
			}
			this->mapPending->motionCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->mapState = eREADMAPPROGRESS_STARTTABLES;
		break;
	case eREADMAPPROGRESS_STARTTABLES:
		this->mapState = eREADMAPPROGRESS_OPENTABLES;
	case eREADMAPPROGRESS_OPENTABLES:
		this->mapSection = (FileSection *)this->mapNextSection->offset;
		this->mapNextSection = (FileSectionEntry *)this->mapNextSection->next;
		RelocateSection(this->mapSection);
		entry = &this->mapSection->first;
		section = this->mapSection;
		this->mapCurrentSection = section;
		this->mapPending->tables = new void *[section->count];
		this->mapState = eREADMAPPROGRESS_FILLTABLES;
	case eREADMAPPROGRESS_FILLTABLES:
		for (UINT i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->mapPending->tables[i] = (void *)entry->offset;
			} else {
				this->mapPending->tables[i] = NULL;
			}
			this->mapPending->tableCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->mapState = eREADMAPPROGRESS_KEEPBIN;
		break;
	case eREADMAPPROGRESS_KEEPBIN:
		this->mapPending->file = this->mapFile;
		this->mapFile = NULL;
		this->mapState = eREADMAPPROGRESS_READDAT;
	case eREADMAPPROGRESS_READDAT:
		wsprintf(datPath, "D:\\Media\\Disp\\map\\stage%02d.dat", this->mapPending->id);
		if (BeginReadFromPath(datPath, (void **)&this->mapFile)) {
			this->mapState = eREADMAPPROGRESS_WAITDAT;
		}
		break;
	case eREADMAPPROGRESS_WAITDAT:
		if (FinishRead()) {
			RelocateSection(this->mapFile);
			this->mapNextSection = &this->mapFile->first;
			this->mapState = eREADMAPPROGRESS_STARTTEXTURES;
		}
		break;
	case eREADMAPPROGRESS_STARTTEXTURES:
		this->unused_0x1694 = 0;
		this->mapState = eREADMAPPROGRESS_OPENTEXTURES;
	case eREADMAPPROGRESS_OPENTEXTURES:
		this->mapSection = (FileSection *)this->mapNextSection->offset;
		this->mapNextSection = (FileSectionEntry *)this->mapNextSection->next;
		RelocateSection(this->mapSection);
		entry = &this->mapSection->first;
		section = this->mapSection;
		this->mapCurrentSection = section;
		this->mapPending->textures = new DWORD[section->count];
		this->mapState = eREADMAPPROGRESS_FILLTEXTURES;
	case eREADMAPPROGRESS_FILLTEXTURES:
		for (UINT i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				this->mapPending->textures[i] = g_textureSlots.ParseTexture((void *)entry->offset);
			} else {
				this->mapPending->textures[i] = 0;
			}
			this->mapPending->textureCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->mapState = eREADMAPPROGRESS_STARTMODELS;
		break;
	case eREADMAPPROGRESS_STARTMODELS:
		this->unused_0x1694 = 0;
		this->mapState = eREADMAPPROGRESS_OPENMODELS;
	case eREADMAPPROGRESS_OPENMODELS:
		this->mapSection = (FileSection *)this->mapNextSection->offset;
		this->mapNextSection = (FileSectionEntry *)this->mapNextSection->next;
		RelocateSection(this->mapSection);
		this->mapCurrentSection = this->mapSection;
		section = this->mapSection;
		entry = &section->first;
		this->mapPending->models = new CModel *[section->count];
		this->mapState = eREADMAPPROGRESS_FILLMODELS;
	case eREADMAPPROGRESS_FILLMODELS:
		for (UINT i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				ModelNode * nodes = (ModelNode *)(entry->offset + 0x10);
				RelocateModel((FileSection *)entry->offset, nodes);
				this->mapPending->models[i] = new CModel;
				if (this->mapPending->id != 0) {
					this->mapPending->models[i]->Create(g_pMGameGLInterface, g_drawFactory, nodes);
				} else {
					// models 1 to 7, 0xE, 0xF, 0x12, 0x13 and 0x16 of map 0 go without the flag
					switch (i - 1) {
					case 0: case 1: case 2: case 3: case 4: case 5: case 6:
					case 0xD: case 0xE: case 0x11: case 0x12: case 0x15:
						break;
					default:
						SET_MODEL_FLAG(this->mapPending->models[i], eMODELFLAG_PLAINSHADERS, TRUE);
					}
					this->mapPending->models[i]->Create(g_pMGameGLInterface, g_drawFactory, nodes);
				}
				this->mapPending->models[i]->partTextures = this->mapPending->partTextures[i];
			} else {
				this->mapPending->models[i] = NULL;
			}
			this->mapPending->modelCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		this->mapState = eREADMAPPROGRESS_ADDTOLINKEDLIST;
		break;
	case eREADMAPPROGRESS_ADDTOLINKEDLIST:
		this->mapPending->prevNext = this->mapTail;
		*this->mapTail = this->mapPending;
		this->mapTail = &this->mapPending->next;
		this->mapPending = NULL;
		virtualFree(this->mapFile);
		this->mapFile = NULL;
		this->mapState = eREADMAPPROGRESS_DONE;
		break;
	case eREADMAPPROGRESS_DONE:
		this->mapReadPending = FALSE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x00035DC0
// Status: matching
// Discards a partial map and unlinks the requested resident map.
void FileManager::freeMap(UINT id) {
	if (this->mapPending != NULL) {
		if (this->mapPending->tables != NULL) { delete[] this->mapPending->tables; this->mapPending->tables = NULL; }
		if (this->mapPending->motions != NULL) { delete[] this->mapPending->motions; this->mapPending->motions = NULL; }
		if (this->mapPending->models != NULL) {
			for (UINT i = 0; i < this->mapPending->modelCount; i++) delete this->mapPending->models[i];
			delete[] this->mapPending->models; this->mapPending->models = NULL;
		}
		if (this->mapPending->partTextures != NULL) { delete[] this->mapPending->partTextures; this->mapPending->partTextures = NULL; }
		if (this->mapPending->textures != NULL) {
			for (UINT i = 0; i < this->mapPending->textureCount; i++) g_textureSlots.ReleaseTexture(this->mapPending->textures[i]);
			delete[] this->mapPending->textures; this->mapPending->textures = NULL;
		}
		if (this->mapPending->file != NULL) { VirtualFree(this->mapPending->file, 0, MEM_RELEASE); this->mapPending->file = NULL; }
		delete this->mapPending; this->mapPending = NULL;
		if (this->mapFile != NULL) { VirtualFree(this->mapFile, 0, MEM_RELEASE); this->mapFile = NULL; }
	}
	for (MapRecord * p = this->mapList; p != NULL; p = p->next) {
		if (p->id != id) continue;
		if (p->tables != NULL) { delete[] p->tables; p->tables = NULL; }
		if (p->motions != NULL) { delete[] p->motions; p->motions = NULL; }
		if (p->models != NULL) {
			for (UINT i = 0; i < p->modelCount; i++) delete p->models[i];
			delete[] p->models; p->models = NULL;
		}
		if (p->partTextures != NULL) { delete[] p->partTextures; p->partTextures = NULL; }
		if (p->textures != NULL) {
			for (UINT i = 0; i < p->textureCount; i++) g_textureSlots.ReleaseTexture(p->textures[i]);
			delete[] p->textures; p->textures = NULL;
		}
		if (p->file != NULL) { VirtualFree(p->file, 0, MEM_RELEASE); p->file = NULL; }
		*p->prevNext = p->next;
		if (p->next != NULL) p->next->prevNext = p->prevNext;
		else this->mapTail = p->prevNext;
		delete p; return;
	}
}

// The steps of readStage1, in stgBinLoadState
enum eREADSTAGE1PROGRESS {
	eREADSTAGE1PROGRESS_READBIN,
	eREADSTAGE1PROGRESS_PARSEBIN,
	eREADSTAGE1PROGRESS_READMOTIONS,
	eREADSTAGE1PROGRESS_PARSEMOTIONS,
	eREADSTAGE1PROGRESS_READEXTRAMODELS,
	eREADSTAGE1PROGRESS_PARSEEXTRAMODELS,
	eREADSTAGE1PROGRESS_READMODELSET,
	eREADSTAGE1PROGRESS_PARSEMODELSET,
	eREADSTAGE1PROGRESS_DONE
};

// Address: 0x00036050
// Status: matching
// Starts a new stage, rejecting an id already on the resident list.
BOOL FileManager::initStage1(UINT stageId) {
	for (StagePtrs * p = this->stages; p; p = p->next) if (p->stageId == stageId) return FALSE;
	this->stgBinLoadState = eREADSTAGE1PROGRESS_READBIN; this->stageId = stageId;
	StagePtrs * entry = new StagePtrs;
	this->stagePending = entry;
	memset(entry, 0, sizeof(StagePtrs));
	return TRUE;
}

// Address: 0x000360B0
// Status: matching
BOOL FileManager::checkStage1(UINT stageId) {
	for (StagePtrs * p = this->stages; p != NULL; p = p->next) if (p->stageId == stageId) return TRUE;
	return FALSE;
}

// Address: 0x000360E0
// Status: matching
StageBin * FileManager::getStage1(UINT stageId, UINT y, UINT z) {
	for (StagePtrs * p = this->stages; p != NULL; p = p->next) if (p->stageId == stageId) return p->stageBin;
	return NULL;
}

// The steps of readStage2, in stgBinLoadState
enum eREADSTAGE2PROGRESS {
	eREADSTAGE2PROGRESS_READMODELSET,
	eREADSTAGE2PROGRESS_PARSEMODELSET,
	eREADSTAGE2PROGRESS_DONE
};

// Address: 0x00036110
// Status: matching
// Begins the remaining groups of an already resident stage.
BOOL FileManager::initStage2(UINT stageId) {
	for (StagePtrs * p = this->stages; p != NULL; p = p->next) {
		if (p->stageId == stageId) {
			if (p->stageBin->IsGroupLoaded(1)) return FALSE;
			this->stgBinLoadState = eREADSTAGE2PROGRESS_READMODELSET; this->stageId = stageId;
			this->stageNextModelSet = p->stageBin->fileBuf->modelSetStarts[1];
			this->stageModelSetEnd = p->stageBin->fileBuf->modelSetStarts[2]; this->stagePending = p;
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x00036190
// Status: matching
BOOL FileManager::checkStage2(UINT stageId) {
	for (StagePtrs * p = this->stages; p != NULL; p = p->next) if (p->stageId == stageId) return p->stageBin->IsGroupLoaded(1);
	return FALSE;
}

// Address: 0x000361C0
// Status: matching
BOOL FileManager::getStage2(UINT stageId, UINT y, UINT z) { return FALSE; }

// Address: 0x000361D0
// Status: matching
void FileManager::freeStage2(UINT id) {
	for (StagePtrs * p = this->stages; p != NULL; p = p->next) if (p->stageId == id) {
		if (p->stageBin == NULL) return;
		p->stageBin->ReleaseGroup(1); return;
	}
}

// Address: 0x00036210
// Status: matching
// The path of a file of the stage. A stage of major 4 or with a minor above 5 is a custom one.
void FileManager::makeStagePath(char * dst, char * suffix) {
	UINT id = this->stageId;
	UINT major = (id >> 16) % 10;
	UINT minor = (id & 0xFFFF) % 10;
	if (major != 4 && minor < 6) wsprintf(dst, "D:\\Media\\Stage\\Stg%1d%1d_%s", major, minor, suffix);
	else wsprintf(dst, "A:\\Media\\Stage\\Custom\\Stg%1d%1d_%s", major, minor, suffix);
}

// Address: 0x00036280
// Status: matching
// Reads a stage: the .bin and the motions of the backdrop (t.bin), which are kept, the extra models (t.dat),
// then the model sets of the first group, one file each. A step that succeeds falls through to the next.
BOOL FileManager::readStage1() {
	char path[260];
	switch (this->stgBinLoadState) {
	case eREADSTAGE1PROGRESS_READBIN:
		makeStagePath(path, ".bin");
		if (!BeginReadFromPath(path, &this->stagePending->stageBinFileBuf)) break;
		this->stgBinLoadState = eREADSTAGE1PROGRESS_PARSEBIN;
	case eREADSTAGE1PROGRESS_PARSEBIN:
		if (!FinishRead()) break;
		this->stagePending->stageBin = new StageBin(this->stagePending->stageBinFileBuf);
		this->stgBinLoadState = eREADSTAGE1PROGRESS_READMOTIONS;
	case eREADSTAGE1PROGRESS_READMOTIONS:
		makeStagePath(path, "t.bin");
		if (!BeginReadFromPath(path, (void **)&this->stageFileBuf)) break;
		this->stgBinLoadState = eREADSTAGE1PROGRESS_PARSEMOTIONS;
	case eREADSTAGE1PROGRESS_PARSEMOTIONS:
		if (!FinishRead()) break;
		this->stagePending->stageBin->KeepBackdropMotions(this->stageFileBuf);
		this->stageFileBuf = NULL; this->stgBinLoadState = eREADSTAGE1PROGRESS_READEXTRAMODELS;
	case eREADSTAGE1PROGRESS_READEXTRAMODELS:
		makeStagePath(path, "t.dat");
		if (!BeginReadFromPath(path, (void **)&this->stageFileBuf)) break;
		this->stgBinLoadState = eREADSTAGE1PROGRESS_PARSEEXTRAMODELS;
	case eREADSTAGE1PROGRESS_PARSEEXTRAMODELS:
		if (!FinishRead()) break;
		this->stagePending->stageBin->LoadExtraModels(this->stageFileBuf);
		VirtualFree(this->stageFileBuf, 0, MEM_RELEASE); this->stageFileBuf = NULL;
		this->stgBinLoadState = eREADSTAGE1PROGRESS_READMODELSET;
		this->stageNextModelSet = this->stagePending->stageBin->fileBuf->modelSetStarts[0];
		this->stageModelSetEnd = this->stagePending->stageBin->fileBuf->modelSetStarts[1];
	case eREADSTAGE1PROGRESS_READMODELSET:
		if (this->stageNextModelSet < this->stageModelSetEnd) {
			makeStagePath(path, ""); wsprintf(path, "%s%02d.dat", path, this->stageNextModelSet);
			if (!BeginReadFromPath(path, (void **)&this->stageFileBuf)) break;
			this->stgBinLoadState = eREADSTAGE1PROGRESS_PARSEMODELSET;
		} else goto done;
	case eREADSTAGE1PROGRESS_PARSEMODELSET:
		if (FinishRead()) {
			this->stagePending->stageBin->LoadModelSet(this->stageNextModelSet, (UINT *)this->stageFileBuf);
			VirtualFree(this->stageFileBuf, 0, MEM_RELEASE); this->stageFileBuf = NULL;
			this->stageNextModelSet++; this->stgBinLoadState = eREADSTAGE1PROGRESS_READMODELSET;
		}
		break;
	case eREADSTAGE1PROGRESS_DONE: return TRUE;
	}
	return FALSE;
done:
	this->stagePending->prevNext = this->stagesTail; *this->stagesTail = this->stagePending;
	this->stagesTail = &this->stagePending->next; this->stagePending->stageId = this->stageId;
	this->stagePending = NULL; this->stgBinLoadState = eREADSTAGE1PROGRESS_DONE; return TRUE;
}

// Address: 0x000365C0
// Status: matching
// path is the id of the stage; only its value is compared.
void FileManager::freeStage1(char * path) {
	for (StagePtrs * p = this->stages; p != NULL; p = p->next) {
		if (p->stageId != (UINT)path) continue;
		delete p->stageBin;
		if (p->stageBinFileBuf != NULL) VirtualFree(p->stageBinFileBuf, 0, MEM_RELEASE);
		*p->prevNext = p->next;
		if (p->next != NULL) p->next->prevNext = p->prevNext;
		else this->stagesTail = p->prevNext;
		delete p; return;
	}
}

// Address: 0x00036640
// Status: matching
// Reads only the deferred groups of an existing stage.
BOOL FileManager::readStage2() {
	char path[260];
	switch (this->stgBinLoadState) {
	case eREADSTAGE2PROGRESS_READMODELSET:
		if (this->stageNextModelSet < this->stageModelSetEnd) {
			makeStagePath(path, ""); wsprintf(path, "%s%02d.dat", path, this->stageNextModelSet);
			if (!BeginReadFromPath(path, (void **)&this->stageFileBuf)) return FALSE;
			this->stgBinLoadState = eREADSTAGE2PROGRESS_PARSEMODELSET;
		} else goto done;
	case eREADSTAGE2PROGRESS_PARSEMODELSET:
		if (FinishRead()) {
			this->stagePending->stageBin->LoadModelSet(this->stageNextModelSet, (UINT *)this->stageFileBuf);
			VirtualFree(this->stageFileBuf, 0, MEM_RELEASE); this->stageFileBuf = NULL;
			this->stageNextModelSet++; this->stgBinLoadState = eREADSTAGE2PROGRESS_READMODELSET;
		}
		break;
	case eREADSTAGE2PROGRESS_DONE: return TRUE;
	}
	return FALSE;
done:
	this->stagePending = NULL; this->stgBinLoadState = eREADSTAGE2PROGRESS_DONE; return TRUE;
}

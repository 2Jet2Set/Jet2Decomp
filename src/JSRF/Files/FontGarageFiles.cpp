/* JSRF Decompilation: JSRF/Files/FontGarageFiles.cpp
The font and garage files of FileManager, with the paths of the fonts.
*/
#include <string.h>
#include "FileTypeReaders.hpp"
#include "../Event/ActSequence.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x001EDE3C
char * g_fontFileNames[1] = {
	"D:\\Media\\Font\\jetfont.dat"
};

// The steps of readFont, in FontReader::state
enum eREADFONTPROGRESS {
	eREADFONTPROGRESS_STARTTEXTURES,
	eREADFONTPROGRESS_READTEXTURES,
	eREADFONTPROGRESS_PARSETEXTURES,
	eREADFONTPROGRESS_STARTSOUND,
	eREADFONTPROGRESS_READSOUND,
	eREADFONTPROGRESS_PARSESOUND,
	eREADFONTPROGRESS_DONE
};

// Address: 0x0002BFB0
// Status: matching
BOOL FileManager::initFont(UINT id) {
	if (this->fonts.loaded != FALSE) {
		this->fonts.freshLoad = 0;
		this->fonts.state = eREADFONTPROGRESS_DONE;
	} else {
		this->fonts.state = eREADFONTPROGRESS_STARTTEXTURES;
		this->fonts.soundLoaded = FALSE;
		this->fonts.freshLoad = 1;
	}
	return TRUE;
}

// Address: 0x0002BFF0
// Status: matching
// Whether the font textures are loaded.
BOOL FileManager::checkFont(UINT id) {
	if (this->fonts.loaded) {
		if (id < 6) {   // a test without effect: both arms return TRUE
			return TRUE;
		}
		return TRUE;
	}
	return FALSE;
}

// Address: 0x0002C010
// Status: matching
DWORD FileManager::getFont(UINT id, UINT y, UINT z) {
	if (this->fonts.loaded && id < 6) return this->fonts.textures[id];
	return 0;
}

// Address: 0x0002C040
// Status: matching
// Reads the six font textures, then the sound bank 8.
BOOL FileManager::readFont() {
	switch (this->fonts.state) {
	case eREADFONTPROGRESS_STARTTEXTURES:
		this->fonts.index = 0;
		this->fonts.state = eREADFONTPROGRESS_READTEXTURES;
	case eREADFONTPROGRESS_READTEXTURES:
		if (!this->BeginReadFromPath(g_fontFileNames[this->fonts.index], &this->fonts.file)) break;
		this->fonts.state = eREADFONTPROGRESS_PARSETEXTURES;
	case eREADFONTPROGRESS_PARSETEXTURES:
		if (this->FinishRead()) {
			RelocateSection((FileSection *)this->fonts.file);
			FileSectionEntry * entry = &((FileSection *)this->fonts.file)->first;
			DWORD * out = this->fonts.textures;
			for (int n = 6; n != 0; n--) {
				*out = g_textureSlots.ParseTexture((void *)entry->offset);
				entry = (FileSectionEntry *)entry->next;
				out++;
			}
			VirtualFree(this->fonts.file, 0, MEM_RELEASE);
			this->fonts.file = NULL;
			this->fonts.index++;
			this->fonts.state = eREADFONTPROGRESS_STARTSOUND;
		}
		break;
	case eREADFONTPROGRESS_STARTSOUND:
		this->fonts.state = eREADFONTPROGRESS_READSOUND;
	case eREADFONTPROGRESS_READSOUND:
		if (this->BeginReadFromPath(makeSoundEffectFilepath(eSFXFILE_SYS), &this->fonts.file)) {
			this->fonts.state = eREADFONTPROGRESS_PARSESOUND;
			return FALSE;
		}
		break;
	case eREADFONTPROGRESS_PARSESOUND:
		if (this->FinishRead()) {
			AddWavInfo(eSFXFILE_SYS, this->fonts.file);
			virtualFree(this->fonts.file);
			this->fonts.state = eREADFONTPROGRESS_DONE;
			this->fonts.file = NULL;
			this->fonts.soundLoaded = TRUE;
			return FALSE;
		}
		break;
	case eREADFONTPROGRESS_DONE:
		this->fonts.loaded = TRUE;
		return TRUE;
	}
	return FALSE;
}

// Address: 0x0002C1D0
// Status: matching

void FileManager::freeFont(UINT id) {
	if (this->fonts.file != NULL) {
		VirtualFree(this->fonts.file, 0, MEM_RELEASE);
		this->fonts.file = NULL;
		if (this->fonts.soundLoaded) {
			ReleaseWavInfo(eSFXFILE_SYS);
			this->fonts.soundLoaded = FALSE;
		}
	}
	if (this->fonts.loaded) {
		DWORD * texture = this->fonts.textures;
		for (int n = 6; n != 0; n--) {
			if (*texture != 0) g_textureSlots.ReleaseTexture(*texture);
			texture++;
		}
		this->fonts.loaded = FALSE;
		ReleaseWavInfo(eSFXFILE_SYS);
	}
}

// The steps of readGarage, in GarageReader::state. A section of the file takes three:
// START goes on to OPEN, which makes the table that FILL fills.
enum eREADGARAGEPROGRESS {
	eREADGARAGEPROGRESS_CHECKLOADED,
	eREADGARAGEPROGRESS_READBIN,
	eREADGARAGEPROGRESS_WAITBIN,
	eREADGARAGEPROGRESS_KEEPBIN,
	eREADGARAGEPROGRESS_STARTPARTTEXTURES,
	eREADGARAGEPROGRESS_OPENPARTTEXTURES,
	eREADGARAGEPROGRESS_FILLPARTTEXTURES,
	eREADGARAGEPROGRESS_STARTANIMATIONS,
	eREADGARAGEPROGRESS_OPENANIMATIONS,
	eREADGARAGEPROGRESS_FILLANIMATIONS,
	eREADGARAGEPROGRESS_STARTTABLES,
	eREADGARAGEPROGRESS_OPENTABLES,
	eREADGARAGEPROGRESS_FILLTABLES,
	eREADGARAGEPROGRESS_READDAT,
	eREADGARAGEPROGRESS_WAITDAT,
	eREADGARAGEPROGRESS_STARTTEXTURES1    = 0x10,
	eREADGARAGEPROGRESS_OPENTEXTURES1,
	eREADGARAGEPROGRESS_FILLTEXTURES1,
	eREADGARAGEPROGRESS_STARTTEXTURES2,
	eREADGARAGEPROGRESS_OPENTEXTURES2,
	eREADGARAGEPROGRESS_FILLTEXTURES2,
	eREADGARAGEPROGRESS_STARTMODELS,
	eREADGARAGEPROGRESS_OPENMODELS,
	eREADGARAGEPROGRESS_FILLMODELS,
	eREADGARAGEPROGRESS_STARTSOUND,
	eREADGARAGEPROGRESS_READSOUND,
	eREADGARAGEPROGRESS_PARSESOUND,
	eREADGARAGEPROGRESS_ADDTOLINKEDLIST   = 0x1E,
	eREADGARAGEPROGRESS_DONE
};

// Address: 0x0002C270
// Status: matching
BOOL FileManager::initGarage(UINT id) {
	this->garages.state = eREADGARAGEPROGRESS_CHECKLOADED;
	this->garages.pending = TRUE;
	this->garages.id = id;
	return TRUE;
}

// Address: 0x0002C2A0
// Status: matching
BOOL FileManager::checkGarage(UINT id) {
	GarageRecord * obj = this->garages.list;
	if (this->garages.pending == FALSE) {
		for (; obj != NULL; obj = obj->next) {
			if (obj->id == id) return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x0002C2D0
// Status: matching
void * FileManager::getGarage(UINT id, UINT y, UINT z) {
	for (GarageRecord * obj = this->garages.list; obj != NULL; obj = obj->next) {
		if (obj->id == id) {
			switch (y) {
			case eGARAGEDATA_TEXTURE1: return (void *)obj->textures1[z];
			case eGARAGEDATA_TEXTURE2: return (void *)obj->textures2[z];
			case eGARAGEDATA_MODEL: return obj->models[z];
			case eGARAGEDATA_MOTION: return obj->animations[z];
			case eGARAGEDATA_TABLE: return obj->tables[z];
			}
		}
	}
	return NULL;
}

// Address: 0x0002C360
// Status: matching
// Reads the garage's .bin (three tables) and .dat (two sections of textures and the models), one step a call.
// As in readCarObj, a section's loop always ends in the call that opens it.
BOOL FileManager::readGarage() {
	GarageReader & reader = this->garages;
	char binPath[256];
	char datPath[256];
	FileSection * section;
	FileSectionEntry * entry;
	ModelNode * data;
	UINT i;
	eLANGUAGE language;
	GarageRecord * obj;
	switch (reader.state) {
	case eREADGARAGEPROGRESS_CHECKLOADED:
		for (obj = reader.list; obj != NULL; obj = obj->next) {
			if (obj->id == reader.id) {
				reader.state = eREADGARAGEPROGRESS_DONE;
				return FALSE;
			}
		}
		reader.cur = new GarageRecord;
		memset(reader.cur, 0, sizeof(GarageRecord));
		reader.cur->id = reader.id;
		reader.state = eREADGARAGEPROGRESS_READBIN;
		break;
	case eREADGARAGEPROGRESS_READBIN:
		language = g_Language.Get();
		wsprintf(binPath, "D:\\Media\\Garage\\Garage%1d%1d.bin", language, reader.cur->id);
		if (this->BeginReadFromPath(binPath, (void **)&reader.file)) reader.state = eREADGARAGEPROGRESS_WAITBIN;
		break;
	case eREADGARAGEPROGRESS_WAITBIN:
		if (this->FinishRead()) {
			RelocateSection(reader.file);
			reader.entry = &reader.file->first;
			reader.state = eREADGARAGEPROGRESS_STARTPARTTEXTURES;
		}
		break;
	case eREADGARAGEPROGRESS_STARTPARTTEXTURES:
		reader.state = eREADGARAGEPROGRESS_OPENPARTTEXTURES;
	case eREADGARAGEPROGRESS_OPENPARTTEXTURES:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->partTextures = new UINT *[section->count];
		reader.state = eREADGARAGEPROGRESS_FILLPARTTEXTURES;
	case eREADGARAGEPROGRESS_FILLPARTTEXTURES:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->partTextures[i] = (UINT *)entry->offset;
			} else {
				reader.cur->partTextures[i] = NULL;
			}
			reader.cur->partTexturesCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADGARAGEPROGRESS_STARTANIMATIONS;
		break;
	case eREADGARAGEPROGRESS_STARTANIMATIONS:
		reader.state = eREADGARAGEPROGRESS_OPENANIMATIONS;
	case eREADGARAGEPROGRESS_OPENANIMATIONS:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->animations = new Motion *[section->count];
		reader.state = eREADGARAGEPROGRESS_FILLANIMATIONS;
	case eREADGARAGEPROGRESS_FILLANIMATIONS:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->animations[i] = (Motion *)entry->offset;
				RelocateMotion(reader.cur->animations[i]);
			} else {
				reader.cur->animations[i] = NULL;
			}
			reader.cur->animationCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADGARAGEPROGRESS_STARTTABLES;
		break;
	case eREADGARAGEPROGRESS_STARTTABLES:
		reader.state = eREADGARAGEPROGRESS_OPENTABLES;
	case eREADGARAGEPROGRESS_OPENTABLES:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->tables = new void *[section->count];
		reader.state = eREADGARAGEPROGRESS_FILLTABLES;
	case eREADGARAGEPROGRESS_FILLTABLES:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->tables[i] = (void *)entry->offset;
			} else {
				reader.cur->tables[i] = NULL;
			}
			reader.cur->tableCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADGARAGEPROGRESS_KEEPBIN;
		break;
	case eREADGARAGEPROGRESS_KEEPBIN:
		reader.cur->file = reader.file;
		reader.file = NULL;
		reader.state = eREADGARAGEPROGRESS_READDAT;
		break;
	case eREADGARAGEPROGRESS_READDAT:
		language = g_Language.Get();
		wsprintf(datPath, "D:\\Media\\Garage\\Garage%1d%1d.dat", language, reader.cur->id);
		if (this->BeginReadFromPath(datPath, (void **)&reader.file)) reader.state = eREADGARAGEPROGRESS_WAITDAT;
		break;
	case eREADGARAGEPROGRESS_WAITDAT:
		if (this->FinishRead()) {
			RelocateSection(reader.file);
			reader.entry = &reader.file->first;
			reader.state = eREADGARAGEPROGRESS_STARTTEXTURES1;
		}
		break;
	case eREADGARAGEPROGRESS_STARTTEXTURES1:
		reader.state = eREADGARAGEPROGRESS_OPENTEXTURES1;
	case eREADGARAGEPROGRESS_OPENTEXTURES1:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		entry = &(section = reader.section)->first;
		reader.cur->textures1 = new DWORD[section->count];
		reader.state = eREADGARAGEPROGRESS_FILLTEXTURES1;
	case eREADGARAGEPROGRESS_FILLTEXTURES1:
		for (i = 0; i < section->count; i++) {
			reader.cur->textures1[i] = g_textureSlots.ParseTexture((void *)entry->offset);
			reader.cur->textures1Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADGARAGEPROGRESS_STARTTEXTURES2;
		break;
	case eREADGARAGEPROGRESS_STARTTEXTURES2:
		reader.state = eREADGARAGEPROGRESS_OPENTEXTURES2;
	case eREADGARAGEPROGRESS_OPENTEXTURES2:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		section = reader.section;
		entry = &section->first;
		reader.cur->textures2 = new DWORD[section->count];
		reader.state = eREADGARAGEPROGRESS_FILLTEXTURES2;
	case eREADGARAGEPROGRESS_FILLTEXTURES2:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				reader.cur->textures2[i] = g_textureSlots.ParseTexture((void *)entry->offset);
			} else {
				reader.cur->textures2[i] = 0;
			}
			reader.cur->textures2Count++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADGARAGEPROGRESS_STARTMODELS;
		break;
	case eREADGARAGEPROGRESS_STARTMODELS:
		reader.state = eREADGARAGEPROGRESS_OPENMODELS;
	case eREADGARAGEPROGRESS_OPENMODELS:
		reader.section = (FileSection *)reader.entry->offset;
		reader.entry = (FileSectionEntry *)reader.entry->next;
		RelocateSection(reader.section);
		section = reader.section;
		entry = &section->first;
		reader.cur->models = new CModel *[section->count];
		reader.state = eREADGARAGEPROGRESS_FILLMODELS;
	case eREADGARAGEPROGRESS_FILLMODELS:
		for (i = 0; i < section->count; i++) {
			if (entry->size != 0) {
				data = (ModelNode *)(entry->offset + 0x10);
				RelocateModel((FileSection *)entry->offset, data);
				reader.cur->models[i] = new CModel;
				switch (reader.cur->id) {
				case 1:
					switch (i) {
					case 3: case 4: case 5: case 6: case 8: case 9:
						SET_MODEL_FLAG(reader.cur->models[i], eMODELFLAG_PLAINSHADERS, TRUE);
					}
					break;
				case 0:
					switch (i) {
					case 0x13: case 0x15: case 0x17: case 0x19:
					case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C:
					case 0x44: case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
					case 0x4C: case 0x4D: case 0x50: case 0x51:
						SET_MODEL_FLAG(reader.cur->models[i], eMODELFLAG_PLAINSHADERS, TRUE);
					}
					break;
				}
				reader.cur->models[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
				reader.cur->models[i]->partTextures = reader.cur->partTextures[i];
				if (reader.cur->id == 0) {
					switch (i) {
					case 0xD:
						reader.cur->models[i]->stage1Key = reader.cur->textures2[0];
						reader.cur->models[i]->drawMode = eMODELDRAW_BYMATERIAL;
					}
				}
				SET_MODEL_FLAG(reader.cur->models[i], eMODELFLAG_LIT, FALSE);
				SET_MODEL_FLAG(reader.cur->models[i], eMODELFLAG_CULLED, FALSE);
			} else {
				reader.cur->models[i] = NULL;
			}
			reader.cur->modelCount++;
			entry = (FileSectionEntry *)entry->next;
		}
		reader.state = eREADGARAGEPROGRESS_ADDTOLINKEDLIST;
		break;
	case eREADGARAGEPROGRESS_ADDTOLINKEDLIST:
		reader.state = reader.cur->id != 0 ? eREADGARAGEPROGRESS_STARTSOUND : eREADGARAGEPROGRESS_DONE;
		reader.cur->ptrToNextOfPrev = reader.tail;
		*reader.tail = reader.cur;
		reader.tail = &reader.cur->next;
		reader.cur = NULL;
		virtualFree(reader.file);
		reader.file = NULL;
		break;
	case eREADGARAGEPROGRESS_STARTSOUND:
		reader.state = eREADGARAGEPROGRESS_READSOUND;
	case eREADGARAGEPROGRESS_READSOUND:
		if (this->BeginReadFromPath(makeSoundEffectFilepath(eSFXFILE_SE_GRG), (void **)&reader.file))
			reader.state = eREADGARAGEPROGRESS_PARSESOUND;
		break;
	case eREADGARAGEPROGRESS_PARSESOUND:
		if (this->FinishRead()) {
			AddWavInfo(eSFXFILE_SE_GRG, reader.file);
			virtualFree(reader.file);
			this->fonts.soundLoaded = TRUE;
			reader.state = eREADGARAGEPROGRESS_DONE;
		}
		break;
	case eREADGARAGEPROGRESS_DONE:
		reader.pending = FALSE;
		return TRUE;
	}
	return FALSE;
}
// Address: 0x0002CC90
// Status: matching
// Frees the pending garage, then unlinks and frees the requested resident garage.
void FileManager::freeGarage(UINT id) {
	GarageReader & reader = this->garages;
	UINT i;
	GarageRecord * obj;
	if (reader.cur != NULL) {
		if (reader.cur->tables != NULL) {
			delete[] reader.cur->tables;
			reader.cur->tables = NULL;
		}
		if (reader.cur->animations != NULL) {
			delete[] reader.cur->animations;
			reader.cur->animations = NULL;
		}
		if (reader.cur->partTextures != NULL) {
			delete[] reader.cur->partTextures;
			reader.cur->partTextures = NULL;
		}
		if (reader.cur->models != NULL) {
			for (i = 0; i < reader.cur->modelCount; i++) {
				if (reader.cur->models[i] != NULL) {
					delete reader.cur->models[i];
				}
			}
			delete[] reader.cur->models;
			reader.cur->models = NULL;
		}
		if (reader.cur->textures2 != NULL) {
			for (i = 0; i < reader.cur->textures2Count; i++) {
				g_textureSlots.ReleaseTexture(reader.cur->textures2[i]);
			}
			delete[] reader.cur->textures2;
			reader.cur->textures2 = NULL;
		}
		if (reader.cur->textures1 != NULL) {
			for (i = 0; i < reader.cur->textures1Count; i++) {
				g_textureSlots.ReleaseTexture(reader.cur->textures1[i]);
			}
			delete[] reader.cur->textures1;
			reader.cur->textures1 = NULL;
		}
		if (reader.cur->file != NULL) {
			VirtualFree(reader.cur->file, 0, MEM_RELEASE);
			reader.cur->file = NULL;
		}
		delete reader.cur;
		reader.cur = NULL;
		if (reader.file != NULL) {
			VirtualFree(reader.file, 0, MEM_RELEASE);
			reader.file = NULL;
		}
	}
	obj = reader.list;
	if (obj != NULL) {
		while (obj != NULL && obj->id != id) obj = obj->next;
		if (obj == NULL) return;
		if (obj->tables != NULL) {
			delete[] obj->tables;
			obj->tables = NULL;
		}
		if (obj->animations != NULL) {
			delete[] obj->animations;
			obj->animations = NULL;
		}
		if (obj->partTextures != NULL) {
			delete[] obj->partTextures;
			obj->partTextures = NULL;
		}
		if (obj->models != NULL) {
			for (i = 0; i < obj->modelCount; i++) {
				if (obj->models[i] != NULL) {
					delete obj->models[i];
				}
			}
			delete[] obj->models;
			obj->models = NULL;
		}
		if (obj->textures2 != NULL) {
			for (i = 0; i < obj->textures2Count; i++) {
				g_textureSlots.ReleaseTexture(obj->textures2[i]);
			}
			delete[] obj->textures2;
			obj->textures2 = NULL;
		}
		if (obj->textures1 != NULL) {
			for (i = 0; i < obj->textures1Count; i++) {
				g_textureSlots.ReleaseTexture(obj->textures1[i]);
			}
			delete[] obj->textures1;
			obj->textures1 = NULL;
		}
		if (obj->file != NULL) {
			VirtualFree(obj->file, 0, MEM_RELEASE);
			obj->file = NULL;
		}
		if (obj->id == 1) ReleaseWavInfo(eSFXFILE_SE_GRG);
		*obj->ptrToNextOfPrev = obj->next;
		if (obj->next != NULL) {
			obj->next->ptrToNextOfPrev = obj->ptrToNextOfPrev;
		} else {
			reader.tail = obj->ptrToNextOfPrev;
		}
		delete obj;
	}
}

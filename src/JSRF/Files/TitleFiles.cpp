/* JSRF Decompilation: JSRF/Files/TitleFiles.cpp
The title files of FileManager, with their names by language.
*/
#include "EffectAndStageObjFiles.hpp"
#include "FileTypeReaders.hpp"
#include "../Core/CTextureSlots.hpp"
#include "Language.hpp"

// Address: 0x001EFC44
char * g_titleFileNames[6] = {
	"Title",
	"TitleE",
	"TitleF",
	"TitleG",
	"TitleS",
	"TitleE"
};

// The steps of readTitle, in titleState
enum eREADTITLEPROGRESS {
	eREADTITLEPROGRESS_READDAT,
	eREADTITLEPROGRESS_PARSEDAT,
	eREADTITLEPROGRESS_READBIN,
	eREADTITLEPROGRESS_PARSEBIN,
	eREADTITLEPROGRESS_READPLAYDEMO,
	eREADTITLEPROGRESS_PARSEPLAYDEMO,
	eREADTITLEPROGRESS_SETPARTTEXTURES
};

// Address: 0x00038EB0
// Status: matching
BOOL FileManager::initTitle(DWORD id) {
	this->titleState = eREADTITLEPROGRESS_READDAT;
	return TRUE;
}

// Address: 0x00038ED0
// Status: matching
// Whether the title files are read.
DWORD FileManager::checkTitle(DWORD id) {
	return this->title.loaded;
}

// Address: 0x00038EE0
// Status: matching
// The models of the title (0) or the playdemo of the title (1), once read.
void * FileManager::getTitle(UINT id, int kind, DWORD z) {
	if (this->title.loaded != 0) {
		switch (kind) {
		case eTITLEDATA_FILE:
			return &this->title;
		case eTITLEDATA_DEMO:
			return &this->playdemo;
		}
	}
	return NULL;
}

// Address: 0x00038F10
// Status: matching
// Makes the tables of the title .bin file: the first section has the part textures of the models, the second
// the motions.
void FileManager::MakeTitleBinTables(FileSection * file) {
	FileSectionEntry * fileEntry = &file->first;
	for (UINT section = 0; section < file->count; section++) {
		FileSectionEntry * entry = SECTION_DATA(FileSectionEntry, file, fileEntry);
		FileSection * data = (FileSection *)entry;
		entry++;
		fileEntry = NEXT_ENTRY(file, fileEntry);
		UINT i;
		switch (section) {
		case 1:
			this->title.motionCount = data->count;
			if (this->title.motionCount > 0) {
				this->title.motions = new Motion *[this->title.motionCount];
				for (i = 0; i < this->title.motionCount; i++) {
					if (entry->size > 0) {
						this->title.motions[i] = SECTION_DATA(Motion, data, entry);
						RelocateMotion(this->title.motions[i]);
					} else {
						this->title.motions[i] = NULL;
					}
					entry = NEXT_ENTRY(data, entry);
				}
			} else {
				this->title.motions = NULL;
			}
			break;
		case 0:
			this->title.partTexturesCount = data->count;
			if (this->title.partTexturesCount > 0) {
				this->title.partTextures = new UINT *[this->title.partTexturesCount];
				for (i = 0; i < this->title.partTexturesCount; i++) {
					if (entry->size > 0) {
						this->title.partTextures[i] = SECTION_DATA(UINT, data, entry);
					} else {
						this->title.partTextures[i] = NULL;
					}
					entry = NEXT_ENTRY(data, entry);
				}
			} else {
				this->title.partTextures = NULL;
			}
			break;
		}
	}
}

// Address: 0x00039070
// Status: matching
// Makes the tables of the title .dat file: the textures (0xFFFFFFFF when a section has no data) and the
// models.
void FileManager::MakeTitleDatTables(FileSection * file) {
	FileSectionEntry * fileEntry = &file->first;
	FileSectionEntry * entry = SECTION_DATA(FileSectionEntry, file, fileEntry);
	FileSectionEntry * secondEntry = NEXT_ENTRY(file, fileEntry);
	FileSection * section = (FileSection *)entry;
	entry++;
	UINT i = 0;
	this->title.textureCount = section->count;
	if (this->title.textureCount > 0) {
		this->title.textures = new DWORD[this->title.textureCount];
		for (i = 0; i < this->title.textureCount; i++) {
			if (entry->size > 0) {
				this->title.textures[i] = g_textureSlots.ParseTexture(SECTION_DATA(void, section, entry));
			} else {
				this->title.textures[i] = 0xFFFFFFFF;
			}
			entry = NEXT_ENTRY(section, entry);
		}
	} else {
		this->title.textures = NULL;
	}
	entry = SECTION_DATA(FileSectionEntry, file, secondEntry);
	section = (FileSection *)entry;
	entry++;
	this->title.modelCount = section->count;
	if (this->title.modelCount > 0) {
		this->title.models = new CModel *[this->title.modelCount];
		for (i = 0; i < this->title.modelCount; i++) {
			if (entry->size > 0) {
				ModelNode * data = (ModelNode *)&SECTION_DATA(FileSection, section, entry)->first;
				RelocateModel(SECTION_DATA(FileSection, section, entry), data);
				this->title.models[i] = new CModel;
				SET_MODEL_FLAG(this->title.models[i], eMODELFLAG_PLAINSHADERS, TRUE);
				this->title.models[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
				SET_MODEL_FLAG(this->title.models[i], eMODELFLAG_LIT, FALSE);
				SET_MODEL_FLAG(this->title.models[i], eMODELFLAG_CULLED, FALSE);
			} else {
				this->title.models[i] = NULL;
			}
			entry = NEXT_ENTRY(section, entry);
		}
	} else {
		this->title.models = NULL;
	}
}

// Address: 0x00039260
// Status: matching
// Keeps the header of the title playdemo file and relocates the pointers of
// its entries (offsets from the start of the file); the same as KeepEndingPlayDemo
// does for the ending.
void FileManager::KeepTitlePlayDemo(DemoFile * file) {
	this->playdemo.count = file->count;
	this->playdemo.missionCode = file->missionCode;
	this->playdemo.charIds[0] = file->charIds[0];
	this->playdemo.charIds[1] = file->charIds[1];
	this->playdemo.charIds[2] = file->charIds[2];
	this->playdemo.charIds[3] = file->charIds[3];
	this->playdemo.entries = file->entries;
	for (UINT i = 0; i < this->playdemo.count; i++) {
		for (UINT k = 0; k < 4; k++) {
			if (this->playdemo.entries[i].players[k] != NULL) {
				this->playdemo.entries[i].players[k] = (PlayerStart *)((BYTE *)this->playdemo.entries[i].players[k] + (UINT)file);
				this->playdemo.entries[i].players[k]->inputRecord = (DWORD *)(this->playdemo.entries[i].players[k] + 1);
			}
		}
		if (this->playdemo.entries[i].cameras != NULL) {
			this->playdemo.entries[i].cameras = (DemoCamEntry *)((BYTE *)this->playdemo.entries[i].cameras + (UINT)file);
			for (UINT t = 0; t < this->playdemo.entries[i].cameraCount; t++) {
				if (this->playdemo.entries[i].cameras[t].keys != NULL) {
					this->playdemo.entries[i].cameras[t].keys = (CameraAnim *)((BYTE *)this->playdemo.entries[i].cameras[t].keys + (UINT)file);
					RelocateCameraMotion(this->playdemo.entries[i].cameras[t].keys);
				}
			}
		}
	}
}

// Address: 0x00039410
// Status: matching
// Reads the title files of the language: Title\<language>.dat (textures and
// models), <language>.bin, then playdemoNN.dat; the last state binds the
// models to their data.
BOOL FileManager::readTitle() {
	char path[256];
	switch (this->titleState) {
	case eREADTITLEPROGRESS_READDAT:
		if (this->title.loaded != 0) {
			return TRUE;
		}
		wsprintf(path, "A:\\Media\\Title\\%s.dat", g_titleFileNames[g_Language.Get()]);
		if (!this->BeginReadFromPath(path, (void **)&this->titleDat)) {
			return FALSE;
		}
		this->titleState = eREADTITLEPROGRESS_PARSEDAT;
	case eREADTITLEPROGRESS_PARSEDAT:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->MakeTitleDatTables(this->titleDat);
		VirtualFree(this->titleDat, 0, MEM_RELEASE);
		this->titleDat = NULL;
		this->titleState = eREADTITLEPROGRESS_READBIN;
	case eREADTITLEPROGRESS_READBIN:
		wsprintf(path, "A:\\Media\\Title\\%s.bin", g_titleFileNames[g_Language.Get()]);
		if (!this->BeginReadFromPath(path, (void **)&this->title.bin)) {
			return FALSE;
		}
		this->titleState = eREADTITLEPROGRESS_PARSEBIN;
	case eREADTITLEPROGRESS_PARSEBIN:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->MakeTitleBinTables(this->title.bin);
		this->titleState = eREADTITLEPROGRESS_READPLAYDEMO;
	case eREADTITLEPROGRESS_READPLAYDEMO:
		wsprintf(path, "A:\\Media\\Title\\playdemo%02d.dat", g_lpActMan->GetGlobal(eGLOBAL_DEMO));
		if (!this->BeginReadFromPath(path, (void **)&this->playdemo.file)) {
			return FALSE;
		}
		this->titleState = eREADTITLEPROGRESS_PARSEPLAYDEMO;
	case eREADTITLEPROGRESS_PARSEPLAYDEMO:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->KeepTitlePlayDemo(this->playdemo.file);
		this->titleState = eREADTITLEPROGRESS_SETPARTTEXTURES;
	case eREADTITLEPROGRESS_SETPARTTEXTURES:
		for (UINT i = 0; i < this->title.modelCount; i++) {
			if (this->title.models[i] != NULL) {
				this->title.models[i]->partTextures = this->title.partTextures[i];
			}
		}
		this->title.loaded = TRUE;
		return TRUE;
	default:
		return FALSE;
	}
}

// Address: 0x00039620
// Status: matching
// Frees the title files.
void FileManager::freeTitle(DWORD id) {
	this->title.loaded = FALSE;
	if (this->title.motions != NULL) {
		delete[] this->title.motions;
		this->title.motions = NULL;
	}
	if (this->title.partTextures != NULL) {
		delete[] this->title.partTextures;
		this->title.partTextures = NULL;
	}
	if (this->title.models != NULL) {
		for (UINT i = 0; i < this->title.modelCount; i++) {
			if (this->title.models[i] != NULL) {
				delete this->title.models[i];
			}
		}
		delete[] this->title.models;
		this->title.models = NULL;
	}
	if (this->title.textures != NULL) {
		for (UINT i = 0; i < this->title.textureCount; i++) {
			g_textureSlots.ReleaseTexture(this->title.textures[i]);
		}
		delete[] this->title.textures;
		this->title.textures = NULL;
	}
	if (this->playdemo.file != NULL) {
		VirtualFree(this->playdemo.file, 0, MEM_RELEASE);
		this->playdemo.file = NULL;
	}
	if (this->title.bin != NULL) {
		VirtualFree(this->title.bin, 0, MEM_RELEASE);
		this->title.bin = NULL;
	}
}

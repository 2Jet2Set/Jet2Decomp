/* JSRF Decompilation: JSRF/Files/TitleFiles.cpp
The title files of FileManager and the table of their names by language, whose strings come out ahead of
the title paths in the image.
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

// Address: 0x00038EB0
// Status: matching
BOOL FileManager::initTitle(DWORD id) {
	this->titleState = 0;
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
		case 0:
			return &this->title;
		case 1:
			return &this->playdemo;
		}
	}
	return NULL;
}

// Address: 0x00038F10
// Status: matching
// The entry walk starts at the section and steps over its 16-byte header with entry++
// (VC7 then copies the section to its own register and adds 0x10 in place; &data->first
// gives a lea and other registers).
// Makes the tables of the sections of the title .bin file: the first section
// is the part textures of the models (a pointer or 0), the second the motions,
// relocated by RelocateMotion.
void FileManager::MakeTitleBinTables(FileSection * file) {
	FileSectionEntry * fileEntry = &file->first;
	for (UINT section = 0; section < file->count; section++) {
		FileSectionEntry * entry = (FileSectionEntry *)((BYTE *)file + fileEntry->offset);
		FileSection * data = (FileSection *)entry;
		entry++;
		fileEntry = (FileSectionEntry *)((BYTE *)file + fileEntry->next);
		UINT i;
		switch (section) {
		case 1:
			this->title.motionCount = data->count;
			if (this->title.motionCount > 0) {
				this->title.motions = (Motion **)operator new(this->title.motionCount * 4);
				for (i = 0; i < this->title.motionCount; i++) {
					if (entry->size > 0) {
						this->title.motions[i] = (Motion *)((BYTE *)data + entry->offset);
						RelocateMotion(this->title.motions[i]);
					} else {
						this->title.motions[i] = NULL;
					}
					entry = (FileSectionEntry *)((BYTE *)data + entry->next);
				}
			} else {
				this->title.motions = NULL;
			}
			break;
		case 0:
			this->title.partTexturesCount = data->count;
			if (this->title.partTexturesCount > 0) {
				this->title.partTextures = (UINT **)operator new(this->title.partTexturesCount * 4);
				for (i = 0; i < this->title.partTexturesCount; i++) {
					if (entry->size > 0) {
						this->title.partTextures[i] = (UINT *)((BYTE *)data + entry->offset);
					} else {
						this->title.partTextures[i] = NULL;
					}
					entry = (FileSectionEntry *)((BYTE *)data + entry->next);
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
// A FileManager method (it uses ecx).
// The entries are walked as in 0x38F10 (entry++ over the section header); the one section
// variable is reused for the second section.
// Makes the tables of the sections of the title .dat file: the textures
// (0xFFFFFFFF when a section has no data) and the models.
void FileManager::MakeTitleDatTables(FileSection * file) {
	FileSectionEntry * fileEntry = &file->first;
	FileSectionEntry * entry = (FileSectionEntry *)((BYTE *)file + fileEntry->offset);
	FileSectionEntry * secondEntry = (FileSectionEntry *)((BYTE *)file + fileEntry->next);
	FileSection * section = (FileSection *)entry;
	entry++;
	UINT i = 0;
	this->title.textureCount = section->count;
	if (this->title.textureCount > 0) {
		this->title.textures = (DWORD *)operator new(this->title.textureCount * 4);
		for (i = 0; i < this->title.textureCount; i++) {
			if (entry->size > 0) {
				this->title.textures[i] = g_textureSlots.ParseTexture((BYTE *)section + entry->offset);
			} else {
				this->title.textures[i] = 0xFFFFFFFF;
			}
			entry = (FileSectionEntry *)((BYTE *)section + entry->next);
		}
	} else {
		this->title.textures = NULL;
	}
	entry = (FileSectionEntry *)((BYTE *)file + secondEntry->offset);
	section = (FileSection *)entry;
	entry++;
	this->title.modelCount = section->count;
	if (this->title.modelCount > 0) {
		this->title.models = (CModel **)operator new(this->title.modelCount * 4);
		for (i = 0; i < this->title.modelCount; i++) {
			if (entry->size > 0) {
				ModelNode * data = (ModelNode *)((BYTE *)section + entry->offset + 0x10);
				RelocateModel((FileSection *)((BYTE *)section + entry->offset), data);
				this->title.models[i] = new CModel;
				this->title.models[i]->flags &= ~0x40;
				this->title.models[i]->flags |= 0x40;
				this->title.models[i]->Create(g_pMGameGLInterface, g_drawFactory, data);
				this->title.models[i]->flags &= ~1;
				this->title.models[i]->flags &= ~8;
			} else {
				this->title.models[i] = NULL;
			}
			entry = (FileSectionEntry *)((BYTE *)section + entry->next);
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
	case 0:
		if (this->title.loaded != 0) {
			return TRUE;
		}
		wsprintf(path, "A:\\Media\\Title\\%s.dat", g_titleFileNames[g_Language.Get()]);
		if (!this->BeginReadFromPath(path, (void **)&this->titleDat)) {
			return FALSE;
		}
		this->titleState = 1;
	case 1:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->MakeTitleDatTables(this->titleDat);
		VirtualFree(this->titleDat, 0, MEM_RELEASE);
		this->titleDat = NULL;
		this->titleState = 2;
	case 2:
		wsprintf(path, "A:\\Media\\Title\\%s.bin", g_titleFileNames[g_Language.Get()]);
		if (!this->BeginReadFromPath(path, (void **)&this->title.bin)) {
			return FALSE;
		}
		this->titleState = 3;
	case 3:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->MakeTitleBinTables(this->title.bin);
		this->titleState = 4;
	case 4:
		wsprintf(path, "A:\\Media\\Title\\playdemo%02d.dat", g_lpActMan->GetGlobal((eGLOBAL)8));
		if (!this->BeginReadFromPath(path, (void **)&this->playdemo.file)) {
			return FALSE;
		}
		this->titleState = 5;
	case 5:
		if (!this->FinishRead()) {
			return FALSE;
		}
		this->KeepTitlePlayDemo(this->playdemo.file);
		this->titleState = 6;
	case 6:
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
		operator delete(this->title.motions);
		this->title.motions = NULL;
	}
	if (this->title.partTextures != NULL) {
		operator delete(this->title.partTextures);
		this->title.partTextures = NULL;
	}
	if (this->title.models != NULL) {
		for (UINT i = 0; i < this->title.modelCount; i++) {
			if (this->title.models[i] != NULL) {
				delete this->title.models[i];
			}
		}
		operator delete(this->title.models);
		this->title.models = NULL;
	}
	if (this->title.textures != NULL) {
		for (UINT i = 0; i < this->title.textureCount; i++) {
			g_textureSlots.ReleaseTexture(this->title.textures[i]);
		}
		operator delete(this->title.textures);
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

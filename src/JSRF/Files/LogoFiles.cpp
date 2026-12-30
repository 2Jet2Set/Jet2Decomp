/* JSRF Decompilation: JSRF/Files/LogoFiles.cpp
The logo files of FileManager, with their names by language.
*/
#include "EffectAndStageObjFiles.hpp"
#include "../Core/CTextureSlots.hpp"
#include "Language.hpp"

// Address: 0x001EFC5C
char * g_logoFilenames[6] = {
	"LogoJ.dat",
	"LogoE.dat",
	"LogoF.dat",
	"LogoG.dat",
	"LogoS.dat",
	"LogoE.dat"
};

// The steps of readLogo, in logoState
enum eREADLOGOPROGRESS {
	eREADLOGOPROGRESS_READ,
	eREADLOGOPROGRESS_PARSE,
	eREADLOGOPROGRESS_DONE
};

// Address: 0x00039740
// Status: matching
// Whether the logo textures are made or have to be read.
BOOL FileManager::initLogo(DWORD id) {
	this->logoState = (this->logoTexCount < 2) ? eREADLOGOPROGRESS_READ : eREADLOGOPROGRESS_DONE;
	return TRUE;
}

// Address: 0x00039760
// Status: matching
BOOL FileManager::checkLogo(DWORD id) {
	return this->logoTexCount >= 2;
}

// Address: 0x00039770
// Status: matching
void * FileManager::getLogo(UINT id, DWORD y, DWORD z) {
	if (this->logoTexCount >= 2) {
		return (void *)this->logoTextures[id];
	}
	return NULL;
}

// Address: 0x00039790
// Status: matching
// Frees the logo textures.
void FileManager::freeLogo(DWORD id) {
	for (UINT i = 0; i < this->logoTexCount; i++) {
		g_textureSlots.ReleaseTexture(this->logoTextures[i]);
	}
	this->logoTexCount = 0;
}

// Address: 0x000397E0
// Status: matching
// Makes the textures of the logo file (0xFFFFFFFF when a section has no data).
void FileManager::MakeLogoTextures(FileSection * file) {
	FileSectionEntry * entry = &file->first;
	for (UINT i = 0; i < file->count; i++) {
		if (entry->size > 0) {
			this->logoTextures[i] = g_textureSlots.ParseTexture(SECTION_DATA(void, file, entry));
		} else {
			this->logoTextures[i] = 0xFFFFFFFF;
		}
		entry = NEXT_ENTRY(file, entry);
		this->logoTexCount++;
	}
}

// Address: 0x00039850
// Status: matching
// Reads the logo file of the language (Title\<logo>).
BOOL FileManager::readLogo() {
	char path[260];
	switch (this->logoState) {
	case eREADLOGOPROGRESS_READ:
		wsprintf(path, "A:\\Media\\Title\\%s", g_logoFilenames[g_Language.Get()]);
		if (!this->BeginReadFromPath(path, (void **)&this->logoFile)) {
			return FALSE;
		}
		this->logoState = eREADLOGOPROGRESS_PARSE;
	case eREADLOGOPROGRESS_PARSE:
		if (this->FinishRead()) {
			this->MakeLogoTextures(this->logoFile);
			VirtualFree(this->logoFile, 0, MEM_RELEASE);
			this->logoFile = NULL;
			this->logoState = eREADLOGOPROGRESS_DONE;
			return TRUE;
		}
		break;
	case eREADLOGOPROGRESS_DONE:
		return TRUE;
	}
	return FALSE;
}
